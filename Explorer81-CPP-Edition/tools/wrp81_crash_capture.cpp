// wrp81_crash_capture.cpp
// Opt-in debugger/recorder for a single patched Explorer test binary.
// It does not install a system-wide debugger, edit the registry, stop other
// Explorer processes, or suppress application exceptions. First-chance
// exceptions are passed to the target; second-chance exceptions are recorded
// and dumped before being passed on to normal Windows exception handling.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>

#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cwchar>
#include <string>
#include <vector>

namespace {

struct ModuleInfo {
    uintptr_t base;
    std::wstring path;
};

HANDLE g_log = INVALID_HANDLE_VALUE;
HANDLE g_targetProcess = nullptr;
std::vector<ModuleInfo> g_modules;
unsigned long g_firstChanceLogged = 0;
constexpr unsigned long kFirstChanceLogLimit = 256;

void Log(const char* format, ...) noexcept {
    if (g_log == INVALID_HANDLE_VALUE) return;
    char line[1024]{};
    va_list args;
    va_start(args, format);
    int n = std::vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    if (n <= 0) return;
    DWORD written = 0;
    const DWORD bytes = static_cast<DWORD>((n < static_cast<int>(sizeof(line)))
        ? n : static_cast<int>(sizeof(line) - 1));
    WriteFile(g_log, line, bytes, &written, nullptr);
}

std::wstring ModulePathFromHandle(HANDLE file) {
    if (!file || file == INVALID_HANDLE_VALUE) return L"<unknown>";
    DWORD capacity = 512;
    for (;;) {
        std::wstring path(capacity, L'\0');
        DWORD n = GetFinalPathNameByHandleW(file, path.data(), capacity, FILE_NAME_NORMALIZED);
        if (!n) return L"<unknown>";
        if (n < capacity) {
            path.resize(n);
            return path;
        }
        if (n >= 32768) return L"<path-too-long>";
        capacity = n + 1;
    }
}

void RememberModule(uintptr_t base, const std::wstring& path) {
    if (!base) return;
    for (auto& module : g_modules) {
        if (module.base == base) {
            module.path = path;
            return;
        }
    }
    g_modules.push_back({base, path});
}

void ForgetModule(uintptr_t base) {
    for (auto it = g_modules.begin(); it != g_modules.end(); ++it) {
        if (it->base == base) {
            g_modules.erase(it);
            return;
        }
    }
}

std::string NarrowPath(const std::wstring& path) {
    if (path.empty()) return "<unknown>";
    int count = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
        path.c_str(), static_cast<int>(path.size()), nullptr, 0, nullptr, nullptr);
    if (count <= 0) return "<unknown>";
    std::string out(static_cast<size_t>(count), '\0');
    if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
            path.c_str(), static_cast<int>(path.size()), out.data(), count, nullptr, nullptr))
        return "<unknown>";
    return out;
}

void LogException(const DEBUG_EVENT& event, bool initialBreakpoint) {
    const auto& exception = event.u.Exception.ExceptionRecord;
    const bool firstChance = event.u.Exception.dwFirstChance != 0;
    if (firstChance && g_firstChanceLogged >= kFirstChanceLogLimit) {
        ++g_firstChanceLogged;
        return;
    }
    uintptr_t moduleBase = 0;
    MEMORY_BASIC_INFORMATION mbi{};
    const uintptr_t address = reinterpret_cast<uintptr_t>(exception.ExceptionAddress);
    if (g_targetProcess && VirtualQueryEx(g_targetProcess,
            reinterpret_cast<LPCVOID>(address), &mbi, sizeof(mbi)) == sizeof(mbi)) {
        moduleBase = reinterpret_cast<uintptr_t>(mbi.AllocationBase);
    }

    std::string moduleName = "<unknown>";
    uintptr_t moduleOffset = address;
    for (const auto& module : g_modules) {
        if (module.base == moduleBase) {
            moduleName = NarrowPath(module.path);
            if (address >= module.base) moduleOffset = address - module.base;
            break;
        }
    }

    Log("EXCEPTION chance=%s code=0x%08lX flags=0x%08lX address=%p module=%s+0x%llX params=%lu initial_breakpoint=%u\r\n",
        firstChance ? "first" : "second",
        static_cast<unsigned long>(exception.ExceptionCode),
        static_cast<unsigned long>(exception.ExceptionFlags),
        exception.ExceptionAddress, moduleName.c_str(),
        static_cast<unsigned long long>(moduleOffset),
        static_cast<unsigned long>(exception.NumberParameters),
        initialBreakpoint ? 1u : 0u);
    const ULONG_PTR p0 = exception.NumberParameters > 0 ? exception.ExceptionInformation[0] : 0;
    const ULONG_PTR p1 = exception.NumberParameters > 1 ? exception.ExceptionInformation[1] : 0;
    Log("EXCEPTION_INFO pid=%lu tid=%lu first_chance=%u p0=0x%llX p1=0x%llX\r\n",
        static_cast<unsigned long>(event.dwProcessId),
        static_cast<unsigned long>(event.dwThreadId),
        firstChance ? 1u : 0u,
        static_cast<unsigned long long>(p0),
        static_cast<unsigned long long>(p1));
    if (firstChance) ++g_firstChanceLogged;
}

