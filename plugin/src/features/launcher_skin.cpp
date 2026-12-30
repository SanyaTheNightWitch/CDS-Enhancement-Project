// The launcher's look and its controls (launcher_skin.h).
//
// The game's dialogs keep their controls: they are hidden and stay the only place where a setting lives. A change here is sent to them the way a
// click would be (one WM_COMMAND for a tick box: the game flips its own copy at each; CBN_SELCHANGE with the list's window for a list), and all
// rows are read from them again at every painting, also whether they can be changed (the resolution decides on the shadows, for example).
// Up / Down row, Left / Right change, A / Enter / Space choose, B / Esc back, L1 R1 / Tab page, X / F5 defaults. The settings are kept when the
// page is left: the game's own Cancel never gave its settings back either.
//
// Only GDI, drawn into a picture of ours first (Wine on the Steam Deck draws the same). The background is a picture from the game's own files.
#include "features/launcher_skin.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>

#include "core/env.h"
#include "core/gamepad.h"
#include "core/log.h"
#include "features/features.h"
#include "features/launcher_pad.h"
#include "features/translate.h"
#include "generated/game_icons.h"

namespace {
using launcherskin::Page;
using gen::GameIcon;
constexpr int kW = 1080, kH = 675;   // the window at a 1280 x 800 screen; everything below in these units
constexpr COLORREF kWhite = RGB(240, 240, 232), kDim = RGB(164, 168, 158), kGold = RGB(232, 184, 72), kOff = RGB(104, 108, 100);
constexpr int kPlay = IDOK, kQuit = IDCANCEL, kSettings = 1029, kSave = 1040, kLeave = 1041, kDefaults = 1034, kResolution = 1020;

enum class Kind { Button, List, Tick };
struct Row { int id; Kind kind; const char* label; };
struct Tab { const char* name; std::vector<Row> rows; };
// Labels are the English ones of the dialogs' own texts (translations.txt), without their & and colon.
const std::vector<Row> kStartRows = {{kPlay, Kind::Button, "Play"}, {kSettings, Kind::Button, "Settings"}, {kQuit, Kind::Button, "Quit"}};
const std::vector<Tab> kTabs = {
    {"Display", {{kResolution, Kind::List, "&Resolution:"}, {1215, Kind::List, "Displa&y mode:"}, {1202, Kind::List, "&Frame rate limit:"},
                 {1223, Kind::Tick, "&V-Sync in fullscreen (smooth, no tearing)"}, {1018, Kind::List, "3D &Device:"}, {1029, Kind::List, "Colour Depth:"}}},
    {"Graphics", {{1219, Kind::List, "Anti-a&liasing:"}, {1221, Kind::List, "Te&xture filtering:"}, {1026, Kind::List, "Texture Resolution:"},
                  {1021, Kind::Tick, "&Volumetric shadows"}, {1022, Kind::Tick, "&Per pixel lighting"}, {1023, Kind::Tick, "&Moving vegetation"},
                  {1024, Kind::Tick, "&Extended draw distance"}, {1027, Kind::Tick, "Less &shrubs"}, {1028, Kind::Tick, "Detail textures"},
                  {1030, Kind::Tick, "Decals"}, {1031, Kind::Tick, "Environment Maps"}}},
    {"Game", {{1225, Kind::List, "&Game language:"}, {1203, Kind::Tick, "Scale &HUD and menus to the resolution"}, {1205, Kind::List, "HUD s&ize:"},
              {1211, Kind::List, "Spli&t screen:"}, {1216, Kind::Tick, "S&kip the intro (logos and opening film)"},
              {1217, Kind::Tick, "Skip mission c&utscenes automatically"}, {1213, Kind::Tick, "Show the game in my Discord st&atus"},
              {1222, Kind::Tick, "&Performance overlay (F11 in game)"}}},
    {"Controller", {{1206, Kind::Tick, "&Controller support (DualShock 4 / DualSense)"}, {1208, Kind::List, "Stick dead&zone:"}}},
};

struct Area { RECT r; int what, value; };   // where a click lands
enum { kAreaRow, kAreaLess, kAreaMore, kAreaTab, kAreaBack, kAreaDefaults, kAreaYes, kAreaNo };
struct Skin {
    HWND dlg = nullptr, wnd = nullptr;
    Page page = Page::Start;
    int tab = 0, row = 0;
    bool ask = false;          // "Set everything to defaults?"
    float s = 1.0f;
    int w = 0, h = 0;
    HDC dc = nullptr;
    HBITMAP back = nullptr;
    uint32_t* bits = nullptr;
    HGDIOBJ old = nullptr;
    std::vector<uint32_t> picture;
    std::vector<Area> areas;
    POINT mouse{-1, -1};
};
Skin g_skins[2];
Skin* Of(HWND dlg) {
    for (Skin& k : g_skins)
        if (k.dlg == dlg && dlg) return &k;
    return nullptr;
}
int Px(const Skin& k, float v) { return static_cast<int>(std::lround(v * k.s)); }

// ---- the settings, read from the hidden controls ----
HWND Control(const Skin& k, int id) { return GetDlgItem(k.dlg, id); }
int Count(HWND list) { return std::max(0, static_cast<int>(SendMessageW(list, CB_GETCOUNT, 0, 0))); }
bool Shown(const Skin& k, const Row& r) {
    if (k.page == Page::Start) return true;
    const HWND c = Control(k, r.id);
    return c && ((r.id != 1018 && r.id != 1029) || Count(c) > 1);   // one graphics card, one colour depth: nothing to choose
}
std::vector<Row> Rows(const Skin& k) {
    std::vector<Row> out;
    for (const Row& r : k.page == Page::Start ? kStartRows : kTabs[k.tab].rows)
        if (Shown(k, r)) out.push_back(r);
    return out;
}
bool Usable(const Skin& k, const Row& r) { return k.page == Page::Start || IsWindowEnabled(Control(k, r.id)); }
std::wstring Label(const char* english) {
    std::wstring t = lang::Wide(english), out;
    for (wchar_t c : t)
        if (c != L'&') out += c;
    while (!out.empty() && (out.back() == L':' || out.back() == L' ' || out.back() == L'\u00A0')) out.pop_back();
    return out;
}
std::wstring Value(const Skin& k, const Row& r) {
    const HWND c = Control(k, r.id);
    const LRESULT at = SendMessageW(c, CB_GETCURSEL, 0, 0), len = at < 0 ? 0 : SendMessageW(c, CB_GETLBTEXTLEN, at, 0);
    if (len <= 0 || len > 200) return L"-";
    std::wstring t(len + 1, 0);
    SendMessageW(c, CB_GETLBTEXT, at, reinterpret_cast<LPARAM>(t.data()));
    t.resize(wcslen(t.c_str()));
    if (r.id == kResolution) {   // "1920x1080, RGB:32 Z:24 S:8"
        t = t.substr(0, t.find(L','));
        if (const size_t x = t.find(L'x'); x != std::wstring::npos) t.replace(x, 1, L" x ");
    }
    return t;
}

void Repaint(Skin& k) { InvalidateRect(k.wnd, nullptr, FALSE); }
void Send(Skin& k, int id) { PostMessageA(k.dlg, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), reinterpret_cast<LPARAM>(Control(k, id))); }
void Step(Skin& k, const Row& r, int by, bool round) {
    if (!Usable(k, r)) return;
    if (r.kind == Kind::Tick) launcherpad::Press(k.dlg, Control(k, r.id));   // (posted)
    if (r.kind != Kind::List) return Repaint(k);
    // resolutions that read alike (another depth buffer) count as one step
    const HWND c = Control(k, r.id);
    const std::wstring was = Value(k, r);
    for (int i = 0, n = Count(c); i < n; ++i) {
        const LRESULT at = SendMessageW(c, CB_GETCURSEL, 0, 0);
        launcherpad::ChangeCombo(k.dlg, c, by, round);
        if (Value(k, r) != was || SendMessageW(c, CB_GETCURSEL, 0, 0) == at) break;
    }
    Repaint(k);
}
void ScreenResolution(Skin& k) {   // the game's default is 800 x 600: the monitor's own instead, if it is offered
    const HWND c = Control(k, kResolution);
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof mi;
    DEVMODEW mode{};
    mode.dmSize = sizeof mode;
    if (!GetMonitorInfoW(MonitorFromWindow(k.dlg, MONITOR_DEFAULTTOPRIMARY), &mi) || !EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &mode)) return;
    const std::wstring want = std::to_wstring(mode.dmPelsWidth) + L" x " + std::to_wstring(mode.dmPelsHeight);
    const LRESULT before = SendMessageW(c, CB_GETCURSEL, 0, 0);
    for (int i = 0; i < Count(c); ++i) {
        SendMessageW(c, CB_SETCURSEL, i, 0);
        if (Value(k, {kResolution, Kind::List, ""}) != want) continue;
        SendMessageA(k.dlg, WM_COMMAND, MAKEWPARAM(kResolution, CBN_SELCHANGE), reinterpret_cast<LPARAM>(c));
        return;
    }
    SendMessageW(c, CB_SETCURSEL, before, 0);
}
void ToDefaults(Skin& k) {
    SendMessageA(k.dlg, WM_COMMAND, MAKEWPARAM(kDefaults, BN_CLICKED), reinterpret_cast<LPARAM>(Control(k, kDefaults)));
    ScreenResolution(k);
    dslog::Write("Launcher: defaults");
}
void ToTab(Skin& k, int tab) {
    if (k.page != Page::Settings) return;
    const int n = static_cast<int>(kTabs.size());
    k.tab = (tab + n) % n, k.row = 0;
    k.areas.clear();   // until it is drawn again
    Repaint(k);
}
void MoveRow(Skin& k, int by) {
    const std::vector<Row> rows = Rows(k);
    const int n = static_cast<int>(rows.size());
    for (int i = 1; i <= n; ++i) {
        const int at = ((k.row + by * i) % n + n) % n;
        if (!Usable(k, rows[at])) continue;
        k.row = at;
        break;
    }
    Repaint(k);
}
void Back(Skin& k) {
    if (k.ask) k.ask = false;
    else if (k.page == Page::Settings) return Send(k, kSave);
    else if (k.row != 2) k.row = 2;   // once: QUIT is chosen, once more: it quits
    else return Send(k, kQuit);
    Repaint(k);
}
void Choose(Skin& k) {
    if (k.ask) {
        k.ask = false, ToDefaults(k);
        return Repaint(k);
    }
    const std::vector<Row> rows = Rows(k);
    if (k.row >= static_cast<int>(rows.size())) return;
    if (rows[k.row].kind == Kind::Button) return Send(k, rows[k.row].id);
    Step(k, rows[k.row], 1, true);
}
void Side(Skin& k, int by) {
    const std::vector<Row> rows = Rows(k);
    if (!k.ask && k.row < static_cast<int>(rows.size()) && rows[k.row].kind != Kind::Button &&
        (rows[k.row].kind != Kind::Tick || (SendMessageA(Control(k, rows[k.row].id), BM_GETCHECK, 0, 0) == BST_CHECKED) != (by > 0)))   // left = off, right = on
        Step(k, rows[k.row], by, false);
}

