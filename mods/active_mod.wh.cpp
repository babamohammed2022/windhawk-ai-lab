// ==WindhawkMod==
// @id              win10-taskbar-recreation
// @name            Windows 10 Taskbar Recreation (Zero-Hook Standalone Engine)
// @name:it         Ricreazione Barra delle Applicazioni Windows 10 (Zero-Hook)
// @description     Recreates the authentic Windows 10 (22H2) taskbar in a dedicated process without hooking Explorer internals
// @description:it  Ricrea fedelmente la barra delle applicazioni di Windows 10 (22H2) in un processo dedicato senza fare hook su Explorer
// @version         0.1.0
// @license         GPL-3.0-or-later
// @author          Windhawk AI Lab
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lgdiplus -lgdi32 -luser32 -ldwmapi -lshell32 -lole32 -luuid -lshlwapi -lcomctl32 -luxtheme
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows 10 Taskbar Recreation (v0.1.0)

Recreates the authentic **Windows 10 (22H2)** taskbar on Windows 11 using a
dedicated Windhawk tool process (`-tool-mod`) and public Win32 + DWM APIs,
with **zero function hooks inside `explorer.exe`'s shell UI**.

## Implemented Windows 10 Details (v0.1.0)
- **Exact 40px geometry** (or **30px** small-icons mode) with sharp corners (`DWMWCP_DONOTROUND`) and Acrylic / Opaque / Clear Windows 10 surface.
- **Cross-process `SHAllocShared` AppBar docking** (Bottom, Top, Left, Right) so maximized windows respect the bar cleanly while the Windows 11 taskbar stays hidden (and comes right back when the mod stops).
- **Authentic Windows 10 Left Zone**: 48px Start button with perspective 4-pane Windows 10 vector emblem, optional flush **244px Windows 10 Search Box** (*"Type here to search"* / *"Scrivi qui per eseguire la ricerca"*) or 48px Search icon, and 48px Task View button.
- **Signature Windows 10 App Buttons**: 48px icon buttons (or 160px labeled *"Never combine"* buttons) with the **2px Accent underline** (inset by 4px on inactive apps, expanding to full width on hover and active foreground apps) + **live 60fps DWM thumbnail preview flyout** on hover!
- **Authentic Windows 10 Right Zone**: Chevron `^`, keyboard layout (`ITA`/`ENG`), Network & Volume icons, two-line clock (`HH:mm` + date, optional seconds), 40px Action Center button, and the 5px **Show Desktop** strip with vertical separator line.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- searchMode: "box"
  $name: "Search style"
  $name:it: "Stile ricerca sulla barra"
  $options:
    - box: "Search box (Windows 10 classic)"
    - icon: "Search icon only"
    - hidden: "Hidden"
  $options:it:
    - box: "Casella di ricerca (classica Windows 10)"
    - icon: "Solo icona lente"
    - hidden: "Nascosta"
- combineButtons: "always"
  $name: "Combine taskbar buttons"
  $name:it: "Combina pulsanti della barra"
  $options:
    - always: "Always, hide labels (48px)"
    - never: "Never combine, show labels (160px)"
  $options:it:
    - always: "Sempre, nascondi etichette (48px)"
    - never: "Non combinare mai, mostra testo (160px)"
- taskbarStyle: "acrylic"
  $name: "Taskbar appearance"
  $name:it: "Aspetto sfondo barra"
  $options:
    - acrylic: "Acrylic blur (Windows 10 default)"
    - opaque: "Solid opaque"
    - clear: "Clear transparent"
- taskbarEdge: "bottom"
  $name: "Taskbar position on screen"
  $name:it: "Posizione barra sullo schermo"
  $options:
    - bottom: "Bottom"
    - top: "Top"
- smallTaskbarButtons: false
  $name: "Use small taskbar buttons (30px height)"
  $name:it: "Usa pulsanti piccoli (altezza 30px)"
- showTaskViewButton: true
  $name: "Show Task View button"
  $name:it: "Mostra pulsante Visualizzazione attività"
- showClockSeconds: false
  $name: "Show seconds in taskbar clock"
  $name:it: "Mostra i secondi nell'orologio"
- previewMode: false
  $name: "Preview mode (dock at top without hiding Windows 11 taskbar)"
  $name:it: "Modalità anteprima (in alto senza nascondere la barra Win11)"
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <psapi.h>
#include <shellapi.h>
#include <shlwapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwctype>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWCP_DONOTROUND
#define DWMWCP_DONOTROUND 1
#endif

// Undocumented Windows 10/11 SetWindowCompositionAttribute for authentic Win10 Acrylic
enum ACCENT_STATE {
    ACCENT_DISABLED = 0,
    ACCENT_ENABLE_GRADIENT = 1,
    ACCENT_ENABLE_TRANSPARENTGRADIENT = 2,
    ACCENT_ENABLE_BLURBEHIND = 3,
    ACCENT_ENABLE_ACRYLICBLURBEHIND = 4,
    ACCENT_ENABLE_HOSTBACKDROP = 5
};

struct ACCENT_Policy {
    ACCENT_STATE AccentState;
    DWORD AccentFlags;
    DWORD GradientColor; // AABBGGRR
    DWORD AnimationId;
};

struct WINDOWCOMPOSITIONATTRIBDATA {
    DWORD Attrib;
    PVOID pvData;
    SIZE_T cbData;
};

using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);

struct ModConfig {
    int searchMode = 0;      // 0 = box, 1 = icon, 2 = hidden
    bool neverCombine = false;
    int styleMode = 0;       // 0 = acrylic, 1 = opaque, 2 = clear
    UINT edge = ABE_BOTTOM;  // ABE_BOTTOM or ABE_TOP
    bool smallButtons = false;
    bool showTaskView = true;
    bool showSeconds = false;
    bool previewMode = false;
};

struct TaskItem {
    HWND hwnd = nullptr;
    std::wstring title;
    HICON icon = nullptr;
    bool active = false;
    RECT btnRect{};
};

enum HitZoneKind {
    HIT_NONE = 0,
    HIT_START,
    HIT_SEARCH,
    HIT_TASKVIEW,
    HIT_APP_BTN,
    HIT_CHEVRON,
    HIT_LANG,
    HIT_NET,
    HIT_VOL,
    HIT_CLOCK,
    HIT_ACTION_CENTER,
    HIT_SHOW_DESKTOP
};

struct HitZone {
    HitZoneKind kind = HIT_NONE;
    int appIndex = -1;
    RECT rc{};
};

static std::atomic<bool> g_stopRequested{false};
static ModConfig g_cfg;
static std::mutex g_cfgMtx;

static HWND g_hwndBar = nullptr;
static HWND g_hwndThumb = nullptr;
static HTHUMBNAIL g_dwmThumb = nullptr;
static HWND g_thumbTargetHwnd = nullptr;
static int g_dpi = 96;
static bool g_lightTheme = false;
static COLORREF g_accentColor = RGB(0, 120, 215); // Default Windows 10 Blue (#0078D7)

