# Opt-in crash capture tool

`tools/wrp81_crash_capture.exe` is a separate, opt-in debugger/recorder for one test copy of the patched Explorer executable. It is diagnostic only: it does not prevent crashes, repair the shell, suppress application exceptions, terminate other Explorer instances, or restart Explorer. It does not write to the Windows registry.

## Build

From a Windows environment configured for this repository's Makefile:

```text
make crash-capture
```

Or with a MinGW-w64 compiler:

```text
x86_64-w64-mingw32-g++ -std=c++20 -Wall -Wextra -Werror -static -municode -o tools/wrp81_crash_capture.exe tools/wrp81_crash_capture.cpp -ldbghelp
```

## Use safely

Use only in Windows Sandbox or a disposable virtual machine with a snapshot. Do not use it on a daily-use desktop. The tool refuses to start when `GetShellWindow()` reports an active desktop shell, but that is only a guard and is not a substitute for isolation.

Put the tool alongside a **test copy** of `explorer.exe` or `explorer_wrp.exe` and its matching `wrp81.dll`, then run:

```text
wrp81_crash_capture.exe C:\path\to\test\explorer_wrp.exe
```

The program starts only the explicitly named image, under a debugger limited to that process. It logs first-chance exceptions (up to 256) and second-chance exceptions, passing application exceptions on to normal Windows exception handling. For second-chance exceptions it attempts a minidump. The `.log` and `.dmp` files are written beside the target image. Dumps may contain sensitive process memory; keep and share them accordingly.

The source builds with MinGW-w64 using `-Wall -Wextra -Werror`. A Wine launch attempt was refused by the active-shell safety check, so the debug-event and dump path have **not** been exercised. This tool has not been validated against the real Explorer8.1 mod on Windows. A successful build or a synthetic/Wine test is not evidence that the shell runs correctly or safely. Do not treat the recorder, the existing VEH/UEF handlers, or narrowly scoped exception diagnostics as a crash-proofing mechanism.
