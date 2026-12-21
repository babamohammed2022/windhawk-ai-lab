#include "system_tray_icons.h"
#include "sha256.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <shellapi.h>
#include <iphlpapi.h>
#include <mmdeviceapi.h>
#include <winhttp.h>
#include <endpointvolume.h>
#include <objbase.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwctype>
#include <filesystem>
#include <iterator>
#include <memory>
#include <new>
#include <string>
#include <system_error>
#include <vector>

namespace wrp81 {
namespace {

constexpr wchar_t kWindowClass[] = L"Wrp81SystemTrayIndicators";
constexpr UINT kTrayCallback = WM_APP + 0x481;
constexpr UINT_PTR kRefreshTimer = 0x81810001;
constexpr UINT kIconNetwork = 1;
constexpr UINT kIconVolume = 2;
constexpr UINT kIconBattery = 3;

const GUID kGuidNetwork = {0x6c7336f0, 0x8a60, 0x4f2a,
    {0x9e, 0x51, 0x2e, 0x7a, 0x3c, 0x81, 0xa0, 0x11}};
const GUID kGuidVolume = {0x6c7336f0, 0x8a60, 0x4f2a,
    {0x9e, 0x51, 0x2e, 0x7a, 0x3c, 0x81, 0xa0, 0x12}};
const GUID kGuidBattery = {0x6c7336f0, 0x8a60, 0x4f2a,
    {0x9e, 0x51, 0x2e, 0x7a, 0x3c, 0x81, 0xa0, 0x13}};
const CLSID kClsidMmDeviceEnumerator = {0xbcde0395, 0xe52f, 0x467c,
    {0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e}};
const IID kIidMmDeviceEnumerator = {0xa95664d2, 0x9614, 0x4f35,
    {0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6}};
const IID kIidAudioEndpointVolume = {0x5cdf2c82, 0x841e, 0x4546,
    {0x97, 0x22, 0x0c, 0xf7, 0x40, 0x78, 0x22, 0x9a}};

struct Indicator {
    UINT id;
    const GUID* guid;
    HICON icon = nullptr;
    bool registered = false;
    std::wstring tip;
};

struct State {
    HWND window = nullptr;
    std::array<Indicator, 3> indicators = {{
        {kIconNetwork, &kGuidNetwork, nullptr, false, {}},
        {kIconVolume, &kGuidVolume, nullptr, false, {}},
        {kIconBattery, &kGuidBattery, nullptr, false, {}}}};
    bool network = false;
    bool networkWireless = false;
    bool networkAvailable = false;
    bool muted = false;
    bool volumeAvailable = false;
    bool batteryPresent = false;
    bool charging = false;
    unsigned batteryPercent = 0;
    float volume = 0.0f;
    UINT taskbarCreated = 0;
    HMODULE networkResources = nullptr;
    HMODULE volumeResources = nullptr;
    HMODULE batteryResources = nullptr;
    HICON networkOffline = nullptr;
    HICON networkEthernet = nullptr;
    HICON networkWifi = nullptr;
    std::array<HICON, 6> volumeIcons{};
    bool resourcesAttempted = false;
    ULONGLONG nextResourceRetry = 0;
};

struct LegacyAsset {
    const wchar_t* name;
    const wchar_t* symbolPath;
    const wchar_t* sha256;
    DWORD size;
};

// These pinned Windows 8.1 binaries are opened as PE resources only. Their
// executable sections are never mapped or called by the tray indicator.
constexpr LegacyAsset kLegacyAssets[] = {
    {L"pnidui.dll", L"/download/symbols/pnidui.dll/5450390D9D000/pnidui.dll",
     L"67cfd88515dff73e5772e9cf805e74d62e851107cd7660eb83df405377282279", 628224},
    {L"SndVolSSO.dll", L"/download/symbols/SndVolSSO.dll/5450366040000/SndVolSSO.dll",
     L"db09e74013eac1b8aca84ac95653ede33c6aa93287fa71da9769ebaaf6e95d58", 234496},
    {L"batmeter.dll", L"/download/symbols/batmeter.dll/545054931F3000/batmeter.dll",
     L"f32f18d44f9a6511c73ca1a9a4a6edad38aff23a15fd4c75d9aaaaf31526a506", 2022912}};

std::wstring resourceCacheDirectory()
{
    wchar_t localAppData[32768]{};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData,
                                      static_cast<DWORD>(std::size(localAppData)));
    if (!n || n >= std::size(localAppData)) return {};
    return std::wstring(localAppData) + L"\\Explorer81Alpha2\\TrayAssets";
}

bool verifyAsset(const std::wstring& path, const LegacyAsset& asset)
{
    const auto checked = verifyFileExact(path, asset.size, asset.sha256);
    return checked.status == FileVerifyStatus::Ok;
}

bool downloadAsset(const std::wstring& path, const LegacyAsset& asset)
{
    HINTERNET session = WinHttpOpen(L"Explorer81-Controller-Tray/1.0",
        WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) return false;
    WinHttpSetTimeouts(session, 4000, 5000, 5000, 8000);
    std::wstring host = L"msdl.microsoft.com";
    std::wstring object = asset.symbolPath;
    std::vector<std::uint8_t> bytes;
    bytes.reserve(asset.size);
    bool complete = false;
    for (int redirects = 0; redirects <= 3 && !complete; ++redirects) {
        HINTERNET connection = WinHttpConnect(session, host.c_str(),
            INTERNET_DEFAULT_HTTPS_PORT, 0);
        if (!connection) break;
        HINTERNET request = WinHttpOpenRequest(connection, L"GET", object.c_str(),
            nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
            WINHTTP_FLAG_SECURE);
        if (!request) {
            WinHttpCloseHandle(connection);
            break;
        }
        DWORD disableRedirects = WINHTTP_DISABLE_REDIRECTS;
        WinHttpSetOption(request, WINHTTP_OPTION_DISABLE_FEATURE,
                         &disableRedirects, sizeof(disableRedirects));
        DWORD status = 0, statusBytes = sizeof(status);
        bool received = WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS,
            0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
            WinHttpReceiveResponse(request, nullptr) &&
            WinHttpQueryHeaders(request,
                WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                WINHTTP_HEADER_NAME_BY_INDEX, &status, &statusBytes,
                WINHTTP_NO_HEADER_INDEX);
        if (!received) {
            WinHttpCloseHandle(request);
            WinHttpCloseHandle(connection);
            break;
        }
        if (status == 301 || status == 302 || status == 303 ||
            status == 307 || status == 308) {
            DWORD needed = 0;
            WinHttpQueryHeaders(request, WINHTTP_QUERY_LOCATION,
                WINHTTP_HEADER_NAME_BY_INDEX, nullptr, &needed,
                WINHTTP_NO_HEADER_INDEX);
            std::vector<wchar_t> location(needed / sizeof(wchar_t) + 1, wchar_t{});
            bool gotLocation = needed && needed < 32768 * sizeof(wchar_t) &&
                WinHttpQueryHeaders(request, WINHTTP_QUERY_LOCATION,
                    WINHTTP_HEADER_NAME_BY_INDEX, location.data(), &needed,
                    WINHTTP_NO_HEADER_INDEX);
            WinHttpCloseHandle(request);
            WinHttpCloseHandle(connection);
            if (!gotLocation) break;
            URL_COMPONENTS parts{};
            parts.dwStructSize = sizeof(parts);
            parts.dwHostNameLength = static_cast<DWORD>(-1);
            parts.dwUrlPathLength = static_cast<DWORD>(-1);
            parts.dwExtraInfoLength = static_cast<DWORD>(-1);
            parts.dwUserNameLength = static_cast<DWORD>(-1);
            parts.dwPasswordLength = static_cast<DWORD>(-1);
            if (!WinHttpCrackUrl(location.data(), 0, 0, &parts) ||
                parts.nScheme != INTERNET_SCHEME_HTTPS ||
                parts.nPort != INTERNET_DEFAULT_HTTPS_PORT ||
                parts.dwUserNameLength || parts.dwPasswordLength ||
                !parts.dwHostNameLength || !parts.dwUrlPathLength) break;
            std::wstring next(parts.lpszHostName, parts.dwHostNameLength);
            std::transform(next.begin(), next.end(), next.begin(),
                [](wchar_t ch) { return static_cast<wchar_t>(towlower(ch)); });
            const std::wstring blobSuffix = L".blob.core.windows.net";
            if (next != L"msdl.microsoft.com" &&
                !(next.size() > blobSuffix.size() &&
                  next.compare(next.size() - blobSuffix.size(), blobSuffix.size(),
                               blobSuffix) == 0)) break;
            host = std::move(next);
            object.assign(parts.lpszUrlPath, parts.dwUrlPathLength);
            if (parts.dwExtraInfoLength)
                object.append(parts.lpszExtraInfo, parts.dwExtraInfoLength);
            if (object.empty() || object[0] != L'/' ||
                object.find(L'#') != std::wstring::npos) break;
            continue;
        }
        if (status == 200) {
            while (bytes.size() <= asset.size) {
                std::uint8_t chunk[16384];
                DWORD read = 0;
                if (!WinHttpReadData(request, chunk, sizeof(chunk), &read)) break;
                if (!read) {
                    complete = true;
                    break;
                }
                if (bytes.size() + read > asset.size) break;
                bytes.insert(bytes.end(), chunk, chunk + read);
            }
        }
        WinHttpCloseHandle(request);
        WinHttpCloseHandle(connection);
        break;
    }
    WinHttpCloseHandle(session);
    if (!complete || bytes.size() != asset.size) return false;
    std::wstring digest, hashError;
    if (!sha256BytesHex(bytes.data(), bytes.size(), digest, hashError) ||
        !constantTimeHexEqual(digest, asset.sha256)) return false;

    const size_t slash = path.find_last_of(L"\\/");
    if (slash == std::wstring::npos) return false;
    std::error_code directoryError;
    std::filesystem::create_directories(
        std::filesystem::path(path.substr(0, slash)), directoryError);
    if (directoryError) return false;
    const std::wstring temporary = path + L".download.tmp";
    HANDLE file = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr,
        CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    bool ok = WriteFile(file, bytes.data(), static_cast<DWORD>(bytes.size()),
                        &written, nullptr) && written == bytes.size() &&
              FlushFileBuffers(file);
    CloseHandle(file);
    if (!ok || !verifyAsset(temporary, asset) ||
        !MoveFileExW(temporary.c_str(), path.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(temporary.c_str());
        return false;
    }
    return verifyAsset(path, asset);
}

void loadLegacyAssets(State& state)
{
    const ULONGLONG now = GetTickCount64();
    if (state.resourcesAttempted && now < state.nextResourceRetry) return;
    state.resourcesAttempted = true;
    state.nextResourceRetry = now + 60000;
    const std::wstring directory = resourceCacheDirectory();
    if (directory.empty()) return;
    HMODULE* modules[] = {&state.networkResources, &state.volumeResources,
                          &state.batteryResources};
    for (size_t i = 0; i < std::size(kLegacyAssets); ++i) {
        const LegacyAsset& asset = kLegacyAssets[i];
        const std::wstring path = directory + L"\\" + asset.name;
        if (!verifyAsset(path, asset) && !downloadAsset(path, asset)) continue;
        if (!*modules[i])
            *modules[i] = LoadLibraryExW(path.c_str(), nullptr,
                LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    }
    const int iconSize = std::max(16, GetSystemMetrics(SM_CXSMICON));
    auto icon = [iconSize](HMODULE module, int resource) -> HICON {
        if (!module) return nullptr;
        return static_cast<HICON>(LoadImageW(module, MAKEINTRESOURCEW(resource),
            IMAGE_ICON, iconSize, iconSize, LR_DEFAULTCOLOR));
    };
    if (!state.networkOffline) state.networkOffline = icon(state.networkResources, 3020);
    if (!state.networkWifi) state.networkWifi = icon(state.networkResources, 3024);
    if (!state.networkEthernet) state.networkEthernet = icon(state.networkResources, 3048);
    for (int i = 0; i < static_cast<int>(state.volumeIcons.size()); ++i)
        if (!state.volumeIcons[static_cast<size_t>(i)])
            state.volumeIcons[static_cast<size_t>(i)] =
                icon(state.volumeResources, 120 + i);
}

HICON legacyBatteryIcon(const State& state) noexcept
{
    if (!state.batteryResources || !state.batteryPresent) return nullptr;
    const int size = std::max(16, GetSystemMetrics(SM_CXSMICON));
    const int frame = state.charging
        ? 33 + (static_cast<int>(state.batteryPercent) * 9 + 50) / 100
        : (static_cast<int>(state.batteryPercent) * 8 + 50) / 100;
    const int resource = size <= 16 ? 353 : size <= 20 ? 354 :
                         size <= 24 ? 355 : 356;
    const int cell = size <= 16 ? 16 : size <= 20 ? 20 :
                     size <= 24 ? 24 : 32;
    HRSRC found = FindResourceW(state.batteryResources,
        MAKEINTRESOURCEW(resource), RT_BITMAP);
    DWORD bytes = found ? SizeofResource(state.batteryResources, found) : 0;
    HGLOBAL loaded = found ? LoadResource(state.batteryResources, found) : nullptr;
    const auto* raw = loaded ? static_cast<const std::uint8_t*>(LockResource(loaded)) : nullptr;
    if (!raw || bytes < sizeof(BITMAPINFOHEADER) || frame < 0 || frame >= 43)
        return nullptr;
    BITMAPINFOHEADER header{};
    std::memcpy(&header, raw, sizeof(header));
    const size_t rowBytes = static_cast<size_t>(cell) * 43 * 4;
    if (header.biSize != sizeof(header) || header.biWidth != cell * 43 ||
        std::abs(header.biHeight) != cell || header.biPlanes != 1 ||
        header.biBitCount != 32 || header.biCompression != BI_RGB ||
        bytes < sizeof(header) + rowBytes * cell) return nullptr;

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = cell;
    info.bmiHeader.biHeight = -cell;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* pixels = nullptr;
    HDC screen = GetDC(nullptr);
    if (!screen) return nullptr;
    HBITMAP color = CreateDIBSection(screen, &info, DIB_RGB_COLORS,
                                      &pixels, nullptr, 0);
    ReleaseDC(nullptr, screen);
    if (!color || !pixels) {
        if (color) DeleteObject(color);
        return nullptr;
    }
    auto* output = static_cast<std::uint8_t*>(pixels);
    for (int y = 0; y < cell; ++y) {
        const int sourceY = header.biHeight > 0 ? cell - 1 - y : y;
        const auto* source = raw + sizeof(header) +
            static_cast<size_t>(sourceY) * rowBytes +
            static_cast<size_t>(frame) * cell * 4;
        std::memcpy(output + static_cast<size_t>(y) * cell * 4,
                    source, static_cast<size_t>(cell) * 4);
    }
    HBITMAP mask = CreateBitmap(cell, cell, 1, 1, nullptr);
    if (!mask) {
        DeleteObject(color);
        return nullptr;
    }
    ICONINFO iconInfo{};
    iconInfo.fIcon = TRUE;
    iconInfo.hbmColor = color;
    iconInfo.hbmMask = mask;
    HICON icon = CreateIconIndirect(&iconInfo);
    DeleteObject(mask);
    DeleteObject(color);
    return icon;
}

HICON makeIcon(UINT id, const State& state) noexcept
{
    if (id == kIconBattery) {
        HICON legacy = legacyBatteryIcon(state);
        if (legacy) return legacy;
    }
    HICON source = nullptr;
    if (id == kIconNetwork)
        source = !state.network ? state.networkOffline :
            (state.networkWireless && state.networkWifi ? state.networkWifi :
             state.networkEthernet ? state.networkEthernet : state.networkWifi);
    else if (id == kIconVolume) {
        const size_t frame = state.muted ? 0 : state.volume <= 0.01f ? 1 :
            state.volume <= 0.33f ? 2 : state.volume <= 0.66f ? 3 : 4;
        source = state.volumeIcons[frame];
    }
    if (source) return CopyIcon(source);
    constexpr int side = 32;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = side;
    info.bmiHeader.biHeight = -side;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* pixels = nullptr;
    HDC screen = GetDC(nullptr);
    if (!screen) return nullptr;
    HBITMAP color = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &pixels, nullptr, 0);
    ReleaseDC(nullptr, screen);
    if (!color || !pixels) {
        if (color) DeleteObject(color);
        return nullptr;
    }
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) {
        DeleteObject(color);
        return nullptr;
    }
    HGDIOBJ old = SelectObject(dc, color);
    RECT canvas{0, 0, side, side};
    HBRUSH clear = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(dc, &canvas, clear);
    DeleteObject(clear);
    SetBkMode(dc, TRANSPARENT);
    const int scale = GetSystemMetrics(SM_CXSMICON) >= 24 ? 2 : 1;
    const int ox = scale == 2 ? 0 : 8;
    const int oy = scale == 2 ? 0 : 8;
    HPEN pen = CreatePen(PS_SOLID, scale == 2 ? 2 : 1, RGB(245, 245, 245));
    HGDIOBJ oldPen = SelectObject(dc, pen);
    HBRUSH white = CreateSolidBrush(RGB(245, 245, 245));
    HGDIOBJ oldBrush = SelectObject(dc, white);
    if (id == kIconNetwork) {
        // Windows 8-era network glyph: signal bars, grounded on one baseline.
        for (int i = 0; i < 4; ++i) {
            const int height = (i + 1) * 3 * scale;
            RECT bar{ox + (4 + i * 5) * scale, oy + 24 * scale - height,
                     ox + (7 + i * 5) * scale, oy + 24 * scale};
            if (!state.network && i > 0) break;
            FillRect(dc, &bar, white);
        }
        if (!state.network) {
            MoveToEx(dc, ox + 5 * scale, oy + 5 * scale, nullptr);
            LineTo(dc, ox + 25 * scale, oy + 25 * scale);
        }
    } else if (id == kIconVolume) {
        POINT speaker[] = {{ox + 4*scale, oy + 12*scale}, {ox + 10*scale, oy + 12*scale},
            {ox + 17*scale, oy + 6*scale}, {ox + 17*scale, oy + 26*scale},
            {ox + 10*scale, oy + 20*scale}, {ox + 4*scale, oy + 20*scale}};
        Polygon(dc, speaker, 6);
        if (!state.muted && state.volume > 0.005f) {
            Arc(dc, ox + 12*scale, oy + 8*scale, ox + 25*scale, oy + 24*scale,
                ox + 19*scale, oy + 8*scale, ox + 19*scale, oy + 24*scale);
            if (state.volume > 0.4f)
                Arc(dc, ox + 13*scale, oy + 4*scale, ox + 31*scale, oy + 28*scale,
                    ox + 22*scale, oy + 4*scale, ox + 22*scale, oy + 28*scale);
        } else {
            MoveToEx(dc, ox + 21*scale, oy + 13*scale, nullptr);
            LineTo(dc, ox + 28*scale, oy + 20*scale);
            MoveToEx(dc, ox + 28*scale, oy + 13*scale, nullptr);
            LineTo(dc, ox + 21*scale, oy + 20*scale);
        }
    } else {
        RECT body{ox + 4*scale, oy + 7*scale, ox + 26*scale, oy + 25*scale};
        HGDIOBJ hollow = SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
        Rectangle(dc, body.left, body.top, body.right, body.bottom);
        SelectObject(dc, oldBrush);
        RECT cap{ox + 11*scale, oy + 4*scale, ox + 19*scale, oy + 7*scale};
        FillRect(dc, &cap, white);
        const int pct = state.batteryPresent ? static_cast<int>(state.batteryPercent) : 0;
        const int fillWidth = (18 * pct) / 100;
        if (fillWidth > 0) {
            RECT fill{ox + 6*scale, oy + 9*scale,
                ox + (6 + fillWidth) * scale, oy + 23*scale};
            FillRect(dc, &fill, white);
        }
        SelectObject(dc, hollow);
        if (!state.batteryPresent) {
            MoveToEx(dc, ox + 5*scale, oy + 5*scale, nullptr);
            LineTo(dc, ox + 25*scale, oy + 25*scale);
        } else if (state.charging) {
            POINT bolt[] = {{ox + 17*scale, oy + 9*scale}, {ox + 12*scale, oy + 17*scale},
                {ox + 16*scale, oy + 17*scale}, {ox + 13*scale, oy + 23*scale},
                {ox + 21*scale, oy + 14*scale}, {ox + 17*scale, oy + 14*scale}};
            SelectObject(dc, white);
            Polygon(dc, bolt, 6);
        }
    }
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(white);
    DeleteObject(pen);
    SelectObject(dc, old);
    DeleteDC(dc);

    auto* bgra = static_cast<std::uint8_t*>(pixels);
    for (int i = 0; i < side * side; ++i) {
        const bool drawn = bgra[i * 4] || bgra[i * 4 + 1] || bgra[i * 4 + 2];
        bgra[i * 4 + 3] = drawn ? 255 : 0;
    }
    HBITMAP mask = CreateBitmap(side, side, 1, 1, nullptr);
    if (!mask) {
        DeleteObject(color);
        return nullptr;
    }
    ICONINFO iconInfo{};
    iconInfo.fIcon = TRUE;
    iconInfo.hbmColor = color;
    iconInfo.hbmMask = mask;
    HICON icon = CreateIconIndirect(&iconInfo);
    DeleteObject(mask);
    DeleteObject(color);
    return icon;
}

std::wstring networkTip(const State& state)
{
    if (!state.networkAvailable) return L"Network status unavailable";
    return state.network ? L"Network connected" : L"Network disconnected";
}

bool queryNetwork(bool& available, bool& wireless)
{
    available = false;
    wireless = false;
    ULONG bytes = 16 * 1024;
    std::vector<std::uint8_t> buffer(bytes);
    auto* adapters = reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer.data());
    ULONG result = GetAdaptersAddresses(AF_UNSPEC,
        GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER,
        nullptr, adapters, &bytes);
    if (result == ERROR_BUFFER_OVERFLOW) {
        buffer.resize(bytes);
        adapters = reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer.data());
        result = GetAdaptersAddresses(AF_UNSPEC,
            GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER,
            nullptr, adapters, &bytes);
    }
    if (result != NO_ERROR) return false;
    available = true;
    for (auto* adapter = adapters; adapter; adapter = adapter->Next) {
        if (adapter->OperStatus == IfOperStatusUp &&
            adapter->IfType != IF_TYPE_SOFTWARE_LOOPBACK &&
            adapter->IfType != IF_TYPE_TUNNEL) {
            wireless = adapter->IfType == IF_TYPE_IEEE80211;
            return true;
        }
    }
    return false;
}