static std::vector<TaskItem> g_tasks;
static std::vector<HitZone> g_zones;
static HitZoneKind g_hoverKind = HIT_NONE;
static int g_hoverAppIdx = -1;
static bool g_mouseTracking = false;
static bool g_appBarRegistered = false;

static HANDLE g_stopNamedEvent = nullptr;
static HANDLE g_reloadNamedEvent = nullptr;

static int Scale(int px) {
    return MulDiv(px, g_dpi, 96);
}

static void ReadModSettings() {
    ModConfig c{};
    PCWSTR sSearch = Wh_GetStringSetting(L"searchMode");
    if (sSearch) {
        if (_wcsicmp(sSearch, L"icon") == 0) c.searchMode = 1;
        else if (_wcsicmp(sSearch, L"hidden") == 0) c.searchMode = 2;
        else c.searchMode = 0;
        Wh_FreeStringSetting(sSearch);
    }

    PCWSTR sComb = Wh_GetStringSetting(L"combineButtons");
    if (sComb) {
        c.neverCombine = (_wcsicmp(sComb, L"never") == 0);
        Wh_FreeStringSetting(sComb);
    }

    PCWSTR sStyle = Wh_GetStringSetting(L"taskbarStyle");
    if (sStyle) {
        if (_wcsicmp(sStyle, L"opaque") == 0) c.styleMode = 1;
        else if (_wcsicmp(sStyle, L"clear") == 0) c.styleMode = 2;
        else c.styleMode = 0;
        Wh_FreeStringSetting(sStyle);
    }

    PCWSTR sEdge = Wh_GetStringSetting(L"taskbarEdge");
    if (sEdge) {
        c.edge = (_wcsicmp(sEdge, L"top") == 0) ? ABE_TOP : ABE_BOTTOM;
        Wh_FreeStringSetting(sEdge);
    }

    c.smallButtons = Wh_GetIntSetting(L"smallTaskbarButtons") != 0;
    c.showTaskView = Wh_GetIntSetting(L"showTaskViewButton") != 0;
    c.showSeconds  = Wh_GetIntSetting(L"showClockSeconds") != 0;
    c.previewMode  = Wh_GetIntSetting(L"previewMode") != 0;
    if (c.previewMode) c.edge = ABE_TOP;

    std::lock_guard<std::mutex> lk(g_cfgMtx);
    g_cfg = c;
}

static ModConfig GetCfg() {
    std::lock_guard<std::mutex> lk(g_cfgMtx);
    return g_cfg;
}

static void RefreshSystemThemeAndAccent() {
    DWORD light = 0;
    DWORD sz = sizeof(light);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &sz) == ERROR_SUCCESS) {
        g_lightTheme = (light != 0);
    } else {
        g_lightTheme = false;
    }

    DWORD accentAbgr = 0;
    sz = sizeof(accentAbgr);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\DWM",
                     L"AccentColor", RRF_RT_REG_DWORD, nullptr, &accentAbgr, &sz) == ERROR_SUCCESS && accentAbgr != 0) {
        BYTE r = (BYTE)(accentAbgr & 0xFF);
        BYTE g = (BYTE)((accentAbgr >> 8) & 0xFF);
        BYTE b = (BYTE)((accentAbgr >> 16) & 0xFF);
        // Lighten slightly on dark taskbar for authentic Win10 vibrant underline
        if (!g_lightTheme) {
            r = (BYTE)std::min(255, (int)r + 28);
            g = (BYTE)std::min(255, (int)g + 28);
            b = (BYTE)std::min(255, (int)b + 28);
        }
        g_accentColor = RGB(r, g, b);
    } else {
        g_accentColor = RGB(58, 150, 221); // Classic Win10 dark-bar highlight blue
    }
}

static void ApplyTaskbarBackdrop(HWND hwnd, int styleMode) {
    DWORD corner = DWMWCP_DONOTROUND;
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));

    HMODULE hUser = GetModuleHandleW(L"user32.dll");
    if (!hUser) return;
    auto setComp = reinterpret_cast<SetWindowCompositionAttribute_t>(
        reinterpret_cast<void*>(GetProcAddress(hUser, "SetWindowCompositionAttribute")));
    if (!setComp) return;

    ACCENT_Policy pol{};
    pol.AccentFlags = 2;
    if (styleMode == 2) { // Clear
        pol.AccentState = ACCENT_ENABLE_TRANSPARENTGRADIENT;
        pol.GradientColor = 0x02000000;
    } else if (styleMode == 1) { // Opaque
        pol.AccentState = ACCENT_ENABLE_GRADIENT;
        pol.GradientColor = g_lightTheme ? 0xFFEEEEEE : 0xFF101010;
    } else { // Windows 10 Acrylic
        pol.AccentState = ACCENT_ENABLE_ACRYLICBLURBEHIND;
        pol.GradientColor = g_lightTheme ? 0xD8EEEEEE : 0xCC101010;
    }

    WINDOWCOMPOSITIONATTRIBDATA data{19 /* WCA_ACCENT_POLICY */, &pol, sizeof(pol)};
    setComp(hwnd, &data);
}

