# Explorer8.1 Controller (Alpha 3, Non-Final)

Minimal single-screen Win32 C++20 controller for preparing the pinned
Explorer8.1 experimental shell payload (Alpha 2 artifacts) and switching the
**current signed-in session** between the experimental private `explorer.exe`
and native Windows Explorer.

> **Experimental Alpha 2 shell, controller Alpha 3 (non-final).** The UI banner
> and switch confirmation state this explicitly. The shell is unverified on the
> user's Windows build; taskbar buttons, notification icons, and desktop icon
> rendering may remain incomplete or the shell may crash. The controller now
> has a separate wallpaper fallback and an error/recovery prompt for partial
> initialization or child exit. The fallback does not synthesize missing app
> buttons or notification-area icons.

## Scope guarantees

- Per-session only. The controller never modifies `%WINDIR%`, `HKLM`, or
  `Winlogon\Shell`.
- Never runs `taskkill /IM explorer.exe`. It resolves the current shell with
  `GetShellWindow` -> `GetWindowThreadProcessId` -> `QueryFullProcessImageNameW`,
  requests graceful exit, waits up to `2500 ms`, and only then stops that
  verified PID after re-checking its image path.
- If the current shell image is not exactly the native path or the private
  cached experimental path, the switch aborts without stopping or launching
  anything.
- Launches the private cached `explorer.exe` and waits up to `10000 ms` for it
  to own the shell. On failure it stops only the launched PID if the PID is
  still alive with the expected image, then relaunches native Explorer.
- The controller window stays open while experimental Explorer is active, and
  **Restore Native Explorer** remains enabled.

## Alpha 3 recovery and telemetry

- **Restore Native Explorer is a recovery path, not a switch validator.** If
  `GetShellWindow()` is NULL, the shell owner is dead, or a foreign process owns
  the shell, restore logs the observed pre-owner state, does not stop that
  unverified process, and launches `C:\Windows\explorer.exe`. It logs the
  post-owner PID/image on both confirmed and failed ownership waits.
- **Child-lifetime watcher.** A `WinProcessWatcher` opens an `hProcess` handle
  (`SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION`) for the launched
  experimental PID. A background `ShellMonitor` waits on that handle and logs
  `SHELL_CHILD_EXIT pid=... exit_code=... elapsed_ms=... shell_owner=...`
  instead of dropping the PID when SwitchShell returns.
- **Delayed readiness check.** Seven seconds after launch, the monitor probes
  the Start button, tray clock, desktop icon view and its actual list-item
  count, taskbar visibility and non-zero window bounds. The list count is read
  with a bounded `SendMessageTimeoutW`; an existing but empty `FolderView` is
  reported as `SHELL_DESKTOP_EMPTY`, not `SHELL_READY`. The wrapper first asks
  the native shell to refresh the real Desktop folders. If the view remains
  empty, the controller shows a desktop-only recovery layer with real
  files/shortcuts from the user and common Desktop folders; it does not create
  a taskbar or synthetic icons. If native Explorer later populates its view,
  the fallback layer is hidden.
  Incomplete initialization logs `SHELL_PARTIAL_INIT` and triggers the
  independent wallpaper fallback plus a user-facing recovery prompt. On child
  exit, the controller reports the exit code and offers
  Restore Native Explorer; the fallback remains visible unless native Explorer
  is confirmed or the user restores it. `taskbar_windows` remains diagnostic:
  zero buttons do not prove that no taskbar windows exist.
- **Desktop fallback.** A controller-owned, separate UI thread loads the
  selected desktop image through WIC and paints an independent background
  window. It also enumerates items/shortcuts from the user and public Desktop
  folders into a click-through desktop icon view; double-click opens the item.
  It is shown when the experimental shell has an empty desktop list, on partial
  initialization, or on experimental-process exit. For an empty list it is
  an owned top-level popup positioned over the existing `Progman` client area;
  it avoids cross-process `SetParent` and displays only real user/common Desktop
  files and shortcuts. It never creates a second taskbar.
  On process exit it can be recreated as an independent recovery surface. It is
  hidden when native Explorer is confirmed as shell owner or after successful
  native restore. If the image is unavailable, it paints the system desktop
  color. The icon list does not enumerate every virtual shell namespace item.
  This is best-effort continuity, not a replacement shell.