// ---- drawing ----
uint32_t Rgb(COLORREF c) { return GetRValue(c) << 16 | GetGValue(c) << 8 | GetBValue(c); }
void Blend(uint32_t& to, COLORREF c, int a) {   // a: 0 .. 255
    const uint32_t from = Rgb(c), rb = (to & 0xFF00FF) * (255 - a) + (from & 0xFF00FF) * a, g = (to & 0xFF00) * (255 - a) + (from & 0xFF00) * a;
    to = ((rb + 0x800080) >> 8 & 0xFF00FF) | ((g + 0x8000) >> 8 & 0xFF00);
}
void Box(Skin& k, const RECT& r, COLORREF c, int a, float round = 0) {   // with smooth corners
    const float rad = round * k.s;
    for (int y = std::max(0L, r.top); y < std::min<int>(k.h, r.bottom); ++y)
        for (int x = std::max(0L, r.left); x < std::min<int>(k.w, r.right); ++x) {
            int alpha = a;
            if (rad > 0) {
                const float dx = std::max({r.left + rad - (x + 0.5f), (x + 0.5f) - (r.right - rad), 0.0f}), dy = std::max({r.top + rad - (y + 0.5f), (y + 0.5f) - (r.bottom - rad), 0.0f});
                if (dx > 0 && dy > 0) alpha = static_cast<int>(a * std::clamp(rad + 0.5f - std::sqrt(dx * dx + dy * dy), 0.0f, 1.0f));
            }
            if (alpha > 0) Blend(k.bits[y * k.w + x], c, alpha);
        }
}
RECT At(const Skin& k, float x, float y, float w, float h) { return {Px(k, x), Px(k, y), Px(k, x + w), Px(k, y + h)}; }
// Segoe UI; Wine and Proton (Steam Deck) put Times in its place, so there Noto Sans, which SteamOS has, or Arial.
const wchar_t* TheFace() {
    static const wchar_t* face = nullptr;
    if (face) return face;
    if (!GetProcAddress(GetModuleHandleA("ntdll.dll"), "wine_get_version")) return face = L"Segoe UI";
    face = L"Arial";
    LOGFONTW want{};
    want.lfCharSet = DEFAULT_CHARSET;
    wcscpy_s(want.lfFaceName, L"Noto Sans");
    const HDC dc = GetDC(nullptr);
    EnumFontFamiliesExW(dc, &want, [](const LOGFONTW* f, const TEXTMETRICW*, DWORD, LPARAM to) -> int {
        if (_wcsicmp(f->lfFaceName, L"Noto Sans") == 0) *reinterpret_cast<const wchar_t**>(to) = L"Noto Sans";
        return 1;
    }, reinterpret_cast<LPARAM>(&face), 0);
    ReleaseDC(nullptr, dc);
    dslog::Write("Launcher: font %ls", face);
    return face;
}
HFONT FontOf(const Skin& k, int size, bool bold) {
    struct Made { int px; bool bold; HFONT font; };
    static std::vector<Made> made;
    const int px = Px(k, static_cast<float>(size));
    for (const Made& m : made)
        if (m.px == px && m.bold == bold) return m.font;
    const HFONT f = CreateFontW(-px, 0, 0, 0, bold ? FW_SEMIBOLD : FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_NATURAL_QUALITY, VARIABLE_PITCH | FF_SWISS, TheFace());
    made.push_back({px, bold, f});
    return f;
}
int Width(Skin& k, const std::wstring& t, int size, bool bold) {
    SelectObject(k.dc, FontOf(k, size, bold));
    SIZE s{};
    GetTextExtentPoint32W(k.dc, t.c_str(), static_cast<int>(t.size()), &s);
    return s.cx;
}
void Text(Skin& k, const std::wstring& t, RECT r, int size, bool bold, COLORREF c, UINT how = DT_LEFT) {
    SelectObject(k.dc, FontOf(k, size, bold));
    SetBkMode(k.dc, TRANSPARENT);
    SetTextColor(k.dc, c);
    if (const int w = Width(k, t, size, bold); w > r.right - r.left) dslog::Write("Launcher: text too long by %d: %ls", static_cast<int>(w - (r.right - r.left)), t.c_str());
    DrawTextW(k.dc, t.c_str(), -1, &r, how | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
}
void Icon(Skin& k, GameIcon icon, int x, int y, int size) {   // the button pictures of the game's prompts, made smaller by averaging
    static const uint32_t* all = [] {
        HMODULE self = nullptr;
        GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<const char*>(&Of), &self);
        const HRSRC res = FindResourceA(self, MAKEINTRESOURCEA(gen::kGameIconsResource), MAKEINTRESOURCEA(10));
        const HGLOBAL data = res ? LoadResource(self, res) : nullptr;
        return data ? static_cast<const uint32_t*>(LockResource(data)) : nullptr;
    }();
    if (!all) return;
    constexpr int n = gen::kGameIconSize;
    const uint32_t* from = all + static_cast<int>(icon) * n * n;
    for (int py = 0; py < size; ++py)
        for (int px = 0; px < size; ++px) {
            const int x0 = px * n / size, x1 = std::max(x0 + 1, (px + 1) * n / size), y0 = py * n / size, y1 = std::max(y0 + 1, (py + 1) * n / size);
            uint32_t a = 0, r = 0, g = 0, b = 0, count = 0;
            for (int sy = y0; sy < y1; ++sy)
                for (int sx = x0; sx < x1; ++sx, ++count) {
                    const uint32_t p = from[sy * n + sx], pa = p >> 24;
                    a += pa, r += (p >> 16 & 255) * pa, g += (p >> 8 & 255) * pa, b += (p & 255) * pa;
                }
            if (!a || x + px < 0 || y + py < 0 || x + px >= k.w || y + py >= k.h) continue;
            Blend(k.bits[(y + py) * k.w + x + px], RGB(r / a, g / a, b / a), static_cast<int>(a / count));
        }
}
void Arrow(Skin& k, const RECT& r, bool right, COLORREF c) {
    const int cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2, d = Px(k, 6);
    for (int y = -d; y <= d; ++y)
        for (int x = 0; x <= d - std::abs(y); ++x) {
            const int px = right ? cx - d / 2 + x : cx + d / 2 - x;
            if (px >= 0 && px < k.w && cy + y >= 0 && cy + y < k.h) Blend(k.bits[(cy + y) * k.w + px], c, 255);
        }
}

