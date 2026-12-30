// The player's own field of view: one on foot, one in vehicles (degrees up and down, as the game counts; its own is 70 for both).
//
// Each camera has a field of view at +0x110 (stride 0x1D8 from [0x63C9D8]; set 0x4D5860, read 0x4D83D0). The game sets a player's own
// only for aiming (0x44DA9x: scopes, binoculars, 50 for mounted guns; zoomed by 0x44D3A0) and puts 70 back when that ends (0x44DC70),
// but not if his view had left the aim meanwhile (player object +8 is no longer 2: a film, say): then the zoom stayed in the normal view.
// The stored value also sets how fast an aim turns (0x44F7B8), so it is part of what all PCs must have alike: it is never touched here.
// Only the picture is drawn with another one (Projection in splitscreen.cpp). In the normal view a left-over zoom doesn't count.
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "core/log.h"
#include "features/features.h"

namespace {
constexpr uint32_t kCameras = 0x63C9D8, kBlocks = 0x60F5B8, kBlockSize = 0x478, kPlayer = 0x40A280;
constexpr float kGames = 70.0f, kScope = 35.0f, kRad = 0.017453292f, kEase = 9.0f;   // 1/s
constexpr const char* kNames[2] = {"FovOnFoot", "FovInVehicles"};
int g_fov[2] = {0, 0};

void Load() {
    if (g_fov[0]) return;
    for (int i = 0; i < 2; ++i) {
        uint32_t v = 0;
        g_fov[i] = keep::Get(kNames[i], v) && v >= static_cast<uint32_t>(features::kFovLow) && v <= static_cast<uint32_t>(features::kFovHigh) ? static_cast<int>(v) : features::kFovNormal;
    }
#ifndef DS_DIST
    if (const char* test = testenv("DS_FOV")) sscanf_s(test, "%d,%d", &g_fov[0], &g_fov[1]);   // tests: "<on foot>,<in vehicles>", not kept
#endif
}
template <class T>
T At(const void* base, uint32_t offset) { return *reinterpret_cast<const T*>(static_cast<const uint8_t*>(base) + offset); }
}  // namespace

int features::Fov(int which) { return Load(), g_fov[which]; }
void features::StepFov(int which, int step) {
    Load();
    const int v = std::clamp(g_fov[which] + step * kFovStep, kFovLow, kFovHigh);
    if (v == g_fov[which]) return;
    g_fov[which] = v;
    keep::Set(kNames[which], v);
    dslog::Write("Field of view: %s %d", which ? "in vehicles" : "on foot", v);
}

float features::ViewFov(float fov) {
    const auto* cameras = *reinterpret_cast<const uint8_t* const*>(kCameras);
    if (!cameras) return fov;
    const int players = std::clamp(std::max(NetPlayers(), SplitScreenPlayers()), 1, 4), shown = At<int>(cameras, 0xEEE8);
    int viewer = 0;
    while (viewer < players && At<int>(cameras, 0xEC0C + viewer * 4) != shown) ++viewer;
    if (viewer == players) return fov;                                      // a film's camera
    const auto* player = reinterpret_cast<const uint8_t*(__cdecl*)(int)>(kPlayer)(viewer);
    const auto* block = reinterpret_cast<const uint8_t*>(kBlocks + viewer * kBlockSize);
    const auto* soldier = At<const uint8_t*>(block, 0x310);
    if (!player || At<int>(player, 4) != shown) return fov;                 // a film, the overview, the menu's scene: not through his own camera
    const int view = At<int>(player, 8);                                    // 1 = his normal view, 2 = aiming
    const bool riding = soldier && At<void*>(soldier, 0x267C);
    Load();

    struct Shown { float now; ULONGLONG at; };                              // from foot to vehicle and back: not at once
    static Shown each[4] = {};
    Shown& s = each[viewer];
    const ULONGLONG time = GetTickCount64();
    const float want = static_cast<float>(g_fov[riding && !Flying(viewer)]), gone = static_cast<float>(time - s.at) / 1000.0f;
    s.now = !s.at || gone > 0.5f ? want : s.now + (want - s.now) * (1.0f - std::exp(-kEase * gone));
    if (std::fabs(want - s.now) < 0.05f) s.now = want;
    s.at = time;

    float out = fov;
    if (view == 1 || Flying(viewer)) out = s.now;
    else if (view == 2 && fov > 1.0f && fov < 170.0f) {                      // a scope magnifies as it always did; in between a part of the choice
        const float part = std::clamp((fov - kScope) / (kGames - kScope), 0.0f, 1.0f);
        const float ratio = 1.0f + (std::tan(s.now * 0.5f * kRad) / std::tan(kGames * 0.5f * kRad) - 1.0f) * part;
        out = 2.0f * std::atan(std::tan(fov * 0.5f * kRad) * ratio) / kRad;
    }
#ifndef DS_DIST
    static const bool old = testenv("DS_FOVOLD") != nullptr;                 // tests: as it was before
    if (old) out = fov;
    static float was[4][2] = {};
    static int mode[4] = {-1, -1, -1, -1}, told = 0;
    if (testenv("DS_FOVLOG") && viewer == std::max(0, NetPlayer()) && told < 400 && (was[viewer][0] != fov || std::fabs(was[viewer][1] - out) > 0.5f || mode[viewer] != view * 2 + riding))
        ++told, was[viewer][0] = fov, was[viewer][1] = out, mode[viewer] = view * 2 + riding,
        dslog::Write("Fov: player %d view %d mode %d %s%s, the game's %.1f, shown %.1f", viewer + 1, view, At<int>(block, 0x318), riding ? "riding" : "on foot", view == 1 && fov != kGames ? " LEFT OVER" : "", fov, out);
#endif
    return out;
}
