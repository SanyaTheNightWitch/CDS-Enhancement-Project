// Cheats menu (OPTIONS > CHEATS, front-end state 7 - shipped in every version, hidden).
//
// Unlock: the game's own check FUN_00402ef0 (main menu only) - hold Left Shift and type DESERTWATCH, or press
// Square Square Circle Circle L1 L1 R1 R1 L2 L2 R2 R2 on joystick 0. We also take that sequence from every pad
// (an Xbox pad: X X B B LB LB RB RB LT LT RT RT) and the Xbox version's code (X X Y Y, LS LS, RS RS, LT LT RT RT;
// Square Square Triangle Triangle L3 L3 R3 R3 L2 L2 R2 R2 on a PlayStation pad). The game kept "unlocked" in
// [0x606368], which also switches developer views (key assignment lists pad codes, ...): the five reads / writes of
// it in the unlock code and the Options create / set-up now use our own flag, remembered in the registry (CheatsUnlocked).
//
// Screen (vtable 0x5D83D8): the original rows TROOPER LEVEL 0-9 ([0x606364], 0x403110), ENEMY LEVEL = 0 ([0x606360],
// 0x4030F0) and MISSION LIST (state 8), plus INVULNERABLE (player damage [0x5E640C], setter 0x403050 marks the squad's
// soldiers), INFINITE HEALTH (ours: the squad's health is topped up), INFINITE AMMO ([0x60635C], 0x403090) and
// ENEMY AI ([0x5E6414], 0x4030B0 at level start + debug toggle 0x443E40 in a mission). The extra rows are the
// screen's own choice items (0x68 bytes, ctor 0x4E5010) added in create; MISSION LIST is moved to the end after
// every set-up (and back before the next one - the set-up fills the pool by position).
//
// Saves: the game already stores trooper level, enemy level, player damage, infinite ammo and enemy AI in the save
// header (+0x50 flags 1 damage / 2 ammo / 4 AI / 8 enemy level 0, +0x54 trooper level) and restores them on load.
// We add bit 0x100 (infinite health), name such saves "Cheats <name>" (coop.cpp SaveName) and unlock the menu when a
// save with cheats is loaded.
#include "features.h"

#include "../core/log.h"
#include "../core/patch.h"
#include "framerec.h"
#include "netlink.h"
#include "overlay.h"

#include <windows.h>

#include <intrin.h>

#include <cstdint>
#include <cstring>
#include <unordered_map>

