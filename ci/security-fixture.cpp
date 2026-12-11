#include <windows.h>
#include <shlobj.h>
#include <aclapi.h>
#include <sddl.h>
#include <lm.h>
#include <string>
#include <vector>
#include <mutex>
#include <map>
#include <iostream>
using Bytes = std::vector<unsigned char>;
static std::wstring g_dir;
// Standalone fixture boundary: emulate ONLY Windhawk's managed storage-path
// API in an isolated temporary root. Real CI mod loads use the real API.
size_t Wh_GetModStoragePath(wchar_t* out, size_t count) {
    WCHAR temporary[MAX_PATH]{};
    if (!GetTempPathW(ARRAYSIZE(temporary), temporary)) return 0;
    std::wstring root = std::wstring(temporary) + L"WhTaskmgrStorageFixture-" + std::to_wstring(GetCurrentProcessId());
    if (!CreateDirectoryW(root.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) return 0;
    if (root.size() >= count) return 0;
    wcscpy_s(out, count, root.c_str());
    return root.size();
}
struct PrivateHandle {
    HANDLE h = INVALID_HANDLE_VALUE;
    PrivateHandle() = default;
    explicit PrivateHandle(HANDLE value) : h(value) {}
    PrivateHandle(const PrivateHandle&) = delete;
    PrivateHandle& operator=(const PrivateHandle&) = delete;
    PrivateHandle(PrivateHandle&& other) noexcept : h(other.h) { other.h = INVALID_HANDLE_VALUE; }
    ~PrivateHandle() { if (h != INVALID_HANDLE_VALUE && h) CloseHandle(h); }
    explicit operator bool() const { return h && h != INVALID_HANDLE_VALUE; }
};
struct LocalDescriptor {
    PSECURITY_DESCRIPTOR p = nullptr;
    ~LocalDescriptor() { if (p) LocalFree(p); }
};
static std::wstring g_storageRoot;
static Bytes g_userSid;
static std::wstring g_userSidText;
static LocalDescriptor g_privateSd;
static std::mutex g_directoryLock;
static std::map<std::wstring, PrivateHandle> g_directoryPins;

static bool PrivateObject(HANDLE handle, bool directory) {
    BY_HANDLE_FILE_INFORMATION info{};
    if (!GetFileInformationByHandle(handle, &info) ||
        (info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
        bool(info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != directory ||
        (!directory && info.nNumberOfLinks != 1)) return false;
    LocalDescriptor sd;
    PSID owner = nullptr;
    PACL acl = nullptr;
    if (GetSecurityInfo(handle, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION,
                        &owner, nullptr, &acl, nullptr, &sd.p) != ERROR_SUCCESS ||
        !owner || !EqualSid(owner, g_userSid.data()) || !acl || !IsValidAcl(acl)) return false;
    SECURITY_DESCRIPTOR_CONTROL control{};
    DWORD revision = 0;
    if (!GetSecurityDescriptorControl(sd.p, &control, &revision) ||
        !(control & SE_DACL_PROTECTED) || acl->AceCount != 3) return false;
    bool seen[3]{};
    for (DWORD i = 0; i < acl->AceCount; ++i) {
        void* raw = nullptr;
        if (!GetAce(acl, i, &raw)) return false;
        const auto* ace = static_cast<const ACCESS_ALLOWED_ACE*>(raw);
        const BYTE flags = directory ? OBJECT_INHERIT_ACE | CONTAINER_INHERIT_ACE : 0;
        if (ace->Header.AceType != ACCESS_ALLOWED_ACE_TYPE || ace->Header.AceFlags != flags ||
            ace->Mask != FILE_ALL_ACCESS) return false;
        PSID sid = const_cast<DWORD*>(&ace->SidStart);
        if (!IsValidSid(sid)) return false;
        int slot = EqualSid(sid, g_userSid.data()) ? 0 :
                   IsWellKnownSid(sid, WinLocalSystemSid) ? 1 :
                   IsWellKnownSid(sid, WinBuiltinAdministratorsSid) ? 2 : -1;
        if (slot < 0 || seen[slot]) return false;
        seen[slot] = true;
    }
    return seen[0] && seen[1] && seen[2];
}
static bool PinDirectory(const std::wstring& path, bool privateDirectory) {
    std::lock_guard<std::mutex> lock(g_directoryLock);
    if (g_directoryPins.count(path))
        return !privateDirectory || PrivateObject(g_directoryPins.at(path).h, true);
    PrivateHandle handle(CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES | READ_CONTROL,
        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (!handle) return false;
    BY_HANDLE_FILE_INFORMATION info{};
    if (!GetFileInformationByHandle(handle.h, &info) ||
        !(info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
        (info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
        (privateDirectory && !PrivateObject(handle.h, true))) return false;
    g_directoryPins.emplace(path, std::move(handle));
    return true;
}
static bool EnsurePrivateDirectory(const std::wstring& path) {
    // Pin the shared mod-storage parent before creating/opening its SID child.
    // Never trust its ACL as authorization to execute: the child and every
    // runtime file must independently pass PrivateObject's owner/DACL checks.
    if (g_storageRoot.empty() || (path == g_dir && !PinDirectory(g_storageRoot, false))) return false;
    SECURITY_ATTRIBUTES sa{sizeof(sa), g_privateSd.p, FALSE};
    if (!CreateDirectoryW(path.c_str(), &sa) && GetLastError() != ERROR_ALREADY_EXISTS) return false;
    return PinDirectory(path, true);
}
static bool InitializePrivateStorage() {
    PrivateHandle token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token.h)) return false;
    DWORD size = 0;
    GetTokenInformation(token.h, TokenUser, nullptr, 0, &size);
    Bytes buffer(size);
    if (!size || !GetTokenInformation(token.h, TokenUser, buffer.data(), size, &size)) return false;
    PSID sid = reinterpret_cast<TOKEN_USER*>(buffer.data())->User.Sid;
    // No resource preparation or directories for built-in service identities.
    if (IsWellKnownSid(sid, WinLocalSystemSid) || IsWellKnownSid(sid, WinLocalServiceSid) ||
        IsWellKnownSid(sid, WinNetworkServiceSid)) return false;
    g_userSid.resize(GetLengthSid(sid));
    if (!CopySid(static_cast<DWORD>(g_userSid.size()), g_userSid.data(), sid)) return false;
    LPWSTR text = nullptr;
    if (!ConvertSidToStringSidW(sid, &text)) return false;
    try { g_userSidText = text; } catch (...) { LocalFree(text); throw; }
    LocalFree(text);
    std::wstring sddl = L"O:" + g_userSidText +
        L"D:P(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)(A;OICI;FA;;;" + g_userSidText + L")";
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1,
                                                             &g_privateSd.p, nullptr)) return false;
    WCHAR storage[MAX_PATH]{};
    if (!Wh_GetModStoragePath(storage, ARRAYSIZE(storage))) return false;
    g_storageRoot = storage;
    while (g_storageRoot.size() > 3 && g_storageRoot.back() == L'\\') g_storageRoot.pop_back();
    if (g_storageRoot.empty() || g_storageRoot.size() + g_userSidText.size() + 40 >= MAX_PATH) return false;
    g_dir = g_storageRoot + L"\\" + g_userSidText;
    // Path/identity setup only: no SID-directory creation or ancestor pinning
    // in Wh_ModInit. Windhawk's API may create its own managed storage root.
    // The SID directory is created/verified lazily by setup or a launch.
    return true;
}
static bool ReadHandleBytes(HANDLE file, Bytes& out) {
    LARGE_INTEGER size{}, start{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0 || size.QuadPart >= 4 * 1024 * 1024 ||
        !SetFilePointerEx(file, start, nullptr, FILE_BEGIN)) return false;
    out.resize(static_cast<size_t>(size.QuadPart));
    DWORD read = 0;
    return ReadFile(file, out.data(), static_cast<DWORD>(out.size()), &read, nullptr) && read == out.size();
}
static PrivateHandle OpenPinnedPrivateFile(const std::wstring& path) {
    PrivateHandle handle(CreateFileW(path.c_str(), GENERIC_READ | READ_CONTROL, FILE_SHARE_READ,
        nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (handle && PrivateObject(handle.h, false)) return handle;
    return PrivateHandle();
}

static bool WriteAll(const std::wstring& path, const Bytes& data) {
    { // Identical validated files need no write (a running image may be pinned).
        PrivateHandle existing = OpenPinnedPrivateFile(path);
        Bytes old;
        if (existing && ReadHandleBytes(existing.h, old) && old == data) return true;
    }
    // Explicit protected ACL and user owner for files too. Never truncate an
    // existing object before verifying its security, link count and file type.
    std::wstring sddl = L"O:" + g_userSidText +
        L"D:P(A;;FA;;;SY)(A;;FA;;;BA)(A;;FA;;;" + g_userSidText + L")";
    LocalDescriptor sd;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1,
                                                             &sd.p, nullptr)) return false;
    SECURITY_ATTRIBUTES sa{sizeof(sa), sd.p, FALSE};
    PrivateHandle file(CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE | READ_CONTROL,
        0, &sa, OPEN_ALWAYS, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (!file || !PrivateObject(file.h, false)) return false;
    LARGE_INTEGER start{};
    if (!SetFilePointerEx(file.h, start, nullptr, FILE_BEGIN) || !SetEndOfFile(file.h)) return false;
    DWORD written = 0;
    return WriteFile(file.h, data.data(), static_cast<DWORD>(data.size()), &written, nullptr) &&
        written == data.size() && FlushFileBuffers(file.h);
}


static int passed = 0, failed = 0;
static void Check(const char* name, bool ok) {
    std::cout << (ok ? "PASS " : "FAIL ") << name << std::endl;
    ok ? ++passed : ++failed;
}
int main() {
 try {
    Check("private storage initialized", InitializePrivateStorage());
    if (g_dir.empty() || !g_privateSd.p) return 1;
    Check("initialization does not create SID directory", GetFileAttributesW(g_dir.c_str()) == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND);
    Check("SID directory is inside managed storage", g_dir == g_storageRoot + L"\\" + g_userSidText);
    CreateDirectoryW(g_dir.c_str(), nullptr);
    Check("precreated unprotected SID root refused", !EnsurePrivateDirectory(g_dir));
    RemoveDirectoryW(g_dir.c_str());
    Check("private storage created lazily", EnsurePrivateDirectory(g_dir));
    Check("private storage reusable", EnsurePrivateDirectory(g_dir));
    std::wstring bad = g_dir + L"\\inherited-not-protected";
    CreateDirectoryW(bad.c_str(), nullptr);
    Check("precreated unprotected directory refused", !EnsurePrivateDirectory(bad));
    RemoveDirectoryW(bad.c_str());
    std::wstring link = g_dir + L"\\reparse";
    bool made = CreateSymbolicLinkW(link.c_str(), g_dir.c_str(), SYMBOLIC_LINK_FLAG_DIRECTORY | 2) ||
                CreateSymbolicLinkW(link.c_str(), g_dir.c_str(), SYMBOLIC_LINK_FLAG_DIRECTORY);
    Check("reparse fixture created", made);
    if (made) Check("directory reparse point refused", !EnsurePrivateDirectory(link));
    RemoveDirectoryW(link.c_str());
    std::wstring file = g_dir + L"\\fixture.bin";
    Bytes content{1,2,3,4};
    Check("protected file written", WriteAll(file, content));
    Check("protected identical file reused", WriteAll(file, content));
    {
      auto pin = OpenPinnedPrivateFile(file);
      Check("verified file pinned", bool(pin));
      PrivateHandle write(CreateFileW(file.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr));
      Check("write denied while pinned", !write);
      Check("delete denied while pinned", !DeleteFileW(file.c_str()));
      Bytes read;
      Check("pinned-handle bytes correct", pin && ReadHandleBytes(pin.h, read) && read == content);
    }
    std::wstring hard = g_dir + L"\\hardlink.bin";
    bool madeHard = CreateHardLinkW(hard.c_str(), file.c_str(), nullptr);
    Check("hardlink fixture created", madeHard);
    if (madeHard) {
      auto pin = OpenPinnedPrivateFile(file);
      Check("multiple-link file refused", !pin);
      Check("multiple-link file not overwritten", !WriteAll(file, Bytes{9}));
    }
    DeleteFileW(hard.c_str());
    // A real second local account verifies the DACL, not just its printed text.
    wchar_t account[64]; swprintf(account, 64, L"WhSec%lu", GetCurrentProcessId());
    GUID random{};
    if (FAILED(CoCreateGuid(&random))) return 2;
    wchar_t password[64];
    swprintf(password, 64, L"Wh!%08lx-%04x-%04x-qA7", random.Data1, random.Data2, random.Data3);
    USER_INFO_1 user{};
    user.usri1_name = account;
    user.usri1_password = password;
    user.usri1_priv = USER_PRIV_USER;
    user.usri1_flags = UF_SCRIPT | UF_DONT_EXPIRE_PASSWD;
    DWORD parameter = 0;
    NET_API_STATUS status = NetUserAdd(nullptr, 1, reinterpret_cast<LPBYTE>(&user), &parameter);
    bool added = status == NERR_Success;
    if (!added) std::cout << "NetUserAdd status=" << status << " parameter=" << parameter << std::endl;
    Check("second non-admin test account created", added);
    if (added) {
      {
        PrivateHandle token;
        bool logged = LogonUserW(account, L".", password, LOGON32_LOGON_NETWORK, LOGON32_PROVIDER_DEFAULT, &token.h);
        Check("second-user logon", logged);
        bool impersonated = logged && ImpersonateLoggedOnUser(token.h);
        if (impersonated) {
          std::wstring attack = g_dir + L"\\injected.dll";
          HANDLE injected = CreateFileW(attack.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_NEW, 0, nullptr);
          DWORD injectError = GetLastError();
          HANDLE overwrite = CreateFileW(file.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
          DWORD overwriteError = GetLastError();
          RevertToSelf();
          Check("other user cannot plant adjacent DLL", injected == INVALID_HANDLE_VALUE && injectError == ERROR_ACCESS_DENIED);
          Check("other user cannot modify private file", overwrite == INVALID_HANDLE_VALUE && overwriteError == ERROR_ACCESS_DENIED);
          if (injected != INVALID_HANDLE_VALUE) CloseHandle(injected);
          if (overwrite != INVALID_HANDLE_VALUE) CloseHandle(overwrite);
        } else Check("second-user impersonation", false);
      }
      Check("temporary account removed", NetUserDel(nullptr, account) == NERR_Success);
    }
    DeleteFileW(file.c_str());
    std::cout << "TOTAL " << passed << " passed, " << failed << " failed" << std::endl;
    return failed ? 1 : 0;
 } catch (...) { std::cout << "FAIL exception" << std::endl; return 2; }
}
