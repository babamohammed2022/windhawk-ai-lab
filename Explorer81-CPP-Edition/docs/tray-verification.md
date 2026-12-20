# Tray icon verification in the AI Lab copy

## Result

The isolated Explorer81 payload passed an end-to-end notification-icon test on the
Windows Server 2022 and Windows Server 2025 force legs. The icon was accepted by the
shell, shown in the notification-area overflow flyout, and its click callback reached
the probe process. The shell therefore renders and routes tray icons; it does not
require a synthetic tray-layout patch to make this icon work.

The shell-window snapshots show `User Promoted Notification Area` and
`System Promoted Notification Area` at zero width while the icon is in overflow.
After opening the overflow caret, `NotifyIconOverflowWindow` is visible and its
`Overflow Notification Area` toolbar has a nonzero rectangle. This is consistent
with the host keeping the new probe icon in overflow rather than promoting it onto
the always-visible taskbar strip. The test leaves promotion to the user's shell
settings.

## Reproduction and evidence

CI run: [50672438086](https://github.com/babamohammed2022/windhawk-ai-lab/actions/runs/50672438086)

The force legs use the DLL from this isolated copy, pinned in the controller manifest:

- SHA-256: `ece12a34244a3c94caf660e801259a08c7d048c2f8a6d11049a8875cc93aa5c5`
- Windows Server 2022 and 2025: `result=READY`, `tray-verdict=PASS`
- Both legs: `SHELL_NOTIFYICON_MODIFY_ACCEPTED=1`
- Both legs: `SHELL_NOTIFYICON_GETRECT_HRESULT=0x00000000`
- Both legs: rendered icon rectangle `886,638,918,670`
- Both legs: `TRAY_ICON_CLICK_CALLBACK=1`

The probe in `ci/explorer81-tray-probe.ps1` creates a real WinForms `NotifyIcon`,
checks shell acceptance with `Shell_NotifyIcon`, resolves its rectangle with
`Shell_NotifyIconGetRect`, opens the overflow caret when needed, and clicks the icon
to verify callback delivery. `ci/test-explorer81.ps1` selects the local-copy DLL for
the force legs and fails those legs unless both rendering and click delivery pass.

No Windows 8.1 runtime verification is claimed. The CI evidence is from Windows
Server 2022 and 2025 only.