namespace {

constexpr uint32_t kGameFlag = 0x606368;
constexpr uint32_t kFlagOperands[] = {0x402EC1, 0x402ED0, 0x402EFE, 0x4718CF, 0x471ABA};  // unlock, Options create + set-up
constexpr uint32_t kUnlock = 0x402EC0;                         // sets the flag + rebuilds the front-end screens
constexpr uint32_t kFrameCall = 0x40F90D, kFrameThunk = 0x40C080;  // per game frame: input poll + unlock check

constexpr uint32_t kVtable = 0x5D83D8;
constexpr uint32_t kCreate = 0x402A60, kSetup = 0x402B70, kUpdate = 0x402D50;
constexpr uint32_t kCapacityImm = 0x402AAE;                    // push 3 (list capacity)
constexpr uint32_t kAlloc = 0x4B83D0, kChoiceCtor = 0x4E5010, kPoolAdd = 0x4E58C0;
constexpr uint32_t kItemSet = 0x4E4FB0, kChoices = 0x4E5090, kChoiceDraw = 0x402E20;
constexpr uint32_t kListInput = 0x4E5D80, kItemById = 0x4E6EC0, kRelayout = 0x4E8130;
constexpr uint32_t kBackPressed = 0x478380, kSetState = 0x47EF20;
constexpr uint32_t kTitle = 0xEE1A0D13, kNo = 0x1F3F3, kYes = 0x17E33D4;

constexpr uint32_t kSetTrooper = 0x403110, kGetTrooper = 0x403100, kSetEnemyZero = 0x4030F0;
constexpr uint32_t kSetPlayerDamage = 0x403050, kSetInfAmmo = 0x403090, kSetEnemyAi = 0x4030B0;
constexpr uint32_t kToggleAiNow = 0x443E40, kAiManager = 0x60EDA0;
constexpr uint32_t kEnemyZero = 0x606360, kPlayerDamage = 0x5E640C, kInfAmmoFlag = 0x60635C, kEnemyAi = 0x5E6414;

constexpr uint32_t kHeaderWriteCall = 0x415858, kHeaderWrite = 0x415910;
constexpr uint32_t kHeaderApplyCall = 0x415E45, kHeaderApply = 0x415ED0;
constexpr uint32_t kSaveInfHealth = 0x100, kSaveRover = 0x200, kSaveVehicles = 0x1000, kSaveExperts = 0x4000;   // (rover: Mission 8 has the Land Rover for the SAS, mods.cpp)

constexpr uint32_t kFrontEndState = 0x617C18, kDispatchMode = 0x60EC8C, kLevelName = 0x606880;
constexpr uint32_t kJoysticks = 0x754BC8, kPadStates = 0x7541B8, kPadStride = 0x150;
constexpr uint32_t kObjectManager = 0x63C9A0, kSquadTeam = 0x5F9B94;
constexpr char kRegKey[] = "SOFTWARE\\Pivotal Games\\Conflict Desert Storm\\Enhancements";

// Our rows: id, text (own hashes answered by CheatsText), choice index read / written.
enum Row { kInvulnerable, kInfHealth, kInfAmmo, kEnemyAiRow, kMoveFire, kVehicles, kExperts, kRows };
constexpr uint16_t kFirstId = 0x810;
constexpr uint32_t kTextBase = 0xC00C0001;
const char* const kRowText[kRows + 1] = {"INVULNERABLE", "INFINITE HEALTH", "INFINITE AMMO", "ENEMY AI", "SHOOT WHILE MOVING", "INVINCIBLE VEHICLES", "MAX EXPERIENCE", "DEVELOPER"};
constexpr uint16_t kDeveloperId = kFirstId + kRows;   // DEVELOPER (developer.cpp, state 0x46)
constexpr uint32_t kStateDeveloper = 0x46, kPlainDraw = 0x402E60, kPlainCtor = 0x4E4F90;

uint32_t g_unlocked = 0;     // the game's unlock code and Options set-up read this (patched operands)
bool g_registryUnlocked = false;
bool g_infHealth = false, g_moveFire = false, g_vehicles = false;
int g_experts = 0;           // MAX EXPERIENCE: a bit for each player who has it (bit 0: this PC's own outside a co-op game)
ULONGLONG g_noticeUntil = 0;
void* g_extra[kRows] = {};   // our choice items (pool positions 3.. after create)
void* g_mission = nullptr;   // MISSION LIST item (pool position 2 as the set-up expects it)
void* g_developer = nullptr; // DEVELOPER item (pool position 3 + kRows)

template <class T>
T& At(void* base, uint32_t offset) {
    return *reinterpret_cast<T*>(static_cast<uint8_t*>(base) + offset);
}
template <class T>
T& Global(uint32_t va) {
    return *reinterpret_cast<T*>(va);
}

bool InMission() {
    const char* level = reinterpret_cast<const char*>(kLevelName);
    return Global<int>(kDispatchMode) == 0 && level[0] && _strnicmp(level, "frontend", 8) != 0;
}

int Trooper() { return reinterpret_cast<uint16_t(__cdecl*)()>(kGetTrooper)(); }

int RowValue(int row) {
    switch (row) {
        case kInvulnerable: return Global<int>(kPlayerDamage) == 0;
        case kInfHealth: return g_infHealth;
        case kInfAmmo: return Global<int>(kInfAmmoFlag) != 0;
        case kEnemyAiRow: return Global<int>(kEnemyAi) != 0;
        case kMoveFire: return g_moveFire;
        case kVehicles: return g_vehicles;
        case kExperts: return g_experts & 1;
    }
    return 0;
}

bool AiRunning() {
    void* ai = Global<void*>(kAiManager);
    return ai && At<int>(ai, 0xC) != 0;
}

void SetRow(int row, bool on) {
    switch (row) {
        case kInvulnerable: reinterpret_cast<void(__cdecl*)(int)>(kSetPlayerDamage)(on ? 0 : 1); break;
        case kInfHealth: g_infHealth = on; break;
        case kMoveFire: g_moveFire = on; break;
        case kVehicles: g_vehicles = on; break;
        case kExperts: g_experts = on ? g_experts | 1 : g_experts & ~1; break;
        case kInfAmmo: reinterpret_cast<void(__cdecl*)(int)>(kSetInfAmmo)(on ? 1 : 0); break;
        case kEnemyAiRow:
            reinterpret_cast<void(__cdecl*)(int)>(kSetEnemyAi)(on ? 1 : 0);
            if (InMission() && Global<void*>(kAiManager) && AiRunning() != on)
                reinterpret_cast<void(__cdecl*)()>(kToggleAiNow)();
            break;
    }
    dslog::Write("Cheats: %s %s", kRowText[row], on ? "on" : "off");
}

// SHOOT WHILE MOVING. Every weapon type says whether it fires while its man moves (+0xEC): machine guns, sniper rifles and
// launchers don't, the shot just doesn't come (0x4A4CE0, "is he moving?" at 0x4A4CF7). Switched on, a player's own soldier may
// always. Off = the original game; enemies and the rest of the squad keep the rule. Remembered; online the host's choice counts.
// One more place asks before a shot can come, 0x427572: such a weapon isn't raised to aim on the move either.
constexpr uint32_t kMoving = 0x4CA120, kMovingSite = 0x4A4CF7, kRaiseSite = 0x427572;
int __fastcall MovingToFire(uint8_t* man) {
    if (g_moveFire && At<int>(man, 4) == 1 && At<void*>(man, 0x23C0)) return 0;
    return reinterpret_cast<int(__thiscall*)(void*)>(kMoving)(man);
}
int __fastcall MayRaise(uint8_t* man, uint8_t* type) {
    return At<int>(type, 0xEC) || (g_moveFire && At<int>(man, 4) == 1 && At<void*>(man, 0x23C0));
}
__declspec(naked) void RaiseStub() {   // instead of mov eax, [edx + 0xEC]; esi the man, edx the weapon's type
    __asm {
        mov ecx, esi
        jmp MayRaise
    }
}
void RememberMoveFire() {
    if (features::NetPlayers() >= 2 && features::NetPlayer() != 0) return;   // a guest plays by the host's
    HKEY key;
    if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, kRegKey, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key, nullptr) != ERROR_SUCCESS) return;
    const DWORD v = g_moveFire;
    RegSetValueExA(key, "ShootWhileMoving", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&v), sizeof v);
    RegCloseKey(key);
}

