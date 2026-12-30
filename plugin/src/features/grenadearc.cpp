// Grenade arcs (trainer, CHEATS page; each player's own, off to begin with): the fire button held with a grenade in hand doesn't throw
// but shows where it would fly and land; letting go throws it exactly there.
//
// The game knows no holding: the press pulls the "trigger" (weapon +0x64), and its rules go from preparing to throwing in the same frame
// (0x4278B0, soldier +0x2688: 5 preparing, 6 throwing, 7 thrown, 0x19 throwing while crawling); at frame 9 of the animation 0x4A1470 makes
// the grenade. So the press is kept from it (MayFire, in the player's own fire code 0x429B40, which the computer's men never come by) and
// given to it when the button is let go. The game's flight is a plain formula (0x4F38E0), so it can be said beforehand.
//
// Online everything here goes by the players' inputs (each one's switch travels in them: kArcs) and the game's memory, alike on every PC; the arcs of all are worked out everywhere
// (the collision query counts its calls), each PC draws its own player's.
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "core/env.h"
#include "core/log.h"
#include "core/patch.h"
#include "features/features.h"
#include "features/overlay.h"

namespace {
constexpr uint32_t kBlocks = 0x60F5B8, kBlockSize = 0x478, kClock = 0x63C954, kWorld = 0x63C948, kFrontEndState = 0x617C18;
constexpr uint32_t kMayFireSite = 0x429C5C, kMayFire = 0x44B140, kMakeSite = 0x4A179D, kMake = 0x4F3FE0;
constexpr float kDeg = 57.2957795f, kGravity = 981.0f, kStep = 0.05f;
constexpr float kLift = 20.0f, kLowest = -60.0f, kHighest = 60.0f;   // degrees above where he looks; the limits
constexpr float kFuse = 3.0f, kSmokeShown = 4.0f;                    // s: a grenade goes off after that, wherever it is (0x4A17D9)
constexpr uint32_t kWaitMost = 1500, kGap = 500;                     // ms

struct Vec { float x, y, z; };
template <class T>
T& At(void* base, uint32_t offset) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(base) + offset); }
template <class R, class... A>
R Virt(void* obj, uint32_t slot, A... a) { return reinterpret_cast<R(__thiscall*)(void*, A...)>(At<void**>(obj, 0)[slot / 4])(obj, a...); }

struct Hold {
    bool on, wait, deaf;          // held; let go, he throws as soon as he can; called off: nothing until the button was let go once
    uint8_t *soldier, *weapon;
    uint32_t last, since;
    float yaw, up;
} g_hold[4];
struct Throw {                    // let go: the next grenade this man makes flies there, whatever his player does meanwhile
    bool on, lands;
    uint8_t* soldier;
    uint32_t since;
    float yaw, up;
    Vec end;
} g_throw[4];
struct Arc {
    Vec at[96];
    int count;
    bool lands;
    uint32_t when;
} g_arc[4];

uint32_t Now() { return At<uint32_t>(*reinterpret_cast<uint8_t**>(kClock), 0x10); }
void Release(uint8_t* weapon, uint8_t* soldier) { reinterpret_cast<void(__thiscall*)(void*, void*)>(0x4A4A30)(weapon, soldier); }
void CallOff(Hold& h, bool down) {
#ifndef DS_DIST
    if (h.on || h.wait) dslog::Write("Grenade arc: player %d's throw called off (button %s)", static_cast<int>(&h - g_hold) + 1, down ? "down" : "up");
#endif
    if (h.wait) g_throw[&h - g_hold].on = false;
    h.on = h.wait = false, h.deaf = down;
}

// Where a grenade let go now would go: along his arm (0x4A1470), a little higher.
void Angles(uint8_t* soldier, float& yaw, float& up) {
    Vec body{};
    reinterpret_cast<void(__thiscall*)(void*, Vec*)>(0x4C9A40)(soldier, &body);
    yaw = body.y + At<float>(soldier, 0x32C);
    float lift = kLift;
#ifndef DS_DIST
    if (testenv("DS_NADE") && atoi(testenv("DS_NADE")) > 0) lift += static_cast<float>(Now() / 4000 % 5) * 15.0f - 25.0f;
#endif
    up = std::clamp(lift - body.x - At<float>(soldier, 0x328), kLowest, kHighest);
}

