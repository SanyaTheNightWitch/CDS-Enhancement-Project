// Two more difficulties, EXTREME and HARDCORE, below the game's EASY, NORMAL and HARD.
//
// The game's difficulty is [0x63C9E0] +4 (0, 1, 2); +8 has a factor for each (0.2, 0.7, 1.3) that the damage to the player's men is
// multiplied with, and several places know only those three (0x4591BF reads a table of three). So both new ones are HARD to the game,
// with a higher factor in HARD's place, and what they really are is kept here. The higher factor is all that changes for the enemies:
// what they see and how they act stays as on HARD.
//
// HARDCORE also leaves out the HUD: health, mini map with objectives and soldiers, a vehicle's health and reload bars, name tags,
// grenade arcs. What the HUD code works out is still worked out (the game aims with it), only nothing of it is drawn, so it is the
// same game for everybody online. Kept: crosshair, the objectives page, the inventory, what a key does right now, messages; and the
// weapon with its rounds for a few seconds whenever another one is taken in hand, and while the inventory is open.
//
// Screen (state 5, vtable 0x5D85E8): set-up 0x4134E0 makes rows 0x803..0x805, the update takes the row's id and sets 0..2.
// Saves: the header holds HARD, two bits of its flags (+0x50) say which of the new ones; a version without them loads it as HARD.
#include <windows.h>

#include <cstdint>
#include <cstring>

#include "core/log.h"
#include "core/patch.h"
#include "features/features.h"

namespace {
constexpr uint32_t kDifficulty = 0x63C9E0, kSet = 0x4F0060;
constexpr uint32_t kPickedSite = 0x4136C6, kLoadedSite = 0x415EF4, kListSite = 0x413674, kListInput = 0x4E5D80;
constexpr uint32_t kSetupSlot = 0x5D85F4, kSetup = 0x4134E0, kCapacity = 0x41347D, kItems = 0x41348F;
constexpr uint32_t kItemSet = 0x4E4FB0, kRowDraw = 0x413750, kRelayout = 0x4E8130, kTitle = 0x4EFFD929;
constexpr uint32_t kSaveExtreme = 0x400, kSaveHardcore = 0x800, kTextBase = 0xC00D0001;
constexpr uint16_t kFirstRow = 0x803;
constexpr float kFactors[] = {1.3f, 1.7f, 2.0f};   // HARD, EXTREME, HARDCORE
constexpr uint32_t kBlock0 = 0x60F5B8, kBlockSize = 0x478;
constexpr DWORD kWeaponShown = 4000;

int g_above = 0;         // 0: the game's own, 1: EXTREME, 2: HARDCORE
int g_row = 0;           // picked on the screen, 0..4
uint32_t g_saved = 0;    // flags of the save being loaded

template <class T> T& At(void* p, uint32_t offset) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + offset); }

short __fastcall ListInput(void* list, void*) {
    short id = reinterpret_cast<short(__thiscall*)(void*)>(kListInput)(list);
#ifndef DS_DIST
    if (const int test = features::TestPickedRow(); test >= 0) id = static_cast<short>(kFirstRow + test);
#endif
    if (id < kFirstRow || id > kFirstRow + 4) return id;
    g_row = id - kFirstRow;
    return id > kFirstRow + 2 ? static_cast<short>(kFirstRow + 2) : id;
}
void __fastcall Picked(void*, void*, int) { features::SetDifficulty(g_row); }
void __fastcall Loaded(void*, void*, int value) {
    features::SetDifficulty(value != 2 ? value : g_saved & kSaveHardcore ? 4 : g_saved & kSaveExtreme ? 3 : 2);
}

// As every level begins the game writes its three factors anew (0x40CAB6): HARD's place has ours.
void __fastcall LevelFactor(void* self, void*, int, float) {
    At<float>(self, 0x10) = kFactors[g_above];
    dslog::Write("Difficulty: the level begins with %s, damage x %.2f", features::DifficultyName(features::DifficultyLevel()), At<float>(self, 0x10));
}

void __fastcall Setup(void* screen, void*) {
    reinterpret_cast<void(__thiscall*)(void*)>(kSetup)(screen);
    void* list = At<void*>(screen, 8);
    void** pool = At<void**>(list, 0x2C);
    if (!pool || !pool[3] || !pool[4]) return;
    for (int i = 0; i < 2; ++i) {
        reinterpret_cast<void(__thiscall*)(void*, int, int, int, int, uint32_t, int, uint32_t, int)>(kItemSet)(pool[3 + i], kFirstRow + 3 + i, static_cast<int>(kTextBase + i), 0, 0x24, 0, 0, kRowDraw, 0);
        reinterpret_cast<void(__thiscall*)(void*, void*)>((*reinterpret_cast<void***>(list))[1])(list, pool[3 + i]);
    }
    // The game measured the box for its three rows: once more for five, or ours are below its edge (0.5.0 and 0.5.1).
    At<int16_t>(list, 0x40) = static_cast<int16_t>(At<int16_t>(list, 0x40) + 2 * At<int16_t>(list, 0x38));
    if (At<int16_t>(list, 0x42) < 5) At<int16_t>(list, 0x42) = 5;
    reinterpret_cast<void(__thiscall*)(void*, uint32_t, int, int, int)>((*reinterpret_cast<void***>(screen))[20])(screen, kTitle, 0, 0, 0x7FFF);
    reinterpret_cast<void(__thiscall*)(void*)>(kRelayout)(list);
}

