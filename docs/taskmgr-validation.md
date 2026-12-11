# Windows 7 Task Manager Restorer — validation scope

## Tested configurations

| System | Evidence | Result |
|---|---|---|
| Windows 10 21H2 | User-reported real-machine testing and instance logs, including Run dialog after the PIDL fix | User confirmed working; not an automated certification |
| Windows Server 2022, 10.0.20348.5870 x64 | GitHub-hosted runner, private executable + visible-window PID checks | 3/3 launch probes passed |
| Windows Server 2025, 10.0.26100.33828 x64 | GitHub-hosted runner, private executable + visible-window PID checks | 3/3 launch probes passed |
| Windows 11 24H2 | User-reported real-machine testing, with Italian-interface screenshot | User confirmed working; not an automated certification |

[Workflow run](https://github.com/babamohammed2022/windhawk-ai-lab/actions/runs/48800646734)

Tested source commit: `aaf2315fd07ba2328112d0fe09638aa7ddfd2374`.
The follow-up documentation commit does not change runtime code.

Both Server jobs compiled with zero reported warnings and reported no application
crashes or hangs during their test sessions. The three probes launch through
LaunchTM, Windows PowerShell and CMD. Each requires a Task Manager process
running from the mod storage directory and a visible window owned by that PID.
Screenshots were inspected as additional evidence of the classic interface.

## Windows 11 24H2 — user-provided evidence

![Classic Task Manager on Windows 11 24H2](https://raw.githubusercontent.com/babamohammed2022/windhawk-ai-lab/ci-results/user-evidence/windows-11-24h2.png)

The user confirmed this configuration was working. The screenshot shows the
classic Services tab in Italian; it does not establish all launch routes or
full translation coverage. This evidence is separate from the Server CI run.

## Windows Server 2022

![Classic Task Manager on Server 2022](https://raw.githubusercontent.com/babamohammed2022/windhawk-ai-lab/ci-results/runs/48800646734/attempt-1/windhawk-test-results-windows-2022/taskmgr-launchtm.png)

[Full Server 2022 report](https://github.com/babamohammed2022/windhawk-ai-lab/blob/ci-results/runs/48800646734/attempt-1/windhawk-test-results-windows-2022/report.md)

## Windows Server 2025

![Classic Task Manager on Server 2025](https://raw.githubusercontent.com/babamohammed2022/windhawk-ai-lab/ci-results/runs/48800646734/attempt-1/windhawk-test-results-windows-2025/taskmgr-launchtm.png)

[Full Server 2025 report](https://github.com/babamohammed2022/windhawk-ai-lab/blob/ci-results/runs/48800646734/attempt-1/windhawk-test-results-windows-2025/report.md)

## Reviewer notes / limitations

- These are launch smoke tests, not full compatibility or stability certification.
- UAC, security-screen shortcuts, reboot/unload restoration, all translations,
  and all Task Manager functions are outside the automated assertions.
- The shared Server/desktop build family does not establish Windows 11 coverage.
- DBWIN/Wh_Log capture was incomplete: its summary fields are not reliable proof
  of load/hook failure here. Independent checks found the mod DLL in Explorer,
  the private Task Manager executable and its visible PID-matched window.
- A screenshot or a successful ShellExecute request alone is not a pass criterion.
- Linux/Wine fixture results are separate from the real-Windows evidence above.