// The background once per size: a picture of the game, darker on the left where the text is.
void MakePicture(Skin& k) {
    k.picture.assign(static_cast<size_t>(k.w) * k.h, 0);
    static std::string file;
    static bool read = false;
    if (!read) read = true, features::GameFile("M6.bmp", file) || features::GameFile("DefLoad.bmp", file);
    const uint8_t* p = reinterpret_cast<const uint8_t*>(file.data());
    int pw = 0, ph = 0, stride = 0;
    uint32_t off = 0;
    if (file.size() > 54 && p[0] == 'B' && p[1] == 'M' && *reinterpret_cast<const uint16_t*>(p + 28) == 24 && !*reinterpret_cast<const uint32_t*>(p + 30)) {
        off = *reinterpret_cast<const uint32_t*>(p + 10), pw = *reinterpret_cast<const int32_t*>(p + 18), ph = *reinterpret_cast<const int32_t*>(p + 22);
        stride = (pw * 3 + 3) & ~3;
        if (pw < 2 || ph < 2 || pw > 4096 || ph > 4096 || off + static_cast<uint64_t>(stride) * ph > file.size()) pw = 0;
    }
    if (!pw) dslog::Write("Launcher: no picture found, a plain background");
    const float zoom = pw ? std::max(static_cast<float>(k.w) / pw, static_cast<float>(k.h) / ph) : 1.0f;
    for (int y = 0; y < k.h; ++y)
        for (int x = 0; x < k.w; ++x) {
            float c[3] = {30, 34, 28};
            if (pw) {   // bilinear, the middle of the picture
                const float sx = std::clamp((x + 0.5f - k.w * 0.5f) / zoom + pw * 0.5f - 0.5f, 0.0f, pw - 1.001f), sy = std::clamp((y + 0.5f - k.h * 0.5f) / zoom + ph * 0.5f - 0.5f, 0.0f, ph - 1.001f);
                const int ix = static_cast<int>(sx), iy = static_cast<int>(sy);
                const float fx = sx - ix, fy = sy - iy;
                const uint8_t *a = p + off + (ph - 1 - iy) * stride + ix * 3, *b = a - stride;
                for (int i = 0; i < 3; ++i) c[2 - i] = (a[i] * (1 - fx) + a[i + 3] * fx) * (1 - fy) + (b[i] * (1 - fx) + b[i + 3] * fx) * fy;
            }
            const float fx = static_cast<float>(x) / k.w, fy = static_cast<float>(y) / k.h;
            float light = k.page == Page::Settings ? 0.16f : 0.18f + 0.72f * std::clamp((fx - 0.28f) / 0.5f, 0.0f, 1.0f);
            light *= 1.0f - 0.55f * std::clamp((fy - 0.72f) / 0.28f, 0.0f, 1.0f);
            const float base[3] = {14, 16, 14};
            uint32_t out = 0;
            for (int i = 0; i < 3; ++i) out = out << 8 | static_cast<uint32_t>(std::clamp(base[i] * (1 - light) + c[i] * light, 0.0f, 255.0f));
            k.picture[static_cast<size_t>(y) * k.w + x] = out;
        }
}
void Size(Skin& k) {
    RECT r;
    GetClientRect(k.wnd, &r);
    if (r.right < 100 || r.bottom < 100 || (r.right == k.w && r.bottom == k.h)) return;
    k.w = r.right, k.h = r.bottom, k.s = std::min(k.w / static_cast<float>(kW), k.h / static_cast<float>(kH));
    if (!k.dc) k.dc = CreateCompatibleDC(nullptr);
    if (k.back) SelectObject(k.dc, k.old), DeleteObject(k.back);
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof bi.bmiHeader, k.w, -k.h, 1, 32, BI_RGB};
    k.back = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, reinterpret_cast<void**>(&k.bits), nullptr, 0);
    if (!k.back) return void(k.bits = nullptr);
    k.old = SelectObject(k.dc, k.back);
    MakePicture(k);
}

