# Fallback desktop and tray research (Alpha 3)

Status: source implementation and equivalent MinGW build completed; no real Windows-session verification. The controller builds cleanly with `-Werror`; `wrp81.dll` builds with MinGW (pre-existing non-fatal warnings). The core test executable builds, and its Wine run passes the bulk of checks but fails the crash-probe assertion because Wine debugger/exception behavior differs; see the delivered BUILD-STATUS.txt. The PE patcher also ran under Wine and patched a copied Alpha 3 payload successfully. No system shell settings were changed.

## Findings from the Windows 8.1 decompilation

Source inspected: `/home/user/uploads/explorer.exe (2).c`.

- `CTray::_StartDesktopAndTaskbar` (`0x140034FA0`) posts message `0x45C` to `v_hwndDesktop` with `wParam=3`, then calls `CTray::StartTaskbar`.
- `CTray::_StartWallpaperEarly` (`0x14004FEB0`) can post the same message with `wParam=1`.
- `CTaskBand` handles message `0x45C` by invoking `_HandleStuckTrayChanged`. This is taskbar-position/stuck-state coordination, not a self-contained desktop or taskbar constructor.
- `CTray::StartTaskbar` (`0x140034FE8`) is a continuation for an already-created tray/taskbar object: it initializes pin integration, band-site behavior, shell change notifications, drag/drop, mode notifications and recovery enumeration. It does not create the taskbar window or populate the task list by itself.
- `CTray::GetDockedRect` (`0x140013F1C`) selects one of the tray's precomputed rectangles and optionally applies the hidden rectangle. `_GetSaveStateAndInitRects` (`0x14004E0D4`) loads `StuckRects2`/`StuckRects`, derives dock edge/size, and computes rectangles. These details can guide a later placement implementation, but are not sufficient to recreate taskbar behavior or tray icons.

Implication: do not synthesize `StartTaskbar` calls or message `0x45C` as a workaround for missing window creation. First isolate the observed shell-init failure and establish whether the taskbar window is created, registered, and owned by the experimental process.

## Windhawk source and license

The `Visible Wallpaper without explorer.exe` source is at:

`https://github.com/RandomGuy5747/windhawk-mods/blob/main/mods/visible-wallpaper-without-explorer-exe.wh.cpp`

The mod file has no explicit `@license` line. The repository identifies itself as the official Windhawk mod collection and states that submitted mods without a license declaration are MIT-licensed; this repository policy is documented at `https://github.com/RandomGuy5747/windhawk-mods`. Therefore, adaptation may proceed under that MIT default, with author attribution and an MIT notice for the adapted material. Preserve third-party notices for any material embedded in the mod separately.

The source's current behavior is not a drop-in fallback: it tracks shell availability and hides its independent wallpaper window when the shell desktop appears. An adaptation must explicitly define ownership/readiness, avoid covering desktop icons or the native taskbar after recovery, and remain outside the shell process so it can survive an Explorer crash. A thread created inside Explorer cannot provide crash-surviving fallback.

## Existing Taskbar Recreation attribution

The existing project already incorporates the Windows 8.1 Start-button sprite/drawing behavior (and attributed language-flyout portions) from babamohammed2022's `Windows 7/8/8.1 Taskbar Recreation`, whose source explicitly declares `GPL-3.0-or-later`:

`https://github.com/babamohammed2022/windhawk-mods/blob/patch-95/mods/win81-taskbar-recreation.wh.cpp`

See `THIRD_PARTY_NOTICES.md`, `src/start_button_taskbar_recreation.h`, `src/language_flyout.cpp`, and `src/WIN81_START_SPRITE_NOTICE.txt`. That project is a separate taskbar-recreation reference, not evidence that the real Windows 8.1 tray can be rebuilt from the Start-button implementation.

## Current source changes and verification

1. `controller/src/desktop_fallback.cpp/.h` adds a controller-owned wallpaper window on a dedicated UI thread. The thread is outside Explorer, decodes the current wallpaper through WIC, paints a system-color background if the image cannot be loaded, and adds an interactive icon view for files/shortcuts in the user and common Desktop folders. Double-click opens an item. It is shown on `SHELL_PARTIAL_INIT` and experimental child exit; the controller presents an error prompt with a direct Restore Native Explorer choice. It remains beneath a recovered experimental shell and is hidden when the controller confirms native Explorer ownership or a successful native restore. Virtual shell items (for example, special namespace objects) are not enumerated, and overlap with the native icon view during partial init needs real-session verification.
2. `controller/src/shell_switch.cpp` now treats a visible HWND with a zero-area rectangle as not visible for readiness purposes; this prevents an empty `Shell_TrayWnd`/clock from reporting ready.
3. `Explorer81-CPP-Edition/src/dllmain.cpp` starts the existing tray monitor at hook installation (not only after theme initialization). If an Explorer-owned `Shell_TrayWnd` exists with invalid/zero dimensions, the worker requests a conservative primary-monitor bottom-edge size and shows that existing HWND. It does not create a substitute taskbar and does not override a valid horizontal or vertical placement.
4. `controller/CMakeLists.txt` and third-party notices were updated for WIC and the MIT-default wallpaper-mod material.

Important limitation: the taskbar repair is conditional on Explorer having created an owned `Shell_TrayWnd`. If that window is absent, or if its task buttons/tray callbacks were never initialized, this patch does not invent them. `taskbar_windows=0` remains evidence that task buttons are not yet verified. The repository-locked w64devkit is absent, so verification used local MinGW 14-posix and Wine, not the official toolchain or a Windows host. The controller passed a strict `-Werror` build; the DLL compiled with two pre-existing warning categories (FARPROC cast and misleading indentation). The core test suite ran under Wine: the displayed checks passed except `crash probe terminates from unhandled access violation`, which Wine itself triggered as a debugger/page-fault diagnostic; do not treat that as a Windows test failure or as a pass. The patcher successfully produced a patched copy of Alpha 3 Explorer under Wine. No patched shell was launched.

## Recovery architecture constraints

- A crash-surviving wallpaper/error UI must be owned by a process other than the experimental Explorer. Keep recovery per-session; do not change `%WINDIR%`, `HKLM`, or `Winlogon\\Shell`.
- The current repository contains the Alpha 3 controller binary but not its controller source. Do not patch/replace the controller binary blindly. Any standalone guardian/helper requires an explicit, testable launch/stop contract and a cleanup path that cannot leave an orphan overlay.
- A failure window should report the process exit code and a concise next action; it must not block or hide the controller's Restore Native Explorer action.
- Taskbar/tray reconstruction should be staged separately from wallpaper fallback: first prove `Shell_TrayWnd` and its child hierarchy are created and remain responsive; then implement one visible component at a time. Do not advertise task buttons or tray icons until tested on the user's normal Windows session.
- Preserve a quick, independently reachable Restore Native Explorer path throughout. The last reported run ended in partial initialization and `0xC000041D`; prior `desktop_icons=1` telemetry did not prove icons were visibly rendered.
