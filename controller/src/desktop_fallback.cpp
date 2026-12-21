// Independent wallpaper fallback adapted from the design and WIC/GDI approach
// of RandomGuy5747's "Visible Wallpaper without explorer.exe" Windhawk mod.
// MIT license and source attribution: ../../Explorer81-CPP-Edition/
// LICENSE-MIT-Visible-Wallpaper.txt and THIRD_PARTY_NOTICES.md.
#include "desktop_fallback.h"

#include <windowsx.h>
#include <objbase.h>
#include <commctrl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <wincodec.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cwchar>
#include <string>
#include <vector>

namespace wrp81 {
namespace {

constexpr wchar_t kWindowClass[] = L"Wrp81IndependentDesktopWallpaper";
constexpr UINT kShowFallback = WM_APP + 0x61;
constexpr UINT kHideFallback = WM_APP + 0x62;
constexpr UINT kStopFallback = WM_APP + 0x63;
constexpr UINT kMaxPathChars = 32768;

const GUID kClsidWicImagingFactory = {
    0xCACAF262, 0x9370, 0x4615,
    {0xA1, 0x3B, 0x9F, 0x55, 0x39, 0xDA, 0x4C, 0x0A}};
const GUID kIidWicImagingFactory = {
    0xEC5EC8A9, 0xC395, 0x4314,
    {0x9C, 0x77, 0x54, 0xD7, 0xA9, 0x35, 0xFF, 0x70}};
const GUID kWicPixelFormat32bppBGR = {
    0x6FDDC324, 0x4E03, 0x4BFE,
    {0xB1, 0x85, 0x3D, 0x77, 0x76, 0x8D, 0xC9, 0x0E}};

struct DesktopIconItem {
    PIDLIST_ABSOLUTE pidl = nullptr;
};

struct WallpaperState {
    HWND window = nullptr;
    HWND iconView = nullptr;
    HIMAGELIST iconImages = nullptr;
    std::vector<DesktopIconItem> icons;
    HBITMAP bitmap = nullptr;
    UINT bitmapWidth = 0;
    UINT bitmapHeight = 0;
    bool initSucceeded = false;
    bool visible = false;
};

WallpaperState g_state;

void releaseBitmap() noexcept
{
    if (g_state.bitmap != nullptr) {
        DeleteObject(g_state.bitmap);
        g_state.bitmap = nullptr;
    }
    g_state.bitmapWidth = 0;
    g_state.bitmapHeight = 0;
}

bool loadCurrentWallpaper() noexcept
{
    wchar_t path[kMaxPathChars] = {};
    if (!SystemParametersInfoW(SPI_GETDESKWALLPAPER,
            kMaxPathChars, path, 0) || path[0] == L'\0') {
        return false;
    }
    path[kMaxPathChars - 1] = L'\0';

    IWICImagingFactory* factory = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICFormatConverter* converter = nullptr;
    HBITMAP bitmap = nullptr;
    void* pixels = nullptr;
    HRESULT hr = CoCreateInstance(kClsidWicImagingFactory, nullptr,
        CLSCTX_INPROC_SERVER, kIidWicImagingFactory,
        reinterpret_cast<void**>(&factory));
    if (SUCCEEDED(hr) && factory != nullptr) {
        hr = factory->CreateDecoderFromFilename(path, nullptr,
            GENERIC_READ, WICDecodeMetadataCacheOnLoad, &decoder);
    }
    if (SUCCEEDED(hr) && decoder != nullptr) {
        hr = decoder->GetFrame(0, &frame);
    }
    if (SUCCEEDED(hr) && frame != nullptr) {
        hr = factory->CreateFormatConverter(&converter);
    }
    if (SUCCEEDED(hr) && converter != nullptr) {
        hr = converter->Initialize(frame, kWicPixelFormat32bppBGR,
            WICBitmapDitherTypeNone, nullptr, 0.0,
            WICBitmapPaletteTypeCustom);
    }

    UINT width = 0;
    UINT height = 0;
    if (SUCCEEDED(hr) && converter != nullptr) {
        hr = converter->GetSize(&width, &height);
    }
    if (SUCCEEDED(hr) && width > 0 && height > 0 &&
        width <= 16384 && height <= 16384 &&
        static_cast<uint64_t>(width) * height <=
            (static_cast<uint64_t>(1) << 28)) {
        BITMAPINFO info = {};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = static_cast<LONG>(width);
        info.bmiHeader.biHeight = -static_cast<LONG>(height);
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS,
            &pixels, nullptr, 0);
        if (bitmap == nullptr || pixels == nullptr) {
            hr = HRESULT_FROM_WIN32(GetLastError());
        } else {
            const UINT stride = width * 4;
            const UINT bytes = stride * height;
            hr = converter->CopyPixels(nullptr, stride, bytes,
                static_cast<BYTE*>(pixels));
        }
    } else if (SUCCEEDED(hr)) {
        hr = E_INVALIDARG;
    }

