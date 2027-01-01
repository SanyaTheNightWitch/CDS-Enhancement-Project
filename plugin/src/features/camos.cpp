// More uniforms for the squad: camouflage as the SAS and Delta Force wore it, for all four soldiers, on the UNIFORM row of the loadout
// screen. The pictures are painted here from the player's own game files (camopaint.cpp) and kept in the temp folder, so nothing of the
// game's is shipped. Each is a row of its own at the end of the skin tables (mods.cpp, BuildSkins), always the same ones in the same
// order, whether its picture could be made or not: a soldier's look is sent and saved as a number.
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

#include "core/log.h"
#include "core/patch.h"
#include "features/camopaint.h"
#include "features/features.h"

namespace {
using namespace camopaint;
constexpr int kEach = 4;
constexpr char kStamp[] = "1";   // another one when the painting changes: the kept pictures are made anew
const Pattern kOf[2][kEach] = {{kWoodlandDpm, kSand, kOlive, kBlack}, {kChocolateChip, kWoodlandM81, kNightDesert, kBlack}};
const char* const kNames[2][kEach] = {{"SAS WOODLAND", "SAS SAND", "SAS OLIVE", "SAS BLACK"}, {"DELTA DESERT", "DELTA WOODLAND", "DELTA NIGHT", "DELTA BLACK"}};
constexpr int kHero[4] = {1, 4, 2, 3};   // by role (Bradley, Foley, Connors, Jones): the number in the pictures' names

uint32_t U32(const std::string& s, size_t at) { uint32_t v = 0; if (at + 4 <= s.size()) memcpy(&v, s.data() + at, 4); return v; }

// A picture of the game's (DXT1, or 3 / 5: the colours alone).
bool ReadDds(const std::string& file, std::vector<uint8_t>& rgb) {
    if (file.size() < 128 || file.compare(0, 4, "DDS ") != 0 || U32(file, 12) != kSize || U32(file, 16) != kSize || file.compare(84, 3, "DXT") != 0) return false;
    const bool one = file[87] == '1';
    const size_t block = one ? 8 : 16;
    if (file.size() < 128 + kSize / 4 * (kSize / 4) * block) return false;
    rgb.assign(kSize * kSize * 3, 0);
    for (int by = 0; by < kSize / 4; ++by)
        for (int bx = 0; bx < kSize / 4; ++bx) {
            const auto* b = reinterpret_cast<const uint8_t*>(file.data()) + 128 + (static_cast<size_t>(by) * (kSize / 4) + bx) * block + (one ? 0 : 8);
            const int c0 = b[0] | b[1] << 8, c1 = b[2] | b[3] << 8;
            int c[4][3];
            for (int k = 0; k < 2; ++k) {
                const int v = k ? c1 : c0;
                c[k][0] = (v >> 11) * 255 / 31, c[k][1] = (v >> 5 & 63) * 255 / 63, c[k][2] = (v & 31) * 255 / 31;
            }
            for (int k = 0; k < 3; ++k) {
                const bool four = !one || c0 > c1;
                c[2][k] = four ? (2 * c[0][k] + c[1][k]) / 3 : (c[0][k] + c[1][k]) / 2;
                c[3][k] = four ? (c[0][k] + 2 * c[1][k]) / 3 : 0;
            }
            const uint32_t bits = b[4] | b[5] << 8 | b[6] << 16 | static_cast<uint32_t>(b[7]) << 24;
            for (int i = 0; i < 16; ++i)
                for (int k = 0; k < 3; ++k) rgb[((static_cast<size_t>(by) * 4 + i / 4) * kSize + bx * 4 + i % 4) * 3 + k] = static_cast<uint8_t>(c[bits >> (2 * i) & 3][k]);
        }
    return true;
}

// The soldier's relief (32 bits, half the size): x and y of each point, from the top.
std::vector<uint8_t> ReadFolds(const std::string& tga) {
    constexpr size_t kHalf = kSize / 2;
    std::vector<uint8_t> out;
    if (tga.size() < 18 || tga[2] != 2 || tga[16] != 32) return out;
    const size_t from = 18 + static_cast<uint8_t>(tga[0]);
    const auto side = [&](int at) { return static_cast<uint8_t>(tga[at]) | static_cast<uint8_t>(tga[at + 1]) << 8; };
    if (side(12) != static_cast<int>(kHalf) || side(14) != static_cast<int>(kHalf) || tga.size() < from + kHalf * kHalf * 4) return out;
    const bool top = tga[17] & 0x20;
    out.resize(kHalf * kHalf * 2);
    for (size_t y = 0; y < kHalf; ++y)
        for (size_t x = 0; x < kHalf; ++x) {
            const char* p = tga.data() + from + ((top ? y : kHalf - 1 - y) * kHalf + x) * 4;
            out[(y * kHalf + x) * 2] = static_cast<uint8_t>(p[2]), out[(y * kHalf + x) * 2 + 1] = static_cast<uint8_t>(p[1]);
        }
    return out;
}

// One block of 4 x 4 points as DXT1: the two colours lie along the block's main direction, then are fitted once more to who uses them.
void Block(const float px[16][3], uint8_t* out) {
    float mid[3] = {}, cov[6] = {};
    for (int i = 0; i < 16; ++i) for (int k = 0; k < 3; ++k) mid[k] += px[i][k] / 16;
    for (int i = 0; i < 16; ++i) {
        const float r = px[i][0] - mid[0], g = px[i][1] - mid[1], b = px[i][2] - mid[2];
        cov[0] += r * r, cov[1] += r * g, cov[2] += r * b, cov[3] += g * g, cov[4] += g * b, cov[5] += b * b;
    }
    float ax[3] = {1, 1, 1};
    for (int n = 0; n < 6; ++n) {
        const float v[3] = {cov[0] * ax[0] + cov[1] * ax[1] + cov[2] * ax[2], cov[1] * ax[0] + cov[3] * ax[1] + cov[4] * ax[2], cov[2] * ax[0] + cov[4] * ax[1] + cov[5] * ax[2]};
        const float top = std::max({std::fabs(v[0]), std::fabs(v[1]), std::fabs(v[2]), 1e-6f});
        for (int k = 0; k < 3; ++k) ax[k] = v[k] / top;
    }
    const float len = ax[0] * ax[0] + ax[1] * ax[1] + ax[2] * ax[2];
    float lo = 1e9f, hi = -1e9f;
    for (int i = 0; i < 16; ++i) {
        float t = 0;
        for (int k = 0; k < 3; ++k) t += (px[i][k] - mid[k]) * ax[k] / std::max(len, 1e-6f);
        lo = std::min(lo, t), hi = std::max(hi, t);
    }
    float end[2][3];
    for (int k = 0; k < 3; ++k) end[0][k] = mid[k] + ax[k] * hi, end[1][k] = mid[k] + ax[k] * lo;
    int code[2] = {};
    uint32_t bits = 0;
    for (int round = 0; round < 2; ++round) {
        float c[4][3];
        for (int e = 0; e < 2; ++e) {
            const auto q = [&](int k, int top) { return std::clamp(static_cast<int>(end[e][k] * top / 255 + 0.5f), 0, top); };
            code[e] = q(0, 31) << 11 | q(1, 63) << 5 | q(2, 31);
        }
        if (code[0] < code[1]) std::swap(code[0], code[1]);
        for (int e = 0; e < 2; ++e) c[e][0] = (code[e] >> 11) * 255 / 31.0f, c[e][1] = (code[e] >> 5 & 63) * 255 / 63.0f, c[e][2] = (code[e] & 31) * 255 / 31.0f;
        for (int k = 0; k < 3; ++k) c[2][k] = (2 * c[0][k] + c[1][k]) / 3, c[3][k] = (c[0][k] + 2 * c[1][k]) / 3;
        static const float kShare[4] = {1, 0, 2 / 3.0f, 1 / 3.0f};
        float aa = 0, ab = 0, bb = 0, as[3] = {}, bs[3] = {};
        bits = 0;
        for (int i = 0; i < 16; ++i) {
            int best = 0;
            float least = 1e9f;
            for (int n = 0; n < (code[0] == code[1] ? 1 : 4); ++n) {
                const float r = px[i][0] - c[n][0], g = px[i][1] - c[n][1], b = px[i][2] - c[n][2], d = r * r + 2 * g * g + b * b;
                if (d < least) least = d, best = n;
            }
            bits |= static_cast<uint32_t>(best) << (2 * i);
            const float a = kShare[best], b = 1 - a;
            aa += a * a, ab += a * b, bb += b * b;
            for (int k = 0; k < 3; ++k) as[k] += a * px[i][k], bs[k] += b * px[i][k];
        }
        const float det = aa * bb - ab * ab;
        if (round || std::fabs(det) < 1e-4f) break;
        for (int k = 0; k < 3; ++k) end[0][k] = (as[k] * bb - bs[k] * ab) / det, end[1][k] = (bs[k] * aa - as[k] * ab) / det;
    }
    const uint32_t two = static_cast<uint32_t>(code[0]) | static_cast<uint32_t>(code[1]) << 16;
    memcpy(out, &two, 4), memcpy(out + 4, &bits, 4);
}

constexpr size_t kFileSize = 128 + kSize * kSize / 2;
bool WriteDds(const std::string& path, const std::string& header, const std::vector<uint8_t>& rgb) {   // as the game's own: DXT1, one size
    std::string out = header;
    out.resize(kFileSize);
    for (int by = 0; by < kSize / 4; ++by)
        for (int bx = 0; bx < kSize / 4; ++bx) {
            float px[16][3];
            for (int i = 0; i < 16; ++i)
                for (int k = 0; k < 3; ++k) px[i][k] = rgb[((static_cast<size_t>(by) * 4 + i / 4) * kSize + bx * 4 + i % 4) * 3 + k];
            Block(px, reinterpret_cast<uint8_t*>(&out[128 + (static_cast<size_t>(by) * (kSize / 4) + bx) * 8]));
        }
    const std::string part = path + "." + std::to_string(GetCurrentProcessId());   // two games may start at once
    HANDLE f = CreateFileA(part.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    const bool ok = WriteFile(f, out.data(), static_cast<DWORD>(out.size()), &written, nullptr) && written == out.size();
    CloseHandle(f);
    if (ok && MoveFileExA(part.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) return true;
    DeleteFileA(part.c_str());
    return ok && GetFileAttributesA(path.c_str()) != INVALID_FILE_ATTRIBUTES;   // the other one has it open: his is as good
}

std::string Header() {
    std::string h(128, '\0');
    const auto put = [&](size_t at, uint32_t v) { memcpy(&h[at], &v, 4); };
    memcpy(&h[0], "DDS ", 4), put(4, 124), put(8, 0x81007), put(12, kSize), put(16, kSize), put(20, kSize * kSize / 2);
    put(76, 32), put(80, 4), memcpy(&h[84], "DXT1", 4), put(108, 0x1000);
    return h;
}

bool Whole(const std::string& path) {
    WIN32_FILE_ATTRIBUTE_DATA d{};
    return GetFileAttributesExA(path.c_str(), GetFileExInfoStandard, &d) && d.nFileSizeLow == kFileSize;
}
}  // namespace

std::vector<features::Camo> features::MakeCamos(const std::string& dir, bool (*read)(const std::string&, std::string&)) {
    std::vector<Camo> out;
    struct Job { std::string skin, folds; int layout; std::vector<std::pair<Pattern, std::string>> make; };
    std::vector<Job> jobs;
    CreateDirectoryA(dir.c_str(), nullptr);
    for (int side = 0; side < 2; ++side)
        for (int role = 0; role < 4; ++role) {
            const int hero = kHero[role];
            const std::string name = "Hero0" + std::to_string(hero), tail = side ? "_US_01" : "_UK_01";
            Job job;
            job.layout = side ? hero : hero > 2 ? 5 : 0;
            for (int k = 0; k < kEach; ++k) {
                const std::string texture = "DSCamo" + std::string(kStamp) + "_" + std::to_string(hero) + (side ? "_US_" : "_UK_") + std::to_string(k);
                const std::string path = dir + "\\" + texture + ".dds";
                out.push_back({side, role, k, texture, path, kNames[side][k]});
                if (!Whole(path)) job.make.push_back({kOf[side][k], path});
            }
            if (job.make.empty()) continue;
            if (!read(name + tail + ".dds", job.skin)) dslog::Write("[fail] Uniforms: %s%s not found", name.c_str(), tail.c_str());
            read(name + "BUMP" + tail + ".tga", job.folds);
            jobs.push_back(std::move(job));
        }
    if (jobs.empty()) return out;
    const DWORD t0 = GetTickCount();
    std::vector<std::thread> threads;
    for (Job& job : jobs)
        threads.emplace_back([&job] {
            std::vector<uint8_t> rgb;
            if (!ReadDds(job.skin, rgb)) return dslog::Write("[fail] Uniforms: a soldier's picture can't be read (%zu bytes)", job.skin.size());
            const std::vector<uint8_t> folds = ReadFolds(job.folds);
            for (auto& [pattern, path] : job.make) {
                std::vector<uint8_t> painted = rgb;
                Paint(painted, folds, job.layout, pattern);
                if (!WriteDds(path, Header(), painted)) dslog::Write("[fail] Uniforms: can't write %s", path.c_str());
            }
        });
    for (std::thread& t : threads) t.join();
    dslog::Write("Uniforms: camouflage painted for %zu soldiers in %lu ms", jobs.size(), GetTickCount() - t0);
    return out;
}

// A dead soldier's successor is the next one of the table (0x458710). Ours are the same four men again: after one of them comes the
// first other soldier, and nobody comes after the game's last.
namespace {
constexpr uint32_t kSuccessor = 0x458710, kTable = 0x619848, kCount = 0x6193A8, kEntry = 0x5C;
bool Ours(const uint8_t* entry) { return _strnicmp(reinterpret_cast<const char*>(entry + 4), "DSCamo", 6) == 0; }
void* __cdecl Successor(const uint8_t* entry, int role) {
    const int k = *reinterpret_cast<const int*>(0x60ED1C) * 4 + role, n = reinterpret_cast<const int*>(kCount)[k];
    uint8_t* table = reinterpret_cast<uint8_t* const*>(kTable)[k];
    if (entry && Ours(entry)) return n > 1 && !Ours(table + kEntry) ? table + kEntry : nullptr;
    for (int i = 0; i + 1 < n; ++i)
        if (table + i * kEntry == entry) return Ours(table + (i + 1) * kEntry) ? nullptr : table + (i + 1) * kEntry;
    return nullptr;
}
}  // namespace
int features::CamoDye(const char* texture) {   // what his hat, pack and pouches need: 0 as they are, 1 green, 2 black (paint.cpp)
    const size_t len = strlen(texture);
    if (_strnicmp(texture, "DSCamo", 6) != 0 || len < 5) return 0;
    const int k = texture[len - 1] - '0';
    if (k < 0 || k >= kEach) return 0;
    const Pattern p = kOf[_strnicmp(texture + len - 4, "US", 2) == 0][k];
    return p == kBlack ? 2 : p == kSand || p == kChocolateChip ? 0 : 1;
}
void features::ApplyCamos() {
    const uint8_t entry[] = {0x8B, 0x4C, 0x24, 0x08, 0x8B, 0x15, 0x1C, 0xED, 0x60, 0x00};
    if (!patch::Matches(kSuccessor, entry, sizeof entry) || !patch::WriteJump(kSuccessor, reinterpret_cast<const void*>(&Successor)))
        dslog::Write("[fail] Uniforms: a dead soldier's successor");
}
