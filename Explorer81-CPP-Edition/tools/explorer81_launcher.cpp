#include <windows.h>
#include <shellapi.h>
#include <string>
#include <vector>

namespace {
constexpr wchar_t kClassName[] = L"Wrp81SimpleLauncherWindow";
constexpr int kLaunch81Button = 1001;
constexpr int kLaunchNativeButton = 1002;
constexpr int kStop81Button = 1003;
constexpr int kFolderButton = 1004;
constexpr int kReadmeButton = 1005;
constexpr int kCloseButton = 1006;
constexpr int kStatusLabel = 1007;
constexpr int kWarningLabel = 1008;
HFONT g_font = nullptr;
HWND g_status = nullptr;
HWND g_stopButton = nullptr;
std::wstring g_folder;
std::wstring g_payloadFolder;
HANDLE g_testProcess = nullptr;
DWORD g_testPid = 0;

std::wstring Join(const std::wstring& a, const wchar_t* b) {
    if (a.empty()) return b;
    return a + (a.back() == L'\\' ? L"" : L"\\") + b;
}

bool IsFile(const std::wstring& path) {
    const DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

bool IsTestRunning() {
    return g_testProcess && WaitForSingleObject(g_testProcess, 0) == WAIT_TIMEOUT;
}

void SetStatus(const wchar_t* text) {
    if (g_status) SetWindowTextW(g_status, text);
}

void ShowError(HWND owner, const wchar_t* message) {
    MessageBoxW(owner, message, L"Explorer 8.1 — avvio", MB_OK | MB_ICONERROR);
}

void RefreshStopButton() {
    if (g_stopButton) EnableWindow(g_stopButton, IsTestRunning());
}

void LaunchExplorer81(HWND owner) {
    const std::wstring exe = Join(g_payloadFolder, L"explorer.exe");
    const std::wstring marker = Join(g_payloadFolder, L"explorer.exe.local");
    const std::wstring dll = Join(g_payloadFolder, L"wrp81.dll");
    const std::wstring sync = Join(g_payloadFolder, L"settingsyncpolicy.dll");
    if (!IsFile(exe) || !IsFile(marker) || !IsFile(dll) || !IsFile(sync)) {
        ShowError(owner, L"Pacchetto incompleto. Estrai tutto lo ZIP nella stessa cartella "
            L"e avvia Explorer81-Launcher.exe da lì.");
        SetStatus(L"Mancano file necessari nella cartella del pacchetto.");
        return;
    }
    if (IsTestRunning()) {
        SetStatus(L"Explorer 8.1 è già in esecuzione.");
        return;
    }
    if (g_testProcess) { CloseHandle(g_testProcess); g_testProcess = nullptr; }

    std::wstring command = L"\"" + exe + L"\"";
    std::vector<wchar_t> mutableCommand(command.begin(), command.end());
    mutableCommand.push_back(L'\0');
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(exe.c_str(), mutableCommand.data(), nullptr, nullptr,
        FALSE, CREATE_NEW_PROCESS_GROUP, nullptr, g_payloadFolder.c_str(), &si, &pi)) {
        const DWORD error = GetLastError();
        wchar_t message[256]{};
        swprintf_s(message, L"Non riesco ad avviare Explorer 8.1. Errore Windows: %lu.", error);
        ShowError(owner, message);
        SetStatus(L"Avvio di Explorer 8.1 non riuscito.");
        return;
    }
    CloseHandle(pi.hThread);
    g_testProcess = pi.hProcess;
    g_testPid = pi.dwProcessId;
    RefreshStopButton();
    SetStatus(L"Explorer 8.1 avviato. Explorer di Windows 11 resta attivo; potresti vedere "
        L"due barre sovrapposte. Usa 'Chiudi Explorer 8.1' per terminare solo la prova.");
}

void LaunchNativeExplorer(HWND owner) {
    wchar_t windowsDirectory[MAX_PATH]{};
    const UINT length = GetWindowsDirectoryW(windowsDirectory, MAX_PATH);
    if (!length || length >= MAX_PATH) {
        ShowError(owner, L"Non riesco a individuare la cartella di Windows.");
        return;
    }
    const std::wstring nativeExe = Join(windowsDirectory, L"explorer.exe");
    if (!IsFile(nativeExe)) {
        ShowError(owner, L"Non trovo l'Explorer standard di Windows.");
        return;
    }
    const HINSTANCE result = ShellExecuteW(owner, L"open", nativeExe.c_str(),
        nullptr, windowsDirectory, SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(result) <= 32) {
        ShowError(owner, L"Non è stato possibile aprire Explorer di Windows 11.");
        return;
    }
    SetStatus(L"Explorer standard di Windows 11 avviato o portato in primo piano.");
}

struct EnumProcessWindows { DWORD pid; };
BOOL CALLBACK CloseTestWindow(HWND hwnd, LPARAM param) {
    auto* data = reinterpret_cast<EnumProcessWindows*>(param);
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (data && pid == data->pid) PostMessageW(hwnd, WM_CLOSE, 0, 0);
    return TRUE;
}

bool StopExplorer81(HWND owner, bool askBeforeTerminate) {
    if (!IsTestRunning()) {
        if (g_testProcess) { CloseHandle(g_testProcess); g_testProcess = nullptr; }
        g_testPid = 0;
        RefreshStopButton();
        SetStatus(L"Explorer 8.1 non è in esecuzione.");
        return true;
    }
    EnumProcessWindows data{g_testPid};
    EnumWindows(CloseTestWindow, reinterpret_cast<LPARAM>(&data));
    if (WaitForSingleObject(g_testProcess, 1500) == WAIT_OBJECT_0) {
        CloseHandle(g_testProcess);
        g_testProcess = nullptr;
        g_testPid = 0;
        RefreshStopButton();
        SetStatus(L"Explorer 8.1 è stato chiuso. Explorer di Windows 11 è rimasto attivo.");
        return true;
    }
    if (askBeforeTerminate) {
        const int answer = MessageBoxW(owner,
            L"Explorer 8.1 non si è chiuso con la richiesta normale.\n\n"
            L"Vuoi terminare solo il processo di prova Explorer 8.1? "
            L"Explorer di Windows 11 non verrà chiuso.",
            L"Chiudere la prova?", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
        if (answer != IDYES) {
            SetStatus(L"La prova 8.1 è ancora attiva. Explorer Windows 11 non è stato toccato.");
            return false;
        }
    }
    if (!TerminateProcess(g_testProcess, 0)) {
        ShowError(owner, L"Non riesco a terminare il processo di prova Explorer 8.1.");
        return false;
    }
    WaitForSingleObject(g_testProcess, 3000);
    CloseHandle(g_testProcess);
    g_testProcess = nullptr;
    g_testPid = 0;
    RefreshStopButton();
    SetStatus(L"Processo di prova 8.1 terminato. Explorer di Windows 11 è rimasto attivo.");
    return true;
}

void OpenPath(HWND owner, const std::wstring& path) {
    const HINSTANCE result = ShellExecuteW(owner, L"open", path.c_str(),
        nullptr, g_folder.c_str(), SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(result) <= 32)
        ShowError(owner, L"Non è stato possibile aprire il percorso richiesto.");
}

HWND AddControl(HWND parent, const wchar_t* cls, const wchar_t* text,
    DWORD style, int x, int y, int width, int height, int id) {
    HWND control = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style,
        x, y, width, height, parent, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        GetModuleHandleW(nullptr), nullptr);
    if (control && g_font) SendMessageW(control, WM_SETFONT,
        reinterpret_cast<WPARAM>(g_font), TRUE);
    return control;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        g_font = CreateFontW(-18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        AddControl(hwnd, L"STATIC", L"Scegli quale Explorer avviare",
            SS_LEFT | SS_CENTERIMAGE, 28, 22, 540, 34, 0);
        AddControl(hwnd, L"STATIC",
            L"Explorer 8.1 è sperimentale e non chiude Explorer 11.\n"
            L"Se vedi due taskbar, usa 'Chiudi Explorer 8.1'.",
            SS_LEFT, 28, 66, 540, 62, kWarningLabel);
        AddControl(hwnd, L"BUTTON", L"Avvia Explorer 8.1 (sperimentale)",
            BS_PUSHBUTTON | WS_TABSTOP, 28, 148, 310, 48, kLaunch81Button);
        AddControl(hwnd, L"BUTTON", L"Apri Explorer Windows 11",
            BS_PUSHBUTTON | WS_TABSTOP, 352, 148, 216, 48, kLaunchNativeButton);
        g_stopButton = AddControl(hwnd, L"BUTTON", L"Chiudi Explorer 8.1",
            BS_PUSHBUTTON | WS_TABSTOP, 28, 210, 220, 42, kStop81Button);
        EnableWindow(g_stopButton, FALSE);
        AddControl(hwnd, L"BUTTON", L"Apri cartella",
            BS_PUSHBUTTON | WS_TABSTOP, 260, 210, 145, 42, kFolderButton);
        AddControl(hwnd, L"BUTTON", L"Leggi note",
            BS_PUSHBUTTON | WS_TABSTOP, 417, 210, 151, 42, kReadmeButton);
        g_status = AddControl(hwnd, L"STATIC",
            L"Pronto. Scegli una delle due versioni.", SS_LEFT,
            30, 274, 538, 54, kStatusLabel);
        AddControl(hwnd, L"BUTTON", L"Chiudi interfaccia",
            BS_PUSHBUTTON | WS_TABSTOP, 400, 344, 168, 36, kCloseButton);
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case kLaunch81Button: LaunchExplorer81(hwnd); return 0;
        case kLaunchNativeButton: LaunchNativeExplorer(hwnd); return 0;
        case kStop81Button: StopExplorer81(hwnd, true); return 0;
        case kFolderButton: OpenPath(hwnd, g_folder); return 0;
        case kReadmeButton: OpenPath(hwnd, Join(g_folder, L"README.md")); return 0;
        case kCloseButton: SendMessageW(hwnd, WM_CLOSE, 0, 0); return 0;
        }
        break;
    case WM_CTLCOLORSTATIC: {
        HDC dc = reinterpret_cast<HDC>(wp);
        HWND control = reinterpret_cast<HWND>(lp);
        if (GetDlgCtrlID(control) == kWarningLabel) {
            SetTextColor(dc, RGB(145, 55, 0));
            SetBkColor(dc, RGB(255, 243, 224));
            static HBRUSH warningBrush = CreateSolidBrush(RGB(255, 243, 224));
            return reinterpret_cast<LRESULT>(warningBrush);
        }
        SetTextColor(dc, RGB(35, 35, 35));
        SetBkColor(dc, RGB(250, 250, 250));
        return reinterpret_cast<LRESULT>(GetStockObject(WHITE_BRUSH));
    }
    case WM_CLOSE:
        if (IsTestRunning()) {
            const int answer = MessageBoxW(hwnd,
                L"Explorer 8.1 è ancora attivo.\n\n"
                L"Sì = termina solo Explorer 8.1 e chiudi.\n"
                L"No = lascia la prova attiva e chiudi l'interfaccia.\n"
                L"Annulla = torna all'interfaccia.",
                L"Uscire?", MB_YESNOCANCEL | MB_ICONWARNING | MB_DEFBUTTON1);
            if (answer == IDCANCEL) return 0;
            if (answer == IDYES && !StopExplorer81(hwnd, false)) return 0;
        }
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        if (g_testProcess) CloseHandle(g_testProcess);
        g_testProcess = nullptr;
        if (g_font) { DeleteObject(g_font); g_font = nullptr; }
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    wchar_t module[MAX_PATH * 4]{};
    const DWORD length = GetModuleFileNameW(nullptr, module,
        static_cast<DWORD>(sizeof(module) / sizeof(module[0])));
    if (!length || length >= sizeof(module) / sizeof(module[0])) return 2;
    g_folder.assign(module, length);
    const size_t slash = g_folder.find_last_of(L"\\/");
    if (slash == std::wstring::npos) return 2;
    g_folder.resize(slash);
    const std::wstring payloadCandidate = Join(g_folder, L"payload");
    g_payloadFolder = IsFile(Join(payloadCandidate, L"explorer.exe"))
        ? payloadCandidate : g_folder;

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = kClassName;
    if (!RegisterClassExW(&wc)) return 3;

    const int width = 620, height = 438;
    const int x = (GetSystemMetrics(SM_CXSCREEN) - width) / 2;
    const int y = (GetSystemMetrics(SM_CYSCREEN) - height) / 2;
    HWND hwnd = CreateWindowExW(0, kClassName,
        L"Explorer 8.1 — scegli quale avviare", WS_OVERLAPPED | WS_CAPTION |
        WS_SYSMENU | WS_MINIMIZEBOX, x, y, width, height, nullptr, nullptr,
        instance, nullptr);
    if (!hwnd) return 4;
    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}