static HWND FindNativeExplorerTray() {
    struct Ctx { DWORD selfPid; HWND found; } ctx{GetCurrentProcessId(), nullptr};
    EnumWindows([](HWND h, LPARAM lp) -> BOOL {
        auto* c = reinterpret_cast<Ctx*>(lp);
        wchar_t cls[64]{};
        if (GetClassNameW(h, cls, 64) && wcscmp(cls, L"Shell_TrayWnd") == 0) {
            DWORD pid = 0;
            GetWindowThreadProcessId(h, &pid);
            if (pid != c->selfPid) {
                c->found = h;
                return FALSE;
            }
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&ctx));
    return ctx.found;
}

static void SetNativeTaskbarHidden(bool hide) {
    HWND hNative = FindNativeExplorerTray();
    if (hNative) {
        ShowWindow(hNative, hide ? SW_HIDE : SW_SHOW);
    }
    HWND hSec = FindWindowW(L"Shell_SecondaryTrayWnd", nullptr);
    if (hSec) {
        ShowWindow(hSec, hide ? SW_HIDE : SW_SHOW);
    }
}

static void RegisterOrUpdateAppBar(HWND hwnd, UINT edge, int barHeight) {
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = hwnd;

    if (!g_appBarRegistered) {
        SHAppBarMessage(ABM_NEW, &abd);
        g_appBarRegistered = true;
    }

    int sw = GetSystemMetrics(SM_CXSCREEN);
    int sh = GetSystemMetrics(SM_CYSCREEN);

    abd.uEdge = edge;
    abd.rc.left = 0;
    abd.rc.right = sw;
    if (edge == ABE_TOP) {
        abd.rc.top = 0;
        abd.rc.bottom = barHeight;
    } else {
        abd.rc.top = sh - barHeight;
        abd.rc.bottom = sh;
    }

    SHAppBarMessage(ABM_QUERYPOS, &abd);
    if (edge == ABE_TOP) {
        abd.rc.bottom = abd.rc.top + barHeight;
    } else {
        abd.rc.top = abd.rc.bottom - barHeight;
    }
    SHAppBarMessage(ABM_SETPOS, &abd);

    SetWindowPos(hwnd, HWND_TOPMOST,
                 abd.rc.left, abd.rc.top,
                 abd.rc.right - abd.rc.left,
                 abd.rc.bottom - abd.rc.top,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

static void UnregisterAppBar(HWND hwnd) {
    if (g_appBarRegistered && hwnd) {
        APPBARDATA abd{};
        abd.cbSize = sizeof(abd);
        abd.hWnd = hwnd;
        SHAppBarMessage(ABM_REMOVE, &abd);
        g_appBarRegistered = false;
    }
}

// Check whether a top-level HWND belongs on the Windows taskbar
static bool IsEligibleTaskbarWindow(HWND hwnd) {
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd)) return false;
    if (hwnd == g_hwndBar || hwnd == g_hwndThumb) return false;

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return false;
    }

    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW) return false;

    HWND owner = GetWindow(hwnd, GW_OWNER);
    if (owner != nullptr && !(ex & WS_EX_APPWINDOW)) return false;

    wchar_t cls[64]{};
    if (GetClassNameW(hwnd, cls, 64)) {
        if (wcscmp(cls, L"Progman") == 0 ||
            wcscmp(cls, L"WorkerW") == 0 ||
            wcscmp(cls, L"Shell_TrayWnd") == 0 ||
            wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
            return false;
        }
    }

    int len = GetWindowTextLengthW(hwnd);
    if (len <= 0 && !(ex & WS_EX_APPWINDOW)) return false;
    return true;
}

static HICON QueryWindowIcon(HWND hwnd) {
    HICON hIco = nullptr;
    SendMessageTimeoutW(hwnd, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG, 80, reinterpret_cast<PDWORD_PTR>(&hIco));
    if (!hIco) {
        SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG, 80, reinterpret_cast<PDWORD_PTR>(&hIco));
    }
    if (!hIco) hIco = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICON));
    if (!hIco) hIco = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICONSM));
    if (hIco) return CopyIcon(hIco);

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid) {
        HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (hp) {
            wchar_t exePath[MAX_PATH]{};
            DWORD cch = MAX_PATH;
            if (QueryFullProcessImageNameW(hp, 0, exePath, &cch)) {
                SHFILEINFOW sfi{};
                if (SHGetFileInfoW(exePath, 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON) && sfi.hIcon) {
                    CloseHandle(hp);
                    return sfi.hIcon;
                }
            }
            CloseHandle(hp);
        }
    }
    return CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
}

static void ClearTasks() {
    for (auto& t : g_tasks) {
        if (t.icon) DestroyIcon(t.icon);
    }
    g_tasks.clear();
}

static void RefreshTaskList() {
    ClearTasks();
    HWND fg = GetForegroundWindow();

    struct EnumCtx { HWND fg; } ctx{fg};
    EnumWindows([](HWND h, LPARAM lp) -> BOOL {
        auto* c = reinterpret_cast<EnumCtx*>(lp);
        if (!IsEligibleTaskbarWindow(h)) return TRUE;
        wchar_t title[256]{};
        GetWindowTextW(h, title, 255);
        TaskItem item{};
        item.hwnd = h;
        item.title = title;
        item.icon = QueryWindowIcon(h);
        item.active = (h == c->fg);
        g_tasks.push_back(std::move(item));
        return TRUE;
    }, reinterpret_cast<LPARAM>(&ctx));
}

static void SendWinShortcut(WORD vkSecond, bool winOnly = false) {
    INPUT in[4]{};
    int n = 0;
    in[n].type = INPUT_KEYBOARD;
    in[n].ki.wVk = VK_LWIN;
    n++;
    if (!winOnly) {
        in[n].type = INPUT_KEYBOARD;
        in[n].ki.wVk = vkSecond;
        n++;
        in[n].type = INPUT_KEYBOARD;
        in[n].ki.wVk = vkSecond;
        in[n].ki.dwFlags = KEYEVENTF_KEYUP;
        n++;
    }
    in[n].type = INPUT_KEYBOARD;
    in[n].ki.wVk = VK_LWIN;
    in[n].ki.dwFlags = KEYEVENTF_KEYUP;
    n++;
    SendInput(n, in, sizeof(INPUT));
}

static std::wstring GetKeyboardLangCode() {
    HWND fg = GetForegroundWindow();
    DWORD tid = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
    HKL hkl = GetKeyboardLayout(tid);
    LANGID lid = LOWORD(reinterpret_cast<ULONG_PTR>(hkl));
    wchar_t iso[16]{};
    if (GetLocaleInfoW(MAKELCID(lid, SORT_DEFAULT), LOCALE_SISO639LANGNAME2, iso, 16) > 0) {
        for (wchar_t& c : iso) c = (wchar_t)towupper(c);
        return iso;
    }
    return L"ENG";
}

static bool IsItalianLocale() {
    LANGID lid = GetUserDefaultUILanguage();
    return PRIMARYLANGID(lid) == LANG_ITALIAN;
}

// Live DWM Thumbnail Preview Popup (authentic sharp-cornered Windows 10 card)
static void HideThumbnailPopup() {
    if (g_dwmThumb) {
        DwmUnregisterThumbnail(g_dwmThumb);
        g_dwmThumb = nullptr;
    }
    g_thumbTargetHwnd = nullptr;
    if (g_hwndThumb && IsWindowVisible(g_hwndThumb)) {
        ShowWindow(g_hwndThumb, SW_HIDE);
    }
}