bool WriteSecondChanceDump(const DEBUG_EVENT& event, const wchar_t* dumpPath) noexcept {
    HANDLE dump = CreateFileW(dumpPath, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (dump == INVALID_HANDLE_VALUE) {
        Log("DUMP_OPEN_FAILED error=%lu\r\n", static_cast<unsigned long>(GetLastError()));
        return false;
    }

    EXCEPTION_RECORD record = event.u.Exception.ExceptionRecord;
    CONTEXT context{};
    context.ContextFlags = CONTEXT_ALL;
    HANDLE thread = OpenThread(THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION,
                               FALSE, event.dwThreadId);
    bool haveContext = thread && GetThreadContext(thread, &context);
    if (thread) CloseHandle(thread);

    EXCEPTION_POINTERS pointers{};
    pointers.ExceptionRecord = &record;
    pointers.ContextRecord = haveContext ? &context : nullptr;
    MINIDUMP_EXCEPTION_INFORMATION exceptionInfo{};
    exceptionInfo.ThreadId = event.dwThreadId;
    exceptionInfo.ExceptionPointers = haveContext ? &pointers : nullptr;
    exceptionInfo.ClientPointers = FALSE;

    const MINIDUMP_TYPE type = static_cast<MINIDUMP_TYPE>(
        MiniDumpWithThreadInfo | MiniDumpWithUnloadedModules | MiniDumpWithFullMemoryInfo);
    const BOOL written = MiniDumpWriteDump(g_targetProcess,
        event.dwProcessId, dump, type,
        haveContext ? &exceptionInfo : nullptr, nullptr, nullptr);
    const DWORD error = written ? ERROR_SUCCESS : GetLastError();
    FlushFileBuffers(dump);
    CloseHandle(dump);
    Log("DUMP_RESULT written=%u context=%u error=%lu\r\n",
        written ? 1u : 0u, haveContext ? 1u : 0u, static_cast<unsigned long>(error));
    return written != FALSE;
}

bool IsSupportedTestImage(const std::wstring& path) {
    const size_t slash = path.find_last_of(L"\\/");
    const std::wstring leaf = slash == std::wstring::npos ? path : path.substr(slash + 1);
    if (_wcsicmp(leaf.c_str(), L"explorer.exe") != 0 &&
        _wcsicmp(leaf.c_str(), L"explorer_wrp.exe") != 0) {
        return false;
    }
    const std::wstring dir = slash == std::wstring::npos ? L"." : path.substr(0, slash);
    const std::wstring wrapper = dir + L"\\wrp81.dll";
    return GetFileAttributesW(wrapper.c_str()) != INVALID_FILE_ATTRIBUTES;
}

std::wstring MakeLogPath(const std::wstring& target, DWORD pid) {
    const size_t slash = target.find_last_of(L"\\/");
    const std::wstring dir = slash == std::wstring::npos ? L"." : target.substr(0, slash);
    wchar_t name[96]{};
    _snwprintf_s(name, _countof(name), _TRUNCATE, L"wrp81-crash-capture-%lu.log",
                 static_cast<unsigned long>(pid));
    return dir + L"\\" + name;
}

void CloseDebugEventHandles(const DEBUG_EVENT& event) noexcept {
    switch (event.dwDebugEventCode) {
        case CREATE_PROCESS_DEBUG_EVENT:
            if (event.u.CreateProcessInfo.hFile) CloseHandle(event.u.CreateProcessInfo.hFile);
            if (event.u.CreateProcessInfo.hThread) CloseHandle(event.u.CreateProcessInfo.hThread);
            if (event.u.CreateProcessInfo.hProcess) CloseHandle(event.u.CreateProcessInfo.hProcess);
            break;
        case LOAD_DLL_DEBUG_EVENT:
            if (event.u.LoadDll.hFile) CloseHandle(event.u.LoadDll.hFile);
            break;
        case CREATE_THREAD_DEBUG_EVENT:
            if (event.u.CreateThread.hThread) CloseHandle(event.u.CreateThread.hThread);
            break;
        default:
            break;
    }
}

int Run(const std::wstring& target) {
    if (!IsSupportedTestImage(target)) {
        std::fwprintf(stderr,
            L"Refusing target. Pass the patched explorer.exe/explorer_wrp.exe from a folder containing wrp81.dll.\n");
        return 2;
    }
    HWND currentShell = GetShellWindow();
    if (currentShell && IsWindow(currentShell)) {
        std::fwprintf(stderr,
            L"Refusing to launch a second Explorer shell while a desktop shell is active. Use Windows Sandbox or a disposable VM.\n");
        return 6;
    }

    const std::wstring logPath = MakeLogPath(target, GetCurrentProcessId());
    g_log = CreateFileW(logPath.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ,
        nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (g_log == INVALID_HANDLE_VALUE) {
        std::fwprintf(stderr, L"Cannot create log file: %lu\n",
                      static_cast<unsigned long>(GetLastError()));
        return 4;
    }

    std::wstring commandLine = L"\"" + target + L"\"";
    std::wstring workingDirectory;
    const size_t slash = target.find_last_of(L"\\/");
    if (slash != std::wstring::npos) workingDirectory = target.substr(0, slash);
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(target.c_str(), commandLine.data(), nullptr, nullptr, FALSE,
            DEBUG_ONLY_THIS_PROCESS | CREATE_NEW_PROCESS_GROUP,
            nullptr, workingDirectory.empty() ? nullptr : workingDirectory.c_str(),
            &startup, &process)) {
        const DWORD error = GetLastError();
        Log("CREATE_PROCESS_FAILED error=%lu\r\n", static_cast<unsigned long>(error));
        FlushFileBuffers(g_log);
        CloseHandle(g_log);
        g_log = INVALID_HANDLE_VALUE;
        std::fwprintf(stderr, L"CreateProcessW failed: %lu\n",
                      static_cast<unsigned long>(error));
        return 3;
    }
    CloseHandle(process.hThread);
    g_targetProcess = process.hProcess;

    Log("CAPTURE_START pid=%lu image=%s registry_writes=none auto_restart=no\r\n",
        static_cast<unsigned long>(process.dwProcessId), NarrowPath(target).c_str());
    FlushFileBuffers(g_log);

    bool firstBreakpointPending = true;
    bool exited = false;
    DWORD exitCode = STILL_ACTIVE;
    wchar_t dumpPath[32768]{};
    const wchar_t* dumpDirectory = workingDirectory.empty() ? L"." : workingDirectory.c_str();
    _snwprintf_s(dumpPath, _countof(dumpPath), _TRUNCATE,
        L"%ls\\wrp81-crash-%lu.dmp", dumpDirectory,
        static_cast<unsigned long>(process.dwProcessId));

    while (!exited) {
        DEBUG_EVENT event{};
        if (!WaitForDebugEvent(&event, 1000)) {
            const DWORD error = GetLastError();
            if (error == ERROR_SEM_TIMEOUT) continue;
            Log("WAIT_FOR_DEBUG_EVENT_FAILED error=%lu\r\n", static_cast<unsigned long>(error));
            break;
        }

        DWORD continueStatus = DBG_CONTINUE;
        switch (event.dwDebugEventCode) {
            case CREATE_PROCESS_DEBUG_EVENT: {
                const std::wstring image = ModulePathFromHandle(event.u.CreateProcessInfo.hFile);
                RememberModule(reinterpret_cast<uintptr_t>(event.u.CreateProcessInfo.lpBaseOfImage), image);
                Log("DEBUG_CREATE_PROCESS pid=%lu tid=%lu image=%s\r\n",
                    static_cast<unsigned long>(event.dwProcessId),
                    static_cast<unsigned long>(event.dwThreadId), NarrowPath(image).c_str());
                break;
            }
            case LOAD_DLL_DEBUG_EVENT: {
                const std::wstring image = ModulePathFromHandle(event.u.LoadDll.hFile);
                RememberModule(reinterpret_cast<uintptr_t>(event.u.LoadDll.lpBaseOfDll), image);
                Log("DEBUG_LOAD_DLL base=%p image=%s\r\n",
                    event.u.LoadDll.lpBaseOfDll, NarrowPath(image).c_str());
                break;
            }
            case UNLOAD_DLL_DEBUG_EVENT:
                ForgetModule(reinterpret_cast<uintptr_t>(event.u.UnloadDll.lpBaseOfDll));
                break;
            case EXCEPTION_DEBUG_EVENT: {
                const DWORD code = event.u.Exception.ExceptionRecord.ExceptionCode;
                const bool initialBreakpoint = firstBreakpointPending && code == EXCEPTION_BREAKPOINT;
                if (initialBreakpoint) firstBreakpointPending = false;
                LogException(event, initialBreakpoint);
                if (!event.u.Exception.dwFirstChance) {
                    WriteSecondChanceDump(event, dumpPath);
                }
                // Only consume the debugger's initial loader breakpoint. Every
                // application exception continues through the target's handlers.
                continueStatus = initialBreakpoint ? DBG_CONTINUE : DBG_EXCEPTION_NOT_HANDLED;
                break;
            }
            case EXIT_PROCESS_DEBUG_EVENT:
                exitCode = event.u.ExitProcess.dwExitCode;
                exited = true;
                Log("DEBUG_EXIT_PROCESS code=0x%08lX\r\n",
                    static_cast<unsigned long>(exitCode));
                break;
            case OUTPUT_DEBUG_STRING_EVENT:
                // The target's wrp81 logger writes the durable diagnostic stream.
                break;
            default:
                break;
        }

        const DWORD eventPid = event.dwProcessId;
        const DWORD eventTid = event.dwThreadId;
        const DWORD eventCode = event.dwDebugEventCode;
        CloseDebugEventHandles(event);
        if (!ContinueDebugEvent(eventPid, eventTid, continueStatus)) {
            Log("CONTINUE_DEBUG_EVENT_FAILED event=%lu error=%lu\r\n",
                static_cast<unsigned long>(eventCode),
                static_cast<unsigned long>(GetLastError()));
            break;
        }
    }

    GetExitCodeProcess(process.hProcess, &exitCode);
    Log("CAPTURE_END pid=%lu exit=0x%08lX exited=%u\r\n",
        static_cast<unsigned long>(process.dwProcessId),
        static_cast<unsigned long>(exitCode), exited ? 1u : 0u);
    FlushFileBuffers(g_log);
    CloseHandle(g_log);
    g_log = INVALID_HANDLE_VALUE;
    CloseHandle(process.hProcess);
    return exited ? static_cast<int>(exitCode) : 5;
}

} // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc != 2) {
        std::fwprintf(stderr,
            L"Usage: wrp81_crash_capture.exe <patched explorer.exe or explorer_wrp.exe>\n"
            L"Pass only a test copy from a folder that also contains wrp81.dll.\n"
            L"This tool logs/debug-dumps; it does not prevent crashes or restart Explorer.\n");
        return 1;
    }
    return Run(argv[1]);
}
