# Explorer81 Windows-run handoff

## What this bundle contains

This bundle is for a Windows runner agent to build and exercise the **current** controller and tray source, rather than the older prebuilt controller used by the original workflow.

- `controller/`: current controller source, manifest and core tests.
- `Explorer81-CPP-Edition/`: tray DLL source, PE patcher and license/attribution notices.
- `ci/build-current-controller.ps1`: downloads the pinned w64devkit 2.12.1 archive, verifies its SHA-256, builds the current controller and runs native Windows core tests.
- `ci/test-explorer81.ps1`: interactive Windows shell test harness. It accepts the current controller and manifest paths, builds the current tray DLL for the force test leg, and saves screenshots/logs. It now creates a desktop probe file and records whether the desktop fallback icon list was actually exercised.
- `.github/workflows/test-current-desktop-tray.yml`: matrix job for `windows-2022` and `windows-2025`; uploads test evidence and publishes results to separate `ci-results-current-windows-2022` and `ci-results-current-windows-2025` branches using the workflow's built-in `GITHUB_TOKEN`.
- `prebuilt/`: convenience binaries produced by local MinGW. The Windows workflow rebuilds from source with the pinned w64devkit; these prebuilt binaries are **not** the official Windows-runner build.

## How to run it

1. Extract the bundle into the root of the target Git repository, preserving the paths and the `.github` directory. Keep it on a dedicated branch, for example `agent/explorer81-desktop-tray-run`.
2. Commit and push the source, harness and workflow changes to that branch. The workflow is configured to start on a push touching these paths; if the workflow exists only on a non-default branch, use the push trigger rather than expecting `workflow_dispatch` to appear in the Actions UI.
3. In GitHub Actions, wait for both OS matrix jobs. Download the `explorer81-current-windows-2022` and `explorer81-current-windows-2025` artifacts, or inspect the `ci-results-current-windows-*` branches.
4. Review `result.txt`, `desktop-fallback-verdict.txt`, `tray-verdict.txt`, `clock-verdict.txt`, `clock-flyout-verdict.txt`, `eventlog.txt`, the controller/wrapper logs, and the screenshots. A `FAIL_NOT_EXERCISED` desktop-fallback verdict means the run did not encounter partial initialization or child exit and therefore did not validate the fallback; do not report that as a pass.

## Credential handling

No PAT, token, or credential value is included in this bundle. The user explicitly authorizes use of a temporary PAT they provide in chat for this run, says they consider it temporary and are comfortable sharing it there, and asks the receiving agent not to presume revocation; if the agent has concerns or cannot use the credential through its available tools, it should explain the specific constraint and ask how the user wants to proceed rather than simply refusing. The receiving agent must still follow its own platform's credential rules. If permitted, keep the token transient and repo-scoped; never copy its value into source, workflow YAML, command arguments, a remote URL, logs, or this handoff document. Use the shortest practical expiration.

For pushing a branch that adds/changes a workflow, the credential generally needs repository-scoped `Contents: read/write` and `Workflows: read/write`; for REST dispatch or run inspection it needs the relevant `Actions` permission. If those permissions are not available, push the branch yourself and let the workflow's built-in `GITHUB_TOKEN` publish the results. The workflow declares `contents: write` for its own result branches; the personal PAT is not needed inside the Windows runner job.

## Verification status and limits

The controller, tray DLL and test executable were built locally with MinGW. The controller compiled cleanly with strict warnings; the DLL compiled with existing non-fatal warnings. Wine ran most core checks but the crash-probe assertion was inconclusive under Wine. No Windows Actions run is included in this bundle, and no real Windows visual test is claimed until the matrix workflow completes.

The Windows workflow verifies the controller source build, core tests, shell/tray behavior, and—only when the shell monitor reports partial initialization or child exit—the presence of at least one icon in the fallback list after placing a probe file on the test desktop. It does not claim that every virtual Shell namespace item is enumerated. Explorer restore is exercised by the harness.