struct Hint { GameIcon icon, second; const char* text; int area; };
void Hints(Skin& k) {
    const int in = launcherpad::InputOf(k.dlg);   // 0 keyboard and mouse, 1 PlayStation, 2 Xbox
    const auto pick = [&](GameIcon kb, GameIcon ps, GameIcon xb) { return in == 0 ? kb : in == 1 ? ps : xb; };
    using G = GameIcon;
    const Hint choose{pick(G::KbEnter, G::PsCross, G::XbCross), G::Count, "Select", -1}, back{pick(G::KbEscape, G::PsCircle, G::XbCircle), G::Count, "Back", kAreaBack};
    std::vector<Hint> hints;
    if (k.ask) hints = {choose, back};
    else if (k.page == Page::Start) hints = {{pick(G::KbArrowsVertical, G::PsDpadVertical, G::XbDpadVertical), G::Count, "Move", -1}, choose};
    else hints = {{pick(G::KbArrowsHorizontal, G::PsDpadHorizontal, G::XbDpadHorizontal), G::Count, "Change setting", -1},
                  {pick(G::KbTab, G::PsL1, G::XbL1), pick(G::Count, G::PsR1, G::XbR1), "Page", -1},
                  {pick(G::KbF5, G::PsSquare, G::XbSquare), G::Count, "Set to defaults", kAreaDefaults}, back};
    const int size = Px(k, 30), y = k.h - Px(k, 48);
    int x = Px(k, 60);
    for (const Hint& h : hints) {
        const int from = x;
        Icon(k, h.icon, x, y, size), x += size + Px(k, 2);
        if (h.second != G::Count) Icon(k, h.second, x, y, size), x += size + Px(k, 2);
        const std::wstring t = Label(h.text);
        const int w = Width(k, t, 17, false);
        Text(k, t, {x + Px(k, 4), y, x + Px(k, 6) + w, y + size}, 17, false, kWhite);
        x += w + Px(k, 6);
        if (h.area >= 0) k.areas.push_back({{from, y - Px(k, 6), x, y + size + Px(k, 6)}, h.area, 0});
        x += Px(k, 28);
    }
}
void DrawStart(Skin& k) {
    Text(k, L"CONFLICT", At(k, 60, 66, 560, 34), 26, false, kGold);
    Text(k, L"DESERT STORM", At(k, 57, 94, 620, 66), 56, true, kWhite);
    Box(k, At(k, 60, 170, 64, 3), kGold, 255);
    Text(k, Label("CDS Enhancement Project " DS_MOD_VERSION), At(k, 60, 182, 560, 26), 17, false, kDim);
    const std::vector<Row> rows = Rows(k);
    for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
        const RECT r = At(k, 60, 266.0f + i * 74, 360, 62);
        const bool on = i == k.row;
        Box(k, r, on ? kGold : RGB(255, 255, 255), on ? 255 : 26, 8);
        RECT t = r;
        t.left += Px(k, 26);
        Text(k, Label(rows[i].label), t, 26, true, on ? RGB(24, 24, 18) : kWhite);
        k.areas.push_back({r, kAreaRow, i});
    }
    Text(k, L"\u00A9 SCi Games Limited 2002. Conflict: Desert Storm is a trademark of SCi.", At(k, 560, 639, 460, 20), 12, false, kDim, DT_RIGHT);
}
void DrawSettings(Skin& k) {
    Text(k, Label("Settings"), At(k, 60, 26, 500, 46), 34, true, kWhite);
    float x = 60;
    for (int i = 0; i < static_cast<int>(kTabs.size()); ++i) {
        const std::wstring t = Label(kTabs[i].name);
        const float w = Width(k, t, 20, true) / k.s;
        Text(k, t, At(k, x, 84, w + 3, 34), 20, true, i == k.tab ? kGold : kDim);
        if (i == k.tab) Box(k, At(k, x, 118, w, 3), kGold, 255);
        k.areas.push_back({At(k, x - 14, 78, w + 28, 46), kAreaTab, i});
        x += w + 44;
    }
    const std::vector<Row> rows = Rows(k);
    for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
        const Row& r = rows[i];
        const RECT box = At(k, 60, 140.0f + i * 42, 960, 38);
        const bool on = i == k.row, can = Usable(k, r);
        Box(k, box, RGB(255, 255, 255), on ? 46 : 14, 6);
        if (on) Box(k, {box.left, box.top + Px(k, 6), box.left + Px(k, 4), box.bottom - Px(k, 6)}, kGold, 255);
        k.areas.push_back({box, kAreaRow, i});
        Text(k, Label(r.label), {box.left + Px(k, 20), box.top, box.left + Px(k, 570), box.bottom}, 18, on, !can ? kOff : on ? kWhite : RGB(208, 210, 200));
        if (r.kind == Kind::Tick) {
            const bool yes = SendMessageW(Control(k, r.id), BM_GETCHECK, 0, 0) == BST_CHECKED;
            const int h = Px(k, 22), w = Px(k, 42), right = box.right - Px(k, 20), top = (box.top + box.bottom - h) / 2, d = Px(k, 3);
            Box(k, {right - w, top, right, top + h}, !can ? kOff : yes ? kGold : RGB(120, 124, 116), can ? 255 : 90, 11);
            const int left = yes ? right - h + d : right - w + d;
            Box(k, {left, top + d, left + h - 2 * d, top + h - d}, yes && can ? RGB(24, 24, 18) : RGB(232, 232, 224), can ? 255 : 120, 8);
            continue;
        }
        const HWND c = Control(k, r.id);
        const int n = Count(c), at = static_cast<int>(SendMessageW(c, CB_GETCURSEL, 0, 0));
        const RECT less{box.right - Px(k, 370), box.top, box.right - Px(k, 334), box.bottom}, more{box.right - Px(k, 46), box.top, box.right - Px(k, 10), box.bottom};
        Text(k, Value(k, r), {less.right, box.top, more.left, box.bottom}, 18, on, can ? kWhite : kOff, DT_CENTER);
        if (n < 2 || !can) continue;
        Arrow(k, less, false, at > 0 ? (on ? kGold : kDim) : kOff), Arrow(k, more, true, at < n - 1 ? (on ? kGold : kDim) : kOff);
        k.areas.push_back({less, kAreaLess, i}), k.areas.push_back({more, kAreaMore, i});
    }
    if (kTabs[k.tab].rows[0].id == 1225) {   // how the split screen looks
        DRAWITEMSTRUCT di{};
        di.hDC = k.dc, di.rcItem = At(k, 640, 490, 380, 112);
        features::LauncherSplitPreview(k.dlg, di);
    }
    if (!k.ask) return;
    Box(k, {0, 0, k.w, k.h}, RGB(0, 0, 0), 170);
    k.areas.clear();
    const RECT box = At(k, 300, 240, 480, 170);
    Box(k, box, RGB(38, 42, 36), 255, 10);
    Text(k, Label("Set everything to defaults?"), At(k, 320, 256, 440, 60), 22, true, kWhite, DT_CENTER);
    const RECT yes = At(k, 330, 334, 200, 50), no = At(k, 550, 334, 200, 50);
    Box(k, yes, kGold, 255, 8), Box(k, no, RGB(255, 255, 255), 30, 8);
    Text(k, Label("Yes"), yes, 20, true, RGB(24, 24, 18), DT_CENTER), Text(k, Label("No"), no, 20, true, kWhite, DT_CENTER);
    k.areas.push_back({yes, kAreaYes, 0}), k.areas.push_back({no, kAreaNo, 0});
}
void Draw(Skin& k) {
    Size(k);
    if (!k.bits) return;
    GdiFlush();
    memcpy(k.bits, k.picture.data(), k.picture.size() * 4);
    k.areas.clear();
    const int n = static_cast<int>(Rows(k).size());
    k.row = std::clamp(k.row, 0, std::max(0, n - 1));
    k.page == Page::Start ? DrawStart(k) : DrawSettings(k);
    Hints(k);
    GdiFlush();
}

