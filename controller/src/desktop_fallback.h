#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <atomic>
#include <string>

namespace wrp81 {

// Explorer-independent wallpaper host. The host runs on its own UI thread in
// the controller process, so it remains alive if the experimental shell exits.
// It stays hidden unless the controller reports an empty desktop icon view,
// partial initialization, or experimental shell exit.
class DesktopFallback {
public:
    DesktopFallback() = default;
    ~DesktopFallback();

    DesktopFallback(const DesktopFallback&) = delete;
    DesktopFallback& operator=(const DesktopFallback&) = delete;

    bool start(std::wstring& error);
    void show(HWND zOrderAnchor = nullptr) noexcept;
    void hide() noexcept;
    void stop() noexcept;

private:
    static DWORD WINAPI threadEntry(void* context) noexcept;
    DWORD run() noexcept;

    std::atomic<DWORD> threadId_{0};
    std::atomic<bool> stopping_{false};
    HANDLE thread_ = nullptr;
    HANDLE readyEvent_ = nullptr;
    bool initSucceeded_ = false;
};

} // namespace wrp81
