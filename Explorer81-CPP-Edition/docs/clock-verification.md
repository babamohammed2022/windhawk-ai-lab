# Tray clock visibility fix — AI Lab Explorer81 copy

## Diagnosis

The isolated copy created a visible `TrayClockWClass` at roughly 70 by 38 pixels, but
its host-provided theme path left the clock region white and blank on the Windows
Server test hosts. The clock HWND existed; the content was not visibly painted.

The source already contains a paint fallback that draws localized time and date into
the existing clock HWND. It was compiled out because `WRP81_FORCE_PAINT_TRAY` was
not enabled in the copy's `Makefile`.

## Change

The isolated copy's Makefile now enables:

- `WRP81_FORCE_PAINT_TRAY` — reflows existing tray children and paints time/date
  onto the existing `TrayClockWClass` window.
- `WRP81_FORCE_PAINT_TRAY_NO_EMPTY_GLYPHS` — avoids drawing fake, non-interactive
  system tray glyphs in empty notification toolbars.

The checked-in DLL is the matching prebuilt candidate, SHA-256
`4573058a97d4b19caff91840d79bbdb64240594e3c4c059a2eb6ac7937790d7f`.

## Windows verification

Run: [50673719437](https://github.com/babamohammed2022/windhawk-ai-lab/actions/runs/50673719437)

Both isolated-copy force legs completed with `result=READY`:

| Host | Clock pixel verdict | Non-dominant pixels in clock HWND | Tray icon click |
|---|---|---:|---|
| Windows Server 2022 | PASS | 426 | PASS |
| Windows Server 2025 | PASS | 426 | PASS |

The test obtains the `TrayClockWClass` rectangle from the running shell, captures the
screen after minimizing the controller, and verifies that the clock crop contains
visible glyph pixels. It also requires the notification probe icon to render and
send its click callback. The clock uses `GetTimeFormatW` and `GetDateFormatW` with
the current user locale.

No Windows 8.1 runtime verification is claimed; this validation is on Windows Server
2022 and 2025.
