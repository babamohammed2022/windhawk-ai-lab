# Windhawk AI Testbench Report — `win81-taskbar-recreation` (`v1.4.0`)

- **Status:** ✅ `PASS (3 assertions, 0 crashes)`
- **Timestamp (UTC):** `2026-12-12T14:26:10.181604Z`
- **OS & Screen:** `Microsoft Windows [Version 10.0.20348.5870]` (`1024x768`)
- **Mod Source:** `mods/active_mod.wh.cpp`
- **Screenshots Captured:** `01-before-mod.png`, `02-mod-active.png`, `taskbar-after-start.png`, `taskbar-after-60s.png`, `99-after-unload.png`

## Assertions
```json
[
  {
    "step": 0,
    "name": "recreated-taskbar-visible-after-start",
    "expect": "present",
    "classes": null,
    "family": "recreated_taskbar",
    "visibility": "visible",
    "found": [
      "WH_Taskbar81_GDILab"
    ],
    "ok": true,
    "skipped": false
  },
  {
    "step": 4,
    "name": "recreated-taskbar-visible-after-hover",
    "expect": "present",
    "classes": null,
    "family": "recreated_taskbar",
    "visibility": "visible",
    "found": [
      "WH_Taskbar81_GDILab"
    ],
    "ok": true,
    "skipped": false
  },
  {
    "step": 7,
    "name": "recreated-taskbar-visible-after-60s",
    "expect": "present",
    "classes": null,
    "family": "recreated_taskbar",
    "visibility": "visible",
    "found": [
      "WH_Taskbar81_GDILab"
    ],
    "ok": true,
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
      4280,
      1000
    ],
    "cmd": [
      "explorer.exe",
      "\"C:\\Windows\\explorer.exe\" -tool-mod \"local@win81-taskbar-recreation\""
    ]
  },
  {
    "stage": "after-warmup",
    "pids": [
      4280,
      1000
    ],
    "cmd": [
      "explorer.exe",
      "\"C:\\Windows\\explorer.exe\" -tool-mod \"local@win81-taskbar-recreation\""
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
  "target_pid": 1000,
  "tool_mod_pids": [
    1000
  ],
  "windhawk_dll": [
    "C:\\Program Files\\Windhawk\\Engine\\2.0.0\\64\\windhawk.dll"
  ],
  "mod_dll_loaded": true
}
```

## Mod Windows After the Scenario
```json
[
  {
    "class": "WH_Taskbar81NativeControlOverlay",
    "pid": 1000,
    "visible": false,
    "rect": [
      907,
      728,
      971,
      768
    ]
  },
  {
    "class": "WH_Taskbar81_GDILab",
    "pid": 1000,
    "visible": true,
    "rect": [
      0,
      728,
      1024,
      768
    ]
  }
]
```

## Taskbar Windows (`Shell_TrayWnd`) Telemetry
- **Before mod:** `[{"hwnd": "0x40068", "class": "Shell_TrayWnd", "pid": 4324, "visible": true, "rect": [0, 728, 1024, 768], "size": [1024, 40]}]`
- **While mod active:** `[{"hwnd": "0x40170", "class": "Shell_TrayWnd", "pid": 1000, "visible": false, "rect": [0, 728, 1024, 768], "size": [1024, 40]}, {"hwnd": "0x700d2", "class": "Shell_TrayWnd", "pid": 4280, "visible": false, "rect": [0, 728, 1024, 768], "size": [1024, 40]}]`
- **After mod unload:** `[{"hwnd": "0x700d2", "class": "Shell_TrayWnd", "pid": 4280, "visible": true, "rect": [0, 728, 1024, 768], "size": [1024, 40]}]`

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
[DBGCAPTURE] self-pid=7564 session=2
[DBGCAPTURE] self-test done


===== after unload =====
[DBGCAPTURE] Listening for OutputDebugString / Wh_Log...
[DBGCAPTURE] self-pid=7564 session=2
[DBGCAPTURE] self-test done

```

## `Wh_Log` / `OutputDebugString` Tail (last 120 lines)
```text
[DBGCAPTURE] Listening for OutputDebugString / Wh_Log...
[DBGCAPTURE] self-pid=7564 session=2
[DBGCAPTURE] self-test done
```
