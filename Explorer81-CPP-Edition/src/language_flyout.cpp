// SPDX-License-Identifier: GPL-3.0-or-later
// Portions are incorporated verbatim from the Windows 7/8/8.1/10 Taskbar
// Recreation mod by babamohammed2022, licensed under
// GPL-3.0-or-later: https://github.com/ramensoftware/windhawk-mods/blob/master/mods/win81-taskbar-recreation.wh.cpp
// The renderer in turn retains its upstream attribution to Windows 8x Language
// Flyout 0.1.1 by AdmXP8. The copied renderer is kept verbatim; the surrounding
// taskbar, input-hook, and layout-switching glue is adapted for Explorer8.1.
// The repository's LICENSE is GPL-3.0, compatible with GPL-3.0-or-later.

#include "language_flyout.h"

#include <windows.h>
#include <shellapi.h>
#include <windowsx.h>
#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

namespace {

struct LanguageFlyoutItem {
    HKL hkl = nullptr;
    LANGID langId = 0;
    std::wstring abbreviation, region, languageName, layoutName;
};

struct LanguageFlyoutState {
    HWND languageFlyout = nullptr;
    HWND languageFlyoutTarget = nullptr;
    DWORD languageFlyoutTargetPid = 0;
    DWORD languageFlyoutTargetThread = 0;
    bool languageFlyoutModern = false;
    bool languageFlyoutFooterHover = false;
    int languageFlyoutScroll = 0;
    int languageFlyoutRows = 1;
    COLORREF languageFlyoutAccent = RGB(0, 120, 215);
    int languageFlyoutHover = -1;
    size_t languageFlyoutSelected = 0;
    std::vector<LanguageFlyoutItem> languageFlyoutItems;
};

static LanguageFlyoutState g_state;
static LanguageFlyoutState* s = &g_state;
static constexpr wchar_t kFlyoutClass[] = L"WH_Taskbar81LanguageFlyout";
static constexpr UINT kShowFlyoutMessage = WM_APP + 0x581;
static constexpr UINT kFlyoutFooterHeight = 94;
static HHOOK g_mouseHook = nullptr;
static HHOOK g_keyboardHook = nullptr;
static DWORD g_flyoutThreadId = 0;
static HINSTANCE g_module = nullptr;
static PVOID volatile g_pendingLanguageTarget = nullptr;
static volatile LONG g_started = 0;
static volatile LONG g_bypassNativeSwitcher = 0;
static bool g_winHeld = false;
static bool g_swallowSpaceUp = false;
static bool g_classRegistered = false;

static const wchar_t* Tr(const wchar_t*, const wchar_t* english) { return english; }
static UINT LanguageFlyoutDpi(HWND hwnd) {
    UINT dpi = hwnd ? GetDpiForWindow(hwnd) : 0;
    return dpi ? dpi : 96;
}
static int LanguageFlyoutPx(int value, UINT dpi) {
    return MulDiv(value, (int)(dpi ? dpi : 96), 96);
}

// Adapted from Windows 8x Language Flyout 0.1.1 by AdmXP8. It uses the
// existing taskbar's window, layout list and switching logic rather than
// installing a second set of system-wide hooks or a separate worker.
static bool PaintAdmLanguageFlyout(HWND hwnd, HDC dc) {
    if (!s || !dc)
        return false;
    RECT client{};
    if (!GetClientRect(hwnd, &client) || client.right <= 0 ||
        client.bottom <= 0)
        return false;
    HDC mem = CreateCompatibleDC(dc);
    if (!mem)
        return false;
    HBITMAP bitmap = CreateCompatibleBitmap(dc, client.right, client.bottom);
    if (!bitmap) {
        DeleteDC(mem);
        return false;
    }
    HGDIOBJ oldBitmap = SelectObject(mem, bitmap);
    if (!oldBitmap || oldBitmap == HGDI_ERROR) {
        DeleteObject(bitmap);
        DeleteDC(mem);
        return false;
    }
    UINT dpi = LanguageFlyoutDpi(hwnd);
    auto px = [dpi](int n) { return LanguageFlyoutPx(n, dpi); };
    auto fill = [mem](const RECT& rect, COLORREF color) {
        HBRUSH brush = CreateSolidBrush(color);
        if (brush) {
            FillRect(mem, &rect, brush);
            DeleteObject(brush);
        }
    };
    auto font = [dpi](int size, int weight) {
        return CreateFontW(-LanguageFlyoutPx(size, dpi), 0, 0, 0, weight, FALSE,
                           FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                           CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                           DEFAULT_PITCH, L"Segoe UI");
    };
    HFONT normal = font(15, FW_NORMAL), bold = font(15, FW_SEMIBOLD),
          small = font(12, FW_NORMAL);
    if (!normal || !bold || !small) {
        if (normal)
            DeleteObject(normal);
        if (bold)
            DeleteObject(bold);
        if (small)
            DeleteObject(small);
        SelectObject(mem, oldBitmap);
        DeleteObject(bitmap);
        DeleteDC(mem);
        return false;
    }
    SetBkMode(mem, TRANSPARENT);
    auto text = [mem](HFONT f, COLORREF color, RECT r, const wchar_t* str) {
        HGDIOBJ old = SelectObject(mem, f);
        SetTextColor(mem, color);
        DrawTextW(mem, str, -1, &r,
                  DT_LEFT | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
        SelectObject(mem, old);
    };
    fill(client, RGB(42, 42, 42));
    RECT inside{px(2), px(2), client.right - px(2), client.bottom - px(2)};
    fill(inside, GetSysColor(COLOR_WINDOW));
    COLORREF accent = s->languageFlyoutAccent;
    int count = (int)s->languageFlyoutItems.size();
    int rows = std::min(s->languageFlyoutRows, count);
    for (int row = 0; row < rows; ++row) {
        int i = row + s->languageFlyoutScroll;
        if (i >= count)
            break;
        const auto& item = s->languageFlyoutItems[i];
        int y = px(7) + px(60) * row;
        RECT rect{px(2), y, client.right - px(2), y + px(60)};
        bool selected = (size_t)i == s->languageFlyoutSelected;
        if (selected)
            fill(rect, accent);
        else if (i == s->languageFlyoutHover)
            fill(rect, RGB(216, 216, 216));
        COLORREF color =
            selected ? RGB(255, 255, 255) : GetSysColor(COLOR_WINDOWTEXT);
        RECT code{px(16), y + px(10), px(70), y + px(31)};
        RECT title{px(76), y + px(10), client.right - px(12), y + px(30)};
        RECT sub{px(76), y + px(30), client.right - px(12), y + px(50)};
        text(bold, color, code, item.abbreviation.c_str());
        text(normal, color, title, item.languageName.c_str());
        text(normal, color, sub, item.layoutName.c_str());
    }
    int footer = px(7) + px(60) * rows;
    RECT sep{px(16), footer + px(10), client.right - px(16), footer + px(11)};
    fill(sep, RGB(42, 42, 42));
    RECT link{px(16), footer + px(29), client.right - px(12), footer + px(50)};
    HFONT linkHover = nullptr;
    if (s->languageFlyoutFooterHover)
        linkHover = CreateFontW(-LanguageFlyoutPx(15, dpi), 0, 0, 0, FW_NORMAL,
                                FALSE, TRUE, FALSE, DEFAULT_CHARSET,
                                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    text(linkHover ? linkHover : normal, accent, link,
         Tr(L"Preferenze lingua", L"Language preferences"));
    if (linkHover)
        DeleteObject(linkHover);
    RECT hint{px(16), footer + px(53), client.right - px(8), footer + px(71)};
    text(small, GetSysColor(COLOR_WINDOWTEXT), hint,
         Tr(L"Per cambiare lingua, premi Windows + Spazio",
            L"For easy switching, press Windows key + Space"));
    if (count > rows) {
        RECT marker{client.right - px(9), px(7), client.right - px(5), footer};
        fill(marker, RGB(220, 220, 220));
    }
    BOOL painted =
        BitBlt(dc, 0, 0, client.right, client.bottom, mem, 0, 0, SRCCOPY);
    DeleteObject(normal);
    DeleteObject(bold);
    DeleteObject(small);
    SelectObject(mem, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(mem);
    return painted != FALSE;
}

static std::vector<HKL> QueryKeyboardLayouts() {
    int count = GetKeyboardLayoutList(0, nullptr);
    if (count <= 0 || count > 64)
        return {};
    std::vector<HKL> layouts((size_t)count);
    int fetched = GetKeyboardLayoutList(count, layouts.data());
    if (fetched <= 0)
        return {};
    layouts.resize((size_t)std::min(fetched, count));
    layouts.erase(std::remove(layouts.begin(), layouts.end(), nullptr),
                  layouts.end());
    return layouts;
}

static std::wstring ReadKeyboardLayoutName(HKL hkl) {
    wchar_t klid[16]{};
    DWORD value = (DWORD)(ULONG_PTR)hkl;
    WORD device = HIWORD(value), lang = LOWORD(value);
    if (device && device != lang && (device & 0xf000) != 0xf000)
        swprintf(klid, ARRAYSIZE(klid), L"%04X%04X", device, lang);
    else
        swprintf(klid, ARRAYSIZE(klid), L"%08X", (UINT)lang);
    std::wstring keyPath = L"SYSTEM\\CurrentControlSet\\Control\\Keyboard Layouts\\";
    keyPath += klid;
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, keyPath.c_str(), 0, KEY_READ, &key) != ERROR_SUCCESS)
        return {};
    wchar_t name[256]{};
    DWORD size = sizeof(name) - sizeof(wchar_t);
    LSTATUS status = RegQueryValueExW(key, L"Layout Text", nullptr, nullptr,
        reinterpret_cast<LPBYTE>(name), &size);
    RegCloseKey(key);
    return status == ERROR_SUCCESS ? std::wstring(name) : std::wstring{};
}

static void PopulateLanguageFlyoutItems(HKL active) {
    s->languageFlyoutItems.clear();
    s->languageFlyoutSelected = 0;
    auto layouts = QueryKeyboardLayouts();
    auto activeIt = std::find(layouts.begin(), layouts.end(), active);
    if (activeIt != layouts.end())
        std::rotate(layouts.begin(), activeIt, activeIt + 1);
    for (HKL hkl : layouts) {
        LanguageFlyoutItem item;
        item.hkl = hkl;
        item.langId = LOWORD((ULONG_PTR)hkl);
        LCID locale = MAKELCID(item.langId, SORT_DEFAULT);
        wchar_t value[128]{};
        if (GetLocaleInfoW(locale, LOCALE_SISO639LANGNAME2, value, ARRAYSIZE(value)) > 1) {
            CharUpperBuffW(value, (DWORD)wcslen(value));
            item.abbreviation = value;
        }
        if (GetLocaleInfoW(locale, LOCALE_SISO3166CTRYNAME, value, ARRAYSIZE(value)) > 1 && wcscmp(value, L"ZZZ")) {
            CharUpperBuffW(value, (DWORD)wcslen(value));
            item.region = value;
        }
        if (GetLocaleInfoW(locale, LOCALE_SLOCALIZEDLANGUAGENAME, value, ARRAYSIZE(value)) > 1)
            item.languageName = value;
        item.layoutName = ReadKeyboardLayoutName(hkl);
        if (item.languageName.empty()) item.languageName = item.layoutName;
        if (item.layoutName.empty()) item.layoutName = item.languageName;
        if (item.languageName.empty()) item.languageName = L"Input language";
        if (item.layoutName.empty()) item.layoutName = L"Keyboard layout";
        if (item.abbreviation.empty()) {
            swprintf(value, ARRAYSIZE(value), L"%04X", item.langId);
            item.abbreviation = value;
        }
        if (hkl == active) s->languageFlyoutSelected = s->languageFlyoutItems.size();
        s->languageFlyoutItems.push_back(std::move(item));
    }
    s->languageFlyoutHover = -1;
    s->languageFlyoutFooterHover = false;
}

static RECT LanguageIndicatorScreenRect() {
    RECT rect{};
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    if (!tray || GetWindowThreadProcessId(tray, &pid) == 0 || pid != GetCurrentProcessId())
        return rect;
    HWND notify = FindWindowExW(tray, nullptr, L"TrayNotifyWnd", nullptr);
    HWND input = notify ? FindWindowExW(notify, nullptr, L"TrayInputIndicatorWClass", nullptr) : nullptr;
    if (input) GetWindowRect(input, &rect);
    return rect;
}

static HWND InputLanguageTarget() {
    HWND foreground = GetForegroundWindow();
    DWORD pid = 0;
    DWORD thread = foreground ? GetWindowThreadProcessId(foreground, &pid) : 0;
    if (thread && pid != GetCurrentProcessId()) {
        GUITHREADINFO info{};
        info.cbSize = sizeof(info);
        if (GetGUIThreadInfo(thread, &info) && info.hwndFocus && IsWindow(info.hwndFocus))
            return info.hwndFocus;
        return foreground;
    }
    return GetDesktopWindow();
}

static void SavePendingLanguageTarget() {
    InterlockedExchangePointer(&g_pendingLanguageTarget, InputLanguageTarget());
}

static HWND TakePendingLanguageTarget() {
    return (HWND)InterlockedExchangePointer(&g_pendingLanguageTarget, nullptr);
}

static void HideLanguageFlyout() {
    if (s->languageFlyout && IsWindow(s->languageFlyout))
        ShowWindow(s->languageFlyout, SW_HIDE);
    s->languageFlyoutHover = -1;
    s->languageFlyoutFooterHover = false;
}

static bool SendInputKey(WORD key, bool down, bool extended) {
    INPUT input{};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = key;
    input.ki.dwFlags = (extended ? KEYEVENTF_EXTENDEDKEY : 0) |
                       (down ? 0 : KEYEVENTF_KEYUP);
    return SendInput(1, &input, sizeof(input)) == 1;
}

static bool ChangeLayoutWithNativeWinSpace(HKL wanted, DWORD targetThread) {
    if (!wanted || !targetThread || GetKeyboardLayout(targetThread) == wanted)
        return GetKeyboardLayout(targetThread) == wanted;
    HWND target = s->languageFlyoutTarget;
    DWORD pid = 0;
    if (!target || !IsWindow(target) ||
        GetWindowThreadProcessId(target, &pid) != targetThread ||
        pid != s->languageFlyoutTargetPid)
        return false;

    HWND foregroundTarget = GetAncestor(target, GA_ROOT);
    if (!foregroundTarget) foregroundTarget = target;
    HideLanguageFlyout();
    if (!SetForegroundWindow(foregroundTarget))
        return false;
    Sleep(100);

    InterlockedIncrement(&g_bypassNativeSwitcher);
    size_t maxSteps = std::max<size_t>(2, s->languageFlyoutItems.size() + 1);
    for (size_t i = 0; i < maxSteps; ++i) {
        if (!SendInputKey(VK_LWIN, true, true)) break;
        Sleep(80);
        if (SendInputKey(VK_SPACE, true, false)) {
            Sleep(60);
            SendInputKey(VK_SPACE, false, false);
        }
        Sleep(80);
        SendInputKey(VK_LWIN, false, true);
        // Let the shell commit one Win+Space chord before polling. Repeating
        // paced chords mirrors Explorer's input-switch cycling behavior.
        ULONGLONG deadline = GetTickCount64() + 600;
        do {
            if (GetKeyboardLayout(targetThread) == wanted) break;
            Sleep(25);
        } while (GetTickCount64() < deadline);
        if (GetKeyboardLayout(targetThread) == wanted) break;
    }
    InterlockedDecrement(&g_bypassNativeSwitcher);
    Sleep(150);
    return GetKeyboardLayout(targetThread) == wanted;
}

static bool RequestLanguageFlyoutLayout(size_t index) {
    if (index >= s->languageFlyoutItems.size()) return false;
    HKL hkl = s->languageFlyoutItems[index].hkl;
    HWND target = s->languageFlyoutTarget;
    DWORD pid = 0;
    DWORD tid = target ? GetWindowThreadProcessId(target, &pid) : 0;
    auto layouts = QueryKeyboardLayouts();
    if (!target || !IsWindow(target) || pid != s->languageFlyoutTargetPid ||
        tid != s->languageFlyoutTargetThread ||
        std::find(layouts.begin(), layouts.end(), hkl) == layouts.end())
        return false;
    if (GetKeyboardLayout(tid) == hkl) return true;

    auto requestTo = [tid, hkl](HWND recipient) {
        if (!recipient || !IsWindow(recipient)) return false;
        DWORD_PTR messageResult = 0;
        if (!SendMessageTimeoutW(recipient, WM_INPUTLANGCHANGEREQUEST, 0,
                                 (LPARAM)hkl, SMTO_ABORTIFHUNG | SMTO_BLOCK,
                                 1000, &messageResult))
            return false;
        ULONGLONG deadline = GetTickCount64() + 1000;
        do {
            if (GetKeyboardLayout(tid) == hkl) return true;
            Sleep(25);
        } while (GetTickCount64() < deadline);
        return false;
    };

    // The native shell forwards input-switch requests through the focused
    // window. Some classic controls do not consume this message, so retry on
    // the owning top-level window before reporting a failed layout change.
    bool accepted = requestTo(target);
    if (!accepted) {
        HWND root = GetAncestor(target, GA_ROOT);
        accepted = root != target && requestTo(root);
    }
    if (accepted) {
        // Some classic controls report an accepted request before their input
        // queue has committed it. Require the requested layout to persist, then
        // fall back to the actual shell hotkey cycle if it did not.
        Sleep(200);
        if (GetKeyboardLayout(tid) == hkl) return true;
    }
    return ChangeLayoutWithNativeWinSpace(hkl, tid);
}

static int LanguageFlyoutHit(HWND hwnd, POINT point);
static void ShowLanguageFlyout();

static LRESULT CALLBACK LanguageFlyoutProc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) {
    switch (message) {
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(hwnd, &ps);
            if (dc) { PaintAdmLanguageFlyout(hwnd, dc); EndPaint(hwnd, &ps); }
            return 0;
        }
        case WM_ERASEBKGND: return 1;
        case WM_MOUSEMOVE: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            int hit = LanguageFlyoutHit(hwnd, p);
            int count = (int)s->languageFlyoutItems.size();
            int hover = hit >= 0 && hit < count ? hit : -1;
            bool footer = hit == count;
            if (hover != s->languageFlyoutHover || footer != s->languageFlyoutFooterHover) {
                s->languageFlyoutHover = hover;
                s->languageFlyoutFooterHover = footer;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&track);
            return 0;
        }
        case WM_MOUSELEAVE:
            s->languageFlyoutHover = -1;
            s->languageFlyoutFooterHover = false;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_MOUSEWHEEL: {
            int maxScroll = std::max(0, (int)s->languageFlyoutItems.size() - s->languageFlyoutRows);
            int delta = GET_WHEEL_DELTA_WPARAM(wp);
            if (delta) s->languageFlyoutScroll = std::clamp(s->languageFlyoutScroll + (delta < 0 ? 1 : -1), 0, maxScroll);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        case WM_LBUTTONUP: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            int hit = LanguageFlyoutHit(hwnd, p);
            int count = (int)s->languageFlyoutItems.size();
            if (hit >= 0 && hit < count) {
                SetPropW(hwnd, L"Wrp81.LanguageSelectedHKL",
                         (HANDLE)s->languageFlyoutItems[(size_t)hit].hkl);
                BOOL switched = RequestLanguageFlyoutLayout((size_t)hit);
                SetPropW(hwnd, L"Wrp81.LanguageSwitchResult",
                         (HANDLE)(ULONG_PTR)(switched ? 1 : 2));
                HideLanguageFlyout();
            } else if (hit == count) {
                HideLanguageFlyout();
                ShellExecuteW(nullptr, L"open", L"ms-settings:regionlanguage", nullptr, nullptr, SW_SHOWNORMAL);
            } else HideLanguageFlyout();
            return 0;
        }
        case WM_KEYDOWN: {
            size_t count = s->languageFlyoutItems.size();
            if (!count) return 0;
            if (wp == VK_ESCAPE) { HideLanguageFlyout(); return 0; }
            if (wp == VK_DOWN || wp == VK_TAB) s->languageFlyoutSelected = (s->languageFlyoutSelected + 1) % count;
            else if (wp == VK_UP) s->languageFlyoutSelected = (s->languageFlyoutSelected + count - 1) % count;
            else if (wp == VK_RETURN || wp == VK_SPACE) {
                RequestLanguageFlyoutLayout(s->languageFlyoutSelected);
                HideLanguageFlyout();
                return 0;
            } else break;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) HideLanguageFlyout();
            return 0;
        case WM_CLOSE: HideLanguageFlyout(); return 0;
        case WM_DESTROY:
            if (s->languageFlyout == hwnd) s->languageFlyout = nullptr;
            return 0;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}