bool queryVolume(float& volume, bool& muted)
{
    IMMDeviceEnumerator* enumerator = nullptr;
    HRESULT hr = CoCreateInstance(kClsidMmDeviceEnumerator, nullptr,
        CLSCTX_INPROC_SERVER, kIidMmDeviceEnumerator,
        reinterpret_cast<void**>(&enumerator));
    if (FAILED(hr) || !enumerator) return false;
    IMMDevice* device = nullptr;
    hr = enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &device);
    enumerator->Release();
    if (FAILED(hr) || !device) return false;
    IAudioEndpointVolume* endpoint = nullptr;
    hr = device->Activate(kIidAudioEndpointVolume, CLSCTX_INPROC_SERVER,
        nullptr, reinterpret_cast<void**>(&endpoint));
    device->Release();
    if (FAILED(hr) || !endpoint) return false;
    float scalar = 0;
    BOOL isMuted = FALSE;
    hr = endpoint->GetMasterVolumeLevelScalar(&scalar);
    if (SUCCEEDED(hr)) hr = endpoint->GetMute(&isMuted);
    endpoint->Release();
    if (FAILED(hr)) return false;
    volume = std::clamp(scalar, 0.0f, 1.0f);
    muted = isMuted != FALSE;
    return true;
}

std::wstring volumeTip(float volume, bool muted, bool available)
{
    if (!available) return L"Volume status unavailable";
    if (muted) return L"Volume muted";
    return L"Volume " + std::to_wstring(static_cast<unsigned>(volume * 100.0f + 0.5f)) + L"%";
}

