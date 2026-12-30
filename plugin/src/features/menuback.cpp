// The controller in every menu: Cross / A goes on, Circle / B goes back. The original left it out in places:
// - KEY ASSIGNMENT (state 0x20): the button reader 0x450770 ignores every pad there (0x4507BF: cmp state,0x20; jne), so a player without a
//   keyboard couldn't leave. Waiting for a new key only takes keys and mouse buttons, so the rule isn't needed. A: new key, Triangle / Y:
//   clear (Backspace), Square / X: to DEFAULTS and back (Tab); while it waits, B or Esc leaves the key as it is.
// - YES / NO questions (0x15 - 0x1A, vtable 0x5D97B8): B or Esc is NO (0x4A6D80).
// - Pause (0xF, 0x472120): B is CONTINUE. Not MENU_BACK, that is Esc too, which has just opened it.
// - Objectives (0xD, 0x470F90): B or Esc closes them, not only the button that opened them.
// - Briefing (0x14) and the medals after a mission (0x10): A, Enter or Space go on as well.
//
// Skipping a mission's cutscene: Cross / A, Enter or Space. MOVIE_CANCEL (Esc, Circle / B, the mouse button) is no longer asked for (netlink.cpp's
// Button answers 0); the scripts' cancel queries get the press through MovieSkipFlag (cinematics.cpp). The press is kept from the game until it is
// let go (SwallowSkipKeys), or the soldier would crouch (Space) or reload (A) when he has the controls again.
#include <windows.h>

#include <cstdint>

#include "core/log.h"
#include "core/patch.h"
#include "features/features.h"
#include "features/padlayout.h"

namespace {
constexpr uint32_t kState = 0x617C18, kSetState = 0x47EF20, kBackPressed = 0x478380, kForwardPressed = 0x478440, kKeyPressed = 0x539DD0;
constexpr uint32_t kWaiting = 0x754C6C;      // asks for a key: 1 = not there yet
constexpr uint32_t kKeyTable = 0x753940;     // a dword a key (DirectInput codes), 0 = up
constexpr uint32_t kPadButtons = 0x7541B8, kPadSize = 0x150;   // bit 2 = pressed this frame

template <class T>
T& At(uintptr_t a) { return *reinterpret_cast<T*>(a); }
void SetState(uint32_t s) { reinterpret_cast<void(__cdecl*)(uint32_t)>(kSetState)(s); }
bool Back() { return reinterpret_cast<int(__cdecl*)(int)>(kBackPressed)(0) != 0; }
bool KeyPressed(int code) { return reinterpret_cast<int(__cdecl*)(int)>(kKeyPressed)(code) != 0; }
bool PadPressed(int button) {
    if (At<int>(kWaiting)) return false;
    for (int j = 0; j < features::PadCount(); ++j)
        if (At<uint32_t>(kPadButtons + j * kPadSize + button * 4) & 2) return true;
    return false;
}
bool PadHeld(int button) {
    for (int j = 0; j < 8; ++j)
        if (features::ReadJoystick(j) >> button & 1) return true;
    return false;
}

int __cdecl EnterOrA(int key) { return KeyPressed(key) || reinterpret_cast<int(__cdecl*)(int)>(kForwardPressed)(0); }
int __cdecl TabOrSquare(int key) { return KeyPressed(key) || PadPressed(3); }
int __cdecl EraseOrTriangle(int key) { return KeyPressed(key) || PadPressed(0); }
void __fastcall KeyDefaults(void* screen, void*) {
    reinterpret_cast<void(__thiscall*)(void*)>(0x445C20)(screen);
    padlayout::ApplyToGame();   // default.key has back on Triangle / Y
}
int __fastcall KeysUpdate(uint8_t* screen, void*) {
    if (screen[0x25] && (features::KeyWaitLeft() || (!At<int>(kWaiting) && At<uint16_t>(0x754C5A) == 1))) screen[0x25] = 0;   // B, or Esc
    return reinterpret_cast<int(__thiscall*)(void*)>(0x4457E0)(screen);
}
int __fastcall YesNoUpdate(void* screen, void*) {
    if (Back()) return reinterpret_cast<int(__cdecl*)()>(0x4A6D80)();
    return reinterpret_cast<int(__thiscall*)(void*)>(0x4A6E10)(screen);
}
void Play(uint32_t latch) {   // as CONTINUE does; the button counts as let go
    for (int i = 0; i < 4; ++i) At<uint32_t>(latch + i * 0x478) = 0;   // whoever opened it (each player's block has one)
    SetState(0xE);
    reinterpret_cast<void(__cdecl*)()>(0x47A0F0)();
}
int __fastcall PauseUpdate(void* screen, void*) {
    if (PadPressed(1)) return Play(0x60F924), 0;
    return reinterpret_cast<int(__thiscall*)(void*)>(0x472120)(screen);
}
int __fastcall ObjectivesUpdate(void* screen, void*) {
    if (PadPressed(1) || KeyPressed(1)) return Play(0x60F920), features::SwallowSkipKeys(), 0;   // (Esc would open the pause at once)
    return reinterpret_cast<int(__thiscall*)(void*)>(0x470F90)(screen);
}
int __cdecl GoOn(int) {   // the briefing, the medals: back or on, both lead on
    return Back() || reinterpret_cast<int(__cdecl*)(int)>(kForwardPressed)(0) || (!features::NetShared() && KeyPressed(0x39));
}

uint32_t g_swallowPads = 0;   // bit = joystick
int g_swallowKeys = 0;        // frames left after they are up
constexpr int kSkipKeys[] = {0x01, 0x1C, 0x39, 0x9C};   // Esc, Enter, Space, Enter on the number pad
}  // namespace