bool Training() {
    const char* names[] = {reinterpret_cast<const char*>(0x606880), features::ScriptBase()};
    for (const char* n : names)
        if (n && _strnicmp(n, "training", 8) == 0) return true;
    return false;
}
}  // namespace

int features::DifficultyLevel() {
    const auto* d = *reinterpret_cast<uint8_t* const*>(kDifficulty);
    const int own = d ? *reinterpret_cast<const int*>(d + 4) : 1;
    return own == 2 ? 2 + g_above : own;
}

void features::SetDifficulty(int value) {
    auto* d = *reinterpret_cast<uint8_t**>(kDifficulty);
    if (!d) return;
    if (value < 0 || value > 4) value = 1;
    g_above = value > 2 ? value - 2 : 0;
    At<float>(d, 0x10) = kFactors[g_above];
    reinterpret_cast<void(__thiscall*)(void*, int)>(kSet)(d, value > 2 ? 2 : value);
    dslog::Write("Difficulty: %s, damage x %.2f", DifficultyName(value), At<float>(d, 8 + 4 * (value > 2 ? 2 : value)));
}

const char* features::DifficultyName(int value) {
    static const char* const kNames[] = {"EASY", "NORMAL", "HARD", "EXTREME", "HARDCORE"};
    return value >= 0 && value <= 4 ? kNames[value] : "?";
}
const char* features::HardModeText(uint32_t hash) { return hash == kTextBase || hash == kTextBase + 1 ? DifficultyName(static_cast<int>(3 + hash - kTextBase)) : nullptr; }

uint32_t features::DifficultySaveFlags() { return DifficultyLevel() == 4 ? kSaveHardcore : DifficultyLevel() == 3 ? kSaveExtreme : 0; }
void features::NoteSavedDifficulty(uint32_t flags) { g_saved = flags; }

// Not in the boot camp, which explains the HUD, and not in versus.
bool features::NoHud() {
#ifndef DS_DIST
    static const bool test = testenv("DS_NOHUD") != nullptr;
    if (test) return true;
#endif
    return DifficultyLevel() == 4 && !VersusSession() && !Training();
}

// The weapon in the corner, although there is no HUD: just changed, or the inventory is open.
bool features::WeaponSeen(int player) {
    static struct { void *man, *weapon; DWORD since; } seen[4] = {};
    if (player < 0 || player > 3) return false;
    auto* block = reinterpret_cast<uint8_t*>(kBlock0 + player * kBlockSize);
    auto* man = At<uint8_t*>(block, 0x310);
    if (!man) return false;
    auto& s = seen[player];
    const DWORD now = GetTickCount();
    if (void* weapon = At<void*>(man, 0x26B0); weapon != s.weapon || man != s.man) s = {man, weapon, now};
    if (At<int>(block, 0x40C) || At<int>(block, 0x410) || At<int>(block, 0x414)) s.since = now;
    return now - s.since < kWeaponShown;
}

void features::ApplyHardMode() {
    const uint8_t capacity[] = {0x6A, 0x03}, items[] = {0xBF, 3, 0, 0, 0};
    const uint32_t setup = kSetup;
    if (!patch::Matches(kCapacity, capacity, sizeof capacity) || !patch::Matches(kItems, items, sizeof items) || !patch::Matches(kSetupSlot, &setup, 4) ||
        !patch::HookCall(kListSite, reinterpret_cast<const void*>(&ListInput), kListInput) ||
        !patch::HookCall(kPickedSite, reinterpret_cast<const void*>(&Picked), kSet) ||
        !patch::HookCall(kLoadedSite, reinterpret_cast<const void*>(&Loaded), kSet) ||
        !patch::HookCall(0x40CAE6, reinterpret_cast<const void*>(&LevelFactor), 0x4F00B0) ||
        !patch::WriteValue<uint8_t>(kCapacity + 1, 5) || !patch::WriteValue<uint8_t>(kItems + 1, 5) ||
        !patch::WriteValue(kSetupSlot, reinterpret_cast<uint32_t>(&Setup)))
        dslog::Write("[fail] Difficulties EXTREME and HARDCORE");
}