std::wstring batteryTip(const State& state)
{
    if (!state.batteryPresent) return L"No battery detected";
    return std::wstring(state.charging ? L"Charging - " : L"Battery - ") +
        std::to_wstring(state.batteryPercent) + L"%";
}

void deleteIndicator(State& state, Indicator& indicator) noexcept
{
    if (indicator.registered) {
        NOTIFYICONDATAW data{};
        data.cbSize = sizeof(data);
        data.hWnd = state.window;
        data.uID = indicator.id;
        data.uFlags = NIF_GUID;
        data.guidItem = *indicator.guid;
        Shell_NotifyIconW(NIM_DELETE, &data);
        indicator.registered = false;
    }
    if (indicator.icon) {
        DestroyIcon(indicator.icon);
        indicator.icon = nullptr;
    }
}

void publish(State& state, Indicator& indicator, const std::wstring& tip)
{
    HICON fresh = makeIcon(indicator.id, state);
    if (!fresh) return;
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = state.window;
    data.uID = indicator.id;
    data.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_GUID | NIF_SHOWTIP;
    data.uCallbackMessage = kTrayCallback;
    data.guidItem = *indicator.guid;
    data.hIcon = fresh;
    const size_t tipChars = std::min(tip.size(), std::size(data.szTip) - 1);
    std::copy_n(tip.data(), tipChars, data.szTip);
    data.szTip[tipChars] = wchar_t{};
    BOOL ok = FALSE;
    if (indicator.registered) {
        ok = Shell_NotifyIconW(NIM_MODIFY, &data);
        if (!ok) {
            Shell_NotifyIconW(NIM_DELETE, &data);
            ok = Shell_NotifyIconW(NIM_ADD, &data);
        }
    } else {
        // Remove a stale entry left by a prior controller crash, by our private GUID only.
        NOTIFYICONDATAW stale{};
        stale.cbSize = sizeof(stale);
        stale.hWnd = state.window;
        stale.uID = indicator.id;
        stale.uFlags = NIF_GUID;
        stale.guidItem = *indicator.guid;
        Shell_NotifyIconW(NIM_DELETE, &stale);
        ok = Shell_NotifyIconW(NIM_ADD, &data);
    }
    if (ok) {
        indicator.registered = true;
        HICON old = indicator.icon;
        indicator.icon = fresh;
        indicator.tip = tip;
        if (old) DestroyIcon(old);
        NOTIFYICONDATAW version{};
        version.cbSize = sizeof(version);
        version.hWnd = state.window;
        version.uID = indicator.id;
        version.uFlags = NIF_GUID;
        version.guidItem = *indicator.guid;
        version.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &version);
    } else {
        DestroyIcon(fresh);
    }
}

