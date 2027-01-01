// Another paint for a vehicle of ours: game.paint(vehicle, set), set 0 = its own (spawner.lua). Only the pictures it is drawn with change, so
// a green Abrams drives, shoots and breaks like the sand one, and nobody else's looks different.
//
// The game has second pictures for four vehicles, drawn over the same lines: the Abrams' and the Bradley's green ones (multiplayer level 5),
// the T-62 of boot camp 2 and the blue civilian Ural. They are read from the player's own archives. The Humvee has one paint only; its green is
// worked out from that one here (Green): the two colours of every DXT block.
//
// A scene object's part (hull, turret, gun, wheel) is drawn from its render instance (0x4D00xx), which first sets its matrix (0x4D01FC calls
// 0x53F7A0 with instance + 0x10C): noted there; instance +0xC0 is the object. 0x544220 (thiscall renderer; stage, texture) binds a picture and remembers it, so
// the exchange happens at its entry. Parts with see-through edges (the Bradley's gun and hatches) are only queued then, 0x51FC30, and drawn after
// everything else, 0x520335: whose they are is noted with the queue's entry. A picture is known by its contents (as in hdpack.cpp); a picture pack then finds the larger one of ours.
// Drawing only: nothing here is part of what two PCs compare.
#include <windows.h>

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

#include "core/env.h"
#include "core/log.h"
#include "core/patch.h"
#include "features/d3d8tex.h"
#include "features/features.h"
extern "C" {
#include "../../third_party/lua/lauxlib.h"
#include "../../third_party/lua/lua.h"
}

