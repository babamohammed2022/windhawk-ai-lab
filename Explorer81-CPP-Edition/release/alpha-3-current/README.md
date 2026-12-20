# Explorer 8.1 controller payload — current branch build

This folder contains the six-file payload for the Alpha 3 per-session controller UI.
It reuses the patched Explorer 8.1 executable and support files from alpha-2, but the
`wrp81.dll` is built from the current `agent/explorer81-tray-lab-copy` source, statically
linked against MinGW runtimes and TLS-patched for the wrapped Explorer.

This is still an experimental, incomplete shell. Desktop and taskbar icons are not populated;
the Start button and white taskbar gaps remain unfinished; input-layout selection has not yet
passed the CI verification. The controller's **Restore Native Explorer** action remains
available during the session. It does not edit Winlogon or system directories.

`SHA256SUMS.txt` records exact payload hashes. The companion manifest is shipped next to
`explorer81_controller.exe`; it pins downloads to a commit containing these files.
