# Instructions for Autonomous AI Agents (`AGENTS.md`)

This repository is an automated **Windhawk Mod Testbench** running on GitHub Actions (`windows-2025`, Windows NT `10.0.26100` interactive desktop session).

When the user asks you to build, port, debug, or refine a Windhawk mod (for example, a Windows 10 Taskbar recreation mod), use this repository as your closed-loop Windows test machine.

## Repository Layout

- `mods/active_mod.wh.cpp` — The Windhawk C++ mod currently under test. Edit or replace this file.
- `mods/scenario.json` — Test parameters (`warmupSeconds`, `restartExplorerOnLoad`, `settings` key/value overrides for `[Settings]`, and scripted mouse/keyboard `actions` + extra `screenshot` steps).
- `ci/run_windhawk_lab.py` — Automated harness that installs Windhawk Portable, compiles `mods/active_mod.wh.cpp` using Windhawk's real `clang++.exe` (`-std=c++23`), injects the mod, captures `Wh_Log` via `DBWIN_BUFFER` (`ci/dbgcapture.cpp`), checks Windows Application Event Log for crashes (`Event ID 1000/1001/1002`), captures desktop `.png` screenshots, unloads the mod cleanly, and writes `results/latest/report.md`.
- `.github/workflows/test-windhawk-mod.yml` — Runs on every push to `main` touching `mods/**` and force-publishes `results/latest/*` to the **`ci-results`** branch.

## Autonomous Iteration Loop (How to Work Without Manual User Testing)

1. **Write / update the mod** in `mods/active_mod.wh.cpp` and adjust `mods/scenario.json` (add `Wh_Log(L"...")` breadcrumbs liberally so you get rich runtime telemetry).
2. **Push to `main`** (using the user's single-repo fine-grained PAT via `git push` or GitHub Contents API — never store tokens in `.git/config` if working in a persisted workspace).
3. **Wait for the GitHub Actions run to complete**:
   Poll `https://api.github.com/repos/<OWNER>/<REPO>/actions/runs?per_page=1` until `status == "completed"` (typically 60–120 seconds when cached).
4. **Read the telemetry & visually inspect screenshots from `ci-results`**:
   Every run publishes its outputs directly to the public `ci-results` branch (no auth required to fetch):
   - Report & logs: `https://raw.githubusercontent.com/<OWNER>/<REPO>/ci-results/latest/report.md`
   - Full compiler log: `https://raw.githubusercontent.com/<OWNER>/<REPO>/ci-results/latest/compile.log`
   - Full `Wh_Log` trace: `https://raw.githubusercontent.com/<OWNER>/<REPO>/ci-results/latest/windhawk-debug.log`
   - Real desktop screenshots:
     - `https://raw.githubusercontent.com/<OWNER>/<REPO>/ci-results/latest/01-before-mod.png`
     - `https://raw.githubusercontent.com/<OWNER>/<REPO>/ci-results/latest/02-mod-active.png`
     - `https://raw.githubusercontent.com/<OWNER>/<REPO>/ci-results/latest/03-hover-taskbar.png`
     - `https://raw.githubusercontent.com/<OWNER>/<REPO>/ci-results/latest/99-after-unload.png`
   Download the `.png` screenshots and **view them visually** to verify pixel alignment, colors, icons, flyouts, and clean restoration after unload.
5. **Repeat** until:
   - `clang++` compiles with 0 errors,
   - Windows Event Log reports 0 crashes/hangs in `explorer.exe` or tool processes,
   - Screenshots confirm the exact visual result requested by the user, and `99-after-unload.png` confirms the native taskbar is cleanly restored on exit.