void Work(int player, Hold& h) {
    Arc& arc = g_arc[player];
    arc = {}, arc.when = Now();
    void* world = *reinterpret_cast<void**>(kWorld);
    if (!world) return;
    const auto* def = At<uint8_t*>(h.weapon, 0x24);
    const float speed = At<float>(const_cast<uint8_t*>(def), 0xE8), yaw = h.yaw / kDeg, up = h.up / kDeg;
    const float side = std::sin(yaw) * std::cos(up) * speed, ahead = std::cos(yaw) * std::cos(up) * speed, climb = std::sin(up) * speed;
    Vec from{};
    reinterpret_cast<void(__thiscall*)(void*, int, Vec*)>(0x42EA70)(h.soldier, 4, &from);
    void* zone = reinterpret_cast<void*(__cdecl*)(void*, Vec*)>(0x4A27C0)(h.soldier, &from);
    const int most = static_cast<int>((At<int>(const_cast<uint8_t*>(def), 0xC0) == 7 ? kFuse : kSmokeShown) / kStep + 0.5f);
    Vec a = from;
    arc.at[arc.count++] = a;
    for (int i = 1; i <= most && arc.count < static_cast<int>(std::size(arc.at)); ++i) {
        const float t = i * kStep;
        Vec b{from.x + side * t, from.y + (climb - 0.5f * kGravity * t) * t, from.z + ahead * t}, hit = b;
        uint8_t* what = nullptr;
        void* next = zone;
        const int free = reinterpret_cast<int(__thiscall*)(void*, void*, Vec*, Vec*, uint32_t, Vec*, void*, void*)>(0x4DBE10)(world, zone, &a, &b, 0x5C08, &hit, &what, &next);
        if (!free && !(what && At<uint8_t*>(what, 0xA8) == h.soldier)) {
            arc.at[arc.count++] = hit, arc.lands = true;
            break;
        }
        arc.at[arc.count++] = b, a = b;
        if (next) zone = next;
    }
}

