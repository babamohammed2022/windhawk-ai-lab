Explorer81 Controller - experimental test build

1. Extract this folder on a Windows x64 PC.
2. Run explorer81_controller.exe. Keep this controller window open while
   Explorer 8.1 is active.
3. The included Temi_Windows_8.1_x64.zip contains the original Windows 8.1
   theme assets. For the visual test, use the companion CI screenshot/report;
   the controller does not install or replace theme files automatically.
4. Use "Prepare Files" to download and verify the pinned shell files.
5. Choose "Use Experimental Explorer 8.1" only in a disposable test session.
6. Use "Restore Native Explorer" to return to normal Windows Explorer.

This is an experimental, non-final shell replacement. Test only if you can
restore the native shell; do not use on a production-critical session. The
controller does not modify Winlogon Shell or HKLM and operates per session.
The volume flyout behavior is still under investigation.
