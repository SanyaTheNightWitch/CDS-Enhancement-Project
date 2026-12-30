// Frame limiter. The message loop FUN_004115b0 calls the per-frame dispatcher FUN_0040de00 (update + render +
// present) at 0x4116EC; that call goes through Frame(), which waits until the next frame is due.
// Target = min(FpsCap, monitor refresh rate): unthrottled, the game runs at 1000+ fps, where even the fixed
// millisecond clock rounds some frame times to 0 and the game speeds up again.
#include <windows.h>

#include <cstdio>
#include <timeapi.h>
#ifndef DS_DIST
#include <dbghelp.h>
#pragma comment(lib, "dbghelp")
#endif

#include <algorithm>
#include <utility>

#include "core/log.h"
#include "core/patch.h"
#include "core/settings.h"
#include "features/features.h"
#include "features/framerec.h"

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

namespace {
constexpr uint32_t kFrameCallSite = 0x4116EC;
constexpr uint32_t kFrameDispatch = 0x40DE00;
constexpr uint32_t kGameWindow = 0x606A60;  // HWND global (created in FUN_00411470)
constexpr uint32_t kMaxFps = 240;           // the most the game runs at (whole-ms game clock; high-refresh monitors)

using FrameFn = void(__cdecl*)();
const FrameFn g_dispatch = reinterpret_cast<FrameFn>(kFrameDispatch);

LONGLONG g_freq = 0;
LONGLONG g_next = 0;
LONGLONG g_period = 0;       // 0 = unlimited
LONGLONG g_lastRefreshCheck = 0;
uint32_t g_targetFps = 0;
HANDLE g_timer = nullptr;
bool g_started = false;

LONGLONG Now() {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return t.QuadPart;
}

uint32_t MonitorRefresh() {
    HWND wnd = *reinterpret_cast<HWND*>(kGameWindow);
    MONITORINFOEXA mi{};
    mi.cbSize = sizeof mi;
    const char* device = nullptr;
    if (wnd && GetMonitorInfoA(MonitorFromWindow(wnd, MONITOR_DEFAULTTOPRIMARY), &mi)) device = mi.szDevice;
    DEVMODEA dm{};
    dm.dmSize = sizeof dm;
    if (!EnumDisplaySettingsA(device, ENUM_CURRENT_SETTINGS, &dm)) return 0;
    return dm.dmDisplayFrequency > 1 ? dm.dmDisplayFrequency : 0;  // 0/1 = "hardware default"
}

bool g_byVsync = false;  // cap left to V-Sync
uint32_t g_monitorHz = 0;
uint32_t g_vsyncSeen = 0xFFFFFFFF;  // (VsyncFps, VsyncProbeFps) the target was last computed for

void UpdateTarget() {
    const auto& s = settings::Get();
    // Online every frame is a sixtieth of a second on every PC: neither this player's limit nor the screen changes that (below).
    const uint32_t online = features::ProbeFps();
    uint32_t fps = online ? online : s.fpsCap;
    if (!online && s.fpsCapToRefresh) {
        const uint32_t hz = g_monitorHz;
        if (hz >= 30) fps = fps ? std::min(fps, hz) : hz;
    }
    // While V-Sync is being checked: twice the synced rate - clearly too fast if the driver ignores the interval,
    // but never uncapped.
    const uint32_t probe = online ? 0 : features::VsyncProbeFps();
    if (probe) fps = probe;
    // "No limit" still stops at 500 fps: the game clock counts whole milliseconds, so near 1000 fps frames get
    // dt = 0 and the frame timer reuses the previous frame's dt (early return at 0x4BA5C4) - the game speeds up.
    const bool unlimited = fps == 0;
    fps = unlimited ? kMaxFps : std::min(fps, probe ? 500u : kMaxFps);
    // V-Sync paces frames itself (every n-th refresh, never above 240 or the limit): a software cap would only fight
    // it with uneven waits.
    const uint32_t synced = online ? 0 : features::VsyncFps();
    const bool byVsync = synced >= 20;
    if (fps != g_targetFps || byVsync != g_byVsync) {
        g_targetFps = fps;
        g_byVsync = byVsync;
        g_period = byVsync ? 0 : g_freq / fps;
        g_next = 0;
        if (byVsync) dslog::Write("Frame cap: off - V-Sync paces frames at %u fps", synced);
        else dslog::Write("Frame cap: %u fps%s", fps, probe ? " (while checking V-Sync)" : "");
    }
}

void Start() {
    g_started = true;
    LARGE_INTEGER f;
    QueryPerformanceFrequency(&f);
    g_freq = f.QuadPart;
    timeBeginPeriod(1);
    g_timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    dslog::Write("Frame cap: %s timer", g_timer ? "high-resolution" : "Sleep(1)");
}

LONGLONG g_frameStart = 0;  // QPC when this frame's update + render began (after the cap wait)

#ifndef DS_DIST
// Tests: DS_STALL=<ms>: where the game stands still for longer than that: the calls on its stack, a few times.
void WatchStalls() {
    static const int least = testenv("DS_STALL") ? atoi(testenv("DS_STALL")) : 0;
    static HANDLE game = nullptr;
    if (least <= 0 || game) return;
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &game, 0, FALSE, DUPLICATE_SAME_ACCESS);
    CloseHandle(CreateThread(nullptr, 0, [](void*) -> DWORD {
        for (LONGLONG told = 0;; Sleep(15)) {
            const LONGLONG start = g_frameStart, now = Now();
            static int n = 0;
            if (!start || (now - start) * 1000 / g_freq < least) continue;
            if (told != start) told = start, n = 0;
            if (++n > 6 || SuspendThread(game) == DWORD(-1)) continue;
            CONTEXT c{};
            c.ContextFlags = CONTEXT_CONTROL;
            uint32_t found[14], count = 0, own[10], owns = 0;
            static const auto us = reinterpret_cast<uint32_t>(&WatchStalls) & ~0xFFFFFu;   // (near enough: this file's part of the plugin)
            if (GetThreadContext(game, &c)) {
                const auto* s = reinterpret_cast<const uint32_t*>(c.Esp);
                for (int i = 0; i < 900; ++i) {
                    MEMORY_BASIC_INFORMATION m;
                    if (i % 256 == 0 && (!VirtualQuery(s + i + 256, &m, sizeof m) || m.State != MEM_COMMIT)) break;
                    if (owns < 10 && s[i] > us - 0x300000 && s[i] < us + 0x300000 && VirtualQuery(reinterpret_cast<void*>(s[i]), &m, sizeof m) && m.Protect == PAGE_EXECUTE_READ &&
                        *reinterpret_cast<const uint8_t*>(s[i] - 5) == 0xE8) own[owns++] = s[i];
                    if (count < 14 && s[i] > 0x401005 && s[i] < 0x5D8000 && *reinterpret_cast<const uint8_t*>(s[i] - 5) == 0xE8) found[count++] = s[i];
                }
            }
            ResumeThread(game);
            char line[256];
            int at = snprintf(line, sizeof line, "Stall: %lld ms, at %08lX, calls", (now - start) * 1000 / g_freq, c.Eip);
            for (uint32_t i = 0; i < count; ++i) at += snprintf(line + at, sizeof line - at, " %X", found[i]);
            dslog::Write("%s", line);
            static const bool names = SymInitialize(GetCurrentProcess(), nullptr, TRUE);
            for (uint32_t i = 0; names && i < owns; ++i) {
                char room[sizeof(SYMBOL_INFO) + 200];
                auto* info = reinterpret_cast<SYMBOL_INFO*>(room);
                info->SizeOfStruct = sizeof *info, info->MaxNameLen = 200;
                if (DWORD64 by = 0; SymFromAddr(GetCurrentProcess(), own[i], &by, info)) dslog::Write("Stall:    in %s +%llX", info->Name, by);
            }
        }
    }, nullptr, 0, nullptr));
}
#endif