// Verbatim upstream hit-testing logic.
static int LanguageFlyoutHit(HWND hwnd, POINT point) {
    if (!s)
        return -1;
    RECT client{};
    if (!GetClientRect(hwnd, &client))
        return -1;
    UINT dpi = LanguageFlyoutDpi(hwnd);
    int itemHeight = LanguageFlyoutPx(60, dpi);
    int count = (int)s->languageFlyoutItems.size(),
        padding = LanguageFlyoutPx(16, dpi);
    int rows = s->languageFlyoutModern ? std::min(count, s->languageFlyoutRows)
                                       : count;
    int border = std::max(1, LanguageFlyoutPx(2, dpi)),
        top = LanguageFlyoutPx(7, dpi);
    int width = client.right - client.left;
    if (point.x >= border && point.x < width - border && point.y >= top &&
        point.y < top + rows * itemHeight)
        return (point.y - top) / itemHeight +
               (s->languageFlyoutModern ? s->languageFlyoutScroll : 0);
    int linkY = top + rows * itemHeight +
                LanguageFlyoutPx(s->languageFlyoutModern ? 29 : 32, dpi);
    if (point.y >= linkY && point.y <= linkY + LanguageFlyoutPx(22, dpi) &&
        point.x >= padding && point.x <= width - padding)
        return count;
    return -1;
}

