# Windhawk AI Testbench Report — `win7-style-task-manager-restorer` (`v1.0.0`)

- **Status:** ✅ `PASS (3 assertions, 0 crashes)`
- **Timestamp (UTC):** `2026-12-11T15:44:45.455523Z`
- **OS & Screen:** `Microsoft Windows [Version 10.0.26100.33828]` (`1024x768`)
- **Mod Source:** `mods/active_mod.wh.cpp`
- **Screenshots Captured:** `01-before-mod.png`, `02-mod-active.png`, `taskmgr-launchtm.png`, `taskmgr-powershell.png`, `taskmgr-cmd.png`, `99-after-unload.png`

## Assertions
```json
[
  {
    "name": "taskmgr-launchtm",
    "expect": "mod executable running with a visible window",
    "ok": true,
    "skipped": false,
    "processes": [
      {
        "ProcessId": 9292,
        "ParentProcessId": 9304,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\taskmgr.exe"
      }
    ],
    "classic_processes": [
      {
        "ProcessId": 9292,
        "ParentProcessId": 9304,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\taskmgr.exe"
      }
    ],
    "classic_windows": [
      {
        "class": "#32770",
        "pid": 9292,
        "rect": [
          10,
          10,
          422,
          470
        ],
        "title": "Windows Task Manager"
      }
    ],
    "scope": "Windows Server hosted runner; not a Win10 shortcut or UAC test",
    "navigation": {
      "ok": true,
      "pid": 9292,
      "tab_count": 6,
      "steps": [
        {
          "action": "Ctrl+Tab",
          "expected": 1,
          "selected": 1,
          "responsive": true,
          "ok": true
        },
        {
          "action": "Ctrl+Tab",
          "expected": 2,
          "selected": 2,
          "responsive": true,
          "ok": true
        },
        {
          "action": "Ctrl+Tab",
          "expected": 3,
          "selected": 3,
          "responsive": true,
          "ok": true
        },
        {
          "action": "Ctrl+Tab",
          "expected": 4,
          "selected": 4,
          "responsive": true,
          "ok": true
        },
        {
          "action": "Ctrl+Tab",
          "expected": 5,
          "selected": 5,
          "responsive": true,
          "ok": true
        },
        {
          "action": "Ctrl+Tab",
          "expected": 0,
          "selected": 0,
          "responsive": true,
          "ok": true
        },
        {
          "action": "Open/close File",
          "menu_opened": true,
          "menu_closed": true,
          "responsive": true,
          "ok": true
        },
        {
          "action": "Open/close Options",
          "menu_opened": true,
          "menu_closed": true,
          "responsive": true,
          "ok": true
        },
        {
          "action": "Open/close View",
          "menu_opened": true,
          "menu_closed": true,
          "responsive": true,
          "ok": true
        }
      ],
      "scope": "Read-only six-tab and three-menu keyboard smoke test; not full functionality, localization, XP-style, UAC or stress certification"
    },
    "launcher_exit": 0,
    "launcher_stdout": "",
    "launcher_stderr": "",
    "step": 0
  },
  {
    "name": "taskmgr-powershell",
    "expect": "mod executable running with a visible window",
    "ok": true,
    "skipped": false,
    "processes": [
      {
        "ProcessId": 10080,
        "ParentProcessId": 9564,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\taskmgr.exe"
      }
    ],
    "classic_processes": [
      {
        "ProcessId": 10080,
        "ParentProcessId": 9564,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\taskmgr.exe"
      }
    ],
    "classic_windows": [
      {
        "class": "#32770",
        "pid": 10080,
        "rect": [
          10,
          10,
          422,
          470
        ],
        "title": "Windows Task Manager"
      }
    ],
    "scope": "Windows Server hosted runner; not a Win10 shortcut or UAC test",
    "launcher_exit": 0,
    "launcher_stdout": "",
    "launcher_stderr": "",
    "step": 1
  },
  {
    "name": "taskmgr-cmd",
    "expect": "mod executable running with a visible window",
    "ok": true,
    "skipped": false,
    "processes": [
      {
        "ProcessId": 7616,
        "ParentProcessId": 6804,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\taskmgr.exe"
      }
    ],
    "classic_processes": [
      {
        "ProcessId": 7616,
        "ParentProcessId": 6804,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\taskmgr.exe"
      }
    ],
    "classic_windows": [
      {
        "class": "#32770",
        "pid": 7616,
        "rect": [
          10,
          10,
          422,
          470
        ],
        "title": "Windows Task Manager"
      }
    ],
    "scope": "Windows Server hosted runner; not a Win10 shortcut or UAC test",
    "step": 2
  }
]
```

## explorer.exe Processes Across the Run
```json
[
  {
    "stage": "before-warmup",
    "pids": [
      1404
    ],
    "cmd": [
      "explorer.exe"
    ]
  },
  {
    "stage": "after-warmup",
    "pids": [
      1404
    ],
    "cmd": [
      "explorer.exe"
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
  "target_pid": 1404,
  "tool_mod_pids": [],
  "windhawk_dll": [
    "C:\\Program Files\\Windhawk\\Engine\\2.0.0\\64\\windhawk.dll"
  ],
  "mod_dll_loaded": true
}
```

## Mod Windows After the Scenario
```json
[]
```

## Taskbar Windows (`Shell_TrayWnd`) Telemetry
- **Before mod:** `[{"hwnd": "0x600ba", "class": "Shell_TrayWnd", "pid": 5712, "visible": true, "rect": [0, 720, 1024, 768], "size": [1024, 48]}]`
- **While mod active:** `[{"hwnd": "0x2017e", "class": "Shell_TrayWnd", "pid": 1404, "visible": true, "rect": [0, 720, 1024, 768], "size": [1024, 48]}]`
- **After mod unload:** `[{"hwnd": "0x2017e", "class": "Shell_TrayWnd", "pid": 1404, "visible": true, "rect": [0, 720, 1024, 768], "size": [1024, 48]}]`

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
[DBGCAPTURE] self-pid=2608 session=2
[DBGCAPTURE] self-test done


===== after unload =====
[DBGCAPTURE] Listening for OutputDebugString / Wh_Log...
[DBGCAPTURE] self-pid=2608 session=2
[DBGCAPTURE] self-test done

```

## `Wh_Log` / `OutputDebugString` Tail (last 120 lines)
```text
[DBGCAPTURE] Listening for OutputDebugString / Wh_Log...
[DBGCAPTURE] self-pid=2608 session=2
[DBGCAPTURE] self-test done
```