- **Experimental-shell status indicators (initial fallback).** While the
  experimental Explorer is active, a controller-owned message window registers
  network, volume, and (when a battery is detected) battery notification icons
  with unique private GUIDs via `Shell_NotifyIconW`. It reads live network-link,
  default audio-endpoint, and power status; it removes its registrations after
  native Explorer is restored. The 8.1 network, volume, and battery artwork is
  downloaded lazily from Microsoft's symbol server, checked against pinned
  SHA-256 digests, and mapped strictly as PE resources (`LOAD_LIBRARY_AS_DATAFILE`;
  no code from these three DLLs is executed). If download/resource extraction
  fails, small local glyphs are used. Volume clicks launch the system
  `%WINDIR%\\System32\\SndVol.exe -f <packed-screen-point>` with the tray
  click/keyboard anchor, matching the Windhawk mod's launch method; plain
  `sndvol.exe` is only a fallback if that launch fails. Network and battery
  clicks currently open Network Connections and Power Options respectively.
  This is not yet the original
  Windows battery/network flyout; the version-specific battery flyout remains
  a separate, unverified follow-up.
- **Controller crash logger.** `crash_logger.cpp` pre-opens the log handle at
  startup, pins the module with `GetModuleHandleExW`, installs a vectored
  exception handler and unhandled exception filter, and writes a fixed-buffer
  ASCII record with `WriteFile` + `FlushFileBuffers` from the crash path. No
  dynamic allocation or STL is used in the exception handlers.
- The single canonical prepare-completion log line is emitted by
  `CacheInstaller::prepare` (`Prepare complete: ...`); the duplicate
  `Prepare complete; ...` line was removed from `main.cpp`.

## Prepare files / cache verification

The manifest format is one artifact per line:

```text
<exact-byte-size> <sha256> <https-url> <relative-path>
```

`manifest.txt` pins the current Alpha 3 test payload to commit
`e6eefd9be3e7e87fe1565b97842541090ec61f5e` in the release repository. The
Explorer binary is still the experimental Alpha 2 shell; `wrp81.dll` is the
current statically linked Alpha 3 wrapper build:

| Path | Bytes | SHA-256 |
| --- | ---: | --- |
| `explorer.exe` | 2503168 | `28423a41704a1e27a7bf12cbc8df14c250c4f306f8d0e869c0b1d2760999a030` |
| `explorer.exe.local` | 0 | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` |
| `wrp81.dll` | 1263319 | `cc67289fb77581608f83f47356c6119e70e7f320ce889ab89a642d89092a1722` |
| `settingsyncpolicy.dll` | 38888 | `03c6d5d5161349edd07c033f96c34d8137eed28d468b1327da4f84781e176f1b` |
| `en-US/explorer.exe.mui` | 18944 | `c9134b7bd3fe2e207d941bee83981f6a7328cc66a8266fe80d017adbe1e898ae` |
| `en-US/shell32.dll.mui` | 417280 | `442f5b6ab511f1326f40825ace9c1ce535b487d36515e03630b1999e0baa1e33` |

Prepare behavior:

- Disabled while another action is running.
- HTTPS only (`WinHTTP`, `WINHTTP_FLAG_SECURE`, normal certificate validation,
  redirects disabled).
- Downloads stream to a unique `*.wrp81-tmp-*.part` file beside the cache
  target and hash while writing.
- Rejects data that exceeds the pinned byte count and verifies exact byte size
  plus SHA-256 before the atomic `MoveFileExW(..., MOVEFILE_REPLACE_EXISTING |
  MOVEFILE_WRITE_THROUGH)` into the private cache.
- Partial/failed/mismatched downloads are deleted; an existing cache target is
  not touched when a new download fails verification.
- **Use Experimental Explorer** stays disabled until cache verification passes
  and re-verifies the cache immediately before switching.

Default paths:

- Manifest: `manifest.txt` beside `explorer81_controller.exe`
- Cache: `%LocalAppData%\Explorer8.1\cache`
- Log: `%LocalAppData%\Explorer8.1\controller.log`

Override for testing with `--manifest <file> --cache <dir> --log <file>`.

## Build (locked toolchain: w64devkit g++ + GNU Make via CMake)

Zero third-party dependencies. Links only Windows SDK libraries:
`winhttp`, `advapi32`, `user32`, `shell32`, `comctl32`, `gdi32`, `ole32`,
`windowscodecs`.

From the repository root in PowerShell:

```powershell
$env:Path = 'C:\Users\Ryzen\Desktop\w64devkit\bin;' + $env:Path
cmake -S controller -B controller/build -G "MinGW Makefiles" `
  -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_CXX_COMPILER=g++ `
  -DCMAKE_MAKE_PROGRAM=mingw32-make