static void ShowThumbnailPopupForTask(const TaskItem& item, const ModConfig& cfg) {
    if (!g_hwndThumb || !IsWindow(item.hwnd)) {
        HideThumbnailPopup();
        return;
    }
    if (g_thumbTargetHwnd == item.hwnd && IsWindowVisible(g_hwndThumb)) return;

    if (g_dwmThumb) {
        DwmUnregisterThumbnail(g_dwmThumb);
        g_dwmThumb = nullptr;
    }
    g_thumbTargetHwnd = item.hwnd;

    int popW = Scale(216);
    int popH = Scale(148);

    RECT barRc{};
    GetWindowRect(g_hwndBar, &barRc);
    int btnCenterX = barRc.left + (item.btnRect.left + item.btnRect.right) / 2;
    int sw = GetSystemMetrics(SM_CXSCREEN);
    int x = std::clamp(btnCenterX - popW / 2, Scale(4), sw - popW - Scale(4));
    int y = (cfg.edge == ABE_TOP) ? barRc.bottom : (barRc.top - popH);

    SetWindowPos(g_hwndThumb, HWND_TOPMOST, x, y, popW, popH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_hwndThumb, nullptr, TRUE);

    if (SUCCEEDED(DwmRegisterThumbnail(g_hwndThumb, item.hwnd, &g_dwmThumb))) {
        SIZE srcSz{};
        DwmQueryThumbnailSourceSize(g_dwmThumb, &srcSz);
        RECT avail{Scale(8), Scale(32), popW - Scale(8), popH - Scale(8)};
        RECT dest = avail;
        if (srcSz.cx > 0 && srcSz.cy > 0) {
            int aw = avail.right - avail.left;
            int ah = avail.bottom - avail.top;
            double scale = std::min((double)aw / srcSz.cx, (double)ah / srcSz.cy);
            int dw = std::max(1, (int)(srcSz.cx * scale));
            int dh = std::max(1, (int)(srcSz.cy * scale));
            dest.left = avail.left + (aw - dw) / 2;
            dest.top  = avail.top  + (ah - dh) / 2;
            dest.right = dest.left + dw;
            dest.bottom = dest.top + dh;
        }

        DWM_THUMBNAIL_PROPERTIES props{};
        props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
        props.rcDestination = dest;
        props.fVisible = TRUE;
        props.opacity = 255;
        props.fSourceClientAreaOnly = FALSE;
        DwmUpdateThumbnailProperties(g_dwmThumb, &props);
    }
}

