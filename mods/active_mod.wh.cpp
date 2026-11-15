// ==WindhawkMod==
// @id              iris
// @name            IS
// @description     Experimental unified 8102 Charms
// @version         0.6.8
// @author          AdmXP8
// @include         explorer.exe
// @compilerOptions -lgdi32 -luser32 -lshell32 -lole32 -luxtheme -ldwmapi -ldcomp -ld3d11 -ldxgi -ld2d1 -ldwrite -lwindowscodecs -luuid -lcomctl32 -loleaut32 -lshlwapi -lmsimg32 -lcrypt32 -ladvapi32 -lwbemuuid -ldxva2 -lpowrprof
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- panelColor: "0096BB"
  $name: Panel colour
- resultHighlightColor: ""
  $name: Result highlight colour
- animScalePct: 100
  $name: Animation speed
- flashColor: ""
  $name: Flash start colour
- flashDelayMs: 50
  $name: Delay before the colour starts fading
- followThemeContentFade: true
  $name: Follow current theme for content fade
- useThemeContentAnimation: false
  $name: Use current theme for content slide
- contentSlidePx: -1
  $name: Extra slide distance of the title and search box
- titleSlidePct: 40
  $name: Title slide distance
- contentGroupStagger: 0
  $name: Everywhere and search box stagger index
- maxResults: 8
  $name: Maximum number of app results
- showFilesRow: true
  $name: TESTTTT
- fileTemplate: "search-ms:displayname=Search%20Results&query={q}"
  $name: Command for files row and Enter without results
- webTemplate: ""
  $name: Optional web search row
- notificationTestSeconds: 0
  $name: Notifications test duration
- testHotkey: true
  $name: Test hotkeys

- startButton: custom
  $name: Start button
  $options:
  - custom: Own 8102-style Start button
  - windows: The real Windows Start button
- cornerSize: 2
  $name: Hot corner size (pixels)
- showDelay: 150
  $name: Open delay (ms)
- hideDelay: 300
  $name: Close delay (ms)
- hostWindow: chain
  $name: Window handed to Search / Settings / Start
  $options:
  - chain: default
  - foreground: The window that had focus when the charm was clicked
  - desktop: The desktop window
- debugLog: false
  $name: Debug log

*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <objbase.h>
#include <oleauto.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <msxml2.h>
#include <commctrl.h>
#include <shlobj.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <dwmapi.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dcomp.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <wincrypt.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <wbemcli.h>
#include <msctf.h>
#include <physicalmonitorenumerationapi.h>
#include <highlevelmonitorconfigurationapi.h>
#include <powrprof.h>
#include <wchar.h>
#include <wctype.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <utility>
#include <vector>

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

namespace Bar { static bool InvokeCharm(int id); }
namespace Pane {
static const int PANEL_W = 345, TITLE_X = 40, TITLE_Y = 30, TITLE_H = 36;
static const int LABEL_Y = 84, LABEL_H = 19;
static const int BOX_X = 40, BOX_Y = 117, BOX_W = 265, BOX_H = 32;
static const int EDIT_X = 42, EDIT_Y = 119, EDIT_W = 233, EDIT_H = 28;
static const int BTN_X = 275, BTN_W = 28;
static const int LIST_Y = 174, ROW_H = 60, ACTION_H = 40, ICON = 32;
static const wchar_t kClass[] = L"Win8UnifiedPaneRecreation";
static const wchar_t kEventName[] = L"Win8UnifiedSearchPane_Toggle";
enum { ID_EDIT = 100 };
enum State { HIDDEN, SHOWING, SHOWN, HIDING };

static CRITICAL_SECTION g_cs;
static std::wstring g_fileTpl, g_webTpl;
static COLORREF g_color = RGB(0, 150, 187);
static COLORREF g_flash = RGB(0, 0, 0);
static COLORREF g_resultColor = RGB(70, 23, 181);
static volatile LONG g_resultColorOn = 0;
static volatile LONG g_maxResults = 8, g_filesRow = 1, g_hotkey = 1;
static volatile LONG g_flashOn = 0, g_flashDelay = 50, g_scalePct = 100, g_contentPx = -1;
static volatile LONG g_titleSlidePct = 40, g_contentGroupStagger = 0, g_useThemeContent = 0, g_followThemeFade = 1;
static HANDLE g_evt = NULL, g_settingsEvt = NULL, g_thread = NULL, g_ready = NULL;
static DWORD g_tid = 0;

static std::wstring Lower(const wchar_t* s) {
    std::wstring r(s ? s : L"");
    for (auto& c : r) c = (wchar_t)towlower(c);
    return r;
}

static double NowMs() {
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return c.QuadPart * 1000.0 / (double)f.QuadPart;
}

static std::wstring UrlEncode(const std::wstring& s) {
    int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0, NULL, NULL);
    std::string u(n > 0 ? n : 0, '\0');
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), &u[0], n, NULL, NULL);
    std::wstring out;
    for (unsigned char c : u) {
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') || c == '-' || c == '_' || c == '.' || c == '~') {
            out += (wchar_t)c;
        } else {
            wchar_t t[8];
            _snwprintf(t, 7, L"%%%02X", c);
            t[7] = 0;
            out += t;
        }
    }
    return out;
}

static std::wstring Fill(std::wstring tpl, const std::wstring& q) {
    size_t p = tpl.find(L"{q}");
    if (p != std::wstring::npos) tpl.replace(p, 3, UrlEncode(q));
    return tpl;
}

static void Launch(const std::wstring& cmd) {
    const wchar_t prefix[] = L"shell:AppsFolder\\";
    if (_wcsnicmp(cmd.c_str(), prefix, wcslen(prefix)) == 0) {
        HINSTANCE r = ShellExecuteW(NULL, L"open", L"explorer.exe", cmd.c_str(), NULL, SW_SHOWNORMAL);
        if ((INT_PTR)r <= 32) Wh_Log(L"[search-pane] AppsFolder launch failed (%d)", (int)(INT_PTR)r);
        return;
    }
    if (cmd.compare(0, 3, L"::{") == 0 || cmd.compare(0, 6, L"shell:") == 0) {
        PIDLIST_ABSOLUTE pidl = NULL;
        if (SUCCEEDED(SHParseDisplayName(cmd.c_str(), NULL, &pidl, 0, NULL))) {
            SHELLEXECUTEINFOW si = {}; si.cbSize=sizeof(si);
            si.fMask=SEE_MASK_IDLIST; si.lpVerb=L"open"; si.lpIDList=pidl; si.nShow=SW_SHOWNORMAL;
            BOOL ok=ShellExecuteExW(&si); CoTaskMemFree(pidl);
            if (ok) return;
        }
    }
    HINSTANCE r = ShellExecuteW(NULL, L"open", cmd.c_str(), NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)r <= 32)
        Wh_Log(L"[search-pane] ShellExecute failed (%d) for %s", (int)(INT_PTR)r, cmd.c_str());
}

static COLORREF Mix(COLORREF a, COLORREF b, int pctB) {
    int r = (GetRValue(a) * (100 - pctB) + GetRValue(b) * pctB) / 100;
    int g = (GetGValue(a) * (100 - pctB) + GetGValue(b) * pctB) / 100;
    int bl = (GetBValue(a) * (100 - pctB) + GetBValue(b) * pctB) / 100;
    return RGB(r, g, bl);
}

static COLORREF MixF(COLORREF a, COLORREF b, double t) {
    t = std::max(0.0, std::min(1.0, t));
    return RGB((int)(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t + 0.5),
               (int)(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t + 0.5),
               (int)(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t + 0.5));
}

typedef HRESULT (WINAPI *Transform_t)(HTHEME, int, int, DWORD, TA_TRANSFORM*, DWORD, DWORD*);
typedef HRESULT (WINAPI *Timing_t)(HTHEME, int, TA_TIMINGFUNCTION*, DWORD, DWORD*);
typedef HRESULT (WINAPI *Prop_t)(HTHEME, int, int, int, void*, DWORD, DWORD*);
typedef HTHEME (WINAPI *OpenDpi_t)(HWND, LPCWSTR, UINT);
typedef HRESULT (WINAPI *Close_t)(HTHEME);

struct Bz { double v[4]; };
static const Bz kDefaultCurve = {{0.1, 0.9, 0.2, 1.0}};
static Bz g_bzSlide = kDefaultCurve, g_bzFade = kDefaultCurve;
static Bz g_bzContentFade = kDefaultCurve;
static double g_durContentFade = 170;
static Bz g_bzPanelShow = kDefaultCurve, g_bzPanelHide = kDefaultCurve;
static double g_durSlide = 1000, g_durFade = 170;
static double g_durPanelShow = 550, g_durPanelHide = 550;
static double g_stagger = 35, g_staggerCap = 333;

static double BezierY(const Bz& b, double t) {
    if (t <= 0) return 0;
    if (t >= 1) return 1;
    double lo = 0, hi = 1, s = 0;
    for (int i = 0; i < 24; i++) {
        s = (lo + hi) / 2;
        double u = 1 - s;
        double x = 3 * u * u * s * b.v[0] + 3 * u * s * s * b.v[2] + s * s * s;
        if (x < t) lo = s; else hi = s;
    }
    double u = 1 - s;
    return 3 * u * u * s * b.v[1] + 3 * u * s * s * b.v[3] + s * s * s;
}

static bool ReadBezier(Timing_t gtf, HTHEME ht, DWORD id, Bz& out) {
    DWORD b[16] = {};
    DWORD n = 0;
    if (FAILED(gtf(ht, (int)id, (TA_TIMINGFUNCTION*)b, sizeof(b), &n)) || b[0] != 1)
        return false;
    float f[4];
    memcpy(f, &b[1], sizeof(f));
    for (int i = 0; i < 4; i++) out.v[i] = f[i];
    return true;
}

static bool ReadThemeTransform(Transform_t gtr, Timing_t gtf, HTHEME animationTheme,
                               HTHEME timingTheme, int storyboard, DWORD index,
                               TA_TRANSFORM_TYPE expected, double& duration, Bz& curve) {
    DWORD buf[32] = {}; DWORD n = 0;
    HRESULT hr = gtr(animationTheme, storyboard, 1, index,
                     (TA_TRANSFORM*)buf, sizeof(buf), &n);
    if (FAILED(hr) || n < sizeof(TA_TRANSFORM)) return false;
    TA_TRANSFORM t; memcpy(&t, buf, sizeof(t));
    Bz c;
    if (t.eTransformType != expected || !t.dwDurationTime ||
        !ReadBezier(gtf, timingTheme, t.dwTimingFunctionId, c)) return false;
    duration = t.dwDurationTime; curve = c; return true;
}

// Only accept the observed kind of theme fade (0 -> 1, at time zero).
// These checks prevent interpreting an unrelated opacity transform as entrance.
// Even a matching shape is not proof that Win8 Search uses this Windows 11 ID.
static bool ReadCompatibleThemeFade(Transform_t gtr, Timing_t gtf, HTHEME ha,
                                    HTHEME ht, double& duration, Bz& curve) {
    DWORD data[32] = {}; DWORD size = 0;
    if (FAILED(gtr(ha,32,1,1,(TA_TRANSFORM*)data,sizeof(data),&size)) ||
        size < sizeof(TA_TRANSFORM_OPACITY)) return false;
    TA_TRANSFORM_OPACITY op; memcpy(&op,data,sizeof(op));
    if (op.header.eTransformType != TATT_OPACITY ||
        !(op.header.eFlags & TATF_HASINITIALVALUES) ||
        (op.header.eFlags & TATF_TARGETVALUES_USER) || op.header.dwStartTime != 0 ||
        op.header.dwDurationTime == 0 || op.header.dwDurationTime > 3000 ||
        !std::isfinite(op.rOpacity) || !std::isfinite(op.rInitialOpacity) ||
        std::abs(op.rOpacity - 1.0f) > 0.001f || std::abs(op.rInitialOpacity) > 0.001f) return false;
    Bz c;
    if (!ReadBezier(gtf,ht,op.header.dwTimingFunctionId,c)) return false;
    for (double x : c.v) if (!std::isfinite(x)) return false;
    if (c.v[0]<0 || c.v[0]>1 || c.v[2]<0 || c.v[2]>1 ||
        c.v[1]<0 || c.v[1]>1 || c.v[3]<0 || c.v[3]>1) return false;
    curve=c; duration=op.header.dwDurationTime; return true;
}

static void ReadThemeAnim(HWND hwnd) {
    g_bzSlide = g_bzFade = g_bzPanelShow = g_bzPanelHide = kDefaultCurve;
    g_durSlide = 1000; g_durFade = 170; g_durPanelShow = g_durPanelHide = 550;
    g_bzContentFade = kDefaultCurve; g_durContentFade = 170;
    g_stagger = 35; g_staggerCap = 333;
    HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
    if (!ux) return;
    auto openDpi = (OpenDpi_t)GetProcAddress(ux, "OpenThemeDataForDpi");
    auto close = (Close_t)GetProcAddress(ux, "CloseThemeData");
    auto gtr = (Transform_t)GetProcAddress(ux, "GetThemeAnimationTransform");
    auto gtf = (Timing_t)GetProcAddress(ux, "GetThemeTimingFunction");
    auto gprop = (Prop_t)GetProcAddress(ux, "GetThemeAnimationProperty");
    if (!close || !gtr || !gtf) {
        Wh_Log(L"[search-pane] theme animation exports missing; using defaults");
        return;
    }
    HTHEME ha = openDpi ? openDpi(NULL, L"animations", 96) : NULL;
    HTHEME ht = openDpi ? openDpi(NULL, L"timingfunction", 96) : NULL;
    if (!ha) ha = OpenThemeData(NULL, L"animations");
    if (!ht) ht = OpenThemeData(NULL, L"timingfunction");
    if (!ha) ha = OpenThemeData(hwnd, L"animations");
    if (!ht) ht = OpenThemeData(hwnd, L"timingfunction");
    bool content=false, fade=false, show=false, hide=false, contentFadeFromTheme=false;
    if (ha && ht) {
        if (g_useThemeContent) {
            content=ReadThemeTransform(gtr,gtf,ha,ht,32,0,TATT_TRANSLATE_2D,g_durSlide,g_bzSlide);
            fade=ReadThemeTransform(gtr,gtf,ha,ht,32,1,TATT_OPACITY,g_durFade,g_bzFade);
        }
        if (g_followThemeFade)
            contentFadeFromTheme=ReadCompatibleThemeFade(gtr,gtf,ha,ht,g_durContentFade,g_bzContentFade);
        show=ReadThemeTransform(gtr,gtf,ha,ht,84,0,TATT_TRANSLATE_2D,g_durPanelShow,g_bzPanelShow);
        hide=ReadThemeTransform(gtr,gtf,ha,ht,85,0,TATT_TRANSLATE_2D,g_durPanelHide,g_bzPanelHide);
    }
    if (ha && gprop) {
        DWORD v=0,n=0;
        if (SUCCEEDED(gprop(ha,32,1,2,&v,sizeof(v),&n)) && n>=sizeof(v) && v>0 && v<1000) g_stagger=v;
        v=0; n=0;
        if (SUCCEEDED(gprop(ha,32,1,3,&v,sizeof(v),&n)) && n>=sizeof(v) && v>0 && v<5000) g_staggerCap=v;
    }
    if (ha) close(ha); if (ht) close(ht);
    Wh_Log(L"[search-pane] theme: content32=%d %.0fms fade32=%d %.0fms panel-show84=%d %.0fms panel-hide85=%d %.0fms stagger=%.0f/%.0fms",
           (int)content,g_durSlide,(int)fade,g_durFade,(int)show,g_durPanelShow,(int)hide,g_durPanelHide,g_stagger,g_staggerCap);
    Wh_Log(L"[search-pane] content slide=%s; content fade=%s %.0fms curve=(%.3f,%.3f,%.3f,%.3f)",
           g_useThemeContent ? L"theme/experimental" : L"Win8.1 XAML",
           contentFadeFromTheme ? L"theme32" : L"Win8.1 fallback",
           g_durContentFade,g_bzContentFade.v[0],g_bzContentFade.v[1],g_bzContentFade.v[2],g_bzContentFade.v[3]);
}
static double ScaledDur(double ms) { return std::max(1.0, ms * (double)g_scalePct / 100.0); }
static double SlideDur() { return ScaledDur(g_durSlide); }
static double FadeDur() { return ScaledDur(g_durFade); }
static double ContentFadeDur() { return ScaledDur(g_durContentFade); }
static double PanelShowDur() { return ScaledDur(g_durPanelShow); }
static double HideDur() { return ScaledDur(g_durPanelHide); }
static double ElemDelay(int i) { return std::min(i * g_stagger, g_staggerCap) * (double)g_scalePct / 100.0; }

struct App { std::wstring name, lname, path, command; bool modern = false, setting = false, modernSetting = false; std::vector<BYTE> pidl; std::wstring activation, keywords; };
static std::vector<App> g_apps;
static DWORD g_appsTick = 0;
static bool g_appsScanned = false;
static HANDLE g_scanThread = NULL;
static HWND g_scanNotifyWindow = NULL;
static std::vector<App> g_stagedApps;
static std::map<std::wstring, HICON> g_iconCache;
static const UINT kAppsReadyMessage = WM_APP + 23;

static std::vector<App> g_modernSettings, g_stagedModernSettings;
static HANDLE g_modernThread=NULL;
static const UINT kModernReadyMessage=WM_APP+36;

static std::wstring XmlText(IXMLDOMNode* parent, const wchar_t* xpath) {
    if (!parent) return L"";
    IXMLDOMNode* n=NULL; BSTR query=SysAllocString(xpath); BSTR value=NULL;
    HRESULT hr=parent->selectSingleNode(query,&n); SysFreeString(query);
    std::wstring result;
    if (hr==S_OK && n && SUCCEEDED(n->get_text(&value)) && value) result.assign(value,SysStringLen(value));
    SysFreeString(value); if (n) n->Release(); return result;
}
static std::wstring ExpandSettingResource(const std::wstring& raw) {
    if (raw.empty() || raw[0]!=L'@') return raw;
    if (raw.size()>1 && raw[1]==L'@') {
        std::wstring out; size_t pos=1;
        while (pos<raw.size()) {
            size_t next=raw.find(L'@',pos+1);
            out+=ExpandSettingResource(raw.substr(pos,next==std::wstring::npos ? next : next-pos));
            out+=L' '; if (next==std::wstring::npos) break; pos=next;
        }
        return out;
    }
    wchar_t text[2048]={};
    HRESULT hr=SHLoadIndirectString(raw.c_str(),text,2048,NULL);
    if (FAILED(hr) && raw.size()>4 && raw.compare(0,2,L"@{")==0 && raw.back()==L'}') {
        size_t q=raw.find(L'?');
        if (q!=std::wstring::npos && q>2) {
            typedef LONG (WINAPI *GetFamilies)(PCWSTR,UINT32*,PWSTR*,UINT32*,PWSTR);
            auto fn=reinterpret_cast<GetFamilies>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"GetPackagesByPackageFamily"));
            if (fn) {
                std::wstring family=raw.substr(2,q-2); UINT32 count=0,length=0;
                if (fn(family.c_str(),&count,NULL,&length,NULL)==ERROR_INSUFFICIENT_BUFFER && count && count<1024 && length && length<262144) {
                    std::vector<PWSTR> names(count); std::vector<wchar_t> buffer(length);
                    if (fn(family.c_str(),&count,names.data(),&length,buffer.data())==ERROR_SUCCESS && count && names[0]) {
                        std::wstring full=L"@{"+std::wstring(names[0])+raw.substr(q);
                        hr=SHLoadIndirectString(full.c_str(),text,2048,NULL);
                    }
                }
            }
        }
    }
    return SUCCEEDED(hr) ? std::wstring(text) : L"";
}
static std::wstring XmlTranslated(IXMLDOMNode* node, const wchar_t* path) {
    return ExpandSettingResource(XmlText(node,path));
}
static std::wstring SafeSettingId(IXMLDOMNode* n, const wchar_t* leaf) {
    std::wstring modern=L"SettingIdentity/SettingPaths/Path/"+std::wstring(leaf);
    std::wstring old=L"SettingIdentity/"+std::wstring(leaf);
    std::wstring s=XmlTranslated(n,modern.c_str()); if (s.empty()) s=XmlTranslated(n,old.c_str());
    if (s.size()>256 || s.find_first_of(L"&=\r\n\t")!=std::wstring::npos) return L"";
    return s;
}
static DWORD WINAPI ModernSettingsWorker(LPVOID) {
    HRESULT co=CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);
    std::vector<App> out; IXMLDOMDocument* doc=NULL; CLSID clsid;
    HRESULT hr=SUCCEEDED(co) ? CLSIDFromProgID(L"Msxml2.FreeThreadedDOMDocument.6.0",&clsid) : co;
    if (FAILED(hr) && SUCCEEDED(co)) hr=CLSIDFromProgID(L"Msxml2.FreeThreadedDOMDocument",&clsid);
    if (SUCCEEDED(hr)) hr=CoCreateInstance(clsid,NULL,CLSCTX_INPROC_SERVER,__uuidof(IXMLDOMDocument),(void**)&doc);
    if (SUCCEEDED(hr) && doc) {
        doc->put_async(VARIANT_FALSE); doc->put_resolveExternals(VARIANT_FALSE); doc->put_validateOnParse(VARIANT_FALSE);
        wchar_t windir[MAX_PATH]={}; UINT n=GetWindowsDirectoryW(windir,MAX_PATH);
        const wchar_t* names[]={L"AllSystemSettings_{FDB289F3-FCFC-4702-8015-18926E996EC1}.xml",L"AllSystemSettings_{253E530E-387D-4BC2-959D-E6F86122E5F2}.xml"};
        bool loaded=false;
        for (auto name:names) if (n && n<MAX_PATH) {
            std::wstring file=std::wstring(windir)+L"\\ImmersiveControlPanel\\Settings\\"+name;
            VARIANT v; VariantInit(&v); v.vt=VT_BSTR; v.bstrVal=SysAllocString(file.c_str()); VARIANT_BOOL ok=VARIANT_FALSE;
            HRESULT r=doc->load(v,&ok); VariantClear(&v);
            if (SUCCEEDED(r) && ok==VARIANT_TRUE) {loaded=true; break;}
        }
        if (loaded) {
            IXMLDOMNode* root=NULL; BSTR xp=SysAllocString(L"PCSettings");
            doc->selectSingleNode(xp,&root); SysFreeString(xp);
            IXMLDOMNode* node=NULL; if (root) root->get_firstChild(&node);
            size_t count=0;
            while (node && count++<20000) {
                std::wstring page=SafeSettingId(node,L"PageID"), host=SafeSettingId(node,L"HostID");
                bool external=(_wcsicmp(host.c_str(),L"{12B1697E-D3A0-4DBC-B568-CCF64A3F934D}")==0 ||
                    _wcsicmp(host.c_str(),L"{7E0522FC-1AC4-41CA-AFD0-3610417A9C41}")==0 ||
                    _wcsicmp(host.c_str(),L"{6E6DDBCB-9C89-434B-A994-D5F22239523B}")==0);
                if (!page.empty() && !external) {
                    std::wstring name=XmlTranslated(node,L"SettingInformation/Description");
                    if (name.empty()) name=XmlTranslated(node,L"SettingInformation/Name");
                    if (!name.empty() && name.size()<512) {
                        App a; a.name=name; a.lname=Lower(name.c_str()); a.setting=true; a.modern=true; a.modernSetting=true;
                        a.keywords=Lower((XmlTranslated(node,L"SettingInformation/HighKeywords")+L" "+XmlTranslated(node,L"SettingInformation/LowKeywords")+L" "+XmlTranslated(node,L"SettingInformation/Keywords")).c_str());
                        a.activation=L"page="+page;
                        std::wstring id=SafeSettingId(node,L"SettingID"), group=SafeSettingId(node,L"GroupID");
                        if (!id.empty()) a.activation+=L"&target="+id; else if (!group.empty()) a.activation+=L"&group="+group;
                        a.activation+=L"&ActivationType=Search";
                        out.push_back(std::move(a));
                    }
                }
                IXMLDOMNode* next=NULL; node->get_nextSibling(&next); node->Release(); node=next;
            }
            if (node) node->Release(); if (root) root->Release();
        } else Wh_Log(L"[modern-settings] catalog XML not found or could not be loaded");
        doc->Release();
    } else Wh_Log(L"[modern-settings] MSXML unavailable hr=0x%08lx",(unsigned long)hr);
    Wh_Log(L"[modern-settings] catalog entries=%u",(unsigned)out.size());
    EnterCriticalSection(&g_cs); g_stagedModernSettings.swap(out); LeaveCriticalSection(&g_cs);
    if (SUCCEEDED(co)) CoUninitialize();
    PostMessageW(g_scanNotifyWindow,kModernReadyMessage,0,0);
    return 0;
}
static void FinishModernSettingsScan() {
    if (!g_modernThread) return;
    WaitForSingleObject(g_modernThread,INFINITE); CloseHandle(g_modernThread); g_modernThread=NULL;
    EnterCriticalSection(&g_cs); g_modernSettings.swap(g_stagedModernSettings); g_stagedModernSettings.clear(); LeaveCriticalSection(&g_cs);
}

static void ScanDir(const std::wstring& dir, std::vector<App>& out) {
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        const wchar_t* n = fd.cFileName;
        if (n[0] == L'.' && (!n[1] || (n[1] == L'.' && !n[2]))) continue;
        std::wstring p = dir + L"\\" + n;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) ScanDir(p, out);
        } else {
            size_t len = wcslen(n);
            if (len > 4 && _wcsicmp(n + len - 4, L".lnk") == 0) {
                App a;
                a.name.assign(n, len - 4);
                a.lname = Lower(a.name.c_str());
                a.path = p;
                out.push_back(std::move(a));
            }
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

// Enumerate Store/UWP/MSIX entries from the Windows AppsFolder. The AUMID
// identifies the installed app; no package-directory scanning is needed.
static size_t ScanModernApps(std::vector<App>& out) {
    IShellItem* folder = NULL;
    IEnumShellItems* items = NULL;
    HRESULT hr = SHCreateItemFromParsingName(L"shell:AppsFolder", NULL,
                                             __uuidof(IShellItem), (void**)&folder);
    if (SUCCEEDED(hr)) hr = folder->BindToHandler(NULL, BHID_EnumItems,
                                                   __uuidof(IEnumShellItems), (void**)&items);
    if (FAILED(hr) || !items) {
        Wh_Log(L"[search-pane] AppsFolder enumeration failed: 0x%08lx", (unsigned long)hr);
        if (items) items->Release();
        if (folder) folder->Release();
        return 0;
    }
    const PROPERTYKEY appIdKey = {{0x9f4c2855,0x9f79,0x4b39,{0xa8,0xd0,0xe1,0xd4,0x2d,0xe1,0xd5,0xf3}},5};
    size_t added = 0;
    IShellItem* item = NULL;
    ULONG fetched = 0;
    while (items->Next(1, &item, &fetched) == S_OK && fetched == 1) {
        PWSTR name = NULL, id = NULL;
        item->GetDisplayName(SIGDN_NORMALDISPLAY, &name);
        IShellItem2* item2 = NULL;
        if (SUCCEEDED(item->QueryInterface(__uuidof(IShellItem2), (void**)&item2))) {
            item2->GetString(appIdKey, &id);
            item2->Release();
        }
        if (!id || !*id) {
            CoTaskMemFree(id); id = NULL;
            item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &id);
        }
        if (name && *name && id && wcschr(id, L'!') && !wcschr(id, L'\\') && !wcschr(id, L'/')) {
            App a;
            a.name = name; a.lname = Lower(name);
            a.path = L"shell:AppsFolder\\" + std::wstring(id);
            a.modern = true;
            out.push_back(std::move(a));
            ++added;
        }
        CoTaskMemFree(id); CoTaskMemFree(name);
        item->Release(); item = NULL; fetched = 0;
    }
    items->Release(); folder->Release();
    return added;
}
static std::wstring ModernSettingsUri(const std::wstring& name) {
    std::wstring l=Lower(name.c_str());
    struct Entry { const wchar_t* key; const wchar_t* uri; };
    static const Entry entries[]={
        {L"game mode",L"ms-settings:gaming-gamemode"},{L"night light",L"ms-settings:nightlight"},{L"advanced display",L"ms-settings:display-advanced"},
        {L"graphics",L"ms-settings:display-advancedgraphics"},{L"display",L"ms-settings:display"},
        {L"taskbar",L"ms-settings:taskbar"},{L"lock screen",L"ms-settings:lockscreen"},
        {L"background",L"ms-settings:personalization-background"},{L"color",L"ms-settings:personalization-colors"},
        {L"theme",L"ms-settings:themes"},{L"personalization",L"ms-settings:personalization"},
        {L"default app",L"ms-settings:defaultapps"},{L"startup app",L"ms-settings:startupapps"},
        {L"installed app",L"ms-settings:appsfeatures"},{L"apps & features",L"ms-settings:appsfeatures"},
        {L"optional feature",L"ms-settings:optionalfeatures"},{L"uninstall",L"ms-settings:appsfeatures"},
        {L"wi-fi",L"ms-settings:network-wifi"},{L"wifi",L"ms-settings:network-wifi"},
        {L"ethernet",L"ms-settings:network-ethernet"},{L"vpn",L"ms-settings:network-vpn"},
        {L"proxy",L"ms-settings:network-proxy"},{L"hotspot",L"ms-settings:network-mobilehotspot"},
        {L"airplane",L"ms-settings:network-airplanemode"},{L"network",L"ms-settings:network-status"},
        {L"bluetooth",L"ms-settings:bluetooth"},{L"printer",L"ms-settings:printers"},
        {L"touchpad",L"ms-settings:devices-touchpad"},{L"mouse",L"ms-settings:mousetouchpad"},
        {L"typing",L"ms-settings:typing"},{L"camera",L"ms-settings:privacy-webcam"},
        {L"microphone",L"ms-settings:privacy-microphone"},{L"location",L"ms-settings:privacy-location"},
        {L"privacy",L"ms-settings:privacy"},{L"windows update",L"ms-settings:windowsupdate"},
        {L"update",L"ms-settings:windowsupdate"},{L"sound",L"ms-settings:sound"},
        {L"volume",L"ms-settings:sound"},{L"notification",L"ms-settings:notifications"},
        {L"battery",L"ms-settings:powersleep"},{L"power",L"ms-settings:powersleep"},
        {L"storage",L"ms-settings:storagesense"},{L"region",L"ms-settings:regionformatting"},
        {L"language",L"ms-settings:regionlanguage"},{L"time",L"ms-settings:dateandtime"},
        {L"sign-in",L"ms-settings:signinoptions"},{L"account",L"ms-settings:accounts"},
        {L"activation",L"ms-settings:activation"},{L"recovery",L"ms-settings:recovery"},
        {L"about",L"ms-settings:about"},{L"accessibility",L"ms-settings:easeofaccess"},
        {L"clipboard",L"ms-settings:clipboard"},{L"multitasking",L"ms-settings:multitasking"}
    };
    for (const auto& e:entries) if (l.find(e.key)!=std::wstring::npos) return e.uri;
    return L"ms-settings:";
}

static size_t ScanSettingsFolder(const wchar_t* parsingName, std::vector<App>& out, bool modernSettings=false) {
    IShellItem* folder=NULL; IEnumShellItems* items=NULL;
    HRESULT hr=SHCreateItemFromParsingName(parsingName,NULL,__uuidof(IShellItem),(void**)&folder);
    if (SUCCEEDED(hr)) hr=folder->BindToHandler(NULL,BHID_EnumItems,__uuidof(IEnumShellItems),(void**)&items);
    size_t n=0;
    if (SUCCEEDED(hr) && items) {
        IShellItem* item=NULL; ULONG got=0;
        while (items->Next(1,&item,&got)==S_OK && got==1) {
            PWSTR display=NULL, path=NULL;
            item->GetDisplayName(SIGDN_NORMALDISPLAY,&display);
            item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING,&path);
            if (display && *display && path && *path) {
                App a; a.name=display; a.lname=Lower(display); a.path=path; a.setting=true;
                PIDLIST_ABSOLUTE absolute=NULL;
                HRESULT pidlHr=SHGetIDListFromObject(item,&absolute);
                if (SUCCEEDED(pidlHr) && absolute) {
                    UINT cb=ILGetSize(absolute);
                    if (cb>=sizeof(USHORT) && cb<=1024*1024) {
                        const BYTE* bytes=reinterpret_cast<const BYTE*>(absolute);
                        a.pidl.assign(bytes,bytes+cb);
                    }
                    CoTaskMemFree(absolute);
                } else {
                    Wh_Log(L"[settings-pidl] get PIDL failed hr=0x%08lx name=%s", (unsigned long)pidlHr, display);
                    CoTaskMemFree(absolute);
                }
                if (modernSettings) a.command=ModernSettingsUri(a.name);
                IShellItem2* item2=NULL; PWSTR target=NULL;
                const PROPERTYKEY key={{0xb9b4b3fc,0x2b51,0x4a42,{0xb5,0xd8,0x32,0x41,0x46,0xaf,0xcf,0x25}},2};
                if (SUCCEEDED(item->QueryInterface(__uuidof(IShellItem2),(void**)&item2))) {
                    if (SUCCEEDED(item2->GetString(key,&target)) && target && _wcsnicmp(target,L"ms-settings:",12)==0 && wcslen(target)<512 && !wcspbrk(target,L" \t\r\n\"")) a.command=target;
                    CoTaskMemFree(target); item2->Release();
                }
                a.modernSetting=modernSettings || (!a.command.empty() && _wcsnicmp(a.command.c_str(),L"ms-settings:",12)==0);
                out.push_back(std::move(a)); ++n;
            }
            CoTaskMemFree(display); CoTaskMemFree(path); item->Release(); item=NULL; got=0;
        }
    }
    if (items) items->Release(); if (folder) folder->Release();
    return n;
}

static DWORD WINAPI AppScanWorker(LPVOID) {
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    std::vector<App> results;
    App pc; pc.name = L"This PC"; pc.lname = Lower(pc.name.c_str());
    pc.path = L"shell:MyComputerFolder"; results.push_back(std::move(pc));
    wchar_t buf[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_COMMON_PROGRAMS, NULL, 0, buf))) ScanDir(buf, results);
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_PROGRAMS, NULL, 0, buf))) ScanDir(buf, results);
    size_t modern = SUCCEEDED(com) ? ScanModernApps(results) : 0;
    size_t settings = 0;
    if (SUCCEEDED(com)) {
        settings += ScanSettingsFolder(L"shell:ControlPanelFolder", results);
        settings += ScanSettingsFolder(L"shell:::{ED7BA470-8E54-465E-825C-99712043E01C}", results);
        settings += ScanSettingsFolder(L"shell:::{82E749ED-B971-4550-BAF7-06AA2BF7E836}", results, true);
    }
    Wh_Log(L"[search-pane] enumerated %u shell settings", (unsigned)settings);
    EnterCriticalSection(&g_cs);
    g_stagedApps.swap(results);
    LeaveCriticalSection(&g_cs);
    Wh_Log(L"[search-pane] app scan finished: %u modern apps", (unsigned)modern);
    PostMessageW(g_scanNotifyWindow, kAppsReadyMessage, 0, 0);
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}
static void RefreshApps() {
    DWORD now = GetTickCount();
    if (g_scanThread || (g_appsScanned && now - g_appsTick < 30000)) return;
    g_scanThread = CreateThread(NULL, 0, AppScanWorker, NULL, 0, NULL);
    if (!g_scanThread) Wh_Log(L"[search-pane] app scan thread failed: %lu", GetLastError());
}
static void ClearIconCache() {
    for (auto& p : g_iconCache) if (p.second) DestroyIcon(p.second);
    g_iconCache.clear();
}
static void FinishAppScan() {
    if (!g_scanThread) return;
    WaitForSingleObject(g_scanThread, INFINITE);
    CloseHandle(g_scanThread); g_scanThread = NULL;
    EnterCriticalSection(&g_cs);
    g_apps.swap(g_stagedApps);
    g_stagedApps.clear();
    LeaveCriticalSection(&g_cs);
    ClearIconCache();
    g_appsTick = GetTickCount();
    g_appsScanned = true;
}

static HICON ImageListIcon(const std::wstring& path, bool isShellItem) {
    PIDLIST_ABSOLUTE pidl = NULL;
    if (isShellItem && FAILED(SHParseDisplayName(path.c_str(), NULL, &pidl, 0, NULL))) return NULL;
    SHFILEINFOW info = {};
    UINT flags = SHGFI_SYSICONINDEX | SHGFI_LARGEICON | (isShellItem ? SHGFI_PIDL : 0);
    HIMAGELIST list = (HIMAGELIST)SHGetFileInfoW(isShellItem ? (LPCWSTR)pidl : path.c_str(),
                                                  0, &info, sizeof(info), flags);
    if (pidl) CoTaskMemFree(pidl);
    return list ? ImageList_GetIcon(list, info.iIcon, ILD_NORMAL) : NULL;
}
static HICON ModernImageFactoryIcon(const std::wstring& path) {
    IShellItemImageFactory* factory = NULL;
    HRESULT hr = SHCreateItemFromParsingName(path.c_str(), NULL,
                     __uuidof(IShellItemImageFactory), (void**)&factory);
    if (FAILED(hr) || !factory) return NULL;
    SIZE size = {32, 32}; HBITMAP bitmap = NULL;
    hr = factory->GetImage(size, (SIIGBF)(SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK), &bitmap);
    factory->Release();
    if (FAILED(hr) || !bitmap) return NULL;
    BITMAP bm = {};
    HICON icon = NULL;
    if (GetObjectW(bitmap, sizeof(bm), &bm) && bm.bmWidth > 0 && bm.bmHeight > 0) {
        HBITMAP mask = CreateBitmap(bm.bmWidth, bm.bmHeight, 1, 1, NULL);
        if (mask) {
            ICONINFO ii = {}; ii.fIcon = TRUE; ii.hbmColor = bitmap; ii.hbmMask = mask;
            icon = CreateIconIndirect(&ii);
            DeleteObject(mask);
        }
    }
    DeleteObject(bitmap);
    return icon;
}
static HICON GetAppIcon(const std::wstring& path, bool modern) {
    auto it = g_iconCache.find(path);
    if (it != g_iconCache.end()) return it->second ? CopyIcon(it->second) : NULL;
    HICON icon = modern ? ModernImageFactoryIcon(path) : NULL;
    if (!icon) icon = ImageListIcon(path, modern);
    g_iconCache[path] = icon;
    return icon ? CopyIcon(icon) : NULL;
}

static int Score(const std::wstring& l, const std::wstring& q) {
    size_t p = l.find(q);
    if (p == std::wstring::npos) return -1;
    if (p == 0) return 0;
    wchar_t c = l[p - 1];
    return (c == L' ' || c == L'-' || c == L'_' || c == L'.') ? 1 : 2;
}

struct Row { std::wstring text, cmd, path; HICON icon = NULL; bool action = false, setting = false, file = false, modernSetting = false; std::vector<BYTE> pidl; std::wstring activation; };
struct AnimVals {
    COLORREF bg = 0, txt = 0;
    int dx[3] = {0, 0, 0};
    bool operator==(const AnimVals& o) const {
        return bg == o.bg && txt == o.txt && dx[0] == o.dx[0] && dx[1] == o.dx[1] && dx[2] == o.dx[2];
    }
};

enum PanelMode { MODE_SEARCH, MODE_SETTINGS, MODE_DEVICES };
static PanelMode p_mode = MODE_SEARCH;
static HWND p_wnd = NULL, p_edit = NULL;
static PVOID volatile p_previousWindow = NULL;
static HWND ExternalForeground(HWND fg) {
    HWND root=fg ? GetAncestor(fg,GA_ROOT) : NULL;
    if (root == p_wnd) return (HWND)InterlockedCompareExchangePointer(&p_previousWindow,NULL,NULL);
    return root ? root : fg;
}
static void RememberExternalForeground() {
    HWND fg=GetForegroundWindow(); HWND root=fg ? GetAncestor(fg,GA_ROOT) : NULL;
    if(root && root!=p_wnd) InterlockedExchangePointer(&p_previousWindow,root);
}
static const UINT kNativeDismissMessage=WM_APP+42;
static const UINT kDevicesOpenMessage=WM_APP+45;
static int devPage=0,devHover=-1,devDown=-1,devSelected=-1;
static int devPressed=-1, devPending=-1;
static bool devPressHeld=false, devReturning=false;
static double devPressStart=0;
static const UINT_PTR kDevicePressTimer=9217, kDeviceSwitchPhaseTimer=9218;
static bool p_deviceSwitchPending=false;
static PanelMode p_deviceSwitchTarget=MODE_SEARCH;
static void CancelDevicePress();
static const UINT_PTR kSwitchTimer=9197, kSettingPressTimer=9198;
static const UINT_PTR kVolumeCloseTimer=9199, kVolumePollTimer=9200;
static bool RequestPanel(PanelMode mode);
static void DismissForNative();
static void RequestSettingsViaBar();
static WNDPROC p_editProc = NULL;
static State p_state = HIDDEN;
static bool p_animating = false;
static UINT p_dpi = 96;
static int p_xFrom = 0, p_xTo = 0, p_y = 0, p_h = 0, p_editX = 0, p_editY = 0;
static int p_editDx = 0, p_hideFromX = 0, p_currentX = 0;
static double p_animStart = 0, p_graceUntil = 0;
static std::vector<Row> p_rows;
static unsigned long long p_rowsRevision = 0;
static int p_sel = -1, p_hover = -1;
static int p_scroll = 0, p_wheelRemainder = 0, p_dragStartY = 0, p_dragStartScroll = 0;
static bool p_scrollHover = false, p_scrollDrag = false;
static int p_scrollArrowDir = 0;
static bool p_scrollArrowInside = false;
static const UINT_PTR kScrollArrowTimer = 9195;
static std::wstring p_scrollQuery;
static int p_scrollScope = -1;
static int p_pressed = -1, p_pressButton = 0;
static bool p_mouseDown = false;
static double p_pressStart = 0;
static const UINT_PTR kPressTimer = 9191, kEditRestoreTimer = 9193, kContextApplyTimer = 9194;
static bool p_editRestorePending = false, p_editRegionHidden = false, p_editHiddenForFlyout = false;
static void PrefetchContextRows();
static void PrefetchContextRow(int i);
static void ClearQueuedContextPrefetch();
static void ResetPress();
static int p_scope = 0, p_scopeHover = -1;
static bool p_scopeOpen = false, p_shellMenuOpen = false;
static IContextMenu2* p_shellMenu2 = NULL;
static IContextMenu3* p_shellMenu3 = NULL;
enum ContextAction { CONTEXT_SHELL, CONTEXT_OPEN, CONTEXT_RUNAS, CONTEXT_LOCATION, CONTEXT_COPY, CONTEXT_APPS_SETTINGS, EDIT_UNDO, EDIT_CUT, EDIT_COPY, EDIT_PASTE, EDIT_DELETE, EDIT_SELECT_ALL };
struct ContextCommand { std::wstring label; ContextAction action; UINT shellId; std::wstring nativeLabel, nativeVerb; };
struct NativeCommand { std::wstring label, verb; UINT id; };
static std::vector<ContextCommand> p_contextCommands;
static std::wstring p_contextPath;
static bool p_contextOpen = false, p_contextResultsPending = false, p_contextIsEdit = false;
static const UINT kContextResultsMessage = WM_APP + 25;
static int p_contextHover = -1, p_contextX=0, p_contextY=0, p_contextW=0, p_contextH=0;
static const int CONTEXT_SURFACE_W=260, CONTEXT_SURFACE_H=344;
static void CloseContextMenu();
static void ExecuteContext(int index);
static void ShowEditContextMenu(POINT pt);

static const wchar_t* kScopeNames[] = {L"Everywhere", L"Settings", L"Files", L"Web images", L"Web videos"};
static const int SCOPE_X = 18, SCOPE_Y = 112, SCOPE_W = 310, SCOPE_H = 224;
static const int SCOPE_TOP = 12, SCOPE_ITEM_H = 40;
static HFONT p_fTitle = NULL, p_fLabel = NULL, p_fEdit = NULL, p_fRow = NULL;
static HBRUSH p_bRest = NULL, p_bWhite = NULL;
static COLORREF p_rest = RGB(204, 234, 241);
static UINT p_resDpi = 0;
static COLORREF p_resColor = 0;
static HDC p_mem = NULL;
static HBITMAP p_bmp = NULL, p_oldBmp = NULL;
static int p_bw = 0, p_bh = 0;
static AnimVals p_last;
static bool p_bufferDirty = true;
static bool p_hasFrame = false;
static HANDLE p_frameTimer = NULL;
static LONGLONG p_lastFrameDeadline = 0;
static bool c_refreshPosted = false;
static const UINT kRefreshMessage = WM_APP + 22;

struct IndexedFile { std::wstring name, path; };
static HANDLE g_indexWake = NULL, g_indexQuit = NULL, g_indexThread = NULL;
static std::wstring g_indexRequest;
static unsigned long long g_indexGeneration = 0, g_indexStagedGeneration = 0;
static bool g_indexStagedReady = false;
static std::vector<IndexedFile> g_indexStaged;
static std::vector<IndexedFile> p_indexFiles;
static std::wstring p_indexQuery, p_requestedQuery;
static const UINT kIndexReadyMessage = WM_APP + 24;
static const UINT_PTR kIndexTimer = 9192;

static HRESULT AutoCall(IDispatch* object, const wchar_t* name, WORD flags,
                        VARIANT* args, UINT count, VARIANT* result = NULL) {
    if (!object) return E_POINTER;
    DISPID id; LPOLESTR n = (LPOLESTR)name;
    HRESULT hr = object->GetIDsOfNames(IID_NULL, &n, 1, LOCALE_USER_DEFAULT, &id);
    if (FAILED(hr)) return hr;
    DISPID put = DISPID_PROPERTYPUT;
    DISPPARAMS dp = {args, (flags & DISPATCH_PROPERTYPUT) ? &put : NULL, count,
                     (flags & DISPATCH_PROPERTYPUT) ? 1u : 0u};
    EXCEPINFO ex = {}; UINT argError = 0;
    VARIANT tmp; VariantInit(&tmp);
    hr = object->Invoke(id, IID_NULL, LOCALE_USER_DEFAULT, flags, &dp, result ? result : &tmp, &ex, &argError);
    if (!result) VariantClear(&tmp);
    SysFreeString(ex.bstrSource); SysFreeString(ex.bstrDescription); SysFreeString(ex.bstrHelpFile);
    return hr;
}
static VARIANT StrVariant(const std::wstring& value) {
    VARIANT v; VariantInit(&v); v.vt=VT_BSTR; v.bstrVal=SysAllocStringLen(value.data(), (UINT)value.size()); return v;
}
static HRESULT AutoStringCall(IDispatch* obj, const wchar_t* name, WORD flags, const std::wstring& str, VARIANT* out = NULL) {
    VARIANT v=StrVariant(str); if (!v.bstrVal) return E_OUTOFMEMORY;
    HRESULT hr=AutoCall(obj,name,flags,&v,1,out); VariantClear(&v); return hr;
}
static std::wstring SqlLikeLiteral(const std::wstring& q, bool wildcards) {
    std::wstring s;
    for (wchar_t c : q) {
        if (c == L'\'') s += L"''";
        else if (wildcards && c == L'*') s += L"%";
        else if (wildcards && c == L'?') s += L"_";
        else if (c == L'%') s += L"[%]";
        else if (c == L'_') s += L"[_]";
        else if (c == L'[') s += L"[[]";
        else if (c >= 32) s += c;
    }
    return s;
}
static bool VariantString(const VARIANT& v, std::wstring& out) {
    if (v.vt == VT_BSTR && v.bstrVal) { out.assign(v.bstrVal, SysStringLen(v.bstrVal)); return true; }
    return false;
}
static bool AdoField(IDispatch* fields, LONG index, std::wstring& out) {
    VARIANT arg; VariantInit(&arg); arg.vt=VT_I4; arg.lVal=index;
    VARIANT field; VariantInit(&field);
    HRESULT hr=AutoCall(fields,L"Item",DISPATCH_PROPERTYGET,&arg,1,&field);
    if (FAILED(hr) || field.vt != VT_DISPATCH || !field.pdispVal) { VariantClear(&field); return false; }
    VARIANT value; VariantInit(&value);
    hr=AutoCall(field.pdispVal,L"Value",DISPATCH_PROPERTYGET,NULL,0,&value);
    bool ok=SUCCEEDED(hr) && VariantString(value,out);
    VariantClear(&value); VariantClear(&field); return ok;
}
static HRESULT QueryIndexFiles(const std::wstring& query, std::vector<IndexedFile>& out) {
    CLSID clsid; HRESULT hr=CLSIDFromProgID(L"ADODB.Connection", &clsid);
    IDispatch* connection = NULL;
    if (SUCCEEDED(hr)) hr=CoCreateInstance(clsid,NULL,CLSCTX_INPROC_SERVER,IID_IDispatch,(void**)&connection);
    if (FAILED(hr)) return hr;
    VARIANT timeout; VariantInit(&timeout); timeout.vt=VT_I4; timeout.lVal=4;
    AutoCall(connection,L"ConnectionTimeout",DISPATCH_PROPERTYPUT,&timeout,1);
    AutoCall(connection,L"CommandTimeout",DISPATCH_PROPERTYPUT,&timeout,1);
    hr=AutoStringCall(connection,L"Open",DISPATCH_METHOD,L"Provider=Search.CollatorDSO.1;Extended Properties='Application=Windows';");
    if (SUCCEEDED(hr)) {
        bool wild=query.find_first_of(L"*?")!=std::wstring::npos;
        std::wstring pattern=SqlLikeLiteral(query,wild);
        if (!wild) pattern=L"%"+pattern+L"%";
        std::wstring sql=L"SELECT TOP 200 System.ItemNameDisplay, System.ItemPathDisplay FROM SystemIndex WHERE System.Search.Store='FILE' AND System.FileName LIKE '" + pattern + L"' AND System.ItemType != '.settingcontent-ms' ORDER BY System.ItemNameDisplay ASC";
        VARIANT records; VariantInit(&records);
        hr=AutoStringCall(connection,L"Execute",DISPATCH_METHOD,sql,&records);
        if (SUCCEEDED(hr) && records.vt == VT_DISPATCH && records.pdispVal) {
            IDispatch* rs=records.pdispVal;
            VARIANT fields; VariantInit(&fields);
            hr=AutoCall(rs,L"Fields",DISPATCH_PROPERTYGET,NULL,0,&fields);
            if (SUCCEEDED(hr) && fields.vt == VT_DISPATCH && fields.pdispVal) {
                for (int n=0; n<200 && WaitForSingleObject(g_indexQuit,0)!=WAIT_OBJECT_0; ++n) {
                    VARIANT eof; VariantInit(&eof);
                    HRESULT eh=AutoCall(rs,L"EOF",DISPATCH_PROPERTYGET,NULL,0,&eof);
                    bool atEnd=FAILED(eh) || eof.vt != VT_BOOL || eof.boolVal != VARIANT_FALSE;
                    VariantClear(&eof); if (atEnd) break;
                    IndexedFile file;
                    if (AdoField(fields.pdispVal,0,file.name) && AdoField(fields.pdispVal,1,file.path) &&
                        !file.name.empty() && !file.path.empty()) out.push_back(std::move(file));
                    if (FAILED(AutoCall(rs,L"MoveNext",DISPATCH_METHOD,NULL,0))) break;
                }
            }
            VariantClear(&fields);
            AutoCall(rs,L"Close",DISPATCH_METHOD,NULL,0);
        } else if (SUCCEEDED(hr)) hr=E_NOINTERFACE;
        VariantClear(&records);
        AutoCall(connection,L"Close",DISPATCH_METHOD,NULL,0);
    }
    connection->Release();
    return hr;
}
static bool IsDrivePath(const std::wstring& q) {
    return q.size()>=3 && ((q[0]>=L'A'&&q[0]<=L'Z') || (q[0]>=L'a'&&q[0]<=L'z')) && q[1]==L':' && (q[2]==L'\\' || q[2]==L'/');
}
static void AppendFoundPath(const std::wstring& path, std::vector<IndexedFile>& out) {
    DWORD attr=GetFileAttributesW(path.c_str());
    if (attr==INVALID_FILE_ATTRIBUTES) return;
    size_t pos=path.find_last_of(L"\\/");
    std::wstring name=pos==std::wstring::npos ? path : path.substr(pos+1);
    if (name.empty()) name=path;
    std::wstring low=Lower(path.c_str());
    for (const auto& e:out) if (Lower(e.path.c_str())==low) return;
    out.push_back({name,path});
}
static void QueryExactPaths(const std::wstring& q, std::vector<IndexedFile>& out) {
    if (q.empty() || q.size()>32000) return;
    if (IsDrivePath(q)) {
        std::wstring path=q; std::replace(path.begin(),path.end(),L'/',L'\\');
        if (path.find_first_of(L"*?")==std::wstring::npos) AppendFoundPath(path,out);
        size_t sep=path.find_last_of(L'\\');
        if (sep==std::wstring::npos) return;
        std::wstring dir=path.substr(0,sep+1), prefix=path.substr(sep+1);
        std::wstring pattern=dir+prefix;
        if (prefix.find_first_of(L"*?")==std::wstring::npos) pattern+=L"*";
        WIN32_FIND_DATAW fd={}; HANDLE find=FindFirstFileW(pattern.c_str(),&fd);
        if (find==INVALID_HANDLE_VALUE) return;
        do {
            if (out.size()>=200 || WaitForSingleObject(g_indexQuit,0)==WAIT_OBJECT_0) break;
            if (wcscmp(fd.cFileName,L".")==0 || wcscmp(fd.cFileName,L"..")==0) continue;
            std::wstring candidate=dir+fd.cFileName, low=Lower(candidate.c_str());
            bool dup=false; for (const auto& e:out) if (Lower(e.path.c_str())==low) { dup=true; break; }
            if (!dup) out.push_back({fd.cFileName,candidate});
        } while (FindNextFileW(find,&fd));
        FindClose(find); return;
    }
    if (q.find(L'.')==std::wstring::npos || q.find_first_of(L"\\/:*?\"<>|")!=std::wstring::npos || q==L"." || q==L"..") return;
    wchar_t dirs[2][MAX_PATH]={};
    UINT len[2]={GetSystemDirectoryW(dirs[0],MAX_PATH),GetWindowsDirectoryW(dirs[1],MAX_PATH)};
    for (int i=0;i<2;++i) if (len[i] && len[i]<MAX_PATH) AppendFoundPath(std::wstring(dirs[i])+L"\\"+q,out);
}

static DWORD WINAPI IndexWorker(LPVOID) {
    HRESULT init=CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);
    HANDLE events[2]={g_indexQuit,g_indexWake};
    while (WaitForMultipleObjects(2,events,FALSE,INFINITE)==WAIT_OBJECT_0+1) {
        std::wstring query; unsigned long long generation;
        EnterCriticalSection(&g_cs); query=g_indexRequest; generation=g_indexGeneration; LeaveCriticalSection(&g_cs);
        std::vector<IndexedFile> files;
        if (!query.empty()) QueryExactPaths(query,files);
        if (!files.empty() && !IsDrivePath(query)) {
            bool partial=false;
            EnterCriticalSection(&g_cs);
            if (generation==g_indexGeneration) {
                g_indexStaged=files; g_indexStagedGeneration=generation; g_indexStagedReady=true; partial=true;
            }
            LeaveCriticalSection(&g_cs);
            if (partial) PostMessageW(g_scanNotifyWindow,kIndexReadyMessage,0,0);
        }
        HRESULT hr=S_OK;
        if (!query.empty() && !IsDrivePath(query)) hr=SUCCEEDED(init) ? QueryIndexFiles(query,files) : init;
        if (FAILED(hr)) Wh_Log(L"[search-pane] Windows Search query failed: 0x%08lx",(unsigned long)hr);
        bool publish=false;
        EnterCriticalSection(&g_cs);
        if (generation==g_indexGeneration) { g_indexStaged.swap(files); g_indexStagedGeneration=generation; g_indexStagedReady=true; publish=true; }
        LeaveCriticalSection(&g_cs);
        if (publish) PostMessageW(g_scanNotifyWindow,kIndexReadyMessage,0,0);
    }
    if (SUCCEEDED(init)) CoUninitialize();
    return 0;
}
static void QueueIndexQuery(const std::wstring& q) {
    if (q==p_requestedQuery) return;
    p_requestedQuery=q; p_indexFiles.clear(); p_indexQuery.clear();
    EnterCriticalSection(&g_cs); g_indexRequest=q; ++g_indexGeneration; LeaveCriticalSection(&g_cs);
    if (p_wnd) KillTimer(p_wnd,kIndexTimer);
    if (!q.empty() && g_indexWake && p_wnd) SetTimer(p_wnd,kIndexTimer,200,NULL);
}
static void AcceptIndexResults() {
    EnterCriticalSection(&g_cs);
    if (g_indexStagedReady && g_indexStagedGeneration == g_indexGeneration && g_indexRequest == p_requestedQuery) {
        p_indexFiles.swap(g_indexStaged); p_indexQuery=g_indexRequest;
        g_indexStaged.clear(); g_indexStagedReady=false;
    }
    LeaveCriticalSection(&g_cs);
}

static int S(int v) { return MulDiv(v, (int)p_dpi, 96); }
static int RowHeight(int index) { return S(p_rows[index].action ? ACTION_H : ROW_H); }
static int RowTop(int index) {
    int y = 0;
    for (int i = 0; i < index; ++i) {
        if (p_rows[i].action && i > 0 && !p_rows[i-1].action) y += S(20);
        y += RowHeight(i);
    }
    if (p_rows[index].action && index > 0 && !p_rows[index-1].action) y += S(20);
    return y;
}
static int ScrollViewport() { return std::max(0, p_h-S(LIST_Y)); }
static int ScrollContentHeight() {
    return p_rows.empty() ? 0 : RowTop((int)p_rows.size()-1)+RowHeight((int)p_rows.size()-1);
}
static int ScrollMax() { return std::max(0, ScrollContentHeight()-ScrollViewport()); }
struct ScrollGeometry { int track, thumb, offset, travel, button; };
static ScrollGeometry GetScrollGeometry() {
    ScrollGeometry g = {}; g.track=ScrollViewport();
    int content=ScrollContentHeight();
    if (g.track <= 0 || content <= g.track) return g;
    bool expanded=p_scrollHover || p_scrollDrag || p_scrollArrowDir!=0;
    if (expanded && g.track>=2*S(16)+S(30)) g.button=S(16);
    int available=std::max(0,g.track-2*g.button);
    g.thumb=std::min(available,std::max(S(30),(int)((long long)available*g.track/content)));
    g.travel=available-g.thumb;
    int max=ScrollMax();
    g.offset=g.button+(max ? (int)((long long)p_scroll*g.travel/max) : 0);
    return g;
}
static void InvalidatePane() {
    p_bufferDirty = true;
    if (p_wnd && !c_refreshPosted) {
        c_refreshPosted = true;
        if (!PostMessageW(p_wnd, kRefreshMessage, 0, 0)) c_refreshPosted = false;
    }
}
static void ClearRows() {
    CloseContextMenu();
    ++p_rowsRevision;
    ResetPress();
    for (auto& r : p_rows) if (r.icon) DestroyIcon(r.icon);
    p_rows.clear();
    p_sel = p_hover = -1;
    p_bufferDirty = true;
}
static void FreeResources() {
    HFONT* fs[] = {&p_fTitle, &p_fLabel, &p_fEdit, &p_fRow};
    for (HFONT* f : fs) if (*f) { DeleteObject(*f); *f = NULL; }
    HBRUSH* bs[] = {&p_bRest, &p_bWhite};
    for (HBRUSH* b : bs) if (*b) { DeleteObject(*b); *b = NULL; }
    p_resDpi = 0;
}
static void FreeBuffer() {
    if (p_mem) {
        if (p_oldBmp) SelectObject(p_mem, p_oldBmp);
        DeleteDC(p_mem);
        p_mem = NULL;
    }
    if (p_bmp) { DeleteObject(p_bmp); p_bmp = NULL; }
    p_oldBmp = NULL;
    p_bw = p_bh = 0;
    p_bufferDirty = true;
    p_hasFrame = false;
}
static void EnsureBuffer(int w, int h) {
    if (p_mem && p_bw == w && p_bh == h) return;
    FreeBuffer();
    HDC sdc = GetDC(p_wnd);
    if (!sdc) return;
    p_mem = CreateCompatibleDC(sdc);
    p_bmp = CreateCompatibleBitmap(sdc, w, h);
    ReleaseDC(p_wnd, sdc);
    if (!p_mem || !p_bmp) { FreeBuffer(); return; }
    p_oldBmp = (HBITMAP)SelectObject(p_mem, p_bmp);
    p_bw = w;
    p_bh = h;
    p_bufferDirty = true;
}
static HFONT MakeFont(double px, const wchar_t* face) {
    return CreateFontW(-(int)(px * p_dpi / 96.0 + 0.5), 0, 0, 0, FW_NORMAL, 0, 0, 0,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       ANTIALIASED_QUALITY, DEFAULT_PITCH, face);
}
static void BuildResources() {
    if (p_edit) SendMessageW(p_edit, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), FALSE);
    FreeResources();
    p_fTitle = MakeFont(26.67, L"Segoe UI Semilight");
    p_fLabel = MakeFont(14, L"Segoe UI");
    p_fEdit = CreateFontW(-(int)(14.0*p_dpi/96.0+0.5),0,0,0,FW_NORMAL,0,0,0,
                          DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
                          CLEARTYPE_NATURAL_QUALITY,DEFAULT_PITCH,L"Segoe UI");
    p_fRow = MakeFont(14, L"Segoe UI");
    p_rest = Mix(g_color, RGB(255, 255, 255), 80);
    p_bRest = CreateSolidBrush(p_rest);
    p_bWhite = CreateSolidBrush(RGB(255, 255, 255));
    p_resDpi = p_dpi;
    p_resColor = g_color;
    if (p_edit) SendMessageW(p_edit, WM_SETFONT, (WPARAM)p_fEdit, TRUE);
    p_bufferDirty = true;
}
static void LayoutEdit() {
    if (!p_edit) return;
    HDC dc = GetDC(p_wnd);
    if (!dc) return;
    HGDIOBJ old = SelectObject(dc, p_fEdit);
    TEXTMETRICW tm = {};
    GetTextMetricsW(dc, &tm);
    SelectObject(dc, old);
    ReleaseDC(p_wnd, dc);
    int th = tm.tmHeight;
    p_editX = S(EDIT_X) + S(6);
    int w = S(EDIT_W) - S(12);
    p_editY = S(EDIT_Y) + (S(EDIT_H) - th) / 2;
    SetWindowPos(p_edit, NULL, p_editX, p_editY, w, th, SWP_NOZORDER | SWP_NOACTIVATE);
    p_editDx = 0;
}
static void PlaceEdit(int dx) {
    if (!p_edit || dx == p_editDx) return;
    if (SetWindowPos(p_edit, NULL, p_editX + dx, p_editY, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE)) p_editDx = dx;
}

static void MovePaneX(int x) {
    if (x == p_currentX) return;
    if (SetWindowPos(p_wnd, NULL, x, p_y, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE)) {
        p_currentX = x;
    }
}

static double ContentPx() {
    double base = g_useThemeContent && g_contentPx >= 0 ? (double)g_contentPx : 100.0;
    return base * p_dpi / 96.0;
}
static double ContentTitlePx() {
    return g_useThemeContent ? ContentPx() * (double)g_titleSlidePct / 100.0 : 40.0 * p_dpi / 96.0;
}
static double ContentGroupDelay() {
    return g_useThemeContent ? ElemDelay((int)g_contentGroupStagger) : 0.0;
}
static AnimVals CurrentValsAt(double age) {
    AnimVals v;
    v.bg = g_color;
    v.txt = RGB(255, 255, 255);
    if (p_state != SHOWING) return v;
    if (g_flashOn) {
        v.bg = MixF(g_flash, g_color, BezierY(g_bzFade, (age - (double)g_flashDelay) / FadeDur()));
        v.txt = MixF(v.bg, RGB(255, 255, 255), BezierY(g_bzFade, age / FadeDur()));
    }
    double px = ContentPx();
    if (px > 0) {
        double dur = SlideDur();
        double remaining = (p_xFrom - p_xTo) * (1.0 - BezierY(g_bzPanelShow, age / PanelShowDur()));
        int roundedPanel = (int)(remaining + 0.5);
        for (int i = 0; i < 3; i++) {
            double distance = i == 0 ? ContentTitlePx() : px;
            double delay = i == 0 ? 0.0 : ContentGroupDelay();
            double remainingContent = distance * (1.0 - BezierY(g_bzSlide, (age - delay) / dur));
            v.dx[i] = (int)(remaining + remainingContent + 0.5) - roundedPanel;
        }
    }
    return v;
}
static AnimVals CurrentVals() {
    return CurrentValsAt(NowMs() - p_animStart);
}

template<typename T> static void ComRelease(T*& p) { if (p) { p->Release(); p = NULL; } }
static ID3D11Device* c_d3d = NULL;
static IDXGIDevice* c_dxgi = NULL;
static IDCompositionDevice* c_device = NULL;
static IDCompositionTarget* c_target = NULL;
static IDCompositionVisual *c_root = NULL, *c_bg = NULL, *c_fade = NULL;
static IDCompositionVisual *c_title = NULL, *c_label = NULL, *c_box = NULL, *c_rows = NULL;
static IDCompositionVisual *c_settingsGroup=NULL, *c_settingsTitle=NULL, *c_settingsBody=NULL, *c_settingsPressed=NULL;
static IDCompositionVisual *c_devicesTitle=NULL, *c_devicesBody=NULL, *c_devicesPressed=NULL;
static IDCompositionSurface *s_devicesTitle=NULL, *s_devicesBody=NULL, *s_devicesPressed=NULL;
static IDCompositionEffectGroup *e_devicesTitle=NULL, *e_devicesBody=NULL;
static IDCompositionScaleTransform* t_devicesPressed=NULL;
static IDCompositionSurface *s_settingsTitle=NULL, *s_settingsBody=NULL, *s_settingsPressed=NULL;
static IDCompositionEffectGroup *e_searchRows=NULL, *e_searchPressed=NULL, *e_searchScroll=NULL;
static IDCompositionEffectGroup *e_settingsGroup=NULL, *e_settingsTitle=NULL, *e_settingsBody=NULL;
static IDCompositionScaleTransform *t_settingsPressed=NULL;
static int settingsHover=-1,settingsPressed=-1,settingsPending=-1;
static double settingsPressStart=0;
static bool settingsMouseDown=false;
static int tileHover=-1, tileDown=-1;
static HANDLE brightWake=NULL, brightQuit=NULL, brightThread=NULL;
static unsigned brightSeq=0, brightSetSeq=0, brightReadSeq=0;
static HMONITOR brightSetTarget=NULL, brightReadTarget=NULL;
static bool brightSetPending=false, brightReadPending=false;
static int brightWorkValue=0;
static bool brightnessAvailable=false, brightnessMode=false, brightnessPointerEntered=false;
static int brightnessLevel=-1;
static const UINT kBrightResult=WM_APP+43;


static bool BrightStart();
static void BrightStop();
static void QueueBrightness(bool set,int value);

static HANDLE notifyWake=NULL,notifyQuit=NULL,notifyThread=NULL;
static int notifyCommand=-1,notifyCommandSeconds=0;
static LONG notificationTestSeconds=0;
static bool notificationsAvailable=false,notificationsActive=false;
static const UINT kNotifyResult=WM_APP+44;
static_assert(kDevicesOpenMessage != kBrightResult && kDevicesOpenMessage != kNotifyResult &&
              kDevicesOpenMessage != kNativeDismissMessage, "Devices message ID collision");
static bool NotificationStart();
static void NotificationStop();
static void NotificationRequest(int hours);
enum SettingsMenuKind { SM_NONE, SM_POWER, SM_KEYBOARD, SM_NOTIFICATIONS };
struct KeyboardChoice { HKL hkl; std::wstring code,language,layout; };
static std::vector<KeyboardChoice> keyboardChoices;
static HKL keyboardCurrent=NULL;
static HWND keyboardTarget=NULL, keyboardRoot=NULL;
static DWORD keyboardTargetTid=0,keyboardTargetPid=0;
static SettingsMenuKind settingsMenu=SM_NONE;
static int settingsMenuHover=-1,settingsMenuDown=-1,settingsMenuScroll=0;
static int settingsMenuX=0,settingsMenuY=0,settingsMenuW=0,settingsMenuH=0,settingsMenuShown=0;
static std::vector<int> powerActions;
static IDCompositionVisual* c_settingsMenu=NULL;
static IDCompositionSurface* s_settingsMenu=NULL;
static IDCompositionEffectGroup* e_settingsMenu=NULL;
static IDWriteTextFormat* f_settingsCode=NULL;
static void CloseSettingsMenu();
static HRESULT PaintSettingsMenu();
static bool RefreshKeyboard();
static void CaptureKeyboardTarget();
static LRESULT HandleSettingsMenu(HWND,UINT,WPARAM,LPARAM,bool*);

static bool volumeAvailable=false, volumeMuted=false, volumeOpen=false, volumeClosing=false;
static bool volumeDragging=false, volumeMuteHover=false, volumeMuteDown=false;
static int volumeLevel=-1;
static IAudioEndpointVolume* volumeEndpoint=NULL;
static IDCompositionVisual *c_volume=NULL,*c_volumeTip=NULL;
static IDCompositionSurface *s_volume=NULL,*s_volumeTip=NULL;
static IDCompositionEffectGroup* e_volume=NULL;
static bool PollVolume();
static HRESULT PaintVolume();
static HRESULT PaintVolumeTip();
static void PositionVolumeTip();
static void CloseVolumeImmediate();
static bool p_switchWaiting=false;
static HRESULT PaintSettingsBody(bool pressed);
static HRESULT PaintDevicesTitle();
static HRESULT PaintDevicesBody();
static LRESULT DevicesInput(HWND,UINT,WPARAM,LPARAM,bool*);
static HRESULT PaintSettingsTitle();
static HRESULT StartSettingsContent();
static HRESULT StartDevicesContent();
static void ResetSettingsPress();
static LRESULT SettingsInput(HWND,UINT,WPARAM,LPARAM,bool*);
static IDCompositionEffectGroup *e_fade = NULL, *e_title = NULL, *e_label = NULL, *e_box = NULL;
static IDCompositionSurface *s_bg = NULL, *s_fade = NULL, *s_title = NULL;
static IDCompositionSurface *s_label = NULL, *s_box = NULL, *s_rows = NULL;
static IDCompositionVisual* c_scroll = NULL;
static IDCompositionSurface* s_scroll = NULL;
static IDCompositionVisual* c_pressed = NULL;
static IDCompositionSurface* s_pressed = NULL;
static IDCompositionScaleTransform* t_pressed = NULL;
static IDCompositionRectangleClip* clip_pressed = NULL;
static IDCompositionVisual* c_context = NULL;
static IDCompositionSurface* s_context = NULL;
static IDCompositionEffectGroup* e_context = NULL;
static HRESULT PaintContextMenu();
static int ContextAt(int x,int y);
static IDCompositionVisual* c_edge = NULL;
static IDCompositionSurface* s_edge = NULL;
static IDCompositionVisual* c_scope = NULL;
static bool c_scopeAttached = false;
static IDCompositionSurface* s_scope = NULL;
static IDCompositionEffectGroup* e_scope = NULL;
static ID2D1Factory1* c_factory = NULL;
static ID2D1Device* c_d2d = NULL;
static ID2D1DeviceContext* c_ctx = NULL;
static IDWriteFactory* c_write = NULL;
static IDWriteTextFormat *f_title = NULL, *f_label = NULL, *f_row = NULL, *f_settingRow = NULL, *f_icon = NULL, *f_scrollArrow = NULL;
static IWICImagingFactory* c_wic = NULL;
static IDWriteTextFormat *f_settingsSymbol=NULL, *f_volumeSymbol=NULL, *f_settingsTileLabel=NULL;
static IDWriteTextFormat* f_devicesBack=NULL;
static ID2D1Bitmap *b_settingsNetwork=NULL, *b_settingsBrightness=NULL, *b_settingsNotifications=NULL, *b_brightActive=NULL, *b_brightDark=NULL;
static ID2D1Bitmap* b_devices[3]={};
static ID2D1Bitmap* b_projection[4]={};
static void LoadSettingsIcons();
static COLORREF VolumeTrackColor(COLORREF panel);
static const UINT_PTR kMotionTimer = 9190;
static const UINT_PTR kScopeFadeTimer=9210, kContextFadeTimer=9211, kSettingsFadeTimer=9212;
static const UINT_PTR kMenuActionTimer=9213, kKeyboardVerifyTimer=9214, kKeyboardFinalTimer=9215, kKeyboardDispatchTimer=9216;
static bool scopeFading=false,contextFading=false,settingsFading=false;
static int menuPendingAction=-1; // 0..2 power, 4 keyboard
static HKL pendingLayout=NULL;
static HWND pendingKeyboardRoot=NULL,pendingKeyboardTarget=NULL;
static DWORD pendingKeyboardTid=0,pendingKeyboardPid=0;
static bool keyboardSwitchInProgress=false;
static void CancelKeyboardSwitch() {
    if(p_wnd){KillTimer(p_wnd,kKeyboardDispatchTimer);KillTimer(p_wnd,kKeyboardVerifyTimer);KillTimer(p_wnd,kKeyboardFinalTimer);}
    keyboardSwitchInProgress=false;
}
static void FinishScopeFade();
static void FinishContextFade();
static void FinishSettingsFade();
static int c_w = 0, c_h = 0;

static D2D1_COLOR_F Col(COLORREF c, float a = 1.0f) {
    return D2D1::ColorF(GetRValue(c) / 255.0f, GetGValue(c) / 255.0f, GetBValue(c) / 255.0f, a);
}
static void GfxRelease() {
    CloseVolumeImmediate(); CloseSettingsMenu();
    if(p_wnd) {KillTimer(p_wnd,kScopeFadeTimer);KillTimer(p_wnd,kContextFadeTimer);KillTimer(p_wnd,kSettingsFadeTimer);KillTimer(p_wnd,kDevicePressTimer);}
    if(p_wnd) KillTimer(p_wnd,kDeviceSwitchPhaseTimer);
    p_deviceSwitchPending=false;
    devPressed=devPending=-1;devPressHeld=devReturning=false;
    scopeFading=contextFading=settingsFading=false;
    ComRelease(s_settingsMenu); ComRelease(c_settingsMenu); ComRelease(e_settingsMenu); ComRelease(f_settingsCode);
    ComRelease(s_volume); ComRelease(s_volumeTip); ComRelease(c_volume); ComRelease(c_volumeTip); ComRelease(e_volume);
    ComRelease(s_settingsTitle); ComRelease(s_settingsBody); ComRelease(s_settingsPressed);
    ComRelease(s_devicesTitle); ComRelease(s_devicesBody); ComRelease(s_devicesPressed);
    ComRelease(c_devicesTitle); ComRelease(c_devicesBody); ComRelease(c_devicesPressed);
    ComRelease(e_devicesTitle); ComRelease(e_devicesBody); ComRelease(t_devicesPressed);
    ComRelease(c_settingsTitle); ComRelease(c_settingsBody); ComRelease(c_settingsPressed);
    ComRelease(c_settingsGroup);
    ComRelease(e_searchRows); ComRelease(e_searchPressed); ComRelease(e_searchScroll);
    ComRelease(e_settingsGroup); ComRelease(e_settingsTitle); ComRelease(e_settingsBody);
    ComRelease(t_settingsPressed);
    ComRelease(s_edge); ComRelease(c_edge);
    ComRelease(s_context); ComRelease(c_context); ComRelease(e_context);
    ComRelease(s_scroll); ComRelease(c_scroll);
    ComRelease(s_pressed); ComRelease(c_pressed); ComRelease(t_pressed); ComRelease(clip_pressed);
    ComRelease(s_scope); ComRelease(c_scope); ComRelease(e_scope); c_scopeAttached=false;
    ComRelease(s_bg); ComRelease(s_fade); ComRelease(s_title); ComRelease(s_label); ComRelease(s_box); ComRelease(s_rows);
    ComRelease(c_bg); ComRelease(c_fade); ComRelease(c_title); ComRelease(c_label); ComRelease(c_box); ComRelease(c_rows);
    ComRelease(e_fade); ComRelease(e_title); ComRelease(e_label); ComRelease(e_box);
    ComRelease(c_root); ComRelease(c_target);
    ComRelease(b_settingsNetwork); ComRelease(b_settingsBrightness); ComRelease(b_settingsNotifications); ComRelease(b_brightActive); ComRelease(b_brightDark);
    for(auto& b:b_devices) ComRelease(b); for(auto& b:b_projection) ComRelease(b);
    ComRelease(f_settingsSymbol); ComRelease(f_volumeSymbol); ComRelease(f_settingsTileLabel); ComRelease(f_devicesBack);
    ComRelease(f_title); ComRelease(f_label); ComRelease(f_row); ComRelease(f_settingRow); ComRelease(f_icon); ComRelease(f_scrollArrow); ComRelease(c_write); ComRelease(c_wic);
    ComRelease(c_ctx); ComRelease(c_d2d); ComRelease(c_factory);
    ComRelease(c_device); ComRelease(c_dxgi); ComRelease(c_d3d);
    c_w = c_h = 0;
    c_refreshPosted = false;
}
static HRESULT NewVisualSurface(IDCompositionVisual** v, IDCompositionSurface** s, int w, int h) {
    HRESULT hr = c_device->CreateVisual(v);
    if (SUCCEEDED(hr)) hr = c_device->CreateSurface((UINT)std::max(1,w), (UINT)std::max(1,h),
                      DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, s);
    if (SUCCEEDED(hr)) hr = (*v)->SetContent(*s);
    if (SUCCEEDED(hr)) hr = (*v)->SetBitmapInterpolationMode(DCOMPOSITION_BITMAP_INTERPOLATION_MODE_LINEAR);
    if (SUCCEEDED(hr)) hr = c_root->AddVisual(*v, FALSE, NULL);
    return hr;
}
struct SurfaceDraw {
    IDCompositionSurface* surface = NULL;
    IDXGISurface* dxgi = NULL;
    ID2D1Bitmap1* bitmap = NULL;
    ID2D1SolidColorBrush* brush = NULL;
    bool begun = false, drawing = false;
    HRESULT Start(IDCompositionSurface* s, int w, int h, COLORREF bg, bool transparent) {
        surface = s;
        POINT off = {};
        HRESULT hr = s->BeginDraw(NULL, __uuidof(IDXGISurface), (void**)&dxgi, &off);
        if (FAILED(hr)) return hr;
        begun = true;
        D2D1_BITMAP_PROPERTIES1 props = {};
        props.pixelFormat = D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED);
        props.bitmapOptions = (D2D1_BITMAP_OPTIONS)(D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW);
        props.dpiX = props.dpiY = 96.0f;
        hr = c_ctx->CreateBitmapFromDxgiSurface(dxgi, &props, &bitmap);
        if (FAILED(hr)) return hr;
        c_ctx->SetTarget(bitmap);
        c_ctx->SetTransform(D2D1::Matrix3x2F::Translation((float)off.x, (float)off.y));
        c_ctx->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        c_ctx->BeginDraw(); drawing = true;
        hr = c_ctx->CreateSolidColorBrush(Col(bg, transparent ? 0.0f : 1.0f), &brush);
        if (FAILED(hr)) return hr;
        c_ctx->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_COPY);
        c_ctx->FillRectangle(D2D1::RectF(0, 0, (float)w, (float)h), brush);
        c_ctx->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
        return S_OK;
    }
    HRESULT Finish(HRESULT hr) {
        if (drawing) {
            HRESULT end = c_ctx->EndDraw();
            if (SUCCEEDED(hr)) hr = end;
            c_ctx->SetTarget(NULL);
            drawing = false;
        }
        ComRelease(brush); ComRelease(bitmap); ComRelease(dxgi);
        if (begun) {
            HRESULT end = surface->EndDraw();
            if (SUCCEEDED(hr)) hr = end;
            begun = false;
        }
        return hr;
    }
};
static HRESULT PaintSolid(IDCompositionSurface* surface, int w, int h, COLORREF color) {
    SurfaceDraw d;
    HRESULT hr = d.Start(surface, w, h, color, false);
    return d.Finish(hr);
}
static HRESULT PaintText(IDCompositionSurface* surface, int w, int h,
                         const wchar_t* text, IDWriteTextFormat* format) {
    SurfaceDraw d;
    HRESULT hr = d.Start(surface, w, h, 0, true);
    if (SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->DrawText(text, (UINT32)wcslen(text), format,
                         D2D1::RectF(0, 0, (float)w, (float)h), d.brush,
                         D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    return d.Finish(hr);
}
static HRESULT PaintScopeLabel() {
    int w = std::max(1, c_w-S(TITLE_X)), h = S(LABEL_H);
    SurfaceDraw d; HRESULT hr = d.Start(s_label, w, h, 0, true);
    if (SUCCEEDED(hr)) {
        const wchar_t* text = kScopeNames[p_scope];
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->DrawText(text, (UINT32)wcslen(text), f_label,
            D2D1::RectF(0,0,(float)w,(float)h), d.brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        IDWriteTextLayout* layout = NULL;
        float textWidth = (float)S(80);
        if (SUCCEEDED(c_write->CreateTextLayout(text, (UINT32)wcslen(text), f_label,
                                               (float)w, (float)h, &layout))) {
            DWRITE_TEXT_METRICS metrics = {};
            if (SUCCEEDED(layout->GetMetrics(&metrics))) textWidth = metrics.widthIncludingTrailingWhitespace;
            layout->Release();
        }
        float x = textWidth + S(10), y = (float)S(8);
        c_ctx->DrawLine(D2D1::Point2F(x,y), D2D1::Point2F(x+S(4),y+S(4)), d.brush, (float)std::max(1,S(1)));
        c_ctx->DrawLine(D2D1::Point2F(x+S(4),y+S(4)), D2D1::Point2F(x+S(8),y), d.brush, (float)std::max(1,S(1)));
    }
    return d.Finish(hr);
}
static HRESULT PaintScopeMenu() {
    SurfaceDraw d;
    HRESULT hr = d.Start(s_scope, S(SCOPE_W), S(SCOPE_H), RGB(42,42,42), false);
    if (SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->FillRectangle(D2D1::RectF((float)S(2),(float)S(2),(float)S(SCOPE_W-2),(float)S(SCOPE_H-2)),d.brush);
        for (int i=0; i<5; ++i) {
            float top = (float)S(SCOPE_TOP+i*SCOPE_ITEM_H);
            bool sel = i == p_scope;
            if (sel || i == p_scopeHover) {
                COLORREF color = sel ? (g_resultColorOn ? g_resultColor : Mix(g_color,RGB(255,255,255),14)) : RGB(220,220,220);
                d.brush->SetColor(Col(color));
                c_ctx->FillRectangle(D2D1::RectF((float)S(2),top,(float)S(SCOPE_W-2),top+S(SCOPE_ITEM_H)),d.brush);
            }
            d.brush->SetColor(Col(sel ? RGB(255,255,255) : RGB(0,0,0)));
            const wchar_t* text = kScopeNames[i];
            c_ctx->DrawText(text,(UINT32)wcslen(text),f_row,
                D2D1::RectF((float)S(22),top,(float)S(SCOPE_W-22),top+S(SCOPE_ITEM_H)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
    }
    return d.Finish(hr);
}
static HRESULT PaintBox() {
    int w = S(BOX_W), h = S(BOX_H);
    SurfaceDraw d;
    HRESULT hr = d.Start(s_box, w, h, RGB(255,255,255), false);
    if (SUCCEEDED(hr)) {
        bool focused = GetFocus() == p_edit || p_state == SHOWING || p_state == HIDING;
        d.brush->SetColor(Col(focused ? RGB(255,255,255) : p_rest));
        c_ctx->FillRectangle(D2D1::RectF((float)S(2), (float)S(2), (float)S(BTN_X-BOX_X), (float)S(30)), d.brush);
        d.brush->SetColor(Col(g_color));
        c_ctx->FillRectangle(D2D1::RectF((float)S(BTN_X-BOX_X), (float)S(2), (float)S(BOX_W-2), (float)S(30)), d.brush);
        d.brush->SetColor(Col(RGB(255,255,255)));
        float cx = (float)S(BOX_W-16), cy = (float)S(16), radius = (float)S(6);
        c_ctx->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx-S(2), cy-S(2)), radius, radius), d.brush, (float)std::max(2,S(2)));
        c_ctx->DrawLine(D2D1::Point2F(cx+S(2), cy+S(2)), D2D1::Point2F(cx+S(8), cy+S(8)), d.brush, (float)std::max(2,S(2)));
        if (p_state == SHOWING || p_state == HIDING || p_scopeOpen || p_contextOpen || scopeFading || contextFading || p_editRestorePending) {
            wchar_t text[512]; GetWindowTextW(p_edit, text, 512);
            if (text[0]) {
                d.brush->SetColor(Col(RGB(0,0,0)));
                c_ctx->DrawText(text, (UINT32)wcslen(text), f_label,
                    D2D1::RectF((float)S(8), (float)S(6), (float)S(EDIT_W-4), (float)S(27)),
                    d.brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }
    return d.Finish(hr);
}
static HRESULT PaintRowsPart(bool pressed) {
    int h = pressed ? S(ROW_H) : std::max(1, c_h - S(LIST_Y));
    SurfaceDraw d;
    HRESULT hr = d.Start(pressed ? s_pressed : s_rows, c_w, h, 0, true);
    if (SUCCEEDED(hr)) {
        for (int i = 0; i < (int)p_rows.size(); ++i) {
            Row& row = p_rows[i];
            float originalTop = (float)(RowTop(i)-p_scroll);
            if (!pressed && row.action && i > 0 && !p_rows[i - 1].action) {
                float y = originalTop - S(10);
                d.brush->SetColor(Col(Mix(g_color, RGB(255,255,255), 24)));
                c_ctx->FillRectangle(D2D1::RectF((float)S(TITLE_X), y,
                                                  (float)(c_w-S(TITLE_X)), y + S(1)), d.brush);
            }
            if ((pressed && i != p_pressed) || (!pressed && i == p_pressed)) continue;
            float top = pressed ? 0.0f : originalTop, bottom = top + (float)RowHeight(i);
            if (!pressed && (bottom <= 0 || top >= h)) continue;
            if (i == p_sel || i == p_hover || i == p_pressed) {
                COLORREF selected = g_resultColorOn ? g_resultColor : Mix(g_color, RGB(255,255,255), 14);
                d.brush->SetColor(Col(selected));
                c_ctx->FillRectangle(D2D1::RectF(0, top, (float)c_w, bottom), d.brush);
            }
            if (!row.action) {
                float tileX = (float)S(TITLE_X), tileY = top + S(10);
                COLORREF tile = row.setting ? Mix(g_color, RGB(255,255,255), 20) : RGB(0,130,153);
                d.brush->SetColor(Col(tile));
                c_ctx->FillRectangle(D2D1::RectF(tileX, tileY, tileX+S(40), tileY+S(40)), d.brush);
                if (row.modernSetting && f_icon) {
                    d.brush->SetColor(Col(RGB(255,255,255)));
                    const wchar_t gear[] = L"\xE713";
                    c_ctx->DrawText(gear, 1, f_icon,
                        D2D1::RectF(tileX, tileY, tileX+S(40), tileY+S(40)),
                        d.brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
                } else if (row.icon && c_wic) {
                    IWICBitmap* wicBitmap = NULL;
                    IWICFormatConverter* converter = NULL;
                    ID2D1Bitmap* iconBitmap = NULL;
                    HRESULT iconHr = c_wic->CreateBitmapFromHICON(row.icon, &wicBitmap);
                    if (SUCCEEDED(iconHr)) iconHr = c_wic->CreateFormatConverter(&converter);
                    if (SUCCEEDED(iconHr)) iconHr = converter->Initialize(wicBitmap, GUID_WICPixelFormat32bppPBGRA,
                        WICBitmapDitherTypeNone, NULL, 0.0, WICBitmapPaletteTypeCustom);
                    if (SUCCEEDED(iconHr)) iconHr = c_ctx->CreateBitmapFromWicBitmap(converter, NULL, &iconBitmap);
                    if (SUCCEEDED(iconHr)) {
                        c_ctx->DrawBitmap(iconBitmap, D2D1::RectF(tileX+S(4), tileY+S(4),
                                                                   tileX+S(36), tileY+S(36)));
                    }
                    ComRelease(iconBitmap); ComRelease(converter); ComRelease(wicBitmap);
                }
                d.brush->SetColor(Col(RGB(255,255,255)));
                c_ctx->DrawText(row.text.c_str(), (UINT32)row.text.size(), row.setting ? f_settingRow : f_row,
                    D2D1::RectF((float)S(90), top+S(3), (float)(c_w-S(TITLE_X)), top+S(row.setting ? 57 : 40)),
                    d.brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else {
                d.brush->SetColor(Col(Mix(g_color, RGB(255,255,255), 60)));
                c_ctx->DrawText(row.text.c_str(), (UINT32)row.text.size(), f_row,
                    D2D1::RectF((float)S(TITLE_X), top, (float)(c_w-S(TITLE_X)), bottom),
                    d.brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }
    return d.Finish(hr);//uhhhhh i tired of this shit
}
static HRESULT PaintScrollbar() {
    if (!s_scroll) return S_FALSE;
    int w=S(16), h=std::max(1,ScrollViewport());
    SurfaceDraw d; HRESULT hr=d.Start(s_scroll,w,h,0,true);
    if (SUCCEEDED(hr)) {
        ScrollGeometry g=GetScrollGeometry();
        if (g.thumb > 0) {
            if (p_scrollHover || p_scrollDrag || p_scrollArrowDir) {
                COLORREF trackColor=Mix(g_color,RGB(255,255,255),29);
                d.brush->SetColor(Col(trackColor));
                c_ctx->FillRectangle(D2D1::RectF(0,0,(float)w,(float)g.track),d.brush);
                d.brush->SetColor(Col(p_scrollDrag ? RGB(240,240,240) : RGB(218,218,218)));
                c_ctx->FillRectangle(D2D1::RectF(0,(float)g.offset,(float)w,(float)(g.offset+g.thumb)),d.brush);
                if (g.button>0) {
                    for (int dir=-1;dir<=1;dir+=2) {
                        int top=dir<0 ? 0 : g.track-g.button;
                        bool enabled=dir<0 ? p_scroll>0 : p_scroll<ScrollMax();
                        if (dir==p_scrollArrowDir && p_scrollArrowInside) {
                            d.brush->SetColor(Col(Mix(trackColor,RGB(0,0,0),18)));
                            c_ctx->FillRectangle(D2D1::RectF(0,(float)top,(float)w,(float)(top+g.button)),d.brush);
                        }
                        d.brush->SetColor(Col(Mix(trackColor,RGB(0,0,0),enabled ? 65 : 30)));
                        if (f_scrollArrow) {
                            const wchar_t* glyph=dir<0 ? L"\xE0E4" : L"\xE0E5";
                            c_ctx->DrawText(glyph,1,f_scrollArrow,D2D1::RectF(0,(float)top,(float)w,(float)(top+g.button)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                        } else {
                            float cx=(float)w/2.0f, cy=(float)top+(float)g.button/2.0f;
                            float a=(float)std::max(2,S(3)), b=(float)std::max(1,S(2));
                            c_ctx->DrawLine(D2D1::Point2F(cx-a,cy-dir*b),D2D1::Point2F(cx,cy+dir*b),d.brush,1.5f);
                            c_ctx->DrawLine(D2D1::Point2F(cx,cy+dir*b),D2D1::Point2F(cx+a,cy-dir*b),d.brush,1.5f);
                        }
                    }
                }
            } else {
                d.brush->SetColor(Col(Mix(g_color,RGB(220,220,220),55)));
                c_ctx->FillRectangle(D2D1::RectF((float)(w-std::max(1,S(2))), (float)g.offset,
                                                   (float)w,(float)(g.offset+g.thumb)),d.brush);
            }
        }
    }
    return d.Finish(hr);
}
static HRESULT PaintRows() { return PaintRowsPart(false); }
static void LoadVisibleIcons() {
    unsigned long long revision=p_rowsRevision;
    for (int i=0; i<(int)p_rows.size(); ++i) {
        int top=RowTop(i)-p_scroll;
        if (top+RowHeight(i)<=0 || top>=ScrollViewport()) continue;
        if (p_rows[i].action || p_rows[i].icon || p_rows[i].modernSetting) continue;
        std::wstring path=p_rows[i].path;
        if (path.empty() && p_rows[i].pidl.empty() && !p_rows[i].setting) continue;
        bool shell=path.compare(0,6,L"shell:")==0 || path.compare(0,3,L"::{")==0;
        HICON icon=NULL;
        if (p_rows[i].setting && !p_rows[i].pidl.empty()) {
            SHFILEINFOW info={};
            HIMAGELIST list=(HIMAGELIST)SHGetFileInfoW((LPCWSTR)p_rows[i].pidl.data(),0,&info,sizeof(info),SHGFI_PIDL|SHGFI_SYSICONINDEX|SHGFI_LARGEICON);
            if (list) icon=ImageList_GetIcon(list,info.iIcon,ILD_NORMAL);
        }
        if (!icon && !path.empty()) icon=GetAppIcon(path,shell);
        if (!icon && p_rows[i].setting) {
            wchar_t dir[MAX_PATH]={}; UINT n=GetSystemDirectoryW(dir,MAX_PATH);
            if (n && n<MAX_PATH) icon=GetAppIcon(std::wstring(dir)+L"\\control.exe",false);
        }
        if (p_rowsRevision!=revision || i >= (int)p_rows.size() || p_rows[i].path!=path) {
            if (icon) DestroyIcon(icon);
            return;
        }
        p_rows[i].icon=icon;
    }
}
static HRESULT GfxRefresh() {
    if (!c_device || !s_box || !s_rows) return S_FALSE;
    LoadVisibleIcons();
    if (!c_device || !s_box || !s_rows) return S_FALSE;
    HRESULT hr = PaintBox();
    if (SUCCEEDED(hr)) hr = PaintRows();
    if (SUCCEEDED(hr) && p_pressed >= 0 && p_pressed < (int)p_rows.size()) hr = PaintRowsPart(true);
    if (SUCCEEDED(hr)) hr = PaintScrollbar();
    if (SUCCEEDED(hr)) hr = PaintScopeLabel();
    if (SUCCEEDED(hr) && p_scopeOpen) hr = PaintScopeMenu();
    if (SUCCEEDED(hr) && p_contextOpen) hr = PaintContextMenu();
    if (SUCCEEDED(hr) && p_mode==MODE_SETTINGS) hr = PaintSettingsBody(false);
    if (SUCCEEDED(hr) && p_mode==MODE_DEVICES) hr = PaintDevicesTitle();
    if (SUCCEEDED(hr) && p_mode==MODE_DEVICES) hr = PaintDevicesBody();
    if (SUCCEEDED(hr) && p_mode==MODE_SETTINGS && settingsPressed>=0) hr = PaintSettingsBody(true);
    if (SUCCEEDED(hr) && p_mode==MODE_SETTINGS && settingsMenu!=SM_NONE) hr = PaintSettingsMenu();
    if (SUCCEEDED(hr) && volumeOpen) hr=PaintVolume();
    if (SUCCEEDED(hr) && volumeOpen && volumeDragging) hr=PaintVolumeTip();
    if (SUCCEEDED(hr) && volumeOpen) PositionVolumeTip();
    if (SUCCEEDED(hr)) hr = c_device->Commit();
    return hr;
}
static void ResetPress() {
    p_mouseDown = false; p_pressButton = 0; p_pressed = -1;
    if (p_wnd) {
        KillTimer(p_wnd, kPressTimer);
        if (GetCapture() == p_wnd) ReleaseCapture();
    }
    if (c_pressed) c_pressed->SetContent(NULL);
}
static HRESULT AnimatePressScale(float from, float to, double duration) {
    if (!c_device || !t_pressed) return E_FAIL;
    IDCompositionAnimation* anim = NULL;
    HRESULT hr = c_device->CreateAnimation(&anim);
    const int count = 20;
    for (int j=0; SUCCEEDED(hr) && j<count; ++j) {
        double t0=duration*j/count, t1=duration*(j+1)/count;
        double u0=t0/duration, u1=t1/duration;
        double a=1-(1-u0)*(1-u0)*(1-u0), b=1-(1-u1)*(1-u1)*(1-u1);
        double v0=from+(to-from)*a, v1=from+(to-from)*b;
        hr=anim->AddCubic(t0,(float)v0,(float)((v1-v0)/(t1-t0)),0,0);
    }
    if (SUCCEEDED(hr)) hr=anim->End(duration,to);
    if (SUCCEEDED(hr)) hr=t_pressed->SetScaleX(anim);
    if (SUCCEEDED(hr)) hr=t_pressed->SetScaleY(anim);
    ComRelease(anim);
    return hr;
}
static void BeginRowPress(int i, int button) {
    if (i < 0 || i >= (int)p_rows.size() || !c_pressed || !t_pressed || p_state != SHOWN) return;
    ResetPress();
    p_pressed=i; p_pressButton=button; p_mouseDown=true; p_sel=i; p_hover=i;
    p_pressStart=NowMs();
    SetCapture(p_wnd);
    int rowY=RowTop(i)-p_scroll;
    HRESULT hr=c_pressed->SetOffsetY((float)(S(LIST_Y)+rowY));
    if (SUCCEEDED(hr)) hr=clip_pressed->SetLeft(0.0f);
    if (SUCCEEDED(hr)) hr=clip_pressed->SetRight((float)c_w);
    if (SUCCEEDED(hr)) hr=clip_pressed->SetTop((float)std::max(0,-rowY));
    if (SUCCEEDED(hr)) hr=clip_pressed->SetBottom((float)std::min(RowHeight(i),ScrollViewport()-rowY));
    if (SUCCEEDED(hr)) hr=t_pressed->SetCenterX((float)c_w/2);
    if (SUCCEEDED(hr)) hr=t_pressed->SetCenterY((float)RowHeight(i)/2);
    if (SUCCEEDED(hr)) hr=c_pressed->SetContent(s_pressed);
    if (SUCCEEDED(hr)) hr=PaintRows();
    if (SUCCEEDED(hr)) hr=PaintRowsPart(true);
    if (SUCCEEDED(hr)) hr=AnimatePressScale(1.0f, 0.976f, 0.11);
    if (SUCCEEDED(hr)) hr=c_device->Commit();
    if (FAILED(hr)) { Wh_Log(L"[search-pane] row press animation failed: 0x%08lx",(unsigned long)hr); ResetPress(); InvalidatePane(); }
}
static void EndRowPress() {
    if (p_pressed < 0) return;
    p_mouseDown=false; p_pressButton=0;
    if (GetCapture() == p_wnd) ReleaseCapture();
    double u=std::max(0.0,std::min(1.0,(NowMs()-p_pressStart)/110.0));
    double eased=1-(1-u)*(1-u)*(1-u);
    float current=(float)(1.0-0.024*eased);
    HRESULT hr=AnimatePressScale(current,1.0f,0.14);
    if (SUCCEEDED(hr)) hr=c_device->Commit();
    if (FAILED(hr) || !SetTimer(p_wnd,kPressTimer,165,NULL)) { ResetPress(); InvalidatePane(); }
}
static HRESULT GfxInit(int w, int h) {
    GfxRelease(); c_w = w; c_h = h;
    D3D_FEATURE_LEVEL level;
    HRESULT hr = D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                   NULL, 0, D3D11_SDK_VERSION, &c_d3d, &level, NULL);
    if (FAILED(hr)) hr = D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_WARP, NULL, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                           NULL, 0, D3D11_SDK_VERSION, &c_d3d, &level, NULL);
    if (SUCCEEDED(hr)) hr = c_d3d->QueryInterface(__uuidof(IDXGIDevice), (void**)&c_dxgi);
    if (SUCCEEDED(hr)) hr = DCompositionCreateDevice(c_dxgi, __uuidof(IDCompositionDevice), (void**)&c_device);
    if (SUCCEEDED(hr)) hr = c_device->CreateTargetForHwnd(p_wnd, FALSE, &c_target);
    if (SUCCEEDED(hr)) hr = c_device->CreateVisual(&c_root);
    if (SUCCEEDED(hr)) hr = c_target->SetRoot(c_root);
    if (SUCCEEDED(hr)) hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1), NULL, (void**)&c_factory);
    if (SUCCEEDED(hr)) hr = c_factory->CreateDevice(c_dxgi, &c_d2d);
    if (SUCCEEDED(hr)) hr = c_d2d->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &c_ctx);
    if (SUCCEEDED(hr)) hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)&c_write);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_SEMI_LIGHT,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(26.67*p_dpi/96.0), L"en-us", &f_title);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)S(14), L"en-us", &f_label);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_SEMI_BOLD,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(14.0*p_dpi/96.0), L"en-us", &f_settingsCode);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(12.0*p_dpi/96.0), L"en-us", &f_settingsTileLabel);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(14.0*p_dpi/96.0), L"en-us", &f_row);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(14.0*p_dpi/96.0), L"en-us", &f_settingRow);
    if (SUCCEEDED(hr)) c_write->CreateTextFormat(L"Segoe MDL2 Assets", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)S(26), L"en-us", &f_icon);
    if (SUCCEEDED(hr)) c_write->CreateTextFormat(L"Segoe UI Symbol", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)S(13), L"en-us", &f_scrollArrow);
    if (SUCCEEDED(hr)) c_write->CreateTextFormat(L"Segoe UI Symbol", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)S(32), L"en-us", &f_settingsSymbol);
    if (SUCCEEDED(hr)) c_write->CreateTextFormat(L"Segoe UI Symbol", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)S(24), L"en-us", &f_volumeSymbol);
    if (SUCCEEDED(hr)) c_write->CreateTextFormat(L"Segoe UI Symbol", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(26.67*p_dpi/96.0), L"en-us", &f_devicesBack);
    if (SUCCEEDED(hr)) {
        f_title->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f_label->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f_settingsCode->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f_settingsTileLabel->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f_settingsTileLabel->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        f_row->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f_row->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        f_settingRow->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        f_settingRow->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        if (f_icon) { f_icon->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER); f_icon->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); }
        if (f_settingsSymbol) {f_settingsSymbol->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);f_settingsSymbol->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);}
        if (f_volumeSymbol) {f_volumeSymbol->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);f_volumeSymbol->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);}
        if (f_devicesBack) {f_devicesBack->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);f_devicesBack->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);f_devicesBack->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);}
        if (f_scrollArrow) { f_scrollArrow->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER); f_scrollArrow->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); f_scrollArrow->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP); }
    }
    if (SUCCEEDED(hr)) CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, __uuidof(IWICImagingFactory), (void**)&c_wic);
    if (SUCCEEDED(hr) && c_wic) LoadSettingsIcons();
    int tw = std::max(1,w-S(TITLE_X)), rowH = std::max(1,h-S(LIST_Y));
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_bg, &s_bg, w, h);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_fade, &s_fade, w, h);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_title, &s_title, tw, S(TITLE_H));
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_label, &s_label, tw, S(LABEL_H));
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_box, &s_box, S(BOX_W), S(BOX_H));
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_rows, &s_rows, w, rowH);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_pressed, &s_pressed, w, S(ROW_H));
    if (SUCCEEDED(hr)) hr = c_device->CreateScaleTransform(&t_pressed);
    if (SUCCEEDED(hr)) hr = c_pressed->SetTransform(t_pressed);
    if (SUCCEEDED(hr)) hr = c_device->CreateRectangleClip(&clip_pressed);
    if (SUCCEEDED(hr)) hr = c_pressed->SetClip(clip_pressed);
    if (SUCCEEDED(hr)) hr = c_pressed->SetContent(NULL);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_scroll, &s_scroll, S(16), rowH);
    if (SUCCEEDED(hr)) hr = c_scroll->SetOffsetX((float)(w-S(16)));
    if (SUCCEEDED(hr)) hr = c_scroll->SetOffsetY((float)S(LIST_Y));
    if (SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_searchRows);
    if (SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_searchPressed);
    if (SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_searchScroll);
    if (SUCCEEDED(hr)) hr=c_rows->SetEffect(e_searchRows);
    if (SUCCEEDED(hr)) hr=c_pressed->SetEffect(e_searchPressed);
    if (SUCCEEDED(hr)) hr=c_scroll->SetEffect(e_searchScroll);
    float searchOpacity=p_mode==MODE_SEARCH ? 1.0f : 0.0f;
    if (SUCCEEDED(hr)) hr=e_searchRows->SetOpacity(searchOpacity);
    if (SUCCEEDED(hr)) hr=e_searchPressed->SetOpacity(searchOpacity);
    if (SUCCEEDED(hr)) hr=e_searchScroll->SetOpacity(searchOpacity);
    if(SUCCEEDED(hr)) hr=c_device->CreateVisual(&c_settingsGroup);
    if(SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_settingsGroup);
    if(SUCCEEDED(hr)) hr=c_settingsGroup->SetEffect(e_settingsGroup);
    if(SUCCEEDED(hr)) hr=c_root->AddVisual(c_settingsGroup,FALSE,NULL);
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_settingsTitle,&s_settingsTitle,tw,S(TITLE_H));
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_settingsBody,&s_settingsBody,w,h);
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_settingsPressed,&s_settingsPressed,w,S(50));
    IDCompositionVisual* settingsVisuals[]={c_settingsTitle,c_settingsBody,c_settingsPressed};
    for(auto v:settingsVisuals) {
        if(SUCCEEDED(hr)) hr=c_root->RemoveVisual(v);
        if(SUCCEEDED(hr)) hr=c_settingsGroup->AddVisual(v,FALSE,NULL);
    }
    if(SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_settingsTitle);
    if(SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_settingsBody);
    if(SUCCEEDED(hr)) hr=c_settingsTitle->SetEffect(e_settingsTitle);
    if(SUCCEEDED(hr)) hr=c_settingsBody->SetEffect(e_settingsBody);
    if(SUCCEEDED(hr)) hr=c_settingsTitle->SetOffsetY((float)S(TITLE_Y));
    if(SUCCEEDED(hr)) hr=c_device->CreateScaleTransform(&t_settingsPressed);
    if(SUCCEEDED(hr)) hr=c_settingsPressed->SetTransform(t_settingsPressed);
    if(SUCCEEDED(hr)) hr=c_settingsPressed->SetContent(NULL);
    if(SUCCEEDED(hr)) hr=e_settingsGroup->SetOpacity(p_mode==MODE_SETTINGS ? 1.f : 0.f);
    if(SUCCEEDED(hr)) hr=PaintSettingsTitle();
    if(SUCCEEDED(hr)) hr=PaintSettingsBody(false);
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_devicesTitle,&s_devicesTitle,tw,S(TITLE_H));
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_devicesBody,&s_devicesBody,w,h);
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_devicesPressed,&s_devicesPressed,w,S(80));
    if(SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_devicesTitle);
    if(SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_devicesBody);
    if(SUCCEEDED(hr)) hr=c_devicesTitle->SetEffect(e_devicesTitle);
    if(SUCCEEDED(hr)) hr=c_devicesBody->SetEffect(e_devicesBody);
    if(SUCCEEDED(hr)) hr=c_devicesTitle->SetOffsetY((float)S(TITLE_Y));
    if(SUCCEEDED(hr)) hr=c_device->CreateScaleTransform(&t_devicesPressed);
    if(SUCCEEDED(hr)) hr=c_devicesPressed->SetTransform(t_devicesPressed);
    if(SUCCEEDED(hr)) hr=c_devicesPressed->SetContent(NULL);
    float devicesOpacity=p_mode==MODE_DEVICES ? 1.f : 0.f;
    if(SUCCEEDED(hr)) hr=e_devicesTitle->SetOpacity(devicesOpacity);
    if(SUCCEEDED(hr)) hr=e_devicesBody->SetOpacity(devicesOpacity);
    if(SUCCEEDED(hr)) hr=PaintDevicesTitle();
    if(SUCCEEDED(hr)) hr=PaintDevicesBody();
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_scope, &s_scope, S(SCOPE_W), S(SCOPE_H));
    if (SUCCEEDED(hr)) { c_scopeAttached=true; hr=c_root->RemoveVisual(c_scope); if (SUCCEEDED(hr)) c_scopeAttached=false; }
    if (SUCCEEDED(hr)) hr = c_scope->SetContent(NULL);
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_scope);
    if (SUCCEEDED(hr)) hr = c_scope->SetEffect(e_scope);
    if (SUCCEEDED(hr)) hr = c_scope->SetOffsetX((float)S(SCOPE_X));
    if (SUCCEEDED(hr)) hr = c_scope->SetOffsetY((float)S(SCOPE_Y));
    if (SUCCEEDED(hr)) hr = e_scope->SetOpacity(0.0f);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_context, &s_context, S(CONTEXT_SURFACE_W), S(CONTEXT_SURFACE_H));
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_context);
    if (SUCCEEDED(hr)) hr = c_context->SetEffect(e_context);
    if (SUCCEEDED(hr)) hr = e_context->SetOpacity(0.0f);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_edge, &s_edge, 1, h);
    if (SUCCEEDED(hr)) hr = PaintSolid(s_edge, 1, h, Mix(g_color,RGB(0,0,0),22));
    if (SUCCEEDED(hr)) hr=NewVisualSurface(&c_volume,&s_volume,S(68),S(252));
    if (SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_volume);
    if (SUCCEEDED(hr)) hr=c_volume->SetEffect(e_volume);
    if (SUCCEEDED(hr)) hr=c_volume->SetContent(NULL);
    if (SUCCEEDED(hr)) hr=NewVisualSurface(&c_volumeTip,&s_volumeTip,S(40),S(32));
    if (SUCCEEDED(hr)) hr=c_volumeTip->SetContent(NULL);
    if (SUCCEEDED(hr)) hr=NewVisualSurface(&c_settingsMenu,&s_settingsMenu,S(304),h);
    if (SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_settingsMenu);
    if (SUCCEEDED(hr)) hr=c_settingsMenu->SetEffect(e_settingsMenu);
    if (SUCCEEDED(hr)) hr=c_settingsMenu->SetContent(NULL);
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_fade);
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_title);
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_label);
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_box);
    if (SUCCEEDED(hr)) hr = c_fade->SetEffect(e_fade);
    if (SUCCEEDED(hr)) hr = c_title->SetEffect(e_title);
    if (SUCCEEDED(hr)) hr = c_label->SetEffect(e_label);
    if (SUCCEEDED(hr)) hr = c_box->SetEffect(e_box);
    if (SUCCEEDED(hr)) hr = c_title->SetOffsetY((float)S(TITLE_Y));
    if (SUCCEEDED(hr)) hr = c_label->SetOffsetY((float)S(LABEL_Y));
    if (SUCCEEDED(hr)) hr = c_box->SetOffsetY((float)S(BOX_Y));
    if (SUCCEEDED(hr)) hr = c_rows->SetOffsetY((float)S(LIST_Y));
    if (SUCCEEDED(hr)) hr = PaintSolid(s_bg, w, h, g_flashOn ? g_flash : g_color);
    if (SUCCEEDED(hr)) hr = PaintSolid(s_fade, w, h, g_color);
    if (SUCCEEDED(hr)) hr = PaintText(s_title, tw, S(TITLE_H), L"Search", f_title);
    if (SUCCEEDED(hr)) hr = PaintScopeLabel();
    if (SUCCEEDED(hr)) hr = PaintBox();
    if (SUCCEEDED(hr)) hr = PaintRows();
    if (SUCCEEDED(hr)) hr = PaintScrollbar();
    if (FAILED(hr)) GfxRelease();
    return hr;
}
static HRESULT AnimateScalar(IDCompositionVisual* visual, IDCompositionEffectGroup* effect, float base, float span,
                             double delayMs, double durationMs, const Bz& curve) {
    IDCompositionAnimation* a = NULL;
    HRESULT hr = c_device->CreateAnimation(&a);
    double end = (delayMs + durationMs) / 1000.0;
    const int n = 120;
    for (int i = 0; SUCCEEDED(hr) && i < n; ++i) {
        double t0 = end*i/n, t1 = end*(i+1)/n;
        double p0 = (t0*1000.0-delayMs)/durationMs, p1 = (t1*1000.0-delayMs)/durationMs;
        double y0 = base + span*(1.0-BezierY(curve,p0));
        double y1 = base + span*(1.0-BezierY(curve,p1));
        hr = a->AddCubic(t0, (float)y0, (float)((y1-y0)/(t1-t0)), 0.0f, 0.0f);
    }
    if (SUCCEEDED(hr)) hr = a->End(end, base);
    if (SUCCEEDED(hr)) hr = effect ? effect->SetOpacity(a) : visual->SetOffsetX(a);
    ComRelease(a);
    return hr;
}
static HRESULT GfxStartShow() {
    HRESULT hr = AnimateScalar(c_root, NULL, 0, (float)c_w, 0, PanelShowDur(), g_bzPanelShow);
    float content = (float)ContentPx();
    float titleContent = (float)ContentTitlePx();
    double groupDelay = ContentGroupDelay();
    if (SUCCEEDED(hr)) hr = AnimateScalar(c_title, NULL, (float)S(TITLE_X), titleContent, ElemDelay(0), SlideDur(), g_bzSlide);
//maybe vibecoding is easy but the resault are basiclly some shit
//aww man i fucked up my self
//maybe no sleep tonight heh?
    if (SUCCEEDED(hr)) hr = AnimateScalar(c_label, NULL, (float)S(TITLE_X), content, groupDelay, SlideDur(), g_bzSlide);
    if (SUCCEEDED(hr)) hr = AnimateScalar(c_box, NULL, (float)S(BOX_X), content, groupDelay, SlideDur(), g_bzSlide);
    if (g_flashOn) {
        if (SUCCEEDED(hr)) hr = AnimateScalar(NULL, e_fade, 1, -1, (double)g_flashDelay, FadeDur(), g_bzFade);
    } else if (SUCCEEDED(hr)) hr = e_fade->SetOpacity(1.0f);
    if(p_mode==MODE_SEARCH) {
        if (SUCCEEDED(hr)) hr = AnimateScalar(NULL, e_title, 1, -1, 0, ContentFadeDur(), g_bzContentFade);
        if (SUCCEEDED(hr)) hr = AnimateScalar(NULL, e_label, 1, -1, 0, ContentFadeDur(), g_bzContentFade);
        if (SUCCEEDED(hr)) hr = AnimateScalar(NULL, e_box, 1, -1, 0, ContentFadeDur(), g_bzContentFade);
    } else {
        if (SUCCEEDED(hr)) hr=e_title->SetOpacity(0.0f);
        if (SUCCEEDED(hr)) hr=e_label->SetOpacity(0.0f);
        if (SUCCEEDED(hr)) hr=e_box->SetOpacity(0.0f);
        if (SUCCEEDED(hr)) hr=p_mode==MODE_DEVICES ? StartDevicesContent() : StartSettingsContent();
    }
    if (SUCCEEDED(hr)) hr = c_device->Commit();
    return hr;
}
static HRESULT GfxStartHide(double currentX) {
    HRESULT hr = AnimateScalar(c_root, NULL, (float)c_w, (float)(currentX-c_w), 0, HideDur(), g_bzPanelHide);
    if (SUCCEEDED(hr)) hr = c_device->Commit();
    return hr;
}

struct SettingEntry { const wchar_t* name; const wchar_t* command; };
static const SettingEntry kSettings[] = {
    {L"Game Mode settings", L"ms-settings:gaming-gamemode"},
    {L"Connect to a network", L"ms-settings:network"},
    {L"Project to a second screen", L"DisplaySwitch.exe"},
    {L"Display settings", L"ms-settings:display"},
    {L"Sound settings", L"ms-settings:sound"},
    {L"Bluetooth settings", L"ms-settings:bluetooth"},
    {L"Wi-Fi settings", L"ms-settings:network-wifi"},
    {L"Windows Update settings", L"ms-settings:windowsupdate"},
    {L"Personalization settings", L"ms-settings:personalization"},
    {L"Power settings", L"ms-settings:powersleep"},
    {L"Installed apps", L"ms-settings:appsfeatures"},
};
static std::wstring ExactSystemExecutable(const std::wstring& q) {
    if (q.empty() || q.size() > 64) return L"";
    std::wstring base=q;
    if (base.size()>4 && _wcsicmp(base.c_str()+base.size()-4,L".exe")==0) base.resize(base.size()-4);
    if (base.empty()) return L"";
    for (wchar_t c:base) if (!((c>=L'a'&&c<=L'z') || (c>=L'A'&&c<=L'Z') || (c>=L'0'&&c<=L'9') || c==L'_' || c==L'-')) return L"";
    wchar_t dirs[2][MAX_PATH] = {};
    UINT a=GetSystemDirectoryW(dirs[0],MAX_PATH), b=GetWindowsDirectoryW(dirs[1],MAX_PATH);
    for (int i=0;i<2;++i) {
        UINT len=i==0?a:b; if (!len || len>=MAX_PATH) continue;
        std::wstring path=std::wstring(dirs[i])+L"\\"+base+L".exe";
        DWORD attrs=GetFileAttributesW(path.c_str());
        if (attrs!=INVALID_FILE_ATTRIBUTES && !(attrs&FILE_ATTRIBUTE_DIRECTORY)) return path;
    }
    return L"";
}
static void UpdateResults() {
    wchar_t buf[512];
    GetWindowTextW(p_edit, buf, 512);
    std::wstring q = buf;
    if (p_scrollQuery != q || p_scrollScope != p_scope) {
        ClearQueuedContextPrefetch();
        p_scroll=0; p_wheelRemainder=0; p_scrollQuery=q; p_scrollScope=p_scope;
    }
    ClearRows();
    QueueIndexQuery((p_scope == 0 || p_scope == 2) ? q : L"");
    if (!q.empty()) {
        RefreshApps();
        std::wstring lq = Lower(q.c_str());
        struct M { int score; std::wstring name, lname, cmd, path; bool setting, modern; std::vector<BYTE> pidl; bool modernSetting=false; std::wstring activation; };
        std::vector<M> matches;
        for (const auto& a : g_apps) {
            int score = Score(a.lname, lq);
            if (score >= 0 && (a.setting ? (p_scope == 0 || p_scope == 1) : p_scope == 0))
                matches.push_back({score, a.name, a.lname, a.command.empty()?a.path:a.command, a.path, a.setting, a.modern, a.pidl, a.modernSetting, a.activation});
        }
        if (p_scope == 0 || p_scope == 1) {
            for (const auto& a:g_modernSettings) {
                int score=Score(a.lname,lq);
                if (score<0 && !a.keywords.empty() && Score(a.keywords,lq)>=0) score=3;
                if (score>=0) matches.push_back({score,a.name,a.lname,L"",L"",true,true,{},true,a.activation});
            }
        }
        if (p_scope == 0) {
            std::wstring executable=ExactSystemExecutable(q);
            if (!executable.empty()) matches.push_back({0, q, Lower(q.c_str()), executable, executable, false, false});
        }
        for (const auto& setting : kSettings) {
            std::wstring lname = Lower(setting.name);
            int score = Score(lname, lq);
            if ((p_scope == 0 || p_scope == 1) && score >= 0) matches.push_back({score, setting.name, lname, setting.command, L"", true, false, {}, _wcsnicmp(setting.command,L"ms-settings:",12)==0, L""});
        }
        std::sort(matches.begin(), matches.end(), [](const M& x, const M& y) {
            if (x.setting != y.setting) return !x.setting;
            if (x.score != y.score) return x.score < y.score;
            if (x.lname != y.lname) return x.lname < y.lname;
            return x.modern && !y.modern;
        });
        std::vector<std::wstring> seen;
        size_t cap = (p_scope == 1 || p_scope == 2) ? 200 : (g_maxResults > 0 ? (size_t)g_maxResults : 8);
        for (const auto& entry : matches) {
            if (p_rows.size() >= cap) break;
            if (std::find(seen.begin(), seen.end(), entry.lname) != seen.end()) continue;
            seen.push_back(entry.lname);
            Row row;
            row.text = entry.name; row.cmd = entry.cmd; row.path = entry.path; row.setting = entry.setting; row.pidl = entry.pidl; row.modernSetting=entry.modernSetting; row.activation=entry.activation;
            p_rows.push_back(std::move(row));
        }
        //matched file system for example if you type "regedi" nothing appears but if you type "regedit" it shows regedit hahaha
        if ((p_scope == 0 || p_scope == 2) && p_indexQuery == q) {
            std::vector<std::wstring> seenPaths;
            for (const Row& existing : p_rows) if (!existing.path.empty()) seenPaths.push_back(Lower(existing.path.c_str()));
            wchar_t winDir[MAX_PATH] = {}; UINT winLen=GetWindowsDirectoryW(winDir,MAX_PATH);
            std::wstring winPrefix = winLen && winLen<MAX_PATH ? Lower(winDir) + L"\\" : L"";
            for (const auto& f : p_indexFiles) {
                if (p_rows.size() >= cap) break;
                std::wstring key=Lower(f.path.c_str());
                if (std::find(seenPaths.begin(),seenPaths.end(),key)!=seenPaths.end()) continue;
                if (!winPrefix.empty() && key.compare(0,winPrefix.size(),winPrefix)==0 &&
                    key.size()>4 && key.compare(key.size()-4,4,L".exe")==0) {
                    size_t slash=key.find_last_of(L"\\/");
                    std::wstring base=key.substr(slash==std::wstring::npos?0:slash+1);
                    if (base.size()>4) base.resize(base.size()-4);
                    std::wstring typed=Lower(q.c_str());
                    if (typed.size()>4 && typed.compare(typed.size()-4,4,L".exe")==0) typed.resize(typed.size()-4);
                    if (typed!=base) continue;
                }
                seenPaths.push_back(key);
                Row row; row.text=f.name; row.cmd=f.path; row.path=f.path; row.file=true;
                p_rows.push_back(std::move(row));
            }
        }
        std::wstring ft, wt;
        EnterCriticalSection(&g_cs); ft = g_fileTpl; wt = g_webTpl; LeaveCriticalSection(&g_cs);
        if ((p_scope == 0 && g_filesRow || p_scope == 2) && !ft.empty()) {
            Row row; row.text = q; row.cmd = Fill(ft, q); row.action = true;
            p_rows.push_back(std::move(row));
        }
        if (p_scope == 0 && !wt.empty()) {
            Row row; row.text = L"Search the web for \u201C" + q + L"\u201D";
            row.cmd = Fill(wt, q); row.action = true;
            p_rows.push_back(std::move(row));
        }
        if (p_scope == 3 || p_scope == 4) {
            Row row; row.text = q; row.action = true;
            row.cmd = (p_scope == 3 ? L"https://www.bing.com/images/search?q=" : L"https://www.bing.com/videos/search?q=") + UrlEncode(q);
            p_rows.push_back(std::move(row));
        }
        if (!p_rows.empty() && !p_rows[0].setting && !p_rows[0].file && !p_rows[0].action) p_sel = 0;
    }
    p_scroll=std::min(p_scroll,ScrollMax());
    PrefetchContextRows();
    InvalidatePane();
}
static void MoveEditOffscreen() {
    if (!p_edit) return;
    int dx = S(PANEL_W) + S(80);
    if (SetWindowPos(p_edit, NULL, p_editX + dx, p_editY, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE)) p_editDx = dx;
}
static void MaskEditSurface() {
    if (!p_edit || p_editRegionHidden) return;
    HRGN empty=CreateRectRgn(0,0,0,0);
    if (!empty) return;
    if (SetWindowRgn(p_edit,empty,TRUE)) p_editRegionHidden=true;
    else { DeleteObject(empty); Wh_Log(L"[search-pane] failed to mask EDIT surface: %lu",GetLastError()); }
}
static void UnmaskEditSurface() {
    if (!p_edit || !p_editRegionHidden) return;
    if (SetWindowRgn(p_edit,NULL,TRUE)) p_editRegionHidden=false;
    else Wh_Log(L"[search-pane] failed to restore EDIT surface: %lu",GetLastError());
}

static void HideEditForFlyout() {
    if (!p_edit || p_editHiddenForFlyout) return;
    p_editHiddenForFlyout=true;
    if (!SetLayeredWindowAttributes(p_edit,0,0,LWA_ALPHA))
        Wh_Log(L"[scope-fix] alpha hide failed error=%lu",GetLastError());
    if (GetFocus()==p_edit) SetFocus(p_wnd);
    ShowWindow(p_edit,SW_HIDE);
    MoveEditOffscreen();
}
static void RestoreEditAfterFlyout(bool focus) {
    if (!p_edit || p_scopeOpen) return;
    UnmaskEditSurface();
    if (p_editHiddenForFlyout) {
        if (!SetLayeredWindowAttributes(p_edit,0,255,LWA_ALPHA))
            Wh_Log(L"[scope-fix] alpha restore failed error=%lu",GetLastError());
        ShowWindow(p_edit,SW_SHOWNA); p_editHiddenForFlyout=false;
    }
    if (focus && (p_state==SHOWN || p_state==SHOWING)) SetFocus(p_edit);
}
static void CancelEditRestore() {
    if (p_wnd) KillTimer(p_wnd,kEditRestoreTimer);
    p_editRestorePending=false;
}
static void ScheduleEditRestore() {
    if (p_state!=SHOWN || p_scopeOpen || p_contextOpen || scopeFading || contextFading) return;
    p_editRestorePending=true;
    if (!SetTimer(p_wnd,kEditRestoreTimer,60,NULL)) {
        if (c_device) c_device->WaitForCommitCompletion();
        p_editRestorePending=false; PlaceEdit(0); RestoreEditAfterFlyout(true);
    }
}

static void FinishScopeFade() {
    if(p_wnd) KillTimer(p_wnd,kScopeFadeTimer);
    if(!scopeFading) return;
    scopeFading=false;
    if(c_scope) c_scope->SetContent(NULL);
    if(c_root && c_scope && c_scopeAttached && SUCCEEDED(c_root->RemoveVisual(c_scope))) c_scopeAttached=false;
    if(c_device) {HRESULT hr=c_device->Commit();if(SUCCEEDED(hr)) c_device->WaitForCommitCompletion();}
    ScheduleEditRestore();
}
static void CloseScopeMenu() {
    if(!p_scopeOpen) return;
    p_scopeOpen=false;p_scopeHover=-1;scopeFading=true;
    HRESULT hr=(c_device && e_scope)?AnimateScalar(NULL,e_scope,0,1,0,100,g_bzContentFade):E_FAIL;
    if(SUCCEEDED(hr))hr=c_device->Commit();
    if(FAILED(hr) || !SetTimer(p_wnd,kScopeFadeTimer,120,NULL))FinishScopeFade();
    InvalidatePane();
}
static void OpenScopeMenu() {
    if (p_contextOpen) CloseContextMenu();
    if (p_scopeOpen || p_state != SHOWN || !c_device) return;
    FinishScopeFade(); CancelEditRestore();
    p_scopeOpen = true; p_scopeHover = -1;
    HideEditForFlyout(); MaskEditSurface();
    HRESULT attach=c_scope->SetContent(s_scope);
    if (SUCCEEDED(attach) && !c_scopeAttached) {
        attach=c_root->AddVisual(c_scope,FALSE,NULL);
        if (SUCCEEDED(attach)) c_scopeAttached=true;
    }
    Wh_Log(L"[scope-fix] open attach=0x%08lx hidden=%d visible=%d",(unsigned long)attach,(int)p_editHiddenForFlyout,(int)IsWindowVisible(p_edit));
    if (FAILED(attach)) { CloseScopeMenu(); return; }
    GfxRefresh(); MoveEditOffscreen();
    HRESULT hr = PaintScopeMenu();
    if (SUCCEEDED(hr)) {
        IDCompositionAnimation *opacity = NULL, *offset = NULL;
        hr = c_device->CreateAnimation(&opacity);
        if (SUCCEEDED(hr)) hr = opacity->AddCubic(0, 0, 12.5f, 0, 0);
        if (SUCCEEDED(hr)) hr = opacity->End(0.08, 1);
        if (SUCCEEDED(hr)) hr = e_scope->SetOpacity(opacity);
        if (SUCCEEDED(hr)) hr = c_device->CreateAnimation(&offset);
        if (SUCCEEDED(hr)) {
            const double dur = 0.25; const int steps = 48;
            for (int i=0; SUCCEEDED(hr) && i<steps; ++i) {
                double t0=dur*i/steps, t1=dur*(i+1)/steps;
                double u0=t0/dur, u1=t1/dur;
                double y0=S(SCOPE_Y)-S(10)*(1-u0)*(1-u0)*(1-u0);
                double y1=S(SCOPE_Y)-S(10)*(1-u1)*(1-u1)*(1-u1);
                hr=offset->AddCubic(t0,(float)y0,(float)((y1-y0)/(t1-t0)),0,0);
            }
            if (SUCCEEDED(hr)) hr=offset->End(dur,(float)S(SCOPE_Y));
            if (SUCCEEDED(hr)) hr=c_scope->SetOffsetY(offset);
        }
        if (SUCCEEDED(hr)) hr=c_device->Commit();
        ComRelease(opacity); ComRelease(offset);
    }
    if (FAILED(hr)) { Wh_Log(L"[search-pane] scope flyout failed: 0x%08lx", (unsigned long)hr); CloseScopeMenu(); }
}
static int ScopeAt(int x, int y) {
    if (x < S(SCOPE_X+2) || x >= S(SCOPE_X+SCOPE_W-2)) return -1;
    int yy = y-S(SCOPE_Y+SCOPE_TOP);
    if (yy < 0 || yy >= S(5*SCOPE_ITEM_H)) return -1;
    return std::min(4, yy/std::max(1,S(SCOPE_ITEM_H)));
}
static void ChooseScope(int n) {
    if (n < 0 || n >= 5) return;
    p_scope=n; CloseScopeMenu(); UpdateResults();
}
static double ShowEndMs() {
    double end = std::max(PanelShowDur(), SlideDur() + (ContentPx() > 0 ? ContentGroupDelay() : 0.0));
    end = std::max(end, ContentFadeDur());
    if (g_flashOn) end = std::max(end, (double)g_flashDelay + FadeDur());
    return end;
}
static void ShowPane() {
    p_switchWaiting=false;
    RememberExternalForeground();
    CaptureKeyboardTarget();
    RefreshKeyboard();
    CancelEditRestore();
    KillTimer(p_wnd, kMotionTimer);
    POINT pt; GetCursorPos(&pt);
    MONITORINFO mi = {sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY), &mi)) return;
    SetWindowPos(p_wnd, HWND_TOPMOST, mi.rcMonitor.right-1, mi.rcMonitor.top, 1, 1,
                 SWP_NOACTIVATE);
    UINT dpi = GetDpiForWindow(p_wnd);
    p_dpi = dpi ? dpi : 96;
    if (!p_fTitle || p_resDpi != p_dpi || p_resColor != g_color) BuildResources();
    ReadThemeAnim(p_wnd);
    int w = S(PANEL_W);
    p_xTo = mi.rcMonitor.right - w; p_xFrom = mi.rcMonitor.right;
    p_y = mi.rcMonitor.top; p_h = mi.rcMonitor.bottom - mi.rcMonitor.top;
    SetWindowPos(p_wnd, HWND_TOPMOST, p_xTo, p_y, w, p_h, SWP_NOACTIVATE);
    p_scope = 0; p_scopeHover = -1; p_scopeOpen = false;
    p_scroll=0; p_scrollHover=false; p_scrollDrag=false; p_scrollQuery.clear(); p_scrollScope=-1;
    LayoutEdit(); ClearRows(); SetWindowTextW(p_edit, L"");
    p_state = SHOWING;
    if(p_mode==MODE_SETTINGS) {PollVolume(); brightnessAvailable=false; brightnessLevel=-1; QueueBrightness(false,0); SetTimer(p_wnd,kVolumePollTimer,800,NULL);}
    MoveEditOffscreen();
    RestoreEditAfterFlyout(false);
    HRESULT hr = GfxInit(w, p_h);
    if (SUCCEEDED(hr)) hr = GfxStartShow();
    if (FAILED(hr)) {
        Wh_Log(L"[search-pane] DirectComposition show failed: 0x%08lx", (unsigned long)hr);
        KillTimer(p_wnd,kVolumePollTimer); GfxRelease(); p_state = HIDDEN; ShowWindow(p_wnd, SW_HIDE); return;
    }
    p_animStart = NowMs(); p_animating = true;
    p_graceUntil = p_animStart + 400;
    ShowWindow(p_wnd, SW_SHOWNOACTIVATE);
    SetForegroundWindow(p_wnd);
    if(p_mode!=MODE_SEARCH) {HideEditForFlyout(); MaskEditSurface(); SetFocus(p_wnd);}
    else SetFocus(p_edit);
    InvalidatePane();
    if (!SetTimer(p_wnd, kMotionTimer, (UINT)(ShowEndMs()+25.0), NULL)) {
        p_state = SHOWN; p_animating = false; if(p_mode==MODE_SEARCH) {PlaceEdit(0); RestoreEditAfterFlyout(true);} InvalidatePane();
    }
}
static void HidePane() {
    if (p_state == HIDDEN || p_state == HIDING) return;
    if(p_deviceSwitchPending) {KillTimer(p_wnd,kDeviceSwitchPhaseTimer);p_deviceSwitchPending=false;}
    if(p_mode==MODE_DEVICES) CancelDevicePress();
    KillTimer(p_wnd,kMenuActionTimer);menuPendingAction=-1;CancelKeyboardSwitch();
    KillTimer(p_wnd,kSwitchTimer); p_switchWaiting=false; KillTimer(p_wnd,kSettingPressTimer); settingsPending=-1; ResetSettingsPress();
    KillTimer(p_wnd,kVolumePollTimer); CloseVolumeImmediate(); CloseSettingsMenu();
    CloseContextMenu();
    CloseScopeMenu();
    CancelEditRestore();
    KillTimer(p_wnd,kScrollArrowTimer);
    p_scrollArrowDir=0; p_scrollArrowInside=false; p_scrollDrag=false;
    if (GetCapture()==p_wnd) ReleaseCapture();
    ResetPress();
    KillTimer(p_wnd, kMotionTimer);
    double offset = p_state == SHOWING ? c_w * (1.0 - BezierY(g_bzPanelShow, (NowMs()-p_animStart)/PanelShowDur())) : 0.0;
    p_state = HIDING; p_animating = true; p_animStart = NowMs();
    HRESULT hr = GfxRefresh();
    MoveEditOffscreen();
    if (SUCCEEDED(hr)) hr = GfxStartHide(offset);
    if (FAILED(hr) || !SetTimer(p_wnd, kMotionTimer, (UINT)(HideDur()+25.0), NULL)) {
        ShowWindow(p_wnd, SW_HIDE); p_state = HIDDEN; p_animating = false;
        ClearRows(); GfxRelease();
    }
}
static void TogglePane() {
    if (p_state == SHOWN || p_state == SHOWING) HidePane(); else ShowPane();
}
static void RunRow(int i) {
    std::wstring cmd, resultName, activation;
    std::vector<BYTE> resultPidl;
    if (i >= 0 && i < (int)p_rows.size()) {
        cmd = p_rows[i].cmd;
        if (p_rows[i].setting) { resultName=p_rows[i].text; resultPidl=p_rows[i].pidl; activation=p_rows[i].activation; }
    } else {
        wchar_t buf[512];
        GetWindowTextW(p_edit, buf, 512);
        std::wstring ft;
        EnterCriticalSection(&g_cs); ft = g_fileTpl; LeaveCriticalSection(&g_cs);
        if (buf[0] && (p_scope == 0 || p_scope == 2) && !ft.empty()) cmd = Fill(ft, buf);
        else if (buf[0] && (p_scope == 3 || p_scope == 4))
            cmd = (p_scope == 3 ? L"https://www.bing.com/images/search?q=" : L"https://www.bing.com/videos/search?q=") + UrlEncode(buf);
    }
    if (cmd.empty() && resultPidl.empty() && activation.empty()) return;
    HidePane();
    if (!activation.empty()) {
        IApplicationActivationManager* manager=NULL;
        HRESULT hr=CoCreateInstance(CLSID_ApplicationActivationManager,NULL,CLSCTX_LOCAL_SERVER,__uuidof(IApplicationActivationManager),(void**)&manager);
        DWORD pid=0;
        if (SUCCEEDED(hr) && manager) {
            hr=manager->ActivateApplication(L"windows.immersivecontrolpanel_cw5n1h2txyewy!microsoft.windows.immersivecontrolpanel",activation.c_str(),AO_NONE,&pid);
            manager->Release();
        }
        Wh_Log(L"[modern-settings] activate name=%s hr=0x%08lx",resultName.c_str(),(unsigned long)hr);
        if (SUCCEEDED(hr)) return;
        std::wstring fallback=ModernSettingsUri(resultName);
        if (fallback!=L"ms-settings:") Launch(fallback);
        return;
    }
    if (!resultPidl.empty()) {
        SHELLEXECUTEINFOW si={}; si.cbSize=sizeof(si);
        si.fMask=SEE_MASK_INVOKEIDLIST; si.lpVerb=NULL;
        si.lpIDList=resultPidl.data(); si.nShow=SW_SHOWNORMAL;
        SetLastError(0);
        BOOL ok=ShellExecuteExW(&si); DWORD err=ok ? 0 : GetLastError();
        Wh_Log(L"[settings-pidl] name=%s bytes=%u dispatch=%d error=%lu", resultName.c_str(), (unsigned)resultPidl.size(), (int)ok, (unsigned long)err);
        if (ok) return;
    }
    if (!resultName.empty()) Wh_Log(L"[settings-pidl] fallback name=%s command=%s", resultName.c_str(), cmd.c_str());
    if (!cmd.empty()) Launch(cmd);
}
static void ScrollTo(int value) {
    int next=std::max(0,std::min(ScrollMax(),value));
    if (next==p_scroll) return;
    if (p_pressed>=0) ResetPress();
    p_scroll=next; p_hover=-1; PrefetchContextRows(); InvalidatePane();
}
static void EnsureRowVisible(int i) {
    if (i<0 || i >= (int)p_rows.size()) return;
    int top=RowTop(i), bottom=top+RowHeight(i), view=ScrollViewport();
    if (top<p_scroll) ScrollTo(top);
    else if (bottom>p_scroll+view) ScrollTo(bottom-view);
}
static void WheelScroll(WPARAM wp) {
    p_wheelRemainder += (short)HIWORD(wp);
    int ticks=p_wheelRemainder/WHEEL_DELTA;
    p_wheelRemainder %= WHEEL_DELTA;
    if (!ticks) return;
    UINT lines=3; SystemParametersInfoW(SPI_GETWHEELSCROLLLINES,0,&lines,0);
    int distance=(lines==WHEEL_PAGESCROLL) ? ScrollViewport() : S(ROW_H)*(int)std::min(lines,20u);
    ScrollTo(p_scroll-ticks*distance);
}
static void ShowRowContextMenu(int i, POINT pt);
static LRESULT CALLBACK EditProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CONTEXTMENU: {
        POINT pt={(int)(short)LOWORD(lp),(int)(short)HIWORD(lp)};
        if (pt.x==-1 && pt.y==-1) { RECT r={}; GetWindowRect(h,&r); pt.x=r.left; pt.y=r.top; }
        if (p_state==SHOWN && !p_scopeOpen) ShowEditContextMenu(pt);
        return 0;
    }
    case WM_MOUSEWHEEL:
        if (!p_scopeOpen && !p_contextOpen) WheelScroll(wp);
        return 0;
    case WM_KEYDOWN:
        if (p_contextOpen) {
            if (wp == VK_ESCAPE) { CloseContextMenu(); return 0; }
            if (wp == VK_DOWN || wp == VK_UP) {
                int count=(int)p_contextCommands.size();
                if (count) p_contextHover=std::max(0,std::min(count-1,(p_contextHover<0 ? 0 : p_contextHover+(wp==VK_DOWN?1:-1))));
                InvalidatePane(); return 0;
            }
            if (wp == VK_RETURN) { if (p_contextHover>=0) ExecuteContext(p_contextHover); else CloseContextMenu(); return 0; }
        }
        if (p_scopeOpen) {
            if (wp == VK_ESCAPE) { CloseScopeMenu(); return 0; }
            if (wp == VK_DOWN || wp == VK_UP) {
                int i = p_scopeHover >= 0 ? p_scopeHover : p_scope;
                p_scopeHover = std::max(0, std::min(4, i + (wp == VK_DOWN ? 1 : -1)));
                InvalidatePane(); return 0;
            }
            if (wp == VK_RETURN) { ChooseScope(p_scopeHover >= 0 ? p_scopeHover : p_scope); return 0; }
        }
        if ((wp == VK_F4 || (wp == VK_DOWN && (GetKeyState(VK_MENU)&0x8000))) && p_state == SHOWN) { OpenScopeMenu(); return 0; }
        if ((wp == VK_APPS || (wp == VK_F10 && (GetKeyState(VK_SHIFT)&0x8000))) && p_sel >= 0 && p_sel < (int)p_rows.size()) {
            EnsureRowVisible(p_sel);
            POINT pt = {S(90), S(LIST_Y)+RowTop(p_sel)-p_scroll+RowHeight(p_sel)/2};
            ClientToScreen(p_wnd, &pt); ShowRowContextMenu(p_sel, pt); return 0;
        }
        if (wp == VK_RETURN) { RunRow(p_sel); return 0; }
        if (wp == VK_ESCAPE) {
            if (GetWindowTextLengthW(h) > 0) SetWindowTextW(h, L""); else HidePane();
            return 0;
        }
        if (wp == VK_DOWN && !p_rows.empty()) { p_sel = std::min(p_sel + 1, (int)p_rows.size() - 1); EnsureRowVisible(p_sel); InvalidatePane(); return 0; }
        if (wp == VK_UP && !p_rows.empty()) { p_sel = std::max(p_sel - 1, 0); EnsureRowVisible(p_sel); InvalidatePane(); return 0; }
        break;
    case WM_CHAR:
        if (wp == VK_RETURN || wp == VK_ESCAPE) return 0;
        if (p_scopeOpen && wp >= 32) CloseScopeMenu();
        if (p_contextOpen && wp >= 32) CloseContextMenu();
        break;
    case WM_SETFOCUS:
    case WM_KILLFOCUS: {
        LRESULT r = CallWindowProcW(p_editProc, h, msg, wp, lp);
        InvalidatePane();
        return r;
    }
    }
    return CallWindowProcW(p_editProc, h, msg, wp, lp);
}
static int RowAt(int y) {
    int relative = y - S(LIST_Y);
    if (relative < 0 || relative >= ScrollViewport()) return -1;
    relative += p_scroll;
    for (int i = 0; i < (int)p_rows.size(); ++i) {
        int top = RowTop(i);
        if (relative >= top && relative < top + RowHeight(i)) return i;
    }
    return -1;
}
static void ReadNativeCommands(HMENU menu, IContextMenu* context, std::vector<NativeCommand>& out, int depth=0) {
    if (!menu || !context || depth>3) return;
    int count=GetMenuItemCount(menu);
    for (int i=0;i<count;++i) {
        wchar_t text[512] = {};
        MENUITEMINFOW mi = {}; mi.cbSize=sizeof(mi); mi.fMask=MIIM_FTYPE|MIIM_STATE|MIIM_ID|MIIM_SUBMENU|MIIM_STRING;
        mi.dwTypeData=text; mi.cch=511;
        if (!GetMenuItemInfoW(menu,i,TRUE,&mi) || (mi.fType & MFT_SEPARATOR) || (mi.fState & (MFS_DISABLED|MFS_GRAYED))) continue;
        if (mi.hSubMenu) { ReadNativeCommands(mi.hSubMenu,context,out,depth+1); continue; }
        if (mi.wID<1 || mi.wID>0x7fff) continue;
        wchar_t verb[256] = {};
        context->GetCommandString(mi.wID-1,GCS_VERBW,NULL,(LPSTR)verb,sizeof(verb)/sizeof(verb[0]));
        std::wstring label;
        for (const wchar_t* q=text; *q && *q!=L'\t'; ++q) if (*q!=L'&') label+=*q;
        out.push_back({label,Lower(verb),mi.wID});
    }
}
static bool FindNative(const std::vector<NativeCommand>& items, const wchar_t* words, const wchar_t* verb1,
                       const wchar_t* verb2, NativeCommand& found) {
    for (const auto& c : items) {
        std::wstring l=Lower(c.label.c_str());
        if ((words && l==words) || (verb1 && c.verb==verb1) || (verb2 && c.verb==verb2)) { found=c; return true; }
    }
    return false;
}
struct ContextJob { bool invoke=false; std::wstring path, label, verb; };
struct ContextCacheEntry { DWORD tick=0; std::vector<NativeCommand> commands; };
static HANDLE g_contextWake=NULL, g_contextQuit=NULL, g_contextWorker=NULL;
static std::deque<ContextJob> g_contextJobs;
static std::wstring g_contextInFlight;
static std::map<std::wstring,ContextCacheEntry> g_contextCache;
static bool p_contextPointerDown=false;
static int p_contextDownIndex=-1;
static bool p_contextIsFile=false, p_contextIsModern=false, p_contextIsPc=false;
static int p_contextAnchorX=0, p_contextRowTop=0, p_contextRowBottom=0;

static bool CachedContext(const std::wstring& path, std::vector<NativeCommand>& out) {
    std::wstring key=Lower(path.c_str()); bool ok=false;
    EnterCriticalSection(&g_cs);
    auto it=g_contextCache.find(key);
    if (it!=g_contextCache.end() && GetTickCount()-it->second.tick < 15000) { out=it->second.commands; ok=true; }
    LeaveCriticalSection(&g_cs);
    return ok;
}
static void QueueContextInspect(const std::wstring& path, bool priority) {
    if (!g_contextWake || !g_contextWorker || path.empty()) return;
    std::wstring key=Lower(path.c_str());
    EnterCriticalSection(&g_cs);
    auto cache=g_contextCache.find(key);
    bool cached=cache!=g_contextCache.end() && GetTickCount()-cache->second.tick<15000;
    bool duplicate=(g_contextInFlight==key);
    for (auto it=g_contextJobs.begin(); it!=g_contextJobs.end(); ++it) {
        if (!it->invoke && Lower(it->path.c_str())==key) {
            duplicate=true;
            if (priority) { ContextJob job=std::move(*it); g_contextJobs.erase(it); g_contextJobs.push_front(std::move(job)); }
            break;
        }
    }
    if (!cached && !duplicate) {
        int queued=0; for (const auto& job:g_contextJobs) if (!job.invoke) ++queued;
        if (queued>=12 && priority) {
            for (auto it=g_contextJobs.end(); it!=g_contextJobs.begin();) {
                --it; if (!it->invoke) { g_contextJobs.erase(it); --queued; break; }
            }
        }
        if (queued<12) {
            ContextJob job; job.path=path;
            if (priority) g_contextJobs.push_front(std::move(job)); else g_contextJobs.push_back(std::move(job));
        }
    }
    LeaveCriticalSection(&g_cs); SetEvent(g_contextWake);
}
static void QueueContextInvoke(const std::wstring& path, const std::wstring& label, const std::wstring& verb) {
    if (!g_contextWake || !g_contextWorker) { Wh_Log(L"[search-pane] shell worker unavailable"); return; }
    ContextJob job; job.invoke=true; job.path=path; job.label=label; job.verb=verb;
    EnterCriticalSection(&g_cs);
    g_contextCache.erase(Lower(path.c_str()));
    g_contextJobs.push_front(std::move(job));
    LeaveCriticalSection(&g_cs); SetEvent(g_contextWake);
}
static void ClearQueuedContextPrefetch() {
    if (!g_contextWorker) return;
    EnterCriticalSection(&g_cs);
    for (auto it=g_contextJobs.begin(); it!=g_contextJobs.end();) {
        if (!it->invoke) it=g_contextJobs.erase(it); else ++it;
    }
    LeaveCriticalSection(&g_cs);
}
static void PrefetchContextRow(int i) {
    if (i<0 || i >= (int)p_rows.size()) return;
    const Row& r=p_rows[i];
    if (r.action || r.setting || r.path.empty()) return;
    if (r.file && !(r.path.size()>4 && _wcsicmp(r.path.c_str()+r.path.size()-4,L".exe")==0)) return;
    QueueContextInspect(r.path,true);
}
static void PrefetchContextRows() {
    int queued=0;
    for (int i=0; i<(int)p_rows.size() && queued<6; ++i) {
        int top=RowTop(i)-p_scroll;
        if (top+RowHeight(i)<=0 || top>=ScrollViewport()) continue;
        const Row& r=p_rows[i];
        if (r.action || r.setting || r.path.empty()) continue;
        if (r.file && !(r.path.size()>4 && _wcsicmp(r.path.c_str()+r.path.size()-4,L".exe")==0)) continue;
        QueueContextInspect(r.path,false); ++queued;
    }
}
static DWORD WINAPI ContextWorker(LPVOID) {
    HRESULT co=CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);
    HANDLE handles[2]={g_contextQuit,g_contextWake};
    while (WaitForMultipleObjects(2,handles,FALSE,INFINITE)==WAIT_OBJECT_0+1) {
        for (;;) {
            ContextJob job; bool have=false;
            EnterCriticalSection(&g_cs);
            if (!g_contextJobs.empty()) {
                job=std::move(g_contextJobs.front()); g_contextJobs.pop_front(); have=true;
                if (!job.invoke) g_contextInFlight=Lower(job.path.c_str());
            }
            LeaveCriticalSection(&g_cs);
            if (!have || WaitForSingleObject(g_contextQuit,0)==WAIT_OBJECT_0) break;
            PIDLIST_ABSOLUTE pidl=NULL; IShellFolder* parent=NULL; PCUITEMID_CHILD child=NULL;
            IContextMenu* shell=NULL; HMENU menu=NULL;
            HRESULT hr=SUCCEEDED(co) ? SHParseDisplayName(job.path.c_str(),NULL,&pidl,0,NULL) : co;
            if (SUCCEEDED(hr)) hr=SHBindToParent(pidl,__uuidof(IShellFolder),(void**)&parent,&child);
            if (SUCCEEDED(hr)) hr=parent->GetUIObjectOf(NULL,1,&child,__uuidof(IContextMenu),NULL,(void**)&shell);
            if (SUCCEEDED(hr)) { menu=CreatePopupMenu(); if (!menu) hr=E_OUTOFMEMORY; }
            if (SUCCEEDED(hr)) hr=shell->QueryContextMenu(menu,0,1,0x7fff,CMF_NORMAL);
            std::vector<NativeCommand> commands;
            if (SUCCEEDED(hr) && shell && menu) ReadNativeCommands(menu,shell,commands);
            if (job.invoke) {
                bool invoked=false;
                for (const auto& item:commands) {
                    bool same=!job.verb.empty() && item.verb==job.verb;
                    if (!same && job.verb.empty()) same=Lower(item.label.c_str())==Lower(job.label.c_str());
                    if (!same) continue;
                    CMINVOKECOMMANDINFOEX ci={}; ci.cbSize=sizeof(ci); ci.fMask=CMIC_MASK_UNICODE;
                    ci.hwnd=NULL; ci.lpVerb=MAKEINTRESOURCEA(item.id-1); ci.lpVerbW=MAKEINTRESOURCEW(item.id-1); ci.nShow=SW_SHOWNORMAL;
                    hr=shell->InvokeCommand((LPCMINVOKECOMMANDINFO)&ci); invoked=true; break;
                }
                if (!invoked || FAILED(hr)) Wh_Log(L"[search-pane] requested shell command is unavailable or failed (0x%08lx)",(unsigned long)hr);
                EnterCriticalSection(&g_cs); g_contextCache.erase(Lower(job.path.c_str())); LeaveCriticalSection(&g_cs);
            } else {
                EnterCriticalSection(&g_cs);
                ContextCacheEntry entry; entry.tick=GetTickCount(); entry.commands.swap(commands);
                if (g_contextCache.size()>=128) g_contextCache.clear();
                g_contextCache[Lower(job.path.c_str())]=std::move(entry); g_contextInFlight.clear();
                LeaveCriticalSection(&g_cs);
            }
            if (menu) DestroyMenu(menu); if (shell) shell->Release(); if (parent) parent->Release(); CoTaskMemFree(pidl);
            if (job.invoke) QueueContextInspect(job.path,true);
        }
    }
    if (SUCCEEDED(co)) CoUninitialize();
    return 0;
}

//at least i'm not vibecoding😐

static void AddNativeChoice(const std::vector<NativeCommand>& entries,
                            const wchar_t* unpinLabel, const wchar_t* pinLabel,
                            const wchar_t* unpinVerb, const wchar_t* pinVerb) {
    NativeCommand c;
    if (FindNative(entries,unpinLabel,unpinVerb,NULL,c)) p_contextCommands.push_back({c.label,CONTEXT_SHELL,c.id,c.label,c.verb});
    else if (FindNative(entries,pinLabel,pinVerb,NULL,c)) p_contextCommands.push_back({c.label,CONTEXT_SHELL,c.id,c.label,c.verb});
}
static HRESULT PaintContextMenu() {
    if (!s_context) return S_FALSE;
    SurfaceDraw d; int w=S(CONTEXT_SURFACE_W),h=S(CONTEXT_SURFACE_H);
    HRESULT hr=d.Start(s_context,w,h,0,true);
    if (SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(42,42,42)));
        c_ctx->FillRectangle(D2D1::RectF(0,0,(float)p_contextW,(float)p_contextH),d.brush);
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->FillRectangle(D2D1::RectF((float)S(2),(float)S(2),(float)(p_contextW-S(2)),(float)(p_contextH-S(2))),d.brush);
        for (int i=0;i<(int)p_contextCommands.size();++i) {
            float y=(float)S(12+i*40);
            if (i==p_contextHover) {
                d.brush->SetColor(Col(RGB(220,220,220)));
                c_ctx->FillRectangle(D2D1::RectF((float)S(2),y,(float)(p_contextW-S(2)),y+S(40)),d.brush);
            }
            d.brush->SetColor(Col(RGB(0,0,0)));
            const std::wstring& text=p_contextCommands[i].label;
            c_ctx->DrawText(text.c_str(),(UINT32)text.size(),f_row,
                D2D1::RectF((float)S(20),y,(float)(p_contextW-S(12)),y+S(40)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
    }
    return d.Finish(hr);
}
static void FinishContextFade() {
    if(p_wnd) KillTimer(p_wnd,kContextFadeTimer);
    if(!contextFading)return;
    contextFading=false;
    if(c_context)c_context->SetContent(NULL);
    if(c_device){HRESULT hr=c_device->Commit();if(SUCCEEDED(hr))c_device->WaitForCommitCompletion();}
    ScheduleEditRestore();
}
static void CloseContextMenu() {
    if(!p_contextOpen)return;
    p_contextOpen=false;p_contextHover=-1;p_contextPointerDown=false;p_contextDownIndex=-1;
    contextFading=true;
    HRESULT hr=(c_device && e_context)?AnimateScalar(NULL,e_context,0,1,0,100,g_bzContentFade):E_FAIL;
    if(SUCCEEDED(hr))hr=c_device->Commit();
    if(FAILED(hr) || !SetTimer(p_wnd,kContextFadeTimer,120,NULL))FinishContextFade();
    p_contextCommands.clear();p_contextPath.clear();p_contextIsEdit=false;
    InvalidatePane();
    if(p_contextResultsPending){p_contextResultsPending=false;if(p_wnd)PostMessageW(p_wnd,kContextResultsMessage,0,0);}
}
static void CopyPathAsFile(const std::wstring& path) {
    size_t bytes=sizeof(DROPFILES)+(path.size()+2)*sizeof(wchar_t);
    HGLOBAL data=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,bytes);
    if (!data) return;
    DROPFILES* drop=(DROPFILES*)GlobalLock(data);
    if (!drop) { GlobalFree(data); return; }
    drop->pFiles=sizeof(DROPFILES); drop->fWide=TRUE;
    memcpy((BYTE*)drop+sizeof(DROPFILES),path.c_str(),(path.size()+1)*sizeof(wchar_t)); GlobalUnlock(data);
    if (!OpenClipboard(p_wnd)) { GlobalFree(data); return; }
    if (!EmptyClipboard() || !SetClipboardData(CF_HDROP,data)) GlobalFree(data);
    CloseClipboard();
}
static void ExecuteContext(int index) {
    if (index<0 || index >= (int)p_contextCommands.size()) return;
    ContextCommand cmd=p_contextCommands[index]; std::wstring path=p_contextPath;
    CloseContextMenu();
    if (cmd.action==CONTEXT_SHELL) QueueContextInvoke(path,cmd.nativeLabel,cmd.nativeVerb);
    else if (cmd.action==CONTEXT_OPEN) Launch(path);
    else if (cmd.action==CONTEXT_APPS_SETTINGS) Launch(L"ms-settings:appsfeatures");
    else if (cmd.action==EDIT_UNDO) SendMessageW(p_edit,WM_UNDO,0,0);
    else if (cmd.action==EDIT_CUT) SendMessageW(p_edit,WM_CUT,0,0);
    else if (cmd.action==EDIT_COPY) SendMessageW(p_edit,WM_COPY,0,0);
    else if (cmd.action==EDIT_PASTE) SendMessageW(p_edit,WM_PASTE,0,0);
    else if (cmd.action==EDIT_DELETE) SendMessageW(p_edit,WM_CLEAR,0,0);
    else if (cmd.action==EDIT_SELECT_ALL) SendMessageW(p_edit,EM_SETSEL,0,-1);
    else if (cmd.action==CONTEXT_RUNAS) {
        HINSTANCE r=ShellExecuteW(p_wnd,L"runas",path.c_str(),NULL,NULL,SW_SHOWNORMAL);
        if ((INT_PTR)r<=32) Wh_Log(L"[search-pane] run as administrator failed: %d",(int)(INT_PTR)r);
    } else if (cmd.action==CONTEXT_LOCATION) {
        PIDLIST_ABSOLUTE pidl=NULL;
        if (SUCCEEDED(SHParseDisplayName(path.c_str(),NULL,&pidl,0,NULL))) { SHOpenFolderAndSelectItems(pidl,0,NULL,0); CoTaskMemFree(pidl); }
    } else if (cmd.action==CONTEXT_COPY) CopyPathAsFile(path);
}
static int ContextAt(int x,int y) {
    if (x<p_contextX+S(2) || x>=p_contextX+p_contextW-S(2)) return -1;
    int relative=y-p_contextY-S(12); if (relative<0) return -1;
    int i=relative/std::max(1,S(40));
    return i>=0 && i<(int)p_contextCommands.size() ? i : -1;
}
static void UpdateContextGeometry() {
    p_contextW=S(p_contextIsEdit ? 100 : 180);
    for (const auto& entry:p_contextCommands) {
        IDWriteTextLayout* layout=NULL;
        if (SUCCEEDED(c_write->CreateTextLayout(entry.label.c_str(),(UINT32)entry.label.size(),f_row,(float)S(240),(float)S(40),&layout))) {
            DWRITE_TEXT_METRICS m={}; if (SUCCEEDED(layout->GetMetrics(&m))) p_contextW=std::max(p_contextW,(int)(m.widthIncludingTrailingWhitespace+S(40)+0.5));
            layout->Release();
        }
    }
    p_contextW=std::min(p_contextW,S(CONTEXT_SURFACE_W));
    p_contextH=S(24+(int)p_contextCommands.size()*40);
    p_contextX=std::max(0,std::min(c_w-p_contextW,p_contextAnchorX));
    p_contextY=p_contextIsEdit ? p_contextRowTop-p_contextH+S(8) :
        ((p_contextRowTop>=p_contextH) ? p_contextRowTop-p_contextH : p_contextRowBottom);
    p_contextY=std::max(0,std::min(p_h-p_contextH,p_contextY));
}
static void BuildContextCommands(const std::vector<NativeCommand>& native) {
    p_contextCommands.clear();
    if (!p_contextIsFile) {
        AddNativeChoice(native,L"unpin from start",L"pin to start",L"startunpin",L"startpin");
        AddNativeChoice(native,L"unpin from taskbar",L"pin to taskbar",L"taskbarunpin",L"taskbarpin");
    }
    if (p_contextIsPc) {
        struct Pair { const wchar_t* label; const wchar_t* verb; };
        const Pair options[]={{L"manage",L"manage"},{L"properties",L"properties"},{L"map network drive",L"connect"},{L"disconnect network drive",L"disconnect"}};
        for (const auto& option:options) {
            NativeCommand c;
            if (FindNative(native,option.label,option.verb,NULL,c))
                p_contextCommands.push_back({c.label,CONTEXT_SHELL,c.id,c.label,c.verb});
        }
        if (p_contextCommands.empty()) p_contextCommands.push_back({L"Open",CONTEXT_OPEN,0});
    } else if (p_contextIsFile) {
        p_contextCommands.push_back({L"Open file location",CONTEXT_LOCATION,0});
        p_contextCommands.push_back({L"Copy",CONTEXT_COPY,0});
    } else if (p_contextIsModern) {
        //this boy launches the Installed apps page it does not uninstall anything (trust me)
        if (p_contextCommands.empty()) p_contextCommands.push_back({L"Open",CONTEXT_OPEN,0});
        p_contextCommands.push_back({L"Uninstall",CONTEXT_APPS_SETTINGS,0});
    } else {
        p_contextCommands.push_back({L"Open in new window",CONTEXT_OPEN,0});
        p_contextCommands.push_back({L"Run as administrator",CONTEXT_RUNAS,0});
        p_contextCommands.push_back({L"Open file location",CONTEXT_LOCATION,0});
    }
    UpdateContextGeometry();
}
static void StartContextAnimation();
static void ShowRowContextMenu(int i, POINT pt) {
    if (i<0 || i>=(int)p_rows.size() || p_rows[i].action || p_rows[i].setting || p_rows[i].path.empty() || p_state!=SHOWN) return;
    std::wstring path=p_rows[i].path; bool file=p_rows[i].file;
    if (file && path.size()>4 && _wcsicmp(path.c_str()+path.size()-4,L".exe")==0) file=false;
    bool modern=path.compare(0,17,L"shell:AppsFolder\\")==0;
    bool pc=_wcsicmp(path.c_str(),L"shell:MyComputerFolder")==0;
    unsigned long long revision=p_rowsRevision;
    CloseContextMenu(); CloseScopeMenu(); FinishContextFade(); CancelEditRestore();
    p_contextIsEdit=false; p_contextPath=path; p_contextIsFile=file; p_contextIsModern=modern; p_contextIsPc=pc;
    p_contextPointerDown=false;
    POINT local=pt; ScreenToClient(p_wnd,&local); p_contextAnchorX=local.x;
    p_contextRowTop=S(LIST_Y)+RowTop(i)-p_scroll; p_contextRowBottom=p_contextRowTop+RowHeight(i);
    std::vector<NativeCommand> native;
    if (!file && !CachedContext(path,native)) QueueContextInspect(path,true);
    BuildContextCommands(native);
    p_contextHover=-1; p_contextOpen=true; p_sel=i; p_hover=-1;
    MaskEditSurface();
    GfxRefresh();
    if (!p_contextOpen || p_rowsRevision!=revision || p_state!=SHOWN) return;
    MoveEditOffscreen();
    StartContextAnimation();
}
static void StartContextAnimation() {
    if (!c_device || !c_context || !s_context || !e_context || !p_contextOpen) return;
    HRESULT hr=c_context->SetContent(s_context);
    if (SUCCEEDED(hr)) hr=PaintContextMenu();
    if (SUCCEEDED(hr)) hr=c_context->SetOffsetX((float)p_contextX);
    IDCompositionAnimation *alpha=NULL,*offset=NULL;
    if (SUCCEEDED(hr)) hr=c_device->CreateAnimation(&alpha);
    if (SUCCEEDED(hr)) hr=alpha->AddCubic(0,0,12.5f,0,0);
    if (SUCCEEDED(hr)) hr=alpha->End(0.08,1);
    if (SUCCEEDED(hr)) hr=e_context->SetOpacity(alpha);
    if (SUCCEEDED(hr)) hr=c_device->CreateAnimation(&offset);
    if (SUCCEEDED(hr)) {
        const double dur=.25; const int steps=48;
        for (int k=0; SUCCEEDED(hr) && k<steps; ++k) {
            double t0=dur*k/steps,t1=dur*(k+1)/steps,u0=t0/dur,u1=t1/dur;
            double y0=p_contextY+S(10)*(1-u0)*(1-u0)*(1-u0), y1=p_contextY+S(10)*(1-u1)*(1-u1)*(1-u1);
            hr=offset->AddCubic(t0,(float)y0,(float)((y1-y0)/(t1-t0)),0,0);
        }
        if (SUCCEEDED(hr)) hr=offset->End(dur,(float)p_contextY);
        if (SUCCEEDED(hr)) hr=c_context->SetOffsetY(offset);
    }
    if (SUCCEEDED(hr)) hr=c_device->Commit();
    ComRelease(alpha); ComRelease(offset);
    if (FAILED(hr)) { Wh_Log(L"[search-pane] context flyout failed: 0x%08lx",(unsigned long)hr); CloseContextMenu(); return; }
}

static void ShowEditContextMenu(POINT pt) {
    if (p_state!=SHOWN || !p_edit || !c_device || !c_context || p_scopeOpen) return;
    CloseContextMenu(); FinishContextFade(); CancelEditRestore();
    DWORD start=0,end=0;
    SendMessageW(p_edit,EM_GETSEL,(WPARAM)&start,(LPARAM)&end);
    const int length=GetWindowTextLengthW(p_edit);
    p_contextIsEdit=true; p_contextPath.clear(); p_contextCommands.clear();
    if (start!=end) {
        p_contextCommands.push_back({L"Cut",EDIT_CUT,0});
        p_contextCommands.push_back({L"Copy",EDIT_COPY,0});
    }
    if (IsClipboardFormatAvailable(CF_UNICODETEXT) || IsClipboardFormatAvailable(CF_TEXT))
        p_contextCommands.push_back({L"Paste",EDIT_PASTE,0});
    if (SendMessageW(p_edit,EM_CANUNDO,0,0)) p_contextCommands.push_back({L"Undo",EDIT_UNDO,0});
    if (start!=end) p_contextCommands.push_back({L"Delete",EDIT_DELETE,0});
    if (length>0 && (start!=0 || end!=(DWORD)length)) p_contextCommands.push_back({L"Select All",EDIT_SELECT_ALL,0});
    if (p_contextCommands.empty()) { p_contextIsEdit=false; return; }
    POINT local=pt; ScreenToClient(p_wnd,&local);
    p_contextAnchorX=local.x; p_contextRowTop=local.y; p_contextRowBottom=local.y;
    p_contextHover=-1; p_contextPointerDown=false; p_contextDownIndex=-1;
    UpdateContextGeometry(); p_contextOpen=true;
    HideEditForFlyout(); MaskEditSurface();
    GfxRefresh();
    if (!p_contextOpen || p_state!=SHOWN) return;
    StartContextAnimation();
}

static int SettingsRowY(int i) { return i<4 ? S(120+50*i) : std::max(S(320),c_h-S(78)); }
static int SettingsRowAt(int x,int y) {
    if(x<0 || x>=S(PANEL_W)) return -1;
    for(int i=0;i<5;i++) if(y>=SettingsRowY(i) && y<SettingsRowY(i)+S(50)) return i;
    return -1;
}
static HRESULT PaintSettingsTitle() {
    return PaintText(s_settingsTitle,std::max(1,c_w-S(TITLE_X)),S(TITLE_H),L"Settings",f_title);
}
static COLORREF VolumeTrackColor(COLORREF panel) {
    double r=GetRValue(panel)/255.0, g=GetGValue(panel)/255.0, b=GetBValue(panel)/255.0;
    double high=std::max(r,std::max(g,b)), low=std::min(r,std::min(g,b)), delta=high-low;
    double newHigh=std::min(1.0,high+77.0/255.0);
    double saturation=high>0 ? delta/high : 0.0;
    double newLow=newHigh*(1.0-saturation*.875);
    auto convert=[&](double c)->int {
        double p=delta>1e-9 ? (c-low)/delta : 0.0;
        return (int)std::lround(255.0*(newLow+p*(newHigh-newLow)));
    };
    return RGB(convert(r),convert(g),convert(b));
}

//some icons
static const char kSettingsNetworkIcon[] =
    "iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAAlElEQVR42u1W0Q7AEBBzi///Bvel9TIJG8bYybbrk7iguaoy"
    "5u+gMACApEBEIgywo3V+NrbWQzEPLul0OJCIiuOcREO6R/LaO4tG5K5KsALLCdgl1ssRkLBcSQKu1FmMCQBX8urTj57Y65fb"
    "X22oBJSA7U2vL3SAmztQC6e4OyMhppfwHQQOSXkKlKufb48N2SgUwvCqadguYqQWogAAAABJRU5ErkJggg=="
;
static const char kSettingsBrightnessUnavailableIcon[] =
    "iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAB20lEQVR42t1Xq3LDQAxcZQwMDR2WwkJ/gmFgAssaGFjYD+gn"
    "BCasMIWB/gTDwJrFMDBMJfJUo97F58ekaW/GM+fHSXvalXQm9BzM/ADgWW53RPTZx84E/Ufqmf8DAMwcB6ydeuboYpMcH2YA"
    "FgAKIipaNPBt6IoGmDkHkAP4IKLSC0BQvqpHNYA9EdU9hZoCWBqK3ojo4qRAXhSG2+UAnVjnhXbu1ICEvVYR2A4AsNW2XJRS"
    "S+i2FrFoJAMwM8sqAKXlWGhd+aikDnwmAJ4CUq4G8E5E5xC71MH5GkAciPcCYBMCIhTA2uz8LGJtHCSSZomOBBFt2mxHAc4z"
    "47wEcHBo4whgLvoAgJSZM6uJPqU4Mzv/4Vyl8EFFxa51R0Aq2kx2OZVqpava7FoeWxDMXEgltWub6rkAcBKxVpFqqSHjPMI3"
    "iVyPQ7vhKCMCsJPwpwFdLQmwmQTUiYaCOhK+r51mKsVlzsxHnw6k6uVmre2Ym65ZUJrdzV29XZ7NTQTKuy9Ef6MU37wZ/Xo7"
    "VpzXLhAdotY4T32amHgOkKk6kq0G1JmVtiW2/QAceVwD2A8AsFdHsqaOxPd7LO/I74vK+9acZ+bYpaUhzejkmXtb9dj/hrVn"
    "frOf02oMAF/Q5vQnV2zbhwAAAABJRU5ErkJggg=="
;
static const char kSettingsNotificationsIcon[] =
    "iVBORw0KGgoAAAANSUhEUgAAACIAAAAgCAYAAAB3j6rJAAAAWUlEQVR42u2UMQ7AMAgDcdX/vyF5qbNWXTpEKhDdbUxY5kQE"
    "AHTF9vD/jHcO2XZGAZL0nK8qlykT5P6qbNM/928kS94zHdlpE0f4IzjS1pFSQWbC3hkAcAoLrDWULi+U3vMAAAAASUVORK5C"
    "YII="
;

static const char kBrightActiveIcon[] =
    "iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAABOUlEQVR42s1X7RGDIAwNvQ7ACN2gjkA3cRQ26QgdwW6gTuAI"
    "7Qavf9KWUqIgnPjuOHMi8PJBEolWAoDBF2btPgdaj0aQNyNwFuR8AgB0aQtE7kkEoGW/2ogY+IyFby3v2S6yxC96AE1GoDa8"
    "hwtNkWw/JDII+Ifb1IV9tO9ki/bJijim00KMdPhHF/KxQ6KhHAA4BUwaQg/gRCXBhz8Qj0dREgHNJ3bF+xq2/K5I8Ep54Y2r"
    "EBua51y0JQh0nuZ6IepdS3SxVc0CuPFi480naeRbLHDWxGdZAIYCAWRmMqOJVGiOwA8OVBlHIrpwNTv7VU0p9fSUiLlaS98M"
    "PEZ+Vg7C3V/D6oloF6l482JUvRxXbUiqtmR7aUrrteWJ2k0pbpI0zylGgyAHoZR6liYwCvJmP6f3FAtIeAHVgxt9oBoKsAAA"
    "AABJRU5ErkJggg=="
;
static const char kBrightDarkIcon[] =
    "iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAACG0lEQVR42t1XwXXCMAz94XGHTgBnX+INCBOUDWo2YAPCBmzQ"
    "dAM2aNggXHSGCaAb9CLeU1Ubmzi91O/lvUSJJVn60lcK9FzGmArAJz8uiajto2eE/ssG7v+BA8aY6dAOhHSOPB86AFdjTB3R"
    "uQGw5GsTMV6zTqffFR4vr0J0AuCIqOsJVAugAVAK8QsR3bwR4Bc7ISoBHDJwoo3vpHFvCoio5pPfI2AzHKikLtb9Y40DGx17"
    "X2mPOY8OwELtOQJoiKiREeV+0fIePMRAJJ9zTkcZ+fQEYEVE5xS9xRPGOwCTRH+/ANgUJ1Ib0UEZvwBYizJcs+y+JqngLRJO"
    "7wC8C9EHgI0HG1MAewBvQryWmOgbAadO/su4KOGNioSLKR8zSisuN8uNRzKbRHvtM65QX4uILTwM2jCeOgDtWFBqSv9OQXbs"
    "mxlfrwC2OWw4yBoziq24dEilaJ6gc57QJ+4p6FKqoBW5vHB93x6krOMQA8CRiKrcKmhU/vY+bhdlOAvszeqEnWrBFwC1ANyc"
    "n6XxExHZFAykrJVqxTPVnHyteDXYTMg93QpqjYHMZpERTzIHH+CeoWOBjTY0WRWRnJ98M8ETFH43XoYwMQoMkKUYybqMPtNK"
    "Xb5Bd+TxeKuHiwwHnMLNVpdw8YB+d74ZThGLBGobGcu3Pnou+h7NGHMWdR+teWPM1IelHDLqAvdBqh763/ApB/7i57QdwoFv"
    "a4PmyOV3gz0AAAAASUVORK5CYII="
;

static const char kDevIcon0[]=
    "iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAABAUlEQVR42u2XwQ2CQBBFH8a7lkAHWgJWoCVYAnaiFUAHYgWW"
    "oFagJWgF42VISEQDsiurzk/mRLJ5+bN/dkBEMmknnlQqIldxo6w8NxIRoZ2iF99iYA3M6a4IcA5YKgEyBXYKGNGvHlgGBK6f"
    "BzzrfQsWMAb2QAGMQ27xHLgAqWvArimuG1EnYAkcQ03xBDjowB6H6GBVN3WzCHUOjoCtBinuMyTeNPR8ftsWf9TBjba1CM3B"
    "LmPGq4M3YAVMXcG5dHCnrl1De+ouwAxY+ICzhfUvF1ZpUE2U6DIrLcu7g+VgfvvtrQPMHcGlOv9c/BPn1RRbSAzQAA3QAA3Q"
    "AA3wewHv8LTrih4+0s4AAAAASUVORK5CYII="
;
static const char kDevIcon1[]=
    "iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAAq0lEQVR42u1YsQ3DMAyjghySE3pCc0lfSz7pJ+4LuYBdPAQZ"
    "jDiAXRYhAUOLBoKiBFlBEhWoSi4gziYOEIc8wbFBmWgFOzeMPdhUbXvQHrQH7UExBaM3wb9Yt54AUvaU0ksAHkEyAZhEBfwM"
    "O3ILgDlHFUx7D64A3jlKdvHrECUQrPzWecxcHNStBjRvo6AvCyWCmzC/LXw8usO6ZYI95+D8i2XBJTZBEyzgC3u5SN3Th7xq"
    "AAAAAElFTkSuQmCC"
;
static const char kDevIcon2[]=
    "iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAA5ElEQVR42u2XzQ3CMAyFXxD3doRuAGzCCB2BjWCEbsAIpBN0"
    "hWzwuFCJA2r+nFCon2QpFyefbMdxDEkEygI4oK5GEwFIfEE7rFz7RD9TmIs/E0EFVEAF3FIfNBrBQED76uQSZnMBPw0L0kNB"
    "SmkwpAZza46brcG/GLeqpVxTnPsnqZlioylWwMg2w7VGcJS8hSWGBa3BHMAOgBOcBx2AVhLwCqARDEAD4Jb3gpOzXVhO57dz"
    "omxedCSd55BpYaPJ4+tItjmA94Ao9Asb9QH+QwqgIXkE8Kh0KU+xHyntgwqogB49ARP76Zm/LsTpAAAAAElFTkSuQmCC"
;
static const char kProjIcon0[]=
    "iVBORw0KGgoAAAANSUhEUgAAAFoAAAA8CAYAAADmBa1FAAAB1klEQVR42u2bMW7CMBiFPyqGjqEnqHqDngD1BGRkpDfoDUjF"
    "nivQkY2Wk3ACFE5Qxm7pgCtVbVKgxjG235O8BAl+fXp6v3879Oq6RnKvKyEQaIGWBFqgBVrqRP1A6rwGxsBtQGwrYAF8hOTo"
    "0CBj6h2HFh2hQf5Vdz/A4osQa1Qz1K5DoCWBFmiBFgL/oAug9rSKlEBPPdY1jQ30MQNLr+Oa6tSiQxJogZYEOk3QA2ACvALv"
    "sTbAU3cd5wZcGshJqUvQOTAHMkWHOxXAMlXIXYEuYpz0Li068gOQt8bpK4G2a3zzls92wMw0RjnaUmVLJu+AB2CtjD7fPlmQ"
    "HYMetTyfpQjZJei8pfGVJCpXoIcNz5Ypb+9cgW5qgquUQbvadfSQOh1YXE2aUUZH1zfgTaoCNXJ1DOhnjwX+/O1FgLArU/c+"
    "S/WHTr/RkePv5ZmvNYkJdJOjB8AG/2fHO+A+4Hw+6OhLuQXJgJdYoyP/45zCh4axRMj36LiUyGiKkDv2t+VRONomMrbAjZkI"
    "29baIkLmsUSHbWQ8HeG4R4vvH9F8IhhUdNhGxtsJEAr+f1EbdIT0jdMyS7d1MfVkptYyVEdrbPM4GUoCLdCSQAu0QEsCLdBS"
    "uz4Bp+Wo/sLHRs8AAAAASUVORK5CYII="
;
static const char kProjIcon1[]=
    "iVBORw0KGgoAAAANSUhEUgAAAFoAAAA8CAYAAADmBa1FAAACh0lEQVR42u2b21GDUBRFFw7/YAd0oB0YKxA70ArUCsQKtANj"
    "BSYVhA7UCqQErQA/cjLjOCFcXveBZ88w44/Dzcp2nwcY1XWNanodKQIFraBVClpBK2iVglbQ9pUCG6AO6NrIuQGIAhlYNsAi"
    "QCOXwHlIoEMeXyOAONSDh2YMLYZaDBW0SkH7q1gR9NYpkANnQCZXpKDHUQbcAhfy8yjRUTicqgoPAT8Dn8BNV8htA4vrISFq"
    "OIvtProA7jueue4zsNj+YLVHLl4BJ1oMpy10JZBoezedroC3MSGbZrSr6HCR0acCeWhd6ZXR/6l1K3v8XgWsgXcfMzqVZj9n"
    "u2dOcL+VW3WMiyXwYvrlxA4AP0oO+qSiQ3fxIUNLJ/fbzOhcXJAY5putjM5kEDF18R3w1aFFjWx2HQXwOnYlH0n3HSBfG0B2"
    "5mjTycqFo03dvIPcZ+iy0nXkLZB3FXvlyM23hpl853MfnQrIfXHxLU5/ctxHf9K+IDrv0fZZdfTjAciLtr7T0pidGURGOcbN"
    "piqGaUML5wvkXay16cX3XUd+oDD6ABm2T0baJr4yRNBVQya7HLkPaT3mzaYCvZj64BZAj/qXN1UxTBp2CT7J6m4lnsOHCEEh"
    "rklDe+ExA6ojww9m89qnMlAjl9IEHCyGDw4P+PfelwHCLuXcrSO4ykJ7l+P+XxOu5gR6n6NTmpdBNvUt+4hqro5e4seCPmH7"
    "GtYsoyNn+wKfL1rMJUJ+R4cvkbEvQjJ6PkLy0dFDIqMCjmUibLo+BkTIci7RMTQyTJ4MD4mAC8z2x15Hx9DIWHeAUGD+1HlW"
    "ERKL05KBbrMx9SRy1qe59NEqi5OhSkEraJWCVtAKWqWgg9QPyVseJbji2D4AAAAASUVORK5CYII="
;
static const char kProjIcon2[]=
    "iVBORw0KGgoAAAANSUhEUgAAAFoAAAA8CAYAAADmBa1FAAACsUlEQVR42u2b3XHaQBSFP3l4R+kAd5BUEFGBlQrsVJC4gsgV"
    "2KkAXEFCBeAKAhVEHSSuYPPAOsM4+lkk7Up3c8/MzpgZsO5+HM7eXUFijEHlXxeKQEEraJWCVtAKWqWgFXR4pcAWMILG1tYN"
    "QCJkw7IFMoFG3gFLSaAlb18TgJnUwqUZQxdDXQwVtEpBT1czwbUboLTjCfgO7Ce7ggts75KGlq8ENsCD/Xsy9TZFRzHirqro"
    "OMEF8An4Cazs40k7OgV+TahfdnV0le56vHGDOdoFdDJSkUOBBjgAecA4cQZdN2GpoAGeOZ6X7McA/T+1d3PgB3Azta4jNkef"
    "6p1nZ0fl6I/A1465uwvdkYzl6NQuTrnNzXmFU9scfaoMuD4zFg7A22B9vzGmbryIAUdqjFmZajVd1zjWkxlj9sZdxcDzq603"
    "pKNzYG3d29Q3d3H060/L/RnuvvTQ9o2W0QXwrQHykPpt83vt+PwvsWR04TiZoRx9qpWjs4d2dXBH5y2QS9s5LD1d/9Yuem36"
    "LNnRqQU5r9mlFfaUrWsf7aqM4110Wt7wS6mOvm+AnNVA9qGdQ14vPLZ6+ASd1mRjyPOGUz06xpw40HnDwhga8our2xa797GA"
    "LgPGRZU2DvEhDnTWYaK+tR8TtK+uo+qfLu1H2PW1Q3UdY+ifen3dBZcAI6gkft1A2hceF0B54TixkKOua5Cov91OE+i7EQt8"
    "fe0PAmHvbN2ti6EqQHuXM/5PE25iAl3l6JT6w6CQerbnD2Wsjl5PADK2hlWs0ZEDVxOqL4slQk6jYyqRURUhC463qKJwdJ/I"
    "KIE3dkdYNw49ImQdS3T0jYxbB8f1iYArPJ8Xh4iOvpGxOQNCQfe7zqIjZGadNu/pthC7nrmt9SGWPloVcGeoUtAKWqWgFbSC"
    "VilokfoDJGxtmuZUjdsAAAAASUVORK5CYII="
;
static const char kProjIcon3[]=
    "iVBORw0KGgoAAAANSUhEUgAAAFoAAAA8CAYAAADmBa1FAAACEklEQVR42u2bIVfCUBiGn3kING1WIiSJNrDZgKQRo01/gfwM"
    "m9JsQtPEok1M0iQaibYZ3BECymV3Y/vgfc/ZOYR7trtn33nv9467IIoipOy1JwQCLdCSQAu0QEsCLdCb1wEwAiJDxyieNwCB"
    "kcAyApoGCzkETiyBthxfA4CS1YlbKwwthloMBVoS6OKqJASJVQfaQAOoxEcg0OmoAlwBrfh3KhXdzDEkhPFRJMA3QDcLj84z"
    "iRUpBfaADx/IrtbRy+HGilLFA+BIi2G2C10I7Ku9y05d4DVNyAK9vJLv1Edn78lJOp0pMATGAu2mwZp2cQ/0XR+OQM87Hdfu"
    "4i0OLWtVvzx6HkZcq7iZxGJU0etBvlDXkbyau1lDFugfr3Xx5Gv10X5qOT6MmUD7hZOKg2WEaVxsl0G3Hcb0FcH91XBIfKFA"
    "p9Nx/KdhmhcT6L81TvNiuxxYNrrjSRF8Q7JY0dY2PFaAaRH/M1ymELvbdqerrCPMeYKL6lCs7Qeu99D5XRD05Wy+Hl0DznKe"
    "2yDtFitPLbOOMm4vW7LWKQvfgGwj6HYMO2+VcXsfYRJ0DagWrDWqbxvooljGMgspWwe92HWce1TzDLgFvv4ZcwkcJjz/BHjY"
    "hor2tYznFZABHj3OX43naBq0r2VMgHeHcZ+eoaNl2UKCKIqOYx+0oCfgxbpHSxvuoyWBFmhJoAVaoCWBNqtvbq6FNzPbdMIA"
    "AAAASUVORK5CYII="
;

static ID2D1Bitmap* DecodeSettingsIcon(const char* base64) {
    if(!c_wic || !c_ctx) return NULL;
    DWORD size=0;
    if(!CryptStringToBinaryA(base64,0,CRYPT_STRING_BASE64,NULL,&size,NULL,NULL) || !size) return NULL;
    std::vector<BYTE> bytes(size);
    if(!CryptStringToBinaryA(base64,0,CRYPT_STRING_BASE64,bytes.data(),&size,NULL,NULL)) return NULL;
    IStream* stream=SHCreateMemStream(bytes.data(),size);
    if(!stream) return NULL;
    IWICBitmapDecoder* decoder=NULL; IWICBitmapFrameDecode* frame=NULL; IWICFormatConverter* converter=NULL;
    ID2D1Bitmap* bitmap=NULL;
    HRESULT hr=c_wic->CreateDecoderFromStream(stream,NULL,WICDecodeMetadataCacheOnLoad,&decoder);
    if(SUCCEEDED(hr)) hr=decoder->GetFrame(0,&frame);
    if(SUCCEEDED(hr)) hr=c_wic->CreateFormatConverter(&converter);
    if(SUCCEEDED(hr)) hr=converter->Initialize(frame,GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,NULL,0,WICBitmapPaletteTypeCustom);
    if(SUCCEEDED(hr)) hr=c_ctx->CreateBitmapFromWicBitmap(converter,NULL,&bitmap);
    ComRelease(converter); ComRelease(frame); ComRelease(decoder); stream->Release();
    if(FAILED(hr)) Wh_Log(L"[unified] settings icon decode failed 0x%08lx",(unsigned long)hr);
    return bitmap;
}
static void LoadSettingsIcons() {
    b_settingsNetwork=DecodeSettingsIcon(kSettingsNetworkIcon);
    b_settingsBrightness=DecodeSettingsIcon(kSettingsBrightnessUnavailableIcon);
    b_settingsNotifications=DecodeSettingsIcon(kSettingsNotificationsIcon);
    b_brightActive=DecodeSettingsIcon(kBrightActiveIcon);
    b_brightDark=DecodeSettingsIcon(kBrightDarkIcon);
    const char* di[]={kDevIcon0,kDevIcon1,kDevIcon2};
    const char* pi[]={kProjIcon0,kProjIcon1,kProjIcon2,kProjIcon3};
    for(int i=0;i<3;i++) b_devices[i]=DecodeSettingsIcon(di[i]);
    for(int i=0;i<4;i++) b_projection[i]=DecodeSettingsIcon(pi[i]);
}

static std::wstring BrightMonitorHardwareId(HMONITOR mon) {
    MONITORINFOEXW mi={}; mi.cbSize=sizeof(mi);
    if(!GetMonitorInfoW(mon,&mi)) return L"";
    DISPLAY_DEVICEW dd={}; dd.cb=sizeof(dd);
    if(!EnumDisplayDevicesW(mi.szDevice,0,&dd,0)) return L"";
    std::wstring id=dd.DeviceID; size_t a=id.find(L'\\');
    if(a==std::wstring::npos) return L"";
    size_t b=id.find(L'\\',a+1);
    std::wstring model=id.substr(a+1,b==std::wstring::npos ? b : b-a-1);
    if(model.empty()) return L"";
    return model;
}
static int BrightAttachedModelCount(const std::wstring& model) {
    int count=0;
    for(DWORD i=0;;i++) {
        DISPLAY_DEVICEW adapter={};adapter.cb=sizeof(adapter);
        if(!EnumDisplayDevicesW(NULL,i,&adapter,0)) break;
        if(!(adapter.StateFlags & DISPLAY_DEVICE_ATTACHED_TO_DESKTOP)) continue;
        for(DWORD j=0;;j++) {
            DISPLAY_DEVICEW monitor={};monitor.cb=sizeof(monitor);
            if(!EnumDisplayDevicesW(adapter.DeviceName,j,&monitor,0)) break;
            std::wstring id=monitor.DeviceID;size_t a=id.find(L'\\');
            if(a==std::wstring::npos) continue;size_t b=id.find(L'\\',a+1);
            std::wstring part=id.substr(a+1,b==std::wstring::npos ? b : b-a-1);
            if(_wcsicmp(part.c_str(),model.c_str())==0) count++;
        }
    }
    return count;
}
static std::wstring WmiString(IWbemClassObject* obj,PCWSTR name) {
    VARIANT v;VariantInit(&v);std::wstring s;
    if(SUCCEEDED(obj->Get(name,0,&v,NULL,NULL)) && v.vt==VT_BSTR && v.bstrVal) s=v.bstrVal;
    VariantClear(&v);return s;
}
static int WmiInt(IWbemClassObject* obj,PCWSTR name,int fallback=-1) {
    VARIANT v;VariantInit(&v);int n=fallback;
    if(SUCCEEDED(obj->Get(name,0,&v,NULL,NULL))) {
        if(v.vt==VT_I4 || v.vt==VT_INT) n=v.lVal;
        else if(v.vt==VT_UI1) n=v.bVal;
        else if(v.vt==VT_BOOL) n=v.boolVal!=VARIANT_FALSE;
        else if(v.vt==VT_UI4) n=(int)v.ulVal;
    }
    VariantClear(&v);return n;
}
static bool WmiInstanceModel(const std::wstring& instance,const std::wstring& model) {
    size_t a=instance.find(L'\\'); if(a==std::wstring::npos) return false;
    size_t b=instance.find(L'\\',a+1); if(b==std::wstring::npos) return false;
    return _wcsicmp(instance.substr(a+1,b-a-1).c_str(),model.c_str())==0;
}
//fuck why it's keep crashing
static IWbemServices* BrightWmiConnect() {
    IWbemLocator* loc=NULL;IWbemServices* svc=NULL;
    HRESULT hr=CoCreateInstance(CLSID_WbemLocator,NULL,CLSCTX_INPROC_SERVER,IID_IWbemLocator,(void**)&loc);
    BSTR ns=SysAllocString(L"ROOT\\WMI");
    if(SUCCEEDED(hr) && loc && ns) hr=loc->ConnectServer(ns,NULL,NULL,NULL,0,NULL,NULL,&svc);
    else if(!ns) hr=E_OUTOFMEMORY;
    if(ns) SysFreeString(ns); ComRelease(loc);
    if(SUCCEEDED(hr) && svc) hr=CoSetProxyBlanket(svc,RPC_C_AUTHN_WINNT,RPC_C_AUTHN_NONE,NULL,RPC_C_AUTHN_LEVEL_CALL,RPC_C_IMP_LEVEL_IMPERSONATE,NULL,EOAC_NONE);
    if(FAILED(hr)) {ComRelease(svc);return NULL;} return svc;
}
static IEnumWbemClassObject* BrightWmiQuery(IWbemServices* svc,PCWSTR query) {
    BSTR lang=SysAllocString(L"WQL"), q=SysAllocString(query);IEnumWbemClassObject* en=NULL;
    HRESULT hr=(lang && q)?svc->ExecQuery(lang,q,WBEM_FLAG_FORWARD_ONLY|WBEM_FLAG_RETURN_IMMEDIATELY,NULL,&en):E_OUTOFMEMORY;
    if(lang)SysFreeString(lang);if(q)SysFreeString(q);
    if(FAILED(hr)) ComRelease(en);return en;
}
static bool BrightWmiResolve(IWbemServices* svc,HMONITOR mon,std::wstring& instance,int& level) {
    std::wstring model=BrightMonitorHardwareId(mon); if(model.empty() || BrightAttachedModelCount(model)!=1) return false;
    IEnumWbemClassObject* en=BrightWmiQuery(svc,L"SELECT InstanceName, Active, CurrentBrightness FROM WmiMonitorBrightness");
    if(!en) return false;
    int count=0; bool complete=true;
    for(;;) {IWbemClassObject* obj=NULL;ULONG got=0;HRESULT hr=en->Next(3000,1,&obj,&got);
        if(FAILED(hr) || (hr==WBEM_S_TIMEDOUT && !got)) {complete=false;break;}
        if(!got || !obj) break;
        std::wstring name=WmiString(obj,L"InstanceName");int cur=WmiInt(obj,L"CurrentBrightness");
        if(WmiInt(obj,L"Active",0) && cur>=0 && cur<=100 && WmiInstanceModel(name,model)) {instance=name;level=cur;count++;}
        obj->Release();
    }
    en->Release();return complete && count==1;
}
//gg i fixed it
static bool BrightWmiSet(IWbemServices* svc,const std::wstring& instance,int level) {
    BSTR clsname=SysAllocString(L"WmiMonitorBrightnessMethods"),method=SysAllocString(L"WmiSetBrightness");
    IWbemClassObject *cls=NULL,*sig=NULL;IEnumWbemClassObject* en=NULL;bool ok=false;
    HRESULT hr=clsname&&method ? svc->GetObject(clsname,0,NULL,&cls,NULL):E_OUTOFMEMORY;
    if(SUCCEEDED(hr) && cls) hr=cls->GetMethod(method,0,&sig,NULL);
    if(SUCCEEDED(hr) && sig) hr=svc->CreateInstanceEnum(clsname,WBEM_FLAG_FORWARD_ONLY|WBEM_FLAG_RETURN_IMMEDIATELY,NULL,&en);
    if(SUCCEEDED(hr) && en) for(;;) {
        IWbemClassObject* obj=NULL;ULONG got=0;hr=en->Next(3000,1,&obj,&got);if(FAILED(hr)||!got||!obj) break;
        std::wstring name=WmiString(obj,L"InstanceName"),path=WmiString(obj,L"__PATH");
        if(_wcsicmp(name.c_str(),instance.c_str())==0 && WmiInt(obj,L"Active",0) && !path.empty()) {
            IWbemClassObject *args=NULL,*out=NULL;hr=sig->SpawnInstance(0,&args);
            if(SUCCEEDED(hr) && args) {
                VARIANT v;VariantInit(&v);v.vt=VT_I4;v.lVal=1;hr=args->Put(L"Timeout",0,&v,0);
                v.lVal=level;if(SUCCEEDED(hr)) hr=args->Put(L"Brightness",0,&v,0);
                BSTR p=SysAllocString(path.c_str());
                if(SUCCEEDED(hr) && p) hr=svc->ExecMethod(p,method,0,NULL,args,&out,NULL);
                else if(!p) hr=E_OUTOFMEMORY;
                if(p)SysFreeString(p);
                int ret=out ? WmiInt(out,L"ReturnValue",-1) : -1;
                ok=SUCCEEDED(hr) && (ret==-1 || ret==0);
                Wh_Log(L"[brightness] WmiSetBrightness hr=0x%08lx return=%d output=%d",(unsigned long)hr,ret,out?1:0);
                ComRelease(out);ComRelease(args);
            }
            obj->Release();break;
        }
        obj->Release();
    }
    ComRelease(en);ComRelease(sig);ComRelease(cls);if(clsname)SysFreeString(clsname);if(method)SysFreeString(method);
    return ok;
}
static bool BrightDdc(HMONITOR mon,bool set,int value,int& result) {
    DWORD n=0;if(!mon || !GetNumberOfPhysicalMonitorsFromHMONITOR(mon,&n) || n!=1) return false;
    std::vector<PHYSICAL_MONITOR> p(n);
    if(!GetPhysicalMonitorsFromHMONITOR(mon,n,p.data())) return false;
    DWORD mn=0,cur=0,mx=0;bool ok=GetMonitorBrightness(p[0].hPhysicalMonitor,&mn,&cur,&mx) && mx>mn;
    if(ok && set) {
        DWORD newValue=mn+(DWORD)(((unsigned long long)(mx-mn)*std::max(0,std::min(100,value))+50)/100);
        ok=SetMonitorBrightness(p[0].hPhysicalMonitor,newValue)!=FALSE;
        if(ok) cur=newValue;
    }
    if(ok) result=(int)(((unsigned long long)(cur<=mn?0:std::min(cur,mx)-mn)*100+(mx-mn)/2)/(mx-mn));
    DestroyPhysicalMonitors(n,p.data());return ok;
}
static DWORD WINAPI BrightWorker(LPVOID) {
    HRESULT co=CoInitializeEx(NULL,COINIT_MULTITHREADED);bool initialized=SUCCEEDED(co);
    HANDLE handles[]={brightQuit,brightWake};
    while(WaitForMultipleObjects(2,handles,FALSE,INFINITE)==WAIT_OBJECT_0+1) {
        EnterCriticalSection(&g_cs);
        bool set=brightSetPending, work=brightSetPending || brightReadPending;
        int value=brightWorkValue;
        HMONITOR mon=set ? brightSetTarget : brightReadTarget;
        unsigned seq=set ? brightSetSeq : brightReadSeq;
        if(set) brightSetPending=false; else brightReadPending=false;
        bool more=brightSetPending || brightReadPending;
        LeaveCriticalSection(&g_cs);
        if(more) SetEvent(brightWake);
        if(!work) continue;
        int level=-1;bool ok=false;std::wstring instance;
        IWbemServices* svc=initialized?BrightWmiConnect():NULL;
        if(svc && BrightWmiResolve(svc,mon,instance,level)) {
            ok=!set || BrightWmiSet(svc,instance,value);
            if(ok && set) level=value;
            Wh_Log(L"[brightness] WMI %s result=%d level=%d",set ? L"set" : L"read",ok?1:0,level);
        } else {
            ok=BrightDdc(mon,set,value,level);
            Wh_Log(L"[brightness] DDC %s result=%d level=%d",set ? L"set" : L"read",ok?1:0,level);
        }
        ComRelease(svc);
        if(!ok) {
            level=set ? -2 : -1;
            Wh_Log(L"[brightness] read/set unsupported or failed (set=%d)",set?1:0);
        }
        HWND h=p_wnd;if(h)PostMessageW(h,kBrightResult,(WPARAM)seq,(LPARAM)level);
    }
    if(initialized) CoUninitialize();return 0;
}
static bool BrightStart() {
    brightWake=CreateEventW(NULL,FALSE,FALSE,NULL);brightQuit=CreateEventW(NULL,TRUE,FALSE,NULL);
    if(brightWake && brightQuit) brightThread=CreateThread(NULL,0,BrightWorker,NULL,0,NULL);
    if(!brightThread) {if(brightWake)CloseHandle(brightWake);if(brightQuit)CloseHandle(brightQuit);brightWake=brightQuit=NULL;return false;}
    return true;
}
static void BrightStop() {
    if(brightQuit)SetEvent(brightQuit);
    if(brightThread) {WaitForSingleObject(brightThread,INFINITE);CloseHandle(brightThread);brightThread=NULL;}
    if(brightWake){CloseHandle(brightWake);brightWake=NULL;}if(brightQuit){CloseHandle(brightQuit);brightQuit=NULL;}
}
static void QueueBrightness(bool set,int value) {
    if(!brightThread || !p_wnd) return;
    EnterCriticalSection(&g_cs);
    HMONITOR target=MonitorFromWindow(p_wnd,MONITOR_DEFAULTTONEAREST);
    unsigned seq=++brightSeq;
    if(set) {brightSetTarget=target;brightSetPending=true;brightWorkValue=std::max(0,std::min(100,value));brightSetSeq=seq;}
    else {brightReadTarget=target;brightReadPending=true;brightReadSeq=seq;}
    LeaveCriticalSection(&g_cs);SetEvent(brightWake);
}

struct QuietHoursSettings : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetSelected(PWSTR*)=0;
    virtual HRESULT STDMETHODCALLTYPE SetSelected(PCWSTR)=0;
};
static const GUID kQuietClsid={0xf53321fa,0x34f8,0x4b7f,{0xb9,0xa3,0x36,0x18,0x77,0xcb,0x94,0xcf}};
static const GUID kQuietIid={0x6bff4732,0x81ec,0x4ffb,{0xae,0x67,0xb6,0xc1,0xbc,0x29,0x63,0x1f}};
static const wchar_t kQuietOff[]=L"Microsoft.QuietHoursProfile.Unrestricted";
static const wchar_t kQuietOn[]=L"Microsoft.QuietHoursProfile.PriorityOnly";
typedef LONG (NTAPI *QueryQuietWnf)(const ULONGLONG*,const void*,const void*,ULONG*,void*,ULONG*);
static QueryQuietWnf notifyQuery=NULL;
static bool NotifySnapshot(QuietHoursSettings* q, std::wstring& profile, ULONG& active, ULONG& stamp) {
    if(!q || !notifyQuery) return false;
    PWSTR s=NULL;HRESULT hr=q->GetSelected(&s);
    if(FAILED(hr) || !s) {if(s)CoTaskMemFree(s);return false;}
    profile=s;CoTaskMemFree(s);
    const ULONGLONG name=0x0D83063EA3BF1C75ULL;ULONG size=sizeof(active);active=0;stamp=0;
    LONG st=notifyQuery(&name,NULL,NULL,&stamp,&active,&size);
    return st>=0 && size==sizeof(active) && active<=2;
}
static void NotifyUi(int kind, int value) {
    HWND h=p_wnd;if(h && IsWindow(h))PostMessageW(h,kNotifyResult,(WPARAM)kind,(LPARAM)value);
}
static bool NotifyOwnUnchanged(QuietHoursSettings* q, ULONG savedStamp) {
    std::wstring profile;ULONG active=0,stamp=0;
    return NotifySnapshot(q,profile,active,stamp) && profile==kQuietOn && active!=0 && stamp==savedStamp;
}
static DWORD WINAPI NotificationWorker(LPVOID) {
    HRESULT init=CoInitializeEx(NULL,COINIT_MULTITHREADED);bool initialized=SUCCEEDED(init);
    HMODULE ntdll=GetModuleHandleW(L"ntdll.dll");
    notifyQuery=ntdll?(QueryQuietWnf)GetProcAddress(ntdll,"NtQueryWnfStateData"):NULL;
    QuietHoursSettings* q=NULL;bool owns=false;ULONGLONG deadline=0;ULONG ownStamp=0;
    int last=-99;
    for(;;) {
        if(!q && initialized && notifyQuery) {
            HRESULT hr=CoCreateInstance(kQuietClsid,NULL,CLSCTX_ALL,kQuietIid,(void**)&q);
            if(FAILED(hr)) {q=NULL;Wh_Log(L"[notifications] COM unavailable hr=0x%08lx",(unsigned long)hr);}
        }
        std::wstring profile;ULONG active=0,stamp=0;
        bool available=NotifySnapshot(q,profile,active,stamp);
        int state=available?(active?1:0):-1;
        if(state!=last){last=state;NotifyUi(1,state);}
        if(owns && available && (profile!=kQuietOn || !active || stamp!=ownStamp)) {
            Wh_Log(L"[notifications] state changed outside timer; restore ownership released");
            owns=false;deadline=0;
        }
        if(owns && deadline && GetTickCount64()>=deadline) {
            if(available && NotifyOwnUnchanged(q,ownStamp)) {
                HRESULT hr=q->SetSelected(kQuietOff);
                Wh_Log(L"[notifications] timer expired; restore hr=0x%08lx",(unsigned long)hr);
                if(SUCCEEDED(hr)){owns=false;deadline=0;}
            }
        }
        HANDLE waiters[2]={notifyQuit,notifyWake};DWORD wait=WaitForMultipleObjects(2,waiters,FALSE,1000);
        if(wait==WAIT_OBJECT_0 || wait==WAIT_FAILED) break;
        if(wait!=WAIT_OBJECT_0+1)continue;
        EnterCriticalSection(&g_cs);int command=notifyCommand;notifyCommand=-1;int seconds=notifyCommandSeconds;LeaveCriticalSection(&g_cs);
        if(command<0)continue;
        available=NotifySnapshot(q,profile,active,stamp);
        if(!available){NotifyUi(2,1);continue;}
        if(command==0) {
            if(profile==kQuietOff) {owns=false;deadline=0;if(active)NotifyUi(2,2);continue;}
            HRESULT hr=q->SetSelected(kQuietOff);
            Wh_Log(L"[notifications] user requested on; hr=0x%08lx",(unsigned long)hr);
            if(FAILED(hr))NotifyUi(2,1);else {owns=false;deadline=0;}
        } else {
            if(profile!=kQuietOff || active) {NotifyUi(2,2);continue;}
            HRESULT hr=q->SetSelected(kQuietOn);
            Wh_Log(L"[notifications] hide for %d seconds; hr=0x%08lx",seconds,(unsigned long)hr);
            if(FAILED(hr)){NotifyUi(2,1);continue;}
            bool confirmed=false;
            for(int i=0;i<20;i++) {
                if(WaitForSingleObject(notifyQuit,100)==WAIT_OBJECT_0)break;
                if(NotifySnapshot(q,profile,active,stamp) && profile==kQuietOn && active==1){confirmed=true;break;}
            }
            if(confirmed) {owns=true;ownStamp=stamp;deadline=GetTickCount64()+(ULONGLONG)seconds*1000ULL;}
            else {
                std::wstring p;ULONG a=0,st=0;
                if(NotifySnapshot(q,p,a,st) && p==kQuietOn)q->SetSelected(kQuietOff);
                NotifyUi(2,1);
            }
        }
    }
    if(owns && NotifyOwnUnchanged(q,ownStamp)) {
        HRESULT hr=q->SetSelected(kQuietOff);
        Wh_Log(L"[notifications] worker unload restore hr=0x%08lx",(unsigned long)hr);
    }
    if(q)q->Release();if(initialized)CoUninitialize();return 0;
}
static bool NotificationStart() {
    notifyWake=CreateEventW(NULL,FALSE,FALSE,NULL);notifyQuit=CreateEventW(NULL,TRUE,FALSE,NULL);
    if(notifyWake && notifyQuit)notifyThread=CreateThread(NULL,0,NotificationWorker,NULL,0,NULL);
    return notifyThread!=NULL;
}
static void NotificationStop() {
    if(notifyQuit)SetEvent(notifyQuit);
    if(notifyThread){WaitForSingleObject(notifyThread,INFINITE);CloseHandle(notifyThread);notifyThread=NULL;}
    if(notifyWake){CloseHandle(notifyWake);notifyWake=NULL;}
    if(notifyQuit){CloseHandle(notifyQuit);notifyQuit=NULL;}
}
static void NotificationRequest(int hours) {
    if(!notifyThread || !notifyWake){MessageBoxW(p_wnd,L"Windows notification control is unavailable.",L"Notifications",MB_OK|MB_ICONWARNING);return;}
    LONG test=InterlockedCompareExchange(&notificationTestSeconds,0,0);
    int seconds=hours>0 ? (test>0 ? (int)test : hours*3600) : 0;
    EnterCriticalSection(&g_cs);notifyCommand=hours;notifyCommandSeconds=seconds;LeaveCriticalSection(&g_cs);
    SetEvent(notifyWake);
}

static std::wstring KbdLocale(LANGID lang,LCTYPE type) {
    wchar_t buf[192]={};
    if(GetLocaleInfoW(MAKELCID(lang,SORT_DEFAULT),type,buf,192)>0) return buf;
    return L"";
}
static std::wstring KbdLayoutName(HKL hkl,LANGID lang) {
    wchar_t path[120]={},value[192]={};DWORD size=sizeof(value),type=0;
    DWORD id=(DWORD)(ULONG_PTR)hkl;
    _snwprintf(path,120,L"SYSTEM\\CurrentControlSet\\Control\\Keyboard Layouts\\%08lX",(unsigned long)id);
    HKEY key=NULL;
    if(RegOpenKeyExW(HKEY_LOCAL_MACHINE,path,0,KEY_QUERY_VALUE,&key)==ERROR_SUCCESS) {
        if(RegQueryValueExW(key,L"Layout Text",NULL,&type,(BYTE*)value,&size)!=ERROR_SUCCESS || (type!=REG_SZ && type!=REG_EXPAND_SZ)) value[0]=0;
        RegCloseKey(key);
    }
    std::wstring out=value;
    if(out.empty()) out=KbdLocale(lang,LOCALE_SENGLANGUAGE);
    if(out.empty()) out=L"Input method";
    if(out.size()<9 || _wcsicmp(out.c_str()+out.size()-9,L" keyboard")!=0) out+=L" keyboard";
    return out;
}
static std::wstring KbdCode(LANGID lang) {
    std::wstring iso=KbdLocale(lang,LOCALE_SISO639LANGNAME);
    if(_wcsicmp(iso.c_str(),L"fa")==0) return L"فا";
    if(_wcsicmp(iso.c_str(),L"en")==0) return L"ENG";
    std::wstring code=KbdLocale(lang,LOCALE_SABBREVLANGNAME);
    if(code.empty()) code=iso;
    if(code.size()>3) code.resize(3);
    if(!code.empty()) CharUpperBuffW(&code[0],(DWORD)code.size());
    return code.empty()?L"?":code;
}
static void CaptureKeyboardTarget() {
    keyboardRoot=(HWND)InterlockedCompareExchangePointer(&p_previousWindow,NULL,NULL);
    keyboardTarget=NULL;keyboardTargetTid=keyboardTargetPid=0;
    if(!keyboardRoot || !IsWindow(keyboardRoot)) return;
    DWORD rootTid=GetWindowThreadProcessId(keyboardRoot,NULL);
    GUITHREADINFO gi={};gi.cbSize=sizeof(gi);
    HWND target=keyboardRoot;
    if(rootTid && GetGUIThreadInfo(rootTid,&gi) && gi.hwndFocus && IsWindow(gi.hwndFocus)) target=gi.hwndFocus;
    keyboardTarget=target;keyboardTargetTid=GetWindowThreadProcessId(target,&keyboardTargetPid);
}
static bool RefreshKeyboard() {
    int n=GetKeyboardLayoutList(0,NULL); if(n<0) n=0;if(n>256)n=256;
    std::vector<HKL> layouts(n); if(n>0){n=GetKeyboardLayoutList(n,layouts.data());layouts.resize(std::max(0,n));}
    std::vector<KeyboardChoice> next;
    for(HKL h:layouts) {
        if(!h)continue;
        bool duplicate=false;for(const auto& k:next)if(k.hkl==h)duplicate=true;
        if(duplicate)continue;
        LANGID lang=LOWORD((ULONG_PTR)h);
        KeyboardChoice k; k.hkl=h;k.code=KbdCode(lang);
        k.language=KbdLocale(lang,LOCALE_SENGLISHDISPLAYNAME);
        if(k.language.empty()) k.language=KbdLocale(lang,LOCALE_SENGLANGUAGE);
        if(k.language.empty()) k.language=L"Input language";
        k.layout=KbdLayoutName(h,lang);next.push_back(k);
    }
    HKL current=NULL;
    if(p_mode==MODE_SETTINGS && p_wnd && GetForegroundWindow()==p_wnd)
        current=GetKeyboardLayout(GetWindowThreadProcessId(p_wnd,NULL));
    if(!current && keyboardTarget && IsWindow(keyboardTarget) && GetWindowThreadProcessId(keyboardTarget,NULL)==keyboardTargetTid)
        current=GetKeyboardLayout(keyboardTargetTid);
    if(!current)current=GetKeyboardLayout(0);
    bool changed=current!=keyboardCurrent || next.size()!=keyboardChoices.size();
    if(!changed)for(size_t i=0;i<next.size();i++)if(next[i].hkl!=keyboardChoices[i].hkl){changed=true;break;}
    keyboardCurrent=current;keyboardChoices=std::move(next);return changed;
}
static int CurrentKeyboardIndex() {
    for(int i=0;i<(int)keyboardChoices.size();i++) if(keyboardChoices[i].hkl==keyboardCurrent) return i;
    return -1;
}
static int SettingsMenuAt(int x,int y) {
    if(settingsMenu==SM_NONE || x<settingsMenuX+S(2)||x>=settingsMenuX+settingsMenuW-S(2))return -1;
    int yy=y-settingsMenuY-S(7),height=S(settingsMenu==SM_KEYBOARD?60:40);
    if(yy<0 || yy>=settingsMenuShown*height)return -1;
    return yy/height+(settingsMenu==SM_KEYBOARD?settingsMenuScroll:0);
}
static HRESULT PaintSettingsMenu() {
    if(!s_settingsMenu || settingsMenu==SM_NONE)return S_FALSE;
    SurfaceDraw d;HRESULT hr=d.Start(s_settingsMenu,S(304),c_h,0,true);
    if(SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(42,42,42)));
        c_ctx->FillRectangle(D2D1::RectF(0,0,(float)settingsMenuW,(float)settingsMenuH),d.brush);
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->FillRectangle(D2D1::RectF((float)S(2),(float)S(2),(float)(settingsMenuW-S(2)),(float)(settingsMenuH-S(2))),d.brush);
        int rowH=S(settingsMenu==SM_KEYBOARD?60:40);
        for(int j=0;j<settingsMenuShown;j++) {
            int i=j+(settingsMenu==SM_KEYBOARD?settingsMenuScroll:0);float top=(float)(S(7)+j*rowH);
            bool selected=settingsMenu==SM_KEYBOARD && i==CurrentKeyboardIndex();
            if(selected || i==settingsMenuHover) {
                COLORREF color=selected ? VolumeTrackColor(g_color) : RGB(220,220,220);
                d.brush->SetColor(Col(color));c_ctx->FillRectangle(D2D1::RectF((float)S(2),top,(float)(settingsMenuW-S(2)),top+rowH),d.brush);
            }
            d.brush->SetColor(Col(selected?RGB(255,255,255):RGB(0,0,0)));
            if(settingsMenu==SM_POWER) {
                const wchar_t* labels[]={L"Sleep",L"Shut down",L"Restart",L"Hibernate"};
                int id=powerActions[i];const wchar_t* text=labels[id];
                c_ctx->DrawText(text,(UINT32)wcslen(text),f_row,D2D1::RectF((float)S(22),top,(float)(settingsMenuW-S(12)),top+rowH),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else if(settingsMenu==SM_NOTIFICATIONS && i>=0 && i<3) {
                const wchar_t* labels[]={L"Hide for 8 hours",L"Hide for 3 hours",L"Hide for 1 hour"};
                const wchar_t* text=labels[i];
                c_ctx->DrawText(text,(UINT32)wcslen(text),f_row,D2D1::RectF((float)S(20),top,(float)(settingsMenuW-S(8)),top+rowH),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else if(settingsMenu==SM_KEYBOARD && i>=0 && i<(int)keyboardChoices.size()) {
                const auto& k=keyboardChoices[i];
                if(f_settingsCode) c_ctx->DrawText(k.code.c_str(),(UINT32)k.code.size(),f_settingsCode,D2D1::RectF((float)S(16),top+S(10),(float)S(70),top+S(31)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                c_ctx->DrawText(k.language.c_str(),(UINT32)k.language.size(),f_label,D2D1::RectF((float)S(75),top+S(9),(float)(settingsMenuW-S(12)),top+S(29)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                c_ctx->DrawText(k.layout.c_str(),(UINT32)k.layout.size(),f_label,D2D1::RectF((float)S(75),top+S(29),(float)(settingsMenuW-S(12)),top+S(49)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }
    return d.Finish(hr);
}
static void FinishSettingsFade() {
    if(p_wnd)KillTimer(p_wnd,kSettingsFadeTimer);
    if(!settingsFading)return;
    settingsFading=false;
    if(c_settingsMenu)c_settingsMenu->SetContent(NULL);
    if(c_device)c_device->Commit();
}
static void CloseSettingsMenu() {
    if(settingsMenu==SM_NONE)return;
    settingsMenu=SM_NONE;settingsMenuHover=settingsMenuDown=-1;
    if(p_wnd && GetCapture()==p_wnd) ReleaseCapture();
    settingsFading=true;
    HRESULT hr=(c_device && e_settingsMenu)?AnimateScalar(NULL,e_settingsMenu,0,1,0,100,g_bzContentFade):E_FAIL;
    if(SUCCEEDED(hr))hr=c_device->Commit();
    if(FAILED(hr) || !SetTimer(p_wnd,kSettingsFadeTimer,120,NULL))FinishSettingsFade();
    InvalidatePane();
}
static void OpenSettingsMenu(SettingsMenuKind kind) {
    if(!c_device || !c_settingsMenu || p_state!=SHOWN || volumeOpen)return;
    FinishSettingsFade();
    if(kind==SM_KEYBOARD) {RefreshKeyboard();if(keyboardChoices.size()<2)return;}
    if(kind==SM_NOTIFICATIONS && (!notificationsAvailable || notificationsActive))return;
    powerActions.clear();
    if(kind==SM_POWER) {
        if(IsPwrSuspendAllowed())powerActions.push_back(0);
        powerActions.push_back(1);powerActions.push_back(2);
    }
    //language switcher 
    settingsMenu=kind;settingsMenuHover=settingsMenuDown=-1;settingsMenuScroll=0;
    int rows=kind==SM_POWER?(int)powerActions.size():(kind==SM_NOTIFICATIONS?3:(int)keyboardChoices.size());
    int rowH=S(kind==SM_KEYBOARD?60:40),bottom=std::max(0,c_h-S(178));
    int maxRows=std::max(1,(bottom-S(14))/std::max(1,rowH));
    settingsMenuShown=std::min(rows,maxRows);
    int selected=CurrentKeyboardIndex();
    if(kind==SM_KEYBOARD && selected>=settingsMenuShown)settingsMenuScroll=selected-settingsMenuShown+1;
    settingsMenuW=S(kind==SM_POWER?124:(kind==SM_NOTIFICATIONS?154:304));settingsMenuH=S(14)+settingsMenuShown*rowH;
    settingsMenuX=kind==SM_NOTIFICATIONS?S(8):(c_w-settingsMenuW)/2;settingsMenuY=std::max(0,bottom-settingsMenuH);
    HRESULT hr=c_settingsMenu->SetContent(s_settingsMenu);
    if(SUCCEEDED(hr))hr=PaintSettingsMenu();
    if(SUCCEEDED(hr))hr=c_settingsMenu->SetOffsetX((float)settingsMenuX);
    IDCompositionAnimation *alpha=NULL,*offset=NULL;
    if(SUCCEEDED(hr))hr=c_device->CreateAnimation(&alpha);
    if(SUCCEEDED(hr))hr=alpha->AddCubic(0,0,12.5f,0,0);
    if(SUCCEEDED(hr))hr=alpha->End(.08,1);
    if(SUCCEEDED(hr))hr=e_settingsMenu->SetOpacity(alpha);
    if(SUCCEEDED(hr))hr=c_device->CreateAnimation(&offset);
    if(SUCCEEDED(hr)) {
        const double dur=.25;const int steps=48;
        for(int k=0;SUCCEEDED(hr)&&k<steps;k++) {
            double t0=dur*k/steps,t1=dur*(k+1)/steps,u0=t0/dur,u1=t1/dur;
            double y0=settingsMenuY+S(10)*(1-u0)*(1-u0)*(1-u0),y1=settingsMenuY+S(10)*(1-u1)*(1-u1)*(1-u1);
            hr=offset->AddCubic(t0,(float)y0,(float)((y1-y0)/(t1-t0)),0,0);
        }
        if(SUCCEEDED(hr))hr=offset->End(dur,(float)settingsMenuY);
        if(SUCCEEDED(hr))hr=c_settingsMenu->SetOffsetY(offset);
    }
    if(SUCCEEDED(hr))hr=c_device->Commit();ComRelease(alpha);ComRelease(offset);
    if(FAILED(hr)){Wh_Log(L"[settings-menu] opening failed: 0x%08lx",(unsigned long)hr);CloseSettingsMenu();}
}
struct LocalProfileMgr : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE ActivateProfile(DWORD,LANGID,REFCLSID,REFGUID,HKL,DWORD)=0;
};
static const GUID kTsfProfilesClsid={0x33c53a50,0xf456,0x4884,{0xb0,0x49,0x85,0xfd,0x64,0x3e,0xcf,0xed}};
static const GUID kTsfMgrIid={0x71c6e74c,0x0f28,0x11d8,{0xa8,0x2a,0x00,0x06,0x5b,0x84,0x43,0x5c}};
static const GUID kTsfProfilesIid={0x1f02b6c5,0x7842,0x4ee6,{0x8a,0x0b,0x9a,0x24,0x18,0x3a,0x95,0xca}};
static const GUID kTsfThreadClsid={0xaa80e7f4,0x2021,0x11d2,{0x93,0xe0,0x00,0x60,0xb0,0x67,0xb8,0x6e}};
static const GUID kTsfThreadIid={0xaa80e801,0x2021,0x11d2,{0x93,0xe0,0x00,0x60,0xb0,0x67,0xb8,0x6e}};
static void ActivateKeyboardTsf(HKL layout) {
    ITfInputProcessorProfiles* profiles=NULL;LocalProfileMgr* mgr=NULL;ITfThreadMgr* threadMgr=NULL;
    LANGID lang=LOWORD((ULONG_PTR)layout),before=0,after=0;TfClientId client=0;
    bool threadActivated=false;
    HRESULT create=CoCreateInstance(kTsfProfilesClsid,NULL,CLSCTX_INPROC_SERVER,kTsfProfilesIid,(void**)&profiles);
    HRESULT change=create,readBefore=E_FAIL,readAfter=E_FAIL,activation=E_FAIL,threadStatus=E_FAIL;
    if(SUCCEEDED(create) && profiles) {
        readBefore=profiles->GetCurrentLanguage(&before);
        change=profiles->ChangeCurrentLanguage(lang);
        if(change==E_UNEXPECTED) {
            threadStatus=CoCreateInstance(kTsfThreadClsid,NULL,CLSCTX_INPROC_SERVER,kTsfThreadIid,(void**)&threadMgr);
            if(SUCCEEDED(threadStatus) && threadMgr) {
                threadStatus=threadMgr->Activate(&client);
                threadActivated=SUCCEEDED(threadStatus);
                if(threadActivated)change=profiles->ChangeCurrentLanguage(lang);
            }
        }
        HRESULT query=profiles->QueryInterface(kTsfMgrIid,(void**)&mgr);
        if(FAILED(query))query=CoCreateInstance(kTsfProfilesClsid,NULL,CLSCTX_INPROC_SERVER,kTsfMgrIid,(void**)&mgr);
        if(SUCCEEDED(query) && mgr) {
            const GUID zero={};
            activation=mgr->ActivateProfile(2,lang,zero,zero,layout,0x20000000);
        } else activation=query;
        readAfter=profiles->GetCurrentLanguage(&after);
    }
    Wh_Log(L"[settings-keyboard] TSF create=%08lx before=%04x/%08lx change=%08lx thread=%08lx activate=%08lx after=%04x/%08lx",(unsigned long)create,(unsigned)before,(unsigned long)readBefore,(unsigned long)change,(unsigned long)threadStatus,(unsigned long)activation,(unsigned)after,(unsigned long)readAfter);
    if(mgr)mgr->Release();if(profiles)profiles->Release();
    if(threadActivated)threadMgr->Deactivate();if(threadMgr)threadMgr->Release();
}
static void FinishKeyboardSwitch() {
    if(!keyboardSwitchInProgress)return;
    DWORD pid=0;DWORD tid=pendingKeyboardTarget && IsWindow(pendingKeyboardTarget)?GetWindowThreadProcessId(pendingKeyboardTarget,&pid):0;
    bool valid=tid && tid==pendingKeyboardTid && pid==pendingKeyboardPid;
    bool changed=valid && GetKeyboardLayout(tid)==pendingLayout;
    if(changed) ActivateKeyboardLayout(pendingLayout,0);
    RefreshKeyboard();InvalidatePane();
    Wh_Log(L"[settings-keyboard] finished verified=%d paneActive=%d",(int)changed,(int)(GetForegroundWindow()==p_wnd));
    CancelKeyboardSwitch();
}
static void KeyboardVerify(bool fallback) {
    if(!keyboardSwitchInProgress)return;
    DWORD pid=0;DWORD tid=pendingKeyboardTarget && IsWindow(pendingKeyboardTarget)?GetWindowThreadProcessId(pendingKeyboardTarget,&pid):0;
    HWND fg=GetForegroundWindow(); HWND fgRoot=fg?GetAncestor(fg,GA_ROOT):NULL;
    if(!tid || tid!=pendingKeyboardTid || pid!=pendingKeyboardPid || !IsWindow(pendingKeyboardRoot) ||
       fgRoot!=p_wnd) {
        Wh_Log(L"[settings-keyboard] verification cancelled: target/focus changed fg=%p root=%p",fg,fgRoot);FinishKeyboardSwitch();return;
    }
    HKL actual=GetKeyboardLayout(tid),paneActual=GetKeyboardLayout(0);
    Wh_Log(L"[settings-keyboard] verify desired=%p target=%p pane=%p tid=%lu",pendingLayout,actual,paneActual,tid);
    if((actual==pendingLayout && paneActual==pendingLayout) || !fallback){FinishKeyboardSwitch();return;}
    ActivateKeyboardTsf(pendingLayout);
    if(!p_wnd || !SetTimer(p_wnd,kKeyboardFinalTimer,250,NULL))KeyboardVerify(false);
}
static void DispatchKeyboardRequest() {
    HWND fg=GetForegroundWindow();HWND fgRoot=fg?GetAncestor(fg,GA_ROOT):NULL;
    DWORD pid=0;DWORD tid=pendingKeyboardTarget && IsWindow(pendingKeyboardTarget)?GetWindowThreadProcessId(pendingKeyboardTarget,&pid):0;
    if(!keyboardSwitchInProgress)return;
    if(!tid || tid!=pendingKeyboardTid || pid!=pendingKeyboardPid || !IsWindow(pendingKeyboardRoot) ||
       fgRoot!=p_wnd) {
        Wh_Log(L"[settings-keyboard] dispatch cancelled: target/focus changed fg=%p root=%p",fg,fgRoot);FinishKeyboardSwitch();return;
    }
    SetLastError(0);
    BOOL posted=PostMessageW(pendingKeyboardTarget,WM_INPUTLANGCHANGEREQUEST,0,(LPARAM)pendingLayout);
    DWORD postError=posted?0:GetLastError();
    SetLastError(0);HKL previous=ActivateKeyboardLayout(pendingLayout,0);
    DWORD activateError=previous?0:GetLastError();
    Wh_Log(L"[settings-keyboard] target=%p tid=%lu post=%d error=%lu panePrevious=%p paneNow=%p activateError=%lu",pendingKeyboardTarget,pendingKeyboardTid,(int)posted,postError,previous,GetKeyboardLayout(0),activateError);
    if(!SetTimer(p_wnd,kKeyboardVerifyTimer,250,NULL))KeyboardVerify(true);
}
static void RunMenuAction() {
    int action=menuPendingAction;menuPendingAction=-1;
    if(action<0)return;
    if(action>=8 && action<=10) {
        const int durations[]={8,3,1};NotificationRequest(durations[action-8]);return;
    }
    if(action==4) {
        DWORD pid=0;DWORD tid=pendingKeyboardTarget && IsWindow(pendingKeyboardTarget)?GetWindowThreadProcessId(pendingKeyboardTarget,&pid):0;
        if(!tid || tid!=pendingKeyboardTid || pid!=pendingKeyboardPid || !IsWindow(pendingKeyboardRoot)) {
            Wh_Log(L"[settings-keyboard] previous target no longer exists");return;
        }
        keyboardSwitchInProgress=true;
        Wh_Log(L"[settings-keyboard] switching without foreground transfer root=%p target=%p",pendingKeyboardRoot,pendingKeyboardTarget);
        DispatchKeyboardRequest();
        return;
    }
    HidePane();
    if(action==0 || action==3) {
        SetLastError(0);BOOL ok=SetSuspendState(action==3,FALSE,FALSE);
        if(!ok){DWORD err=GetLastError();Wh_Log(L"[settings-power] suspend failed=%lu",err);MessageBoxW(NULL,L"Windows could not enter the requested power state.",L"Power",MB_OK|MB_ICONWARNING);}
    } else {
        SHELLEXECUTEINFOW si={};si.cbSize=sizeof(si);si.fMask=SEE_MASK_FLAG_NO_UI;si.lpFile=L"shutdown.exe";
        si.lpParameters=action==1?L"/s /t 0":L"/r /t 0";si.nShow=SW_HIDE;
        if(!ShellExecuteExW(&si)){DWORD err=GetLastError();Wh_Log(L"[settings-power] action failed=%lu",err);MessageBoxW(NULL,L"Windows could not start the requested power action.",L"Power",MB_OK|MB_ICONWARNING);}
    }
}
static void ExecuteSettingsMenu(int index) {
    if(menuPendingAction>=0)return;
    if(settingsMenu==SM_POWER) {
        if(index<0 || index>=(int)powerActions.size())return;
        menuPendingAction=powerActions[index];
    } else if(settingsMenu==SM_NOTIFICATIONS) {
        if(index<0 || index>=3)return;
        menuPendingAction=8+index;
    } else if(settingsMenu==SM_KEYBOARD) {
        if(index<0 || index>=(int)keyboardChoices.size())return;
        pendingLayout=keyboardChoices[index].hkl;
        pendingKeyboardRoot=keyboardRoot;pendingKeyboardTarget=keyboardTarget;
        pendingKeyboardTid=keyboardTargetTid;pendingKeyboardPid=keyboardTargetPid;
        KillTimer(p_wnd,kKeyboardDispatchTimer);KillTimer(p_wnd,kKeyboardVerifyTimer);KillTimer(p_wnd,kKeyboardFinalTimer);
        menuPendingAction=4;
    } else return;
    CloseSettingsMenu();
    if(!SetTimer(p_wnd,kMenuActionTimer,125,NULL))RunMenuAction();
}
static LRESULT HandleSettingsMenu(HWND h,UINT msg,WPARAM wp,LPARAM lp,bool* handled) {
    *handled=true;
    switch(msg) {
    case WM_KEYDOWN:
        if(wp==VK_ESCAPE){CloseSettingsMenu();return 0;}
        if(wp==VK_DOWN || wp==VK_UP) {
            int size=settingsMenu==SM_POWER?(int)powerActions.size():(settingsMenu==SM_NOTIFICATIONS?3:(int)keyboardChoices.size());
            int start=settingsMenuHover>=0?settingsMenuHover:(settingsMenu==SM_KEYBOARD?std::max(0,CurrentKeyboardIndex()):0);
            settingsMenuHover=std::max(0,std::min(size-1,start+(wp==VK_DOWN?1:-1)));
            if(settingsMenu==SM_KEYBOARD)settingsMenuScroll=std::max(0,std::min(settingsMenuHover,std::max(settingsMenuHover-settingsMenuShown+1,settingsMenuScroll)));
            InvalidatePane();return 0;
        }
        if(wp==VK_RETURN){if(settingsMenuHover>=0)ExecuteSettingsMenu(settingsMenuHover);return 0;}
        *handled=false;return 0;
    case WM_MOUSEMOVE: {
        int hover=SettingsMenuAt((short)LOWORD(lp),(short)HIWORD(lp));
        if(hover!=settingsMenuHover){settingsMenuHover=hover;InvalidatePane();}
        TRACKMOUSEEVENT e={sizeof(e),TME_LEAVE,h,0};TrackMouseEvent(&e);return 0;
    }
    case WM_MOUSELEAVE:settingsMenuHover=-1;InvalidatePane();return 0;
    case WM_LBUTTONDOWN: {
        int i=SettingsMenuAt((short)LOWORD(lp),(short)HIWORD(lp));
        if(i<0){CloseSettingsMenu();return 0;}
        settingsMenuDown=i;settingsMenuHover=i;SetCapture(h);InvalidatePane();return 0;
    }
    case WM_LBUTTONUP: {
        int i=SettingsMenuAt((short)LOWORD(lp),(short)HIWORD(lp));int down=settingsMenuDown;settingsMenuDown=-1;
        if(GetCapture()==h)ReleaseCapture();
        if(i>=0 && i==down)ExecuteSettingsMenu(i);else InvalidatePane();return 0;
    }
    case WM_CAPTURECHANGED:settingsMenuDown=-1;InvalidatePane();return 0;
    case WM_MOUSEWHEEL:
        if(settingsMenu==SM_KEYBOARD && (int)keyboardChoices.size()>settingsMenuShown) {
            int delta=(short)HIWORD(wp);settingsMenuScroll=std::max(0,std::min((int)keyboardChoices.size()-settingsMenuShown,settingsMenuScroll+(delta>0?-1:1)));
            settingsMenuHover=-1;InvalidatePane();
        }return 0;
    case WM_RBUTTONDOWN:case WM_RBUTTONUP:return 0;
    default:*handled=false;return 0;
    }
}

static HRESULT PaintSettingsBody(bool pressed) {
    int h=pressed ? S(50) : c_h;
    SurfaceDraw d; HRESULT hr=d.Start(pressed?s_settingsPressed:s_settingsBody,c_w,h,0,true);
    if(SUCCEEDED(hr)) {
        const wchar_t* names[]={L"Control Panel",L"Personalization",L"PC info",L"Help",L"Change PC settings"};
        if(!pressed) {
            d.brush->SetColor(Col(Mix(g_color,RGB(255,255,255),50)));
            c_ctx->DrawText(L"Desktop",7,f_label,D2D1::RectF((float)S(40),(float)S(84),(float)(c_w-S(40)),(float)S(103)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        for(int i=0;i<5;i++) {
            if((pressed && i!=settingsPressed) || (!pressed && i==settingsPressed)) continue;
            float top=pressed ? 0.f : (float)SettingsRowY(i), bottom=top+S(50);
            if(i==settingsHover || i==settingsPressed) {
                d.brush->SetColor(Col(g_resultColorOn ? g_resultColor : Mix(g_color,RGB(255,255,255),14)));
                c_ctx->FillRectangle(D2D1::RectF(0,top,(float)c_w,bottom),d.brush);
            }
            d.brush->SetColor(Col(RGB(255,255,255)));
            f_row->SetTextAlignment(i==4 ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);
            c_ctx->DrawText(names[i],(UINT32)wcslen(names[i]),f_row,D2D1::RectF((float)S(40),top,(float)(c_w-S(40)),bottom),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        f_row->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        if(!pressed) {
            float y=(float)(c_h-S(283));
            d.brush->SetColor(Col(Mix(g_color,RGB(255,255,255),24)));
            c_ctx->FillRectangle(D2D1::RectF((float)S(40),y,(float)(c_w-S(40)),y+S(1)),d.brush);
            wchar_t levelLabel[32]={};
            if(!volumeAvailable) wcscpy(levelLabel,L"Unavailable");
            else if(volumeMuted) wcscpy(levelLabel,L"Muted");
            else _snwprintf(levelLabel,32,L"%d",volumeLevel);
            const wchar_t* labels[]={L"Network",levelLabel,brightnessAvailable ? L"Screen" : L"Unavailable",L"Notifications",L"Power",L"Keyboard"};
            const wchar_t* glyphs[]={L"\xE839",volumeMuted ? L"\xE198" : L"\xE15D",L"\xE706",L"\xE7E7",L"\xE07D",L"\xE090"};
            float col=(float)(c_w-S(80))/3.f;
            for(int i=0;i<6;i++) {
                float left=S(40)+col*(i%3),top=(float)(c_h-S(268)+S(90*(i/3)));
                if(!volumeOpen && (i==tileHover || i==tileDown)) {
                    d.brush->SetColor(Col(Mix(g_color,RGB(255,255,255),i==tileDown ? 24 : 13)));
                    c_ctx->FillRectangle(D2D1::RectF(left,top,left+col,top+S(90)),d.brush);
                }
                d.brush->SetColor(Col(RGB(255,255,255),((i==2 && !brightnessAvailable) || (i==1 && !volumeAvailable) || (i==3 && !notificationsAvailable) || (i==5 && keyboardChoices.size()<2)) ? .48f : 1.f));
                ID2D1Bitmap* originalIcon=(i==0 ? b_settingsNetwork : i==2 ? (brightnessAvailable ? b_brightActive : b_settingsBrightness) : i==3 ? b_settingsNotifications : NULL);
                if(i==5 && keyboardChoices.size()>1 && CurrentKeyboardIndex()>=0) {
                    const std::wstring& code=keyboardChoices[CurrentKeyboardIndex()].code;
                    f_settingsCode->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    c_ctx->DrawText(code.c_str(),(UINT32)code.size(),f_settingsCode,D2D1::RectF(left,top+S(20),left+col,top+S(43)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                    f_settingsCode->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                } else if(originalIcon) {
                    float iconW=(float)S(i==3 ? 34 : 32), x=left+(col-iconW)/2.f;
                    c_ctx->DrawBitmap(originalIcon,D2D1::RectF(x,top+S(15),x+iconW,top+S(47)),(i==3 && (notificationsActive || !notificationsAvailable)) ? .48f : 1.f,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                } else if((i==1 || i==4 || i==5) && f_settingsSymbol) {
                    c_ctx->DrawText(glyphs[i],1,f_settingsSymbol,D2D1::RectF(left,top+S(3),left+col,top+S(50)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                } else if(f_icon) {
                    const wchar_t* fallback=(i==1) ? (volumeMuted ? L"\xE74F" : L"\xE767") :
                                             (i==4 ? L"\xE7E8" : i==5 ? L"\xE765" : glyphs[i]);
                    c_ctx->DrawText(fallback,1,f_icon,D2D1::RectF(left,top+S(7),left+col,top+S(43)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
                c_ctx->DrawText(labels[i],(UINT32)wcslen(labels[i]),f_settingsTileLabel,
                    D2D1::RectF(left+S(2),top+S(52),left+col-S(2),top+S(68)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }
    return d.Finish(hr);
}
static HRESULT StartSettingsContent() {
    HRESULT hr=AnimateScalar(c_settingsTitle,NULL,(float)S(TITLE_X),(float)ContentTitlePx(),0,SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(c_settingsBody,NULL,0,(float)ContentPx(),ContentGroupDelay(),SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_settingsTitle,1,-1,0,ContentFadeDur(),g_bzContentFade);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_settingsBody,1,-1,0,ContentFadeDur(),g_bzContentFade);
    return hr;
}
static HRESULT StartDevicesContent() {
    if(!c_devicesTitle || !c_devicesBody || !e_devicesTitle || !e_devicesBody) return E_FAIL;
    HRESULT hr=AnimateScalar(c_devicesTitle,NULL,(float)S(TITLE_X),(float)ContentTitlePx(),0,SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(c_devicesBody,NULL,0,(float)ContentPx(),ContentGroupDelay(),SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_devicesTitle,1,-1,0,ContentFadeDur(),g_bzContentFade);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_devicesBody,1,-1,0,ContentFadeDur(),g_bzContentFade);
    return hr;
}
static HRESULT FadeDevicesOut() {
    if(!e_devicesTitle || !e_devicesBody) return E_FAIL;
    HRESULT hr=AnimateScalar(NULL,e_devicesTitle,0,1,0,100.0,g_bzContentFade);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_devicesBody,0,1,0,100.0,g_bzContentFade);
    return hr;
}
static HRESULT StartSearchContent() {
    HRESULT hr=AnimateScalar(c_title,NULL,(float)S(TITLE_X),(float)ContentTitlePx(),ElemDelay(0),SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(c_label,NULL,(float)S(TITLE_X),(float)ContentPx(),ContentGroupDelay(),SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(c_box,NULL,(float)S(BOX_X),(float)ContentPx(),ContentGroupDelay(),SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_title,1,-1,0,ContentFadeDur(),g_bzContentFade);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_label,1,-1,0,ContentFadeDur(),g_bzContentFade);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_box,1,-1,0,ContentFadeDur(),g_bzContentFade);
    if(SUCCEEDED(hr)) hr=e_searchRows->SetOpacity(1.f);
    if(SUCCEEDED(hr)) hr=e_searchPressed->SetOpacity(1.f);
    if(SUCCEEDED(hr)) hr=e_searchScroll->SetOpacity(1.f);
    return hr;
}
//I HATE THIS FUCKING P LANGUAGE
static HRESULT FadeSearchOut() {
    IDCompositionEffectGroup* effects[]={e_title,e_label,e_box,e_searchRows,e_searchPressed,e_searchScroll};
    HRESULT hr=S_OK;
    for(auto effect:effects) if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,effect,0,1,0,100.0,g_bzContentFade);
    return hr;
}
static void ResetSettingsPress() {
    settingsMouseDown=false; settingsPressed=-1;
    if(p_wnd && GetCapture()==p_wnd) ReleaseCapture();
    if(c_settingsPressed) c_settingsPressed->SetContent(NULL);
}
static HRESULT ScaleSettingsPress(float from,float to,double duration) {
    if(!c_device || !t_settingsPressed) return E_FAIL;
    IDCompositionAnimation* a=NULL; HRESULT hr=c_device->CreateAnimation(&a);
    for(int i=0;SUCCEEDED(hr) && i<20;i++) {
        double t0=duration*i/20,t1=duration*(i+1)/20,u0=t0/duration,u1=t1/duration;
        double v0=from+(to-from)*(1-(1-u0)*(1-u0)*(1-u0));
        double v1=from+(to-from)*(1-(1-u1)*(1-u1)*(1-u1));
        hr=a->AddCubic(t0,(float)v0,(float)((v1-v0)/(t1-t0)),0,0);
    }
    if(SUCCEEDED(hr)) hr=a->End(duration,to);
    if(SUCCEEDED(hr)) hr=t_settingsPressed->SetScaleX(a);
    if(SUCCEEDED(hr)) hr=t_settingsPressed->SetScaleY(a);
    ComRelease(a); return hr;
}
static void StartSettingsPress(int i) {
    if(i<0 || p_state!=SHOWN || p_switchWaiting || !c_settingsPressed) return;
    ResetSettingsPress(); settingsPressed=i; settingsHover=i; settingsMouseDown=true; settingsPressStart=NowMs(); SetCapture(p_wnd);
    HRESULT hr=c_settingsPressed->SetOffsetY((float)SettingsRowY(i));
    if(SUCCEEDED(hr)) hr=t_settingsPressed->SetCenterX((float)c_w/2);
    if(SUCCEEDED(hr)) hr=t_settingsPressed->SetCenterY((float)S(50)/2);
    if(SUCCEEDED(hr)) hr=c_settingsPressed->SetContent(s_settingsPressed);
    if(SUCCEEDED(hr)) hr=PaintSettingsBody(false);
    if(SUCCEEDED(hr)) hr=PaintSettingsBody(true);
    if(SUCCEEDED(hr)) hr=ScaleSettingsPress(1.f,.976f,.11);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) { ResetSettingsPress(); InvalidatePane(); }
}
static void EndSettingsPress() {
    if(settingsPressed<0) return;
    settingsMouseDown=false; if(GetCapture()==p_wnd) ReleaseCapture();
    double u=std::max(0.0,std::min(1.0,(NowMs()-settingsPressStart)/110.0));
    float current=(float)(1.0-.024*(1-(1-u)*(1-u)*(1-u)));
    HRESULT hr=ScaleSettingsPress(current,1.f,.14);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) {ResetSettingsPress(); InvalidatePane();}
}
static void RunSettingsAction(int id) {
    const wchar_t* targets[]={L"control.exe", L"shell:::{ED834ED6-4B5A-4BFE-8F11-A626DCB6A921}",
       L"shell:::{26EE0668-A00A-44D7-9371-BEB064C98683}\\5\\::{BB06C0E4-D293-4F75-8A90-CB05B6477EEE}",
       L"https://support.microsoft.com/",L"ms-settings:"};
    if(id<0 || id>=5) return;
    SHELLEXECUTEINFOW si={sizeof(si)}; si.fMask=SEE_MASK_FLAG_NO_UI; si.hwnd=p_wnd; si.nShow=SW_SHOWNORMAL;
    PIDLIST_ABSOLUTE pidl=NULL;
    if((id==1 || id==2) && SUCCEEDED(SHParseDisplayName(targets[id],NULL,&pidl,0,NULL)) && pidl) {si.fMask|=SEE_MASK_INVOKEIDLIST; si.lpIDList=pidl;}
    else si.lpFile=targets[id];
    HidePane(); BOOL ok=ShellExecuteExW(&si); DWORD error=ok?0:GetLastError(); if(pidl) CoTaskMemFree(pidl);
    if(!ok) {Wh_Log(L"[unified] settings action=%d failed error=%lu",id,error); MessageBoxW(NULL,L"Windows could not open this item. See Windhawk log.",L"Settings",MB_OK|MB_ICONWARNING);}
}
static void FinishDevicePanelSwitch() {
    if(p_wnd) KillTimer(p_wnd,kDeviceSwitchPhaseTimer);
    if(!p_deviceSwitchPending) return;
    PanelMode target=p_deviceSwitchTarget;p_deviceSwitchPending=false;
    if(p_state==HIDDEN || p_state==HIDING || !c_device) {p_switchWaiting=false;return;}
    p_mode=target;settingsHover=-1;SetFocus(p_wnd);
    HRESULT hr=S_OK;
    if(target==MODE_DEVICES) {
        devPage=0;devHover=devDown=-1;devSelected=-1;
        hr=PaintDevicesTitle();if(SUCCEEDED(hr)) hr=PaintDevicesBody();
    } else if(target==MODE_SETTINGS) {
        RefreshKeyboard();PollVolume();brightnessAvailable=false;brightnessLevel=-1;
        QueueBrightness(false,0);SetTimer(p_wnd,kVolumePollTimer,800,NULL);
        hr=PaintSettingsTitle();if(SUCCEEDED(hr)) hr=PaintSettingsBody(false);
    }
    if(target==MODE_SETTINGS) {
        if(SUCCEEDED(hr)) hr=e_settingsGroup->SetOpacity(1.f);
        if(SUCCEEDED(hr)) hr=StartSettingsContent();
    } else if(target==MODE_DEVICES) {
        if(SUCCEEDED(hr)) hr=StartDevicesContent();
    } else if(SUCCEEDED(hr)) hr=StartSearchContent();
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) {
        Wh_Log(L"[devices] content switch failed 0x%08lx",(unsigned long)hr);
        p_switchWaiting=false;HidePane();return;
    }
    p_switchWaiting=true;
    if(!SetTimer(p_wnd,kSwitchTimer,(UINT)(std::max(SlideDur()+ContentGroupDelay(),ContentFadeDur())+25),NULL)) {
        p_switchWaiting=false;
        if(target==MODE_SEARCH && p_state==SHOWN) {PlaceEdit(0);RestoreEditAfterFlyout(true);}
    }
    InvalidatePane();
}
static bool BeginDevicePanelSwitch(PanelMode target) {
    if(!c_device || !e_title || !e_searchRows || !e_settingsGroup) return false;
    CancelKeyboardSwitch();
    KillTimer(p_wnd,kSwitchTimer);p_switchWaiting=false;
    KillTimer(p_wnd,kSettingPressTimer);settingsPending=-1;ResetSettingsPress();
    KillTimer(p_wnd,kVolumePollTimer);CloseVolumeImmediate();CloseSettingsMenu();
    CloseContextMenu();CloseScopeMenu();CancelEditRestore();ResetPress();
    if(p_mode==MODE_DEVICES) CancelDevicePress();
    if(p_mode==MODE_SEARCH) {GfxRefresh();HideEditForFlyout();MaskEditSurface();}
    p_deviceSwitchTarget=target;p_deviceSwitchPending=true;p_switchWaiting=true;
    HRESULT hr=p_mode==MODE_SEARCH ? FadeSearchOut() :
               p_mode==MODE_DEVICES ? FadeDevicesOut() : AnimateScalar(NULL,e_settingsGroup,0,1,0,100.0,g_bzContentFade);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) {
        Wh_Log(L"[devices] outgoing fade failed 0x%08lx",(unsigned long)hr);
        FinishDevicePanelSwitch();return true;
    }
    if(!SetTimer(p_wnd,kDeviceSwitchPhaseTimer,120,NULL)) FinishDevicePanelSwitch();
    return true;
}

static bool RequestPanel(PanelMode mode) {
    CancelKeyboardSwitch();
    if(menuPendingAction>=0){KillTimer(p_wnd,kMenuActionTimer);menuPendingAction=-1;}
    if(p_deviceSwitchPending) return true;
    if(p_state==HIDDEN || p_state==HIDING) {p_mode=mode; ShowPane(); return true;}
    if(p_mode==mode) {HidePane(); return true;}
    if(p_mode==MODE_DEVICES || mode==MODE_DEVICES) return BeginDevicePanelSwitch(mode);
    if(!c_device || !e_title || !e_searchRows || !e_settingsGroup) return false;
    KillTimer(p_wnd,kSwitchTimer); p_switchWaiting=false; KillTimer(p_wnd,kSettingPressTimer); settingsPending=-1; ResetSettingsPress();
    KillTimer(p_wnd,kVolumePollTimer); CloseVolumeImmediate(); CloseSettingsMenu();
    CloseContextMenu(); CloseScopeMenu(); CancelEditRestore(); ResetPress();
    if(p_mode==MODE_SEARCH) { GfxRefresh(); HideEditForFlyout(); MaskEditSurface(); }
    p_mode=mode; settingsHover=-1; SetFocus(p_wnd);
    if(mode==MODE_SETTINGS) {RefreshKeyboard();PollVolume();brightnessAvailable=false;brightnessLevel=-1;QueueBrightness(false,0);SetTimer(p_wnd,kVolumePollTimer,800,NULL);}
    HRESULT hr=mode==MODE_SETTINGS ? FadeSearchOut() : AnimateScalar(NULL,e_settingsGroup,0,1,0,100.0,g_bzContentFade);
    if(SUCCEEDED(hr) && mode==MODE_SETTINGS) hr=e_settingsGroup->SetOpacity(1.f);
    if(SUCCEEDED(hr)) hr=(mode==MODE_SETTINGS ? StartSettingsContent() : StartSearchContent());
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) {Wh_Log(L"[unified] content switch failed 0x%08lx",(unsigned long)hr); HidePane();return false;}
    Wh_Log(L"[unified] content switch target=%s commit=0x%08lx",mode==MODE_SEARCH ? L"search" : L"settings",(unsigned long)hr);
    p_switchWaiting=true;
    if(!SetTimer(p_wnd,kSwitchTimer,(UINT)(std::max(SlideDur()+ContentGroupDelay(),ContentFadeDur())+25),NULL)) {
        p_switchWaiting=false;
        if(mode==MODE_SEARCH && p_state==SHOWN) {PlaceEdit(0); RestoreEditAfterFlyout(true);}
    }
    InvalidatePane(); return true;
}
static void DismissForNative() {
    if(p_deviceSwitchPending) {KillTimer(p_wnd,kDeviceSwitchPhaseTimer);p_deviceSwitchPending=false;}
    if(p_mode==MODE_DEVICES) CancelDevicePress();
    CancelKeyboardSwitch();
    if(p_state==HIDDEN) return;
    KillTimer(p_wnd,kSwitchTimer); p_switchWaiting=false; KillTimer(p_wnd,kMotionTimer); KillTimer(p_wnd,kSettingPressTimer); settingsPending=-1;
    KillTimer(p_wnd,kVolumePollTimer); CloseVolumeImmediate(); CloseSettingsMenu();
    CloseContextMenu(); CloseScopeMenu(); CancelEditRestore(); ResetPress(); ResetSettingsPress(); HideEditForFlyout();
    ShowWindow(p_wnd,SW_HIDE); p_state=HIDDEN; p_animating=false; ClearRows(); GfxRelease();
}
static IAudioEndpointVolume* OpenDefaultVolumeEndpoint() {
    IMMDeviceEnumerator* enumerator=NULL; IMMDevice* device=NULL; IAudioEndpointVolume* endpoint=NULL;
    HRESULT hr=CoCreateInstance(__uuidof(MMDeviceEnumerator),NULL,CLSCTX_ALL,__uuidof(IMMDeviceEnumerator),(void**)&enumerator);
    if(SUCCEEDED(hr)) hr=enumerator->GetDefaultAudioEndpoint(eRender,eMultimedia,&device);
    if(SUCCEEDED(hr)) hr=device->Activate(__uuidof(IAudioEndpointVolume),CLSCTX_ALL,NULL,(void**)&endpoint);
    if(device) device->Release(); if(enumerator) enumerator->Release();
    if(FAILED(hr)) { if(endpoint) endpoint->Release(); return NULL; }
    return endpoint;
}
static bool PollVolume() {
    IAudioEndpointVolume* e=volumeEndpoint ? volumeEndpoint : OpenDefaultVolumeEndpoint();
    float level=0; BOOL mute=FALSE;
    bool ok=e && SUCCEEDED(e->GetMasterVolumeLevelScalar(&level)) && SUCCEEDED(e->GetMute(&mute));
    if(e && e!=volumeEndpoint) e->Release();
    int value=ok ? (int)std::lround(std::max(0.f,std::min(1.f,level))*100.f) : -1;
    bool changed=(volumeAvailable!=ok || volumeLevel!=value || volumeMuted!=(mute!=FALSE));
    volumeAvailable=ok; volumeLevel=value; volumeMuted=ok && mute!=FALSE;
    return changed;
}
static int SettingsTileAt(int x,int y) {
    int left=S(40),width=c_w-S(80),top=c_h-S(268),height=S(90);
    if(x<left || x>=left+width || y<top || y>=top+2*height) return -1;
    int col=std::min(2,(int)((long long)(x-left)*3/width));
    int row=(y-top)/height; int id=row*3+col;
    return (id==2 && !brightnessAvailable) || (id==5 && keyboardChoices.size()<2) ? -1 : id;
}
static int VolumeX() { return (c_w-S(68))/2 + (brightnessMode ? (c_w-S(80))/3 : 0); }
static int VolumeY() { return std::max(0,c_h-S(310)); }
static bool VolumeInside(int x,int y) {return x>=VolumeX() && x<VolumeX()+S(68) && y>=VolumeY() && y<VolumeY()+S(252);}
static bool VolumeMuteInside(int x,int y) {
    return x>=VolumeX()+S(3) && x<VolumeX()+S(65) && y>=VolumeY()+S(3) && y<VolumeY()+S(54);
}
static HRESULT PaintVolume() {
    if(!s_volume || !c_ctx) return S_FALSE;
    SurfaceDraw d; HRESULT hr=d.Start(s_volume,S(68),S(252),RGB(42,42,42),false);
    if(SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->FillRectangle(D2D1::RectF((float)S(2),(float)S(2),(float)S(66),(float)S(250)),d.brush);
        if(!brightnessMode && (volumeMuteHover || volumeMuteDown)) {
            d.brush->SetColor(Col(volumeMuteDown ? RGB(200,200,200) : RGB(229,229,229)));
            c_ctx->FillRectangle(D2D1::RectF((float)S(3),(float)S(3),(float)S(65),(float)S(53)),d.brush);
        }
        d.brush->SetColor(Col(RGB(0,0,0)));
        const wchar_t* glyph=volumeMuted ? L"\xE198" : L"\xE15D";
        if(brightnessMode && b_brightDark) c_ctx->DrawBitmap(b_brightDark,D2D1::RectF((float)S(18),(float)S(10),(float)S(50),(float)S(42)),1.f,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        else if(brightnessMode && f_icon) { const wchar_t* sun=L"\xE706"; c_ctx->DrawText(sun,1,f_icon,D2D1::RectF((float)S(10),(float)S(5),(float)S(58),(float)S(48)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP); }
        else if(f_volumeSymbol) c_ctx->DrawText(glyph,1,f_volumeSymbol,D2D1::RectF((float)S(10),(float)S(5),(float)S(58),(float)S(48)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        else if(f_icon) { glyph=volumeMuted ? L"\xE74F" : L"\xE767"; c_ctx->DrawText(glyph,1,f_icon,D2D1::RectF((float)S(10),(float)S(5),(float)S(58),(float)S(48)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP); }
        d.brush->SetColor(Col(RGB(190,190,190)));
        c_ctx->FillRectangle(D2D1::RectF((float)S(11),(float)S(55),(float)S(57),(float)S(56)),d.brush);
        float top=(float)S(72), bottom=(float)S(236), left=(float)S(29), right=(float)S(40);
        d.brush->SetColor(Col(RGB(221,221,221)));c_ctx->FillRectangle(D2D1::RectF(left,top,right,bottom),d.brush);
        float level=(float)std::max(0,std::min(100,brightnessMode ? brightnessLevel : volumeLevel))/100.f;
        float thumb=bottom-(bottom-top)*level;
        if(brightnessMode ? brightnessAvailable : (!volumeMuted && volumeAvailable)) {
            d.brush->SetColor(Col(VolumeTrackColor(g_color)));c_ctx->FillRectangle(D2D1::RectF(left,thumb,right,bottom),d.brush);
        }
        d.brush->SetColor(Col(RGB(0,0,0)));
        thumb=std::max(top,std::min(bottom-(float)S(11),thumb-(float)S(5)));
        c_ctx->FillRectangle(D2D1::RectF(left,thumb,right,thumb+S(11)),d.brush);
    }
    return d.Finish(hr);
}
static HRESULT PaintVolumeTip() {
    if(!s_volumeTip) return S_FALSE;
    SurfaceDraw d; HRESULT hr=d.Start(s_volumeTip,S(40),S(32),RGB(85,85,85),false);
    if(SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(255,255,255)));c_ctx->FillRectangle(D2D1::RectF((float)S(2),(float)S(2),(float)S(38),(float)S(30)),d.brush);
        wchar_t text[8];_snwprintf(text,8,L"%d",std::max(0,brightnessMode ? brightnessLevel : volumeLevel));
        d.brush->SetColor(Col(RGB(0,0,0)));f_label->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        c_ctx->DrawText(text,(UINT32)wcslen(text),f_label,D2D1::RectF(0,(float)S(6),(float)S(40),(float)S(28)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        f_label->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    }
    return d.Finish(hr);
}
static void PositionVolumeTip() {
    if(!c_volumeTip) return;
    if(!volumeDragging) {c_volumeTip->SetContent(NULL);return;}
    float fraction=(float)std::max(0,std::min(100,brightnessMode ? brightnessLevel : volumeLevel))/100.f;
    int y=VolumeY()+S(72)+(int)((S(236)-S(72))*(1.f-fraction))-S(16);
    c_volumeTip->SetOffsetX((float)std::max(0,VolumeX()-S(46)));
    c_volumeTip->SetOffsetY((float)std::max(0,std::min(c_h-S(32),y)));
    c_volumeTip->SetContent(s_volumeTip);
}
static void CloseVolumeImmediate() {
    if(p_wnd) {KillTimer(p_wnd,kVolumeCloseTimer);}
    volumeOpen=false; volumeClosing=false; volumeDragging=false;volumeMuteDown=false;volumeMuteHover=false;tileDown=-1;tileHover=-1;brightnessMode=false;brightnessPointerEntered=false;
    if(p_wnd && GetCapture()==p_wnd) ReleaseCapture();
    if(c_volume) c_volume->SetContent(NULL);
    if(c_volumeTip) c_volumeTip->SetContent(NULL);
    if(volumeEndpoint) {volumeEndpoint->Release();volumeEndpoint=NULL;}
}
static void BeginVolumeClose() {
    if(!volumeOpen || volumeClosing) return;
    volumeClosing=true;volumeDragging=false;volumeMuteDown=false;volumeMuteHover=false;
    if(GetCapture()==p_wnd) ReleaseCapture();
    if(c_volumeTip) c_volumeTip->SetContent(NULL);
    HRESULT hr=AnimateScalar(NULL,e_volume,0,1,0,100,g_bzContentFade);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr) || !SetTimer(p_wnd,kVolumeCloseTimer,120,NULL)) {CloseVolumeImmediate();InvalidatePane();}
}
static void OpenVolume() {
    if(!c_device || !c_volume || p_state!=SHOWN) return;
    brightnessMode=false;
    if(volumeEndpoint) {volumeEndpoint->Release();volumeEndpoint=NULL;}
    volumeEndpoint=OpenDefaultVolumeEndpoint();
    if(!volumeEndpoint) {volumeAvailable=false;volumeLevel=-1;InvalidatePane();return;}
    PollVolume(); KillTimer(p_wnd,kVolumeCloseTimer);
    volumeOpen=true;volumeClosing=false;volumeDragging=false;volumeMuteHover=false;volumeMuteDown=false;
    tileDown=-1;tileHover=-1;
    HRESULT hr=c_volume->SetContent(s_volume);
    if(SUCCEEDED(hr)) hr=PaintVolume();
    if(SUCCEEDED(hr)) hr=c_volume->SetOffsetX((float)VolumeX());
    IDCompositionAnimation *alpha=NULL,*offset=NULL;
    if(SUCCEEDED(hr)) hr=c_device->CreateAnimation(&alpha);
    if(SUCCEEDED(hr)) hr=alpha->AddCubic(0,0,12.5f,0,0);
    if(SUCCEEDED(hr)) hr=alpha->End(.08,1);
    if(SUCCEEDED(hr)) hr=e_volume->SetOpacity(alpha);
    if(SUCCEEDED(hr)) hr=c_device->CreateAnimation(&offset);
    if(SUCCEEDED(hr)) {
        const double dur=.25; const int steps=48;
        for(int k=0;SUCCEEDED(hr)&&k<steps;k++) {
            double t0=dur*k/steps,t1=dur*(k+1)/steps,u0=t0/dur,u1=t1/dur;
            double y0=VolumeY()+S(10)*(1-u0)*(1-u0)*(1-u0), y1=VolumeY()+S(10)*(1-u1)*(1-u1)*(1-u1);
            hr=offset->AddCubic(t0,(float)y0,(float)((y1-y0)/(t1-t0)),0,0);
        }
        if(SUCCEEDED(hr)) hr=offset->End(dur,(float)VolumeY());
        if(SUCCEEDED(hr)) hr=c_volume->SetOffsetY(offset);
    }
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    ComRelease(alpha);ComRelease(offset);
    if(FAILED(hr)) {Wh_Log(L"[unified-volume] opening failed 0x%08lx",(unsigned long)hr);CloseVolumeImmediate();}
    InvalidatePane();
}
static void OpenBrightness() {
    if(!c_device || !c_volume || p_state!=SHOWN) return;
    if(!brightnessAvailable || brightnessLevel<0) return;
    brightnessMode=true; KillTimer(p_wnd,kVolumeCloseTimer);
    POINT cursor={};
    brightnessPointerEntered=GetCursorPos(&cursor) && ScreenToClient(p_wnd,&cursor) && VolumeInside(cursor.x,cursor.y);
    volumeOpen=true;volumeClosing=false;volumeDragging=false;volumeMuteHover=false;volumeMuteDown=false;
    tileDown=-1;tileHover=-1;
    HRESULT hr=c_volume->SetContent(s_volume);
    if(SUCCEEDED(hr)) hr=PaintVolume();
    if(SUCCEEDED(hr)) hr=c_volume->SetOffsetX((float)VolumeX());
    IDCompositionAnimation *alpha=NULL,*offset=NULL;
    if(SUCCEEDED(hr)) hr=c_device->CreateAnimation(&alpha);
    if(SUCCEEDED(hr)) hr=alpha->AddCubic(0,0,12.5f,0,0);
    if(SUCCEEDED(hr)) hr=alpha->End(.08,1);
    if(SUCCEEDED(hr)) hr=e_volume->SetOpacity(alpha);
    if(SUCCEEDED(hr)) hr=c_device->CreateAnimation(&offset);
    if(SUCCEEDED(hr)) {
        const double dur=.25; const int steps=48;
        for(int k=0;SUCCEEDED(hr)&&k<steps;k++) {
            double t0=dur*k/steps,t1=dur*(k+1)/steps,u0=t0/dur,u1=t1/dur;
            double y0=VolumeY()+S(10)*(1-u0)*(1-u0)*(1-u0), y1=VolumeY()+S(10)*(1-u1)*(1-u1)*(1-u1);
            hr=offset->AddCubic(t0,(float)y0,(float)((y1-y0)/(t1-t0)),0,0);
        }
        if(SUCCEEDED(hr)) hr=offset->End(dur,(float)VolumeY());
        if(SUCCEEDED(hr)) hr=c_volume->SetOffsetY(offset);
    }
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    ComRelease(alpha);ComRelease(offset);
    if(FAILED(hr)) {Wh_Log(L"[unified-brightness] opening failed 0x%08lx",(unsigned long)hr);CloseVolumeImmediate();}
    InvalidatePane();
}
static void SetVolumeFromY(int y) {
    if(!brightnessMode && !volumeEndpoint) return;
    if(brightnessMode && !brightnessAvailable) return;
    int a=VolumeY()+S(72),b=VolumeY()+S(236);
    int value=std::max(0,std::min(100,(int)std::lround(100.0*(b-y)/std::max(1,b-a))));
    if(brightnessMode) {
        if(value==brightnessLevel) return;
        brightnessLevel=value; QueueBrightness(true,value); InvalidatePane(); return;
    }
    if(value==volumeLevel) return;
    HRESULT hr=volumeEndpoint->SetMasterVolumeLevelScalar(value/100.f,NULL);
    if(FAILED(hr)) Wh_Log(L"[unified-volume] set failed 0x%08lx",(unsigned long)hr);
    PollVolume();InvalidatePane();
}
static void ToggleVolumeMute() {
    if(!volumeEndpoint) return;
    BOOL muted=FALSE;HRESULT hr=volumeEndpoint->GetMute(&muted);
    if(SUCCEEDED(hr)) hr=volumeEndpoint->SetMute(!muted,NULL);
    if(FAILED(hr)) Wh_Log(L"[unified-volume] mute failed 0x%08lx",(unsigned long)hr);
    PollVolume();InvalidatePane();
}

static void OpenNativeNetworkFlyout() {
    const int mods[]={VK_CONTROL,VK_MENU,VK_SHIFT,VK_LWIN,VK_RWIN};
    for(int key:mods) {
        if(GetAsyncKeyState(key)&0x8000) {
            MessageBoxW(p_wnd,L"Release the modifier keys, then try again.",L"Network",MB_OK|MB_ICONINFORMATION);
            return;
        }
    }
    HidePane();
    INPUT in[4]={};
    for(auto& e:in)e.type=INPUT_KEYBOARD;
    in[0].ki.wVk=VK_LWIN;
    in[1].ki.wVk='A';
    in[2].ki.wVk='A';in[2].ki.dwFlags=KEYEVENTF_KEYUP;
    in[3].ki.wVk=VK_LWIN;in[3].ki.dwFlags=KEYEVENTF_KEYUP;
    SetLastError(0);UINT sent=SendInput(4,in,sizeof(INPUT));DWORD error=sent==4?0:GetLastError();
    if(sent!=4) {
        if(sent>0) {INPUT release[2]={};release[0].type=release[1].type=INPUT_KEYBOARD;
            release[0].ki.wVk='A';release[0].ki.dwFlags=KEYEVENTF_KEYUP;
            release[1].ki.wVk=VK_LWIN;release[1].ki.dwFlags=KEYEVENTF_KEYUP;
            SendInput(2,release,sizeof(INPUT));}
        Wh_Log(L"[unified-network] could not send Win+A: sent=%u error=%lu",sent,error);
        MessageBoxW(NULL,L"Windows Quick Settings could not be opened.",L"Network",MB_OK|MB_ICONWARNING);
    } else Wh_Log(L"[unified-network] requested Windows Quick Settings using Win+A");
}

static int DeviceSelectedTopology() {
    UINT32 np=0,nm=0; LONG r=GetDisplayConfigBufferSizes(QDC_DATABASE_CURRENT,&np,&nm);
    if(r!=ERROR_SUCCESS || !np || !nm) return -1;
    std::vector<DISPLAYCONFIG_PATH_INFO> paths(np);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(nm);
    DISPLAYCONFIG_TOPOLOGY_ID topology=(DISPLAYCONFIG_TOPOLOGY_ID)0;
    r=QueryDisplayConfig(QDC_DATABASE_CURRENT,&np,paths.data(),&nm,modes.data(),&topology);
    if(r!=ERROR_SUCCESS) {Wh_Log(L"[devices] topology query failed %ld",r);return -1;}
    switch(topology) {
        case DISPLAYCONFIG_TOPOLOGY_INTERNAL:return 0;
        case DISPLAYCONFIG_TOPOLOGY_CLONE:return 1;
        case DISPLAYCONFIG_TOPOLOGY_EXTEND:return 2;
        case DISPLAYCONFIG_TOPOLOGY_EXTERNAL:return 3;
        default:return -1;
    }
}
static HRESULT PaintDevicesTitle() {
    int w=std::max(1,c_w-S(TITLE_X)), h=S(TITLE_H);
    SurfaceDraw d;HRESULT hr=d.Start(s_devicesTitle,w,h,0,true);
    if(SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(255,255,255)));
        if(devPage) {
            float cx=(float)S(15),cy=(float)S(18),rad=(float)S(14),t=(float)std::max(1,S(2));
            bool hover=devHover==10, down=devDown==10 && hover;
            if(hover && !down) {
                d.brush->SetColor(Col(RGB(255,255,255),.24f));
                c_ctx->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx,cy),rad,rad),d.brush);
            }
            d.brush->SetColor(Col(RGB(255,255,255)));
            if(f_devicesBack) {
                const wchar_t* glyph=down ? L"\xE0B3" : L"\xE0BA";
                c_ctx->DrawText(glyph,1,f_devicesBack,D2D1::RectF(0,0,(float)S(30),(float)h),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else {
                c_ctx->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx,cy),rad,rad),d.brush,t);
                c_ctx->DrawLine(D2D1::Point2F(S(9),cy),D2D1::Point2F(S(22),cy),d.brush,t);
                c_ctx->DrawLine(D2D1::Point2F(S(9),cy),D2D1::Point2F(S(15),cy-S(6)),d.brush,t);
                c_ctx->DrawLine(D2D1::Point2F(S(9),cy),D2D1::Point2F(S(15),cy+S(6)),d.brush,t);
            }
        }
        const wchar_t* title=devPage==0?L"Devices":devPage==1?L"Play":devPage==2?L"Print":L"Project";
        c_ctx->DrawText(title,(UINT32)wcslen(title),f_title,D2D1::RectF((float)S(devPage?40:0),0,(float)w,(float)h),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    return d.Finish(hr);
}
static COLORREF DevicesHoverColor(COLORREF panel) {
    COLORREF active=VolumeTrackColor(panel);
    auto lerp=[](int a,int b,double amount)->int { return std::max(0,std::min(255,(int)std::lround(a+(b-a)*amount))); };
    return RGB(lerp(GetRValue(panel),GetRValue(active),.49),
               lerp(GetGValue(panel),GetGValue(active),.304),
               lerp(GetBValue(panel),GetBValue(active),.571));
}
static HRESULT PaintDevicesBody() {
    SurfaceDraw d;HRESULT hr=d.Start(s_devicesBody,c_w,c_h,0,true);
    if(SUCCEEDED(hr)) {
        const wchar_t* caption=devPage==3?L"Project to a connected screen":L"Desktop";
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->DrawText(caption,(UINT32)wcslen(caption),f_row,D2D1::RectF((float)S(40),(float)S(84),(float)(c_w-S(40)),(float)S(105)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        if(devPage==1 || devPage==2) {
            const wchar_t* text=devPage==1?L"You can only play from apps.":L"You can only print from apps.";
            c_ctx->DrawText(text,(UINT32)wcslen(text),f_row,D2D1::RectF((float)S(40),(float)S(120),(float)(c_w-S(40)),(float)S(150)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        } else {
            const wchar_t* devNames[]={L"Play",L"Print",L"Project"};
            const wchar_t* projNames[]={L"PC screen only",L"Duplicate",L"Extend",L"Second screen only"};
            const bool proj=devPage==3;int count=proj?4:3;
            for(int i=0;i<count;i++) {
                if(!proj && i==devPressed) continue;
                int top=proj?124+120*i:115+80*i,height=proj?120:80;
                if(i==devHover || i==devDown || (proj && i==devSelected)) {
                    COLORREF fill=proj ? VolumeTrackColor(g_color) : DevicesHoverColor(g_color);
                    d.brush->SetColor(Col(fill, proj && i==devDown ? 0.85f:1.f));
                    c_ctx->FillRectangle(D2D1::RectF(0,(float)S(top),(float)c_w,(float)S(top+height)),d.brush);
                }
                d.brush->SetColor(Col(RGB(255,255,255)));
                ID2D1Bitmap* b=proj?b_projection[i]:b_devices[i];
                if(b) {
                    int iconTop=proj?top+31:top+20, width=proj?90:40, ih=proj?60:40;
                    c_ctx->DrawBitmap(b,D2D1::RectF((float)S(40),(float)S(iconTop),(float)S(40+width),(float)S(iconTop+ih)),1.f,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                }
                const wchar_t* name=proj?projNames[i]:devNames[i];
                c_ctx->DrawText(name,(UINT32)wcslen(name),f_row,D2D1::RectF((float)S(proj?140:100),(float)S(proj?top+32:top+20),(float)(c_w-S(30)),(float)S(proj?top+72:top+60)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }
    return d.Finish(hr);
}
static int DeviceHit(int x,int y) {
    if(x<0 || x>=S(PANEL_W)) return -1;
    if(devPage && x>=S(40) && x<S(75) && y>=S(25) && y<S(72)) return 10;
    if(devPage==0 && y>=S(115) && y<S(355)) return std::min(2,(y-S(115))/std::max(1,S(80)));
    if(devPage==3 && y>=S(124) && y<S(604)) return std::min(3,(y-S(124))/std::max(1,S(120)));
    return -1;
}
static void DevicePage(int page) {
    devPage=page;devHover=devDown=-1;
    if(page==3) devSelected=DeviceSelectedTopology();
    HRESULT hr=PaintDevicesTitle(); if(SUCCEEDED(hr)) hr=PaintDevicesBody();
    if(SUCCEEDED(hr)) hr=StartDevicesContent();
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) Wh_Log(L"[devices] page transition failed 0x%08lx",(unsigned long)hr);
}
static HRESULT PaintDevicePressRow(int index) {
    SurfaceDraw d;HRESULT hr=d.Start(s_devicesPressed,c_w,S(80),0,true);
    if(SUCCEEDED(hr)) {
        d.brush->SetColor(Col(DevicesHoverColor(g_color)));
        c_ctx->FillRectangle(D2D1::RectF(0,0,(float)c_w,(float)S(80)),d.brush);
        d.brush->SetColor(Col(RGB(255,255,255)));
        if(b_devices[index])
            c_ctx->DrawBitmap(b_devices[index],D2D1::RectF((float)S(40),(float)S(20),(float)S(80),(float)S(60)),1.f,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        const wchar_t* names[]={L"Play",L"Print",L"Project"};
        c_ctx->DrawText(names[index],(UINT32)wcslen(names[index]),f_row,
            D2D1::RectF((float)S(100),(float)S(20),(float)(c_w-S(30)),(float)S(60)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    return d.Finish(hr);
}
static HRESULT AnimateDeviceScale(float from,float to,double duration) {
    if(!c_device || !t_devicesPressed) return E_FAIL;
    IDCompositionAnimation* a=NULL;HRESULT hr=c_device->CreateAnimation(&a);
    for(int i=0;SUCCEEDED(hr) && i<20;i++) {
        double t0=duration*i/20,t1=duration*(i+1)/20,u0=t0/duration,u1=t1/duration;
        double v0=from+(to-from)*(1-(1-u0)*(1-u0)*(1-u0));
        double v1=from+(to-from)*(1-(1-u1)*(1-u1)*(1-u1));
        hr=a->AddCubic(t0,(float)v0,(float)((v1-v0)/(t1-t0)),0,0);
    }
    if(SUCCEEDED(hr)) hr=a->End(duration,to);
    if(SUCCEEDED(hr)) hr=t_devicesPressed->SetScaleX(a);
    if(SUCCEEDED(hr)) hr=t_devicesPressed->SetScaleY(a);
    ComRelease(a);return hr;
}
static void CancelDevicePress() {
    if(p_wnd) KillTimer(p_wnd,kDevicePressTimer);
    devPressed=devPending=-1;devPressHeld=devReturning=false;devDown=-1;
    if(c_devicesPressed) c_devicesPressed->SetContent(NULL);
    if(p_wnd && GetCapture()==p_wnd) ReleaseCapture();
}
static bool StartDevicePress(int index) {
    if(index<0 || index>2 || !c_devicesPressed || !s_devicesPressed || !t_devicesPressed) return false;
    devPressed=index;devPressHeld=true;devReturning=false;devPending=-1;devPressStart=NowMs();
    HRESULT hr=c_devicesPressed->SetOffsetY((float)S(115+80*index));
    if(SUCCEEDED(hr)) hr=t_devicesPressed->SetCenterX((float)c_w/2.f);
    if(SUCCEEDED(hr)) hr=t_devicesPressed->SetCenterY((float)S(80)/2.f);
    if(SUCCEEDED(hr)) hr=PaintDevicePressRow(index);
    if(SUCCEEDED(hr)) hr=c_devicesPressed->SetContent(s_devicesPressed);
    if(SUCCEEDED(hr)) hr=PaintDevicesBody();
    if(SUCCEEDED(hr)) hr=AnimateDeviceScale(1.f,.976f,.11);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) {
        Wh_Log(L"[devices] press animation start failed 0x%08lx",(unsigned long)hr);
        devPressed=-1;devPressHeld=false;c_devicesPressed->SetContent(NULL);InvalidatePane();return false;
    }
    return true;
}
static void FinishDevicePress() {
    if(p_wnd) KillTimer(p_wnd,kDevicePressTimer);
    int action=devPending;
    devPending=-1;devPressed=-1;devReturning=devPressHeld=false;
    if(c_devicesPressed) c_devicesPressed->SetContent(NULL);
    if(c_device) c_device->Commit();
    InvalidatePane();
    if(action>=0 && action<3 && p_mode==MODE_DEVICES && devPage==0 && p_state==SHOWN)
        DevicePage(action+1);
}
static void EndDevicePress(int action) {
    if(devPressed<0) return;
    devPressHeld=false;devReturning=true;devPending=action;
    double u=std::max(0.0,std::min(1.0,(NowMs()-devPressStart)/110.0));
    float current=(float)(1.0-.024*(1-(1-u)*(1-u)*(1-u)));
    HRESULT hr=AnimateDeviceScale(current,1.f,.14);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr) || !SetTimer(p_wnd,kDevicePressTimer,165,NULL)) FinishDevicePress();
}

static void DeviceApplyTopology(int index) {
    const UINT32 flags[]={SDC_TOPOLOGY_INTERNAL,SDC_TOPOLOGY_CLONE,SDC_TOPOLOGY_EXTEND,SDC_TOPOLOGY_EXTERNAL};
    if(index<0 || index>3) return;
//yes pepole can make mods using ai like me on 2 monts ago but bruh i don't want that bs way anyway
//but comminuty is hate me because of that Ep build
//waht's wrong with me why i'm speaking shit on the code
//just do you work dude
//be chill 
    LONG result=SetDisplayConfig(0,NULL,0,NULL,SDC_APPLY | flags[index]);
    Wh_Log(L"[devices] SetDisplayConfig index=%d result=%ld",index,result);
    if(result!=ERROR_SUCCESS) {
        wchar_t text[180];_snwprintf(text,180,L"Windows could not apply this display mode (error %ld). Check that the second screen is connected.",result);
        text[179]=0;MessageBoxW(p_wnd,text,L"Project",MB_OK|MB_ICONWARNING);
        devSelected=DeviceSelectedTopology();InvalidatePane();return;
    }
    devSelected=DeviceSelectedTopology();
    HidePane();
}
static LRESULT DevicesInput(HWND h,UINT msg,WPARAM wp,LPARAM lp,bool* handled) {
    *handled=true;
    switch(msg) {
      case WM_KEYDOWN:
        if(wp==VK_ESCAPE) {CancelDevicePress();if(devPage)DevicePage(0);else HidePane();return 0;}
        *handled=false;return 0;
      case WM_TIMER:
        if(wp==kDevicePressTimer) {FinishDevicePress();return 0;}
        *handled=false;return 0;
      case WM_MOUSEMOVE: {
        int hit=DeviceHit((int)(short)LOWORD(lp),(int)(short)HIWORD(lp));
        if(hit!=devHover) {devHover=hit;InvalidatePane();}
        TRACKMOUSEEVENT t={sizeof(t),TME_LEAVE,h,0};TrackMouseEvent(&t);return 0;}
      case WM_MOUSELEAVE:devHover=-1;InvalidatePane();return 0;
      case WM_LBUTTONDOWN:
        if(p_state!=SHOWN || devReturning) return 0;
        devDown=DeviceHit((int)(short)LOWORD(lp),(int)(short)HIWORD(lp));
        if(devDown>=0) {
            SetCapture(h);
            if(devPage==0 && devDown<3) StartDevicePress(devDown);
            InvalidatePane();
        }
        return 0;
      case WM_LBUTTONUP: {
        if(devReturning) return 0;
        int hit=DeviceHit((int)(short)LOWORD(lp),(int)(short)HIWORD(lp)),down=devDown;
        devDown=-1;bool animated=devPressed>=0 && devPressHeld;devPressHeld=false;
        if(GetCapture()==h)ReleaseCapture();InvalidatePane();
        if(animated) {EndDevicePress(down>=0 && hit==down ? down : -1);return 0;}
        if(down<0 || hit!=down)return 0;
        if(hit==10) DevicePage(0);
        else if(devPage==0) DevicePage(hit+1);
        else if(devPage==3) DeviceApplyTopology(hit);
        return 0;}
      case WM_CAPTURECHANGED:
        devDown=-1;
        if(devPressHeld && devPressed>=0) {devPressHeld=false;EndDevicePress(-1);}
        InvalidatePane();return 0;
      case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_MOUSEWHEEL:return 0;
      default:*handled=false;return 0;
    }
}

static LRESULT SettingsInput(HWND h,UINT msg,WPARAM wp,LPARAM lp,bool* handled) {
    if(settingsMenu!=SM_NONE) {
        bool used=false;LRESULT r=HandleSettingsMenu(h,msg,wp,lp,&used);
        if(used){*handled=true;return r;}
    }
    *handled=true;
    switch(msg) {
    case WM_KEYDOWN:
        if(wp==VK_ESCAPE) {if(volumeOpen) BeginVolumeClose();else HidePane();return 0;}
        *handled=false;return 0;
    case WM_MOUSEMOVE: {
        int x=(short)LOWORD(lp),y=(short)HIWORD(lp);
        if(volumeOpen && !volumeClosing) {
            if(volumeDragging) SetVolumeFromY(y);
            if(brightnessMode) {
                if(VolumeInside(x,y)) brightnessPointerEntered=true;
                else if(brightnessPointerEntered && !volumeDragging) {BeginVolumeClose();return 0;}
            }
            bool hover=!brightnessMode && VolumeMuteInside(x,y);if(hover!=volumeMuteHover) {volumeMuteHover=hover;InvalidatePane();}
        } else if(!volumeOpen) {
            int row=SettingsRowAt(x,y),tile=SettingsTileAt(x,y);
            if(row!=settingsHover || tile!=tileHover) {settingsHover=row;tileHover=tile;InvalidatePane();}
        }
        TRACKMOUSEEVENT t={sizeof(t),TME_LEAVE,h,0};TrackMouseEvent(&t);return 0;
    }
    case WM_MOUSELEAVE:
        settingsHover=-1;tileHover=-1;volumeMuteHover=false;
        if(brightnessMode && volumeOpen && !volumeClosing && !volumeDragging) BeginVolumeClose();
        InvalidatePane();return 0;
    case WM_LBUTTONDOWN: {
        int x=(short)LOWORD(lp),y=(short)HIWORD(lp);
        if(volumeOpen) {
            if(volumeClosing) return 0;
            if(!brightnessMode && VolumeMuteInside(x,y)) {volumeMuteDown=true;SetCapture(h);InvalidatePane();}
            else if(VolumeInside(x,y) && y>=VolumeY()+S(60)) {volumeDragging=true;SetCapture(h);SetVolumeFromY(y);InvalidatePane();}
            else if(!VolumeInside(x,y)) BeginVolumeClose();
            return 0;
        }
        if(p_state!=SHOWN || p_switchWaiting || settingsPending>=0) return 0;
        int tile=SettingsTileAt(x,y);
        if(tile>=0) {tileDown=tile;tileHover=tile;SetCapture(h);InvalidatePane();return 0;}
        StartSettingsPress(SettingsRowAt(x,y));return 0;
    }
    case WM_LBUTTONUP: {
        int x=(short)LOWORD(lp),y=(short)HIWORD(lp);
        if(volumeOpen && !volumeClosing) {
            if(volumeDragging) {
                SetVolumeFromY(y);volumeDragging=false;
                if(GetCapture()==h)ReleaseCapture();
                if(!brightnessMode || !VolumeInside(x,y)) BeginVolumeClose();
                else {brightnessPointerEntered=true;InvalidatePane();}
            }
            else if(volumeMuteDown) {bool over=VolumeMuteInside(x,y);volumeMuteDown=false;if(GetCapture()==h)ReleaseCapture();if(over){ToggleVolumeMute();BeginVolumeClose();} else InvalidatePane();}
            return 0;
        }
        if(tileDown>=0) {
            int id=tileDown; bool over=SettingsTileAt(x,y)==id;tileDown=-1;
            if(GetCapture()==h) ReleaseCapture();InvalidatePane();
            if(over && id==0) OpenNativeNetworkFlyout();
            else if(over && id==1 && volumeAvailable) OpenVolume();
            else if(over && id==2 && brightnessAvailable) OpenBrightness();
            else if(over && id==3 && notificationsAvailable) {
                if(notificationsActive)NotificationRequest(0);else OpenSettingsMenu(SM_NOTIFICATIONS);
            }
            else if(over && id==4) OpenSettingsMenu(SM_POWER);
            else if(over && id==5 && keyboardChoices.size()>1) OpenSettingsMenu(SM_KEYBOARD);
            return 0;
        }
        if(settingsMouseDown) {
            int i=settingsPressed;bool over=SettingsRowAt(x,y)==i;
            EndSettingsPress(); if(over) settingsPending=i;
            if(!SetTimer(h,kSettingPressTimer,165,NULL)) {int action=settingsPending;settingsPending=-1;ResetSettingsPress();if(action>=0)RunSettingsAction(action);}
            InvalidatePane();
        } return 0;
    }
    case WM_CAPTURECHANGED:
        if(settingsMouseDown) ResetSettingsPress();
        if(tileDown>=0 || volumeDragging || volumeMuteDown) {tileDown=-1;volumeDragging=false;volumeMuteDown=false;InvalidatePane();}
        return 0;
    case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_MOUSEWHEEL: return 0;
    case WM_TIMER:
        if(wp==kVolumePollTimer) {
            bool changed=PollVolume();
            if(settingsMenu==SM_NONE && RefreshKeyboard())changed=true;
            if(changed)InvalidatePane();return 0;
        }
        if(wp==kVolumeCloseTimer) {KillTimer(h,kVolumeCloseTimer);CloseVolumeImmediate();if(c_device)c_device->Commit();InvalidatePane();return 0;}
        if(wp==kSettingPressTimer) {KillTimer(h,kSettingPressTimer);int action=settingsPending;settingsPending=-1;ResetSettingsPress();InvalidatePane();if(action>=0)RunSettingsAction(action);return 0;}
        *handled=false;return 0;
    default: *handled=false;return 0;
    }
}
static LRESULT CALLBACK PaneProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if(msg==kNotifyResult) {
        if(wp==1) {
            notificationsAvailable=(int)lp>=0;notificationsActive=(int)lp>0;
            if(settingsMenu==SM_NOTIFICATIONS && (!notificationsAvailable || notificationsActive))CloseSettingsMenu();
            if(p_mode==MODE_SETTINGS && p_state!=HIDDEN)InvalidatePane();
        } else if(wp==2) {
            const wchar_t* text=lp==2 ? L"Do not disturb is already controlled by Windows or an automatic rule. Change it in Windows notification settings." : L"Windows could not change notification settings. See the Windhawk log.";
            MessageBoxW(h,text,L"Notifications",MB_OK|MB_ICONWARNING);
        }
        return 0;
    }
    if(msg==kBrightResult) {
        if((unsigned)wp==brightSeq && p_mode==MODE_SETTINGS && p_state!=HIDDEN && p_state!=HIDING) {
            int result=(int)lp;
            if(result==-2) {
                Wh_Log(L"[brightness] set failed; keeping the control available while reading the actual level");
                QueueBrightness(false,0);
                return 0;
            }
            brightnessAvailable=result>=0 && result<=100;
            if(!volumeDragging || !brightnessMode || !brightnessAvailable) brightnessLevel=brightnessAvailable ? result : -1;
            if(!brightnessAvailable && brightnessMode && volumeOpen) BeginVolumeClose();
            InvalidatePane();
        }
        return 0;
    }
    if(msg==WM_TIMER) {
        if(wp==kScopeFadeTimer){FinishScopeFade();return 0;}
        if(wp==kContextFadeTimer){FinishContextFade();return 0;}
        if(wp==kSettingsFadeTimer){FinishSettingsFade();return 0;}
        if(wp==kDeviceSwitchPhaseTimer){FinishDevicePanelSwitch();return 0;}
        if(wp==kMenuActionTimer){KillTimer(h,kMenuActionTimer);RunMenuAction();return 0;}
        if(wp==kKeyboardDispatchTimer){KillTimer(h,kKeyboardDispatchTimer);DispatchKeyboardRequest();return 0;}
        if(wp==kKeyboardVerifyTimer){KillTimer(h,kKeyboardVerifyTimer);KeyboardVerify(true);return 0;}
        if(wp==kKeyboardFinalTimer){KillTimer(h,kKeyboardFinalTimer);KeyboardVerify(false);return 0;}
    }
    if(menuPendingAction>=0 && (msg==WM_LBUTTONDOWN || msg==WM_LBUTTONUP || msg==WM_RBUTTONDOWN || msg==WM_RBUTTONUP || msg==WM_KEYDOWN))return 0;
    if(msg==kNativeDismissMessage) {KillTimer(h,kMenuActionTimer);menuPendingAction=-1;DismissForNative(); return 1;}
    if(msg==kDevicesOpenMessage) {
        Wh_Log(L"[devices] opening custom desktop pane, state=%d mode=%d",(int)p_state,(int)p_mode);
        if(!p_deviceSwitchPending && (p_mode!=MODE_DEVICES || p_state==HIDDEN || p_state==HIDING)) {
            devPage=0;devHover=devDown=-1;devSelected=-1;
        }
        if(!RequestPanel(MODE_DEVICES)) Wh_Log(L"[devices] panel request failed");
        return 1;
    }
    if(msg==WM_TIMER && wp==kSwitchTimer) {
        KillTimer(h,kSwitchTimer); p_switchWaiting=false;
        if(p_mode==MODE_SEARCH && (p_state==SHOWN || p_state==SHOWING)) {
            if(p_state==SHOWN) {PlaceEdit(0); RestoreEditAfterFlyout(true);}
        } else if(p_mode==MODE_DEVICES && (p_state==SHOWN || p_state==SHOWING) && c_device) {
            HRESULT hr=e_devicesTitle ? e_devicesTitle->SetOpacity(1.f) : E_FAIL;
            if(SUCCEEDED(hr)) hr=e_devicesBody ? e_devicesBody->SetOpacity(1.f) : E_FAIL;
            if(SUCCEEDED(hr)) hr=c_devicesTitle->SetOffsetX((float)S(TITLE_X));
            if(SUCCEEDED(hr)) hr=c_devicesBody->SetOffsetX(0.f);
            if(SUCCEEDED(hr)) hr=c_device->Commit();
            if(FAILED(hr)) Wh_Log(L"[devices] final visual state failed 0x%08lx",(unsigned long)hr);
        } return 0;
    }
    if((p_deviceSwitchPending || (p_switchWaiting && (p_mode==MODE_SEARCH || p_mode==MODE_DEVICES))) &&
       (msg==WM_LBUTTONDOWN || msg==WM_LBUTTONUP || msg==WM_RBUTTONDOWN || msg==WM_RBUTTONUP)) return 0;
    if(p_mode==MODE_DEVICES) {
        bool handled=false; LRESULT result=DevicesInput(h,msg,wp,lp,&handled);
        if(handled) return result;
    }
    if(p_mode==MODE_SETTINGS) {
        bool handled=false; LRESULT result=SettingsInput(h,msg,wp,lp,&handled);
        if(handled) return result;
    }
    switch (msg) {
    case WM_CREATE:
        p_wnd = h;
        p_edit = CreateWindowExW(WS_EX_LAYERED, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                 0, 0, 10, 10, h, (HMENU)(INT_PTR)ID_EDIT,
                                 ((CREATESTRUCTW*)lp)->hInstance, NULL);
        if (!p_edit) return -1;
        if (!SetLayeredWindowAttributes(p_edit, 0, 255, LWA_ALPHA))
            Wh_Log(L"[search-pane] layered EDIT setup failed: %lu", GetLastError());
        p_editProc = (WNDPROC)SetWindowLongPtrW(p_edit, GWLP_WNDPROC, (LONG_PTR)EditProc);
        return 0;
    case WM_CONTEXTMENU:
        if ((HWND)wp==p_edit && !p_contextOpen && !p_scopeOpen) {
            POINT pt={(int)(short)LOWORD(lp),(int)(short)HIWORD(lp)};
            if (pt.x==-1 && pt.y==-1) { RECT r={}; GetWindowRect(p_edit,&r); pt.x=r.left; pt.y=r.top; }
            ShowEditContextMenu(pt); return 0;
        }
        break;
    case WM_INITMENUPOPUP:
    case WM_DRAWITEM:
    case WM_MEASUREITEM:
    case WM_MENUCHAR:
        if (p_shellMenu3) {
            LRESULT result = 0;
            if (SUCCEEDED(p_shellMenu3->HandleMenuMsg2(msg, wp, lp, &result))) return result;
        } else if (p_shellMenu2 && msg != WM_MENUCHAR) {
            if (SUCCEEDED(p_shellMenu2->HandleMenuMsg(msg, wp, lp))) return 0;
        }
        break;
    case kContextResultsMessage:
        if (p_contextOpen) p_contextResultsPending=true;
        else if (p_edit && (p_state == SHOWING || p_state == SHOWN)) UpdateResults();
        return 0;
    case kIndexReadyMessage:
        AcceptIndexResults();
        if (p_contextOpen) p_contextResultsPending=true;
        else if (p_edit && (p_state == SHOWING || p_state == SHOWN)) UpdateResults();
        return 0;
    case kModernReadyMessage:
        FinishModernSettingsScan();
        if (p_contextOpen) p_contextResultsPending=true;
        else if (p_edit && (p_state==SHOWING || p_state==SHOWN) && GetWindowTextLengthW(p_edit)>0) UpdateResults();
        return 0;
    case kAppsReadyMessage:
        FinishAppScan();
        if (p_contextOpen) p_contextResultsPending=true;
        else if (p_edit && (p_state == SHOWING || p_state == SHOWN) && GetWindowTextLengthW(p_edit) > 0) UpdateResults();
        return 0;
    case WM_KEYDOWN:
    case WM_CHAR:
        if (p_editHiddenForFlyout && p_edit) return SendMessageW(p_edit,msg,wp,lp);
        break;
    case WM_ERASEBKGND: return 1;
    case WM_COMMAND:
        if (LOWORD(wp) == ID_EDIT && HIWORD(wp) == EN_CHANGE) UpdateResults();
        return 0;
    case WM_CTLCOLOREDIT: {
        HDC dc = (HDC)wp;
        bool focused = GetFocus() == p_edit;
        SetTextColor(dc, RGB(0, 0, 0));
        SetBkColor(dc, focused ? RGB(255, 255, 255) : p_rest);
        HBRUSH br = focused ? p_bWhite : p_bRest;
        return (LRESULT)(br ? br : (HBRUSH)GetStockObject(WHITE_BRUSH));
    }
    case WM_ACTIVATE:
        if (LOWORD(wp) == WA_INACTIVE && !p_shellMenuOpen && NowMs() > p_graceUntil && (p_state == SHOWN || p_state == SHOWING)) {
            Wh_Log(L"[settings-keyboard] pane deactivated next=%p fg=%p switching=%d",(HWND)lp,GetForegroundWindow(),(int)keyboardSwitchInProgress);
            HidePane();
        }
        return 0;
    case WM_MOUSEWHEEL:
        if (!p_scopeOpen && !p_contextOpen) WheelScroll(wp);
        return 0;
    case WM_MOUSEMOVE: {
        int x=(int)(short)LOWORD(lp), y=(int)(short)HIWORD(lp);
        if (p_contextOpen) {
            int i=ContextAt(x,y);
            if (i!=p_contextHover) { p_contextHover=i; InvalidatePane(); }
            TRACKMOUSEEVENT t={sizeof(t),TME_LEAVE,h,0}; TrackMouseEvent(&t);
            return 0;
        }
        if (p_scrollArrowDir) {
            int rel=y-S(LIST_Y), view=ScrollViewport(), button=S(16);
            bool inside=x>=S(PANEL_W-18) && x<S(PANEL_W) &&
                (p_scrollArrowDir<0 ? (rel>=0 && rel<button) : (rel>=view-button && rel<view));
            if (inside!=p_scrollArrowInside) { p_scrollArrowInside=inside; InvalidatePane(); }
            return 0;
        }
        if (p_scrollDrag) {
            ScrollGeometry g=GetScrollGeometry();
            if (g.travel>0) ScrollTo(p_dragStartScroll+(int)((long long)(y-p_dragStartY)*ScrollMax()/g.travel));
            return 0;
        }
        bool overBar=!p_scopeOpen && ScrollMax()>0 && x>=S(PANEL_W-18) && x<S(PANEL_W) && y>=S(LIST_Y) && y<p_h;
        if (overBar != p_scrollHover) { p_scrollHover=overBar; InvalidatePane(); }
        if (overBar) {
            if (p_hover!=-1) { p_hover=-1; InvalidatePane(); }
            TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, h, 0}; TrackMouseEvent(&t);
            return 0;
        }
        if (p_scopeOpen) {
            int i = ScopeAt((int)(short)LOWORD(lp), (int)(short)HIWORD(lp));
            if (i != p_scopeHover) { p_scopeHover=i; InvalidatePane(); }
            TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, h, 0}; TrackMouseEvent(&t);
            return 0;
        }
        int i = RowAt((int)(short)HIWORD(lp));
        if (i != p_hover) {
            p_hover = i; PrefetchContextRow(i); InvalidatePane();
            TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
        }
        return 0;
    }
    case WM_MOUSELEAVE: p_hover = -1; p_scopeHover = -1; p_contextHover = -1; if (p_scrollArrowDir) p_scrollArrowInside=false; if (!p_scrollDrag && !p_scrollArrowDir) p_scrollHover=false; InvalidatePane(); return 0;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN: {
        int x=(int)(short)LOWORD(lp), y=(int)(short)HIWORD(lp);
        if (p_contextOpen) { if (msg == WM_LBUTTONDOWN) { p_contextPointerDown=true; p_contextDownIndex=ContextAt(x,y); } return 0; }
        if (msg == WM_LBUTTONDOWN && !p_scopeOpen && ScrollMax()>0 && x>=S(PANEL_W-18) && x<S(PANEL_W) && y>=S(LIST_Y) && y<p_h) {
            if (p_pressed>=0) ResetPress();
            p_scrollHover=true;
            ScrollGeometry g=GetScrollGeometry(); int rel=y-S(LIST_Y);
            int dir=(g.button && rel<g.button) ? -1 : ((g.button && rel>=g.track-g.button) ? 1 : 0);
            if (dir) {
                p_scrollArrowDir=dir; p_scrollArrowInside=true; SetCapture(h);
                ScrollTo(p_scroll+dir*S(ROW_H));
                SetTimer(h,kScrollArrowTimer,350,NULL); InvalidatePane();
            } else if (rel >= g.offset && rel < g.offset+g.thumb) {
                p_scrollDrag=true; p_scrollHover=true; p_dragStartY=y; p_dragStartScroll=p_scroll;
                SetCapture(h); InvalidatePane();
            } else ScrollTo(p_scroll+(rel<g.offset ? -ScrollViewport() : ScrollViewport()));
            return 0;
        }
        if (!p_scopeOpen) {
            int i=RowAt(y);
            if (i >= 0) BeginRowPress(i, msg == WM_LBUTTONDOWN ? 1 : 2);
        }
        return 0;
    }
    case WM_CAPTURECHANGED:
        if (p_scrollArrowDir) { KillTimer(h,kScrollArrowTimer); p_scrollArrowDir=0; p_scrollArrowInside=false; InvalidatePane(); }
        if (p_scrollDrag) { p_scrollDrag=false; InvalidatePane(); }
        if (p_mouseDown) { ResetPress(); InvalidatePane(); }
        return 0;
    case WM_RBUTTONUP: {
        int x = (int)(short)LOWORD(lp), y = (int)(short)HIWORD(lp);
        if (p_contextOpen) { CloseContextMenu(); return 0; }
        if (p_scopeOpen) { CloseScopeMenu(); return 0; }
        if (p_mouseDown && p_pressButton == 2) {
            int i=p_pressed; bool over=(RowAt(y)==i && x>=0 && x<S(PANEL_W));
            EndRowPress();
            if (over) { POINT pt={x,y}; ClientToScreen(h,&pt); ShowRowContextMenu(i,pt); }
        }
        return 0;
    }
    case WM_LBUTTONUP: {
        int x = (int)(short)LOWORD(lp), y = (int)(short)HIWORD(lp);
        if (p_contextOpen) { p_contextPointerDown=false; int selected=ContextAt(x,y); if (selected>=0 && selected==p_contextDownIndex) ExecuteContext(selected); else CloseContextMenu(); return 0; }
        if (p_scrollArrowDir) {
            KillTimer(h,kScrollArrowTimer); p_scrollArrowDir=0; p_scrollArrowInside=false;
            if (GetCapture()==h) ReleaseCapture();
            p_scrollHover=(x>=S(PANEL_W-18) && x<S(PANEL_W) && y>=S(LIST_Y) && y<p_h);
            InvalidatePane(); return 0;
        }
        if (p_scrollDrag) {
            p_scrollDrag=false; if (GetCapture()==h) ReleaseCapture();
            p_scrollHover=(x>=S(PANEL_W-18) && x<S(PANEL_W) && y>=S(LIST_Y) && y<p_h);
            InvalidatePane(); return 0;
        }
        if (p_scopeOpen) {
            int n=ScopeAt(x,y);
            Wh_Log(L"[scope-fix] scope click x=%d y=%d item=%d hidden=%d visible=%d",x,y,n,(int)p_editHiddenForFlyout,(int)IsWindowVisible(p_edit));
            if (n>=0) ChooseScope(n);
            else {
                bool inside=x>=S(SCOPE_X) && x<S(SCOPE_X+SCOPE_W) &&
                            y>=S(SCOPE_Y) && y<S(SCOPE_Y+SCOPE_H);
                if (!inside) CloseScopeMenu();
            }
            return 0;
        }
        if (p_mouseDown && p_pressButton == 1) {
            int i=p_pressed; bool over=(RowAt(y)==i && x>=0 && x<S(PANEL_W));
            EndRowPress();
            if (over) RunRow(i);
            return 0;
        }
        if (x >= S(31) && x < S(314) && y >= S(74) && y < S(115)) { OpenScopeMenu(); return 0; }
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps; BeginPaint(h, &ps); EndPaint(h, &ps); return 0;
    }
    case kRefreshMessage: {
        c_refreshPosted = false;
        HRESULT hr = GfxRefresh();
        if (FAILED(hr)) Wh_Log(L"[search-pane] surface refresh failed: 0x%08lx", (unsigned long)hr);
        return 0;
    }
    case WM_TIMER:
        if (wp == kScrollArrowTimer) {
            if (!p_scrollArrowDir || GetCapture()!=h) { KillTimer(h,kScrollArrowTimer); return 0; }
            if (p_scrollArrowInside) ScrollTo(p_scroll+p_scrollArrowDir*S(ROW_H));
            SetTimer(h,kScrollArrowTimer,55,NULL);
            return 0;
        }
        if (wp == kEditRestoreTimer) {
            KillTimer(h,kEditRestoreTimer);
            if (p_editRestorePending && p_state==SHOWN && !p_scopeOpen && !p_contextOpen && !scopeFading && !contextFading) {
                p_editRestorePending=false; PlaceEdit(0); RestoreEditAfterFlyout(true);
                RedrawWindow(p_edit,NULL,NULL,RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
                InvalidatePane();
            } else p_editRestorePending=false;
            return 0;
        }
        if (wp == kIndexTimer) { KillTimer(h,kIndexTimer); if (g_indexWake) SetEvent(g_indexWake); return 0; }
        if (wp == kPressTimer) { KillTimer(h,kPressTimer); ResetPress(); InvalidatePane(); return 0; }
        if (wp == kMotionTimer) {
            KillTimer(h, kMotionTimer);
            p_animating = false;
            if (p_state == SHOWING) {
                p_state = SHOWN;
                if(p_mode==MODE_SEARCH && !p_switchWaiting) {
                    PlaceEdit(0); RestoreEditAfterFlyout(true);
                    RedrawWindow(p_edit, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
                }
                InvalidatePane();
            } else if (p_state == HIDING) {
                ShowWindow(h, SW_HIDE);
                p_state = HIDDEN;
                ClearRows(); GfxRelease();
            }
            return 0;
        }
        break;
    case WM_CLOSE: DestroyWindow(h); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static DWORD WINAPI UiThread(LPVOID) {
    MSG initialMessage;
    PeekMessageW(&initialMessage, NULL, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_ready);
    HRESULT coResult = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    bool coInitialized = SUCCEEDED(coResult);
    WNDCLASSEXW wc = {sizeof(wc)};
    wc.lpfnWndProc = PaneProc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(32512));
    wc.lpszClassName = kClass;
    RegisterClassExW(&wc);
    HWND h = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOREDIRECTIONBITMAP, kClass, L"Search Pane",
                             WS_POPUP | WS_CLIPCHILDREN, 0, 0, 10, 10,
                             NULL, NULL, wc.hInstance, NULL);
    if (!h) {
        Wh_Log(L"[search-pane] CreateWindow failed (%lu)", GetLastError());
        UnregisterClassW(kClass, wc.hInstance);
        if (coInitialized) CoUninitialize();
        return 0;
    }
    if (g_hotkey) {
        RegisterHotKey(NULL, 1, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'Q');
        RegisterHotKey(NULL, 2, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'I');
        if (!RegisterHotKey(NULL, 3, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'D'))
            Wh_Log(L"[devices] Ctrl+Alt+D registration failed error=%lu",GetLastError());
        else Wh_Log(L"[devices] Ctrl+Alt+D test shortcut registered");
    }
    g_scanNotifyWindow = h;
    if(!BrightStart()) Wh_Log(L"[brightness] worker unavailable");
    if(!NotificationStart()) Wh_Log(L"[notifications] worker unavailable");
    g_contextWake=CreateEventW(NULL,FALSE,FALSE,NULL);
    g_contextQuit=CreateEventW(NULL,TRUE,FALSE,NULL);
    if (g_contextWake && g_contextQuit) g_contextWorker=CreateThread(NULL,0,ContextWorker,NULL,0,NULL);
    if (!g_contextWorker) Wh_Log(L"[search-pane] context shell worker unavailable");
    g_indexWake=CreateEventW(NULL,FALSE,FALSE,NULL);
    g_indexQuit=CreateEventW(NULL,TRUE,FALSE,NULL);
    if (g_indexWake && g_indexQuit) g_indexThread=CreateThread(NULL,0,IndexWorker,NULL,0,NULL);
    if (!g_indexThread) Wh_Log(L"[search-pane] Windows Search worker unavailable");
    RefreshApps();
    g_modernThread=CreateThread(NULL,0,ModernSettingsWorker,NULL,0,NULL);
    if (!g_modernThread) Wh_Log(L"[modern-settings] worker unavailable");
    MSG m; bool quit = false;
    while (!quit) {
        HANDLE events[2]={g_evt,g_settingsEvt};
        DWORD r = MsgWaitForMultipleObjects(2, events, FALSE, INFINITE, QS_ALLINPUT);
        if (r == WAIT_FAILED) break;
        if (r == WAIT_OBJECT_0) RequestPanel(MODE_SEARCH);
        if (r == WAIT_OBJECT_0+1) RequestPanel(MODE_SETTINGS);
        while (PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) { quit = true; break; }
            if (m.message == WM_HOTKEY) {
                if(m.wParam==1) RequestPanel(MODE_SEARCH);
                else if(m.wParam==2) RequestSettingsViaBar();
                else if(m.wParam==3) {
                    Wh_Log(L"[devices] direct test shortcut requested");
                    if(!PostMessageW(h,kDevicesOpenMessage,0,0))
                        Wh_Log(L"[devices] shortcut post failed error=%lu",GetLastError());
                }
                continue;
            }
            TranslateMessage(&m); DispatchMessageW(&m);
        }
    }
    UnregisterHotKey(NULL, 1); UnregisterHotKey(NULL, 2); UnregisterHotKey(NULL, 3);
    NotificationStop();
    BrightStop();
    if (g_contextQuit) SetEvent(g_contextQuit);
    if (g_contextWorker) { WaitForSingleObject(g_contextWorker,INFINITE); CloseHandle(g_contextWorker); g_contextWorker=NULL; }
    if (g_contextWake) { CloseHandle(g_contextWake); g_contextWake=NULL; }
    if (g_contextQuit) { CloseHandle(g_contextQuit); g_contextQuit=NULL; }
    EnterCriticalSection(&g_cs); g_contextJobs.clear(); g_contextCache.clear(); LeaveCriticalSection(&g_cs);
    if (g_indexQuit) SetEvent(g_indexQuit);
    if (g_indexThread) { WaitForSingleObject(g_indexThread,INFINITE); CloseHandle(g_indexThread); g_indexThread=NULL; }
    if (g_indexWake) { CloseHandle(g_indexWake); g_indexWake=NULL; }
    if (g_indexQuit) { CloseHandle(g_indexQuit); g_indexQuit=NULL; }
    // Keep the module loaded until the background scans have left its code.
    if (g_modernThread) { WaitForSingleObject(g_modernThread,INFINITE); CloseHandle(g_modernThread); g_modernThread=NULL; }
    EnterCriticalSection(&g_cs); g_stagedModernSettings.clear(); LeaveCriticalSection(&g_cs);
    g_modernSettings.clear();
    if (g_scanThread) {
        WaitForSingleObject(g_scanThread, INFINITE);
        CloseHandle(g_scanThread); g_scanThread = NULL;
    }
    EnterCriticalSection(&g_cs); g_stagedApps.clear(); LeaveCriticalSection(&g_cs);
    ClearIconCache();
    GfxRelease();
    if (IsWindow(h)) DestroyWindow(h);
    ClearRows();
    FreeBuffer();
    FreeResources();
    UnregisterClassW(kClass, wc.hInstance);
    if (coInitialized) CoUninitialize();
    return 0;
}

static void LoadSettings() {
    g_maxResults = Wh_GetIntSetting(L"maxResults");
    g_filesRow = Wh_GetIntSetting(L"showFilesRow");
    g_hotkey = Wh_GetIntSetting(L"testHotkey");
    int notifTest=Wh_GetIntSetting(L"notificationTestSeconds");
    if(notifTest>0)notifTest=std::max(5,std::min(600,notifTest));else notifTest=0;
    InterlockedExchange(&notificationTestSeconds,notifTest);
    g_scalePct = Wh_GetIntSetting(L"animScalePct");
    if (g_scalePct < 1) g_scalePct = 100;
    g_flashDelay = Wh_GetIntSetting(L"flashDelayMs");
    if (g_flashDelay < 0) g_flashDelay = 0;
    g_followThemeFade = Wh_GetIntSetting(L"followThemeContentFade");
    g_useThemeContent = Wh_GetIntSetting(L"useThemeContentAnimation");
    g_contentPx = Wh_GetIntSetting(L"contentSlidePx");
    g_titleSlidePct = Wh_GetIntSetting(L"titleSlidePct");
    if (g_titleSlidePct < 0) g_titleSlidePct = 0;
    if (g_titleSlidePct > 200) g_titleSlidePct = 200;
    g_contentGroupStagger = Wh_GetIntSetting(L"contentGroupStagger");
    if (g_contentGroupStagger < 0) g_contentGroupStagger = 0;
    if (g_contentGroupStagger > 10) g_contentGroupStagger = 10;
    PCWSTR c = Wh_GetStringSetting(L"panelColor");
    PCWSTR hc = Wh_GetStringSetting(L"resultHighlightColor");
    PCWSTR fc = Wh_GetStringSetting(L"flashColor");
    PCWSTR ft = Wh_GetStringSetting(L"fileTemplate");
    PCWSTR wt = Wh_GetStringSetting(L"webTemplate");
    EnterCriticalSection(&g_cs);
    if (c && *c) {
        unsigned long v = wcstoul(c, NULL, 16);
        g_color = RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
    }
    if (hc && *hc) {
        unsigned long v = wcstoul(hc, NULL, 16);
        g_resultColor = RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
        g_resultColorOn = 1;
    } else g_resultColorOn = 0;
    if (fc && *fc) {
        unsigned long v = wcstoul(fc, NULL, 16);
        g_flash = RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
        g_flashOn = 1;
    } else g_flashOn = 0;
    g_fileTpl = ft ? ft : L"";
    g_webTpl = wt ? wt : L"";
    LeaveCriticalSection(&g_cs);
    Wh_FreeStringSetting(c); Wh_FreeStringSetting(hc); Wh_FreeStringSetting(fc);
    Wh_FreeStringSetting(ft); Wh_FreeStringSetting(wt);
}
void Wh_ModSettingsChanged() { LoadSettings(); }
BOOL Wh_ModInit() {
    InitializeCriticalSection(&g_cs);
    LoadSettings();
    g_evt = CreateEventW(NULL, FALSE, FALSE, kEventName);
    if (!g_evt) { DeleteCriticalSection(&g_cs); return FALSE; }
    g_settingsEvt=CreateEventW(NULL,FALSE,FALSE,L"Win8UnifiedSettingsPane_Toggle");
    if(!g_settingsEvt) {CloseHandle(g_evt); g_evt=NULL; DeleteCriticalSection(&g_cs); return FALSE;}
    g_ready = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!g_ready) {
        CloseHandle(g_settingsEvt); g_settingsEvt=NULL;
        CloseHandle(g_evt); g_evt = NULL;
        DeleteCriticalSection(&g_cs);
        return FALSE;
    }
    g_thread = CreateThread(NULL, 0, UiThread, NULL, 0, &g_tid);
    if (!g_thread) {
        CloseHandle(g_settingsEvt); g_settingsEvt=NULL;
        CloseHandle(g_ready); g_ready = NULL;
        CloseHandle(g_evt); g_evt = NULL;
        DeleteCriticalSection(&g_cs);
        return FALSE;
    }
    HANDLE initHandles[2] = {g_ready, g_thread};
    DWORD readyResult = WaitForMultipleObjects(2, initHandles, FALSE, INFINITE);
    CloseHandle(g_ready); g_ready = NULL;
    if (readyResult != WAIT_OBJECT_0) {
        CloseHandle(g_settingsEvt); g_settingsEvt=NULL;
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread); g_thread = NULL;
        CloseHandle(g_evt); g_evt = NULL;
        DeleteCriticalSection(&g_cs);
        return FALSE;
    }
    Wh_Log(L"[search-pane] ready");
    return TRUE;
}
void Wh_ModUninit() {
    if (g_thread) {
        PostThreadMessageW(g_tid, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = NULL;
    }
    if (g_evt) { CloseHandle(g_evt); g_evt = NULL; }
    if (g_settingsEvt) { CloseHandle(g_settingsEvt); g_settingsEvt=NULL; }
    DeleteCriticalSection(&g_cs);
}

}
namespace Bar {
static const int MENU_W = 130, ITEM_H = 40, ITEM_COUNT = 4;
static const int CLK_W = 475, CLK_H = 140, CLK_RIGHT = 66, CLK_GAP = 8;
static const int ANIM_MS = 160;//fade
static const COLORREF BG = RGB(20, 20, 20);
static const COLORREF HOVER = RGB(64, 64, 64);

enum CharmId { CH_SETTINGS = 0, CH_DEVICES, CH_SHARE, CH_SEARCH, CH_START };
struct Item { const wchar_t* label; const wchar_t* glyph; WORD vk; int id; };
static const Item g_items[ITEM_COUNT] = {
    { L"Settings", L"\xE713", 'I', CH_SETTINGS },
    { L"Devices",  L"\xE772", 'K', CH_DEVICES },
    { L"Share",    L"\xE72D", 'H', CH_SHARE },
    { L"Search",   L"\xE721", 'S', CH_SEARCH },
};

static HWND g_menu = NULL, g_clock = NULL, g_start = NULL;
static volatile bool g_useCustomStart = true;   // setting: startButton
static volatile bool g_debug = false;           // setting: debugLog
static volatile int  g_hostMode = 0;            // setting: hostWindow (0 chain, 1 foreground, 2 desktop)
static volatile int  g_cornerSize = 2;          // setting: cornerSize (1..60)
static volatile int  g_showDelay = 150;         // setting: showDelay (ms)
static volatile int  g_hideDelay = 300;         // setting: hideDelay (ms)
static HWND g_realStart = NULL;                 // the taskbar's own Start button (hidden while ours is shown)
static bool g_realHidden = false;
static HINSTANCE g_inst = NULL;
static const wchar_t* kClassName = L"Win8CharmsMod8102";
static HANDLE g_thread = NULL;
static DWORD g_tid = 0;
static bool g_shown = false;
static float g_cur = 0.0f;           // 0 = hidden, 1 = fully shown
static DWORD g_last = 0, g_hotSince = 0, g_leaveSince = 0;
static int g_hover = -1, g_tickN = 0;
static RECT g_wa = {0};
static int g_scrH = 0;

static HFONT MakeFont(int px, const wchar_t* face) {
    return CreateFontW(-px, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                       CLEARTYPE_QUALITY, 0, face);
}

//some more icons 
struct SpriteIcon { const char* b64; int w, h; HBITMAP bmp; };

static SpriteIcon g_icoSettings = {
    "AAAAAAAAAAAAAAAAAQEBAQEBAQEvLy8vn5+foIiIiIkAAAAABwcHBwQEBAQHBwcHsrKysoGBgYEbGxsbAAAAAAEBAQEAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAMDAwMAAAAARkZGRvr6+vr/////9fX19RISEhIAAAAAAAAAAElJSUn//////////+Pj4+UTExMTAAAAAAEBAQEAAAAAAAAAAAAAAAAB"
    "AQEBAgICAgAAAAAhISEi8fHx8fv7+/v/////pKSkpXFxcXFubm5uysrKyvz8/Pz8/Pz8ycnJyQYGBgYCAgICAQEBAQEBAQEAAAAAAAAAAAAAAA"
    "ACAgICBwcHBwAAAACjo6Ok//////f39/f/////////////////////+Pj4+P////9dXV1dAAAAAAgICAgAAAAAAAAAAAEBAQEAAAAAFBQUFAAA"
    "AAAAAAAAQkJCQufn5+f+/v7+//////v7+/vh4eHh5eXl5f///////////Pz8/MrKyswfHx8fAAAAAAAAAAASEhISAAAAAEtLS0zt7e3tpKSkpG"
    "dnZ2fz8/Pz//////r6+vqHh4eHLS0tLQwMDAwSEhISQEBAQKysrKz//////////9HR0dFmZmZmxsbGxuTk5OQXFxcXxcXFx///////////////"
    "///////09PT0SUlJSQAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAHd3d3j//////////////////////////4SEhITo6Ojo///////////5+fn5//"
    "///25ubm4AAAAAAwMDAwEBAQEwMDAwJSUlJQAAAAAEBAQEAAAAAK2tra7+/v7++Pj4+P//////////sbGxshQUFBRoaGho4uLi4v/////l5eXl"
    "CgoKCgICAgINDQ0OuLi4uP/////6+vr6gICAgQEBAQECAgICOjo6Ov39/f39/f39x8fHx05OTk4LCwsLAAAAAAAAAACnp6en/////7Ozs7MAAA"
    "AAAAAAAGZmZmb/////+vr6+v//////////JSUlJQAAAAAPDw8Q5eXl5f////9cXFxcAAAAAAICAgIHBwcHAAAAAKampqb/////ra2trQEBAQEA"
    "AAAAd3d3d//////19fX1+vr6+v////8wMDAwAAAAAA0NDQ3h4eHh/////1paWloAAAAABwcHBwAAAAAvLy8vzs7Ozv/////U1NTUAwMDAwEBAQ"
    "EkJCQk6urq6v//////////uLi4uQYGBgYCAgICKSkpKfj4+Pj+/v7+oaGhoRwcHBwAAAAAurq6uvz8/Pz/////+fn5+f////9KSkpKAAAAAAAA"
    "AAAiIiIidXV1dWVlZWUKCgoKBAQEBAAAAACIiIiI//////f39/f/////7+/v74qKiorm5ubm/v7+/v///////////f39/d3d3d0aGhoaAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAASEhISPf39/f///////////7+/v7/////pqampmhoaGn/////2dnZ2aioqKj//////////9vb29tNTU1NBgYG"
    "BgAAAAAAAAAAEREREXBwcHD39/f3/////+3t7e2mpqam8PDw8P////8pKSkpCwsLC0hISEgMDAwMAAAAAHt7e3v6+vr6///////////U1NTUrq"
    "6urrW1tbXl5eXl///////////t7e3tQUFBQQAAAAAhISEhRkZGRgAAAAAAAAAAAAAAAAAAAAAFBQUFAAAAAKenp6f+/v7++vr6+v//////////"
    "///////////5+fn5/v7+/mVlZWUAAAAABgYGBgAAAAAAAAAAAQEBAQEBAQEDAwMDAgICAgEBAQEQEBAQ2dnZ2f39/f3+/v7+zc3Nz7KysrKurq"
    "6u4uLi5Pz8/Pz9/f39pKSkpAICAgIDAwMDAgICAgMDAwMAAAAAAAAAAAAAAAADAwMDAAAAAElJSUn///////////n5+fsnJycnAAAAAAAAAABk"
    "ZGRl///////////5+fn5ExMTFAAAAAABAQEBAAAAAAAAAAAAAAAAAAAAAAEBAQEBAQEBDQ0NDWtra2vf39/furq6ugAAAAAFBQUFAwMDAxMTEx"
    "Po6OjowMDAwk9PT08FBQUFAQEBAQAAAAAAAAAAAAAAAA==",
    20, 20, NULL };
static SpriteIcon g_icoDevices = {
    "AAAAAAAAAAAAAAAAAwMDAwAAAAAFBQUFXV1dXcLCwsL6+vr8////////////////1tbW1np6enoWFhYWAAAAAAEBAQEBAQEBAAAAAAAAAAAAAA"
    "AAAAAAAAMDAwMAAAAARkZGRtvb29v/////0NDQ0I6Ojo5qampqaGhoaIKCgoK+vr6+//////X19fVtbW1tAAAAAAAAAAABAQEBAAAAAAAAAAAE"
    "BAQEAAAAAHV1dXX/////xcXFxTg4ODgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAhISEhnZ2dnv////+pqampBwcHBwICAgIBAQEBAwMDAwAAAA"
    "Bqampq/////4mJiYoAAAAAAAAAAAEBAQEEBAQEBAQEBAUFBQUEBAQEAwMDAwAAAAAAAAAAVFRUVP////+pqampAAAAAAMDAwMBAQEBKysrK///"
    "//+UlJSVAAAAAAMDAwMDAwMDAAAAAAAAAAAAAAAAAAAAAAICAgIAAAAAAgICAgUFBQUAAAAAVVVVVf////9nZ2doAAAAAAAAAAC/v7+/39/f4Q"
    "MDAwMDAwMDAgICAgAAAAAAAAAAAAAAAAEBAQEXFxcXAAAAAAICAgIAAAAAAAAAAAYGBgYAAAAAo6OjpPPz8/MSEhISLS0tLf////9bW1tbAAAA"
    "AAQEBAQBAQEBAgICAgMDAwMEBAQEAwMDA7Ozs7NNTU1NAAAAAAQEBAQAAAAAAwMDAwICAgIcHBwc/v7+/nR0dHWFhYWF9fX19QsLCwsDAwMDBA"
    "QEBAAAAAAAAAAAAAAAAAAAAAAAAAAAvr6+vvn5+fk7Ozs7AAAAAAQEBAQAAAAAAwMDAwAAAADCwsLC1dXV1cHBwcPIyMjIAQEBAQAAAAAAAAAA"
    "Dg4ODiwsLC02NjY2ODg4ODY2NjbGxsbG/////+/v7+87Ozs7AAAAAAICAgIEBAQEAQEBAX9/f3/+/v7+3Nzc3KysrKwAAAAAR0dHR6mpqanj4+"
    "Pj+/v7+//////////////////////9/f39/////+/v7+9EREREAQEBAQYGBgYAAAAAZGRkZP/////c3Nzcqqqqqnl5eXn/////////////////"
    "//////////////////////////7+/v77+/v7/////2pqamoAAAAABwcHBwAAAABkZGRk/////7a2trb19fX3///////////Pz8/PnJycnIiIiI"
    "h9fX19d3d3d3d3d3fZ2dnZ/Pz8/P////9ubm5uAAAAAAICAgIEBAQEAQEBAX9/f3/+/v7+f39/gP/////8/Pz8eHh4eQEBAQEAAAAAAAAAAAAA"
    "AAAAAAAAAAAAALW1tbX/////bm5ubgAAAAAEBAQEAAAAAAICAgIAAAAAwsLCwtXV1dUvLy8v/v7+/urq6uoGBgYGAAAAAAQEBAQEBAQEBAQEBA"
    "cHBwcEBAQEycnJyYODg4MAAAAABAQEBAAAAAACAgICAgICAhwcHBz+/v7+dHR0dQAAAAC5ubm5+vr6+hMTExMCAgICAgICAgAAAAAAAAAAAAAA"
    "AAICAgI9PT09AAAAAAICAgIAAAAAAAAAAAYGBgYAAAAAo6Ojo/Pz8/MSEhISAQEBASwsLCz/////lJSUlQAAAAACAgICAwMDAwAAAAAAAAAAAA"
    "AAAAAAAAABAQEBAAAAAAICAgIFBQUFAAAAAFVVVVX/////Z2dnaAAAAAADAwMDAAAAAGxsbGz/////iYmJigAAAAAAAAAAAQEBAQQEBAQEBAQE"
    "BgYGBgQEBAQDAwMDAAAAAAAAAABUVFRU/////6ioqKgAAAAAAwMDAwAAAAAEBAQEAAAAAHR0dHT/////xcXFxTg4ODkAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAiIiIinZ2dnv////+pqampBgYGBgICAgIBAQEBAAAAAAAAAAADAwMDAAAAAEZGRkbb29vb/////9HR0dGOjo6OampqamhoaGiC"
    "goKCvr6+vv/////19fX1bW1tbQAAAAAAAAAAAQEBAQAAAAAAAAAAAAAAAAAAAAADAwMDAAAAAAUFBQVdXV1dwcHBwfv7+/v///////////////"
    "/W1tbWenp6ehYWFhYAAAAAAQEBAQEBAQEAAAAAAAAAAA==",
    20, 20, NULL };
static SpriteIcon g_icoShare = {
    "AAAAAAAAAAAAAAAAAgICAgAAAAAMDAwMX19fX7GxsbHg4ODg+Pj4+PDw8PDLy8vLd3d3dw4ODg4AAAAAAgICAgAAAAAAAAAAAAAAAAAAAAAEBA"
    "QEBAQEBAUFBQUAAAAAVFRUVNXV1df/////////////////////////////////////2NjY2D8/P0AAAAAAAgICAgAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAHZ2dnb///////////7+/v7///////////j4+Pj9/f39////////////////9vb29jExMTEAAAAAAgICAgAAAAAAAAAAYWFhYWBgYG"
    "B2dnZ3//////z8/Pz/////+vr6+pWVlZVCQkJCISEhIS0tLS1zc3Nz6+vr6///////////UVFRUQAAAAAEBAQEAAAAAAAAAAD/////////////"
    "///7+/v7/Pz8/OPj4+M5OTk5AAAAAAAAAAAAAAAAAAAAAAAAAAApKSkpr6+vsIaGhoYEBAQEAQEBAQAAAAAAAAAAAAAAAP////////////////"
    "//////////Q0NDQwAAAAAAAAAAHR0dHWhoaGhpaWlpHh4eHgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA6enp6enp6eno6Ojo6Ojo"
    "6I+Pj48AAAAAAgICAjMzMzPp6enp///////////p6enpNTU1NQQEBAQGBgYGAAAAAAAAAAAAAAAAAAAAAAAAAAALCwsLCwsLCwsLCwsKCgoKAA"
    "AAAAICAgIAAAAAu7u7u//////4+Pj4+Pj4+P////+7u7u7AAAAAAICAgIAAAAAAQEBAQEBAQEBAQEBAQEBAQAAAAAAAAAAAAAAAAAAAAACAgIC"
    "AAAAAAAAAADf39/f/Pz8/P39/f39/f39/Pz8/N/f398AAAAAAAAAAAICAgIAAAAAAAAAAAAAAAAAAAAAAQEBAQEBAQEBAQEBAQEBAQAAAAACAg"
    "ICAAAAALu7u7v/////+Pj4+Pj4+Pj/////u7u7uwAAAAADAwMDAAAAAAoKCgoLCwsLCwsLCwsLCwsAAAAAAAAAAAAAAAAAAAAAAAAAAAYGBgYD"
    "AwMDNTU1Nenp6en//////////+np6ekzMzMzAgICAgAAAACGhoaG5ubm5ufn5+fp6enp6enp6QAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAHh4eHmlpaWloaGhoHR0dHQAAAAAAAAAAPDw8PP//////////////////////////AAAAAAAAAAAAAAAAAQEBAQQEBASFhYWFsLCwsCsr"
    "KysAAAAAAAAAAAAAAAAAAAAAAAAAADQ0NDXh4eHh/Pz8/Pv7+/v///////////////8AAAAAAAAAAAQEBAQAAAAATk5OTv//////////7u7u7n"
    "h4eHgwMDAwISEhIUBAQEGTk5OU+Pj4+P/////8/Pz8/////3l5eXlgYGBgYWFhYQAAAAAAAAAAAgICAgAAAAAsLCws8/Pz8///////////////"
    "//7+/v74+Pj4///////////+/v7+//////////+AgICBAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQEBAQAAAAA6Ojo609PT1f////////////"
    "/////////////////////////Z2dnZWVlZWgAAAAAFBQUFBAQEBAQEBAQAAAAAAAAAAAAAAAAAAAAAAgICAgAAAAAMDAwMdHR0dMnJycnw8PDw"
    "+Pj4+OHh4eGzs7OzYGBgYQ0NDQ0AAAAAAgICAgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",
    20, 18, NULL };
static SpriteIcon g_icoSearch = {
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIDAwMFAAAAAAAAAAAAAAACBAQEBAAAAAAAAAAAAAAAAAMDAwMAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAABAQEBAQEBBAAAAAA5OTlElJSUn9DQ0NXg4ODgysrK0YmJiZUwMDA4AAAAAAEBAQEAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAQEBAQICAgICAgIGkZGRnv////////////////Ly8vj///////////////99fX2LAAAAAAMDAwMAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAACAgICAAAAAJiYmKb/////5ubm7WdnZ3IfHx8oDQ0NFiMjIyxzc3N+8vLy+P////98fHyJAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAwMDAwAAAABKSkpW/////9/f3+UnJycvAAAAAAAAAAAAAAAAAAAAAAAAAAA5OTlE7Ozs8fz8/P82NjZCAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAACAgICAAAAAbu7u8P/////TU1NWgAAAAAHBwcHAQEBAgEBAQECAgICBwcHBwAAAABpaWl2/////6amprMAAAAAAAAAAAAAAAAAAAAAAQEB"
    "AgAAAAAREREX8vLy+OPj4+oEBAQJAgICAgEBAQEAAAAAAAAAAAAAAAACAgICAgICAhERERvx8fH26+vr8wAAAAAAAAAAAAAAAAAAAAACAgICAA"
    "AAACUlJSf/////v7+/ygAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEBAQEAAAAAAAAACdfX1+H/////AAAAAAAAAAAAAAAAAAAAAAICAgIAAAAA"
    "HBwcIPv7+/7Pz8/ZAAAAAgEBAQEAAAAAAAAAAAAAAAAAAAAAAQEBAQEBAQEGBgYP5eXl7Pn5+f0AAAAAAAAAAAAAAAAAAAAAAAAAAQAAAAACAg"
    "IH1tbW3/v7+/0gICArAAAAAAQEBAUAAAAAAAAAAAAAAAAFBQUFAAAAADk5OUT+/v7/x8fH0wAAAAAAAAAAAAAAAAAAAAAAAAAAAwMDAwICAgJ4"
    "eHiE/////6qqqrUAAAAAAAAAAAMDAwMDAwMDAwMDAwAAAAAFBQUKwMDAyv////9mZmZzAAAAAAAAAAAAAAAAAAAAAAAAAAAEBAQEAAAAABAQEB"
    "rs7Ozz/////5ycnKkWFhYeAAAAAAAAAAAAAAAAHx8fJ7Gxsbz/////wsLCzQYGBgsAAAAAAAAAAAAAAAAAAAAAAwMDAwAAAABGRkZRurq6v///"
    "/////////////+/v7/Snp6eyj4+Pmq2trbf19fX6/////9DQ0NkbGxsjAAAAAAAAAAAAAAAAAAAAAAQEBAQAAAAAXl5ea///////////7+/v8k"
    "hISFOOjo6Z8PDw9////////////////+jo6O+Li4uWDg4OFQAAAAACAgICAAAAAAAAAAAEBAQEAAAAAFxcXGn/////9/f39/////+Pj4+ZAAAA"
    "AAAAAAASEhIcQEBAR05OTk88PDxFDQ0NFgAAAAAAAAAAAgICAgAAAAAAAAAABAQEBAAAAABaWlpn//////j4+Pj/////tra2wgsLCxEFBQUFBA"
    "QEBAAAAAAAAAAAAAAAAAAAAAAAAAAAAwMDAwEBAQEAAAAAAAAAAAAAAAAAAAAAVlZWY//////4+Pj4/////7i4uMQHBwcOAAAAAAEBAQEAAAAA"
    "AQEBAgMDAwMEBAQEAwMDAwEBAQEAAAAAAAAAAAAAAAAAAAAAAAAAAE9PT1v8/Pz/+fn5+f////+8vLzGBwcHDwAAAAACAgIDAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAy8vL0f//////////uLi4xAkJCQ8AAAAAAgICAwAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABzc3OA+Pj4/bi4uMQLCwsSAAAAAAICAgMAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA==",
    20, 20, NULL };
static SpriteIcon g_icoStart = {
    "AAAAAAAAAAAAAAAAAAAAAAAAAQEAAAAAAAADAwYEJigMCVBXEQ1wehMPf4oSDnV/DAlPVgQDGBoAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQEAAAAACQc7QBgSoK4eGM7gIRrk+CMc7/8kHe//JB3v/yEa5Pkd"
    "FsLSEAxrdQMCExUAAAEBAAEBAgABAQEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEBAQAAAAAAAAAAAAAAAAAAAAAAAAAAAQEEBBkUpb"
    "UmHv//JB3v/yMc7f8jHOr+Ixzq/iMc6v4jHO3/JB3x/yQd9/8RDXJ7AAAAAAAAAAAAAAAAAQIBAgECAQIAAQECAAEBAgECAQIBAgEDAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAICAAAAAAUEISQfGNHlJBzu/SMc6fwjHOr+Ixzs/yMc7P8jHOz/Ixzq/iMc6fwkHvD/CwRUWAsoFCoeX0Z+BhQOGQ"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAHFxAeAAAAAAAAAAAAAAAAAAACAgAAAAAMCVNaIxzs/iMc6/4jHOv/Ixzs/yMc7P8jHOz/Ixzs"
    "/yMc6v4kHPD/IBrX6QIAGBgdXz51Qc6V/zKhdNMdXUN6DzEiPwkcFCUJHRUlDy8iPBhMNmIpg16qLZRrwQAAAAAAAAAAAAAAAAAAAQEAAAAAFR"
    "CKliQd9f8jHOn9Ixzs/yMc7P8jHOz/Ixzs/yMc7P8jHOn8JR72/xkTpbMBBAMFLYxktkHKkf4/yY//QMuR/zu/h/g4r37lOLF+5ju+iPc/yI//"
    "QtKX/yd9WaQAAAAAAAAAAAAAAQEAAAAAAgISFBwXv84kHfP/Ixzp/SMc7P8jHOz/Ixzs/yMc7P8jHOz/Ixzp/SUe9v8PB2txCBwMHDizgOo/yI"
    "//PcOK/D7DjP0+xo7/P8mQ/z/JkP8+xo7/PsOM/TzCi/sVQi9WAAAAAAAAAAAAAAICAAAAAAkHPEEhG+H0Ixzr/SMc6PwjHOn8Ixzp/CMc6f0j"
    "HOr+Ixzq/iMc7v8iHOX5BQAvLxZILFU/yJH/PsOL/j7Fjf8+xY3/PsOM/j7Di/4+w4v+PsKM/T/JkP82q3zgCBgRHwAAAAAAAAAAAAABAQAAAA"
    "AQDW12JB3z/yQd8P8mHvX/Jh73/yYe9/8lHfX/JB3w/yMc6PwkHfH+HRbB0gEACAgleVSaQc2U/z3CjP0+xY3/PsWN/z7Fjf8+xY3/PsWN/z3D"
    "jP1BzZP/KodfrwABAQIAAAAAAAABAQAAAAACAQgJGxawwSUd7f8dFcHRFBCdqBEOj5cSDpCYGBOisSAZ0OUlHvD/Jh/9/xQOh5MDCgIKM6N11k"
    "DKkf8+w4z9PsWN/z7Fjf8+xY3/PsWN/z7Fjf8+w4v+P8qR/xtWPXAAAAAAAAAAAAAAAQEAAAAAAgIXGAcGbW0AADw8AwIRExEMABEODgAOCgoA"
    "CgAAAQEAABgYDgtwdSAc0eQJAkdJDS8XMju+ivg+xo3/PsOM/j7Fjf8+xY3/PsWN/z7Fjf8+w4v+PsWN/jq5hfINKx83AAAAAAAAAAAAAAAAAA"
    "AAAAcFAQk4KAA4eFcAeKt9ALTCjgDRyZEC2MONAtSleQCxYEUAYQcHAAcAASEhAQAKCiBoSIVC0Zb/PMKL+z3CjP0+w4z9PsOL/j7DjP09woz9"
    "PMKL+0DLkv8wnnDOBAsIDwAAAAAAAAAAAQEAAQAAAAF+XACH7awB+ve0Av/4tQH/9bIA//WyAP/1sgD/+LQB//SyAv/CjgLRPS0APgAAAAAWQS"
    "1UN7B/40DNk/9BzZP/QMqQ/z/IkP9AypH/Qc6U/0HOlf8/yJD+IGVIggAAAAAAAQEBAAAAAAAAAAARDAATx5AA1vazAP/pqQD766sA/OusAP3r"
    "rAD966wA/eurAPzqqwD8/LgB/2tNAnMABwsLBw0UFAUQBRQdWz91LpRpwDasfOA5s4LpNah53C6RZrwgZUOCEDIgQAMIBwsAAAAAAAAAAQAAAA"
    "AAAAAAPCwAQeWnAPburAD+7KsA/u6tAP/urQD/7q0A/+6tAP/sqwD+8K4A/+GlA/QnGgAnED1ZWTiX1NkXP11dAwgNDQECAAIEDwYTBhUKGgUR"
    "ChUFDhEUDSM1NRc/XFwECxAQAAAAAAABAQEAAAAAAAAAAHRUAH32swD/66wA/e6tAP/urQD/7q0A/+6tAP/urQD/66wA/fazAP+8iQHLBgQABi"
    "dtnaBGvP//QLH8/zWT0dgpb5+iIFiAgSBZgoIobJ6fMorEyUCv9/otfLG1AQQGBgAAAAAAAQEBAAAAAAQDAASqewC497MA/+usAP3urQD/7q0A"
    "/+6tAP/urQD/7q0A/+urAP34tQH/g10AigAKDw85ltffQLP9/T+t+P1Cs///Q7f//0K2//9Dtv//Q7j//0K0//9CtP//HExtbwAAAAAAAQEBAA"
    "AAAAAAAAAnHAAp15wA6PGwAP/rqwD97KsA/uyrAP7srAD+7q0A/+ysAP7urQD/7K0C/kYvAEYIKj4+Qq/4/kCv/P9Arfn+P674/T+t+P0/rvj9"
    "P674/T+s9/s/sPv9O6Lo7g4mNjcAAAAAAAECAgAAAAAAAAAAXEMAY+2tAPzrrAD9764A//GvAP/xrwD/764A/+usAP3qqwD88rAA/8+YAuIUDg"
    "AUHFd/f0S4//8/rfj9QK/7/0Cv+/9Ar/v/QK/7/0Cv+/8/rvj9QrX//zGGwMUECQ0NAAAAAAABAQEAAAAAAAAAAKR3ALH/ugD/8rEA/+anAPfc"
    "nwDs3KEA7emqAPz3tAD/8a8A//WzAf2ccQCnAQQGBjGGvsNDtv//P634/UCv+/9Ar/v/QK/7/0Cv+/9Ar/v/P634/UO2//8kYYuOAAAAAAABAQ"
    "EAAAAAAAAAAAAAAADAjADPnnMAql5FAGU4KQA8LCAALywgADA/LgBEelgAg8yUANv5tgL/YUMAYwEWICA+pOnyQbH+/0Ct+f5Ar/v/QK/7/0Cv"
    "+/9Ar/v/QK/6/0Cw/P8+r/j8FDdOTwAAAAABAQICAAAAAAAAAAAAAAAAHxcAIQAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgFwAid1cCgS"
    "IXACIURWRkQ7P9/z+t+PxArvn+QK/7/0Cv+/9Ar/v/QK75/j6t9/xAsv39N5fY3QcTHBwAAAAAAAECAgAAAAAAAAAAAAAAAAAAAAAAAAAAAgIA"
    "AgICAAICAQACAgEAAgICAAICAQACAAAAAAAAAAAAAAAAI2CJjES5//9Bsv//QK/8/0Ct+f5Arfn+QK35/kCw/P9Bsf7/Rb3//yp0p6oAAQEBAA"
    "EBAQAAAAAAAAAAAAAAAAAAAAABAQABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEBAAEBAQECAAAAAQcTGxsgWYCCNpXV2T6t9vxBsv//"
    "QbL//0Gy/v8+q/P6OJrd4St3q64PKTo7AAAAAAABAQEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAkXISIYQV1fIVqChCNfiYwgV31/Fj5YWgodKioBAgMDAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA==",
    28, 25, NULL };

static SpriteIcon* g_menuIcons[ITEM_COUNT] = { &g_icoSettings, &g_icoDevices, &g_icoShare, &g_icoSearch };

static HBITMAP MakeBitmap(const char* b64, int w, int h) {
    DWORD n = 0;
    CryptStringToBinaryA(b64, 0, CRYPT_STRING_BASE64, NULL, &n, NULL, NULL);
    BYTE* buf = (BYTE*)LocalAlloc(LPTR, n);
    if (!buf) return NULL;
    CryptStringToBinaryA(b64, 0, CRYPT_STRING_BASE64, buf, &n, NULL, NULL);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = NULL;
    HBITMAP bmp = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (bmp && bits && n >= (DWORD)(w * h * 4)) memcpy(bits, buf, w * h * 4);
    LocalFree(buf);
    return bmp;
}

static void LoadIcons() {
    SpriteIcon* all[] = { &g_icoSettings, &g_icoDevices, &g_icoShare, &g_icoSearch, &g_icoStart };
    for (SpriteIcon* ic : all) ic->bmp = MakeBitmap(ic->b64, ic->w, ic->h);
}

static void FreeIcons() {
    SpriteIcon* all[] = { &g_icoSettings, &g_icoDevices, &g_icoShare, &g_icoSearch, &g_icoStart };
    for (SpriteIcon* ic : all) { if (ic->bmp) DeleteObject(ic->bmp); ic->bmp = NULL; }
}

static void DrawIcon32(HDC dst, const SpriteIcon& ic, int x, int y) {
    if (!ic.bmp) return;
    HDC s = CreateCompatibleDC(dst);
    HGDIOBJ o = SelectObject(s, ic.bmp);
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    AlphaBlend(dst, x, y, ic.w, ic.h, s, 0, 0, ic.w, ic.h, bf);
    SelectObject(s, o);
    DeleteDC(s);
}

static void PaintWnd(HWND h, bool menu) {
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(h, &ps);
    RECT rc; GetClientRect(h, &rc);
    HDC m = CreateCompatibleDC(dc);
    HBITMAP bm = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
    HGDIOBJ ob = SelectObject(m, bm);

    HBRUSH br = CreateSolidBrush(BG);
    FillRect(m, &rc, br);
    DeleteObject(br);
    SetBkMode(m, TRANSPARENT);
    SetTextColor(m, RGB(255, 255, 255));

    if (h == g_start) {
        if (g_hover == ITEM_COUNT) {
            HBRUSH hb = CreateSolidBrush(HOVER);
            FillRect(m, &rc, hb);
            DeleteObject(hb);
        }
        DrawIcon32(m, g_icoStart, 13, (rc.bottom - g_icoStart.h + 1) / 2);

        HFONT fText = MakeFont(15, L"Segoe UI");
        SelectObject(m, fText);
        RECT lr = { 52, 0, MENU_W, rc.bottom };
        DrawTextW(m, L"Start", -1, &lr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(fText);
    } else if (menu) {
        HFONT fIcon = MakeFont(18, L"Segoe MDL2 Assets");
        HFONT fText = MakeFont(15, L"Segoe UI");
        for (int i = 0; i < ITEM_COUNT; i++) {
            RECT r = { 0, i * ITEM_H, MENU_W, (i + 1) * ITEM_H };
            if (i == g_hover) {
                HBRUSH hb = CreateSolidBrush(HOVER);
                FillRect(m, &r, hb);
                DeleteObject(hb);
            }
            const SpriteIcon& ic = *g_menuIcons[i];
            DrawIcon32(m, ic, 17 + (20 - ic.w) / 2, r.top + (ITEM_H - ic.h) / 2);
            RECT lr = { 52, r.top, MENU_W, r.bottom };
            SelectObject(m, fText);
            DrawTextW(m, g_items[i].label, -1, &lr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        }
        DeleteObject(fIcon);
        DeleteObject(fText);
    } else {
        SYSTEMTIME st; GetLocalTime(&st);
        int h12 = st.wHour % 12; if (h12 == 0) h12 = 12;
        wchar_t tbuf[16], d1[64], d2[64];
        wsprintfW(tbuf, L"%d:%02d", h12, st.wMinute);
        GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"dddd", d1, 64);
        GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"MMMM dd", d2, 64);

        HFONT fBig = MakeFont(96, L"Segoe UI Light");
        HFONT fDate = MakeFont(34, L"Segoe UI Light");
        HFONT fIcon = MakeFont(18, L"Segoe MDL2 Assets");

        SelectObject(m, fIcon);
        RECT nr = { 28, 28, 60, 60 };
        DrawTextW(m, L"\xE839", -1, &nr, DT_LEFT | DT_TOP | DT_SINGLELINE);

        SelectObject(m, fBig);
        RECT tr = { 70, 0, 270, CLK_H };
        DrawTextW(m, tbuf, -1, &tr, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

        SelectObject(m, fDate);
        RECT r1 = { 275, 30, CLK_W, 72 };
        RECT r2 = { 275, 72, CLK_W, 114 };
        DrawTextW(m, d1, -1, &r1, DT_LEFT | DT_SINGLELINE);
        DrawTextW(m, d2, -1, &r2, DT_LEFT | DT_SINGLELINE);

        DeleteObject(fBig);
        DeleteObject(fDate);
        DeleteObject(fIcon);
    }

    BitBlt(dc, 0, 0, rc.right, rc.bottom, m, 0, 0, SRCCOPY);
    SelectObject(m, ob);
    DeleteObject(bm);
    DeleteDC(m);
    EndPaint(h, &ps);
}

static bool g_placed = false;
static int  g_lastAlpha = -1;
static int  g_raiseCount = 0;
static DWORD g_raiseSince = 0;
static bool g_gaveUp = false;
static bool g_settledDumped = false;

static void SetAlphaAll(BYTE alpha) {
    SetLayeredWindowAttributes(g_menu,  0, alpha, LWA_ALPHA);
    SetLayeredWindowAttributes(g_clock, 0, alpha, LWA_ALPHA);
    if (g_start) SetLayeredWindowAttributes(g_start, 0, alpha, LWA_ALPHA);
}

typedef HWND (WINAPI *CreateWindowInBand_t)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int,
                                            HWND, HMENU, HINSTANCE, LPVOID, DWORD);
static CreateWindowInBand_t g_createInBand = NULL;
static int g_band = -1;
static const DWORD kBandUIAccess = 2;
static const DWORD kBandSystemTools = 16;

static HWND CreateOverlay(int w, int h) {
    const DWORD ex = WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED;
    HWND hw = NULL;
    if (g_createInBand && g_band != 0) {
        const DWORD bands[2] = { kBandUIAccess, kBandSystemTools };
        for (DWORD b : bands) {
            if (g_band > 0 && (DWORD)g_band != b) continue;
            hw = g_createInBand(ex, kClassName, L"", WS_POPUP, 0, 0, w, h, NULL, NULL, g_inst, NULL, b);
            if (hw) {
                if (g_band != (int)b) Wh_Log(L"Overlay windows created in z-band %u (above taskbar, Start menu, fullscreen apps)", (unsigned)b);
                g_band = (int)b;
                break;
            }
            Wh_Log(L"CreateWindowInBand(%u) failed, error %u", (unsigned)b, (unsigned)GetLastError());
        }
        if (!hw && g_band < 0) {
            g_band = 0;
            Wh_Log(L"No higher z-band available, using ordinary topmost windows");
        }
    }
    if (!hw) hw = CreateWindowExW(ex, kClassName, L"", WS_POPUP, 0, 0, w, h, NULL, NULL, g_inst, NULL);
    return hw;
}

static void HideRealStart() {
    if (g_realHidden) return;
    HWND tray = FindWindowW(L"Shell_TrayWnd", NULL);
    if (!tray) return;
    HWND real = FindWindowExW(tray, NULL, L"Start", NULL);
    if (!real || !IsWindowVisible(real)) return;
    g_realStart = real;
    g_realHidden = true;
    ShowWindowAsync(real, SW_HIDE);
}

static void RestoreRealStart() {
    if (!g_realHidden) return;
    g_realHidden = false;
    if (g_realStart && IsWindow(g_realStart)) ShowWindowAsync(g_realStart, SW_SHOWNA);
    g_realStart = NULL;
}

static void DumpWnd(HWND w, int depth) {
    wchar_t cls[96] = L"";
    GetClassNameW(w, cls, 96);
    RECT r = {0};
    GetWindowRect(w, &r);
    Wh_Log(L"[dump] depth=%d hwnd=%p class=%s visible=%d rect=%d,%d,%d,%d style=%08X ex=%08X",
           depth, w, cls, (int)IsWindowVisible(w), (int)r.left, (int)r.top, (int)r.right, (int)r.bottom,
           (unsigned)GetWindowLongW(w, GWL_STYLE), (unsigned)GetWindowLongW(w, GWL_EXSTYLE));
    if (depth < 4)
        for (HWND c = GetWindow(w, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT)) DumpWnd(c, depth + 1);
}

struct EnumCtx { RECT r; int idx; };

static BOOL CALLBACK EnumTop(HWND w, LPARAM lp) {
    EnumCtx* c = (EnumCtx*)lp;
    c->idx++;
    if (!IsWindowVisible(w)) return TRUE;
    RECT wr, x;
    GetWindowRect(w, &wr);
    if (!IntersectRect(&x, &wr, &c->r)) return TRUE;
    wchar_t cls[96] = L"";
    GetClassNameW(w, cls, 96);
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    Wh_Log(L"[dump] z=%d hwnd=%p class=%s pid=%u ex=%08X rect=%d,%d,%d,%d%s", c->idx, w, cls, (unsigned)pid,
           (unsigned)GetWindowLongW(w, GWL_EXSTYLE), (int)wr.left, (int)wr.top, (int)wr.right, (int)wr.bottom,
           (w == g_start) ? L"  <== OUR START OVERLAY" : L"");
    return TRUE;
}

static void DebugDump(const wchar_t* tag, bool full) {
    if (!g_debug) return;
    HWND tray = FindWindowW(L"Shell_TrayWnd", NULL);
    DWORD pid = 0;
    if (tray) GetWindowThreadProcessId(tray, &pid);
    Wh_Log(L"[dump] ---- %s ---- tray=%p trayPid=%u myPid=%u start=%p alpha=%d realStartHidden=%d",
           tag, tray, (unsigned)pid, (unsigned)GetCurrentProcessId(), g_start, g_lastAlpha, (int)g_realHidden);
    if (full && tray) DumpWnd(tray, 0);
    POINT pt = { g_wa.left + MENU_W / 2, g_wa.bottom + 20 };
    HWND top = WindowFromPoint(pt);
    wchar_t cls[96] = L"(none)";
    if (top) GetClassNameW(top, cls, 96);
    Wh_Log(L"[dump] window at start button (%d,%d): %p class=%s (ours=%d)", (int)pt.x, (int)pt.y, top, cls, (int)(top == g_start));
    EnumCtx c;
    SetRect(&c.r, g_wa.left, g_wa.bottom, g_wa.left + MENU_W, g_scrH);
    c.idx = 0;
    Wh_Log(L"[dump] top-level windows covering the Start button, from the top of the z-order:");
    EnumWindows(EnumTop, (LPARAM)&c);
}

static bool EnsureStart() {
    if (g_start) return true;
    g_start = CreateOverlay(MENU_W, 40);
    if (!g_start) Wh_Log(L"Could not create the Start overlay window, error %u", (unsigned)GetLastError());
    return g_start != NULL;
}

static void PlaceStart() {
    if (!EnsureStart()) { g_gaveUp = true; return; }
    int tbH = g_scrH - g_wa.bottom;
    if (tbH < 20) tbH = 40;
    SetLayeredWindowAttributes(g_start, 0, (BYTE)(g_lastAlpha < 0 ? 0 : g_lastAlpha), LWA_ALPHA);
    SetWindowPos(g_start, HWND_TOPMOST, g_wa.left, g_wa.bottom, MENU_W, tbH,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    HideRealStart();
    DebugDump(L"after PlaceStart (alpha is still 0 here, so hit-testing skips our window)", true);
}

static void Place() {
    SetAlphaAll(0);
    g_lastAlpha = 0;
    g_raiseCount = 0;
    g_raiseSince = 0;
    g_gaveUp = false;
    g_settledDumped = false;

    int menuTop = g_wa.bottom - ITEM_COUNT * ITEM_H;
    SetWindowPos(g_menu, HWND_TOPMOST, g_wa.left, menuTop, MENU_W, ITEM_COUNT * ITEM_H,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);

    int cx = g_wa.right - CLK_RIGHT - CLK_W;
    int cy = g_wa.bottom - CLK_GAP - CLK_H;
    SetWindowPos(g_clock, HWND_TOPMOST, cx, cy, CLK_W, CLK_H,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);

    if (g_useCustomStart) PlaceStart();
    g_placed = true;
}

static void KeepStartOnTop() {
    if (g_gaveUp || !g_start) return;
    if (g_lastAlpha < 24) return;
    RECT r;
    GetWindowRect(g_start, &r);
    POINT pt = { (r.left + r.right) / 2, (r.top + r.bottom) / 2 };
    if (WindowFromPoint(pt) == g_start) return;

    DWORD now = GetTickCount();
    if (now - g_raiseSince > 1000) { g_raiseSince = now; g_raiseCount = 0; }
    if (++g_raiseCount > 5) {
        g_gaveUp = true;
        Wh_Log(L"Start overlay keeps getting covered, using the real Start button this time");
        DebugDump(L"gave up", false);
        ShowWindow(g_start, SW_HIDE);
        RestoreRealStart();
        return;
    }
    SetWindowPos(g_start, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

static void Apply() {
    if (!g_placed) Place();

    float s = g_cur * g_cur * (3.0f - 2.0f * g_cur);
    int alpha = (int)(255.0f * s + 0.5f);
    if (alpha != g_lastAlpha) {
        SetAlphaAll((BYTE)alpha);
        g_lastAlpha = alpha;
    }

    if (g_debug && !g_settledDumped && g_cur >= 1.0f) {
        g_settledDumped = true;
        DebugDump(L"fully shown", false);
    }
    if (!g_shown || !g_useCustomStart) RestoreRealStart();

    if (g_useCustomStart) {
        if (g_shown && !g_gaveUp && !IsWindowVisible(g_start)) PlaceStart();
        if (!g_gaveUp) KeepStartOnTop();
    } else if (IsWindowVisible(g_start)) {
        ShowWindow(g_start, SW_HIDE);
    }
}

static void SendWinTap() {
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD; in[0].ki.wVk = VK_LWIN;
    in[1].type = INPUT_KEYBOARD; in[1].ki.wVk = VK_LWIN; in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

static void SendWinKey(WORD vk) {
    INPUT in[4] = {};
    in[0].type = INPUT_KEYBOARD; in[0].ki.wVk = VK_LWIN;
    in[1].type = INPUT_KEYBOARD; in[1].ki.wVk = vk;
    in[2].type = INPUT_KEYBOARD; in[2].ki.wVk = vk;      in[2].ki.dwFlags = KEYEVENTF_KEYUP;
    in[3].type = INPUT_KEYBOARD; in[3].ki.wVk = VK_LWIN; in[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(4, in, sizeof(INPUT));
}
//this is fallback that opens original charms insted of remaked ones
#define MKGUID(n,a,b,c,d0,d1,d2,d3,d4,d5,d6,d7) static const GUID n = {a,b,c,{d0,d1,d2,d3,d4,d5,d6,d7}}
MKGUID(G_ImmersiveShell,   0xC2F03A33,0x21F5,0x47FA,0xB4,0xBB,0x15,0x63,0x62,0xA2,0xF2,0x39); //CLSID
MKGUID(G_ServiceProvider,  0x6D5140C1,0x7436,0x11CE,0x80,0x34,0x00,0xAA,0x00,0x60,0x09,0xFA); //IServiceProvider
MKGUID(G_MonitorSvc,       0x47094E3A,0x0CF2,0x430F,0x80,0x6F,0xCF,0x9E,0x4F,0x0F,0x12,0xDD); //monitor service
MKGUID(G_MonitorSvcIid,    0x4D4C1E64,0xE410,0x4FAA,0xBA,0xFA,0x59,0xCA,0x06,0x9B,0xFE,0xC2);
MKGUID(G_HostSvc,          0xBF63999F,0x7411,0x40DA,0x86,0x1C,0xDF,0x72,0xC0,0xFF,0xEE,0x84); //svc id
MKGUID(G_HostInner,        0xC6636EC2,0xEBA1,0x4E6D,0xA9,0x95,0x8F,0xA1,0x4B,0x8B,0x28,0x91);
MKGUID(G_CommonIid,        0x00D0F427,0xEBB3,0x4304,0xB6,0xF8,0xAE,0x4F,0xA0,0xFA,0x7C,0x20); //riid used by Start/Search/Settings
MKGUID(G_DevicesSvc,       0x62B07E68,0x89E3,0x4073,0xAC,0xC4,0x06,0xF9,0x6F,0x0D,0xDA,0x86);
MKGUID(G_DevicesIid,       0xCE05D854,0xA9D8,0x481B,0x98,0x07,0x4E,0x67,0x53,0x4B,0x33,0xCD);
MKGUID(G_StartSvc,         0x768BDC50,0xD256,0x4CE5,0x8D,0x32,0x69,0x9E,0xC0,0xC9,0xDC,0x3F);
MKGUID(G_SearchSvc,        0x705F0106,0x9F11,0x4960,0xAB,0xD0,0x13,0x78,0x4F,0xC1,0xF5,0x05);
MKGUID(G_SettingsProvSvc,  0x60ED3061,0x4E71,0x4282,0x94,0x94,0x81,0x1D,0x88,0x65,0x64,0x92); //returns an IServiceProvider
MKGUID(G_SettingsSvc,      0x3B228825,0x95E7,0x4AD9,0x86,0x16,0x5F,0x94,0xBF,0x6E,0xA1,0xFD);

static inline void** VT(void* o) { return *(void***)o; }
static void RelObj(void* o) { if (o) ((ULONG (STDMETHODCALLTYPE*)(void*))VT(o)[2])(o); }
static HRESULT QSvc(void* sp, const GUID& svc, const GUID& riid, void** out) {
    *out = NULL;
    if (!sp) return E_POINTER;
    return ((HRESULT (STDMETHODCALLTYPE*)(void*, const GUID*, const GUID*, void**))VT(sp)[3])(sp, &svc, &riid, out);
}

static void* GetCursorMonitorObj(void* sp) {
    void* ms = NULL;
    QSvc(sp, G_MonitorSvc, G_MonitorSvcIid, &ms);
    if (!ms) return NULL;
    POINT pt = {0, 0};
    GetCursorPos(&pt);
    HMONITOR hm = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    void* mon = NULL;
    ((HRESULT (STDMETHODCALLTYPE*)(void*, HMONITOR, void**))VT(ms)[6])(ms, hm, &mon);
    RelObj(ms);
    return mon;
}

static void LogHwnd(const wchar_t* tag, HWND h) {
    wchar_t cls[128] = L"", title[128] = L"";
    DWORD pid = 0;
    if (h && IsWindow(h)) {
        GetClassNameW(h, cls, 127);
        GetWindowTextW(h, title, 127);
        GetWindowThreadProcessId(h, &pid);
    }
    Wh_Log(L"hostWindow %s: hwnd=%p class=\"%s\" title=\"%s\" pid=%u", tag, (void*)h, cls, title, (unsigned)pid);
}

static HWND GetHostHwnd(void* sp) {
    HWND fg = GetForegroundWindow();
    HWND fgRoot = fg ? GetAncestor(fg, GA_ROOT) : NULL;
    HWND chain = GetDesktopWindow();
    bool chainOk = false;
    void *a = NULL, *b = NULL, *c = NULL;
    QSvc(sp, G_HostSvc, G_HostSvc, &a);
    if (a) {
        ((HRESULT (STDMETHODCALLTYPE*)(void*, void**))VT(a)[4])(a, &b);
        if (b) {
            ((HRESULT (STDMETHODCALLTYPE*)(void*, const GUID*, const GUID*, void**))VT(b)[3])(b, NULL, &G_HostInner, &c);
            if (c) {
                HWND tmp = chain;
                ((HRESULT (STDMETHODCALLTYPE*)(void*, HWND*))VT(c)[4])(c, &tmp);
                chain = tmp;
                chainOk = true;
                RelObj(c);
            }
            RelObj(b);
        }
        RelObj(a);
    }
    HWND result = chain;
    if (g_hostMode == 1 && fgRoot) result = fgRoot;
    else if (g_hostMode == 2) result = GetDesktopWindow();
    if (g_debug) {
        Wh_Log(L"hostWindow chain %s", chainOk ? L"ok" : L"incomplete (fell back to desktop)");
        LogHwnd(L"chain     ", chain);
        LogHwnd(L"foreground", fgRoot);
        LogHwnd(L"USED      ", result);
    }
    return result;
}

static bool CallCharm(void* svc, void* sp, bool withHwnd) {
    if (!svc) return false;
    void* mon = GetCursorMonitorObj(sp);
    if (!mon) return false;
    void* arg = withHwnd ? (void*)GetHostHwnd(sp) : NULL;
    HRESULT hr = ((HRESULT (STDMETHODCALLTYPE*)(void*, void*, void*, void*))VT(svc)[3])(svc, mon, arg, NULL);
    if (g_debug) Wh_Log(L"charm call returned 0x%08X", (unsigned)hr);
    RelObj(mon);
    return true;
}

enum ActiveAppKind { ACTIVE_DESKTOP, ACTIVE_UWP, ACTIVE_UNKNOWN };
static int AppContainerForWindow(HWND w) {
    DWORD pid=0; GetWindowThreadProcessId(w,&pid);
    if(!pid) return -1;
    HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);
    if(!process) return -1;
    HANDLE token=NULL; DWORD isContainer=0, len=0; int result=-1;
    if(OpenProcessToken(process,TOKEN_QUERY,&token)) {
        if(GetTokenInformation(token,TokenIsAppContainer,&isContainer,sizeof(isContainer),&len)) result=isContainer ? 1 : 0;
        CloseHandle(token);
    }
    CloseHandle(process); return result;
}
struct CoreSearch { bool found; bool uncertain; };
static BOOL CALLBACK FindUwpCore(HWND w, LPARAM arg) {
    CoreSearch* data=(CoreSearch*)arg;
    if(!IsWindowVisible(w)) return TRUE;
    wchar_t cls[128]={}; GetClassNameW(w,cls,128);
    if(wcscmp(cls,L"Windows.UI.Core.CoreWindow")!=0) return TRUE;
    int state=AppContainerForWindow(w);
    if(state==1) {data->found=true;return FALSE;}
    if(state<0) data->uncertain=true;
    return TRUE;
}
static ActiveAppKind ForegroundAppKind() {
    HWND fg=Pane::ExternalForeground(GetForegroundWindow()); if(!fg || !IsWindow(fg)) return ACTIVE_UNKNOWN;
    HWND root=GetAncestor(fg,GA_ROOT); if(!root) root=fg;
    wchar_t cls[128]={}; GetClassNameW(root,cls,128);
    if(_wcsicmp(cls,L"ApplicationFrameWindow")==0) {
        CoreSearch data={}; EnumChildWindows(root,FindUwpCore,(LPARAM)&data);
        if(data.found) return ACTIVE_UWP;
        return ACTIVE_UNKNOWN;
    }
    int container=AppContainerForWindow(root);
    if(container==1) return ACTIVE_UWP;
    if(container<0) return ACTIVE_UNKNOWN;
    return ACTIVE_DESKTOP;
}
static bool TryOwnDesktopSettings() {
    ActiveAppKind kind=ForegroundAppKind();
    if(g_debug) Wh_Log(L"Settings routing: foreground kind=%d (0 desktop, 1 UWP, 2 unknown)",(int)kind);
    if(kind!=ACTIVE_DESKTOP) return false;
    HANDLE ev=OpenEventW(EVENT_MODIFY_STATE,FALSE,L"Win8UnifiedSettingsPane_Toggle");
    if(!ev) return false;
    BOOL ok=SetEvent(ev); CloseHandle(ev);
    if(g_debug) Wh_Log(L"Settings routing: custom pane signal=%d",(int)ok);
    return ok!=FALSE;
}

static bool InvokeCharm(int id) {
    if(id==CH_DEVICES) {
        ActiveAppKind kind=ForegroundAppKind();
        HWND fg=Pane::ExternalForeground(GetForegroundWindow());
        wchar_t cls[128]={}; if(fg) GetClassNameW(fg,cls,128);
        BOOL paneReady=Pane::p_wnd && IsWindow(Pane::p_wnd);
        Wh_Log(L"[devices] charm route kind=%d (desktop=0, store=1, unknown=2) foregroundClass=%s paneReady=%d",(int)kind,cls,paneReady);
        if(kind!=ACTIVE_UWP && paneReady) {
            BOOL ok=PostMessageW(Pane::p_wnd,Pane::kDevicesOpenMessage,0,0);
            if(ok) {Wh_Log(L"[devices] charm routed to custom desktop pane");return true;}
            Wh_Log(L"[devices] post failed error=%lu; using native fallback",GetLastError());
        } else Wh_Log(L"[devices] using native fallback");
    }
    if (id == CH_SETTINGS && TryOwnDesktopSettings()) return true;
    if (id == CH_SETTINGS && ForegroundAppKind()!=ACTIVE_DESKTOP) {
        HWND prior=Pane::ExternalForeground(GetForegroundWindow());
        if(Pane::p_wnd && IsWindow(Pane::p_wnd)) {
            DWORD_PTR ignored=0; SendMessageTimeoutW(Pane::p_wnd,Pane::kNativeDismissMessage,0,0,SMTO_ABORTIFHUNG,1000,&ignored);
        }
        if(prior && IsWindow(prior)) SetForegroundWindow(prior);
    }
    if (id == CH_SEARCH) {
        HANDLE ev = OpenEventW(EVENT_MODIFY_STATE, FALSE, L"Win8UnifiedSearchPane_Toggle");
        if (ev) {
            SetEvent(ev);
            CloseHandle(ev);
            return true;
        }
    }
    if (id == CH_START) {
        HWND shell = GetShellWindow();
        if (!shell) return false;
        DWORD_PTR res = 0;
        SendMessageTimeoutW(shell, WM_SYSCOMMAND, 0xF130, 0, SMTO_ABORTIFHUNG, 1000, &res);
        return true;
    }
    void* sp = NULL;
    HRESULT hr = CoCreateInstance(G_ImmersiveShell, NULL, CLSCTX_LOCAL_SERVER, G_ServiceProvider, (void**)&sp);
    if (FAILED(hr) || !sp) {
        if (g_debug) Wh_Log(L"CoCreateInstance(ImmersiveShell) failed 0x%08X", (unsigned)hr);
        return false;
    }
    bool ok = false;
    void* svc = NULL;
    switch (id) {
    case CH_SETTINGS:       //shows Settings
        QSvc(sp, G_DevicesSvc, G_DevicesIid, &svc);
        ok = CallCharm(svc, sp, false);
        break;
    case CH_DEVICES:        //shows Devices
        QSvc(sp, G_StartSvc, G_CommonIid, &svc);
        ok = CallCharm(svc, sp, true);
        break;
    case CH_SHARE:          //shows Share
        QSvc(sp, G_SearchSvc, G_CommonIid, &svc);
        ok = CallCharm(svc, sp, true);
        break;
    case CH_SEARCH: {       //shows Search
        void* sp2 = NULL;
        QSvc(sp, G_SettingsProvSvc, G_ServiceProvider, &sp2);
        if (sp2) {
            QSvc(sp2, G_SettingsSvc, G_CommonIid, &svc);
            ok = CallCharm(svc, sp, true);
            RelObj(sp2);
        }
        break;
    }
    }
    RelObj(svc);
    RelObj(sp);
    if (!ok && g_debug) Wh_Log(L"charm %d: COM path unavailable, using key fallback", id);
    return ok;
}

static void Tick() {
    DWORD now = GetTickCount();
    DWORD dt = g_last ? (now - g_last) : 16;
    g_last = now;

    POINT p; GetCursorPos(&p);
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &g_wa, 0);
    g_scrH = GetSystemMetrics(SM_CYSCREEN);
    int menuTop = g_wa.bottom - ITEM_COUNT * ITEM_H;

    int cs = g_cornerSize;
    bool corner = (p.x >= 0 && p.x < cs && p.y >= g_scrH - cs && p.y < g_scrH);
    bool inside = (p.x >= 0 && p.x < MENU_W + 8 && p.y >= menuTop - 8 && p.y < g_scrH);

    if (!g_shown) {
        if (corner) {
            if (!g_hotSince) g_hotSince = now;
            else if (now - g_hotSince >= (DWORD)g_showDelay) {
                g_shown = true; g_hotSince = 0; g_leaveSince = 0;
                InvalidateRect(g_clock, NULL, FALSE);
            }
        } else {
            g_hotSince = 0;
        }
    } else {
        if (inside) g_leaveSince = 0;
        else if (!g_leaveSince) g_leaveSince = now;
        else if (now - g_leaveSince >= (DWORD)g_hideDelay) g_shown = false;
    }

    //hover
    int hv = -1;
    if (g_shown && p.x >= 0 && p.x < MENU_W && p.y >= menuTop && p.y < g_scrH) {
        hv = (p.y - menuTop) / ITEM_H;
        if (hv > ITEM_COUNT) hv = ITEM_COUNT;
    }
    if (hv != g_hover) {
        g_hover = hv;
        InvalidateRect(g_menu, NULL, FALSE);
        if (g_start) InvalidateRect(g_start, NULL, FALSE);
    }

    //animation
    float step = (float)dt / (float)ANIM_MS;
    if (g_shown) { g_cur += step; if (g_cur > 1.0f) g_cur = 1.0f; }
    else         { g_cur -= step; if (g_cur < 0.0f) g_cur = 0.0f; }

    if (g_cur > 0.0f) {
        Apply();
        if (++g_tickN % 30 == 0) InvalidateRect(g_clock, NULL, FALSE);
    } else if (IsWindowVisible(g_menu)) {
        ShowWindow(g_menu, SW_HIDE);
        ShowWindow(g_clock, SW_HIDE);
        ShowWindow(g_start, SW_HIDE);
        RestoreRealStart();
        g_placed = false;
        g_lastAlpha = -1;
        g_gaveUp = false;
    }
}

static LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_PAINT:
        PaintWnd(h, h == g_menu);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_TIMER:
        if (h == g_menu) Tick();
        return 0;
    case WM_LBUTTONUP:
        if (h == g_start) {
            g_shown = false;
            if (!InvokeCharm(CH_START)) SendWinTap();
            return 0;
        }
        if (h == g_menu) {
            int y = (short)HIWORD(lp);
            int idx = y / ITEM_H;
            if (idx >= 0 && idx < ITEM_COUNT) {
                g_shown = false;
                if (!InvokeCharm(g_items[idx].id)) SendWinKey(g_items[idx].vk);
            }
        }
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static DWORD WINAPI UiThread(LPVOID) {
    HANDLE mtx = CreateMutexW(NULL, FALSE, L"Local\\Win8CharmsMod8102");
    if (GetLastError() == ERROR_ALREADY_EXISTS) { CloseHandle(mtx); return 0; }

    HRESULT coHr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    bool coInited = SUCCEEDED(coHr);

    HINSTANCE inst = GetModuleHandleW(NULL);
    g_inst = inst;
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(32512));
    wc.lpszClassName = kClassName;
    RegisterClassW(&wc);
    LoadIcons();

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    g_createInBand = (CreateWindowInBand_t)(void*)GetProcAddress(user32, "CreateWindowInBand");
    if (!g_createInBand) Wh_Log(L"CreateWindowInBand is not available on this system");

    g_menu  = CreateOverlay(MENU_W, ITEM_H * ITEM_COUNT);
    g_clock = CreateOverlay(CLK_W, CLK_H);
    SetTimer(g_menu, 1, 16, NULL);

    MSG m;
    while (GetMessageW(&m, NULL, 0, 0)) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }

    KillTimer(g_menu, 1);
    RestoreRealStart();
    DestroyWindow(g_menu);
    DestroyWindow(g_clock);
    if (g_start) DestroyWindow(g_start);
    g_start = NULL;
    UnregisterClassW(wc.lpszClassName, inst);
    FreeIcons();
    if (coInited) CoUninitialize();
    CloseHandle(mtx);
    return 0;
}

static void LoadSettings() {
    PCWSTR s = Wh_GetStringSetting(L"startButton");
    g_useCustomStart = !(s && wcscmp(s, L"windows") == 0);
    Wh_FreeStringSetting(s);
    g_debug = Wh_GetIntSetting(L"debugLog") != 0;
    {
        PCWSTR hw = Wh_GetStringSetting(L"hostWindow");
        g_hostMode = (hw && wcscmp(hw, L"foreground") == 0) ? 1 : (hw && wcscmp(hw, L"desktop") == 0) ? 2 : 0;
        Wh_FreeStringSetting(hw);
    }
    int cs = Wh_GetIntSetting(L"cornerSize");
    if (cs < 1)  cs = 1;
    if (cs > 60) cs = 60;
    g_cornerSize = cs;
    int sd = Wh_GetIntSetting(L"showDelay");
    int hd = Wh_GetIntSetting(L"hideDelay");
    if (sd < 0) sd = 0;
    if (sd > 5000) sd = 5000;
    if (hd < 0) hd = 0;
    if (hd > 5000) hd = 5000;
    g_showDelay = sd;
    g_hideDelay = hd;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    g_gaveUp = false;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_thread = CreateThread(NULL, 0, UiThread, NULL, 0, &g_tid);
    return g_thread != NULL;
}

void Wh_ModUninit() {
    if (g_thread) {
        PostThreadMessageW(g_tid, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 3000);
        CloseHandle(g_thread);
        g_thread = NULL;
    }
}
} //namespace Bar

namespace Pane {
static void RequestSettingsViaBar() { if(!Bar::InvokeCharm(0)) Bar::SendWinKey('I'); }
}
BOOL Wh_ModInit() { if(!Pane::Wh_ModInit()) return FALSE; if(!Bar::Wh_ModInit()) {Pane::Wh_ModUninit();return FALSE;} return TRUE; }
void Wh_ModSettingsChanged() {Pane::Wh_ModSettingsChanged(); Bar::Wh_ModSettingsChanged();}
void Wh_ModUninit() {Bar::Wh_ModUninit(); Pane::Wh_ModUninit();}
//i think this mod is a little human slopied
//i have to change it in final dll