// ---- mouse ----
const Area* Hit(const Skin& k, POINT p) {
    for (auto a = k.areas.rbegin(); a != k.areas.rend(); ++a)
        if (PtInRect(&a->r, p)) return &*a;
    return nullptr;
}
void Click(Skin& k, POINT p) {
    const Area* a = Hit(k, p);
    if (!a) {   // nothing there: the window is moved by it (it has no title bar)
        RECT r, screen{};
        MONITORINFO mi{sizeof mi};
        GetWindowRect(k.dlg, &r);
        if (GetMonitorInfoA(MonitorFromWindow(k.dlg, MONITOR_DEFAULTTONEAREST), &mi)) screen = mi.rcMonitor;
        if (!k.ask && r.right - r.left < screen.right - screen.left) ReleaseCapture(), SendMessageA(k.dlg, WM_NCLBUTTONDOWN, HTCAPTION, 0);
        return;
    }
    const std::vector<Row> rows = Rows(k);
    const int v = a->value;
    if ((a->what == kAreaRow || a->what == kAreaLess || a->what == kAreaMore) && v >= static_cast<int>(rows.size())) return;
    switch (a->what) {
        case kAreaTab: return ToTab(k, v);
        case kAreaBack: return Back(k);
        case kAreaDefaults: k.ask = true; return Repaint(k);
        case kAreaYes: return Choose(k);
        case kAreaNo: k.ask = false; return Repaint(k);
        case kAreaLess: k.row = v; return Step(k, rows[v], -1, false);
        case kAreaMore: k.row = v; return Step(k, rows[v], 1, false);
        default:
            if (!Usable(k, rows[v])) return;
            k.row = v;
            Repaint(k);
            if (rows[v].kind != Kind::List) Choose(k);
    }
}
void Hover(Skin& k, POINT p) {
    if (p.x == k.mouse.x && p.y == k.mouse.y) return;   // Windows sends one without a movement when a window appears
    const bool first = k.mouse.x < 0;
    k.mouse = p;
    const Area* a = first ? nullptr : Hit(k, p);
    if (!a || k.ask || (a->what != kAreaRow && a->what != kAreaLess && a->what != kAreaMore) || a->value == k.row || a->value >= static_cast<int>(Rows(k).size()) || !Usable(k, Rows(k)[a->value])) return;
    k.row = a->value;
    Repaint(k);
}