namespace {
using namespace d3d8tex;
constexpr uint32_t kDevice = 0x755050, kSetMatrix = 0x53F7A0, kSetMatrixSite = 0x4D01FC, kBind = 0x544220, kBindOn = 0x544225;
constexpr uint32_t kQueue = 0x51FC30, kQueueOn = 0x51FC35, kQueued = 0x520335, kQueuedOn = 0x52033A;
enum Set { kAbrams = 1, kBradley, kT62, kUral, kHumvee, kSets };
// the game's picture (HashLevel) -> the other one: the hash of its file name, 0 = worked out. Each twice: Texture Resolution high and low.
struct Row { int set; uint64_t from; uint32_t file; void* tex; };
Row g_rows[] = {
    {kAbrams, 0xbf39b62a96cd0adc, 0x02C03BAB}, {kAbrams, 0x9209b3fe2b2e1f49, 0x02C03B3D}, {kAbrams, 0x2c27eb7be8a1abe8, 0xD9AE42BF}, {kAbrams, 0x86c518ad40df1aac, 0xD9AE4229},
    {kAbrams, 0xfd33539b72de00e9, 0x02C03BAB}, {kAbrams, 0xa6d491786d61b914, 0xD9AE42BF},   // the worn paint of the HD Models pack (Texture Resolution high only)
    {kBradley, 0x274453b031092c36, 0x5170CD2D}, {kBradley, 0x4afc7b999198681d, 0x5170CDBB}, {kBradley, 0x5e1e40eb04ac5bf8, 0x8A1EB439}, {kBradley, 0x77da3999f00ec975, 0x8A1EB4AF},
    {kBradley, 0xe183fe5010361c72, 0xE7AAE5DE}, {kBradley, 0x600cafdc1c957de4, 0xE7AAE548},
    {kT62, 0xc0b026ef2a59595a, 0x87125692}, {kT62, 0x5ff0e0a39e2e58ca, 0x87125604}, {kT62, 0x28bf41c902bc6bfa, 0x5C7C2F86}, {kT62, 0x68991a7e5f79ab27, 0x5C7C2F10},
    {kUral, 0x1d666978f544f630, 0x9B5EB235}, {kUral, 0x44feaba588a63cd0, 0x9B5EB2A3}, {kUral, 0xb2bb94cfaae54944, 0x4030CB21}, {kUral, 0x4317e6e57f7d3f99, 0x4030CBB7},
    {kUral, 0x63c7897a701bb8c5, 0x2D849AC6}, {kUral, 0xa4489423caca9313, 0x2D849A50}, {kUral, 0xde2e184b47dbca27, 0x2D87F7AB},
    {kHumvee, 0xea4c51441add9794, 0}, {kHumvee, 0x7534dbd9650f0728, 0}, {kHumvee, 0x79e1de6510516971, 0}, {kHumvee, 0x96ecebbf32feb87a, 0},
    {kHumvee, 0xa846d77e0b279c6b, 0}, {kHumvee, 0x213207e075675d78, 0}, {kHumvee, 0xda24021c8610a371, 0}, {kHumvee, 0xd04f7ebf4da40e56, 0},
};
struct Painted { uint32_t object; int set; };
std::vector<Painted> g_painted;
struct Known { Row* row; DWORD at; int tries; };
std::unordered_map<void*, Known> g_known;   // the game's pictures met on a painted vehicle; those with a row are held
int g_generation = -1;                      // of the mods: a picture pack went on or off
extern "C" int g_paintOn = 0;

using LockFn = HRESULT(__stdcall*)(void*, UINT, Locked*, const RECT*, DWORD);
using UnlockFn = HRESULT(__stdcall*)(void*, UINT);
using DescFn = HRESULT(__stdcall*)(void*, UINT, SurfaceDesc*);
using CreateFn = HRESULT(__stdcall*)(void*, UINT, UINT, UINT, DWORD, uint32_t, uint32_t, void**);

uint32_t BlockBytes(uint32_t format) { return format == kDxt1 ? 8 : format >= kDxt2 && (format & 0xFFFFFF) == (kDxt1 & 0xFFFFFF) ? 16 : 0; }
bool Plain(void* tex, SurfaceDesc& d) {
    return M<uint32_t(__stdcall*)(void*)>(tex, 10)(tex) == 3 && SUCCEEDED(M<DescFn>(tex, kGetLevelDesc)(tex, 0, &d)) && d.pool == kPoolManaged && BlockBytes(d.format);
}
uint64_t Hash(void* tex, const SurfaceDesc& d) {   // = HashLevel in hdpack.cpp
    Locked lr{};
    if (FAILED(M<LockFn>(tex, kLockRect)(tex, 0, &lr, nullptr, kLockReadOnly))) return 0;
    uint64_t hash = 14695981039346656037ull;
    const auto add = [&](const void* p, size_t n) { for (size_t i = 0; i < n; ++i) hash = (hash ^ static_cast<const uint8_t*>(p)[i]) * 1099511628211ull; };
    const uint32_t size[2] = {d.width, d.height};
    add(size, sizeof size);
    for (uint32_t y = 0; y < (d.height + 3) / 4; ++y) add(static_cast<const uint8_t*>(lr.bits) + size_t(y) * lr.pitch, size_t(d.width + 3) / 4 * BlockBytes(d.format));
    M<UnlockFn>(tex, kUnlockRect)(tex, 0);
    return hash;
}

// In a picture's own measure (0 to 1): the wheel and the tread on the Humvee's third picture keep their colours ...
constexpr uint64_t kWheels[] = {0xa846d77e0b279c6b, 0x213207e075675d78};
bool OnWheel(float u, float v) {
    const float x = (u - 0.667f) * 256, y = (v - 0.309f) * 256;
    return x * x + y * y < 55 * 55 || (u > 0.875f && v > 0.285f && v < 0.41f);
}
// ... and the periscopes on the driver's hatch, sand on the game's own green Abrams too, get the hatch's.
constexpr uint32_t kHatch[] = {0x02C03BAB, 0x02C03B3D};
bool OnOptics(float u, float v) {
    u *= 256, v *= 256;
    return (u > 59 && u < 68 && v > 51 && v < 76) || (u > 55 && u < 73 && v > 59 && v < 69);
}
uint16_t Olive(uint16_t c) {
    const int r = (c >> 11) * 2, g = c >> 5 & 63, b = (c & 31) * 2;
    if (r < g) return c;
    const int to = (r * 3 + g * 6 + b * 2) * 85 / 1100;
    return static_cast<uint16_t>(((to * 46 + 50) / 100) << 11 | to << 5 | (to * 35 + 50) / 100);
}

uint16_t Green(uint16_t c) {   // sand and brown to olive; what is strongly coloured (lamps) stays
    int r = c >> 11, g = c >> 5 & 63, b = c & 31;
    const int most = std::max({r * 2, g, b * 2}), least = std::min({r * 2, g, b * 2});
    if (most && (most - least) * 100 / most > 60) return c;
    return static_cast<uint16_t>((r * 70 / 100) << 11 | (g * 88 / 100) << 5 | b * 60 / 100);
}
using Colour = uint16_t (*)(uint16_t);
void GreenBlock(uint8_t* p, bool dxt1, Colour other) {
    uint16_t c[2];
    uint32_t index;
    memcpy(c, p, 4), memcpy(&index, p + 4, 4);
    const bool four = !dxt1 || c[0] > c[1];     // DXT1: the order of the two colours says how the other two are made
    uint16_t n[2] = {other(c[0]), other(c[1])};
    if (dxt1 && four && n[0] < n[1]) std::swap(n[0], n[1]), index ^= 0x55555555;
    else if (dxt1 && four && n[0] == n[1]) index = 0;   // (else colour 3 would be clear)
    else if (dxt1 && !four && n[0] > n[1]) std::swap(n[0], n[1]), index ^= ~(index >> 1) & 0x55555555;   // (2 = between, 3 = clear: stay)
    memcpy(p, n, 4), memcpy(p + 4, &index, 4);
}

// A picture of the levels in `fill` (level, row, where to; bytes).
template <class Fill>
void* Make(uint32_t w, uint32_t h, uint32_t levels, uint32_t format, Fill fill) {
    void *dev = *reinterpret_cast<void**>(kDevice), *tex = nullptr;
    const uint32_t block = BlockBytes(format);
    if (!dev || !block || FAILED(M<CreateFn>(dev, kCreateTexture)(dev, w, h, levels, 0, format, kPoolManaged, &tex)) || !tex) return nullptr;
    bool ok = true;
    for (uint32_t l = 0; l < levels && ok; ++l) {
        Locked lr{};
        if (FAILED(M<LockFn>(tex, kLockRect)(tex, l, &lr, nullptr, 0))) { ok = false; break; }
        const uint32_t bytes = (std::max(1u, w >> l) + 3) / 4 * block, rows = (std::max(1u, h >> l) + 3) / 4;
        for (uint32_t y = 0; y < rows && ok; ++y) ok = fill(l, y, static_cast<uint8_t*>(lr.bits) + size_t(y) * lr.pitch, bytes);
        M<UnlockFn>(tex, kUnlockRect)(tex, l);
    }
    if (!ok) Release(tex), tex = nullptr;
    return tex;
}
void* FromFile(uint32_t file) {
    std::string dds;
    const char* own = file == 0xD9AE42BF ? "VHABRAMS_CAMO02.DDS" : file == 0x02C03BAB ? "VHABRAMS_CAMO01.DDS" : nullptr;   // the green of the HD Models pack
    if ((!(own && features::FileOfMod(own, dds)) && !features::GameFile(file, dds)) || dds.size() < 128 || memcmp(dds.data(), "DDS ", 4)) return nullptr;
    const auto at = [&](size_t o) { uint32_t v; memcpy(&v, dds.data() + o, 4); return v; };
    const uint32_t h = at(12), w = at(16), levels = std::clamp(at(28), 1u, 11u), format = at(84);
    if (!w || !h || w > 2048 || h > 2048) return nullptr;
    size_t from = 128;
    return Make(w, h, levels, format, [&](uint32_t, uint32_t, uint8_t* to, uint32_t bytes) {
        if (from + bytes > dds.size()) return false;
        memcpy(to, dds.data() + from, bytes), from += bytes;
        return true;
    });
}
template <class Where>
void* Repaint(void* tex, Colour other, Where where) {   // a copy with other colours where `where` says so
    if (void* larger = features::PackPicture(tex)) tex = larger;
    SurfaceDesc d{};
    if (!Plain(tex, d)) return nullptr;
    const uint32_t levels = M<DWORD(__stdcall*)(void*)>(tex, 13)(tex), block = BlockBytes(d.format);
    Locked lr{};
    uint32_t open = ~0u;
    const auto close = [&] { if (open != ~0u) M<UnlockFn>(tex, kUnlockRect)(tex, open), open = ~0u; };
    void* made = Make(d.width, d.height, levels, d.format, [&](uint32_t l, uint32_t y, uint8_t* to, uint32_t bytes) {
        if (l != open) {
            close();
            if (FAILED(M<LockFn>(tex, kLockRect)(tex, l, &lr, nullptr, kLockReadOnly))) return false;
            open = l;
        }
        memcpy(to, static_cast<const uint8_t*>(lr.bits) + size_t(y) * lr.pitch, bytes);
        const float v = (y + 0.5f) / ((std::max(1u, d.height >> l) + 3) / 4);
        for (uint32_t x = 0; x < bytes; x += block)
            if (where((x / block + 0.5f) / (bytes / block), v)) GreenBlock(to + x + block - 8, block == 8, other);
        return true;
    });
    close();
    return made;
}

void* GreenOf(void* tex, uint64_t picture) {
    const bool wheel = picture == kWheels[0] || picture == kWheels[1];
    return Repaint(tex, Green, [&](float u, float v) { return !wheel || !OnWheel(u, v); });
}
void* OtherOf(uint32_t file) {
    void* tex = FromFile(file);
    if (!tex || (file != kHatch[0] && file != kHatch[1])) return tex;
    void* made = Repaint(tex, Olive, OnOptics);
    if (made) Release(tex);
    return made ? made : tex;
}

void LetGo() {   // the game's pictures; ours too: a pack may have changed
    for (const auto& [tex, k] : g_known)
        if (k.row) Release(tex);
    g_known.clear();
    for (Row& r : g_rows)
        if (r.tex) Release(r.tex), r.tex = nullptr;
}
uint32_t g_drawn = 0;   // the object whose part is being drawn
void __cdecl PartMatrix(uint32_t matrix) {
    g_drawn = *reinterpret_cast<const uint32_t*>(matrix - 0x10C + 0xC0);
    reinterpret_cast<void(__cdecl*)(uint32_t)>(kSetMatrix)(matrix);
}
int SetOfDrawn() {
    for (const Painted& p : g_painted)
        if (p.object == g_drawn) return p.set;
    return 0;
}

// The squad's hats, packs and pouches go with a camouflage uniform (camos.cpp): greener with the green ones, black with the black one.
// They are drawn as parts of the soldier himself; known by their contents too (Texture Resolution high and low).
enum Dye { kDyeGreen = 1, kDyeBlack };
constexpr uint64_t kGear[] = {
    0x07ae3b9ecc669e99, 0x0e2acd13078256ad, 0x14d493172d4daa45, 0x18eb25b152abdc16, 0x1c8907a8baeaad51, 0x2465c33841f4e396,
    0x30b334d1cfebe014, 0x3996370e82219acf, 0x40b12cdf0559c2ac, 0x46d9d00f388c90c4, 0x4ac5e8c424eab51b, 0x4b2af6e359841a01,
    0x51fe47c9986c1199, 0x57c0284585bf1e18, 0x5fcff3b96548e0b3, 0x633d31a797259d88, 0x6e9e3de8a1c0ffcc, 0x7097a2b219c94bfb,
    0x7b468e4b1836837f, 0x7b5df1f12dfe8804, 0x838967e13e869142, 0x8791e7f39a71299f, 0x8fb4bfa32137b4e3, 0x9d51b6204dbe3026,
    0xa2375d184524c634, 0xa3b2df26b898067b, 0xa8eec37e328761b7, 0xb64ae00a57b3b03e, 0xb69ebc12ac91fd9c, 0xb6b2afe15b7e1974,
    0xb95cf8f2a5f18fb3, 0xbafb30ad6f97ba27, 0xbe0a8556672d3ae6, 0xbea6a6c5551ef893, 0xce01a0805262711f, 0xce0d9d0db9ec1d23,
    0xd2beeed11133a2a7, 0xd3e8d8003ddbd62d, 0xd7e1597c1a02f76f, 0xd80d33fc0ffa1937, 0xdabb441454c781e3, 0xde0ed1f504c5f332,
    0xed88a3c0e4136162, 0xf1069d4cdc78ef91, 0xf2f0a2c4207fd003, 0xf44e12f9f674def3, 0xfa743f7007e91980, 0xffb675d04824dbd2};
struct Wearer { uint32_t soldier; int dye; };
Wearer g_wearers[4];
struct Dyed { bool gear; DWORD at; int tries; void* tex[2]; };
std::unordered_map<void*, Dyed> g_dyed;
int g_dyedGeneration = -1;
uint16_t Black(uint16_t c) {
    const int l = ((c >> 11) * 2 * 3 + (c >> 5 & 63) * 6 + (c & 31) * 2) / 11, v = 4 + l * 32 / 100;   // of 63
    return static_cast<uint16_t>(v / 2 << 11 | v << 5 | v / 2);
}
uint16_t Drab(uint16_t c) {   // the green of webbing: mostly by brightness, a little of the old pattern stays
    const int r = (c >> 11) * 2, g = c >> 5 & 63, b = (c & 31) * 2, l = (r * 3 + g * 6 + b * 2) / 11;
    const auto mix = [](int own, int to) { return (own * 25 + to * 60) / 100; };
    return static_cast<uint16_t>(mix(r, l * 78 / 100) / 2 << 11 | mix(g, l * 86 / 100) << 5 | mix(b, l * 56 / 100) / 2);
}
int DyeOfDrawn() {
    for (const Wearer& w : g_wearers)
        if (w.dye && w.soldier == g_drawn) return w.dye;
    return 0;
}
void ForgetDyed() {
    for (auto& [tex, d] : g_dyed) {
        for (void* t : d.tex) if (t) Release(t);
        if (d.gear) Release(tex);
    }
    g_dyed.clear();
}
void* DyedGear(void* tex, int dye) {
    if (g_dyedGeneration != features::ModsGeneration()) g_dyedGeneration = features::ModsGeneration(), ForgetDyed();
    const DWORD now = GetTickCount();
    auto it = g_dyed.find(tex);
    if (it == g_dyed.end()) it = g_dyed.emplace(tex, Dyed{}).first;
    Dyed& d = it->second;
    if (!d.gear) {
        if (d.tries > 5 || (d.tries && now - d.at < 1000)) return tex;   // (one just being loaded: looked at again)
        d.at = now, ++d.tries;
        SurfaceDesc s{};
        if (!Plain(tex, s) || s.width > 128 || s.height > 128) return tex;
        const uint64_t hash = Hash(tex, s);
        if (std::find(std::begin(kGear), std::end(kGear), hash) == std::end(kGear)) return tex;
        AddRef(tex), d.gear = true;
    }
    void*& made = d.tex[dye - 1];
    if (!made) made = Repaint(tex, dye == kDyeBlack ? Black : Drab, [](float, float) { return true; });
    return made ? made : tex;
}
Row* RowOf(void* tex) {
    const DWORD now = GetTickCount();
    auto it = g_known.find(tex);
    if (it != g_known.end() && (it->second.row || it->second.tries > 5 || now - it->second.at < 1000)) return it->second.row;
    Known& k = it != g_known.end() ? it->second : g_known[tex];   // (one just being loaded: looked at again)
    k.at = now, ++k.tries;
    SurfaceDesc d{};
    if (!Plain(tex, d)) return nullptr;
    const uint64_t hash = Hash(tex, d);
    for (Row& r : g_rows)
        if (r.from == hash) return AddRef(tex), k.row = &r;
    return nullptr;
}
void* __cdecl Exchange(void* tex) {
    if (const int dye = tex ? DyeOfDrawn() : 0) return DyedGear(tex, dye);
    const int set = tex ? SetOfDrawn() : 0;
    if (!set) return tex;
    if (g_generation != features::ModsGeneration()) g_generation = features::ModsGeneration(), LetGo();
    Row* r = RowOf(tex);
    if (!r || r->set != set) return tex;
    if (!r->tex) {
        r->tex = r->file ? OtherOf(r->file) : GreenOf(tex, r->from);
        dslog::Write(r->tex ? "Paint: set %d, picture %08X ready" : "[fail] Paint: set %d, picture %08X", set, r->file);
        if (!r->tex) return g_known[tex].row = nullptr, g_known[tex].tries = 99, Release(tex), tex;
    }
    return r->tex;
}
std::unordered_map<const void*, uint32_t> g_queued;   // an entry of the queue -> the painted vehicle it belongs to
void __cdecl NoteQueued(const void* entry) {
    if (SetOfDrawn() || DyeOfDrawn()) g_queued[entry] = g_drawn;
    else if (!g_queued.empty()) g_queued.erase(entry);
}
void __cdecl FromQueue(const void* entry) {
    const auto it = g_queued.find(entry);
    g_drawn = it == g_queued.end() ? 0 : it->second;
}
__declspec(naked) void QueueStub() {   // ecx = the queue, [esp + 4] = where in it, [esp + 8] = the entry
    __asm {
        cmp g_paintOn, 0
        je plain
        push ecx
        push dword ptr [esp + 0xC]
        call NoteQueued
        add esp, 4
        pop ecx
    plain:
        push esi
        mov esi, [esp + 0xC]
        push kQueueOn
        ret
    }
}
__declspec(naked) void QueuedStub() {   // esi = the entry whose turn it is
    __asm {
        cmp g_paintOn, 0
        je plain
        push esi
        call FromQueue
        add esp, 4
    plain:
        mov eax, [esi]
        cmp eax, 0xB
        push kQueuedOn
        ret
    }
}
__declspec(naked) void BindStub() {   // ecx = renderer, [esp + 4] = stage, [esp + 8] = texture
    __asm {
        cmp g_paintOn, 0
        je plain
        push ecx
        push dword ptr [esp + 0xC]
        call Exchange
        add esp, 4
        pop ecx
        mov dword ptr [esp + 8], eax
    plain:
        push ebx
        push esi
        mov esi, ecx
        push edi
        push kBindOn
        ret
    }
}

// game.paint(vehicle, set) -> true if it is one of the scene's; set 0 = as the game paints it
int LuaPaint(lua_State* L) {
    const int id = static_cast<int>(luaL_checkinteger(L, 1)), set = static_cast<int>(luaL_optinteger(L, 2, 0));
    luaL_argcheck(L, set >= 0 && set < kSets, 2, "no such paint");
    void* manager = *reinterpret_cast<void**>(0x63C9A0);
    const uint32_t object = manager ? reinterpret_cast<uint32_t(__thiscall*)(void*, int)>(0x4CA660)(manager, id) : 0;
    if (object) {
        std::erase_if(g_painted, [&](const Painted& p) { return p.object == object; });
        if (set) g_painted.push_back({object, set});
        g_paintOn = !g_painted.empty() || std::any_of(std::begin(g_wearers), std::end(g_wearers), [](const Wearer& w) { return w.dye != 0; });
    }
    lua_pushboolean(L, object != 0);
    return 1;
}
}  // namespace