cmake --build controller/build -j 4
```

Outputs:

- `controller/build/explorer81_controller.exe`
- `controller/build/manifest.txt`
- `controller/build/explorer81_core_tests.exe`

MSVC is intentionally rejected by `CMakeLists.txt` per project rules.

## Run

Keep `explorer81_controller.exe` and `manifest.txt` in the same folder:

```powershell
.\controller\build\explorer81_controller.exe
```

Optional overrides:

```powershell
.\controller\build\explorer81_controller.exe `
  --manifest .\controller\manifest.txt `
  --cache "$env:TEMP\wrp81_controller_smoke\cache" `
  --log "$env:TEMP\wrp81_controller_smoke\controller.log"
```

## Automated tests

```powershell
$env:Path = 'C:\Users\Ryzen\Desktop\w64devkit\bin;' + $env:Path
ctest --test-dir controller/build --output-on-failure
# or directly:
.\controller\build\explorer81_core_tests.exe
```

The core test binary uses injected fake transport and fake shell-system seams;
it does not switch the live shell or require network access.

## Verification checklist

1. **Wallpaper fallback and visible shell-error recovery**
   - Build on Windows with the locked w64devkit toolchain, then launch the
     controller and choose Use Experimental Explorer.
   - In a disposable test session, confirm the fallback window is initially
     hidden, then simulate a partial-init status or experimental child exit.
     Expected: wallpaper/system-color layer appears behind other windows and a
     readable dialog offers Restore Native Explorer. Selecting Yes must use the
     existing per-session restore path; selecting No must leave the session
     untouched. After confirmed native ownership, the fallback hides.
   - Change the wallpaper and display configuration while fallback is visible;
     verify repaint and virtual-screen bounds. Test with an unavailable image
     path to confirm desktop-color fallback instead of an empty/transparent
     window. Place one file/shortcut in each Desktop folder and verify both
     icons and double-click activation. Also check whether partial-init fallback
     icons overlap the native Explorer desktop view.

2. **Alpha 3 recovery, monitor and crash logger**
   - Automated: `Restore with NULL shell window launches native Explorer`,
     `Restore from foreign shell does not abort and launches native Explorer`,
     `Restore with dead shell owner launches native without aborting`,
     `ShellMonitor logs SHELL_PARTIAL_INIT readiness failure`,
     `ShellMonitor logs child exit after launch instead of forgetting PID`, and
     `VEH writes crash record with fixed buffer, module, offset and params`.
   - Quick duplicate-log checklist: search `controller/src` for
     `Prepare complete`; only `cache_installer.cpp` should match. The UI worker
     must set its status/result message without emitting a second completion
     log line.
   - Manual check on Windows 10: after switching, close/kill the experimental
     shell in a test session and confirm `SHELL_CHILD_EXIT` appears; confirm a
     delayed `SHELL_READY` or `SHELL_PARTIAL_INIT` line appears about 7 seconds
     after launch; click Restore after a NULL/dead shell state and confirm
     `Restore pre-owner` and `Restore post-owner`/launched native PID lines are
     logged without the old `ABORT: current shell is unknown/unverified`.

2. **Bad SHA-256 rollback**
   - Automated: `prepare rejects bad SHA-256 with explicit mismatch`,
     `bad SHA-256 leaves existing cache target untouched (atomic rollback)`,
     `bad SHA-256 deletes partial temp file`, and
     `cache verification remains failed after bad SHA-256`.
   - Manual check: prepare a test manifest whose served body has the wrong
     digest for a target that already exists in the test cache; expect error
     `SHA-256 mismatch`, old target bytes unchanged, no `*.part` file left, and
     Use Experimental still disabled.
3. **Aborted download cleanup**
   - Automated: `aborted download reports transport failure`,
     `aborted download never installs target`, and
     `aborted download deletes partial temp file`.
   - Manual check: interrupt a test download; expect failure logged, no target
     installed, and no `*.wrp81-tmp-*.part` file under the test cache.
4. **SwitchShell fallback to native Explorer**
   - Automated: `SwitchShell failure falls back to native Explorer`,
     `fallback path waits full 2500 ms before stopping verified current shell`,
     `fallback stops verified current PID then verified launched experiment PID`,
     `fallback relaunches native explorer.exe after experimental timeout`, and
     `fallback still restores native when launched PID no longer matches`.
   - Manual check on Windows 10: click **Use Experimental Explorer**, confirm
     the warning, and verify that success establishes the private shell and
     keeps the controller open; a forced ownership timeout/launch failure logs
     the failure and relaunches `C:\Windows\explorer.exe`. Never claim the real
     8.1 shell works unless a real 8.1 `explorer.exe` has been observed running
     as the shell.