void SaveUnlocked() {
    if (g_registryUnlocked) return;
    g_registryUnlocked = true;
    HKEY key;
    if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, kRegKey, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key, nullptr) == ERROR_SUCCESS) {
        const DWORD v = 1;
        RegSetValueExA(key, "CheatsUnlocked", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&v), sizeof v);
        RegCloseKey(key);
    }
}

// --- screen -----------------------------------------------------------------------------------------------------------

bool __fastcall Create(void* screen, void*) {
    if (!reinterpret_cast<bool(__thiscall*)(void*)>(kCreate)(screen)) return false;
    void* list = At<void*>(screen, 8);
    for (int i = 0; i < kRows; ++i) {
        void* item = reinterpret_cast<void*(__cdecl*)(int, int)>(kAlloc)(0x68, 0x1E);
        if (item) reinterpret_cast<void(__thiscall*)(void*)>(kChoiceCtor)(item);
        g_extra[i] = item;
        reinterpret_cast<void(__thiscall*)(void*, void*)>(kPoolAdd)(list, item);
    }
    void* dev = reinterpret_cast<void*(__cdecl*)(int, int)>(kAlloc)(0x24, 0x1E);
    if (dev) reinterpret_cast<void(__thiscall*)(void*)>(kPlainCtor)(dev);
    g_developer = dev;
    reinterpret_cast<void(__thiscall*)(void*, void*)>(kPoolAdd)(list, dev);
    g_mission = At<void**>(list, 0x2C)[2];
    return true;
}

void __fastcall Setup(void* screen, void*) {
    void* list = At<void*>(screen, 8);
    void** pool = At<void**>(list, 0x2C);
    // Pool back to the order the original set-up fills by position: trooper, enemy, mission list, ours.
    if (g_mission) {
        pool[2] = g_mission;
        for (int i = 0; i < kRows; ++i) pool[3 + i] = g_extra[i];
        pool[3 + kRows] = g_developer;
    }
    reinterpret_cast<void(__thiscall*)(void*)>(kSetup)(screen);
    if (!g_mission || !g_extra[kRows - 1] || !g_developer) return;
    using SetFn = void(__thiscall*)(void*, int, int, int, int, uint32_t, int, uint32_t, int);
    using ChoicesFn = void(__thiscall*)(void*, uint32_t, uint32_t, int, int, int, int, int, int);
    for (int i = 0; i < kRows; ++i) {
        void* item = g_extra[i];
        reinterpret_cast<SetFn>(kItemSet)(item, kFirstId + i, -1, 0, 0x24, kTextBase + i, 0, kChoiceDraw, 0);
        reinterpret_cast<ChoicesFn>(kChoices)(item, kNo, kYes, -1, -1, -1, -1, -1, -1);
        At<uint8_t>(item, 0x24) = static_cast<uint8_t>(RowValue(i));
        reinterpret_cast<void(__thiscall*)(void*, void*)>((*reinterpret_cast<void***>(list))[1])(list, item);
    }
    const int dev = kClean ? 0 : 1;   // the DEVELOPER page: only in the debug version
    if (dev) reinterpret_cast<SetFn>(kItemSet)(g_developer, kDeveloperId, kTextBase + kRows, 0, 0x24, kTextBase + kRows, 0,
                                      kPlainDraw, 0);
    if (dev) reinterpret_cast<void(__thiscall*)(void*, void*)>((*reinterpret_cast<void***>(list))[1])(list, g_developer);
    // Shown in pool order: trooper, enemy, ours, mission list, developer.
    for (int i = 0; i < kRows; ++i) pool[2 + i] = g_extra[i];
    pool[2 + kRows] = g_mission;
    pool[3 + kRows] = g_developer;
    At<int16_t>(list, 0x40) = static_cast<int16_t>(At<int16_t>(list, 0x40) + (kRows + dev) * At<int16_t>(list, 0x38));
    At<int16_t>(list, 0x42) = static_cast<int16_t>(3 + dev + kRows);
    using Layout = void(__thiscall*)(void*, uint32_t, int, int, int);
    reinterpret_cast<Layout>((*reinterpret_cast<void***>(screen))[20])(screen, kTitle, 0, 0, 0x7FFF);
    reinterpret_cast<void(__thiscall*)(void*)>(kRelayout)(list);
}

