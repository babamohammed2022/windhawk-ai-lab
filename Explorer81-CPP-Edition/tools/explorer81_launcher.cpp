#include <windows.h>
#include <shellapi.h>
#include <string>
#include <vector>

namespace {
constexpr wchar_t kClassName[] = L"Wrp81SimpleLauncherWindow";
constexpr int kStartButton = 1001;
constexpr int kResultsButton = 1002;
constexpr int kReadmeButton = 1003;
constexpr int kExitButton = 1004;
constexpr int kStatusLabel = 1005;
constexpr int kWarningLabel = 1006;
HFONT g_font = nullptr;
HWND g_status = nullptr;
std::wstring g_folder;

std::wstring Join(const std::wstring& a, const wchar_t* b) {
    if (a.empty()) return b;
    return a + (a.back() == L'\\' ? L"" : L"\\") + b;
}

std::wstring XmlEscape(const std::wstring& value) {
    std::wstring out;
    out.reserve(value.size());
    for (wchar_t ch : value) {
        switch (ch) {
        case L'&': out += L"&amp;"; break;
        case L'<': out += L"&lt;"; break;
        case L'>': out += L"&gt;"; break;
        case L'\"': out += L"&quot;"; break;
        case L'\'': out += L"&apos;"; break;
        default: out += ch; break;
        }
    }
    return out;
}

bool Exists(const std::wstring& path) {
    const DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

void SetStatus(const wchar_t* text) {
    if (g_status) SetWindowTextW(g_status, text);
}

bool WriteUtf8File(const std::wstring& path, const std::wstring& text) {
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1,
        nullptr, 0, nullptr, nullptr);
    if (bytes <= 1) return false;
    std::vector<char> data(static_cast<size_t>(bytes));
    if (!WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1,
        data.data(), bytes, nullptr, nullptr)) return false;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
        CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    const DWORD payloadBytes = static_cast<DWORD>(data.size() - 1);
    const bool ok = WriteFile(file, data.data(), payloadBytes,
        &written, nullptr) && written == payloadBytes;
    CloseHandle(file);
    return ok;
}

bool EnsureDirectory(const std::wstring& path) {
    if (CreateDirectoryW(path.c_str(), nullptr)) return true;
    if (GetLastError() != ERROR_ALREADY_EXISTS) return false;
    const DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY);
}

void ShowError(HWND owner, const wchar_t* message) {
    MessageBoxW(owner, message, L"Explorer 8.1 — avvio prova",
        MB_OK | MB_ICONERROR);
}

