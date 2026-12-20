# Third-party notices

## Windows 8.1 Start button from Taskbar Recreation

- **Upstream project:** Windows 7/8/8.1 Taskbar Recreation (Windhawk)
- **Author/maintainer:** babamohammed2022
- **Source:** <https://github.com/ramensoftware/windhawk-mods/blob/main/mods/win81-taskbar-recreation.wh.cpp>
- **License declared by upstream:** GPL-3.0-or-later
- **Ported material:** the three-frame Windows 8.1 Start PNG sprite (`kStartPngBase64`, 50 x 41 pixels per frame) and the Win8.1 Start-button drawing behavior: hover tint/fade, animated gleam, hover/pressed sprite compositing, sprite alignment and edge cleanup.
- **Local representation:** the sprite bytes are kept as the existing PNG resource `src/win81_start_sprite.png` (unchanged from upstream) and linked through `src/wrp81_start_sprite.rc`; they are not duplicated as a second large Base64 literal. The rendering adaptation is in `src/dllmain.cpp`.

This Explorer81 source distribution is licensed under GPL-3.0-or-later (see `LICENSE`). Windows system files and other third-party binaries retain their separate terms; they are not covered by the project source license.