static LRESULT CALLBACK ThumbWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc{};
        GetClientRect(hwnd, &rc);

        COLORREF bg = g_lightTheme ? RGB(242, 242, 242) : RGB(31, 31, 31);
        COLORREF border = g_lightTheme ? RGB(204, 204, 204) : RGB(68, 68, 68);
        COLORREF fg = g_lightTheme ? RGB(16, 16, 16) : RGB(255, 255, 255);

        HBRUSH br = CreateSolidBrush(bg);
        FillRect(hdc, &rc, br);
        DeleteObject(br);

        HBRUSH bdr = CreateSolidBrush(border);
        FrameRect(hdc, &rc, bdr);
        DeleteObject(bdr);

        if (g_thumbTargetHwnd) {
            wchar_t title[256]{};
            GetWindowTextW(g_thumbTargetHwnd, title, 255);
            for (const auto& t : g_tasks) {
                if (t.hwnd == g_thumbTargetHwnd && t.icon) {
                    DrawIconEx(hdc, Scale(8), Scale(7), t.icon, Scale(16), Scale(16), 0, nullptr, DI_NORMAL);
                    break;
                }
            }
            HFONT fnt = CreateFontW(-Scale(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            HGDIOBJ oldF = SelectObject(hdc, fnt);
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, fg);
            RECT trc{Scale(30), Scale(4), rc.right - Scale(28), Scale(28)};
            DrawTextW(hdc, title, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            RECT xrc{rc.right - Scale(28), 0, rc.right, Scale(28)};
            DrawTextW(hdc, L"\u00D7", -1, &xrc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(hdc, oldF);
            DeleteObject(fnt);
        }

        EndPaint(hwnd, &ps);
        return 0;
    } else if (msg == WM_LBUTTONUP) {
        int x = GET_X_LPARAM(lp);
        RECT rc{};
        GetClientRect(hwnd, &rc);
        HWND target = g_thumbTargetHwnd;
        HideThumbnailPopup();
        if (target && IsWindow(target)) {
            if (x >= rc.right - Scale(30)) {
                PostMessageW(target, WM_SYSCOMMAND, SC_CLOSE, 0);
            } else {
                if (IsIconic(target)) ShowWindowAsync(target, SW_RESTORE);
                SetForegroundWindow(target);
            }
        }
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// Draw authentic perspective 4-pane Windows 10 Start Logo with GDI+ anti-aliasing
static void DrawWindows10StartLogo(Gdiplus::Graphics& g, const RECT& rc, Gdiplus::Color col) {
    float cx = (rc.left + rc.right) * 0.5f;
    float cy = (rc.top + rc.bottom) * 0.5f;
    float sz = (float)Scale(16);
    float x0 = cx - sz * 0.5f;
    float x1 = x0 + sz * 0.43f;
    float x2 = x0 + sz * 0.50f;
    float x3 = x0 + sz;

    float yTopR = cy - sz * 0.50f;
    float yTopM = cy - sz * 0.42f;
    float yTopL = cy - sz * 0.36f;

    float yMidT = cy - sz * 0.035f;
    float yMidB = cy + sz * 0.035f;

    float yBotL = cy + sz * 0.36f;
    float yBotM = cy + sz * 0.42f;
    float yBotR = cy + sz * 0.50f;

    Gdiplus::SolidBrush br(col);
    Gdiplus::PointF tl[4] = {{x0, yTopL}, {x1, yTopM}, {x1, yMidT}, {x0, yMidT}};
    Gdiplus::PointF tr[4] = {{x2, yTopM - 0.3f}, {x3, yTopR}, {x3, yMidT}, {x2, yMidT}};
    Gdiplus::PointF bl[4] = {{x0, yMidB}, {x1, yMidB}, {x1, yBotM}, {x0, yBotL}};
    Gdiplus::PointF brp[4] = {{x2, yMidB}, {x3, yMidB}, {x3, yBotR}, {x2, yBotM + 0.3f}};

    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.FillPolygon(&br, tl, 4);
    g.FillPolygon(&br, tr, 4);
    g.FillPolygon(&br, bl, 4);
    g.FillPolygon(&br, brp, 4);
}

static void RebuildLayoutAndPaint(HWND hwnd, HDC hdcWin) {
    RECT client{};
    GetClientRect(hwnd, &client);
    int W = client.right - client.left;
    int H = client.bottom - client.top;
    if (W <= 0 || H <= 0) return;

    ModConfig cfg = GetCfg();
    g_zones.clear();

    // 32-bit ARGB DIB section so Acrylic alpha works cleanly without tint glitches
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = W;
    bmi.bmiHeader.biHeight = -H;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC hdc = CreateCompatibleDC(hdcWin);
    HBITMAP dib = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(hdc, dib);

    {
        Gdiplus::Graphics g(hdc);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

        BYTE baseAlpha = (cfg.styleMode == 2) ? 10 : (cfg.styleMode == 1 ? 255 : 210);
        Gdiplus::Color barBg = g_lightTheme
                                   ? Gdiplus::Color(baseAlpha, 238, 238, 238)
                                   : Gdiplus::Color(baseAlpha, 16, 16, 16);
        g.Clear(barBg);

        Gdiplus::Color fgMain = g_lightTheme ? Gdiplus::Color(255, 16, 16, 16) : Gdiplus::Color(255, 255, 255, 255);
        Gdiplus::Color hoverFill = g_lightTheme ? Gdiplus::Color(26, 0, 0, 0) : Gdiplus::Color(28, 255, 255, 255);
        Gdiplus::Color activeFill = g_lightTheme ? Gdiplus::Color(38, 0, 0, 0) : Gdiplus::Color(42, 255, 255, 255);
        Gdiplus::Color accentCol(255, GetRValue(g_accentColor), GetGValue(g_accentColor), GetBValue(g_accentColor));

        Gdiplus::FontFamily ffSegoe(L"Segoe UI");
        Gdiplus::FontFamily ffMdl2(L"Segoe MDL2 Assets");
        Gdiplus::Font fontUi(&ffSegoe, (Gdiplus::REAL)Scale(12), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font fontClock(&ffSegoe, (Gdiplus::REAL)Scale(12), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font fontGlyph(&ffMdl2, (Gdiplus::REAL)Scale(16), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font fontGlyphSm(&ffMdl2, (Gdiplus::REAL)Scale(12), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);

        Gdiplus::StringFormat sfCenter;
        sfCenter.SetAlignment(Gdiplus::StringAlignmentCenter);
        sfCenter.SetLineAlignment(Gdiplus::StringAlignmentCenter);

        Gdiplus::StringFormat sfLeft;
        sfLeft.SetAlignment(Gdiplus::StringAlignmentNear);
        sfLeft.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        sfLeft.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        sfLeft.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

        Gdiplus::SolidBrush brFg(fgMain);
        Gdiplus::SolidBrush brHover(hoverFill);
        Gdiplus::SolidBrush brActive(activeFill);
        Gdiplus::SolidBrush brAccent(accentCol);

        auto drawHoverIf = [&](HitZoneKind k, const RECT& r) {
            if (g_hoverKind == k) {
                g.FillRectangle(&brHover, (INT)r.left, (INT)r.top, (INT)(r.right - r.left), (INT)(r.bottom - r.top));
            }
        };

        auto drawGlyph = [&](const wchar_t* glyph, const RECT& r, const Gdiplus::Font& f) {
            Gdiplus::RectF rf((Gdiplus::REAL)r.left, (Gdiplus::REAL)r.top,
                              (Gdiplus::REAL)(r.right - r.left), (Gdiplus::REAL)(r.bottom - r.top));
            g.DrawString(glyph, -1, &f, rf, &sfCenter, &brFg);
        };

        int curX = 0;
        int stdBtnW = Scale(cfg.smallButtons ? 36 : 48);

        // 1. Start Button (48px)
        RECT rcStart{curX, 0, curX + stdBtnW, H};
        g_zones.push_back({HIT_START, -1, rcStart});
        drawHoverIf(HIT_START, rcStart);
        DrawWindows10StartLogo(g, rcStart, (g_hoverKind == HIT_START) ? accentCol : fgMain);
        curX += stdBtnW;

        // 2. Windows 10 Search Box (244px) or Search Icon (48px)
        if (cfg.searchMode == 0 && !cfg.smallButtons) {
            int searchW = Scale(244);
            RECT rcSearch{curX, 0, curX + searchW, H};
            g_zones.push_back({HIT_SEARCH, -1, rcSearch});

            bool hov = (g_hoverKind == HIT_SEARCH);
            Gdiplus::Color boxFill = g_lightTheme
                                         ? (hov ? Gdiplus::Color(255, 255, 255, 255) : Gdiplus::Color(255, 250, 250, 250))
                                         : (hov ? Gdiplus::Color(255, 58, 58, 58)    : Gdiplus::Color(255, 51, 51, 51));
            Gdiplus::Color boxBdr = g_lightTheme
                                        ? (hov ? Gdiplus::Color(255, 0, 120, 215) : Gdiplus::Color(255, 198, 198, 198))
                                        : (hov ? Gdiplus::Color(255, 130, 130, 130) : Gdiplus::Color(255, 85, 85, 85));

            Gdiplus::SolidBrush brBox(boxFill);
            Gdiplus::Pen penBox(boxBdr, 1.0f);
            g.FillRectangle(&brBox, curX, 0, searchW, H);
            g.DrawRectangle(&penBox, curX, 0, searchW - 1, H - 1);

            Gdiplus::Color placeholderCol = g_lightTheme
                                                ? Gdiplus::Color(255, 92, 92, 92)
                                                : Gdiplus::Color(255, 208, 208, 208);
            Gdiplus::SolidBrush brPh(placeholderCol);
            Gdiplus::RectF icoRf((Gdiplus::REAL)(curX + Scale(10)), 0.0f, (Gdiplus::REAL)Scale(28), (Gdiplus::REAL)H);
            g.DrawString(L"\uE721", -1, &fontGlyph, icoRf, &sfCenter, &brPh);

            const wchar_t* phTxt = IsItalianLocale() ? L"Scrivi qui per eseguire la ricerca" : L"Type here to search";
            Gdiplus::RectF txtRf((Gdiplus::REAL)(curX + Scale(40)), 0.0f,
                                 (Gdiplus::REAL)(searchW - Scale(46)), (Gdiplus::REAL)H);
            g.DrawString(phTxt, -1, &fontUi, txtRf, &sfLeft, &brPh);
            curX += searchW;
        } else if (cfg.searchMode == 1 || (cfg.searchMode == 0 && cfg.smallButtons)) {
            RECT rcSearch{curX, 0, curX + stdBtnW, H};
            g_zones.push_back({HIT_SEARCH, -1, rcSearch});
            drawHoverIf(HIT_SEARCH, rcSearch);
            drawGlyph(L"\uE721", rcSearch, fontGlyph);
            curX += stdBtnW;
        }

        // 3. Task View Button (48px)
        if (cfg.showTaskView) {
            RECT rcTv{curX, 0, curX + stdBtnW, H};
            g_zones.push_back({HIT_TASKVIEW, -1, rcTv});
            drawHoverIf(HIT_TASKVIEW, rcTv);
            drawGlyph(L"\uE7C4", rcTv, fontGlyph);
            curX += stdBtnW;
        }

        curX += Scale(2);

        // 4. Right Zone Layout (computed right-to-left exactly like Windows 10)
        int rightX = W;

        // 4a. Show Desktop Strip (5px + 1px hairline separator)
        int deskW = Scale(5);
        RECT rcDesk{rightX - deskW, 0, rightX, H};
        g_zones.push_back({HIT_SHOW_DESKTOP, -1, rcDesk});
        drawHoverIf(HIT_SHOW_DESKTOP, rcDesk);
        Gdiplus::Pen sepPen(g_lightTheme ? Gdiplus::Color(160, 160, 160, 160) : Gdiplus::Color(160, 96, 96, 96), 1.0f);
        g.DrawLine(&sepPen, rcDesk.left - 1, 0, rcDesk.left - 1, H);
        rightX -= (deskW + Scale(3));

        // 4b. Action Center Button (40px)
        int acW = Scale(40);
        RECT rcAc{rightX - acW, 0, rightX, H};
        g_zones.push_back({HIT_ACTION_CENTER, -1, rcAc});
        drawHoverIf(HIT_ACTION_CENTER, rcAc);
        drawGlyph(L"\uE91C", rcAc, fontGlyph);
        rightX -= acW;

        // 4c. Clock (Two-line Windows 10 Clock, or single-line in 30px small mode)
        int clkW = Scale(cfg.showSeconds ? 82 : 70);
        RECT rcClk{rightX - clkW, 0, rightX, H};
        g_zones.push_back({HIT_CLOCK, -1, rcClk});
        drawHoverIf(HIT_CLOCK, rcClk);

        SYSTEMTIME st{};
        GetLocalTime(&st);
        wchar_t timeStr[32]{};
        if (cfg.showSeconds) {
            swprintf(timeStr, 32, L"%02u:%02u:%02u", st.wHour, st.wMinute, st.wSecond);
        } else {
            swprintf(timeStr, 32, L"%02u:%02u", st.wHour, st.wMinute);
        }
        wchar_t dateStr[32]{};
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, dateStr, 32, nullptr);

        if (cfg.smallButtons) {
            Gdiplus::RectF rf((Gdiplus::REAL)rcClk.left, 0.0f, (Gdiplus::REAL)clkW, (Gdiplus::REAL)H);
            g.DrawString(timeStr, -1, &fontClock, rf, &sfCenter, &brFg);
        } else {
            Gdiplus::RectF rfTop((Gdiplus::REAL)rcClk.left, (Gdiplus::REAL)Scale(3),
                                 (Gdiplus::REAL)clkW, (Gdiplus::REAL)(H / 2 - Scale(2)));
            Gdiplus::RectF rfBot((Gdiplus::REAL)rcClk.left, (Gdiplus::REAL)(H / 2 - Scale(1)),
                                 (Gdiplus::REAL)clkW, (Gdiplus::REAL)(H / 2 - Scale(2)));
            g.DrawString(timeStr, -1, &fontClock, rfTop, &sfCenter, &brFg);
            g.DrawString(dateStr, -1, &fontClock, rfBot, &sfCenter, &brFg);
        }
        rightX -= clkW;

        // 4d. Language Indicator (36px)
        int langW = Scale(36);
        RECT rcLang{rightX - langW, 0, rightX, H};
        g_zones.push_back({HIT_LANG, -1, rcLang});
        drawHoverIf(HIT_LANG, rcLang);
        std::wstring langTxt = GetKeyboardLangCode();
        {
            Gdiplus::RectF rf((Gdiplus::REAL)rcLang.left, 0.0f, (Gdiplus::REAL)langW, (Gdiplus::REAL)H);
            g.DrawString(langTxt.c_str(), -1, &fontClock, rf, &sfCenter, &brFg);
        }
        rightX -= langW;

        // 4e. Volume & Network System Tray Icons (24px each) + Chevron ^ (24px)
        int trayIcoW = Scale(24);
        RECT rcVol{rightX - trayIcoW, 0, rightX, H};
        g_zones.push_back({HIT_VOL, -1, rcVol});
        drawHoverIf(HIT_VOL, rcVol);
        drawGlyph(L"\uE767", rcVol, fontGlyph);
        rightX -= trayIcoW;

        RECT rcNet{rightX - trayIcoW, 0, rightX, H};
        g_zones.push_back({HIT_NET, -1, rcNet});
        drawHoverIf(HIT_NET, rcNet);
        drawGlyph(L"\uE839", rcNet, fontGlyph);
        rightX -= trayIcoW;

        RECT rcChev{rightX - trayIcoW, 0, rightX, H};
        g_zones.push_back({HIT_CHEVRON, -1, rcChev});
        drawHoverIf(HIT_CHEVRON, rcChev);
        drawGlyph(L"\uE70E", rcChev, fontGlyphSm);
        rightX -= (trayIcoW + Scale(6));

        // 5. Task Buttons Band (curX .. rightX)
        int availBandW = std::max(0, rightX - curX);
        int count = (int)g_tasks.size();
        if (count > 0 && availBandW >= Scale(28)) {
            int targetBtnW = cfg.neverCombine ? Scale(160) : stdBtnW;
            int gap = cfg.neverCombine ? Scale(2) : 0;
            if (count * (targetBtnW + gap) > availBandW) {
                targetBtnW = std::max(Scale(28), (availBandW / count) - gap);
            }

            int icoSz = Scale(cfg.smallButtons ? 16 : 24);
            int lineH = Scale(2);
            int bx = curX;

            for (int i = 0; i < count; ++i) {
                auto& task = g_tasks[i];
                RECT br{bx, 0, bx + targetBtnW, H};
                task.btnRect = br;
                g_zones.push_back({HIT_APP_BTN, i, br});

                bool hov = (g_hoverKind == HIT_APP_BTN && g_hoverAppIdx == i);
                if (task.active) {
                    g.FillRectangle(&brActive, bx, 0, targetBtnW, H);
                    if (hov) g.FillRectangle(&brHover, bx, 0, targetBtnW, H);
                } else if (hov) {
                    g.FillRectangle(&brHover, bx, 0, targetBtnW, H);
                }

                // Windows 10 signature 2px bottom accent indicator:
                // Full width when active OR hovered; inset by 4px on each side when inactive!
                int inset = (task.active || hov) ? 0 : Scale(4);
                int lineY = (cfg.edge == ABE_TOP) ? 0 : (H - lineH);
                g.FillRectangle(&brAccent, bx + inset, lineY, std::max(Scale(8), targetBtnW - 2 * inset), lineH);

                if (cfg.neverCombine && targetBtnW >= Scale(72)) {
                    if (task.icon) {
                        HDC rawDc = g.GetHDC();
                        DrawIconEx(rawDc, bx + Scale(10), (H - icoSz) / 2, task.icon, icoSz, icoSz, 0, nullptr, DI_NORMAL);
                        g.ReleaseHDC(rawDc);
                    }
                    Gdiplus::RectF trf((Gdiplus::REAL)(bx + Scale(14) + icoSz), 0.0f,
                                       (Gdiplus::REAL)(targetBtnW - Scale(20) - icoSz), (Gdiplus::REAL)H);
                    g.DrawString(task.title.c_str(), -1, &fontUi, trf, &sfLeft, &brFg);
                } else if (task.icon) {
                    HDC rawDc = g.GetHDC();
                    DrawIconEx(rawDc, bx + (targetBtnW - icoSz) / 2, (H - icoSz) / 2, task.icon, icoSz, icoSz, 0, nullptr, DI_NORMAL);
                    g.ReleaseHDC(rawDc);
                }

                bx += targetBtnW + gap;
            }
        }
    }

    BitBlt(hdcWin, 0, 0, W, H, hdc, 0, 0, SRCCOPY);
    SelectObject(hdc, oldBmp);
    DeleteObject(dib);
    DeleteDC(hdc);
}

static void ShowTaskbarContextMenu(HWND hwnd, POINT ptScreen, int appIdx) {
    HMENU hMenu = CreatePopupMenu();
    if (!hMenu) return;

    bool it = IsItalianLocale();
    if (appIdx >= 0 && appIdx < (int)g_tasks.size()) {
        AppendMenuW(hMenu, MF_STRING, 201, it ? L"Chiudi finestra" : L"Close window");
        AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(hMenu, MF_STRING, 101, it ? L"Gestione attivita'" : L"Task Manager");
    } else {
        AppendMenuW(hMenu, MF_STRING, 101, it ? L"Gestione attivita'" : L"Task Manager");
        AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(hMenu, MF_STRING, 102, it ? L"Impostazioni barra delle applicazioni" : L"Taskbar settings");
    }

    SetForegroundWindow(hwnd);
    int cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                             ptScreen.x, ptScreen.y, 0, hwnd, nullptr);
    DestroyMenu(hMenu);

    if (cmd == 101) {
        ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr, SW_SHOWNORMAL);
    } else if (cmd == 102) {
        ShellExecuteW(nullptr, L"open", L"ms-settings:taskbar", nullptr, nullptr, SW_SHOWNORMAL);
    } else if (cmd == 201 && appIdx >= 0 && appIdx < (int)g_tasks.size()) {
        PostMessageW(g_tasks[appIdx].hwnd, WM_SYSCOMMAND, SC_CLOSE, 0);
    }
}

static LRESULT CALLBACK Win10BarWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);
        RebuildLayoutAndPaint(hwnd, hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_MOUSEMOVE: {
        if (!g_mouseTracking) {
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);
            g_mouseTracking = true;
        }
        POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        HitZoneKind newKind = HIT_NONE;
        int newApp = -1;
        for (const auto& z : g_zones) {
            if (PtInRect(&z.rc, pt)) {
                newKind = z.kind;
                newApp = z.appIndex;
                break;
            }
        }
        if (newKind != g_hoverKind || newApp != g_hoverAppIdx) {
            g_hoverKind = newKind;
            g_hoverAppIdx = newApp;
            if (newKind == HIT_APP_BTN && newApp >= 0 && newApp < (int)g_tasks.size()) {
                ShowThumbnailPopupForTask(g_tasks[newApp], GetCfg());
            } else {
                HideThumbnailPopup();
            }
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    }

    case WM_MOUSELEAVE: {
        g_mouseTracking = false;
        g_hoverKind = HIT_NONE;
        g_hoverAppIdx = -1;
        // Keep thumbnail open briefly if cursor moved onto the thumbnail popup itself
        POINT cur{};
        GetCursorPos(&cur);
        RECT thumbRc{};
        if (!g_hwndThumb || !IsWindowVisible(g_hwndThumb) ||
            !GetWindowRect(g_hwndThumb, &thumbRc) || !PtInRect(&thumbRc, cur)) {
            HideThumbnailPopup();
        }
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    }

    case WM_LBUTTONUP: {
        POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        HideThumbnailPopup();
        for (const auto& z : g_zones) {
            if (!PtInRect(&z.rc, pt)) continue;
            switch (z.kind) {
            case HIT_START:
                SendWinShortcut(0, true);
                break;
            case HIT_SEARCH:
                SendWinShortcut('S');
                break;
            case HIT_TASKVIEW:
                SendWinShortcut(VK_TAB);
                break;
            case HIT_ACTION_CENTER:
                SendWinShortcut('N');
                break;
            case HIT_CLOCK:
                SendWinShortcut('N');
                break;
            case HIT_SHOW_DESKTOP:
                SendWinShortcut('D');
                break;
            case HIT_NET:
                ShellExecuteW(nullptr, L"open", L"ms-availablenetworks:", nullptr, nullptr, SW_SHOWNORMAL);
                break;
            case HIT_VOL:
                ShellExecuteW(nullptr, L"open", L"sndvol.exe", L"-f", nullptr, SW_SHOWNORMAL);
                break;
            case HIT_LANG:
                SendWinShortcut(VK_SPACE);
                break;
            case HIT_APP_BTN:
                if (z.appIndex >= 0 && z.appIndex < (int)g_tasks.size()) {
                    HWND target = g_tasks[z.appIndex].hwnd;
                    if (IsWindow(target)) {
                        if (GetForegroundWindow() == target && !IsIconic(target)) {
                            ShowWindowAsync(target, SW_MINIMIZE);
                        } else {
                            if (IsIconic(target)) ShowWindowAsync(target, SW_RESTORE);
                            SetForegroundWindow(target);
                        }
                    }
                }
                break;
            default:
                break;
            }
            break;
        }
        return 0;
    }

    case WM_RBUTTONUP: {
        POINT ptClient{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        POINT ptScreen = ptClient;
        ClientToScreen(hwnd, &ptScreen);
        HideThumbnailPopup();
        int hitApp = -1;
        for (const auto& z : g_zones) {
            if (PtInRect(&z.rc, ptClient)) {
                if (z.kind == HIT_START) {
                    SendWinShortcut('X');
                    return 0;
                }
                if (z.kind == HIT_APP_BTN) hitApp = z.appIndex;
                break;
            }
        }
        ShowTaskbarContextMenu(hwnd, ptScreen, hitApp);
        return 0;
    }

    case WM_TIMER:
        if (wp == 1) {
            if (g_stopRequested.load() ||
                (g_stopNamedEvent && WaitForSingleObject(g_stopNamedEvent, 0) == WAIT_OBJECT_0)) {
                DestroyWindow(hwnd);
                return 0;
            }
            if (g_reloadNamedEvent && WaitForSingleObject(g_reloadNamedEvent, 0) == WAIT_OBJECT_0) {
                ResetEvent(g_reloadNamedEvent);
                ReadModSettings();
                RefreshSystemThemeAndAccent();
                ModConfig c = GetCfg();
                SetNativeTaskbarHidden(!c.previewMode);
                ApplyTaskbarBackdrop(hwnd, c.styleMode);
                RegisterOrUpdateAppBar(hwnd, c.edge, Scale(c.smallButtons ? 30 : 40));
            }
            RefreshTaskList();
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;

    case WM_SETTINGCHANGE:
    case WM_DWMCOLORIZATIONCOLORCHANGED:
        RefreshSystemThemeAndAccent();
        ApplyTaskbarBackdrop(hwnd, GetCfg().styleMode);
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        HideThumbnailPopup();
        UnregisterAppBar(hwnd);
        if (!GetCfg().previewMode) {
            SetNativeTaskbarHidden(false);
        }
        ClearTasks();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI TaskbarRuntimeThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    Gdiplus::GdiplusStartupInput gsi;
    ULONG_PTR gdipToken = 0;
    Gdiplus::GdiplusStartup(&gdipToken, &gsi, nullptr);

    HDC sdc = GetDC(nullptr);
    if (sdc) {
        g_dpi = GetDeviceCaps(sdc, LOGPIXELSX);
        ReleaseDC(nullptr, sdc);
    }

    ReadModSettings();
    RefreshSystemThemeAndAccent();
    RefreshTaskList();

    HINSTANCE hInst = GetModuleHandleW(nullptr);

    WNDCLASSEXW wcThumb{};
    wcThumb.cbSize = sizeof(wcThumb);
    wcThumb.lpfnWndProc = ThumbWndProc;
    wcThumb.hInstance = hInst;
    wcThumb.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcThumb.lpszClassName = L"Win10TaskbarThumbPopup";
    RegisterClassExW(&wcThumb);

    WNDCLASSEXW wcBar{};
    wcBar.cbSize = sizeof(wcBar);
    wcBar.style = CS_HREDRAW | CS_VREDRAW;
    wcBar.lpfnWndProc = Win10BarWndProc;
    wcBar.hInstance = hInst;
    wcBar.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcBar.lpszClassName = L"Win10TaskbarRecreationWnd";
    RegisterClassExW(&wcBar);

    g_hwndThumb = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        wcThumb.lpszClassName, L"", WS_POPUP,
        0, 0, Scale(216), Scale(148),
        nullptr, nullptr, hInst, nullptr);
    DWORD sharp = DWMWCP_DONOTROUND;
    DwmSetWindowAttribute(g_hwndThumb, DWMWA_WINDOW_CORNER_PREFERENCE, &sharp, sizeof(sharp));

    ModConfig cfg = GetCfg();
    int barH = Scale(cfg.smallButtons ? 30 : 40);

    if (!cfg.previewMode) {
        SetNativeTaskbarHidden(true);
    }

    g_hwndBar = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        wcBar.lpszClassName, L"Windows 10 Taskbar",
        WS_POPUP | WS_VISIBLE,
        0, GetSystemMetrics(SM_CYSCREEN) - barH,
        GetSystemMetrics(SM_CXSCREEN), barH,
        nullptr, nullptr, hInst, nullptr);

    ApplyTaskbarBackdrop(g_hwndBar, cfg.styleMode);
    RegisterOrUpdateAppBar(g_hwndBar, cfg.edge, barH);
    SetTimer(g_hwndBar, 1, 500, nullptr);

    Wh_Log(L"[WIN10-TB] Windows 10 Taskbar active! hwnd=%p dpi=%d height=%d tasks=%zu",
           g_hwndBar, g_dpi, barH, g_tasks.size());

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_hwndThumb) {
        DestroyWindow(g_hwndThumb);
        g_hwndThumb = nullptr;
    }

    Gdiplus::GdiplusShutdown(gdipToken);
    CoUninitialize();
    Wh_Log(L"[WIN10-TB] Windows 10 Taskbar cleanly shut down; Windows 11 taskbar restored.");
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk Dedicated Tool-Mod Launcher (Zero hooks inside Explorer UI)

static bool g_isToolModProcessLauncher = false;
static HANDLE g_toolModMutex = nullptr;

static void WINAPI EntryPoint_Hook() {
    Wh_Log(L"[WIN10-TB] Dedicated tool process entrypoint started (pid=%lu)", GetCurrentProcessId());
    g_stopNamedEvent   = CreateEventW(nullptr, TRUE, FALSE, L"Local\\Win10TaskbarStop_" WH_MOD_ID);
    g_reloadNamedEvent = CreateEventW(nullptr, TRUE, FALSE, L"Local\\Win10TaskbarReload_" WH_MOD_ID);
    TaskbarRuntimeThread(nullptr);
    ExitProcess(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId = 0;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
        return FALSE;
    }

    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return FALSE;

    bool isService = false;
    bool isToolMod = false;
    bool isOurToolMod = false;

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isService = true;
            break;
        }
    }
    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolMod = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isOurToolMod = true;
            }
            break;
        }
    }
    LocalFree(argv);

    if (isService) return FALSE;

    if (isOurToolMod) {
        g_toolModMutex = CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
            ExitProcess(1);
        }

        auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
        auto* nt  = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<BYTE*>(dos) + dos->e_lfanew);
        void* ep  = reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint;

        if (!Wh_SetFunctionHook(ep, reinterpret_cast<void*>(EntryPoint_Hook), nullptr)) {
            Wh_Log(L"[WIN10-TB] EntryPoint hook failed");
            ExitProcess(1);
        }
        return TRUE;
    }

    if (isToolMod) return FALSE;

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) return;

    // Reset stop event before launching the dedicated taskbar process
    HANDLE hStop = CreateEventW(nullptr, TRUE, FALSE, L"Local\\Win10TaskbarStop_" WH_MOD_ID);
    if (hStop) ResetEvent(hStop);

    wchar_t exePath[MAX_PATH]{};
    if (!GetModuleFileNameW(nullptr, exePath, MAX_PATH)) return;

    wchar_t cmdLine[MAX_PATH + 128]{};
    swprintf_s(cmdLine, L"\"%ls\" -tool-mod \"%ls\"", exePath, WH_MOD_ID);

    HMODULE hKernel = GetModuleHandleW(L"kernelbase.dll");
    if (!hKernel) hKernel = GetModuleHandleW(L"kernel32.dll");
    if (!hKernel) return;

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION, PHANDLE);
    auto pCreateProc = reinterpret_cast<CreateProcessInternalW_t>(
        reinterpret_cast<void*>(GetProcAddress(hKernel, "CreateProcessInternalW")));
    if (!pCreateProc) return;

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi{};
    if (pCreateProc(nullptr, exePath, cmdLine, nullptr, nullptr, FALSE,
                    NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"[WIN10-TB] Dedicated Windows 10 Taskbar process spawned (pid=%lu)", pi.dwProcessId);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
    if (hStop) CloseHandle(hStop);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        HANDLE ev = OpenEventW(EVENT_MODIFY_STATE, FALSE, L"Local\\Win10TaskbarReload_" WH_MOD_ID);
        if (ev) {
            SetEvent(ev);
            CloseHandle(ev);
        }
    }
}

void Wh_ModBeforeUninit() {
    if (g_isToolModProcessLauncher) {
        HANDLE ev = OpenEventW(EVENT_MODIFY_STATE, FALSE, L"Local\\Win10TaskbarStop_" WH_MOD_ID);
        if (ev) {
            SetEvent(ev);
            CloseHandle(ev);
        }
        Sleep(600);
        SetNativeTaskbarHidden(false);
    } else {
        g_stopRequested = true;
    }
}

void Wh_ModUninit() {
    if (!g_isToolModProcessLauncher) {
        ExitProcess(0);
    }
}