void refresh(State& state)
{
    loadLegacyAssets(state);
    state.network = queryNetwork(state.networkAvailable, state.networkWireless);
    float volume = state.volume;
    bool muted = state.muted;
    state.volumeAvailable = queryVolume(volume, muted);
    if (state.volumeAvailable) {
        state.volume = volume;
        state.muted = muted;
    }
    SYSTEM_POWER_STATUS power{};
    const bool powerRead = GetSystemPowerStatus(&power) != FALSE;
    state.batteryPresent = powerRead && power.BatteryFlag != 128 && power.BatteryFlag != 255;
    if (state.batteryPresent) {
        state.batteryPercent = power.BatteryLifePercent <= 100 ? power.BatteryLifePercent : 0;
        state.charging = power.ACLineStatus == 1 || (power.BatteryFlag & 8) != 0;
    }
    // Keep the three familiar status glyphs present even on machines where a
    // sensor/endpoint is unavailable; the tooltip communicates that condition.
    // In particular, desktop/VM Windows installs commonly have no battery.
    publish(state, state.indicators[0], networkTip(state));
    publish(state, state.indicators[1],
            volumeTip(state.volume, state.muted, state.volumeAvailable));
    publish(state, state.indicators[2], batteryTip(state));
}

void launchCommand(const wchar_t* file, const wchar_t* args = nullptr)
{
    SHELLEXECUTEINFOW exec{};
    exec.cbSize = sizeof(exec);
    exec.fMask = SEE_MASK_FLAG_NO_UI;
    exec.lpVerb = L"open";
    exec.lpFile = file;
    exec.lpParameters = args;
    exec.nShow = SW_SHOWNORMAL;
    ShellExecuteExW(&exec);
}