// The original update, plus our rows (the list's input call can't run twice in a frame, so this replaces it).
int __fastcall Update(void* screen, void*) {
    void* list = At<void*>(screen, 8);
    for (int i = 0; i < kRows; ++i)  // values changed elsewhere (a loaded save, a debug key) show up at once
        if (g_extra[i]) At<uint8_t>(g_extra[i], 0x24) = static_cast<uint8_t>(RowValue(i));
    const int16_t id = reinterpret_cast<int16_t(__thiscall*)(void*)>(kListInput)(list);
    if (!kClean && id == kDeveloperId) reinterpret_cast<void(__cdecl*)(int)>(kSetState)(kStateDeveloper);
    if (id >= 0x80D && id < kFirstId + kRows) {
        void* item = reinterpret_cast<void*(__thiscall*)(void*, int)>(kItemById)(list, id);
        if (item) {
            if (id == 0x80D) reinterpret_cast<void(__cdecl*)(int)>(kSetTrooper)(At<uint16_t>(item, 0x26));
            else if (id == 0x80E) reinterpret_cast<void(__cdecl*)(int)>(kSetEnemyZero)(At<int8_t>(item, 0x24) > 0);
            else if (id == 0x80F) reinterpret_cast<void(__cdecl*)(int)>(kSetState)(8);
            else {
                SetRow(id - kFirstId, At<uint8_t>(item, 0x24) != 0);
                if (id - kFirstId == kMoveFire) RememberMoveFire();
            }
        }
    }
    if (reinterpret_cast<int(__cdecl*)(int)>(kBackPressed)(0)) reinterpret_cast<void(__cdecl*)(int)>(kSetState)(4);
    return 0;
}

// --- unlock from any pad ----------------------------------------------------------------------------------------------

constexpr int kSeqLen = 12;
const int kSequences[][kSeqLen] = {
    {3, 3, 1, 1, 6, 6, 7, 7, 4, 4, 5, 5},     // PC / PS2: Square Square Circle Circle L1 L1 R1 R1 L2 L2 R2 R2
    {3, 3, 0, 0, 9, 9, 10, 10, 4, 4, 5, 5},   // Xbox: X X Y Y, LS LS, RS RS, LT LT RT RT
};
int g_seq[8][2] = {};

void CheckPads() {
    if (g_unlocked || Global<int>(kFrontEndState) != 1) {
        memset(g_seq, 0, sizeof g_seq);
        return;
    }
    for (int j = 0; j < 8; ++j) {
        if (!Global<void*>(kJoysticks + j * 4)) continue;
        int pressed = -1;
        for (int b = 0; b < 28 && pressed < 0; ++b)
            if (Global<uint8_t>(kPadStates + j * kPadStride + b * 4) & 2) pressed = b;
        if (pressed < 0) continue;
        for (int s = 0; s < 2; ++s) {
            int& at = g_seq[j][s];
            at = pressed == kSequences[s][at] ? at + 1 : (pressed == kSequences[s][0] ? 1 : 0);
            if (at == kSeqLen) {
                dslog::Write("Cheats: unlocked with pad %d (%s code)", j, s ? "Xbox" : "PC / PS2");
                reinterpret_cast<void(__cdecl*)()>(kUnlock)();
                return;
            }
        }
    }
}

// --- in a mission -----------------------------------------------------------------------------------------------------

template <class F>
void ForEachSquadSoldier(F f) {
    auto mgr = Global<uint8_t*>(kObjectManager);
    if (!mgr) return;
    const uint8_t team = Global<uint8_t>(kSquadTeam);
    if (team >= mgr[0x10] || 1 >= mgr[0x11]) return;
    auto lists = *reinterpret_cast<uintptr_t**>(mgr + 4);
    if (!lists) return;
    for (uintptr_t s = lists[team * mgr[0x11] + 1]; s; s = *reinterpret_cast<uintptr_t*>(s + 0x14))
        f(reinterpret_cast<uint8_t*>(s));
}