#ifndef DS_DIST
// Tests: DS_NADE=<class>: every player takes his grenades (7, 11: smoke) in hand, holds for 2 of every 4 s and lets go, a little higher each time.
int g_testing = -1;
bool TestDown(uint8_t* soldier, bool down) {
    if (g_testing < 0) g_testing = testenv("DS_NADE") ? atoi(testenv("DS_NADE")) : 0;
    if (!g_testing || !soldier || At<void*>(soldier, 0x267C)) return down;
    auto** inv = At<uint8_t**>(soldier, 0x26B8);
    for (int i = 0; inv && i < 25; ++i) {
        if (!inv[i] || At<int>(inv[i], 4) != 6) continue;
        const int* def = At<int*>(inv[i], 0x24);
        if (!def || def[0] != 5 || def[0xC0 / 4] != std::abs(g_testing)) continue;
        At<int>(inv[i], 0x54) = 3;
        if (At<uint8_t*>(soldier, 0x26B0) != inv[i]) reinterpret_cast<void(__thiscall*)(void*, void*, int)>(0x42EC10)(soldier, inv[i], 1);
        break;
    }
    static const bool old = testenv("DS_NADEOLD") != nullptr;   // as the game does it: the press throws
    if (g_testing < 0 && g_testing != -1) return down;   // -7, -11: only in hand, the rest is the player's
    const bool now = Now() % 4000 < 2000;
    if (old && now) Virt<void>(At<uint8_t*>(soldier, 0x26B0), 0x3C, static_cast<void*>(soldier));
    return now;
}
#endif
int __fastcall MayFire(uint8_t* block) {
    const int may = At<int>(block, 0x34);                  // all the original does
    const uint32_t place = reinterpret_cast<uint32_t>(block) - kBlocks;
    if (place >= 4 * kBlockSize || place % kBlockSize) return may;
    const int player = static_cast<int>(place / kBlockSize);
    Hold& h = g_hold[player];
    bool down = At<uint32_t>(block, 0x84) & 4;
    auto* soldier = At<uint8_t*>(block, 0x310);
#ifndef DS_DIST
    if (may) down = TestDown(soldier, down);
    if (testenv("DS_NADEOLD") && may && soldier) {
        static uint32_t said = 0;
        if (Now() - said > 500) said = Now(), dslog::Write("Old grenade: state %d, feet %.0f %.0f", At<int>(soldier, 0x2688), At<float>(soldier, 0x30), At<float>(soldier, 0x38));
        if (!down) Release(Virt<uint8_t*>(soldier, 0x74), soldier);
        return 0;
    }
#endif
    auto* weapon = soldier ? Virt<uint8_t*>(soldier, 0x74) : nullptr;
    const auto* def = weapon ? At<uint8_t*>(weapon, 0x24) : nullptr;
    const int* kind = reinterpret_cast<const int*>(def);
    const bool grenade = def && kind[0] == 5 && (kind[0xC0 / 4] == 7 || kind[0xC0 / 4] == 11);
    if (!may || !grenade || !features::GrenadeArcs(player) || At<void*>(soldier, 0x267C) || At<float>(soldier, 0x54) <= 0.0f) {
        if (h.on || h.wait) CallOff(h, down);
        if (!down) h.deaf = false;
        if (!h.deaf) return may;
        if (weapon) Release(weapon, soldier);              // (switched off, or another weapon, with the button still down)
        return 0;
    }
    const uint32_t now = Now();
    if ((h.on || h.wait) && (h.weapon != weapon || h.soldier != soldier || now - h.last > kGap)) CallOff(h, down);
    // (alone, the loadout screen and a script's film take his devices away: that looks like letting go, too)
    if (features::NetHandsOff(player) || features::NetNoThrow(player) || (features::NetPlayers() < 2 && !(At<uint32_t>(block, 0x38) & 3))) CallOff(h, true);
    h.last = now, h.weapon = weapon, h.soldier = soldier;
    const int state = At<int>(soldier, 0x2688);
    if (h.deaf || (state >= 5 && state <= 7) || state == 0x19) {
        h.on = h.wait = false;                             // (under way: g_throw stays)
        if (!down) h.deaf = false;
        Release(weapon, soldier);
        return 0;
    }
    if (down) {
        if (At<int>(weapon, 0x54) <= 0) return may;        // none left: as always
        h.on = true, h.wait = false, g_throw[player].on = false;
        Release(weapon, soldier);
        At<uint32_t>(soldier, 0x2A10) = now;               // the arm up, as when he has just thrown (rule 4, 0x4274D0)
        Angles(soldier, h.yaw, h.up);
        Work(player, h);
        return 0;
    }
    if (h.on) {
        h.on = false, h.wait = true, h.since = now, Angles(soldier, h.yaw, h.up);
        const Arc& arc = g_arc[player];
        g_throw[player] = {true, arc.lands, soldier, now, h.yaw, h.up, arc.at[std::max(0, arc.count - 1)]};
    }
    if (h.wait) {
        if (now - h.since > kWaitMost) CallOff(h, false), Release(weapon, soldier);   // he can't (knocked down, a ladder): not seconds later
        else if (Virt<int>(weapon, 0x34, static_cast<void*>(soldier))) Virt<void>(weapon, 0x3C, static_cast<void*>(soldier));
        return 0;
    }
    return may;
}