DWORD WINAPI launchSndvolThread(void* context)
{
    std::unique_ptr<POINT> point(static_cast<POINT*>(context));
    wchar_t systemDirectory[MAX_PATH]{};
    const UINT length = GetSystemDirectoryW(systemDirectory,
        static_cast<UINT>(std::size(systemDirectory)));
    if (!length || length >= std::size(systemDirectory)) return 0;

    const DWORD packed = static_cast<DWORD>(MAKELONG(point->x, point->y));
    std::wstring command = L"\"" + std::wstring(systemDirectory) +
        L"\\SndVol.exe\" -f " +
        std::to_wstring(static_cast<unsigned long>(packed));
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION process{};
    if (CreateProcessW(nullptr, command.data(), nullptr, nullptr, FALSE, 0,
                       nullptr, nullptr, &startup, &process)) {
        CloseHandle(process.hProcess);
        CloseHandle(process.hThread);
    } else {
        // Keep a graceful fallback for Windows images where SndVol.exe is not
        // present at the expected system path or rejects the legacy -f switch.
        launchCommand(L"sndvol.exe");
    }
    return 0;
}

bool launchSndvolAt(POINT anchor)
{
    static DWORD lastLaunchTick = 0;
    const DWORD now = GetTickCount();
    if (now - lastLaunchTick < 400) return true;
    lastLaunchTick = now;

    if (anchor.x < -32768 || anchor.x > 32767 ||
        anchor.y < -32768 || anchor.y > 32767) return false;
    auto* point = new (std::nothrow) POINT(anchor);
    if (!point) return false;
    HANDLE thread = CreateThread(nullptr, 0, launchSndvolThread, point, 0, nullptr);
    if (!thread) {
        delete point;
        return false;
    }
    CloseHandle(thread);
    return true;
}