static void ShowLanguageFlyout() {
    RECT cell = LanguageIndicatorScreenRect();
    if (cell.right <= cell.left || cell.bottom <= cell.top) return;
    if (s->languageFlyout && IsWindowVisible(s->languageFlyout)) { HideLanguageFlyout(); return; }
    s->languageFlyoutTarget = TakePendingLanguageTarget();
    if (!s->languageFlyoutTarget || !IsWindow(s->languageFlyoutTarget))
        s->languageFlyoutTarget = InputLanguageTarget();
    s->languageFlyoutTargetThread = GetWindowThreadProcessId(
        s->languageFlyoutTarget, &s->languageFlyoutTargetPid);
    if (!s->languageFlyoutTargetThread) return;
    PopulateLanguageFlyoutItems(GetKeyboardLayout(s->languageFlyoutTargetThread));
    if (s->languageFlyoutItems.empty()) return;
    s->languageFlyoutModern = false;
    s->languageFlyoutAccent = RGB(0, 120, 215);
    s->languageFlyoutRows = std::max(1, std::min((int)s->languageFlyoutItems.size(), 6));
    s->languageFlyoutScroll = 0;
    if (!g_classRegistered) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = LanguageFlyoutProc;
        wc.hInstance = g_module;
        wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
        wc.lpszClassName = kFlyoutClass;
        if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return;
        g_classRegistered = true;
    }
    if (!s->languageFlyout) {
        s->languageFlyout = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
            kFlyoutClass, L"Windows 8.1 Language Switcher",
            WS_POPUP | WS_CLIPCHILDREN, 0, 0, 100, 100, nullptr, nullptr,
            g_module, nullptr);
        if (!s->languageFlyout) return;
    }
    SetPropW(s->languageFlyout, L"Wrp81.LanguageTargetWindow",
             (HANDLE)s->languageFlyoutTarget);
    SetPropW(s->languageFlyout, L"Wrp81.LanguageTargetThread",
             (HANDLE)(ULONG_PTR)s->languageFlyoutTargetThread);
    SetPropW(s->languageFlyout, L"Wrp81.LanguageInitialHKL",
             (HANDLE)GetKeyboardLayout(s->languageFlyoutTargetThread));
    SetPropW(s->languageFlyout, L"Wrp81.LanguageSwitchResult",
             (HANDLE)(ULONG_PTR)0);
    SetPropW(s->languageFlyout, L"Wrp81.LanguageSelectedHKL",
             (HANDLE)(ULONG_PTR)0);
    UINT dpi = LanguageFlyoutDpi(s->languageFlyout);
    int width = LanguageFlyoutPx(304, dpi);
    int height = LanguageFlyoutPx(94, dpi) + s->languageFlyoutRows * LanguageFlyoutPx(60, dpi);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR monitor = MonitorFromRect(&cell, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoW(monitor, &mi)) return;
    int x = cell.right - width, y = cell.top - height;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT trayRect{};
    if (tray && GetWindowRect(tray, &trayRect)) {
        const RECT& m = mi.rcMonitor;
        int edgeTop = abs(trayRect.top - m.top);
        int edgeBottom = abs(m.bottom - trayRect.bottom);
        int edgeLeft = abs(trayRect.left - m.left);
        int edgeRight = abs(m.right - trayRect.right);
        int nearest = std::min(std::min(edgeTop, edgeBottom),
                               std::min(edgeLeft, edgeRight));
        if (nearest == edgeTop) {
            y = trayRect.bottom;
        } else if (nearest == edgeBottom) {
            y = trayRect.top - height;
        } else if (nearest == edgeLeft) {
            x = trayRect.right;
            y = cell.bottom - height;
        } else {
            x = trayRect.left - width;
            y = cell.bottom - height;
        }
    }
    // Like the native Explorer input-switch control, use the indicator's
    // screen rectangle as anchor: align the flyout's outer edge with the label,
    // and keep its nearest edge flush to the taskbar's monitor edge.
    x = std::clamp(x, (int)mi.rcWork.left, (int)mi.rcWork.right - width);
    y = std::clamp(y, (int)mi.rcWork.top, (int)mi.rcWork.bottom - height);
    SetWindowPos(s->languageFlyout, HWND_TOPMOST, x, y, width, height,
                 SWP_SHOWWINDOW);
    ShowWindow(s->languageFlyout, SW_SHOW);
    SetForegroundWindow(s->languageFlyout);
    SetActiveWindow(s->languageFlyout);
    SetFocus(s->languageFlyout);
    InvalidateRect(s->languageFlyout, nullptr, FALSE);
}

