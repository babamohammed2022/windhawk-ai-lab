# Third-party notices

## Independent desktop wallpaper fallback

- **Upstream project:** `Visible Wallpaper without explorer.exe` Windhawk mod
- **Author:** RandomGuy5747
- **Source:** <https://github.com/RandomGuy5747/windhawk-mods/blob/main/mods/visible-wallpaper-without-explorer-exe.wh.cpp>
- **License:** MIT by the official Windhawk mods collection policy for submissions without an explicit `@license` declaration; see <https://github.com/RandomGuy5747/windhawk-mods>.
- **Adapted ideas/code:** independent top-level wallpaper host outside Explorer, WIC-based image decoding, and GDI painting. The local controller starts the host hidden and shows it on partial shell initialization or experimental Explorer exit; it hides it after a confirmed successful native restore.
- **Local implementation:** `controller/src/desktop_fallback.cpp` and `controller/src/desktop_fallback.h`.
- **License text:** `LICENSE-MIT-Visible-Wallpaper.txt`.

## Windows 8.1 Start button from Taskbar Recreation

- **Upstream project:** Windows 7/8/8.1 Taskbar Recreation (Windhawk)
- **Author/maintainer:** babamohammed2022
- **Source:** <https://github.com/babamohammed2022/windhawk-mods/blob/patch-95/mods/win81-taskbar-recreation.wh.cpp>
- **License declared by upstream:** GPL-3.0-or-later
- **Ported material:** the three-frame Windows 8.1 Start PNG sprite (`kStartPngBase64`, 50 x 41 pixels per frame) and the Win8.1 Start-button drawing behavior: hover tint/fade, animated gleam, hover/pressed sprite compositing, sprite alignment and edge cleanup.
- **Local representation:** the exact upstream Base64 literal is in `src/start_button_taskbar_recreation.h`, decoded at runtime with the same six-bit-to-byte approach, then loaded by GDI+ from a memory stream. The rendering adaptation is in `src/dllmain.cpp`.

## Windows 8.1 notification-area artwork references

- **Reference implementation:** Windows 7/8/8.1 Taskbar Recreation (Windhawk), by babamohammed2022, <https://github.com/babamohammed2022/windhawk-mods/blob/patch-80/mods/win81-taskbar-recreation.wh.cpp>.
- **Upstream source license:** GPL-3.0-or-later.
- **Referenced files:** Windows 8.1 `pnidui.dll`, `SndVolSSO.dll`, and `batmeter.dll` resource payloads. The controller downloads them from Microsoft's symbol server only after the experimental shell is enabled, checks exact byte counts and pinned SHA-256 digests, and maps them as data-only resources for their icon artwork. It does not execute these three payloads. The original battery flyout DLL is not yet included in this stage.
- **Microsoft terms:** The binaries are Microsoft system files and remain subject to Microsoft's applicable terms; they are not relicensed by this project.

This Explorer81 source distribution is licensed under GPL-3.0-or-later (see `LICENSE`). Windows system files and other third-party binaries retain their separate terms; they are not covered by the project source license.