void LaunchSandbox(HWND owner) {
    const std::wstring explorer = Join(g_folder, L"explorer.exe");
    const std::wstring localMarker = Join(g_folder, L"explorer.exe.local");
    const std::wstring dll = Join(g_folder, L"wrp81.dll");
    const std::wstring sync = Join(g_folder, L"settingsyncpolicy.dll");
    const std::wstring script = Join(g_folder, L"run_wrp81_sandbox.ps1");
    if (!Exists(explorer) || !Exists(localMarker) || !Exists(dll) ||
        !Exists(sync) || !Exists(script)) {
        ShowError(owner, L"Mancano uno o più file del pacchetto. Estrai tutto lo ZIP\n"
            L"in una cartella, senza spostare l'EXE da solo.");
        SetStatus(L"Pacchetto incompleto: estrai tutti i file nella stessa cartella.");
        return;
    }

    const std::wstring out = Join(g_folder, L"out");
    if (!EnsureDirectory(out)) {
        ShowError(owner, L"Non riesco a creare la cartella 'out' accanto al programma.");
        return;
    }
    const std::wstring wsb = Join(g_folder, L"wrp81_sandbox.generated.wsb");
    std::wstring xml =
        L"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n"
        L"<Configuration>\r\n"
        L"  <MappedFolders>\r\n"
        L"    <MappedFolder>\r\n"
        L"      <HostFolder>" + XmlEscape(g_folder) + L"</HostFolder>\r\n"
        L"      <SandboxFolder>C:\\wrp81_test</SandboxFolder>\r\n"
        L"      <ReadOnly>false</ReadOnly>\r\n"
        L"    </MappedFolder>\r\n"
        L"    <MappedFolder>\r\n"
        L"      <HostFolder>" + XmlEscape(out) + L"</HostFolder>\r\n"
        L"      <SandboxFolder>C:\\wrp81_out</SandboxFolder>\r\n"
        L"      <ReadOnly>false</ReadOnly>\r\n"
        L"    </MappedFolder>\r\n"
        L"  </MappedFolders>\r\n"
        L"  <LogonCommand>\r\n"
        L"    <Command>powershell.exe -NoProfile -ExecutionPolicy Bypass -File "
        L"C:\\wrp81_test\\run_wrp81_sandbox.ps1 -TestDir C:\\wrp81_test "
        L"-OutDir C:\\wrp81_out</Command>\r\n"
        L"  </LogonCommand>\r\n"
        L"</Configuration>\r\n";
    if (!WriteUtf8File(wsb, xml)) {
        ShowError(owner, L"Non sono riuscito a creare il file di avvio della Sandbox.");
        return;
    }

    wchar_t systemDirectory[MAX_PATH]{};
    const UINT systemLength = GetSystemDirectoryW(systemDirectory, MAX_PATH);
    if (!systemLength || systemLength >= MAX_PATH) {
        ShowError(owner, L"Non riesco a individuare la cartella di sistema di Windows.");
        return;
    }
    const std::wstring sandboxExe = Join(systemDirectory, L"WindowsSandbox.exe");
    if (!Exists(sandboxExe)) {
        ShowError(owner,
            L"Windows Sandbox non è installata o attiva su questo PC.\n\n"
            L"Serve Windows 10 (versione 1903 o successiva) o Windows 11, "
            L"un'edizione supportata e la funzionalità Windows Sandbox abilitata.\n\n"
            L"Windows 7 e Windows Home non supportano Windows Sandbox. "
            L"Chiudi questa finestra: non scegliere un'app per aprire il file .wsb.");
        SetStatus(L"Windows Sandbox non trovata. La prova non è stata avviata.");
        return;
    }
    const std::wstring parameters = L"\"" + wsb + L"\"";
    const HINSTANCE result = ShellExecuteW(owner, L"open", sandboxExe.c_str(),
        parameters.c_str(), g_folder.c_str(), SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(result) <= 32) {
        ShowError(owner, L"Windows Sandbox è presente ma non si è avviata.\n\n"
            L"Verifica che la funzionalità sia abilitata e che la virtualizzazione sia attiva.");
        SetStatus(L"Avvio non riuscito. Controlla Windows Sandbox e la virtualizzazione.");
        return;
    }
    SetStatus(L"Sandbox avviata. La shell sperimentale gira nel guest, non sul desktop host.\n"
        L"I risultati saranno salvati nella cartella 'out'.");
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
        const bool outputReady = EnsureDirectory(Join(g_folder, L"out"));
        g_font = CreateFontW(-18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        AddControl(hwnd, L"STATIC", L"Explorer 8.1 — prova sperimentale",
            SS_LEFT | SS_CENTERIMAGE, 28, 22, 540, 34, 0);
        HWND warning = AddControl(hwnd, L"STATIC",
            L"ATTENZIONE  Avvia solo in Windows Sandbox o in una VM usa-e-getta.\n"
            L"Questa build è incompleta e non modifica il desktop host.",
            SS_LEFT, 28, 66, 540, 62, kWarningLabel);
        (void)warning;
        AddControl(hwnd, L"BUTTON", L"Avvia prova isolata",
            BS_PUSHBUTTON | WS_TABSTOP, 28, 148, 260, 48, kStartButton);
        AddControl(hwnd, L"BUTTON", L"Apri risultati",
            BS_PUSHBUTTON | WS_TABSTOP, 306, 148, 126, 42, kResultsButton);
        AddControl(hwnd, L"BUTTON", L"Leggi note",
            BS_PUSHBUTTON | WS_TABSTOP, 442, 148, 126, 42, kReadmeButton);
        g_status = AddControl(hwnd, L"STATIC",
            outputReady ? L"Pronto. Premi 'Avvia prova isolata' per iniziare." :
                          L"Non riesco a creare la cartella 'out' accanto al pacchetto.",
            SS_LEFT, 30, 218, 538, 58, kStatusLabel);
        AddControl(hwnd, L"BUTTON", L"Chiudi",
            BS_PUSHBUTTON | WS_TABSTOP, 450, 294, 118, 36, kExitButton);
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case kStartButton: LaunchSandbox(hwnd); return 0;
        case kResultsButton: OpenPath(hwnd, Join(g_folder, L"out")); return 0;
        case kReadmeButton: OpenPath(hwnd, Join(g_folder, L"README.md")); return 0;
        case kExitButton: DestroyWindow(hwnd); return 0;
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
    case WM_DESTROY:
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

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = kClassName;
    if (!RegisterClassExW(&wc)) return 3;

    const int width = 610, height = 390;
    const int x = (GetSystemMetrics(SM_CXSCREEN) - width) / 2;
    const int y = (GetSystemMetrics(SM_CYSCREEN) - height) / 2;
    HWND hwnd = CreateWindowExW(0, kClassName,
        L"Explorer 8.1 — Avvio semplice", WS_OVERLAPPED | WS_CAPTION |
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