// INVINCIBLE VEHICLES. Whatever a vehicle loses (shots, blasts, mines, collisions, scripts) goes through 0x43E1F0, which takes it off its
// health with one call (0x49C630: damage, by whom). Left out for a vehicle of the squad's side, or one with a man of the squad in it.
// Asked anew each time and only of the game itself, so it is the same on every PC online. The men inside are INVULNERABLE's business.
constexpr uint32_t kLoseHealth = 0x49C630, kLoseHealthSite = 0x43E26F, kVehicleClass = 0x5D8A58;
bool SquadsVehicle(uint8_t* vehicle) {
    auto mgr = Global<uint8_t*>(kObjectManager);
    if (!mgr || At<uint32_t>(vehicle, 0) != kVehicleClass) return false;
    const uint8_t team = Global<uint8_t>(kSquadTeam);
    auto lists = *reinterpret_cast<uint8_t***>(mgr + 4);
    if (!lists || team >= mgr[0x10]) return false;
    for (uint8_t* v = lists[team * mgr[0x11]]; v; v = At<uint8_t*>(v, 0x14))
        if (v == vehicle) return true;
    bool inside = false;
    ForEachSquadSoldier([&](uint8_t* s) { inside = inside || At<uint8_t*>(s, 0x267C) == vehicle; });
    return inside;
}
void __fastcall LoseHealth(uint8_t* vehicle, void*, float damage, void* by) {
    if (g_vehicles && damage > 0.0f && SquadsVehicle(vehicle)) return;
    reinterpret_cast<void(__thiscall*)(void*, float, void*)>(kLoseHealth)(vehicle, damage, by);
}

// MAX EXPERIENCE. A soldier has a rank (+0x2A18, 0-9) and a mask of the weapons he is trained with (+0x2A1C, 11 kinds) with a level for each
// (+0x2A20, 0-4). Nothing of that is changed: whoever asks gets the best, so that what he has earned himself stays and is what is saved.
// It counts for the soldiers of the players who have it on (+0x2B00: whose he is, in split screen and online); alone, for the whole squad.
constexpr uint32_t kRank = 0x42D150, kTrainedWith = 0x433210, kSkillOf = 0x435910, kAccuracy = 0x432F80, kUntrained = 0x434890;
constexpr uint32_t kLearns = 0x4358DE;    // here the game looks for the skill that grows at the end of a mission: his own
constexpr uint32_t kUntrainedSites[] = {0x41EA70, 0x44EDFE, 0x450DC2};
bool Expert(uint8_t* man) {
    if (!g_experts || man[0x10] != Global<uint8_t>(kSquadTeam) || At<int>(man, 4) != 1) return false;
    if (features::NetPlayers() < 2 && features::SplitScreenPlayers() < 2) return true;
    const int owner = At<int>(man, 0x2B00);
    return owner >= 0 && owner < 4 && (g_experts >> owner & 1);
}
__declspec(naked) int __fastcall RankWas(uint8_t*) {
    __asm {
        push esi
        mov esi, ecx
        mov eax, [esi]
        push 0x42D155
        ret
    }
}
__declspec(naked) int __fastcall TrainedWas(uint8_t*, void*, void*) {
    __asm {
        mov edx, [esp + 4]
        push esi
        push 0x433215
        ret
    }
}
__declspec(naked) uint8_t __fastcall SkillWas(uint8_t*, void*, int) {
    __asm {
        mov eax, [esp + 4]
        push esi
        push 0x435915
        ret
    }
}
__declspec(naked) float __fastcall AccuracyWas(uint8_t*, void*, int, float) {
    __asm {
        push esi
        mov esi, ecx
        push edi
        xor edi, edi
        push 0x432F86
        ret
    }
}
// Called by pointers the compiler doesn't see through: it would take from the few lines above which registers the game's function leaves alone.
int(__fastcall* volatile g_rankWas)(uint8_t*) = &RankWas;
int(__fastcall* volatile g_trainedWas)(uint8_t*, void*, void*) = &TrainedWas;
uint8_t(__fastcall* volatile g_skillWas)(uint8_t*, void*, int) = &SkillWas;
float(__fastcall* volatile g_accuracyWas)(uint8_t*, void*, int, float) = &AccuracyWas;
int __fastcall Rank(uint8_t* man) { return Expert(man) ? 9 : g_rankWas(man); }
int __fastcall Trained(uint8_t* man, void*, void* weapon) {
    if (!Expert(man)) return g_trainedWas(man, nullptr, weapon);
    const uint32_t own = At<uint32_t>(man, 0x2A1C);
    At<uint32_t>(man, 0x2A1C) = own | 0x7FF;
    const int kind = g_trainedWas(man, nullptr, weapon);
    At<uint32_t>(man, 0x2A1C) = own;
    return kind;
}
uint8_t __fastcall Skill(uint8_t* man, void*, int kind) {
    return reinterpret_cast<uint32_t>(_ReturnAddress()) != kLearns && Expert(man) ? 4 : g_skillWas(man, nullptr, kind);
}
float __fastcall Accuracy(uint8_t* man, void*, int what, float value) {
    if (!Expert(man)) return g_accuracyWas(man, nullptr, what, value);
    const int own = At<int>(man, 0x2A18);
    At<int>(man, 0x2A18) = 9;
    const float r = g_accuracyWas(man, nullptr, what, value);
    At<int>(man, 0x2A18) = own;
    return r;
}
int __fastcall Untrained(uint8_t* man) { return Expert(man) ? 0 : reinterpret_cast<int(__thiscall*)(void*)>(kUntrained)(man); }
bool ApplyExperts() {
    const uint8_t rank[] = {0x56, 0x8B, 0xF1, 0x8B, 0x06}, trained[] = {0x8B, 0x54, 0x24, 0x04, 0x56}, skill[] = {0x8B, 0x44, 0x24, 0x04, 0x56}, accuracy[] = {0x56, 0x8B, 0xF1, 0x57, 0x33, 0xFF};
    if (!patch::Matches(kRank, rank, sizeof rank) || !patch::Matches(kTrainedWith, trained, sizeof trained) || !patch::Matches(kSkillOf, skill, sizeof skill) ||
        !patch::Matches(kAccuracy, accuracy, sizeof accuracy))
        return false;
    bool ok = patch::WriteJump(kRank, reinterpret_cast<const void*>(&Rank)) && patch::WriteJump(kTrainedWith, reinterpret_cast<const void*>(&Trained)) &&
              patch::WriteJump(kSkillOf, reinterpret_cast<const void*>(&Skill)) && patch::WriteJump(kAccuracy, reinterpret_cast<const void*>(&Accuracy));
    for (uint32_t site : kUntrainedSites) ok = patch::HookCall(site, reinterpret_cast<const void*>(&Untrained), kUntrained) && ok;
    return ok;
}

