// Picture packs: a mod folder with a <name>.hdpack in it draws the game with larger pictures (Mods\HD Textures\...).
// ON / OFF is the MODS page like for every mod. Packs change nothing in the game itself: netlobby.cpp leaves them out of the
// check that both players have the same mods, so each player may use one or not.
//
// The file (little endian; made by D:\CDS-hd-pack\make_pack.ps1):
//   "HDPK", u32 version 1, u32 textures, u32 pictures, u64 size of the whole file
//   textures: u64 hash of the game's picture (HashLevel), u64 offset, u32 bytes, u16 width, height, levels, u16 kind (1 DXT1, 5 DXT5), u32 0
//   pictures (HUD, menus, fonts: found by what they look like, the game may have changed their format):
//             u64 offset, u16 width, height of the game's, u16 width, height of ours (A8R8G8B8, one level), 32 x 32 x 4 means (Look)
// Only the lists are kept in memory. The file is opened for each read, never held: a folder in use could not be renamed (= switched).
#include <windows.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "core/log.h"
#include "core/patch.h"
#include "features/d3d8tex.h"
#include "features/features.h"

namespace {
using namespace d3d8tex;
constexpr uint32_t kDevice = 0x755050;
constexpr uint32_t kMagic = 0x4B504448, kVersion = 1;
constexpr size_t kBudget = size_t(600) << 20;   // the game is a 32-bit program
constexpr int kGrid = 32;

#pragma pack(push, 1)
struct Head { uint32_t magic, version, textures, pictures; uint64_t size; };
struct TexEntry { uint64_t hash, offset; uint32_t bytes; uint16_t w, h, levels, kind; uint32_t zero; };
struct PicEntry { uint64_t offset; uint16_t w, h, W, H; uint8_t look[kGrid * kGrid * 4]; };
#pragma pack(pop)
static_assert(sizeof(Head) == 24 && sizeof(TexEntry) == 32 && sizeof(PicEntry) == 16 + 4096);

struct Texture { TexEntry e; int pack; };
struct Picture { PicEntry e; int pack; void* tex = nullptr; bool failed = false; };
struct Use { void* game; void* ours; size_t bytes; };   // we hold a reference to both
struct Ours { void* tex = nullptr; bool levels = false; };

std::vector<std::string> g_packs;
std::unordered_map<uint64_t, Texture> g_textures;
std::vector<Picture> g_pictures;
std::vector<Use> g_uses;
std::unordered_map<void*, Ours> g_known;   // the game's texture -> ours, or none
std::unordered_set<void*> g_made;          // ours
size_t g_bytes = 0;
int g_generation = -1;
bool g_told = false;
DWORD g_last = 0, g_swept = 0;

using LockFn = HRESULT(__stdcall*)(void*, UINT, Locked*, const RECT*, DWORD);
using CreateFn = HRESULT(__stdcall*)(void*, UINT, UINT, UINT, DWORD, uint32_t, uint32_t, void**);
using UnlockFn = HRESULT(__stdcall*)(void*, UINT);

bool ReadPack(const std::string& path, int pack) {
    const std::string name = path.substr(path.find_last_of("\\/") + 1);
    FILE* in = nullptr;
    if (fopen_s(&in, path.c_str(), "rb") || !in) return features::ModLog("[fail] Picture pack %s can't be opened", name.c_str()), false;
    Head head{};
    std::vector<TexEntry> textures;
    std::vector<PicEntry> pictures;
    bool ok = fread(&head, sizeof head, 1, in) == 1 && head.magic == kMagic;
    _fseeki64(in, 0, SEEK_END);
    const uint64_t size = static_cast<uint64_t>(_ftelli64(in));
    const char* problem = !ok ? "is not a picture pack" : head.version != kVersion ? "needs a newer version of the mod"
                        : head.size != size ? "is not complete, download it again" : nullptr;
    if (!problem && head.textures <= 100000 && head.pictures <= 1000) {
        textures.resize(head.textures), pictures.resize(head.pictures);
        _fseeki64(in, sizeof head, SEEK_SET);
        ok = fread(textures.data(), sizeof(TexEntry), textures.size(), in) == textures.size() &&
             fread(pictures.data(), sizeof(PicEntry), pictures.size(), in) == pictures.size();
    }
    fclose(in);
    if (!problem && (!ok || (textures.empty() && pictures.empty()))) problem = "is damaged, download it again";
    if (problem) return features::ModLog("[fail] Picture pack %s %s", name.c_str(), problem), false;
    auto inside = [&](uint64_t offset, uint64_t bytes) { return offset <= size && bytes <= size - offset; };
    for (const TexEntry& e : textures) {
        if (!e.w || !e.h || e.w > 1024 || e.h > 1024 || !e.levels || e.levels > 11 || (e.kind != 1 && e.kind != 5) || !inside(e.offset, e.bytes)) continue;
        uint64_t bytes = 0;
        for (int l = 0; l < e.levels; ++l) bytes += uint64_t(std::max(1, ((e.w >> l) + 3) / 4)) * std::max(1, ((e.h >> l) + 3) / 4) * (e.kind == 1 ? 8 : 16);
        if (bytes == e.bytes) g_textures.insert_or_assign(e.hash, Texture{e, pack});
    }
    for (const PicEntry& e : pictures)
        if (e.w && e.h && e.W && e.H && e.W <= 4096 && e.H <= 4096 && inside(e.offset, uint64_t(e.W) * e.H * 4)) g_pictures.push_back({e, pack});
    features::ModLog("Picture pack %s: %u textures, %u pictures", name.c_str(), head.textures, head.pictures);
    return true;
}

// The packs of the mods in use now; what was drawn before is let go (the device keeps what it is drawing with).
void Reload() {
    g_generation = features::ModsGeneration();
    for (const Use& u : g_uses) Release(u.game), Release(u.ours);
    for (const Picture& p : g_pictures)
        if (p.tex) Release(p.tex);
    if (!g_uses.empty()) dslog::Write("Picture packs: %u pictures let go", static_cast<unsigned>(g_uses.size()));
    g_uses.clear(), g_known.clear(), g_made.clear(), g_textures.clear(), g_pictures.clear();
    g_bytes = 0, g_told = false;
    g_packs = features::PicturePacks();
    for (size_t i = 0; i < g_packs.size(); ++i) ReadPack(g_packs[i], static_cast<int>(i));
}

// Fills one level of a texture from the file, `row` bytes in each of `rows` rows.
bool Fill(FILE* in, void* tex, UINT level, size_t row, uint32_t rows) {
    Locked lr{};
    if (FAILED(M<LockFn>(tex, kLockRect)(tex, level, &lr, nullptr, 0))) return false;
    bool ok = true;
    for (uint32_t y = 0; y < rows && ok; ++y) ok = fread(static_cast<uint8_t*>(lr.bits) + size_t(y) * lr.pitch, 1, row, in) == row;
    M<UnlockFn>(tex, kUnlockRect)(tex, level);
    return ok;
}

void* Make(int pack, uint64_t offset, uint32_t w, uint32_t h, uint32_t levels, uint32_t format) {
    void* dev = *reinterpret_cast<void**>(kDevice);
    void* tex = nullptr;
    FILE* in = nullptr;
    if (!dev || fopen_s(&in, g_packs[pack].c_str(), "rb") || !in) return nullptr;
    const uint32_t block = format == kDxt1 ? 8 : format == kDxt5 ? 16 : 0;
    bool ok = _fseeki64(in, static_cast<int64_t>(offset), SEEK_SET) == 0 &&
              SUCCEEDED(M<CreateFn>(dev, kCreateTexture)(dev, w, h, levels, 0, format, kPoolManaged, &tex)) && tex;
    for (uint32_t l = 0; l < levels && ok; ++l) {
        const uint32_t lw = std::max(1u, w >> l), lh = std::max(1u, h >> l);
        ok = block ? Fill(in, tex, l, size_t((lw + 3) / 4) * block, (lh + 3) / 4) : Fill(in, tex, l, size_t(lw) * 4, lh);
    }
    fclose(in);
    if (!ok && tex) Release(tex), tex = nullptr;
    return tex;
}

uint64_t HashLevel(void* tex, const SurfaceDesc& d) {
    const bool dxt1 = d.format == kDxt1, dxt = dxt1 || d.format == kDxt2 || d.format == kDxt3 || d.format == kDxt4 || d.format == kDxt5;
    const uint32_t bytes = (d.format == kR5G6B5 || d.format == kX1R5G5B5 || d.format == kA1R5G5B5 || d.format == kA4R4G4B4) ? 2 : 4;
    if (!dxt && d.format != kA8R8G8B8 && d.format != kX8R8G8B8 && bytes != 2) return 0;
    Locked lr{};
    if (FAILED(M<LockFn>(tex, kLockRect)(tex, 0, &lr, nullptr, kLockReadOnly))) return 0;
    const uint32_t rows = dxt ? (d.height + 3) / 4 : d.height, row = dxt ? (d.width + 3) / 4 * (dxt1 ? 8 : 16) : d.width * bytes;
    uint64_t hash = 14695981039346656037ull;
    auto add = [&](const uint8_t* p, size_t n) { for (size_t i = 0; i < n; ++i) hash = (hash ^ p[i]) * 1099511628211ull; };
    const uint32_t size[2] = {d.width, d.height};
    add(reinterpret_cast<const uint8_t*>(size), sizeof size);
    for (uint32_t y = 0; y < rows; ++y) add(static_cast<const uint8_t*>(lr.bits) + size_t(y) * lr.pitch, row);
    M<UnlockFn>(tex, kUnlockRect)(tex, 0);
    return hash;
}

// What a picture looks like: 32 x 32 means of blue, green, red (each times alpha) and alpha.
void Look(const std::vector<uint32_t>& p, uint32_t w, uint32_t h, uint8_t* out) {
    for (uint32_t gy = 0; gy < kGrid; ++gy)
        for (uint32_t gx = 0; gx < kGrid; ++gx) {
            const uint32_t x0 = gx * w / kGrid, x1 = std::max(x0 + 1, (gx + 1) * w / kGrid), y0 = gy * h / kGrid, y1 = std::max(y0 + 1, (gy + 1) * h / kGrid);
            uint32_t sum[4] = {}, n = 0;
            for (uint32_t y = y0; y < y1; ++y)
                for (uint32_t x = x0; x < x1; ++x, ++n) {
                    const uint32_t c = p[size_t(y) * w + x], a = c >> 24;
                    sum[0] += (c & 255) * a / 255, sum[1] += ((c >> 8) & 255) * a / 255, sum[2] += ((c >> 16) & 255) * a / 255, sum[3] += a;
                }
            for (int k = 0; k < 4; ++k) *out++ = static_cast<uint8_t>(sum[k] / n);
        }
}

Picture* FindPicture(void* tex, const SurfaceDesc& d) {
    if (std::none_of(g_pictures.begin(), g_pictures.end(), [&](const Picture& p) { return p.e.w == d.width && p.e.h == d.height; })) return nullptr;
    const std::vector<uint32_t> pixels = ReadPixels(tex, d);
    if (pixels.empty()) return nullptr;
    static uint8_t look[kGrid * kGrid * 4];
    Look(pixels, d.width, d.height, look);
    Picture* best = nullptr;
    uint32_t least = 5 * sizeof look;   // a mean difference of 5 of 255
    for (Picture& p : g_pictures) {
        if (p.e.w != d.width || p.e.h != d.height) continue;
        uint32_t sum = 0;
        for (size_t i = 0; i < sizeof look; ++i) sum += std::abs(int(look[i]) - int(p.e.look[i]));
        if (sum < least) least = sum, best = &p;
    }
    if (best) dslog::Write("Picture packs: picture %d (%ux%u), difference %.2f", static_cast<int>(best - g_pictures.data()), d.width, d.height, least / float(sizeof look));
    return best;
}

// Textures the game has let go of (ours is the only reference left) are dropped with their copies.
void Sweep() {
    for (size_t i = 0; i < g_uses.size();) {
        const Use u = g_uses[i];
        AddRef(u.game);
        if (Release(u.game) > 1) { ++i; continue; }
        g_known.erase(u.game);
        if (u.bytes) g_made.erase(u.ours);   // (a picture stays: others may use it)
        Release(u.game), Release(u.ours);
        g_bytes -= u.bytes;
        g_uses[i] = g_uses.back(), g_uses.pop_back();
    }
}

Ours Find(void* tex) {
    SurfaceDesc d{};
    if (reinterpret_cast<uint32_t(__stdcall*)(void*)>(Vt(tex)[10])(tex) != 3) return {};   // 3: a plain texture
    if (FAILED(M<HRESULT(__stdcall*)(void*, UINT, SurfaceDesc*)>(tex, kGetLevelDesc)(tex, 0, &d)) || d.pool != kPoolManaged) return {};
    const uint64_t hash = g_textures.empty() ? 0 : HashLevel(tex, d);
    if (const auto it = g_textures.find(hash); hash && it != g_textures.end()) {
        if (g_bytes > kBudget) {
            if (!g_told) g_told = true, dslog::Write("Picture packs: memory limit reached, the rest stay as they are");
            return {};
        }
        const TexEntry& e = it->second.e;
        void* ours = Make(it->second.pack, e.offset, e.w, e.h, e.levels, e.kind == 1 ? kDxt1 : kDxt5);
        if (!ours) return {};
        AddRef(tex);
        g_uses.push_back({tex, ours, e.bytes}), g_made.insert(ours), g_bytes += e.bytes;
        if (g_uses.size() % 100 == 1) dslog::Write("Picture packs: %u in use, %u MB", static_cast<unsigned>(g_uses.size()), static_cast<unsigned>(g_bytes >> 20));
        return {ours, true};
    }
    Picture* p = FindPicture(tex, d);
    if (!p || p->failed) return {};
    if (!p->tex) p->tex = Make(p->pack, p->e.offset, p->e.W, p->e.H, 1, kA8R8G8B8);
    if (!p->tex) return p->failed = true, Ours{};
    AddRef(tex), AddRef(p->tex);
    g_uses.push_back({tex, p->tex, 0}), g_made.insert(p->tex);
    return {p->tex, false};
}

Ours Lookup(void* tex) {
    if (g_generation != features::ModsGeneration()) Reload();
    if (!tex || (g_textures.empty() && g_pictures.empty()) || g_made.count(tex)) return {};
    const DWORD now = GetTickCount();
    const bool gap = now - g_last > 500;   // a level was loading: addresses may hold other textures now
    if (gap || now - g_swept > 3000) g_swept = now, Sweep();
    if (gap)
        for (auto it = g_known.begin(); it != g_known.end();) it = it->second.tex ? std::next(it) : g_known.erase(it);
    g_last = now;
    if (const auto it = g_known.find(tex); it != g_known.end()) return it->second;
    return g_known[tex] = Find(tex);
}

using DeviceSetFn = HRESULT(__stdcall*)(void*, DWORD, void*);
DeviceSetFn g_deviceSet = nullptr;
HRESULT __stdcall DeviceSetTexture(void* dev, DWORD stage, void* tex) {
    const Ours hd = Lookup(tex);
    if (hd.levels) reinterpret_cast<HRESULT(__stdcall*)(void*, DWORD, DWORD, DWORD)>(Vt(dev)[63])(dev, stage, 18, 2);   // MIPFILTER linear
    return g_deviceSet(dev, stage, hd.tex ? hd.tex : tex);
}
}  // namespace

// The larger picture for one of the game's, or null.
void* features::PackPicture(void* tex) {
    static bool hooked = false;
    if (void* dev = *reinterpret_cast<void**>(kDevice); dev && !hooked) {
        hooked = true;
        g_deviceSet = reinterpret_cast<DeviceSetFn>(Vt(dev)[61]);
        const uint32_t ours = reinterpret_cast<uint32_t>(&DeviceSetTexture);
        dslog::Write(patch::Write(reinterpret_cast<uint32_t>(&Vt(dev)[61]), &ours, 4) ? "[ok]   Picture packs: ready" : "[fail] Picture packs: device");
    }
    return Lookup(tex).tex;
}
