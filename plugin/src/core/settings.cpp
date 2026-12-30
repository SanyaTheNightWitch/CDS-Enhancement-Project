#include "core/settings.h"

#include <windows.h>

#include <initializer_list>
#include <utility>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "core/log.h"
#include "core/patch.h"

namespace {
constexpr char kKey[] = "SOFTWARE\\Pivotal Games\\Conflict Desert Storm\\Enhancements";
settings::Values g_values;

void Read(HKEY key, const char* name, uint32_t& value, uint32_t lo, uint32_t hi) {
    DWORD v, size = sizeof v, type;
    if (RegQueryValueExA(key, name, nullptr, &type, reinterpret_cast<BYTE*>(&v), &size) == ERROR_SUCCESS &&
        type == REG_DWORD)
        value = std::clamp<uint32_t>(v, lo, hi);
}

void Read(HKEY key, const char* name, bool& value) {
    uint32_t v = value;
    Read(key, name, v, 0, 1);
    value = v != 0;
}

bool Put(HKEY key, const char* name, uint32_t value) {
    DWORD v = value;
    return RegSetValueExA(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&v), sizeof v) == ERROR_SUCCESS;
}
// Two places. The game is a 32-bit program without a manifest, so what it writes to HKEY_LOCAL_MACHINE lands in Windows' VirtualStore
// of the user. On one player's PC that was gone at the next start although the writing had worked (every setting back to its default,
// 0.4.1). So the settings are written to HKEY_CURRENT_USER as well, which Windows doesn't redirect.
const char* ReadPlace(HKEY root) {
    HKEY key;
    if (RegOpenKeyExA(root, kKey, 0, KEY_READ, &key) != ERROR_SUCCESS) return "no key";
    const bool saved = RegQueryValueExA(key, "Language", nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS ||
                       RegQueryValueExA(key, "HudScaling", nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS;
    Read(key, "HudScaling", g_values.hudScaling);
    Read(key, "HudScalePercent", g_values.hudScalePercent, 25, 400);
    Read(key, "Controller", g_values.controller);
    Read(key, "PadDeadzone", g_values.padDeadzone, 0, 90);
    Read(key, "FpsCap", g_values.fpsCap, 0, 1000);
    if (g_values.fpsCap == 0 || g_values.fpsCap > 240) g_values.fpsCap = 240;  // 240 is the most (older "unlimited")
    Read(key, "FpsCapToRefresh", g_values.fpsCapToRefresh);
    Read(key, "UnlimitedSaves", g_values.unlimitedSaves);
    Read(key, "SplitScreenLayout", g_values.splitScreenLayout, 0, 1);
    Read(key, "DiscordPresence", g_values.discordPresence);
    Read(key, "DisplayMode", g_values.displayMode, 0, 2);
    Read(key, "SkipIntro", g_values.skipIntro);
    Read(key, "SkipCutscenes", g_values.skipCutscenes);
    Read(key, "Language", g_values.language, 0, 5);
    Read(key, "Antialiasing", g_values.antialiasing, 0, 16);
    Read(key, "Anisotropy", g_values.anisotropy, 0, 16);
    Read(key, "MouseAcceleration", g_values.mouseAcceleration);
    Read(key, "VSync", g_values.vsync);
    Read(key, "PerfOverlay", g_values.perfOverlay);
    RegCloseKey(key);
    return saved ? "yes" : "nothing saved";
}

// For the log: does Windows redirect our writes?
const char* Rights() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return "rights unknown";
    DWORD admin = 0, redirected = 0, size;
    GetTokenInformation(token, TokenElevation, &admin, sizeof admin, &size);
    GetTokenInformation(token, TokenVirtualizationEnabled, &redirected, sizeof redirected, &size);
    CloseHandle(token);
    return admin ? "as administrator" : redirected ? "normal rights, redirected by Windows" : "normal rights, not redirected";
}

// Every value, also when one fails; then the language is read again. 0: all is there.
LSTATUS WritePlace(HKEY root, const settings::Values& v) {
    HKEY key;
    if (const LSTATUS r = RegCreateKeyExA(root, kKey, 0, nullptr, 0, KEY_WRITE, nullptr, &key, nullptr); r != ERROR_SUCCESS) return r;
    bool ok = true;
    for (const auto& [name, value] : std::initializer_list<std::pair<const char*, uint32_t>>{
             {"HudScaling", v.hudScaling},
             {"HudScalePercent", v.hudScalePercent},
             {"Controller", v.controller},
             {"PadDeadzone", v.padDeadzone},
             {"FpsCap", v.fpsCap},
             {"FpsCapToRefresh", v.fpsCapToRefresh},
             {"SplitScreenLayout", v.splitScreenLayout},
             {"DiscordPresence", v.discordPresence},
             {"DisplayMode", v.displayMode},
             {"SkipIntro", v.skipIntro},
             {"SkipCutscenes", v.skipCutscenes},
             {"Language", v.language},
             {"Antialiasing", v.antialiasing},
             {"Anisotropy", v.anisotropy},
             {"MouseAcceleration", v.mouseAcceleration},
             {"VSync", v.vsync},
             {"PerfOverlay", v.perfOverlay},
         })
        ok = Put(key, name, value) && ok;
    RegCloseKey(key);
    DWORD now = 0, size = sizeof now;
    if (RegOpenKeyExA(root, kKey, 0, KEY_READ, &key) != ERROR_SUCCESS) return ERROR_FILE_NOT_FOUND;
    const LSTATUS r = RegQueryValueExA(key, "Language", nullptr, nullptr, reinterpret_cast<BYTE*>(&now), &size);
    RegCloseKey(key);
    return r != ERROR_SUCCESS ? r : ok && now == v.language ? ERROR_SUCCESS : ERROR_WRITE_FAULT;
}

// Tests: DS_GFX = "DrawDistance=1,Shadows=0,..." instead of the launcher's own display options.
int __fastcall Option(void* key, void*, const char* name, uint32_t* out) {
    const int had = reinterpret_cast<int(__thiscall*)(void*, const char*, uint32_t*)>(0x4C1440)(key, name, out);
    const char* at = strstr(testenv("DS_GFX"), name);
    dslog::Write("Option %s: saved %d (%u)%s%s", name, had, had ? *out : 0, at ? ", test " : "", at ? at : "");
    if (!at) return had;
    *out = atoi(at + strlen(name) + 1);
    return 1;
}
}  // namespace