std::unordered_map<uint8_t*, float> g_fullHealth;  // highest health seen per soldier this level
void* g_healthLevel = nullptr;

void KeepHealth() {
    void* mgr = Global<void*>(kObjectManager);
    if (mgr != g_healthLevel) g_fullHealth.clear(), g_healthLevel = mgr;
    ForEachSquadSoldier([](uint8_t* s) {
        float& health = *reinterpret_cast<float*>(s + 0x54);
        float& full = g_fullHealth[s];
        if (health > full) full = health;
        if (health > 0.0f && health < full) health = full;   // the dead stay dead
    });
}

void Upkeep() {
    static int frames = 0;
    if (!InMission()) return;
#ifndef DS_DIST
    static const bool healths = testenv("DS_HEALTHS") != nullptr;   // tests: how the squad is, and its rounds
    if (static int n = 0; healths && features::ProbeTest() && ++n % 120 == 0)
        ForEachSquadSoldier([](uint8_t* s) {
            void* gun = At<void*>(s, 0x26B0);
            void* kind = gun ? At<void*>(gun, 0x24) : nullptr;
            dslog::Write("Test: health %d: owner %d %.1f, holds %s, %d rounds", n, At<int>(s, 0x2B00), At<float>(s, 0x54), kind ? At<const char*>(kind, 4) : "-", gun ? features::KitRounds(gun) : 0);
        });
    static const char* const test = testenv("DS_EXPERT");   // tests: whose soldiers have it (a bit each); everybody's rank and skills
    static int ticks = 0;
    if (test && features::ProbeTest() && (++ticks == 200 || ticks == 400)) {
        if (ticks == 400) features::SetExperts(atoi(test));
        ForEachSquadSoldier([](uint8_t* s) {
            void* gun = At<void*>(s, 0x26B0);
            const int kind = gun ? Trained(s, nullptr, gun) : 0;
            dslog::Write("Test: experts %X, owner %d, own rank %d mask %X: rank %d, his weapon's kind %X level %d, accuracy x %.3f, untrained %d", g_experts, At<int>(s, 0x2B00), At<int>(s, 0x2A18), At<uint32_t>(s, 0x2A1C),
                         Rank(s), kind, kind ? Skill(s, nullptr, kind) : -1, Accuracy(s, nullptr, 1, 1.0f), Untrained(s));
        });
    }
#endif
    if (g_infHealth) KeepHealth();
    // Invulnerability is a flag on each soldier: mark the ones that joined the squad since (Foley rescued, ...).
    if (Global<int>(kPlayerDamage) == 0 && ++frames % 60 == 0)
        reinterpret_cast<void(__cdecl*)(int)>(kSetPlayerDamage)(0);
}

void DrawNotice() {
    if (!g_noticeUntil || GetTickCount64() > g_noticeUntil) return;
    void* font = Global<void*>(0x60EDB8);
    void* renderer = Global<void*>(0x63C924);
    if (!font || !renderer) return;
    const int w = At<int>(renderer, 0x40688), h = At<int>(renderer, 0x4068C);
    const char* text = "CHEATS UNLOCKED - OPTIONS > CHEATS";
    const int tw = overlay::TextWidth(font, text);
    const float boxW = tw + h * 0.08f, boxH = h * 0.085f, top = h * 0.015f;
    const float box[1][4] = {{(w - boxW) / 2, top, boxW, boxH}};
    overlay::FillRects(box, 1, 0xC0000000);
    overlay::DrawLabel(font, text, (w - tw) / 2, static_cast<int>(top + h * 0.0575f), 0xFF80FF80);
}