void Key(Skin& k, WPARAM vk, bool again) {
    switch (vk) {
        case VK_UP: if (!k.ask) MoveRow(k, -1); return;
        case VK_DOWN: if (!k.ask) MoveRow(k, 1); return;
        case VK_LEFT: return Side(k, -1);
        case VK_RIGHT: return Side(k, 1);
        case VK_NEXT: if (!k.ask) ToTab(k, k.tab + 1); return;
        case VK_PRIOR: if (!k.ask) ToTab(k, k.tab - 1); return;
        case VK_TAB: if (!k.ask) ToTab(k, k.tab + (GetKeyState(VK_SHIFT) < 0 ? -1 : 1)); return;
        case VK_RETURN: case VK_SPACE: if (!again) Choose(k); return;
        case VK_ESCAPE: if (!again) Back(k); return;
        case VK_F5: if (!again && k.page == Page::Settings) k.ask = true, Repaint(k); return;
        default: return;
    }
}

LRESULT CALLBACK Proc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    Skin* k = Of(GetParent(wnd));
    if (!k) return DefWindowProcW(wnd, msg, wp, lp);
    const POINT p{static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))};
    switch (msg) {
        case WM_GETDLGCODE: return DLGC_WANTALLKEYS | DLGC_WANTARROWS | DLGC_WANTCHARS | DLGC_WANTTAB;   // else Enter would press the hidden OK
        case WM_ERASEBKGND: return 1;
        case WM_PAINT:
        case WM_PRINTCLIENT: {
            PAINTSTRUCT ps{};
            const HDC dc = msg == WM_PAINT ? BeginPaint(wnd, &ps) : reinterpret_cast<HDC>(wp);
            Draw(*k);
            if (k->bits) BitBlt(dc, 0, 0, k->w, k->h, k->dc, 0, 0, SRCCOPY);
            if (msg == WM_PAINT) EndPaint(wnd, &ps);
            return 0;
        }
        case WM_KEYDOWN: return Key(*k, wp, lp & (1 << 30)), 0;
        case WM_LBUTTONDOWN: return SetFocus(wnd), Click(*k, p), 0;
        case WM_RBUTTONUP: return Back(*k), 0;
        case WM_MOUSEMOVE: return Hover(*k, p), 0;
        case WM_SETCURSOR: return SetCursor(LoadCursorA(nullptr, IDC_ARROW)), 1;
        default: return DefWindowProcW(wnd, msg, wp, lp);
    }
}
}  // namespace

