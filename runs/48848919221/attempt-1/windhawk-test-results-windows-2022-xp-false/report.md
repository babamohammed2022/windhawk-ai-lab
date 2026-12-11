# Windhawk AI Testbench Report — `win7-style-task-manager-restorer` (`v1.0.0`)

- **Status:** ✅ `PASS (3 assertions, 0 crashes)`
- **Timestamp (UTC):** `2026-12-11T18:39:11.968062Z`
- **OS & Screen:** `Microsoft Windows [Version 10.0.20348.5870]` (`1024x768`)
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
        "ProcessId": 2640,
        "ParentProcessId": 6948,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\S-1-5-21-3860137085-3581361286-3366684211-500\\taskmgr.exe"
      }
    ],
    "classic_processes": [
      {
        "ProcessId": 2640,
        "ParentProcessId": 6948,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\S-1-5-21-3860137085-3581361286-3366684211-500\\taskmgr.exe"
      }
    ],
    "classic_windows": [
      {
        "class": "#32770",
        "pid": 2640,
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
    "security_fixture": {
      "ok": true,
      "exit_code": 0
    },
    "resource_security_fixture": {
      "ok": true,
      "exit_code": 0
    },
    "navigation": {
      "ok": true,
      "live_layout": [
        {
          "action": "Live subclass restores a deliberately narrowed button",
          "ok": true
        },
        {
          "action": "Live resized button row stays inside page without overlap",
          "ok": true
        }
      ],
      "pid": 2640,
      "tab_count": 6,
      "xp_style": false,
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
      "scope": "Read-only normal/XP tab and three-menu keyboard smoke test; not full functionality, localization, UAC or stress certification"
    },
    "layout_fixture": {
      "ok": true,
      "exit_code": 0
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
        "ProcessId": 7908,
        "ParentProcessId": 7244,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\S-1-5-21-3860137085-3581361286-3366684211-500\\taskmgr.exe"
      }
    ],
    "classic_processes": [
      {
        "ProcessId": 7908,
        "ParentProcessId": 7244,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\S-1-5-21-3860137085-3581361286-3366684211-500\\taskmgr.exe"
      }
    ],
    "classic_windows": [
      {
        "class": "#32770",
        "pid": 7908,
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
        "ProcessId": 5344,
        "ParentProcessId": 3676,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\S-1-5-21-3860137085-3581361286-3366684211-500\\taskmgr.exe"
      }
    ],
    "classic_processes": [
      {
        "ProcessId": 5344,
        "ParentProcessId": 3676,
        "ExecutablePath": "C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\mod-storage\\local@win7-style-task-manager-restorer\\S-1-5-21-3860137085-3581361286-3366684211-500\\taskmgr.exe"
      }
    ],
    "classic_windows": [
      {
        "class": "#32770",
        "pid": 5344,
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
      7864
    ],
    "cmd": [
      "explorer.exe"
    ]
  },
  {
    "stage": "after-warmup",
    "pids": [
      7864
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
  "target_pid": 7864,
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
- **Before mod:** `[{"hwnd": "0x700ac", "class": "Shell_TrayWnd", "pid": 776, "visible": true, "rect": [0, 728, 1024, 768], "size": [1024, 40]}]`
- **While mod active:** `[{"hwnd": "0x201f4", "class": "Shell_TrayWnd", "pid": 7864, "visible": true, "rect": [0, 728, 1024, 768], "size": [1024, 40]}]`
- **After mod unload:** `[{"hwnd": "0x201f4", "class": "Shell_TrayWnd", "pid": 7864, "visible": true, "rect": [0, 728, 1024, 768], "size": [1024, 40]}]`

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
[DBGCAPTURE] self-pid=5104 session=2
[DBGCAPTURE] self-test done


===== after unload =====
[DBGCAPTURE] Listening for OutputDebugString / Wh_Log...
[DBGCAPTURE] self-pid=5104 session=2
[DBGCAPTURE] self-test done

```

## `Wh_Log` / `OutputDebugString` Tail (last 120 lines)
```text
[DBGCAPTURE] Listening for OutputDebugString / Wh_Log...
[DBGCAPTURE] self-pid=5104 session=2
[DBGCAPTURE] self-test done
```