const settings::Values& settings::Get() { return g_values; }

void settings::Load() {
    if (testenv("DS_GFX"))
        for (uint32_t site : {0x447D7C, 0x447D9A, 0x447DB8, 0x447DD6, 0x447DF4, 0x447E12, 0x447E30, 0x447E51, 0x447E6F, 0x447E8D, 0x447EAB})
            patch::HookCall(site, reinterpret_cast<const void*>(&Option), 0x4C1440);
    // The user's own copy last: every Save writes it, so it is never the older one.
    const char* machine = ReadPlace(HKEY_LOCAL_MACHINE);
    const char* user = ReadPlace(HKEY_CURRENT_USER);
    dslog::Write("Settings: read from machine: %s, user: %s; %s", machine, user, Rights());
    if (const char* t = testenv("DS_SET")) sscanf(t, "%u,%u,%u", &g_values.fpsCap, &g_values.padDeadzone, &g_values.displayMode), g_values.discordPresence = false, g_values.skipIntro = true;   // tests
    if (const char* t = testenv("DS_LANG")) g_values.language = std::clamp(atoi(t), 0, 5);
    const Values& v = g_values;
    dslog::Write("Settings: HudScaling=%d HudScalePercent=%u Controller=%d PadDeadzone=%u FpsCap=%u FpsCapToRefresh=%d "
                "SplitScreenLayout=%u DiscordPresence=%d DisplayMode=%u SkipIntro=%d SkipCutscenes=%d "
                "Antialiasing=%u Anisotropy=%u Language=%u",
                v.hudScaling, v.hudScalePercent, v.controller, v.padDeadzone, v.fpsCap, v.fpsCapToRefresh,
                v.splitScreenLayout, v.discordPresence, v.displayMode, v.skipIntro, v.skipCutscenes,
                v.antialiasing, v.anisotropy, v.language);
}

bool settings::Save(const Values& v) {
#ifndef DS_DIST
    if (testenv("DS_LAUNCHER")) {   // tests: the user's own game shares the key
        dslog::Write("Settings: not saved (test): cap %u, mode %u, AA %u, AF %u, HUD %d %u, pad %d %u, split %u, discord %d, intro %d, films %d, language %u, perf %d, vsync %d", v.fpsCap, v.displayMode, v.antialiasing, v.anisotropy, v.hudScaling, v.hudScalePercent, v.controller, v.padDeadzone, v.splitScreenLayout, v.discordPresence, v.skipIntro, v.skipCutscenes, v.language, v.perfOverlay, v.vsync);
        return false;
    }
#endif
    const LSTATUS machine = WritePlace(HKEY_LOCAL_MACHINE, v), user = WritePlace(HKEY_CURRENT_USER, v);
    const bool ok = machine == ERROR_SUCCESS || user == ERROR_SUCCESS;
    dslog::Write("%sSettings: %s, language %u (machine: %ld, user: %ld; 0 = written and read again)", ok ? "" : "[fail] ", ok ? "saved" : "NOT saved", v.language, machine, user);
    if (ok) g_values = v;
    return ok;
}
