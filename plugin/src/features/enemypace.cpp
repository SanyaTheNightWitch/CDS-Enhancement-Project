// The soldiers the game itself moves think, look, aim and shoot once a picture in the original, so how well they do depended on the frame
// rate. They do what they do at 60 pictures a second at any rate (user, 2026-12-29: 60, not 30, where they hit more). Measured in Mission 3
// with the true step: at 30 pictures 49 % of their shots hit, at 60 and 120 30 %, at 240 28 % and a quarter fewer shots.
//   FUN_00401590 / FUN_004016F0 (called at 0x401943 / 0x40194A): the next one or two soldiers / vehicles of a queue think (see, pick somebody,
//     pull and let go of the trigger) - one or two a PICTURE, whatever its length.
//   FUN_00405540 (0x42ADC7, in a soldier's FUN_0042AD50): his weapon goes on, a pulled trigger fires. FUN_004A5F80 (0x42B508): which part of
//     his enemy he sees.
// These run 60 times a second of the game's own clock, with a step of 1/60 s: not in every picture above 60, several times in one below it.
// The rest of FUN_0042AD50 (0x42B501: aiming, arms and gun after the target, turning round, the kick settling) goes by time already. Above
// 60 it runs in every picture as before, or one would see the gun move in steps; below 60 it is repeated together with the weapon.
// Walking and the animations go with the picture as before. Whoever a player moves is left alone.
// The time itself stays the picture's in every one of its turns, only the step is shorter. Set back for the earlier ones, it would lie before
// what others wrote down in the same picture, and "how long ago was that" is without a sign: a man just given a medikit was well at once.
// Online every frame is 1/60 s on every PC, whatever each one's own rate (16 or 17 whole milliseconds): there all this stays out of the way.
#include <windows.h>

#include <cstdint>
#include <cstdlib>

#include "core/log.h"
#include "core/patch.h"
#include "features/features.h"

namespace {
constexpr uint32_t kClock = 0x63C954, kThinkSite = 0x401943, kThink = 0x401590, kDriveSite = 0x40194A, kDrive = 0x4016F0, kActSite = 0x42B501,
                   kAct = 0x42AD50, kSeeSite = 0x42B508, kSee = 0x4A5F80, kShootSite = 0x42ADC7, kShoot = 0x405540;
constexpr float kStep = 1.0f / 60;

// The game makes enemies harder the more seats there are ([0x610798]; free seats count too): how fast they notice somebody is multiplied by it
// (0x407AEC), how far off their grenades go is divided by it (0x4A159D). Both now count one: in co-op, on one PC or online, enemies are as in single
// player (user, 2026-12-30). These are the addresses inside the two instructions that read the number.
constexpr uint32_t kSeatCount = 0x610798, kNoticeSite = 0x407AEE, kThrowSite = 0x4A159E;
uint32_t g_one = 1;

template <typename T>
T& At(void* p, uint32_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }

int g_parts = 3;   // tests: 1 thinking, 2 aiming and shooting

uint8_t* Clock() { return *reinterpret_cast<uint8_t**>(kClock); }
// (0.016 and 0.017 count as 60 pictures: that is how it goes on for whoever is left alone online)
bool AsItWas(float step) { return step <= 0.0f || features::NetPlayer() >= 0 || (step > 0.0155f && step < 0.0175f); }
// How many sixtieths of a second begin in this picture? half: 1 = in the middle between the others, so that not everybody has the same picture.
int Turns(uint32_t half) {
    uint8_t* clock = Clock();
    const uint32_t now = At<uint32_t>(clock, 0x10), before = now - At<uint32_t>(clock, 0x14), add = 6 + 50 * half;   // (6: whole milliseconds are cut off)
    const auto turns = (static_cast<uint64_t>(now) * 6 + add) / 100 - (static_cast<uint64_t>(before) * 6 + add) / 100;
    return static_cast<int>(turns < 4 ? turns : 4);   // (below 15 pictures nobody catches up)
}
void Run(uint32_t function, void* object) { reinterpret_cast<void(__thiscall*)(void*)>(function)(object); }
void Paced(uint32_t function, void* object, uint32_t half) {
    uint8_t* clock = Clock();
    const float step = At<float>(clock, 0xA8);
    if (AsItWas(step)) return Run(function, object);
    const uint32_t ms = At<uint32_t>(clock, 0x14);
    for (int left = Turns(half); left > 0; --left) {
        At<float>(clock, 0xA8) = kStep, At<uint32_t>(clock, 0x14) = 17;
        Run(function, object);
        At<float>(clock, 0xA8) = step, At<uint32_t>(clock, 0x14) = ms;
    }
}

template <uint32_t function>
void __fastcall Think(void* queue, void*) { g_parts & 1 ? Paced(function, queue, 0) : Run(function, queue); }
bool Moved(void* soldier) {   // by a player? (+0x23C0: a player's block)
    return At<void*>(soldier, 0x23C0) || reinterpret_cast<int(__thiscall*)(void*, int)>((*static_cast<void***>(soldier))[0x4C / 4])(soldier, 1);
}
bool Below60() { return At<float>(Clock(), 0xA8) > kStep; }
bool g_repeated = false;   // in a soldier's turn below 60 pictures: the weapon goes along
void __fastcall Act(void* soldier, void*) {
    if (!(g_parts & 2) || !Below60() || Moved(soldier)) return Run(kAct, soldier);
    g_repeated = true;
    Paced(kAct, soldier, At<uint32_t>(soldier, 8) & 1);
    g_repeated = false;
}
template <uint32_t function>
void __fastcall Soldier(void* soldier, void*) {
    if (!(g_parts & 2) || g_repeated || Moved(soldier)) return Run(function, soldier);
    Paced(function, soldier, At<uint32_t>(soldier, 8) & 1);
}
}  // namespace

void features::ApplyEnemyPace() {
#ifndef DS_DIST
    if (const char* v = testenv("DS_PACE")) g_parts = atoi(v);
#endif
    const bool ok = patch::HookCall(kThinkSite, reinterpret_cast<const void*>(&Think<kThink>), kThink) &&
                    patch::HookCall(kDriveSite, reinterpret_cast<const void*>(&Think<kDrive>), kDrive) &&
                    patch::HookCall(kActSite, reinterpret_cast<const void*>(&Act), kAct) &&
                    patch::HookCall(kSeeSite, reinterpret_cast<const void*>(&Soldier<kSee>), kSee) &&
                    patch::HookCall(kShootSite, reinterpret_cast<const void*>(&Soldier<kShoot>), kShoot);
    const uint32_t seats = kSeatCount;
    bool alike = patch::Matches(kNoticeSite, &seats, 4) && patch::Matches(kThrowSite, &seats, 4);
#ifndef DS_DIST
    if (testenv("DS_SEATSCALE")) alike = false;   // tests: as the original has it
#endif
    alike = alike && patch::WriteValue(kNoticeSite, reinterpret_cast<uint32_t>(&g_one)) && patch::WriteValue(kThrowSite, reinterpret_cast<uint32_t>(&g_one));
    dslog::Write(alike ? "[ok]   Enemies: notice and throw grenades in co-op as in single player" : "[fail] Enemies: co-op not made like single player");
    dslog::Write(ok ? "[ok]   Enemies: as at 60 pictures a second, at any frame rate" : "[fail] Enemies: pace not recognised");
}