// Sleeps for most of the remaining time, then spins for the last ~1 ms for accuracy.
void WaitUntil(LONGLONG deadline) {
    const LONGLONG spin = g_freq / 1000;
    if (features::NetRelays())                              // the others wait for what comes in here: in slices of 2 ms
        for (LONGLONG now = Now(); deadline - now > spin * 4; now = Now()) {
            LARGE_INTEGER due;
            due.QuadPart = -20'000;
            if (g_timer) SetWaitableTimer(g_timer, &due, 0, nullptr, nullptr, FALSE), WaitForSingleObject(g_timer, INFINITE);
            else Sleep(1);
            features::NetRelay();
        }
    for (LONGLONG now = Now(); now < deadline; now = Now()) {
        LONGLONG left = deadline - now;
        if (left > spin * 2) {
            if (g_timer) {
                LARGE_INTEGER due;
                due.QuadPart = -((left - spin) * 10'000'000 / g_freq);  // relative, 100 ns units
                SetWaitableTimer(g_timer, &due, 0, nullptr, nullptr, FALSE);
                WaitForSingleObject(g_timer, INFINITE);
            } else {
                Sleep(1);
            }
        } else {
            YieldProcessor();
        }
    }
}

// The game reads mouse and keys at the end of its loop (0x4116F6), before the wait for the next frame: what it plays is as
// old as the wait was long. Online, where every bit of delay counts, the wait comes first.
constexpr uint32_t kPollSite = 0x4116F6, kPoll = 0x538520;
bool g_waited = false;
// Online everybody waits for the slowest PC, and a frame is a sixtieth of a second however long it took: one PC that needs longer slowed the game
// down for all. Most of that time goes into the picture (a weak graphics chip, a screen or somebody's limiter below 60). So a PC that falls
// behind leaves out a picture now and then, every second one if need be: the game goes on at its speed for everybody, only this screen shows
// fewer. More in a row only when that isn't enough, and none where the picture isn't what takes so long.
LONGLONG g_behind = 0;                                      // how late this frame begins, by this PC's own doing
LONGLONG g_begun = 0;
LONGLONG g_costShown = 0, g_costLeftOut = 0;                // what a frame takes with and without its picture, on average
bool g_leftOut = false;
int g_leftOutInRow = 0, g_sinceTried = 0;
uint32_t g_leftOutCount = 0;
// V-Sync at about 60: a picture goes out with a turn of the screen, so the next one has to begin right after a turn, or it misses its own and one
// late picture makes every second one late. So whole turns are made up, not parts, and when a picture is left out the rest of that turn goes
// without one too: then the next begins with the screen again. Where a picture takes longer than a turn anyway, that doesn't help: one is enough.
int g_notTwice = 0;
bool g_afterTwo = false;
bool Synced60() {
#ifndef DS_DIST
    static const bool old = testenv("DS_VSYNCOLD") != nullptr;
    if (old) return false;
#endif
    const uint32_t fps = features::VsyncFps();
    return fps >= 59 && fps <= 61;
}
bool LeaveOutSynced() {
    if (g_notTwice > 0) --g_notTwice;
    const bool after = g_afterTwo;                          // the picture before this frame began with the screen
    g_afterTwo = g_leftOutInRow == 2;
    if (after && g_behind > g_period / 2) g_notTwice = 600;
    if (!features::NetInStep()) return false;
    if (g_leftOutInRow == 1 && !g_notTwice) return g_behind > g_period / 20;
    if (g_leftOutInRow >= (g_behind > g_period * 5 / 2 ? 3 : g_behind > g_period * 3 / 2 ? 2 : 1) || g_behind < g_period * 9 / 10) return false;
    return g_costShown - g_costLeftOut > g_freq * 3 / 1000 || (++g_sinceTried > 300 && !(g_sinceTried = 0));
}
bool LeaveOut() {
    if (Synced60()) return LeaveOutSynced();
    if (!features::NetInStep() || g_behind <= g_period * 3 / 10) return false;
    if (g_leftOutInRow >= (g_behind > g_period * 5 / 2 ? 3 : g_behind > g_period * 3 / 2 ? 2 : 1)) return false;
    if (g_costShown - g_costLeftOut > g_freq * 3 / 1000) return true;
    return ++g_sinceTried > 300 ? g_sinceTried = 0, true : false;   // (it may have changed)
}
void WaitOnline() {
    const LONGLONG others = static_cast<LONGLONG>(features::NetWaitedMs() * g_freq / 1000.0), before = g_behind, now = Now();
    if (const LONGLONG took = now - g_begun - others; g_begun && took > 0 && took < g_freq / 10) {
        LONGLONG& cost = g_leftOut ? g_costLeftOut : g_costShown;
        cost += (took - cost) / 8;
    }
    g_behind = 0, g_leftOut = false;
    if (!g_period || features::NetFast()) return void(g_next = g_begun = 0);
    if (g_next) g_next += static_cast<LONGLONG>(features::NetPaceMs() * g_freq / 1000.0);
    if (!g_next) {
        g_next = now + g_period;
    } else if (now < g_next) {
        WaitUntil(g_next);
        g_next += g_period;
    } else {
        // Time spent waiting for the others is nothing to make up for: this PC was the faster one then. Nor is a standstill (something loading).
        const LONGLONG late = now - g_next;
        if (late < g_freq / 4) g_behind = std::clamp<LONGLONG>(late - others - (others > g_freq / 2000 ? before : 0), 0, g_period * 3);
        if (Synced60()) g_behind = std::max<LONGLONG>(0, g_behind - g_freq / 10000);   // 59.94 is a little late every time
        g_next = now - g_behind + g_period;
    }
#ifndef DS_DIST
    static const bool never = testenv("DS_ALLPICTURES") != nullptr;   // tests: as it was
    if (never) g_next += g_behind, g_behind = 0;
#endif
    g_leftOut = LeaveOut();
    g_begun = Now();
    g_leftOutInRow = g_leftOut ? g_leftOutInRow + 1 : 0;
    g_leftOutCount += g_leftOut;
}
void WaitForNext(LONGLONG now) {
    if (!g_period || features::NetFast()) return;
    if (g_next == 0 || now >= g_next) {
        g_next = now + g_period;  // slow frame (or first one): no wait, no catch-up burst
    } else {
        WaitUntil(g_next);
        g_next += g_period;
    }
}
void __cdecl Poll() {
    if (features::NetPlayers() && g_started) {
        WaitOnline();
        g_waited = true;
    }
    reinterpret_cast<void(__cdecl*)()>(kPoll)();
}

