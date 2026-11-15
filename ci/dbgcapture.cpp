/*
 * Windhawk AI Lab - Win32 OutputDebugString (DBWIN_BUFFER) Listener
 * Captures all Wh_Log(...) and Windhawk Engine debug output in real time.
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdio>
#include <cstdint>

#pragma pack(push, 1)
struct DbWinBuffer {
    DWORD processId;
    char data[4096 - sizeof(DWORD)];
};
#pragma pack(pop)

int wmain(int argc, wchar_t* argv[]) {
    if (argc < 2) return 1;

    FILE* out = _wfopen(argv[1], L"wb");
    if (!out) return 2;

    HANDLE hStopEvent = CreateEventW(nullptr, TRUE, FALSE, L"Local\\WindhawkAiLabStopDbg");

    SECURITY_DESCRIPTOR sd{};
    InitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION);
    SetSecurityDescriptorDacl(&sd, TRUE, nullptr, FALSE);
    SECURITY_ATTRIBUTES sa{sizeof(sa), &sd, FALSE};

    HANDLE hBufReady = CreateEventW(&sa, FALSE, FALSE, L"DBWIN_BUFFER_READY");
    HANDLE hDataReady = CreateEventW(&sa, FALSE, FALSE, L"DBWIN_DATA_READY");
    HANDLE hMapping = CreateFileMappingW(INVALID_HANDLE_VALUE, &sa, PAGE_READWRITE, 0, 4096, L"DBWIN_BUFFER");

    if (!hBufReady || !hDataReady || !hMapping) {
        fprintf(out, "[DBGCAPTURE] Failed to open DBWIN_BUFFER (err=%lu)\n", GetLastError());
        fclose(out);
        return 3;
    }

    auto* buf = static_cast<DbWinBuffer*>(MapViewOfFile(hMapping, FILE_MAP_READ, 0, 0, 4096));
    if (!buf) {
        fclose(out);
        return 4;
    }

    fprintf(out, "[DBGCAPTURE] Listening for OutputDebugString / Wh_Log...\n");
    {
        DWORD sid = 0;
        ProcessIdToSessionId(GetCurrentProcessId(), &sid);
        fprintf(out, "[DBGCAPTURE] self-pid=%lu session=%lu\n",
                GetCurrentProcessId(), sid);
    }
    fflush(out);

    SetEvent(hBufReady);

    // Auto-test: se il listener non vede nemmeno il proprio messaggio, la cattura e'
    // rotta (o un altro DebugView tiene il buffer) e "nessun log" non significa nulla.
    OutputDebugStringW(L"LAB-ODS-SELF-TEST");
    Sleep(500);
    fprintf(out, "[DBGCAPTURE] self-test done\n");
    fflush(out);

    HANDLE waits[2] = {hDataReady, hStopEvent};
    while (true) {
        DWORD w = WaitForMultipleObjects(hStopEvent ? 2 : 1, waits, FALSE, 500);
        if (w == WAIT_OBJECT_0) {
            SYSTEMTIME st{};
            GetLocalTime(&st);
            buf->data[sizeof(buf->data) - 1] = '\0';
            fprintf(out, "[%02u:%02u:%02u.%03u] [pid=%lu] %s",
                    st.wHour, st.wMinute, st.wSecond, st.wMilliseconds,
                    buf->processId, buf->data);
            size_t n = strlen(buf->data);
            if (n == 0 || buf->data[n - 1] != '\n') fputc('\n', out);
            fflush(out);
            SetEvent(hBufReady);
        } else if (hStopEvent && w == WAIT_OBJECT_0 + 1) {
            break;
        }
    }

    UnmapViewOfFile(buf);
    CloseHandle(hMapping);
    CloseHandle(hDataReady);
    CloseHandle(hBufReady);
    if (hStopEvent) CloseHandle(hStopEvent);
    fclose(out);
    return 0;
}