POINT trayIconCenter(const State& state, const Indicator& indicator,
                     POINT fallback) noexcept
{
    NOTIFYICONIDENTIFIER identifier{};
    identifier.cbSize = sizeof(identifier);
    identifier.hWnd = state.window;
    identifier.uID = indicator.id;
    identifier.guidItem = *indicator.guid;
    RECT rect{};
    if (SUCCEEDED(Shell_NotifyIconGetRect(&identifier, &rect)) &&
        rect.right > rect.left && rect.bottom > rect.top) {
        fallback.x = rect.left + (rect.right - rect.left) / 2;
        fallback.y = rect.top + (rect.bottom - rect.top) / 2;
    }
    return fallback;
}

LRESULT CALLBACK windowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    auto* state = reinterpret_cast<State*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        state = static_cast<State*>(create->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
        state->window = hwnd;
    }
    if (!state) return DefWindowProcW(hwnd, message, wParam, lParam);
    if (state->taskbarCreated && message == state->taskbarCreated) {
        for (auto& item : state->indicators) item.registered = false;
        refresh(*state);
        return 0;
    }
    switch (message) {
    case WM_CREATE:
        SetTimer(hwnd, kRefreshTimer, 2500, nullptr);
        return 0;
    case WM_TIMER:
        if (wParam == kRefreshTimer) refresh(*state);
        return 0;
    case kTrayCallback: {
        // NOTIFYICON_VERSION_4 packs the icon id and notification code into
        // wParam; lParam carries signed screen coordinates. The legacy layout
        // (id in wParam, event in lParam) silently anchors SndVol at nonsense.
        const UINT id = LOWORD(wParam);
        const UINT event = HIWORD(wParam);
        if (event == WM_LBUTTONUP || event == NIN_SELECT || event == NIN_KEYSELECT) {
            POINT point{};
            const POINTS packed = MAKEPOINTS(lParam);
            point.x = packed.x;
            point.y = packed.y;
            if (event == NIN_KEYSELECT || (point.x == -1 && point.y == -1)) {
                const size_t slot = id == kIconNetwork ? 0 :
                    id == kIconVolume ? 1 : id == kIconBattery ? 2 : 3;
                if (slot < state->indicators.size())
                    point = trayIconCenter(*state, state->indicators[slot], point);
            }
            if (point.x == -1 && point.y == -1) GetCursorPos(&point);
            if (id == kIconNetwork) launchCommand(L"ncpa.cpl");
            else if (id == kIconVolume && !launchSndvolAt(point))
                launchCommand(L"sndvol.exe");
            else if (id == kIconBattery) launchCommand(L"powercfg.cpl");
        }
        return 0;
    }
    case WM_DESTROY:
        KillTimer(hwnd, kRefreshTimer);
        for (auto& item : state->indicators) deleteIndicator(*state, item);
        for (HICON icon : state->volumeIcons)
            if (icon) DestroyIcon(icon);
        if (state->networkOffline) DestroyIcon(state->networkOffline);
        if (state->networkEthernet) DestroyIcon(state->networkEthernet);
        if (state->networkWifi) DestroyIcon(state->networkWifi);
        if (state->networkResources) FreeLibrary(state->networkResources);
        if (state->volumeResources) FreeLibrary(state->volumeResources);
        if (state->batteryResources) FreeLibrary(state->batteryResources);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

} // namespace

