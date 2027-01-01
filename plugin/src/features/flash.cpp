// Shooting from a vehicle or a mounted gun, looking through its sight.
//
// Every shot of a soldier (0x4A1C3A -> 0x4A4740) makes a flame at the muzzle (0x4A1F00: up to three effects), a cannon and a
// rocket smoke, too (0x4A23E0). In the first person the eye is right
// behind it. And when he sits in something with tracks the game turned his whole view white for half a second as well (0x4A480E): meant for a tank's
// slow cannon, but it came with every round of its machine guns, too, so the gunner saw nothing at all.
// Now: no white view, and flame and smoke aren't drawn in the shooter's own first person view. Everybody else sees them, and they are there for the game as
// before: effects take random numbers and places in a list, which have to stay alike on all PCs online.
#include <windows.h>

#include <cstdint>

#include "core/log.h"
#include "core/patch.h"
#include "features/features.h"

namespace {
constexpr uint32_t kBlock0 = 0x60F5B8, kBlockSize = 0x478, kView = 0x63C9E8;
constexpr uint32_t kFireSite = 0x4A1C3A, kFire = 0x4A4740, kWhiteSite = 0x4A480E, kWhite = 0x4D2C30;
constexpr uint32_t kMakeSites[] = {0x4A1F28, 0x4A2180, 0x4A2413, 0x4A24EF}, kMake = 0x4F0B10, kGlowSite = 0x4A21EE, kGlow = 0x4F0A10;
constexpr uint32_t kDrawSite = 0x4F14BF, kDrawOn = 0x4F14C9, kDrawNext = 0x4F18C5;

template <class T> T& At(void* p, uint32_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }

struct Hidden { void* effect; uint32_t born; int view; };   // view: -1 = every view of this PC
Hidden g_hidden[64] = {};
unsigned g_next = 0;
int g_hide = 0, g_hideView = 0;   // while a shot of somebody in the first person makes its flame

void Keep(void* effect) {
    if (effect && g_hide) g_hidden[g_next++ % 64] = {effect, At<uint32_t>(effect, 0xA0), g_hideView};
}
void* __fastcall Make(void* list, void*, void* at, int kind, int model) {
    void* e = reinterpret_cast<void*(__thiscall*)(void*, void*, int, int)>(kMake)(list, at, kind, model);
    Keep(e);
    return e;
}
void* __fastcall Glow(void* list, void*, void* at, float size, int ms) {
    void* e = reinterpret_cast<void*(__thiscall*)(void*, void*, float, int)>(kGlow)(list, at, size, ms);
    Keep(e);
    return e;
}
void __fastcall White(void*, void*, int, int, int, int) {}

void __fastcall Fire(void* weapon, void*, void* man, int third) {
    g_hide = 0;
    if (auto* block = At<uint8_t*>(man, 0x23C0); block && At<void*>(man, 0x267C)) {
        const int player = static_cast<int>((reinterpret_cast<uint32_t>(block) - kBlock0) / kBlockSize);
        const bool online = features::NetPlayers() >= 2;
        g_hide = At<int>(block, 0x318) == 1 && (!online || player == features::NetPlayer());
        g_hideView = online ? -1 : At<int>(block, 0x3C4);
    }
#ifndef DS_DIST
    static const char* const old = testenv("DS_FLASHOLD");
    if (old) g_hide = 0;
    if (static int told = 0; features::ProbeTest() && At<void*>(man, 0x267C) && told++ < 12) dslog::Write("Test: a shot from a seat, mode %d, flame %s", At<uint8_t*>(man, 0x23C0) ? At<int>(At<uint8_t*>(man, 0x23C0), 0x318) : -1, g_hide ? "hidden" : "seen");
#endif
    reinterpret_cast<void(__thiscall*)(void*, void*, int)>(kFire)(weapon, man, third);
    g_hide = 0;
}

int __cdecl IsHidden(void* effect) {
    for (const Hidden& h : g_hidden)
        if (h.effect == effect && h.born == At<uint32_t>(effect, 0xA0) && (h.view < 0 || h.view == *reinterpret_cast<const int*>(kView))) return 1;
    return 0;
}
__declspec(naked) void DrawStub() {   // esi the effect, ebp 1
    __asm {
        pushad
        push esi
        call IsHidden
        add esp, 4
        test eax, eax
        popad
        jne skip
        test dword ptr [esi + 0xB4], 0x800000
        push kDrawOn
        ret
    skip:
        mov dword ptr [esi + 0xC0], 1
        push kDrawNext
        ret
    }
}
}  // namespace

void features::ApplyMuzzleFlash() {
    static bool tried = false;
    if (tried) return;
    tried = true;
    static constexpr uint8_t draw[] = {0xF7, 0x86, 0xB4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00};
    bool ok = patch::Matches(kDrawSite, draw, sizeof draw) && patch::HookCall(kFireSite, reinterpret_cast<const void*>(&Fire), kFire);
    for (uint32_t site : kMakeSites) ok = ok && patch::HookCall(site, reinterpret_cast<const void*>(&Make), kMake);
    ok = ok && patch::HookCall(kGlowSite, reinterpret_cast<const void*>(&Glow), kGlow) && patch::WriteJump(kDrawSite, reinterpret_cast<const void*>(&DrawStub));
#ifndef DS_DIST
    if (!testenv("DS_FLASHOLD"))
#endif
        ok = patch::HookCall(kWhiteSite, reinterpret_cast<const void*>(&White), kWhite) && ok;
    dslog::Write(ok ? "[ok]   Seats: no flame in the gunner's eyes" : "[fail] Seats: the muzzle flash");
}