    if (converter != nullptr) converter->Release();
    if (frame != nullptr) frame->Release();
    if (decoder != nullptr) decoder->Release();
    if (factory != nullptr) factory->Release();
    if (FAILED(hr) || bitmap == nullptr) {
        if (bitmap != nullptr) DeleteObject(bitmap);
        return false;
    }

    releaseBitmap();
    g_state.bitmap = bitmap;
    g_state.bitmapWidth = width;
    g_state.bitmapHeight = height;
    return true;
}

void paintWallpaperToDc(HDC target, const RECT& client) noexcept
{
    if (target == nullptr) return;
    HBRUSH background = CreateSolidBrush(GetSysColor(COLOR_DESKTOP));
    if (background != nullptr) {
        FillRect(target, &client, background);
        DeleteObject(background);
    } else {
        FillRect(target, &client,
            static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
    }
    if (g_state.bitmap != nullptr && g_state.bitmapWidth != 0 &&
        g_state.bitmapHeight != 0 && client.right > 0 && client.bottom > 0) {
        HDC source = CreateCompatibleDC(target);
        if (source != nullptr) {
            HGDIOBJ old = SelectObject(source, g_state.bitmap);
            if (old != nullptr && old != HGDI_ERROR) {
                SetStretchBltMode(target, HALFTONE);
                SetBrushOrgEx(target, 0, 0, nullptr);
                StretchBlt(target, 0, 0, client.right, client.bottom,
                    source, 0, 0, static_cast<int>(g_state.bitmapWidth),
                    static_cast<int>(g_state.bitmapHeight), SRCCOPY);
                SelectObject(source, old);
            }
            DeleteDC(source);
        }
    }
}

void paintWallpaper(HWND hwnd) noexcept
{
    PAINTSTRUCT paint = {};
    HDC target = BeginPaint(hwnd, &paint);
    if (target == nullptr) return;
    RECT client = {};
    GetClientRect(hwnd, &client);
    paintWallpaperToDc(target, client);
    EndPaint(hwnd, &paint);
}

void clearDesktopIcons() noexcept
{
    if (g_state.iconView != nullptr && IsWindow(g_state.iconView)) {
        ListView_DeleteAllItems(g_state.iconView);
    }
    for (auto& icon : g_state.icons) {
        if (icon.pidl) CoTaskMemFree(icon.pidl);
    }
    g_state.icons.clear();
    if (g_state.iconImages != nullptr) ImageList_RemoveAll(g_state.iconImages);
}

void populateDesktopIcons() noexcept
{
    if (g_state.iconView == nullptr || !IsWindow(g_state.iconView) ||
        g_state.iconImages == nullptr) return;
    IShellFolder* desktop = nullptr;
    IEnumIDList* enumeration = nullptr;
    try {
        clearDesktopIcons();
        if (FAILED(SHGetDesktopFolder(&desktop)) || !desktop) return;
        const HRESULT enumResult = desktop->EnumObjects(nullptr,
            SHCONTF_FOLDERS | SHCONTF_NONFOLDERS | SHCONTF_FASTITEMS,
            &enumeration);
        if (SUCCEEDED(enumResult) && enumeration) {
            PITEMID_CHILD child = nullptr;
            ULONG fetched = 0;
            while (enumeration->Next(1, &child, &fetched) == S_OK && fetched == 1) {
                PIDLIST_ABSOLUTE absolute = ILCloneFull(child);
                CoTaskMemFree(child);
                child = nullptr;
                if (!absolute) continue;
                SHFILEINFOW info = {};
                const DWORD_PTR got = SHGetFileInfoW(
                    reinterpret_cast<LPCWSTR>(absolute), 0, &info, sizeof(info),
                    SHGFI_PIDL | SHGFI_ICON | SHGFI_DISPLAYNAME | SHGFI_LARGEICON);
                if (!got || !info.hIcon) {
                    CoTaskMemFree(absolute);
                    continue;
                }
                const int image = ImageList_AddIcon(g_state.iconImages, info.hIcon);
                DestroyIcon(info.hIcon);
                if (image < 0) {
                    CoTaskMemFree(absolute);
                    continue;
                }
                const LPARAM itemIndex = static_cast<LPARAM>(g_state.icons.size());
                g_state.icons.push_back({absolute});
                LVITEMW item = {};
                item.mask = LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
                item.iItem = ListView_GetItemCount(g_state.iconView);
                item.pszText = info.szDisplayName;
                item.iImage = image;
                item.lParam = itemIndex;
                if (ListView_InsertItem(g_state.iconView, &item) < 0) {
                    CoTaskMemFree(g_state.icons.back().pidl);
                    g_state.icons.pop_back();
                }
            }
            if (child) CoTaskMemFree(child);
            ListView_Arrange(g_state.iconView, LVA_DEFAULT);
        }
    } catch (...) {
        clearDesktopIcons();
    }
    if (enumeration) enumeration->Release();
    if (desktop) desktop->Release();
}

void placeAndShowWallpaper(HWND zOrderAnchor = nullptr) noexcept;

LRESULT CALLBACK wallpaperProc(HWND hwnd, UINT message,
                               WPARAM wParam, LPARAM lParam) noexcept
{
    switch (message) {
    case WM_PAINT:
        paintWallpaper(hwnd);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PRINTCLIENT: {
        RECT client = {};
        GetClientRect(hwnd, &client);
        paintWallpaperToDc(reinterpret_cast<HDC>(wParam), client);
        return 0;
    }
    case WM_NCHITTEST: {
        if (g_state.iconView != nullptr && IsWindow(g_state.iconView)) {
            LVHITTESTINFO hit = {};
            hit.pt.x = GET_X_LPARAM(lParam);
            hit.pt.y = GET_Y_LPARAM(lParam);
            ScreenToClient(g_state.iconView, &hit.pt);
            const int index = ListView_HitTest(g_state.iconView, &hit);
            if (index >= 0 &&
                (hit.flags & (LVHT_ONITEMICON | LVHT_ONITEMLABEL)) != 0) {
                return HTCLIENT;
            }
        }
        return HTTRANSPARENT;
    }
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_NOTIFY:
        if (g_state.iconView != nullptr && lParam != 0) {
            const auto* header = reinterpret_cast<const NMHDR*>(lParam);
            if (header->hwndFrom == g_state.iconView &&
                header->code == NM_DBLCLK) {
                const auto* activation = reinterpret_cast<const NMITEMACTIVATE*>(lParam);
                if (activation->iItem >= 0) {
                    LVITEMW item = {};
                    item.mask = LVIF_PARAM;
                    item.iItem = activation->iItem;
                    if (ListView_GetItem(g_state.iconView, &item) &&
                        item.lParam >= 0 &&
                        static_cast<size_t>(item.lParam) < g_state.icons.size()) {
                        const PIDLIST_ABSOLUTE pidl =
                            g_state.icons[static_cast<size_t>(item.lParam)].pidl;
                        if (pidl) {
                            SHELLEXECUTEINFOW execute{};
                            execute.cbSize = sizeof(execute);
                            execute.fMask = SEE_MASK_IDLIST | SEE_MASK_FLAG_NO_UI;
                            execute.lpVerb = L"open";
                            execute.lpIDList = pidl;
                            execute.nShow = SW_SHOWNORMAL;
                            ShellExecuteExW(&execute);
                        }
                    }
                }
                return 0;
            }
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    case WM_SETTINGCHANGE:
        if (wParam == SPI_SETDESKWALLPAPER ||
            (lParam != 0 && _wcsicmp(reinterpret_cast<const wchar_t*>(lParam),
                                     L"Control Panel\\Desktop") == 0)) {
            if (loadCurrentWallpaper()) InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    case WM_DISPLAYCHANGE:
        if (g_state.visible) placeAndShowWallpaper();
        return 0;
    case WM_CLOSE:
        ShowWindow(hwnd, SW_HIDE);
        g_state.visible = false;
        return 0;
    case WM_DESTROY:
        clearDesktopIcons();
        g_state.window = nullptr;
        g_state.iconView = nullptr;
        if (g_state.iconImages != nullptr) {
            ImageList_Destroy(g_state.iconImages);
            g_state.iconImages = nullptr;
        }
        g_state.visible = false;
        return 0;
    default:
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}

bool createWallpaperWindow(HINSTANCE instance) noexcept
{
    WNDCLASSEXW cls = {};
    cls.cbSize = sizeof(cls);
    cls.lpfnWndProc = wallpaperProc;
    cls.hInstance = instance;
    cls.lpszClassName = kWindowClass;
    if (RegisterClassExW(&cls) == 0 && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        return false;
    }
    g_state.window = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kWindowClass, L"Explorer-independent desktop wallpaper",
        WS_POPUP | WS_CLIPCHILDREN,
        0, 0, 1, 1, nullptr, nullptr, instance, nullptr);
    if (g_state.window == nullptr) return false;

    INITCOMMONCONTROLSEX controls = {};
    controls.dwSize = sizeof(controls);
    controls.dwICC = ICC_LISTVIEW_CLASSES;
    if (!InitCommonControlsEx(&controls)) {
        DestroyWindow(g_state.window);
        g_state.window = nullptr;
        return false;
    }
    g_state.iconView = CreateWindowExW(0, WC_LISTVIEWW, nullptr,
        WS_CHILD | WS_VISIBLE | LVS_ICON | LVS_AUTOARRANGE |
        LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        0, 0, 1, 1, g_state.window, nullptr, instance, nullptr);
    if (g_state.iconView == nullptr) {
        DestroyWindow(g_state.window);
        g_state.window = nullptr;
        return false;
    }
    const int iconWidth = std::max(24, GetSystemMetrics(SM_CXICON));
    const int iconHeight = std::max(24, GetSystemMetrics(SM_CYICON));
    g_state.iconImages = ImageList_Create(iconWidth, iconHeight,
        ILC_COLOR32 | ILC_MASK, 16, 16);
    if (g_state.iconImages == nullptr) {
        DestroyWindow(g_state.window);
        g_state.window = nullptr;
        g_state.iconView = nullptr;
        return false;
    }
    ListView_SetImageList(g_state.iconView, g_state.iconImages, LVSIL_NORMAL);
    ListView_SetBkColor(g_state.iconView, CLR_NONE);
    ListView_SetTextBkColor(g_state.iconView, CLR_NONE);
    ListView_SetTextColor(g_state.iconView, RGB(255, 255, 255));
    ListView_SetExtendedListViewStyle(g_state.iconView,
        LVS_EX_DOUBLEBUFFER | LVS_EX_LABELTIP |
        LVS_EX_TRANSPARENTBKGND | LVS_EX_TRANSPARENTSHADOWTEXT);
    ListView_SetIconSpacing(g_state.iconView, iconWidth + 44, iconHeight + 58);

    // Do not decode an image during controller startup. WIC loading runs on
    // this dedicated thread after the required icon list has been created.
    g_state.initSucceeded = true;
    return true;
}

void placeAndShowWallpaper(HWND zOrderAnchor) noexcept
{
    HWND hwnd = g_state.window;
    if (hwnd == nullptr || !IsWindow(hwnd)) {
        if (!createWallpaperWindow(GetModuleHandleW(nullptr))) return;
        hwnd = g_state.window;
        populateDesktopIcons();
    }
    if (hwnd == nullptr) return;
    if (g_state.bitmap == nullptr) loadCurrentWallpaper();

    // When the 8.1 shell has created an empty desktop list, keep this as a
    // top-level popup owned by Progman. Do not call SetParent across Explorer's
    // process boundary: Microsoft documents a cross-process DPI-awareness reset
    // for SetParent. An owned popup stays above the desktop owner without
    // becoming a child, changing the shell, or creating a taskbar. Its contents
    // are sourced only from the real user/common Desktop folders.
    HWND progman = FindWindowW(L"Progman", L"Program Manager");
    RECT client = {};
    POINT origin = {};
    if (progman != nullptr && GetClientRect(progman, &client) &&
        ClientToScreen(progman, &origin) && client.right > 0 &&
        client.bottom > 0) {
        SetWindowLongPtrW(hwnd, GWLP_HWNDPARENT,
                          reinterpret_cast<LONG_PTR>(progman));
        if (GetWindow(hwnd, GW_OWNER) == progman) {
            // Insert the desktop surface immediately behind the supplied
            // foreground app so icons don't paint across controller windows.
            if (!zOrderAnchor || zOrderAnchor == hwnd || zOrderAnchor == progman)
                zOrderAnchor = HWND_TOP;
            if (!SetWindowPos(hwnd, zOrderAnchor, origin.x, origin.y,
                    client.right, client.bottom,
                    SWP_NOACTIVATE | SWP_SHOWWINDOW)) return;
            if (g_state.iconView != nullptr) {
                SetWindowPos(g_state.iconView, nullptr, 0, 0,
                    client.right, client.bottom,
                    SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
                ListView_Arrange(g_state.iconView, LVA_DEFAULT);
                InvalidateRect(g_state.iconView, nullptr, TRUE);
                UpdateWindow(g_state.iconView);
            }
            g_state.visible = true;
            InvalidateRect(hwnd, nullptr, FALSE);
            UpdateWindow(hwnd);
            return;
        }
    }

    // No desktop host is available (for example, the shell process exited).
    // Retain the existing non-activating, bottom-of-Z-order recovery surface.
    SetWindowLongPtrW(hwnd, GWLP_HWNDPARENT, 0);
    const int x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    const int y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    const int width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const int height = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (width <= 0 || height <= 0) return;

    if (!SetWindowPos(hwnd, HWND_BOTTOM, x, y, width, height,
            SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_FRAMECHANGED)) return;
    if (g_state.iconView != nullptr) {
        SetWindowPos(g_state.iconView, nullptr, 0, 0, width, height,
            SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        ListView_Arrange(g_state.iconView, LVA_DEFAULT);
        InvalidateRect(g_state.iconView, nullptr, TRUE);
        UpdateWindow(g_state.iconView);
    }
    g_state.visible = true;
    InvalidateRect(hwnd, nullptr, FALSE);
    UpdateWindow(hwnd);
}

} // namespace

DesktopFallback::~DesktopFallback()
{
    stop();
}

bool DesktopFallback::start(std::wstring& error)
{
    if (thread_ != nullptr) return true;
    stopping_.store(false);
    initSucceeded_ = false;
    readyEvent_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (readyEvent_ == nullptr) {
        error = L"CreateEventW for desktop fallback failed: " +
                std::to_wstring(GetLastError());
        return false;
    }
    thread_ = CreateThread(nullptr, 0, &DesktopFallback::threadEntry,
        this, 0, nullptr);
    if (thread_ == nullptr) {
        error = L"CreateThread for desktop fallback failed: " +
                std::to_wstring(GetLastError());
        CloseHandle(readyEvent_);
        readyEvent_ = nullptr;
        return false;
    }
    const DWORD wait = WaitForSingleObject(readyEvent_, 5000);
    if (wait != WAIT_OBJECT_0 || !initSucceeded_) {
        error = wait == WAIT_OBJECT_0
            ? L"Desktop fallback window initialization failed"
            : L"Timed out starting the desktop fallback window";
        stop();
        return false;
    }
    return true;
}

void DesktopFallback::show(HWND zOrderAnchor) noexcept
{
    const DWORD tid = threadId_.load();
    if (tid != 0) PostThreadMessageW(tid, kShowFallback,
        reinterpret_cast<WPARAM>(zOrderAnchor), 0);
}

void DesktopFallback::hide() noexcept
{
    const DWORD tid = threadId_.load();
    if (tid != 0) PostThreadMessageW(tid, kHideFallback, 0, 0);
}

void DesktopFallback::stop() noexcept
{
    stopping_.store(true);
    const DWORD tid = threadId_.load();
    if (tid != 0) PostThreadMessageW(tid, kStopFallback, 0, 0);
    if (thread_ != nullptr) {
        // The worker owns HWNDs and references this object; join it before the
        // object can be destroyed instead of leaving a detached UI thread.
        WaitForSingleObject(thread_, INFINITE);
        CloseHandle(thread_);
        thread_ = nullptr;
    }
    if (readyEvent_ != nullptr) {
        CloseHandle(readyEvent_);
        readyEvent_ = nullptr;
    }
    threadId_.store(0);
}

DWORD WINAPI DesktopFallback::threadEntry(void* context) noexcept
{
    return static_cast<DesktopFallback*>(context)->run();
}

DWORD DesktopFallback::run() noexcept
{
    const DWORD tid = GetCurrentThreadId();
    MSG message = {};
    // Create the thread message queue before publishing the id so stop() can
    // reliably post its shutdown command.
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    threadId_.store(tid);

    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(com)) {
        initSucceeded_ = false;
        SetEvent(readyEvent_);
        threadId_.store(0);
        return 1;
    }

    const bool windowCreated = createWallpaperWindow(GetModuleHandleW(nullptr));
    initSucceeded_ = windowCreated && g_state.initSucceeded;
    SetEvent(readyEvent_);
    if (!windowCreated) {
        CoUninitialize();
        threadId_.store(0);
        return 1;
    }

    // Image decoding and shell-folder enumeration are deliberately outside the
    // controller UI thread. If wallpaper decoding fails, WM_PAINT uses the
    // system desktop color; desktop file shortcuts/items still get populated.
    loadCurrentWallpaper();
    populateDesktopIcons();

    bool quit = stopping_.load();
    while (!quit) {
        const DWORD result = MsgWaitForMultipleObjects(0, nullptr, FALSE,
            INFINITE, QS_ALLINPUT);
        if (result == WAIT_FAILED) break;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT || message.message == kStopFallback) {
                quit = true;
                break;
            }
            if (message.message == kShowFallback) {
                // Re-enumerate on every recovery activation: the user may have
                // added/removed shortcuts while the native desktop view was
                // empty, and a controller that stayed resident would otherwise
                // keep presenting its startup snapshot.
                populateDesktopIcons();
                placeAndShowWallpaper(reinterpret_cast<HWND>(message.wParam));
                continue;
            }
            if (message.message == kHideFallback) {
                if (g_state.window != nullptr) ShowWindow(g_state.window, SW_HIDE);
                g_state.visible = false;
                continue;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }

    if (g_state.window != nullptr) DestroyWindow(g_state.window);
    g_state.window = nullptr;
    g_state.iconView = nullptr;
    g_state.icons.clear();
    if (g_state.iconImages != nullptr) {
        ImageList_Destroy(g_state.iconImages);
        g_state.iconImages = nullptr;
    }
    releaseBitmap();
    UnregisterClassW(kWindowClass, GetModuleHandleW(nullptr));
    CoUninitialize();
    threadId_.store(0);
    return 0;
}

} // namespace wrp81
