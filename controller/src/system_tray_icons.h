#pragma once

#include <windows.h>
#include <atomic>
#include <string>

namespace wrp81 {

// Session-scoped status indicators for the experimental Explorer taskbar.
// These are ordinary Shell_NotifyIcon entries with private GUIDs; they never
// impersonate or overwrite Windows-reserved notification-icon identities.
class SystemTrayIcons {
public:
    SystemTrayIcons() = default;
    ~SystemTrayIcons();
    SystemTrayIcons(const SystemTrayIcons&) = delete;
    SystemTrayIcons& operator=(const SystemTrayIcons&) = delete;

    bool start(std::wstring& error);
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