void launcherskin::Focus(HWND dlg) {
    if (Skin* k = Of(dlg)) SetFocus(k->wnd);
}
void launcherskin::Refresh(HWND dlg) {
    if (Skin* k = Of(dlg)) Repaint(*k);
}
bool launcherskin::Pad(HWND dlg, uint32_t b) {
    Skin* k = Of(dlg);
    if (!k) return false;
    using namespace gamepad;
    if (b & kAccept) Choose(*k);
    else if (b & kBack) Back(*k);
    else if (k->ask) return true;
    else if (b & kX && k->page == Page::Settings) k->ask = true, Repaint(*k);
    else if (b & (kL1 | kR1)) ToTab(*k, k->tab + (b & kL1 ? -1 : 1));
    else if (b & (kUp | kDown)) MoveRow(*k, b & kUp ? -1 : 1);
    else if (b & (kLeft | kRight)) Side(*k, b & kLeft ? -1 : 1);
    else if (k->page == Page::Start && b & kStart) Send(*k, kPlay);
    else if (k->page == Page::Start && b & kAlt) Send(*k, kSettings);
    return true;
}
void launcherskin::Attach(HWND dlg, Page page) {
    Skin& k = g_skins[page == Page::Settings];
    if (k.back) SelectObject(k.dc, k.old), DeleteObject(k.back);
    const HDC dc = k.dc;
    k = Skin{};
    k.dc = dc, k.dlg = dlg, k.page = page;
    static bool registered = false;
    if (!registered) {
        WNDCLASSW c{};
        c.lpfnWndProc = Proc, c.hInstance = GetModuleHandleA(nullptr), c.lpszClassName = L"CDSLauncherSkin";
        registered = RegisterClassW(&c) != 0;
    }
    for (HWND c = GetWindow(dlg, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT)) ShowWindow(c, SW_HIDE);
    // No frame; as large as the settings' page needs to be read from a sofa. A small screen (Steam Deck) is filled.
    SetWindowLongA(dlg, GWL_STYLE, static_cast<LONG>((GetWindowLongA(dlg, GWL_STYLE) & ~(WS_CAPTION | WS_THICKFRAME | WS_DLGFRAME | WS_BORDER)) | WS_POPUP | WS_CLIPCHILDREN));
    SetWindowLongA(dlg, GWL_EXSTYLE, GetWindowLongA(dlg, GWL_EXSTYLE) & ~(WS_EX_DLGMODALFRAME | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE | WS_EX_STATICEDGE));
    RECT r{};
    const HWND owner = GetWindow(dlg, GW_OWNER);
    if (page == Page::Settings && Of(owner)) GetWindowRect(owner, &r);   // exactly over the first page
    else {
        MONITORINFO mi{sizeof mi};
        GetMonitorInfoA(MonitorFromWindow(dlg, MONITOR_DEFAULTTOPRIMARY), &mi);
        const RECT& m = mi.rcMonitor;
        const int mw = m.right - m.left, mh = m.bottom - m.top;
        const float s = std::min(mw / 1280.0f, mh / 800.0f);
        const int w = s <= 1.0f ? mw : static_cast<int>(kW * s * 0.85f), h = s <= 1.0f ? mh : static_cast<int>(kH * s * 0.85f);
        r = {m.left + (mw - w) / 2, m.top + (mh - h) / 2, m.left + (mw + w) / 2, m.top + (mh + h) / 2};
    }
    SetWindowPos(dlg, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    RECT c;
    GetClientRect(dlg, &c);
    k.wnd = CreateWindowExW(0, L"CDSLauncherSkin", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP, 0, 0, c.right, c.bottom, dlg, nullptr, GetModuleHandleA(nullptr), nullptr);
    if (!k.wnd) {   // then the old look
        k.dlg = nullptr;
        for (HWND w = GetWindow(dlg, GW_CHILD); w; w = GetWindow(w, GW_HWNDNEXT)) ShowWindow(w, SW_SHOW);
        dslog::Write("[fail] Launcher: no window of our own");
    }
}
const wchar_t* launcherskin::Face() { return TheFace(); }
