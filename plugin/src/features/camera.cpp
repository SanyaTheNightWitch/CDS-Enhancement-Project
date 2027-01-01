// The camera behind a soldier (third person) at walls.
//
// The game puts it at the end of a line from above his shoulders to its place behind him (0x473150, called back for every camera by
// 0x4D5EB0): one thin line (0x4E08E0), cut where it first meets something, each frame anew. So the picture jumped in and out along every
// edge, showed the inside of walls beside the line, and since the view goes from the shortened place to a point half a metre below the
// line's start, it tipped down the more the closer the wall was. Now: five lines with room between them, in at once, out slowly, and the
// view looks where it would without the wall: the point looked at moves along. (The game then takes the mean of six frames of both, 0x4D61FA.)
//
// Aiming and lockstep: every PC works out every player's camera, so nothing here may depend on what one PC alone knows. How far out the
// camera was is read from its own place in the game's memory, not kept here (somebody who joins later gets that with the rest).
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "core/log.h"
#include "core/patch.h"
#include "features/features.h"

namespace {
struct Vec { float x, y, z; };
constexpr uint32_t kPlaceSite = 0x47289E, kPlace = 0x473150;      // thiscall(view, place, look point)
constexpr uint32_t kSweepSite = 0x473762, kSweep = 0x4E08E0;      // thiscall(world, zone, from, way, own model): cuts the way
constexpr uint32_t kReached = 0x63CCF8;                           // how far the sweep came, x 0.95
constexpr uint32_t kCameras = 0x63C9D8, kTimer = 0x63C954;
constexpr float kRoom = 20.0f, kOver = 8.0f, kOut = 1200.0f, kLeast = 12.0f;     // cm kept free around it, and above the ground; cm a second back out; closest

template <class T> T& At(void* p, uint32_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }

uint8_t* g_view = nullptr;      // whose place is being worked out (0x606A68: +4 camera)
Vec g_start{};                  // tests: the line's start, how much of it was free
float g_free = 1;
features::CameraWas g_was{};    // the last six frames of this PC's own player, for the picture only (NetView)
float g_out = 0;                // how far the last sweep let it go
Vec g_shift{};                  // how far the camera was moved off its place

bool Old() {
    static const bool old = testenv("DS_CAMOLD") != nullptr;
    return old;
}

const Vec& PlaceOf(int camera) { return *reinterpret_cast<const Vec*>(*reinterpret_cast<uint8_t**>(kCameras) + camera * 0x1D8 + 0x70); }

// How much of the way from `from` is free (1: all), and how much the game lifts the camera over somebody standing there.
float Sweep(void* world, void* zone, const Vec& from, const Vec& way, void* own, float* lift = nullptr) {
    Vec start = from, cut = way;
    const float length = std::sqrt(way.x * way.x + way.y * way.y + way.z * way.z);
    reinterpret_cast<void(__thiscall*)(void*, void*, Vec*, Vec*, void*)>(kSweep)(world, zone, &start, &cut, own);
    const float cutTo = *reinterpret_cast<const float*>(kReached);
    if (lift) *lift = cut.y - way.y / length * cutTo;
    return cutTo / 0.95f / length;
}

// The game takes the soldier out of the way for this (0x4D0620: +0xC bit 0x10), but not what he carries: a launcher on his shoulder, a long rifle
// on his back stood in his own camera's way, and aiming up and down it caught on them. Children at +0xB4, the next beside it at +0xB8.
struct Carried {
    uint8_t* was[64];
    int n = 0;
    void Hide(uint8_t* model, int depth) {
        for (uint8_t* c = At<uint8_t*>(model, 0xB4); c && n < 64; c = At<uint8_t*>(c, 0xB8)) {
            if (!(At<uint32_t>(c, 0xC) & 0x10)) At<uint32_t>(c, 0xC) |= 0x10, was[n++] = c;
            if (depth < 6) Hide(c, depth + 1);
        }
    }
    explicit Carried(void* model) { if (model) Hide(static_cast<uint8_t*>(model), 0); }
    ~Carried() { while (n) At<uint32_t>(was[--n], 0xC) &= ~0x10u; }
};

void __fastcall Swept(void* world, void*, void* zone, Vec* from, Vec* way, void* own) {
    const float length = std::sqrt(way->x * way->x + way->y * way->y + way->z * way->z);
    g_start = *from, g_out = length * 0.95f;
    if (Old() || !g_view || !(length > 1.0f && length < 1900.0f)) return (void)reinterpret_cast<void(__thiscall*)(void*, void*, Vec*, Vec*, void*)>(kSweep)(world, zone, from, way, own);
    const Carried carried(own);
    const Vec full = *way, dir{way->x / length, way->y / length, way->z / length};
    const float flat = std::sqrt(dir.x * dir.x + dir.z * dir.z);
    const Vec side = flat > 0.01f ? Vec{dir.z / flat * kRoom, 0, -dir.x / flat * kRoom} : Vec{kRoom, 0, 0};
    // The lines go on a little past the place, so that the camera begins to come in where it begins to touch, without a step.
    const float reach = length + kRoom, stay = length * 0.95f;
    float lift = 0, out = stay;
    const auto line = [&](const Vec& a, float room, float* up) {
        const Vec to{dir.x * reach + a.x, dir.y * reach + a.y, dir.z * reach + a.z};
        out = std::min(out, Sweep(world, zone, *from, to, own, up) * reach - room);
    };
    line({0, 0, 0}, kRoom, &lift), line(side, kRoom, nullptr), line({-side.x, 0, -side.z}, kRoom, nullptr), line({0, kRoom, 0}, kRoom, nullptr), line({0, -kOver, 0}, kOver, nullptr);
    const bool blocked = out < stay;
    out = std::max(out, kLeast), g_free = out / length;
    const Vec& was = PlaceOf(At<int>(g_view, 4));
    const float before = std::sqrt((was.x - from->x) * (was.x - from->x) + (was.y - from->y) * (was.y - from->y) + (was.z - from->z) * (was.z - from->z));
    const float dt = reinterpret_cast<float(__thiscall*)(void*)>(0x4BA480)(*reinterpret_cast<void**>(kTimer));
    if (before < length * 1.5f) out = std::min(out, std::max(before, kLeast) + kOut * std::clamp(dt, 0.0f, 0.1f));   // (further off: he was put somewhere else)
    g_out = out;
    *way = {dir.x * out, dir.y * out + (blocked ? 0.0f : lift), dir.z * out};
    const float off = out - length * 0.95f;
    g_shift = {dir.x * off, dir.y * off, dir.z * off};
}

#ifndef DS_DIST
// Tests: DS_CAMWALL=<cm>: every five seconds so far from another wall around the start, the mouse turning on all the time (DS_MOUSE counts).
bool Free(uint8_t* soldier, const Vec& a, const Vec& b, Vec& hit) {
    Vec from = a, to = b;
    hit = b;
    return reinterpret_cast<int(__thiscall*)(void*, void*, Vec*, Vec*, uint32_t, Vec*, void*, void*)>(0x4DBE10)(*reinterpret_cast<void**>(0x63C948), At<void*>(soldier, 0x1C), &from, &to, 0x1C88, &hit, nullptr, nullptr) != 0;
}
void WallTest(uint8_t* soldier, int n) {
    static const float off = testenv("DS_CAMWALL") ? static_cast<float>(atof(testenv("DS_CAMWALL"))) : 0;
    static Vec start{};
    static int wall = 0;
    if (!off || !soldier || n < 300 || n % 300) return;
    uint8_t* model = At<uint8_t*>(soldier, 0x2C);
    if (wall == 0) start = At<Vec>(model, 0xF4);
    for (; wall < 32; ++wall) {
        const float a = wall * 6.2832f * 5 / 32;
        const Vec chest{start.x, start.y + 120, start.z};
        Vec hit, ground;
        if (Free(soldier, chest, {start.x + std::sin(a) * 4000, chest.y, start.z + std::cos(a) * 4000}, hit)) continue;
        Vec to{hit.x - std::sin(a) * off, hit.y, hit.z - std::cos(a) * off};
        if (Free(soldier, to, {to.x, to.y - 400, to.z}, ground)) continue;
        ++wall, to.y = ground.y + 5;
        reinterpret_cast<void(__thiscall*)(void*, Vec*, int, int, float, int)>(0x49CE70)(soldier, &to, 1, 1, 800.0f, 0);
        dslog::Write("Test: camera row %d: %.0f cm from a wall, direction %.0f", n, off, a * 57.3f);
        return;
    }
}
#endif

void __fastcall Placed(uint8_t* view, void*, Vec* place, Vec* look) {
    g_view = view, g_shift = {};
    const bool own = At<int>(view, 4) == features::NetCamera();
    const Vec point = *look;
    g_out = 0, g_start = point;
#ifndef DS_DIST
    static FILE* log = testenv("DS_CAMLOG") ? fopen("camera.csv", "w") : nullptr;
    const Vec wanted = *place, seen = PlaceOf(At<int>(view, 4)), lookedAt = *look;   // (seen: last frame's picture)
#endif
    reinterpret_cast<void(__thiscall*)(void*, Vec*, Vec*)>(kPlace)(view, place, look);
    look->x += g_shift.x, look->y += g_shift.y, look->z += g_shift.z;
    if (own) {
        if (g_was.camera != At<int>(view, 4)) g_was = {At<int>(view, 4)};
        g_was.out[g_was.count++ % 6] = g_out, g_was.start[0] = g_start.x - point.x, g_was.start[1] = g_start.y - point.y, g_was.start[2] = g_start.z - point.z;
    }
#ifndef DS_DIST
    if (log) {
        uint8_t* soldier = At<uint8_t*>(view, 0x10);
        Vec turn{};
        if (soldier) reinterpret_cast<void(__thiscall*)(void*, Vec*)>(0x4C9A40)(soldier, &turn);
        const Vec& rot = *reinterpret_cast<const Vec*>(*reinterpret_cast<uint8_t**>(kCameras) + At<int>(view, 4) * 0x1D8 + 0x58);
        static int n = 0;
        int hidden = 0;   // lines from his shoulders to the corners of the picture that go through something
        if (soldier)
            for (const Vec& a : {Vec{0, 0, 0}, Vec{12, 0, 0}, Vec{-12, 0, 0}, Vec{0, 0, 12}, Vec{0, 0, -12}, Vec{0, 12, 0}, Vec{0, -12, 0}}) {
                Vec hit;
                hidden += !Free(soldier, {lookedAt.x, lookedAt.y + 40, lookedAt.z}, {seen.x + a.x, seen.y + a.y, seen.z + a.z}, hit);
            }
        fprintf(log, "%d,%d,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.2f,%.2f,%.2f,%d,%.1f,%.1f,%.1f,%d,%.2f,%.1f,%.1f,%.1f,%.3f,%.1f\n", ++n, At<int>(view, 4), lookedAt.x, lookedAt.y, lookedAt.z, wanted.x, wanted.y, wanted.z, place->x, place->y, place->z, rot.x, rot.y, turn.y, g_shift.x != 0 ? 1 : 0, seen.x, seen.y, seen.z, hidden, soldier ? At<float>(soldier, 0x328) : 0, g_start.x, g_start.y, g_start.z, g_free, soldier ? std::min(At<float>(soldier, 0x2D98), 999.0f) : 0);
        if (n % 60 == 0) fflush(log);
        static const char* const gun = testenv("DS_CAMGUN");   // tests: this in his hands
        if (gun && soldier && (n == 150 || n == 170)) dslog::Write("Test: %s in his hands: %d", gun, n == 150 ? features::GiveSpawnedWeapon(soldier, gun, 1) != nullptr : At<void*>(soldier, 0x26B0) != nullptr);
        WallTest(soldier, n);
    }
#endif
    g_view = nullptr;
}


// The weapon at walls. Every frame the game measures how far the muzzle is from anything solid (0x42AAB8 -> soldier +0x2D98). Under 30 cm it
// pushes the soldier away (0x41FF03); under 15 it also let him turn no further that way (0x425F45) and aim no higher or lower (0x434E18). With a
// launcher or a long rifle that was so at every wall, and looking up and down on open ground too: the view stuck. For players the push is enough.
// Everybody else keeps the game's own.
constexpr uint32_t kTilt = 0x434E00, kTurnStop = 0x425F5A;
bool Player(const void* soldier) {
    for (int p = 0; p < 4; ++p)
        if (*reinterpret_cast<void**>(0x60F8C8 + p * 0x478) == soldier) return true;
    return false;
}
void __fastcall Tilt(uint8_t* soldier, void*, float* angles, float part) {   // (the whole of 0x434E00)
    float down = part * -50.0f, up = part * 50.0f;
    const float now = At<float>(soldier, 0x328);
    if (At<float>(soldier, 0x2D98) < 15.0f && now != 0.0f && (Old() || !Player(soldier))) (now < 0.0f ? down : up) = now;
    if (*angles < down) *angles = down;
    else if (*angles > up) *angles = up;
}
bool FreeWeapon() {
    static constexpr uint8_t tilt[] = {0xD9, 0x44, 0x24, 0x08}, stop[] = {0x0F, 0x8A, 0xE2, 0x00, 0x00, 0x00}, always[] = {0xE9, 0xE3, 0x00, 0x00, 0x00, 0x90};
    if (!patch::Matches(kTilt, tilt, sizeof tilt) || !patch::Matches(kTurnStop, stop, sizeof stop)) return false;
    return patch::WriteJump(kTilt, reinterpret_cast<const void*>(&Tilt)) && (Old() || patch::Write(kTurnStop, always, sizeof always));   // (0x425DF0 turns players only)
}

// The Skorpion is held like a rifle, in both hands, but its barrel ends 23 cm before the grip (the AKSU's, held the same way, 40): its shots began
// behind the soldier's own left hand, hit it, and killed him. The squad's begin past the hand, in the line of the barrel. The flash stays where it is.
// (The game never gives it to the squad; Open Loadout does.)
// Called for every shot, by turret.cpp's hook (0x4A29EB).
}  // namespace
void features::ShotPastHand(void* gun, void* shooter, float* point) {
    auto *weapon = static_cast<uint8_t*>(gun), *man = static_cast<uint8_t*>(shooter);
    static const bool old = testenv("DS_SKORPIONOLD") != nullptr;
    auto* kind = At<uint8_t*>(weapon, 0x24);
    const char* id = kind ? At<const char*>(kind, 4) : nullptr;
    if (old || !id || _stricmp(id, "IR_WPN_Model61Skorpion") || At<int>(man, 4) != 1 || man[0x10] != *reinterpret_cast<uint8_t*>(0x5F9B94) || At<void*>(man, 0x267C)) return;
    static const float past[3] = {0.0f, 42.0f, 3.9f};             // in the weapon's own space (its muzzle: 0, 23.1, 3.9)
    void* model = At<void*>(man, 0x2C);
    const int part = reinterpret_cast<int(__thiscall*)(void*, uint32_t)>(0x502C30)(model, At<uint32_t>(kind, 0x94));
    if (void* matrix = part < 0 ? nullptr : reinterpret_cast<void*(__thiscall*)(void*, int)>(0x502CA0)(model, part))
        reinterpret_cast<void(__thiscall*)(void*, const float*, Vec*)>(0x540470)(matrix, past, reinterpret_cast<Vec*>(point));
}