void __cdecl Frame() {
    if (!g_started) Start();
#ifndef DS_DIST
    WatchStalls();
#endif
    LONGLONG now = Now();
    const uint32_t vsyncState = features::VsyncFps() << 16 | features::VsyncProbeFps();
    if (g_lastRefreshCheck == 0 || now - g_lastRefreshCheck > g_freq * 2) {  // monitor / mode can change (alt-tab, window moved)
        g_lastRefreshCheck = now;
        const double t0 = framerec::Now();
        g_monitorHz = MonitorRefresh();
        UpdateTarget();
        if (const double ms = framerec::Now() - t0; ms > 2.0) {
            char note[64];
            snprintf(note, sizeof note, "framecap refresh check %.1f ms", ms);
            framerec::Note(note);
        }
    } else if (vsyncState != g_vsyncSeen) {
        UpdateTarget();
    }
    g_vsyncSeen = vsyncState;
    if (!g_waited) g_leftOut = false, WaitForNext(now);
    g_waited = false;
    g_frameStart = Now();
    framerec::BeginFrame(double(g_frameStart - now) * 1000.0 / double(g_freq));
    features::OnFrame();
    features::ProbeFrame();
    g_dispatch();
#ifndef DS_DIST
    if (static const bool tell = testenv("DS_BLIND") || testenv("DS_SPEED"); tell) {   // tests: the processor's time for a frame; DS_SPEED=<n>: frame recording from frame n on
        static int n = 0;
        if (static const int from = testenv("DS_SPEED") ? atoi(testenv("DS_SPEED")) : 0; from && n + 1 == from) framerec::Toggle();
        static uint64_t last = 0;
        if (++n % 600 == 0) {
            FILETIME a, b, k, u;
            GetThreadTimes(GetCurrentThread(), &a, &b, &k, &u);
            const uint64_t t = (static_cast<uint64_t>(k.dwHighDateTime) << 32 | k.dwLowDateTime) + (static_cast<uint64_t>(u.dwHighDateTime) << 32 | u.dwLowDateTime);
            dslog::Write("Speed: %.2f ms a frame%s", (t - last) / 10000.0 / 600, features::NetBlind() ? ", nothing drawn" : ""), last = t;
        }
    }
#endif
}
}  // namespace

// The hook stays installed even with no cap (Frame() then just calls through), so the cap can change live.
void features::ApplyFrameCap() {
    static bool hooked = false;
    if (!hooked && patch::HookCall(kFrameCallSite, reinterpret_cast<const void*>(&Frame), kFrameDispatch)) {
        hooked = true;
        patch::HookCall(kPollSite, reinterpret_cast<const void*>(&Poll), kPoll);
        dslog::Write("[ok]   Frame cap: hooked per-frame call at 0x%08X", kFrameCallSite);
    }
    g_lastRefreshCheck = 0;  // re-evaluate the target on the next frame
}

long long features::FrameStartQpc() { return g_frameStart; }
bool features::PictureLeftOut() { return g_leftOut; }
uint32_t features::PicturesLeftOut() { return std::exchange(g_leftOutCount, 0u); }