// His hand comes forward while he throws, and he may walk on: from where the grenade really starts, the way to the same spot (the flatter
// or the steeper of the two, whichever is nearer to what was shown). Nothing found: the angles as they were.
void Towards(const Vec& from, const Vec& to, float speed, float& yaw, float& up) {
    const float dx = to.x - from.x, dz = to.z - from.z, dy = to.y - from.y, d = std::sqrt(dx * dx + dz * dz), v = speed * speed;
    const float root = v * v - kGravity * (kGravity * d * d + 2.0f * dy * v);
    if (d < 150.0f || root < 0.0f) return;
    float best = 1000.0f;
    for (const float sign : {-1.0f, 1.0f}) {
        const float e = std::atan((v + sign * std::sqrt(root)) / (kGravity * d)) * kDeg;
        if (std::fabs(e - up) < std::fabs(best - up)) best = e;
    }
    const float turn = std::remainder(std::atan2(dx, dz) * kDeg - yaw, 360.0f);
    if (std::fabs(best - up) > 25.0f || std::fabs(turn) > 25.0f) return;   // (he ran past it)
    yaw += turn, up = best;
}

void* __fastcall Make(void* pool, void*, uint8_t* desc) {
    auto* by = At<uint8_t*>(desc, 0x44);
    for (int p = 0; p < 4; ++p) {
        Throw& h = g_throw[p];
        if (!h.on || h.soldier != by) continue;
        h.on = false;
        if (At<float>(by, 0x54) <= 0.0f || Now() - h.since > 2 * kWaitMost) break;
        if (h.lands) Towards(At<Vec>(desc, 4), h.end, At<float>(desc, 0x20), h.yaw, h.up);
        At<float>(desc, 0x24) = h.yaw, At<float>(desc, 0x28) = h.up;   // (its dice are thrown already: the PCs stay alike)
#ifndef DS_DIST
        const Vec at = At<Vec>(desc, 4), *feet = reinterpret_cast<Vec*>(by + 0x30), &held = g_arc[p].at[0], &end = g_arc[p].at[std::max(0, g_arc[p].count - 1)];
        dslog::Write("Grenade arc: player %d throws, yaw %.1f up %.1f speed %.0f, %u ms after letting go, hand %.0f %.0f %.0f (held: %.0f %.0f %.0f), feet %.0f %.0f %.0f, stance %d; shown to %s at %.0f %.0f %.0f", p + 1, h.yaw, h.up,
                     At<float>(desc, 0x20), Now() - h.since, at.x, at.y, at.z, held.x, held.y, held.z, feet->x, feet->y, feet->z, At<int>(by, 0x348), g_arc[p].lands ? "land" : "go off", end.x, end.y, end.z);
#endif
        break;
    }
    void* made = reinterpret_cast<void*(__thiscall*)(void*, void*)>(kMake)(pool, desc);
#ifndef DS_DIST
    features::NoteGrenade(made);
#endif
    return made;
}

void Quad(float x0, float y0, float x1, float y1, float wide, uint32_t argb) {
    const float dx = x1 - x0, dy = y1 - y0, size = std::sqrt(dx * dx + dy * dy);
    if (size < 0.5f) return;
    const float nx = -dy / size * wide * 0.5f, ny = dx / size * wide * 0.5f;
    const float corners[4][2] = {{x0 + nx, y0 + ny}, {x1 + nx, y1 + ny}, {x0 - nx, y0 - ny}, {x1 - nx, y1 - ny}}, uv[4][2] = {};
    overlay::QueueScreenShape(nullptr, corners, uv, argb);
}
void Line(const Vec& a, const Vec& b, float wide, uint32_t argb) {
    float x0, y0, x1, y1;
    if (features::WorldToScreen(&a.x, x0, y0) && features::WorldToScreen(&b.x, x1, y1)) Quad(x0, y0, x1, y1, wide, argb);
}