const features::CameraWas& features::CameraLast() { return g_was; }
// How far the camera would get on the way from `from`, by the same five lines as above. Only looks: nothing in the game changes (NetView).
float features::CameraOut(void* soldier, const float* from, const float* way) {
    const float length = std::sqrt(way[0] * way[0] + way[1] * way[1] + way[2] * way[2]);
    if (length < 1.0f) return length;
    const Vec dir{way[0] / length, way[1] / length, way[2] / length};
    const float flat = std::sqrt(dir.x * dir.x + dir.z * dir.z), reach = length + kRoom;
    const Vec side = flat > 0.01f ? Vec{dir.z / flat * kRoom, 0, -dir.x / flat * kRoom} : Vec{kRoom, 0, 0};
    float out = length * 0.95f;
    for (const Vec& a : {Vec{0, 0, 0}, side, Vec{-side.x, 0, -side.z}, Vec{0, kRoom, 0}, Vec{0, -kOver, 0}}) {
        Vec start{from[0], from[1], from[2]}, to{start.x + dir.x * reach + a.x, start.y + dir.y * reach + a.y, start.z + dir.z * reach + a.z}, hit = to;
        if (reinterpret_cast<int(__thiscall*)(void*, void*, Vec*, Vec*, uint32_t, Vec*, void*, void*)>(0x4DBE10)(*reinterpret_cast<void**>(0x63C948), At<void*>(soldier, 0x1C), &start, &to, 0x1C88, &hit, nullptr, nullptr)) continue;
        const float all = std::sqrt((to.x - from[0]) * (to.x - from[0]) + (to.y - from[1]) * (to.y - from[1]) + (to.z - from[2]) * (to.z - from[2]));
        const float got = std::sqrt((hit.x - from[0]) * (hit.x - from[0]) + (hit.y - from[1]) * (hit.y - from[1]) + (hit.z - from[2]) * (hit.z - from[2]));
        out = std::min(out, got / all * reach - (a.y < 0 ? kOver : kRoom));
    }
    return std::max(out, kLeast);
}

void features::ApplyWallCamera() {
    static bool tried = false;
    if (tried) return;
    tried = true;
    const bool ok = patch::HookCall(kPlaceSite, reinterpret_cast<const void*>(&Placed), kPlace) && patch::HookCall(kSweepSite, reinterpret_cast<const void*>(&Swept), kSweep);
    dslog::Write(FreeWeapon() ? "[ok]   Aiming: the weapon doesn't catch on walls" : "[fail] Aiming at walls");
    dslog::Write(ok ? "[ok]   Camera: keeps clear of walls" : "[fail] Camera at walls");
}