void __cdecl Frame() {
    reinterpret_cast<void(__cdecl*)()>(kFrameThunk)();  // input poll + the game's own unlock check
    if (!g_unlocked && Global<int>(kGameFlag)) g_unlocked = 1;   // start-up option X
    CheckPads();
    static uint32_t seen = g_unlocked;
    if (g_unlocked && !seen) {
        SaveUnlocked();
        g_noticeUntil = GetTickCount64() + 4000;
    }
    seen = g_unlocked;
    Upkeep();
    const double t0 = framerec::Now();
    if (features::NetPlayers() >= 2) features::CustomiseStep();
    features::OnFrameFreeCam();   // after the input poll: its pad look adds to this frame's mouse state
    features::OnFrameTurret();
    features::OnFrameGrenades();
    framerec::NoteTime("free camera / turret", t0);
}

// --- saves ------------------------------------------------------------------------------------------------------------

int __fastcall WriteHeader(void* self, void*, uint8_t* header) {
    const int r = reinterpret_cast<int(__thiscall*)(void*, uint8_t*)>(kHeaderWrite)(self, header);
    if (g_infHealth) At<uint32_t>(header, 0x50) |= kSaveInfHealth;
    if (g_vehicles) At<uint32_t>(header, 0x50) |= kSaveVehicles;
    if (RowValue(kExperts)) At<uint32_t>(header, 0x50) |= kSaveExperts;
    if (features::SaveWithRover()) At<uint32_t>(header, 0x50) |= kSaveRover;
    At<uint32_t>(header, 0x50) |= features::DifficultySaveFlags();
    return r;
}

void __cdecl NoteLoadedHeader(const uint8_t* header) {
    const uint32_t flags = *reinterpret_cast<const uint32_t*>(header + 0x50);
    const int trooper = *reinterpret_cast<const uint16_t*>(header + 0x54);
    g_infHealth = (flags & kSaveInfHealth) != 0, g_vehicles = (flags & kSaveVehicles) != 0, g_experts = (flags & kSaveExperts) != 0;
    features::SavedWithRover((flags & kSaveRover) != 0);
    features::NoteSavedDifficulty(flags);
    const bool cheats = !(flags & 1) || (flags & 2) || !(flags & 4) || (flags & 8) || trooper || g_infHealth || g_vehicles || g_experts;
    if (cheats && !g_unlocked) {
        g_unlocked = 1;
        SaveUnlocked();
    }
    if (cheats) dslog::Write("Cheats: save with cheats loaded (flags 0x%X, trooper level %d)", flags, trooper);
}

// At 0x415E45 (call FUN_00415ed0, ecx = the saver, esi = the header read from the file).
__declspec(naked) void ApplyHeaderStub() {
    __asm {
        push ecx
        push esi
        call NoteLoadedHeader
        add esp, 4
        pop ecx
        mov eax, kHeaderApply
        jmp eax
    }
}

}  // namespace

bool features::CheatsActive() {
    return Trooper() > 0 || Global<int>(kEnemyZero) != 0 || Global<int>(kPlayerDamage) == 0 ||
           Global<int>(kInfAmmoFlag) != 0 || Global<int>(kEnemyAi) == 0 || g_infHealth || g_vehicles || g_experts;
}

namespace {
int RowNamed(const char* name) {
    static const char* const kNames[kRows] = {"invulnerable", "infinite_health", "infinite_ammo", "enemy_ai", "shoot_moving", "invincible_vehicles", "max_experience"};
    for (int i = 0; i < kRows; ++i)
        if (strcmp(name, kNames[i]) == 0) return i;
    return -1;
}
}  // namespace

bool features::CheatOn(const char* name, int player) {
    const int row = RowNamed(name);
    if (row == kExperts) return player >= 0 && player < 4 && (g_experts >> player & 1);
    return row >= 0 && RowValue(row) != 0;
}

int features::Experts() { return g_experts; }
void features::SetExperts(int players) { g_experts = players & 0xF; }
bool features::SetCheat(const char* name, bool on, int player) {
    const int row = RowNamed(name);
    if (row < 0) return false;
    if (row == kExperts) {   // each player has his own
        if (player < 0 || player > 3 || CheatOn(name, player) == on) return true;
        g_experts ^= 1 << player;
        dslog::Write("Cheats: %s %s, player %d", kRowText[row], on ? "on" : "off", player + 1);
        return true;
    }
    if ((RowValue(row) != 0) != on) {
        SetRow(row, on);
        if (row == kMoveFire) RememberMoveFire();
    }
    return true;
}