static bool PointInRect(POINT point, const RECT& rect) {
    return point.x >= rect.left && point.x < rect.right &&
           point.y >= rect.top && point.y < rect.bottom;
}

static LRESULT CALLBACK MouseHookProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && wp == WM_LBUTTONDOWN) {
        const auto* mouse = reinterpret_cast<const MSLLHOOKSTRUCT*>(lp);
        RECT input = LanguageIndicatorScreenRect();
        if (mouse && PointInRect(mouse->pt, input)) {
            // Explorer's CTrayInputIndicator invokes its input-switch flyout
            // from WM_LBUTTONDOWN and passes GetWindowRect(indicator). Capture
            // the currently focused app before the shell's click can steal it.
            SavePendingLanguageTarget();
            PostThreadMessageW(g_flyoutThreadId, kShowFlyoutMessage, 0, 0);
            return 1;
        }
    }
    return CallNextHookEx(g_mouseHook, code, wp, lp);
}

static LRESULT CALLBACK KeyboardHookProc(int code, WPARAM wp, LPARAM lp) {
    if (InterlockedCompareExchange(&g_bypassNativeSwitcher, 0, 0) != 0)
        return CallNextHookEx(g_keyboardHook, code, wp, lp);
    if (code == HC_ACTION) {
        const auto* key = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lp);
        if (key) {
            bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
            bool up = wp == WM_KEYUP || wp == WM_SYSKEYUP;
            if (down && (key->vkCode == VK_LWIN || key->vkCode == VK_RWIN)) g_winHeld = true;
            if (down && key->vkCode == VK_SPACE && g_winHeld) {
                if (!s->languageFlyout || !IsWindowVisible(s->languageFlyout)) {
                    SavePendingLanguageTarget();
                    PostThreadMessageW(g_flyoutThreadId, kShowFlyoutMessage, 0, 0);
                    g_swallowSpaceUp = true;
                    return 1;
                }
            }
            if (up && key->vkCode == VK_SPACE && g_swallowSpaceUp) {
                g_swallowSpaceUp = false;
                return 1;
            }
            if (up && (key->vkCode == VK_LWIN || key->vkCode == VK_RWIN)) g_winHeld = false;
        }
    }
    return CallNextHookEx(g_keyboardHook, code, wp, lp);
}

static DWORD WINAPI LanguageFlyoutThread(LPVOID) {
    g_flyoutThreadId = GetCurrentThreadId();
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                       GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&KeyboardHookProc), &module);
    g_module = module ? module : GetModuleHandleW(nullptr);
    g_keyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardHookProc, g_module, 0);
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc, g_module, 0);
    if (!g_keyboardHook || !g_mouseHook) {
        OutputDebugStringW(L"wrp81: language flyout hooks failed\n");
    }
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == kShowFlyoutMessage) ShowLanguageFlyout();
        else { TranslateMessage(&msg); DispatchMessageW(&msg); }
    }
    if (g_keyboardHook) UnhookWindowsHookEx(g_keyboardHook);
    if (g_mouseHook) UnhookWindowsHookEx(g_mouseHook);
    g_keyboardHook = g_mouseHook = nullptr;
    return 0;
}

} // namespace

void Wrp81StartLanguageFlyout() noexcept {
    if (InterlockedCompareExchange(&g_started, 1, 0) != 0) return;
    HANDLE thread = CreateThread(nullptr, 0, LanguageFlyoutThread, nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);
    else InterlockedExchange(&g_started, 0);
}