void features::RegisterPaintFunctions(lua_State* L) {
    lua_pushcfunction(L, LuaPaint);
    lua_setfield(L, -2, "paint");
}
// Each frame: who of the squad wears which.
void features::OnFrameGear() {
    int n = 0;
    Wearer now[4]{};
    const auto* mgr = *reinterpret_cast<const uint8_t* const*>(0x63C9A0);
    const uint8_t team = *reinterpret_cast<const uint8_t*>(0x5F9B94);
    const auto* lists = mgr && team < mgr[0x10] && 1 < mgr[0x11] ? *reinterpret_cast<const uintptr_t* const*>(mgr + 4) : nullptr;
    for (uintptr_t s = lists ? lists[team * mgr[0x11] + 1] : 0; s && n < 4; s = *reinterpret_cast<const uintptr_t*>(s + 0x14)) {
        auto* soldier = reinterpret_cast<uint8_t*>(s);
        const auto* entry = *reinterpret_cast<const uint8_t* const*>(soldier + 0x2A68);
        if (const int dye = entry ? features::CamoDye(reinterpret_cast<const char*>(entry + 4)) : 0) now[n++] = {reinterpret_cast<uint32_t>(soldier), dye};
    }
    if (!n && !g_wearers[0].dye) return;
    memcpy(g_wearers, now, sizeof now);
    g_paintOn = n || !g_painted.empty();
}
void features::ForgetPaints() {
    memset(g_wearers, 0, sizeof g_wearers), ForgetDyed();
    g_painted.clear(), g_queued.clear(), g_paintOn = 0, g_drawn = 0;
    LetGo();
}
void features::ApplyPaint() {
    static bool done = false;
    if (done) return;
    done = true;
    const uint8_t entry[] = {0x53, 0x56, 0x8B, 0xF1, 0x57}, queue[] = {0x56, 0x8B, 0x74, 0x24, 0x0C}, queued[] = {0x8B, 0x06, 0x83, 0xF8, 0x0B};
    const bool ok = patch::HookCall(kSetMatrixSite, reinterpret_cast<const void*>(&PartMatrix), kSetMatrix) && patch::Matches(kBind, entry, sizeof entry) && patch::WriteJump(kBind, reinterpret_cast<const void*>(&BindStub)) &&
                    patch::Matches(kQueue, queue, sizeof queue) && patch::Matches(kQueued, queued, sizeof queued) &&
                    patch::WriteJump(kQueue, reinterpret_cast<const void*>(&QueueStub)) && patch::WriteJump(kQueued, reinterpret_cast<const void*>(&QueuedStub));
    dslog::Write(ok ? "[ok]   Vehicle paints" : "[fail] Vehicle paints: unexpected bytes");
}