// Online the cheats, the trainer's vehicles and missions and the free camera are the host's, until he lets everyone have them. Asked in
// step on every PC: who is still there and the switch are the same everywhere in the same frame.
namespace { bool g_forAll = false; }
bool features::CheatsForAll() { return g_forAll; }
void features::SetCheatsForAll(bool on) {
    if (on != g_forAll) dslog::Write("Cheats: for %s", on ? "everyone" : "the host only");
    g_forAll = on;
}
bool features::IsHost(int player) {
    const int n = NetPlayers();
    if (n < 2 || net::Alone()) return true;
    int host = 0;
    while (host < n - 1 && SeatEmpty(host)) ++host;   // (he left: the first who is still there)
    return player == host;
}
bool features::MayCheat(int player) { return g_forAll || IsHost(player); }

uint32_t features::CheatBits() {
    uint32_t bits = g_forAll ? 0x80 : 0;
    for (int i = 0; i < kExperts; ++i) bits |= RowValue(i) ? 1u << i : 0;
    return bits;
}
void features::SetCheatBits(uint32_t bits) {
    SetCheatsForAll((bits & 0x80) != 0);
    for (int i = 0; i < kExperts; ++i)   // (MAX EXPERIENCE goes by itself: Experts)
        if ((RowValue(i) != 0) != ((bits >> i & 1) != 0)) SetRow(i, (bits >> i & 1) != 0);
}

bool features::CheatsUnlocked() { return g_unlocked != 0; }

const char* features::CheatsText(uint32_t hash) {
    return hash >= kTextBase && hash <= kTextBase + kRows ? kRowText[hash - kTextBase] : nullptr;
}

void features::ApplyCheats() {
    static bool done = false;
    if (done) return;
    done = true;
    DWORD v = 0, size = sizeof v;
    if (RegGetValueA(HKEY_LOCAL_MACHINE, kRegKey, "CheatsUnlocked", RRF_RT_REG_DWORD, nullptr, &v, &size) != ERROR_SUCCESS || v)
        g_unlocked = 1, g_registryUnlocked = true;   // unlocked from the start: the free camera and the sandbox need it

    if (!patch::HookCall(kLoseHealthSite, reinterpret_cast<const void*>(&LoseHealth), kLoseHealth)) dslog::Write("[fail] Cheats: invincible vehicles");
    if (!ApplyExperts()) dslog::Write("[fail] Cheats: max experience");

    const uint8_t raise[6] = {0x8B, 0x82, 0xEC, 0, 0, 0};
    uint8_t call[6] = {0xE8, 0, 0, 0, 0, 0x90};
    const uint32_t to = reinterpret_cast<uint32_t>(&RaiseStub) - (kRaiseSite + 5);
    memcpy(call + 1, &to, 4);
    if (patch::HookCall(kMovingSite, reinterpret_cast<const void*>(&MovingToFire), kMoving) &&
        patch::Matches(kRaiseSite, raise, sizeof raise) && patch::Write(kRaiseSite, call, sizeof call)) {
        size = sizeof v;
        if (RegGetValueA(HKEY_LOCAL_MACHINE, kRegKey, "ShootWhileMoving", RRF_RT_REG_DWORD, nullptr, &v, &size) == ERROR_SUCCESS) g_moveFire = v != 0;
    } else dslog::Write("[fail] Cheats: shoot while moving");

    for (uint32_t site : kFlagOperands) {
        const uint32_t game = kGameFlag;
        if (!patch::Matches(site, &game, 4)) {
            dslog::Write("[fail] Cheats: unexpected bytes at 0x%08X - not applied", site);
            return;
        }
    }
    const uint32_t create = kCreate, setup = kSetup, update = kUpdate;
    const uint8_t capacity = 3;
    if (!patch::Matches(kVtable + 4, &create, 4) || !patch::Matches(kVtable + 0xC, &setup, 4) ||
        !patch::Matches(kVtable + 0x10, &update, 4) || !patch::Matches(kCapacityImm, &capacity, 1)) {
        dslog::Write("[fail] Cheats: cheat screen not recognised - not applied");
        return;
    }
    const uint32_t ours = reinterpret_cast<uint32_t>(&g_unlocked);
    for (uint32_t site : kFlagOperands) patch::Write(site, &ours, 4);
    patch::WriteValue<uint8_t>(kCapacityImm, static_cast<uint8_t>(4 + kRows));
    patch::WriteValue(kVtable + 4, reinterpret_cast<uint32_t>(&Create));
    patch::WriteValue(kVtable + 0xC, reinterpret_cast<uint32_t>(&Setup));
    patch::WriteValue(kVtable + 0x10, reinterpret_cast<uint32_t>(&Update));
    const bool frame = patch::HookCall(kFrameCall, reinterpret_cast<const void*>(&Frame), kFrameThunk);
    const bool write = patch::HookCall(kHeaderWriteCall, reinterpret_cast<const void*>(&WriteHeader), kHeaderWrite);
    const bool load = patch::HookCall(kHeaderApplyCall, reinterpret_cast<const void*>(&ApplyHeaderStub), kHeaderApply);
    overlay::AddLateDraw(&DrawNotice);
    dslog::Write("Cheats: menu installed (unlocked %d, frame %d, save %d/%d)", g_unlocked, frame, write, load);
}
