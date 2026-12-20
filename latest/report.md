# Windhawk AI Testbench Report — `win81-taskbar-recreation` (`v1.4.0`)

- **Status:** ❌ `1 ASSERTION(S) FAILED`
- **Timestamp (UTC):** `2026-12-20T18:42:54.744829Z`
- **OS & Screen:** `Microsoft Windows [Version 10.0.26100.34034]` (`1024x768`)
- **Mod Source:** `mods/active_mod.wh.cpp`
- **Screenshots Captured:** `01-before-mod.png`, `02-mod-active.png`, `01-taskbar-win81.png`, `02-language-indicator-hover.png`, `language-flyout-not-open.png`, `03-win81-language-flyout.png`, `04-taskbar-after-flyout.png`, `99-after-unload.png`

## Assertions
```json
[
  {
    "step": 6,
    "name": "win81-language-flyout-visible",
    "expect": "present",
    "classes": [
      "WH_Taskbar81LanguageFlyout"
    ],
    "family": null,
    "visibility": "visible",
    "found": [],
    "ok": false,
    "skipped": false
  }
]
```

## explorer.exe Processes Across the Run
```json
[
  {
    "stage": "before-warmup",
    "pids": [
      7456,
      3568,
      6604
    ],
    "cmd": [
      "explorer.exe",
      "\"C:\\Windows\\explorer.exe\" -tool-mod \"local@win81-taskbar-recreation\"",
      "\"C:\\Windows\\explorer.exe\" -tool-mod \"win81-taskbar-recreation\""
    ]
  },
  {
    "stage": "after-warmup",
    "pids": [
      7456,
      3568,
      6604
    ],
    "cmd": [
      "explorer.exe",
      "\"C:\\Windows\\explorer.exe\" -tool-mod \"local@win81-taskbar-recreation\"",
      "\"C:\\Windows\\explorer.exe\" -tool-mod \"win81-taskbar-recreation\""
    ]
  }
]
```

## Every Window Whose Class Starts with the Mod's Prefixes
```json
[]
```

## Is the Mod Inside Explorer? (injection, not behaviour)
```json
{
  "target_pid": 3568,
  "tool_mod_pids": [
    3568,
    6604
  ],
  "windhawk_dll": [
    "C:\\Windhawk\\Engine\\2.0.0\\64\\windhawk.dll"
  ],
  "mod_dll_loaded": true
}
```

## Mod Windows After the Scenario
```json
[]
```

## Taskbar Windows (`Shell_TrayWnd`) Telemetry
- **Before mod:** `[{"hwnd": "0x20086", "class": "Shell_TrayWnd", "pid": 5396, "visible": true, "rect": [0, 720, 1024, 768], "size": [1024, 48]}]`
- **While mod active:** `[{"hwnd": "0x400fe", "class": "Shell_TrayWnd", "pid": 3568, "visible": false, "rect": [0, 728, 1024, 768], "size": [1024, 40]}, {"hwnd": "0x20114", "class": "Shell_TrayWnd", "pid": 6604, "visible": false, "rect": [0, 728, 1024, 768], "size": [1024, 40]}, {"hwnd": "0x901d0", "class": "Shell_TrayWnd", "pid": 7456, "visible": false, "rect": [0, 720, 1024, 768], "size": [1024, 48]}]`
- **After mod unload:** `[{"hwnd": "0x901d0", "class": "Shell_TrayWnd", "pid": 7456, "visible": true, "rect": [0, 720, 1024, 768], "size": [1024, 48]}]`

## Compiler Warnings
```text
(0 warnings)
```

## Windows Application Crash Check (Event IDs 1000/1001/1002)
```text
No application crashes or hangs detected during the session.
```

## Engine Log Summary
```json
{
  "mod_loaded": false,
  "hooks_applied": false,
  "symbols_found": false,
  "errors": [],
  "characters": 122
}
```

## Engine Log (raw)
```text
[DBGCAPTURE] Listening for OutputDebugString / Wh_Log...
[DBGCAPTURE] self-pid=1884 session=2
[DBGCAPTURE] self-test done


===== after unload =====
[DBGCAPTURE] Listening for OutputDebugString / Wh_Log...
[DBGCAPTURE] self-pid=1884 session=2
[DBGCAPTURE] self-test done

```

## `Wh_Log` / `OutputDebugString` Tail (last 120 lines)
```text
[DBGCAPTURE] Listening for OutputDebugString / Wh_Log...
[DBGCAPTURE] self-pid=1884 session=2
[DBGCAPTURE] self-test done
```