SystemTrayIcons::~SystemTrayIcons()
{
    stop();
}

bool SystemTrayIcons::start(std::wstring& error)
{
    if (thread_) return true;
    stopping_.store(false);
    initSucceeded_ = false;
    readyEvent_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!readyEvent_) {
        error = L"CreateEvent for system tray indicators failed";
        return false;
    }
    thread_ = CreateThread(nullptr, 0, &SystemTrayIcons::threadEntry, this, 0, nullptr);
    if (!thread_) {
        CloseHandle(readyEvent_);
        readyEvent_ = nullptr;
        error = L"Could not create system tray indicator thread";
        return false;
    }
    const DWORD wait = WaitForSingleObject(readyEvent_, 10000);
    if (wait != WAIT_OBJECT_0 || !initSucceeded_) {
        error = L"System tray indicator window failed to initialize";
        stop();
        return false;
    }
    return true;
}

void SystemTrayIcons::stop() noexcept
{
    stopping_.store(true);
    const DWORD tid = threadId_.load();
    if (tid) PostThreadMessageW(tid, WM_QUIT, 0, 0);
    if (thread_) {
        // The worker owns its hidden HWND and cached HICONs; do not release
        // this object until its cleanup path has removed registrations.
        WaitForSingleObject(thread_, INFINITE);
        CloseHandle(thread_);
        thread_ = nullptr;
    }
    if (readyEvent_) {
        CloseHandle(readyEvent_);
        readyEvent_ = nullptr;
    }
    threadId_.store(0);
}