void Draw() {
    if (!features::ViewTaken()) return;
    const int me = features::NetPlayers() >= 2 ? features::NetPlayer() : 0;
    if (me < 0 || me > 3 || !g_hold[me].on || features::NoHud() || features::HudHidden() || features::HudUnseen() || *reinterpret_cast<const int*>(kFrontEndState) != 0xE) return;
    const Arc& arc = g_arc[me];
    if (arc.count < 2 || Now() - arc.when > kGap) return;
    const float k = std::max(1.0f, features::ViewHeight() / 600.0f);
    const uint32_t colour = arc.lands ? 0xFFD060 : 0xFF6040;           // it goes off in the air: red
    for (int i = 1; i + 1 < arc.count; ++i) {                          // (not the piece at his hand)
        const Vec &a = arc.at[i], &b = arc.at[i + 1];
        const uint32_t alpha = static_cast<uint32_t>(std::min(230, 90 + i * 14)) << 24;
        const bool last = i + 2 == arc.count;
        const Vec part{a.x + (b.x - a.x) * 0.6f, a.y + (b.y - a.y) * 0.6f, a.z + (b.z - a.z) * 0.6f};   // dashes
        Line(a, last ? b : part, 2.5f * k, alpha | colour);
    }
    const Vec& end = arc.at[arc.count - 1];
    constexpr int kPieces = 20;
    for (const float r : {70.0f, 12.0f})
        for (int i = 0; i < kPieces; ++i) {
            const float a = i * 6.2831853f / kPieces, b = (i + 1) * 6.2831853f / kPieces;
            Line({end.x + r * std::cos(a), end.y + 4.0f, end.z + r * std::sin(a)}, {end.x + r * std::cos(b), end.y + 4.0f, end.z + r * std::sin(b)}, 3.0f * k, 0xF0000000 | colour);
        }
}
}  // namespace

bool features::GrenadeHeld(const void* soldier) {
    for (int p = 0; p < 4; ++p)      // (only while his player still has him)
        if ((g_hold[p].on || g_hold[p].wait) && g_hold[p].soldier == soldier && *reinterpret_cast<void* const*>(kBlocks + p * kBlockSize + 0x310) == soldier) return true;
    return false;
}
void features::ForgetGrenades(int player) {   // -1: everybody's
    for (int p = 0; p < 4; ++p)
        if (player < 0 || p == player) g_hold[p] = {}, g_throw[p] = {};
}
// Every frame, also in menus: alone, a menu or the free camera calls a throw off (online the inputs say so, NetNoThrow).
void features::OnFrameGrenades() {
#ifndef DS_DIST
    NoteGrenade(nullptr);
#endif
    static uint32_t seen = 0;        // the window lost the focus: every key was let go, but not by him (online: Take in netlink.cpp)
    const bool left = seen != FocusLosses();
    seen = FocusLosses();
    if (NetShared() || (!left && *reinterpret_cast<const int*>(kFrontEndState) == 0xE && (NetPlayers() >= 2 || !FreeCamActive()))) return;
    for (Hold& h : g_hold)
        if (h.on || h.wait) CallOff(h, true);
}
#ifndef DS_DIST
// Tests: where a grenade really goes: its first change of course after it was made.
void features::NoteGrenade(void* made) {
    static uint8_t* one = nullptr;
    static uint32_t start = 0;
    static Vec last{};
    static int said = 0;
    if (made) return (void)(one = static_cast<uint8_t*>(made), start = At<uint32_t>(made, 0x50), last = At<Vec>(made, 0xC), said = 0);
    if (!one) return;
    const Vec now = At<Vec>(one, 0xC);
    if (At<uint32_t>(one, 0x50) != start) {
        const Vec at = At<Vec>(one, 0x28);
        dslog::Write("Grenade: first touch at %.0f %.0f %.0f, %u ms after it was made", at.x, at.y, at.z, At<uint32_t>(one, 0x50) - start);
        one = nullptr;
    } else if (++said > 600) one = nullptr;
    last = now;
}
#endif

bool features::InstallGrenadeArcs() {
    const bool ok = patch::HookCall(kMayFireSite, reinterpret_cast<const void*>(&MayFire), kMayFire) && patch::HookCall(kMakeSite, reinterpret_cast<const void*>(&Make), kMake);
    if (ok) overlay::AddLateDraw(&Draw);
    dslog::Write(ok ? "[ok]   Grenade arcs: ready" : "[fail] Grenade arcs");
    return ok;
}