// Waiting for a key: B, once it is let go again (its press would leave the screen otherwise). True = it doesn't wait any longer.
bool features::KeyWaitLeft() {
    static bool armed = false, cancel = false;
    if (!At<int>(kWaiting)) return armed = cancel = false;
    const bool down = PadHeld(1);
    if (!down && cancel) return At<int>(kWaiting) = 0, armed = cancel = false, true;
    if (!down) armed = true;
    else if (armed) cancel = true;
    return false;
}

bool features::SkipHeld() {
    if (!GameFocused() || PadMenuOpen()) return false;   // (the open trainer has them)
    return KeyHeld(VK_RETURN) || KeyHeld(VK_SPACE) || PadHeld(2);
}
void features::SwallowSkipKeys() { g_swallowPads = 0xFF, g_swallowKeys = 3; }
uint32_t features::PadSwallowed(int j, uint32_t held) {   // Cross / A held since a skip: not yet
    if (!(held & (1u << 2))) g_swallowPads &= ~(1u << j);
    return g_swallowPads >> j & 1 ? held & ~(1u << 2) : held;
}
features::KeysAway::KeysAway() {
    on = g_swallowKeys > 0;
    for (int i = 0; on && i < 4; ++i) was[i] = At<uint32_t>(kKeyTable + kSkipKeys[i] * 4), At<uint32_t>(kKeyTable + kSkipKeys[i] * 4) = 0;
}
features::KeysAway::~KeysAway() {
    for (int i = 0; on && i < 4; ++i) At<uint32_t>(kKeyTable + kSkipKeys[i] * 4) = was[i];
}
void features::OnFrameSwallow() {
    if (g_swallowKeys > 0 && !KeyHeld(VK_ESCAPE) && !KeyHeld(VK_RETURN) && !KeyHeld(VK_SPACE)) --g_swallowKeys;
}

void features::ApplyMenuBack() {
    static bool done = false;
    if (done) return;
    done = true;
    const uint8_t jne = 0x75, jmp = 0xEB;
    bool ok = patch::Matches(0x4507C6, &jne, 1) && patch::Write(0x4507C6, &jmp, 1);
    ok = patch::HookCall(0x445A7F, reinterpret_cast<const void*>(&EnterOrA), kKeyPressed) && ok;
    ok = patch::HookCall(0x4459ED, reinterpret_cast<const void*>(&TabOrSquare), kKeyPressed) && ok;
    ok = patch::HookCall(0x445A9E, reinterpret_cast<const void*>(&EraseOrTriangle), kKeyPressed) && ok;
    ok = patch::HookCall(0x445A62, reinterpret_cast<const void*>(&KeyDefaults), 0x445C20) && ok;
    ok = patch::HookCall(0x402415, reinterpret_cast<const void*>(&GoOn), kBackPressed) && ok;
    ok = patch::HookCall(0x459C85, reinterpret_cast<const void*>(&GoOn), kBackPressed) && ok;
    const struct { uint32_t slot, was; const void* now; } kSlots[] = {
        {0x5D8BC8, 0x4457E0, reinterpret_cast<const void*>(&KeysUpdate)}, {0x5D97C8, 0x4A6E10, reinterpret_cast<const void*>(&YesNoUpdate)},
        {0x5D9218, 0x472120, reinterpret_cast<const void*>(&PauseUpdate)}, {0x5D9160, 0x470F90, reinterpret_cast<const void*>(&ObjectivesUpdate)}};
    for (const auto& s : kSlots) ok = patch::Matches(s.slot, &s.was, 4) && patch::WriteValue(s.slot, reinterpret_cast<uint32_t>(s.now)) && ok;
    dslog::Write(ok ? "[ok]   Menus: the controller gets in and out everywhere" : "[fail] Menus: back by controller - unexpected bytes");
}