DWORD WINAPI SystemTrayIcons::threadEntry(void* context) noexcept
{
    return static_cast<SystemTrayIcons*>(context)->run();
}

DWORD SystemTrayIcons::run() noexcept
{
    threadId_.store(GetCurrentThreadId());
    State state;
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    WNDCLASSEXW cls{};
    cls.cbSize = sizeof(cls);
    cls.lpfnWndProc = windowProc;
    cls.hInstance = GetModuleHandleW(nullptr);
    cls.lpszClassName = kWindowClass;
    if (RegisterClassExW(&cls) || GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
        state.taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
        HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            kWindowClass, L"", WS_POPUP, 0, 0, 1, 1,
            nullptr, nullptr, cls.hInstance, &state);
        if (hwnd) {
            initSucceeded_ = true;
            SetEvent(readyEvent_);
            PostMessageW(hwnd, WM_TIMER, kRefreshTimer, 0);
            MSG msg{};
            while (!stopping_.load()) {
                const BOOL got = GetMessageW(&msg, nullptr, 0, 0);
                if (got <= 0) break;
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if (IsWindow(hwnd)) DestroyWindow(hwnd);
            UnregisterClassW(kWindowClass, cls.hInstance);
        }
    }
    if (FAILED(com) == FALSE) CoUninitialize();
    if (readyEvent_) SetEvent(readyEvent_);
    threadId_.store(0);
    return 0;
}

} // namespace wrp81
