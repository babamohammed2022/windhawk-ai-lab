#!/usr/bin/env python3
"""
Windhawk AI Testbench Runner for GitHub Actions (windows-2025 / Windows 11 Build 26100).
Compiles any Windhawk .wh.cpp mod with Windhawk's real Clang C++23 toolchain,
injects it via Windhawk Portable into live explorer.exe / target apps, captures
Wh_Log debug traces, checks Event Log crashes, executes UI interactions, and
saves real PNG desktop screenshots + report.md for autonomous AI iteration.
"""

import configparser
import ctypes
from ctypes import wintypes
import datetime
import glob
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
import time
import urllib.request

REPO_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
RESULTS_DIR = os.path.join(REPO_ROOT, "results", "latest")
WINDHAWK_DIR = r"C:\Windhawk"
WINDHAWK_VERSION = os.environ.get("WINDHAWK_VERSION", "2.0.0-alpha.8").strip()
WINDHAWK_INSTALLER_CACHE = r"C:\WindhawkCache\windhawk_setup_offline.exe"
SCENARIO_ACTION_ERRORS: list[str] = []


def log(msg: str) -> None:
    """Stampa su console senza mai fallire: la console di Windows e' cp1252 e un BOM
    o un carattere CJK farebbero esplodere print()."""
    now = datetime.datetime.now().strftime("%H:%M:%S")
    text = str(msg)
    try:
        print(f"[{now}] {text}", flush=True)
    except UnicodeEncodeError:
        safe = text.encode("ascii", "replace").decode("ascii")
        print(f"[{now}] {safe}", flush=True)


def parse_windhawk_mod(source_text: str) -> dict:
    """Extract @id, @name, @version, @include, @exclude, @architecture, @compilerOptions and default settings."""
    meta = {
        "id": "custom-ai-mod",
        "name": "Custom AI Mod",
        "version": "1.0.0",
        "include": [],
        "exclude": [],
        "architecture": ["x86-64"],
        "compilerOptions": "",
        "defaultSettings": {},
    }

    m_block = re.search(r"//\s*==WindhawkMod==(.*?)//\s*==/WindhawkMod==", source_text, re.S)
    if m_block:
        arch_explicit = False
        for raw_line in m_block.group(1).splitlines():
            line = raw_line.strip()
            m = re.match(r"^//\s*@([A-Za-z0-9_:-]+)\s+(.*)$", line)
            if not m:
                continue
            key, val = m.group(1), m.group(2).strip()
            if key == "id":
                meta["id"] = val
            elif key == "name":
                meta["name"] = val
            elif key == "version":
                meta["version"] = val
            elif key == "include":
                meta["include"].append(val)
            elif key == "exclude":
                meta["exclude"].append(val)
            elif key == "architecture":
                if not arch_explicit:
                    meta["architecture"] = []
                    arch_explicit = True
                meta["architecture"].append(val)
            elif key == "compilerOptions":
                meta["compilerOptions"] += (" " + val) if meta["compilerOptions"] else val

    s_block = re.search(
        r"//\s*==WindhawkModSettings==\s*/\*(.*?)\*/\s*//\s*==/WindhawkModSettings==",
        source_text,
        re.S,
    )
    if s_block:
        for raw_line in s_block.group(1).splitlines():
            m = re.match(r"^-\s+([A-Za-z0-9_]+):\s*(.+?)\s*$", raw_line)
            if not m:
                continue
            s_key, s_val = m.group(1), m.group(2).strip()
            if s_val.lower() == "true":
                meta["defaultSettings"][s_key] = "1"
            elif s_val.lower() == "false":
                meta["defaultSettings"][s_key] = "0"
            elif (s_val.startswith('"') and s_val.endswith('"')) or (
                s_val.startswith("'") and s_val.endswith("'")
            ):
                meta["defaultSettings"][s_key] = s_val[1:-1]
            else:
                meta["defaultSettings"][s_key] = s_val

    return meta


def split_compiler_options(opt_str: str) -> list[str]:
    if not opt_str.strip():
        return []
    return shlex.split(opt_str, posix=True)


def version_to_hex(ver_str: str) -> str:
    nums = [int(x) for x in re.findall(r"\d+", ver_str)[:3]]
    while len(nums) < 3:
        nums.append(0)
    return f"0x{nums[0]:02x}{nums[1]:02x}{nums[2]:02x}00"


# --- Windows Desktop & Input Helpers (only called on Windows) ---

def init_dpi_awareness() -> None:
    if os.name != "nt":
        return
    try:
        ctypes.windll.user32.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))  # PerMonitorV2
    except Exception:
        try:
            ctypes.windll.user32.SetProcessDPIAware()
        except Exception:
            pass


def get_screen_size() -> tuple[int, int]:
    user32 = ctypes.windll.user32
    return int(user32.GetSystemMetrics(0)), int(user32.GetSystemMetrics(1))


def take_screenshot(out_path: str) -> bool:
    """Capture full screen via CopyFromScreen, with automatic DWM PrintWindow fallback if session is headless."""
    ps_code = f"""
Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing
$winApi = @'
using System;
using System.Runtime.InteropServices;
public class WinCap {{
    public delegate bool EnumWindowsProc(IntPtr hWnd, IntPtr lParam);
    [StructLayout(LayoutKind.Sequential)] public struct RECT {{ public int Left, Top, Right, Bottom; }}
    [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
    [DllImport("user32.dll")] public static extern bool EnumWindows(EnumWindowsProc lpEnumFunc, IntPtr lParam);
    [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr hWnd);
    [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr hWnd, out RECT lpRect);
    [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr hWnd, IntPtr hdcBlt, uint nFlags);
    [DllImport("user32.dll")] public static extern IntPtr GetWindow(IntPtr hWnd, uint uCmd);
    [DllImport("user32.dll")] public static extern IntPtr GetTopWindow(IntPtr hWnd);
}}
'@
Add-Type -TypeDefinition $winApi -ErrorAction SilentlyContinue | Out-Null
try {{ [WinCap]::SetProcessDPIAware() | Out-Null }} catch {{}}

$bounds = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
if ($bounds.Width -le 0 -or $bounds.Height -le 0) {{
    $bounds = New-Object System.Drawing.Rectangle(0, 0, 1920, 1080)
}}
$bmp = New-Object System.Drawing.Bitmap $bounds.Width, $bounds.Height
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.Clear([System.Drawing.Color]::FromArgb(255, 24, 32, 44))

$copied = $false
try {{
    $g.CopyFromScreen($bounds.Location, [System.Drawing.Point]::Empty, $bounds.Size)
    $copied = $true
}} catch {{
    $copied = $false
}}

if (-not $copied) {{
    # Headless fallback: composite all visible top-level windows in Z-order bottom-to-top via PrintWindow(PW_RENDERFULLCONTENT=2)
    $hwnds = New-Object System.Collections.Generic.List[IntPtr]
    $cb = [WinCap+EnumWindowsProc]{{
        param($h, $l)
        if ([WinCap]::IsWindowVisible($h)) {{ $hwnds.Add($h) }}
        return $true
    }}
    [WinCap]::EnumWindows($cb, [IntPtr]::Zero) | Out-Null
    for ($i = $hwnds.Count - 1; $i -ge 0; $i--) {{
        $h = $hwnds[$i]
        $rc = New-Object WinCap+RECT
        if ([WinCap]::GetWindowRect($h, [ref]$rc)) {{
            $w = $rc.Right - $rc.Left
            $ht = $rc.Bottom - $rc.Top
            if ($w -gt 4 -and $ht -gt 4 -and $w -le 4096 -and $ht -le 4096) {{
                $wbmp = New-Object System.Drawing.Bitmap $w, $ht
                $wg = [System.Drawing.Graphics]::FromImage($wbmp)
                $hdc = $wg.GetHdc()
                $ok = [WinCap]::PrintWindow($h, $hdc, 2)
                $wg.ReleaseHdc($hdc)
                if ($ok) {{ $g.DrawImage($wbmp, $rc.Left, $rc.Top) }}
                $wg.Dispose()
                $wbmp.Dispose()
            }}
        }}
    }}
}}

try {{
    $cur = [System.Windows.Forms.Cursor]::Position
    $pen = New-Object System.Drawing.Pen([System.Drawing.Color]::FromArgb(220, 255, 60, 60), 2)
    $g.DrawEllipse($pen, $cur.X - 6, $cur.Y - 6, 12, 12)
    $pen.Dispose()
}} catch {{}}

$bmp.Save('{out_path.replace("'", "''")}', [System.Drawing.Imaging.ImageFormat]::Png)
$g.Dispose()
$bmp.Dispose()
"""
    r = subprocess.run(["powershell", "-NoProfile", "-Command", ps_code], capture_output=True, text=True)
    if r.returncode != 0:
        log(f"Screenshot warning ({os.path.basename(out_path)}): {r.stderr.strip()}")
        return False
    return os.path.isfile(out_path)


def explorer_pids() -> list[int]:
    """PIDs dei processi explorer.exe in esecuzione."""
    r = subprocess.run(
        ["tasklist", "/FI", "IMAGENAME eq explorer.exe", "/FO", "CSV", "/NH"],
        capture_output=True, text=True, errors="replace")
    pids = []
    for line in (r.stdout or "").splitlines():
        parts = [p.strip('"') for p in line.split('","')]
        if len(parts) >= 2 and parts[0].lower() == "explorer.exe":
            try:
                pids.append(int(parts[1]))
            except ValueError:
                pass
    return pids


def list_visible_windows(limit: int = 40) -> list[dict]:
    """Finestre top-level visibili con classe, PID e rettangolo: serve a capire cosa c'e' a schermo."""
    user32 = ctypes.windll.user32
    out = []

    WNDENUMPROC = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)

    def cb(hwnd, _):
        if len(out) >= limit:
            return False
        if not user32.IsWindowVisible(hwnd):
            return True
        cls_buf = ctypes.create_unicode_buffer(256)
        user32.GetClassNameW(hwnd, cls_buf, 256)
        pid = wintypes.DWORD(0)
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
        r = wintypes.RECT()
        user32.GetWindowRect(hwnd, ctypes.byref(r))
        title_buf = ctypes.create_unicode_buffer(128)
        user32.GetWindowTextW(hwnd, title_buf, 128)
        out.append({
            "class": cls_buf.value,
            "pid": int(pid.value),
            "rect": [r.left, r.top, r.right, r.bottom],
            "title": title_buf.value,
        })
        return True

    user32.EnumWindows(WNDENUMPROC(cb), 0)
    return out


# Classi note per nome: servono alle asserzioni, cosi' uno scenario puo' dire "deve esserci
# una finestra di questa famiglia" senza elencare ogni variante.
KNOWN_WINDOW_FAMILIES = {
    "charms": ("WhCharmsBar", "CharmsBar"),
    "taskbar": ("Shell_TrayWnd", "Shell_SecondaryTrayWnd", "WhTaskbar"),
    "start_menu": ("Windows.UI.Core.CoreWindow", "WhStartMenu", "Start"),
    "flyout": ("WhCharmsBarPortVolumeFlyout", "WhCharmsBarPortMenu", "WhCharmsBarPortSettingsPane"),
}


def enum_all_windows() -> list[dict]:
    """Tutte le finestre top-level visibili, con classe, PID, rettangolo e titolo."""
    return list_visible_windows(limit=400)


def windows_of_family(family: str, windows: list[dict] | None = None) -> list[dict]:
    prefixes = KNOWN_WINDOW_FAMILIES.get(family, (family,))
    windows = windows if windows is not None else enum_all_windows()
    return [w for w in windows
            if any(w["class"] == p or w["class"].startswith(p) for p in prefixes)]


def enum_mod_windows() -> list[dict]:
    """Elenca le finestre visibili della mod, per nome di classe: un fatto, non un'impressione."""
    user32 = ctypes.windll.user32
    found = []

    WNDENUMPROC = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)

    def cb(hwnd, _):
        cls_buf = ctypes.create_unicode_buffer(256)
        user32.GetClassNameW(hwnd, cls_buf, 256)
        cls_name = cls_buf.value
        # Le classi della mod cominciano con "WhCharmsBar", "Win81_Update3_" o "Wh81U3":
        # filtrare solo su "WhCharmsBar" faceva sembrare assenti anche le finestre del menu
        # Start che c'erano.
        if (cls_name.startswith("WhCharmsBar") or cls_name.startswith("CharmsBar")
                or cls_name.startswith("Wh81U3") or cls_name.startswith("Win81_Update3")):
            pid = wintypes.DWORD(0)
            user32.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
            r = wintypes.RECT()
            user32.GetWindowRect(hwnd, ctypes.byref(r))
            found.append({
                "class": cls_name,
                "pid": int(pid.value),
                "visible": bool(user32.IsWindowVisible(hwnd)),
                "rect": [r.left, r.top, r.right, r.bottom],
            })
        return True

    user32.EnumWindows(WNDENUMPROC(cb), 0)
    return found


def enum_mod_windows_all() -> list[dict]:
    """Tutte le finestre della mod, visibili o no.

    Conta perche' la mod crea la barra una volta sola e poi la mostra e la nasconde: se
    si guardano solo le finestre visibili, "la barra e' chiusa" e "la barra non esiste"
    sembrano la stessa cosa, e un'asserzione negativa non puo' distinguerle.
    """
    user32 = ctypes.windll.user32
    found = []

    WNDENUMPROC = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)

    def cb(hwnd, _):
        cls_buf = ctypes.create_unicode_buffer(256)
        user32.GetClassNameW(hwnd, cls_buf, 256)
        cls_name = cls_buf.value
        # Le classi della mod cominciano con "WhCharmsBar", "Win81_Update3_" o "Wh81U3":
        # filtrare solo su "WhCharmsBar" faceva sembrare assenti anche le finestre del menu
        # Start che c'erano.
        if (cls_name.startswith("WhCharmsBar") or cls_name.startswith("CharmsBar")
                or cls_name.startswith("Wh81U3") or cls_name.startswith("Win81_Update3")):
            pid = wintypes.DWORD(0)
            user32.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
            r = wintypes.RECT()
            user32.GetWindowRect(hwnd, ctypes.byref(r))
            found.append({
                "hwnd": hex(hwnd),
                "class": cls_name,
                "pid": int(pid.value),
                "visible": bool(user32.IsWindowVisible(hwnd)),
                "rect": [r.left, r.top, r.right, r.bottom],
                "size": [r.right - r.left, r.bottom - r.top],
            })
        return True

    user32.EnumWindows(WNDENUMPROC(cb), 0)
    return found


def enum_tray_windows() -> list[dict]:
    """Inspect all top-level Shell_TrayWnd and SecondaryTrayWnd windows (owner PID, visibility, rect)."""
    user32 = ctypes.windll.user32
    results = []

    WNDENUMPROC = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)

    def cb(hwnd, _):
        cls_buf = ctypes.create_unicode_buffer(128)
        user32.GetClassNameW(hwnd, cls_buf, 128)
        cls_name = cls_buf.value
        if cls_name in ("Shell_TrayWnd", "Shell_SecondaryTrayWnd"):
            pid = wintypes.DWORD(0)
            user32.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
            rc = wintypes.RECT()
            user32.GetWindowRect(hwnd, ctypes.byref(rc))
            vis = bool(user32.IsWindowVisible(hwnd))
            results.append(
                {
                    "hwnd": hex(hwnd),
                    "class": cls_name,
                    "pid": pid.value,
                    "visible": vis,
                    "rect": [rc.left, rc.top, rc.right, rc.bottom],
                    "size": [rc.right - rc.left, rc.bottom - rc.top],
                }
            )
        return True

    user32.EnumWindows(WNDENUMPROC(cb), 0)
    return results


def ensure_explorer_desktop() -> None:
    """Make sure explorer.exe and Shell_TrayWnd are active in the interactive session."""
    trays = enum_tray_windows()
    if not trays:
        log("Shell_TrayWnd not found yet; starting explorer.exe...")
        subprocess.Popen(["explorer.exe"])
        for _ in range(30):
            time.sleep(0.5)
            if enum_tray_windows():
                break
    time.sleep(2.0)


class _MOUSEINPUT(ctypes.Structure):
    _fields_ = [
        ("dx", wintypes.LONG),
        ("dy", wintypes.LONG),
        ("mouseData", wintypes.DWORD),
        ("dwFlags", wintypes.DWORD),
        ("time", wintypes.DWORD),
        ("dwExtraInfo", ctypes.POINTER(ctypes.c_ulong)),
    ]


class _INPUT(ctypes.Structure):
    class _U(ctypes.Union):
        _fields_ = [("mi", _MOUSEINPUT)]

    _anonymous_ = ("u",)
    _fields_ = [("type", wintypes.DWORD), ("u", _U)]


def probe_input_hooks() -> dict:
    """Si possono installare gli hook d'input in questa sessione?

    La mod si attiva da WH_MOUSE_LL / WH_KEYBOARD_LL. Se il sistema rifiuta di installarli
    anche al processo di test, allora un'asserzione sull'hover non misura la mod: misura
    l'ambiente. Meglio saperlo che dichiarare un falso FAIL.
    """
    user32 = ctypes.windll.user32
    WH_KEYBOARD_LL = 13
    WH_MOUSE_LL = 14
    HOOKPROC = ctypes.WINFUNCTYPE(ctypes.c_ssize_t, ctypes.c_int, wintypes.WPARAM,
                                  wintypes.LPARAM)

    def proc(nCode, wParam, lParam):
        return user32.CallNextHookEx(None, nCode, wParam, lParam)

    callback = HOOKPROC(proc)  # tenuto vivo: se il GC lo raccoglie l'hook salta
    result = {}
    for name, hook_id in (("WH_KEYBOARD_LL", WH_KEYBOARD_LL), ("WH_MOUSE_LL", WH_MOUSE_LL)):
        handle = user32.SetWindowsHookExW(hook_id, callback, None, 0)
        error = ctypes.get_last_error() if not handle else 0
        result[name] = {"installed": bool(handle), "error": error}
        if handle:
            user32.UnhookWindowsHookEx(handle)
        log(f"{name}: installed={bool(handle)}"
            + ("" if handle else f" error={error}"))
    result["elevated"] = bool(user32.IsUserAnAdmin()) if hasattr(user32, "IsUserAnAdmin") else None
    return result


def cursor_pos() -> tuple[int, int] | None:
    """Dove sta il cursore secondo Windows: serve a provare che SendInput ha funzionato."""
    pt = wintypes.POINT()
    if ctypes.windll.user32.GetCursorPos(ctypes.byref(pt)):
        return (pt.x, pt.y)
    return None


def mouse_move(x: int, y: int) -> None:
    """Move the pointer with SendInput, NOT SetCursorPos.

    SetCursorPos changes the cursor position without generating input, so a low-level
    mouse hook (WH_MOUSE_LL, which is what the edge gesture listens to) never sees it.
    SendInput feeds the real input path, so the hook receives WM_MOUSEMOVE.
    """
    user32 = ctypes.windll.user32
    screen_w = user32.GetSystemMetrics(0)
    screen_h = user32.GetSystemMetrics(1)
    abs_x = int(round(x * 65535 / max(1, screen_w - 1)))
    abs_y = int(round(y * 65535 / max(1, screen_h - 1)))
    mi = _MOUSEINPUT(abs_x, abs_y, 0, 0x0001 | 0x8000, 0, None)  # MOVE | ABSOLUTE
    inp = _INPUT(0, _INPUT._U(mi))
    user32.SendInput(1, ctypes.byref(inp), ctypes.sizeof(inp))


def mouse_click(x: int, y: int, right: bool = False) -> None:
    user32 = ctypes.windll.user32
    user32.SetCursorPos(int(x), int(y))
    time.sleep(0.15)
    down = 0x0008 if right else 0x0002
    up = 0x0010 if right else 0x0004
    user32.mouse_event(down, 0, 0, 0, 0)
    time.sleep(0.08)
    user32.mouse_event(up, 0, 0, 0, 0)


def press_combo(vks: list[int]) -> None:
    """Tiene premuti i tasti in ordine e li rilascia al contrario, come farebbe una mano."""
    user32 = ctypes.windll.user32
    KEYEVENTF_KEYUP = 0x0002
    for vk in vks:
        user32.keybd_event(vk, 0, 0, 0)
        time.sleep(0.05)
    time.sleep(0.12)
    for vk in reversed(vks):
        user32.keybd_event(vk, 0, KEYEVENTF_KEYUP, 0)
        time.sleep(0.05)


def tap_key(vk: int) -> None:
    user32 = ctypes.windll.user32
    user32.keybd_event(vk, 0, 0, 0)
    time.sleep(0.06)
    user32.keybd_event(vk, 0, 0x0002, 0)


def ensure_windhawk_installed() -> dict:
    """Download & silently install Windhawk Portable (/S /PORTABLE) if not present."""
    if not os.path.isfile(os.path.join(WINDHAWK_DIR, "windhawk.exe")):
        os.makedirs(os.path.dirname(WINDHAWK_INSTALLER_CACHE), exist_ok=True)
        if not os.path.isfile(WINDHAWK_INSTALLER_CACHE):
            # Niente chiamate all'API di GitHub: il runner e' condiviso e la quota non
            # autenticata e' 60 richieste/ora, che il laboratorio esauriva subito (403).
            # Il redirect .../releases/latest/download/<asset> segue sempre l'ultima
            # release senza passare dall'API.
            candidates = [
                WINDHAWK_VERSION and
                f"https://github.com/ramensoftware/windhawk/releases/download/{WINDHAWK_VERSION}/windhawk_setup_offline.exe",
                "https://github.com/ramensoftware/windhawk/releases/latest/download/windhawk_setup_offline.exe",
                "https://github.com/ramensoftware/windhawk/releases/download/v1.7.3/windhawk_setup_offline.exe",
            ]
            last_error = None
            for dl_url in [c for c in candidates if c]:
                try:
                    log(f"Downloading {dl_url} ...")
                    urllib.request.urlretrieve(dl_url, WINDHAWK_INSTALLER_CACHE)
                    last_error = None
                    break
                except Exception as exc:  # noqa: BLE001 - si prova il candidato successivo
                    last_error = exc
                    log(f"Download failed ({exc}); trying the next source")
            if last_error is not None:
                raise RuntimeError(f"Could not download the Windhawk installer: {last_error}")

        log(f"Installing Windhawk Portable to {WINDHAWK_DIR} ...")
        subprocess.run(
            [WINDHAWK_INSTALLER_CACHE, "/S", "/PORTABLE", f"/D={WINDHAWK_DIR}"],
            check=True,
        )

    engine_inis = glob.glob(os.path.join(WINDHAWK_DIR, "**", "engine.ini"), recursive=True)
    clangs = glob.glob(os.path.join(WINDHAWK_DIR, "**", "clang++.exe"), recursive=True)
    if (not engine_inis or not clangs) and os.path.isfile(os.path.join(WINDHAWK_DIR, "windhawk.exe")):
        # Recent Windhawk installers bootstrap the engine/compiler on first GUI
        # launch rather than extracting them into the portable folder immediately.
        log("Windhawk engine/compiler not present after setup; launch the app once to bootstrap them")
        bootstrap = subprocess.Popen([os.path.join(WINDHAWK_DIR, "windhawk.exe")])
        deadline = time.time() + 90
        while time.time() < deadline and (not engine_inis or not clangs):
            time.sleep(3)
            engine_inis = glob.glob(os.path.join(WINDHAWK_DIR, "**", "engine.ini"), recursive=True)
            clangs = glob.glob(os.path.join(WINDHAWK_DIR, "**", "clang++.exe"), recursive=True)
        log(f"Windhawk bootstrap exit={bootstrap.poll()} engine_ini={engine_inis[:4]} clang={clangs[:4]}")
    if engine_inis and not clangs:
        # Since Windhawk 2.0 the compiler is an optional development-tools
        # component, installed with the same-version /DEVTOOLS reinstall.
        setup_path = os.path.join(os.path.dirname(WINDHAWK_INSTALLER_CACHE),
                                  f"windhawk_setup_devtools_{WINDHAWK_VERSION}.exe")
        setup_url = (f"https://github.com/ramensoftware/windhawk/releases/download/"
                     f"{WINDHAWK_VERSION}/windhawk_setup.exe")
        log(f"Downloading Windhawk development-tools installer {setup_url}")
        urllib.request.urlretrieve(setup_url, setup_path)
        log("Installing optional Windhawk compiler tools")
        subprocess.run([
            setup_path, "/S", "/PORTABLE", "/AUTO_REINSTALL", "/DEVTOOLS",
            "/LANG=1033", f"/D={WINDHAWK_DIR}"], check=True)
        engine_inis = glob.glob(os.path.join(WINDHAWK_DIR, "**", "engine.ini"), recursive=True)
        clangs = glob.glob(os.path.join(WINDHAWK_DIR, "**", "clang++.exe"), recursive=True)
        log(f"After devtools installer: engine_ini={engine_inis[:4]} clang={clangs[:4]}")
    if not engine_inis or not clangs:
        root_entries = []
        for root, dirs, files in os.walk(WINDHAWK_DIR):
            rel = os.path.relpath(root, WINDHAWK_DIR)
            root_entries.append(f"{rel}: dirs={dirs[:12]} files={files[:12]}")
            if len(root_entries) >= 30:
                break
        raise RuntimeError(
            "Windhawk Portable install incomplete: engine.ini or clang++.exe missing; "
            f"engine_inis={engine_inis[:10]} clangs={clangs[:10]} "
            f"root_entries={root_entries}")

    engine_ini = engine_inis[0]
    engine_dir = os.path.dirname(engine_ini)
    engine_ver = os.path.basename(engine_dir)

    # engine.ini e' scritto in UTF-16LE da Windhawk: decodificalo in base al BOM, altrimenti
    # configparser esplode con UnicodeDecodeError sul primo byte 0xFF. La struttura del file
    # cambia fra le versioni (a volte una sezione .NET senza intestazione, a volte sezioni
    # ripetute), quindi il valore si legge con una regex e configparser e' solo un ripiego.
    with open(engine_ini, "rb") as fh:
        raw_ini = fh.read()
    if raw_ini.startswith(b"\xff\xfe"):
        ini_text = raw_ini.decode("utf-16-le", errors="replace")
    elif raw_ini.startswith(b"\xef\xbb\xbf"):
        ini_text = raw_ini.decode("utf-8-sig", errors="replace")
    else:
        ini_text = raw_ini.decode("utf-8", errors="replace")

    m_appdata = re.search(r"^\s*AppDataPath\s*=\s*(.+?)\s*$", ini_text, re.M)
    rel_appdata = m_appdata.group(1) if m_appdata else r"..\..\Data\Engine"
    engine_appdata = os.path.normpath(os.path.join(engine_dir, rel_appdata))

    clang_exe = clangs[0]
    compiler_dir = os.path.abspath(os.path.join(os.path.dirname(clang_exe), ".."))

    return {
        "windhawk_dir": WINDHAWK_DIR,
        "windhawk_exe": os.path.join(WINDHAWK_DIR, "windhawk.exe"),
        "clang_exe": clang_exe,
        "compiler_dir": compiler_dir,
        "engine_dir": engine_dir,
        "engine_ver": engine_ver,
        "engine_appdata": engine_appdata,
    }


def compile_dbgcapture(clang_exe: str, compiler_dir: str) -> str:
    src = os.path.join(REPO_ROOT, "ci", "dbgcapture.cpp")
    out_exe = os.path.join(REPO_ROOT, "ci", "dbgcapture.exe")
    subprocess.run(
        [clang_exe, "-O2", "-municode", src, "-o", out_exe, "-ladvapi32"],
        cwd=compiler_dir,
        check=True,
    )
    # Writer separato: serve a provare la cattura da un processo console, che e' la
    # stessa strada che usano l'engine e explorer.exe.
    writer_src = os.path.join(REPO_ROOT, "ci", "odswriter.cpp")
    if os.path.isfile(writer_src):
        subprocess.run([clang_exe, "-O2", "-municode", writer_src, "-o",
                        os.path.join(REPO_ROOT, "ci", "odswriter.exe")],
                       cwd=compiler_dir, check=False)
    return out_exe


def compile_mod_dll(wh: dict, meta: dict, mod_path: str, dll_out_path: str) -> tuple[bool, str]:
    os.makedirs(os.path.dirname(dll_out_path), exist_ok=True)
    windhawk_lib = os.path.join(wh["engine_dir"], "64", "windhawk.lib")
    wh_ver_hex = version_to_hex(wh["engine_ver"])

    mod_id_esc = meta["id"].replace("\\", "\\\\").replace('"', '\\"')
    ver_esc = meta["version"].replace("\\", "\\\\").replace('"', '\\"')

    args = [
        wh["clang_exe"],
        "-std=c++23",
        "-O2",
        "-ffp-exception-behavior=maytrap",
        "-mguard=cf-nochecks",
        "-shared",
        "-DUNICODE",
        "-D_UNICODE",
        "-Wno-unneeded-internal-declaration",
        "-Wno-deprecated-declarations",
        "-DWINVER=0x0A00",
        "-D_WIN32_WINNT=0x0A00",
        "-D_WIN32_IE=0x0A00",
        "-DNTDDI_VERSION=0x0A000008",
        "-D__USE_MINGW_ANSI_STDIO=0",
        "-DWH_MOD",
        f'-DWH_MOD_ID=L"{mod_id_esc}"',
        f'-DWH_MOD_VERSION=L"{ver_esc}"',
        f"-DWH_WINDHAWK_VERSION={wh_ver_hex}",
        windhawk_lib,
        "-x",
        "c++",
        os.path.abspath(mod_path),
        "-include",
        "windhawk_api.h",
        "-target",
        "x86_64-w64-mingw32",
        "-Wl,--export-all-symbols",
        "-o",
        dll_out_path,
    ]
    args.extend(split_compiler_options(meta["compilerOptions"]))

    log(f"Compiling {mod_path} -> {os.path.basename(dll_out_path)} ...")
    proc = subprocess.run(args, cwd=wh["compiler_dir"], capture_output=True, text=True, encoding="utf-8", errors="replace")
    combined = (proc.stdout + "\n" + proc.stderr).strip()
    ok = (proc.returncode == 0) and os.path.isfile(dll_out_path)
    return ok, combined



# --------------------------------------------------------------------------------------
# Engine di Windhawk: registro, servizio e log
# --------------------------------------------------------------------------------------
WH_REG_ROOT = r"HKLM\SOFTWARE\Windhawk"
WH_REG_MODS = WH_REG_ROOT + r"\Engine\Mods"
WH_REG_SETTINGS = WH_REG_ROOT + r"\Settings"


def _reg(*args) -> tuple[int, str]:
    r = subprocess.run(["reg", *args], capture_output=True, text=True, errors="replace")
    return r.returncode, (r.stdout or "") + (r.stderr or "")


def write_engine_registry(wh: dict, meta: dict, dll_name: str, dll_out_path: str) -> None:
    """Registra la mod nel registro dell'engine: senza questa chiave la mod non viene caricata."""
    mod_id = meta["id"]
    settings = {k: str(v) for k, v in (meta.get("defaultSettings") or {}).items()}
    values = {
        "LibraryFileName": dll_name,
        "Version": meta["version"],
        "Disabled": "0",
        "LoggingEnabled": "1",
        "DebugLoggingEnabled": "1",
    }
    if meta.get("include"):
        values["Include"] = ";".join(meta["include"])
    if meta.get("exclude"):
        values["Exclude"] = ";".join(meta["exclude"])
    if meta.get("architecture"):
        values["Architecture"] = ";".join(meta["architecture"])

    _reg("add", WH_REG_ROOT, "/f")
    _reg("add", WH_REG_MODS, "/f")
    key = WH_REG_MODS + "\\" + mod_id
    _reg("add", key, "/f")
    for name, value in values.items():
        _reg("add", key, "/v", name, "/t", "REG_SZ", "/d", value, "/f")
    # La mod compiled va dove l'engine la cerca: Data\Engine\Mods\64.
    _reg("add", key + r"\Settings", "/f")
    for name, value in settings.items():
        _reg("add", key + r"\Settings", "/v", name, "/t", "REG_SZ", "/d", value, "/f")
    log(f"Registry: {key} -> {values}")
    # La DLL va dove l'engine la cerca. Il nome della sottocartella cambia fra le
    # versioni ("64", "x86-64", "amd64"), quindi si copia in ognuna; se origine e
    # destinazione coincidono si salta (copiare un file su se stesso da WinError 32).
    import shutil

    for arch_dir in ("64", "x86-64", "amd64"):
        target_dir = os.path.join(wh["engine_appdata"], "Mods", arch_dir)
        os.makedirs(target_dir, exist_ok=True)
        target = os.path.join(target_dir, dll_name)
        if os.path.abspath(target) == os.path.abspath(dll_out_path):
            continue
        try:
            shutil.copy2(dll_out_path, target)
        except Exception as exc:  # noqa: BLE001
            log(f"Copy to {arch_dir} failed: {exc}")


def remove_engine_registry(meta: dict) -> None:
    _reg("delete", WH_REG_MODS + "\\" + meta["id"], "/f")


def dump_engine_ini(wh: dict) -> None:
    """Salva engine.ini e settings.ini nei risultati: servono a capire come e' configurato l'engine."""
    for name in ("engine.ini", "settings.ini"):
        src = os.path.join(wh["engine_appdata"], name)
        if os.path.isfile(src):
            try:
                with open(src, "rb") as fh:
                    raw = fh.read()
                text = raw.decode("utf-16-le" if raw.startswith(b"\xff\xfe") else "utf-8", "replace")
                with open(os.path.join(RESULTS_DIR, f"engine-{name}"), "w", encoding="utf-8") as out:
                    out.write(text)
            except Exception as exc:  # noqa: BLE001
                log(f"Could not dump {name}: {exc}")


def install_windhawk_standard() -> dict | None:
    r"""Installazione standard (senza /PORTABLE): e' l'unica che registra il servizio,
    le chiavi HKLM\SOFTWARE\Windhawk e la cartella dati come fa l'utente normale.
    La modalita' portatile invece lascia tutto a carico di chi la usa (noi), e l'engine
    avviato a mano come servizio non carica le mod."""
    setup = WINDHAWK_INSTALLER_CACHE
    if WINDHAWK_VERSION:
        # La cache del workflow e' la 1.7.3 e la chiave non dipende dalla versione: se
        # serve un'altra versione va scaricata, altrimenti si installa quella vecchia.
        versioned = os.path.join(os.path.dirname(WINDHAWK_INSTALLER_CACHE),
                                 f"windhawk_setup_{WINDHAWK_VERSION}.exe")
        if not os.path.isfile(versioned):
            url = ("https://github.com/ramensoftware/windhawk/releases/download/"
                   f"{WINDHAWK_VERSION}/windhawk_setup.exe")
            try:
                log(f"Downloading {url} ...")
                urllib.request.urlretrieve(url, versioned)
            except Exception as exc:  # noqa: BLE001
                log(f"Download failed ({exc}); using the cached installer")
                versioned = setup
        setup = versioned
    if not os.path.isfile(setup):
        return None
    # Dalla 2.0.0 il compilatore e' un componente separato: senza /DEVTOOLS il CLI c'e'
    # ma non puo' compilare nulla.
    args = [setup, "/S"]
    if (WINDHAWK_VERSION or "").startswith("2."):
        args.append("/DEVTOOLS")
    log(f"Running the standard installer (no /PORTABLE): {' '.join(args[1:])} ...")
    r = subprocess.run(args, capture_output=True, text=True, errors="replace")
    log(f"installer rc={r.returncode}")
    time.sleep(8)
    # La cartella dati dell'installazione standard e' %ProgramData%\Windhawk
    roots = [
        os.path.join(os.environ.get("ProgramData", r"C:\ProgramData"), "Windhawk"),
        os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Windhawk"),
    ]
    for root in roots:
        if os.path.isdir(root):
            log(f"Found {root}: {sorted(os.listdir(root))[:15]}")
    log(f"Service: {service_state()[:300]}")
    program_files = os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Windhawk")
    program_data = os.path.join(os.environ.get("ProgramData", r"C:\ProgramData"), "Windhawk")
    if not os.path.isfile(os.path.join(program_files, "windhawk.exe")):
        return None
    engines = sorted(glob.glob(os.path.join(program_files, "Engine", "*")))
    return {
        "windhawk_dir": program_files,
        "windhawk_exe": os.path.join(program_files, "windhawk.exe"),
        "engine_dir": engines[-1] if engines else os.path.join(program_files, "Engine"),
        "engine_appdata": os.path.join(program_data, "Engine"),
        "engine_ver": os.path.basename(engines[-1]) if engines else "",
        "clang_exe": os.path.join(program_files, "Compiler", "bin", "clang++.exe"),
        "compiler_dir": os.path.join(program_files, "Compiler", "bin"),
        "installed": True,
    }


def enable_engine_logging(wh: dict) -> None:
    """LoggingVerbosity=2 serve a vedere cosa fa l'engine.

    Attenzione: il valore va scritto dove l'engine lo legge. Un'installazione
    portatile lo prende da AppData\\Engine\\settings.ini, una standard dal registro
    (HKLM\\SOFTWARE\\Windhawk\\Engine\\Settings). Scrivendolo solo nell'ini, come
    facevo prima, l'engine standard restava muto.
    """
    path = os.path.join(wh["engine_appdata"], "settings.ini")
    if os.path.isfile(path):
        try:
            with open(path, "rb") as fh:
                raw = fh.read()
            utf16 = raw.startswith(b"\xff\xfe")
            text = raw.decode("utf-16-le" if utf16 else "utf-8", "replace")
            if "LoggingVerbosity=" in text:
                text = re.sub(r"LoggingVerbosity=\d*", "LoggingVerbosity=2", text)
            else:
                text = text.replace("[Settings]", "[Settings]\r\nLoggingVerbosity=2", 1)
            with open(path, "wb") as fh:
                fh.write(text.encode("utf-16-le") if utf16 else text.encode("utf-8"))
            log(f"LoggingVerbosity=2 written to {path}")
        except Exception as exc:  # noqa: BLE001
            log(f"Could not write the engine ini: {exc}")

    # Il valore che l'engine legge sta nelle impostazioni dell'applicazione, cioe' in
    # HKLM\SOFTWARE\Windhawk\Settings: scriverlo sotto Engine\Settings non lo cambiava.
    for key in (WH_REG_ROOT + r"\Settings", WH_REG_ROOT + r"\Engine\Settings"):
        rc, out = _reg("add", key, "/v", "LoggingVerbosity", "/t", "REG_DWORD", "/d", "2", "/f")
        log(f"Registry {key} LoggingVerbosity=2: rc={rc} {out.strip()[:100]}")
    for key in (WH_REG_ROOT + r"\Settings",):
        rc, out = _reg("query", key)
        for line in (out or "").splitlines():
            if "REG_" in line:
                log("  " + line.strip()[:160])


def restart_engine_service(timeout: float = 40.0) -> bool:
    """L'engine legge la lista delle mod all'avvio: senza riavvio la mod scritta nel
    registro dopo l'installazione non viene mai vista."""
    for args in (["sc", "stop", "Windhawk"], ["sc", "start", "Windhawk"]):
        r = subprocess.run(args, capture_output=True, text=True, errors="replace")
        log(f"{' '.join(args)} -> rc={r.returncode} {(r.stdout or '').strip()[:120]}")
        time.sleep(5)
    deadline = time.time() + timeout
    while time.time() < deadline:
        if "RUNNING" in service_state():
            log("Engine service is RUNNING after the restart")
            return True
        time.sleep(3)
    log(f"Service did not reach RUNNING: {service_state()[:300]}")
    return False


def read_engine_log_lines(wh: dict, minutes: int = 10) -> list[str]:
    """Le righe di log dell'engine e delle mod, lette da dove finiscono davvero.

    Wh_Log e i messaggi dell'engine vanno su OutputDebugString con il prefisso "Wh_",
    che finisce nel DebugView per-utente: un file \\%TEMP\\Windhawk.wh.debug.txt nello
    stesso profilo in cui gira explorer.exe. E' l'unico modo per sapere, per esempio, se
    SetWindowsHookExW(WH_MOUSE_LL) e' fallito: la mod lo scrive, ma su un altro canale.
    """
    candidates = [
        os.path.join(os.environ.get("TEMP", ""), "Windhawk.wh.debug.txt"),
        os.path.join(os.environ.get("USERPROFILE", ""), "AppData", "Local", "Temp",
                     "Windhawk.wh.debug.txt"),
        r"C:\Windows\Temp\Windhawk.wh.debug.txt",
        os.path.join(wh["engine_appdata"], "Windhawk.wh.debug.txt"),
    ]
    # Se il nome del file cambia fra versioni, si cerca per estensione nelle cartelle
    # temporanee invece di scommettere su un nome.
    for folder in {os.environ.get("TEMP", ""),
                   os.path.join(os.environ.get("USERPROFILE", ""), "AppData", "Local", "Temp"),
                   r"C:\Windows\Temp", wh["engine_appdata"]}:
        if folder and os.path.isdir(folder):
            try:
                for name in os.listdir(folder):
                    if name.lower().startswith("windhawk") and name.lower().endswith(".txt"):
                        candidates.append(os.path.join(folder, name))
            except Exception:  # noqa: BLE001
                pass
    seen = set()
    candidates = [c for c in candidates if c and not (c in seen or seen.add(c))]
    lines: list[str] = []
    for path in candidates:
        if not path or not os.path.isfile(path):
            continue
        try:
            with open(path, "r", encoding="utf-8", errors="replace") as fh:
                content = fh.readlines()
        except Exception as exc:  # noqa: BLE001
            log(f"Could not read {path}: {exc}")
            continue
        log(f"--- {path}: {len(content)} lines ---")
        lines = [line.rstrip() for line in content if line.strip()]
        break
    else:
        log("No Windhawk.wh.debug.txt found: mod and engine logging is off")
        return []

    interesting = [
        line for line in lines
        if any(key in line for key in ("Hook", "hook", "install", "fail", "Fail", "Err",
                                       "error", "Init", "start", "Start", "edge", "Edge"))
    ]
    for line in interesting[-40:]:
        log("  " + line[:220])
    return lines


def dump_mod_state(wh: dict, pid: int, meta: dict) -> dict:
    """Le tre domande che contano: la mod e' nel registro, i file sono al loro posto,
    e soprattutto la DLL e' dentro explorer.exe? Se la DLL non e' caricata il problema
    e' l'iniezione; se e' caricata ma non ci sono finestre il problema e' la mod."""
    state = {"registry": {}, "files": [], "loaded_modules": [], "target_pid": pid}
    for name in ("LibraryFileName", "Version", "Disabled", "Include", "Architecture"):
        rc, out = _reg("query", WH_REG_MODS + "\\" + meta["id"], "/v", name)
        state["registry"][name] = (out.strip().splitlines()[-1].strip() if rc == 0 and out.strip() else "(missing)")
    for root, dirs, files in os.walk(os.path.join(wh["engine_appdata"])):
        depth = root[len(wh["engine_appdata"]):].count(os.sep)
        dirs[:] = [] if depth > 2 else dirs
        for name in files:
            state["files"].append(os.path.join(root, name).replace(wh["engine_appdata"], "<EA>"))
    if pid:
        # Il percorso completo conta piu' del nome: due installazioni di Windhawk
        # (portatile in C:\Windhawk e standard in Program Files) hanno entrambe una
        # windhawk.dll, e ognuna legge le mod da un posto diverso.
        ps = (
            "$p = Get-Process -Id %d -ErrorAction SilentlyContinue;"
            "if ($p) { $p.Modules | ForEach-Object { $_.FileName } }" % pid
        )
        r = subprocess.run(["powershell", "-NoProfile", "-Command", ps],
                           capture_output=True, text=True, errors="replace")
        mods = [line.strip() for line in (r.stdout or "").splitlines() if line.strip()]
        state["loaded_modules"] = mods
        state["windhawk_dll"] = [m for m in mods if m.lower().endswith("windhawk.dll")]
        state["mod_dll_loaded"] = any(meta["id"] in m.lower() or "charms" in m.lower() for m in mods)
        log(f"explorer.exe has {len(mods)} modules; mod DLL loaded: {state['mod_dll_loaded']}")
        log(f"Injected engine: {state.get('windhawk_dll')}")
        if not state["mod_dll_loaded"]:
            log("Modules seen: " + ", ".join(sorted(os.path.basename(m) for m in mods)[:40]))
    for name in sorted(state["files"]):
        log(f"  <EA>{name.replace('<EA>', '')}")

    # ModsWritable e' il canale con cui l'engine comunica l'esito alle mod: qui dentro
    # c'e' il motivo per cui la DLL non e' finita nel processo.
    writable = os.path.join(wh["engine_appdata"], "ModsWritable")
    for root, _dirs, files in os.walk(writable):
        for name in files:
            path = os.path.join(root, name)
            if os.path.isfile(path) and os.path.basename(root) != "mod-status":
                try:
                    with open(path, "rb") as fh:
                        raw = fh.read(4000)
                    text = raw.decode("utf-16-le" if raw.startswith(b"\xff\xfe") else "utf-8", "replace")
                except Exception as exc:  # noqa: BLE001
                    text = f"(unreadable: {exc})"
                log(f"--- ModsWritable/{name} ---")
                log(text[:1000])
                state.setdefault("writable", {})[name] = text[:2000]
        if root.endswith("mod-status"):
            for name in files:
                path = os.path.join(root, name)
                try:
                    with open(path, "rb") as fh:
                        raw = fh.read(2000)
                    text = raw.decode("utf-16-le" if raw.startswith(b"\xff\xfe") else "utf-8", "replace")
                except Exception as exc:  # noqa: BLE001
                    text = f"(unreadable: {exc})"
                log(f"--- mod-status/{name} ---")
                log(text[:800])
                state.setdefault("mod_status", {})[name] = text[:2000]
    log(f"Registry now: {state['registry']}")
    return state


def windhawk_processes() -> list[dict]:
    """Quali processi Windhawk girano, in che sessione e con quali argomenti.

    L'iniezione non la fa il servizio: la fa il daemon `-tray-only` che il servizio
    lancia nella sessione dell'utente con WTSQueryUserToken. Se quella chiamata
    fallisce non c'e' nessun daemon e nessuna mod puo' essere caricata."""
    ps = (
        "Get-CimInstance Win32_Process -Filter \"Name='windhawk.exe'\" | "
        "Select-Object ProcessId,SessionId,CommandLine | ConvertTo-Json -Compress"
    )
    r = subprocess.run(["powershell", "-NoProfile", "-Command", ps],
                       capture_output=True, text=True, errors="replace")
    out = (r.stdout or "").strip()
    if not out:
        return []
    try:
        data = json.loads(out)
    except json.JSONDecodeError:
        return [{"raw": out[:400]}]
    if isinstance(data, dict):
        data = [data]
    return data


def ensure_tray_daemon(wh: dict) -> dict:
    """Se in questa sessione non gira il daemon, avvialo: e' lui che inietta."""
    procs = windhawk_processes()
    log(f"windhawk.exe processes: {procs}")
    has_daemon = any("-tray-only" in (p.get("CommandLine") or "") for p in procs)
    if has_daemon:
        log("The session daemon is already running")
        return {"launched": False, "processes": procs}

    exe = wh["windhawk_exe"]
    log(f"No daemon in this session: launching {exe} -tray-only")
    try:
        subprocess.Popen([exe, "-tray-only"], cwd=os.path.dirname(exe))
    except Exception as exc:  # noqa: BLE001
        log(f"Could not launch the daemon: {exc}")
        return {"launched": False, "processes": procs, "error": str(exc)}
    time.sleep(12)
    procs = windhawk_processes()
    log(f"windhawk.exe processes now: {procs}")
    return {"launched": True, "processes": procs}


def _coerce_setting(value):
    """Le scene scrivono i valori come stringhe ("1", "200"): il CLI vuole i tipi veri."""
    if isinstance(value, bool):
        return value
    if isinstance(value, int):
        return value
    text = str(value).strip()
    if text.lower() in ("true", "false"):
        return text.lower() == "true"
    try:
        return int(text)
    except ValueError:
        return text


def install_mod_with_cli(wh: dict, mod_path: str, mod_id: str = "",
                         settings: dict | None = None) -> bool:
    """Installa la mod con windhawk-cli, la via ufficiale (dalla 2.0.0).

    Il CLI fa tutto quello che prima cercavo di imitare a mano: compila, mette la DLL
    dove l'engine la cerca, scrive la configurazione e abilita la mod. Se c'e', e' lui
    che deve installarla.
    """
    candidates = sorted(
        set(
            glob.glob(os.path.join(wh["windhawk_dir"], "**", "windhawk-cli.exe"), recursive=True)
            + glob.glob(os.path.join(wh["windhawk_dir"], "**", "windhawk-cli*.exe"), recursive=True)
        )
    )
    if not candidates:
        log("windhawk-cli.exe not found in this installation")
        return False
    cli = candidates[0]
    log(f"Using {cli}")
    # Il CLI nomina le mod installate da file "local@<id>": l'id e' quello dichiarato
    # nell'@id del sorgente, non il nome del file.
    mod_id = "local@" + (mod_id or os.path.basename(mod_path).split(".wh.cpp")[0])

    for args in (
        ["--json", "--arch", "x64", "mod", "install", "--file", mod_path],
        ["--json", "mod", "install", "--file", mod_path],
        ["-y", "mod", "install", "--file", mod_path],
    ):
        r = subprocess.run([cli, *args], capture_output=True, text=True,
                           errors="replace", cwd=wh["windhawk_dir"])
        out = ((r.stdout or "") + (r.stderr or "")).strip()
        log(f"windhawk-cli {' '.join(args)} -> rc={r.returncode}")
        if out:
            log(out[-2500:])
        with open(os.path.join(RESULTS_DIR, "windhawk-cli.log"), "a", encoding="utf-8") as f:
            f.write(f"$ windhawk-cli {' '.join(args)}\nrc={r.returncode}\n{out}\n\n")
        if r.returncode == 0:
            # Log e debug log sono campi di configurazione della mod, non impostazioni:
            # senza di loro Wh_Log non scrive niente e il file Windhawk.wh.debug.txt (dove
            # la mod dice se gli hook sono partiti) non viene creato.
            for field in ("loggingEnabled", "debugLoggingEnabled"):
                rr = subprocess.run([cli, "mod", "config", "set", mod_id, field, "true"],
                                    capture_output=True, text=True, errors="replace",
                                    cwd=wh["windhawk_dir"])
                log(f"windhawk-cli mod config set {field} true -> rc={rr.returncode} "
                    f"{((rr.stdout or '') + (rr.stderr or '')).strip()[:300]}")
            rc_conf = subprocess.run([cli, "--json", "mod", "config", "get", mod_id],
                                     capture_output=True, text=True, errors="replace",
                                     cwd=wh["windhawk_dir"])
            log(f"mod config: {((rc_conf.stdout or '') + (rc_conf.stderr or '')).strip()[:900]}")
            # Le impostazioni dello scenario vanno scritte con il CLI: scrivendo a mano
            # ini o registro la mod resta sui valori di default, e la scena non prova
            # quello che dice di provare. "settings write" prende un oggetto JSON.
            if settings:
                # "write" sostituisce l'intero oggetto: le chiavi non nominate vengono
                # rimosse. Si parte quindi dalle impostazioni correnti e si sovrascrive
                # solo quello che la scena chiede.
                base: dict = {}
                rg0 = subprocess.run([cli, "--json", "mod", "settings", "get", mod_id],
                                     capture_output=True, text=True, errors="replace",
                                     cwd=wh["windhawk_dir"])
                try:
                    base = json.loads(rg0.stdout)["data"]["settings"]
                except Exception:  # noqa: BLE001
                    base = {}
                merged = dict(base)
                for key, value in settings.items():
                    if key not in base:
                        log(f"Scenario setting '{key}' is not a declared setting of the mod: ignored")
                        continue
                    merged[key] = _coerce_setting(value)
                payload = json.dumps(merged)
                rw = subprocess.run([cli, "--json", "mod", "settings", "write", mod_id, "-"],
                                    input=payload, capture_output=True, text=True,
                                    errors="replace", cwd=wh["windhawk_dir"])
                log(f"windhawk-cli mod settings write -> rc={rw.returncode} "
                    f"{((rw.stdout or '') + (rw.stderr or '')).strip()[:600]}")
            rg = subprocess.run([cli, "--json", "mod", "settings", "get", mod_id],
                                capture_output=True, text=True, errors="replace",
                                cwd=wh["windhawk_dir"])
            log(f"mod settings: {((rg.stdout or '') + (rg.stderr or '')).strip()[:1500]}")
            with open(os.path.join(RESULTS_DIR, "mod-settings.json"), "w", encoding="utf-8") as f:
                f.write((rg.stdout or "") + "\n")

            # La prova che conta: il CLI elenca la mod come installata e abilitata.
            r2 = subprocess.run([cli, "--json", "mod", "list"], capture_output=True,
                                text=True, errors="replace", cwd=wh["windhawk_dir"])
            listing = ((r2.stdout or "") + (r2.stderr or "")).strip()
            log(f"windhawk-cli mod list -> rc={r2.returncode} {listing[:800]}")
            with open(os.path.join(RESULTS_DIR, "windhawk-cli.log"), "a", encoding="utf-8") as f:
                f.write(f"$ windhawk-cli --json mod list\nrc={r2.returncode}\n{listing}\n")
            return True
    return False


def dump_install_layout(wh: dict) -> dict:
    """Fotografia dell'installazione: quali eseguibili ci sono, dove sta l'engine, che
    dice il registro. Serve a smettere di indovinare come si carica una mod."""
    layout = {"dirs": {}, "exes": [], "registry": {}, "service": service_state()[:400]}
    root_dir = wh["windhawk_dir"]
    for root, dirs, files in os.walk(root_dir):
        depth = root[len(root_dir):].count(os.sep)
        if depth > 2:
            dirs[:] = []
            continue
        layout["dirs"][root.replace(root_dir, "<WH>")] = sorted(files)[:25]
        for name in files:
            if name.lower().endswith(".exe"):
                layout["exes"].append(os.path.join(root, name).replace(root_dir, "<WH>"))
    for key in (WH_REG_ROOT, WH_REG_ROOT + r"\Engine",
                WH_REG_ROOT + r"\Engine\Mods", WH_REG_ROOT + r"\UI"):
        rc, out = _reg("query", key, "/s")
        layout["registry"][key] = ("\n".join(out.splitlines()[:40]) if rc == 0 else "(missing)")
    return layout


def service_state(name: str = "Windhawk") -> str:
    r = subprocess.run(["sc", "query", name], capture_output=True, text=True, errors="replace")
    return (r.stdout or r.stderr or "").strip()


def install_service(wh: dict) -> bool:
    """L'installer /PORTABLE non registra il servizio: senza servizio l'engine non parte
    (-service-start torna 1060, "servizio inesistente"). Lo si crea a mano e lo si avvia."""
    exe = wh["windhawk_exe"]
    state = service_state()
    log(f"Service state before: {state[:200]}")
    if "1060" not in state:
        # Il servizio esiste gia': ricrearlo lo riporterebbe alla copia sbagliata di
        # windhawk.exe (era esattamente il bug che teneva la mod fuori da explorer).
        subprocess.run(["sc", "start", "Windhawk"], capture_output=True)
        time.sleep(8)
        log(f"Service state after start: {service_state()[:200]}")
        running = "RUNNING" in service_state()
        if running:
            ensure_tray_daemon(wh)
        return running
    subprocess.run(["sc", "stop", "Windhawk"], capture_output=True)
    r = subprocess.run(
        ["sc", "create", "Windhawk", "binPath=", f'"{exe}" -service', "start=", "auto",
         "DisplayName=", "Windhawk"],
        capture_output=True, text=True, errors="replace")
    log(f"sc create: rc={r.returncode} {(r.stdout or '').strip()} {(r.stderr or '').strip()}")
    r = subprocess.run(["sc", "start", "Windhawk"], capture_output=True, text=True, errors="replace")
    log(f"sc start: rc={r.returncode} {(r.stdout or '').strip()} {(r.stderr or '').strip()}")
    time.sleep(8)
    log(f"Service state after: {service_state()[:300]}")
    return "RUNNING" in service_state()


def start_engine(wh: dict) -> None:
    """Avvia l'engine di Windhawk come fa l'installer, non con -tray-only."""
    exe = wh["windhawk_exe"]
    if install_service(wh):
        log("Engine service is running")
        return
    for args in (["-service-start"], ["-tray-only"]):
        log(f"windhawk.exe {' '.join(args)}")
        proc = subprocess.Popen([exe, *args], cwd=WINDHAWK_DIR,
                                stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        time.sleep(6)
        if proc.poll() is None:
            log(f"Windhawk still running with {' '.join(args)}")
            break
        log(f"windhawk.exe {' '.join(args)} exited with {proc.returncode}")


def collect_engine_logs(wh: dict) -> str:
    """L'engine scrive i log su disco: sono la fonte vera, OutputDebugString non basta."""
    chunks = []
    roots = [wh["engine_appdata"], WINDHAWK_DIR, os.path.join(WINDHAWK_DIR, "Data")]
    for root in roots:
        for pattern in ("**/*.log", "**/log/*", "**/logs/*"):
            for path in glob.glob(os.path.join(root, pattern), recursive=True):
                if not os.path.isfile(path):
                    continue
                try:
                    with open(path, "rb") as fh:
                        raw = fh.read()
                    text = raw.decode("utf-16-le" if raw.startswith(b"\xff\xfe") else "utf-8", "replace")
                except Exception:  # noqa: BLE001
                    continue
                tail = "\n".join(text.splitlines()[-200:])
                chunks.append(f"===== {path} =====\n{tail}")
    return "\n\n".join(chunks)



# --------------------------------------------------------------------------------------
# Log dell'engine: sono nel Debug Output, non su disco
# --------------------------------------------------------------------------------------
def ods_mark(text: str) -> None:
    """Scrive un messaggio su OutputDebugString: serve a verificare che la cattura veda."""
    try:
        ctypes.windll.user32.OutputDebugStringW(text)
    except Exception as exc:  # noqa: BLE001
        log(f"OutputDebugString failed: {exc}")


def read_debug_log_tail(path: str, marker: str = "=== ENGINE LOG ===") -> str:
    """Estrae la sezione dei log dell'engine dal file scritto da dbgcapture."""
    if not os.path.isfile(path):
        return ""
    with open(path, "r", encoding="utf-8", errors="replace") as fh:
        text = fh.read()
    pos = text.find(marker)
    return text[pos + len(marker):] if pos >= 0 else text


def classify_engine_log(text: str) -> dict:
    """Riconosce gli indizi che contano: mod caricata, hook applicati, errori."""
    low = (text or "").lower()
    return {
        "mod_loaded": "windhawk v" in low and "mod id:" in low,
        "hooks_applied": "applying hooks" in low,
        "symbols_found": "found " in low,
        "errors": [line.strip() for line in (text or "").splitlines()
                   if "error" in line.lower() or "failed" in line.lower()][:10],
        "characters": len(text or ""),
    }

def restart_explorer_single(timeout: float = 40.0) -> list[int]:
    """Riavvia Explorer e restituisce i PID presenti.

    Nota: una mod "tool" (come questa) rilancia explorer.exe con -tool-mod <id> e tiene
    li' la sua UI, quindi DUE explorer.exe sono il comportamento normale. Non vanno
    ridotti a uno: chiudendo quello della tool mod si chiude la barra.
    """
    subprocess.run(["taskkill", "/F", "/IM", "explorer.exe"], capture_output=True)
    deadline = time.time() + timeout
    while time.time() < deadline:
        if not explorer_pids():
            break
        time.sleep(1.0)
    log(f"explorer.exe after the kill: {explorer_pids()}")

    subprocess.Popen(["explorer.exe"])
    time.sleep(8.0)
    pids = explorer_pids()
    log(f"explorer.exe running now: {pids}")
    return pids


def probe_thread_apartment() -> str:
    """In che apartment vive il thread che parla con Explorer (il test gira in un altro)."""
    try:
        hr = ctypes.windll.ole32.CoGetApartmentType  # noqa: B018  (esiste solo su Win8+)
    except AttributeError:
        return "CoGetApartmentType non disponibile"
    apt = ctypes.c_int(-1)
    qual = ctypes.c_int(-1)
    hr = ctypes.windll.ole32.CoGetApartmentType(ctypes.byref(apt), ctypes.byref(qual))
    return f"hr=0x{hr & 0xffffffff:08x} apartment={apt.value} qualifier={qual.value}"


def processes_with_command(command: str, image: str | None = None) -> list[dict]:
    """I processi la cui riga di comando contiene una stringa data (es. "-tool-mod").

    Due trappole, entrambe gia' costate un falso negativo: la query PowerShell ha lei
    stessa la stringa cercata nella propria riga di comando (quindi si trova da sola), e
    chiunque altro possa citarla. Si escludono il processo corrente, la shell che esegue la
    query e - quando si sa quale host si cerca - tutto cio' che non e' quell'immagine.
    """
    ps = (
        "Get-CimInstance Win32_Process | Where-Object { $_.CommandLine -like "
        f"'*{command}*' }} | "
        "Select-Object ProcessId,Name,CommandLine | ConvertTo-Json -Compress"
    )
    r = subprocess.run(["powershell", "-NoProfile", "-Command", ps],
                       capture_output=True, text=True, errors="replace")
    out = (r.stdout or "").strip()
    if not out:
        return []
    try:
        data = json.loads(out)
    except json.JSONDecodeError:
        return []
    procs = data if isinstance(data, list) else [data]
    kept = []
    for proc in procs:
        name = str(proc.get("Name", "")).lower()
        if name in ("powershell.exe", "pwsh.exe", "conhost.exe", "windbg.exe"):
            continue
        if image and name != image.lower():
            continue
        kept.append(proc)
    return kept


def wait_for_target_process(meta: dict, timeout: float = 40.0) -> list[int]:
    """Aspetta che i processi target (explorer.exe) esistano, e ne restituisce i PID."""
    targets = [t for t in (meta.get("include") or []) if not t.startswith("*")]
    if not targets:
        return []
    deadline = time.time() + timeout
    found: list[int] = []
    while time.time() < deadline:
        pids = subprocess.run(["tasklist", "/FO", "CSV", "/NH"], capture_output=True,
                              text=True, errors="replace").stdout
        found = []
        for line in pids.splitlines():
            parts = [p.strip('"') for p in line.split('","')]
            if len(parts) >= 2 and parts[0].lower() in targets:
                try:
                    found.append(int(parts[1]))
                except ValueError:
                    pass
        if found:
            return found
        time.sleep(2)
    return found


def write_portable_mod_ini(wh: dict, meta: dict, dll_name: str, overrides: dict) -> str:
    appdata = wh["engine_appdata"]
    mods_dir = os.path.join(appdata, "Mods")
    os.makedirs(mods_dir, exist_ok=True)

    # Enable verbose engine logging in settings.ini
    eng_settings_ini = os.path.join(appdata, "settings.ini")
    with open(eng_settings_ini, "w", encoding="utf-8") as f:
        f.write("[Settings]\nLoggingVerbosity=2\n")

    merged_settings = dict(meta["defaultSettings"])
    for k, v in (overrides or {}).items():
        if isinstance(v, bool):
            merged_settings[k] = "1" if v else "0"
        else:
            merged_settings[k] = str(v)

    ini_path = os.path.join(mods_dir, f"{meta['id']}.ini")
    lines = [
        "[Mod]",
        f"LibraryFileName={dll_name}",
        "Disabled=0",
        "LoggingEnabled=1",
        "DebugLoggingEnabled=1",
        f"Architecture={'|'.join(meta['architecture'])}",
        f"Include={'|'.join(meta['include'])}",
        f"Exclude={'|'.join(meta['exclude'])}",
        f"Version={meta['version']}",
        f"SettingsChangeTime={int(time.time())}",
        "",
        "[Settings]",
    ]
    for k, v in merged_settings.items():
        lines.append(f"{k}={v}")

    with open(ini_path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    return ini_path


IGNORED_CRASH_PROVIDERS = ("Microsoft-Windows-LoadPerf", "WmiApRpl")


def query_recent_crashes(since_dt: datetime.datetime, ignored: tuple = IGNORED_CRASH_PROVIDERS) -> str:
    iso = since_dt.strftime("%Y-%m-%dT%H:%M:%S")
    ps = f"""
$start = [datetime]::Parse('{iso}')
$events = Get-WinEvent -FilterHashtable @{{LogName='Application'; Id=@(1000,1001,1002); StartTime=$start}} -ErrorAction SilentlyContinue
$ignored = @({ignored})
if ($events) {{
    $events = $events | Where-Object {{ $ignored -notcontains $_.ProviderName }}
    $events | Select-Object TimeCreated, Id, ProviderName, Message | Format-List | Out-String -Width 200
}}
"""
    ps = ps.replace("{ignored}", ", ".join("'" + p + "'" for p in ignored))
    r = subprocess.run(["powershell", "-NoProfile", "-Command", ps], capture_output=True, text=True)
    return r.stdout.strip()


def run_actions(actions: list[dict], screen_w: int, screen_h: int, screenshots_taken: list[str]) -> None:
    for step in actions:
        kind = step.get("type", "")
        if kind == "wait":
            time.sleep(step.get("ms", 1000) / 1000.0)
        elif kind == "move_taskbar_center":
            mouse_move(screen_w // 2, screen_h - 18)
        elif kind == "move_start_button":
            mouse_move(24, screen_h - 18)
        elif kind == "click_start_button":
            mouse_click(24, screen_h - 18, right=False)
        elif kind == "right_click_taskbar_empty":
            mouse_click(int(screen_w * 0.72), screen_h - 18, right=True)
        elif kind == "right_click_desktop":
            x = int(step.get("x", screen_w // 2))
            y = int(step.get("y", screen_h // 2))
            mouse_click(x, y, right=True)
            time.sleep(float(step.get("waitSeconds", 0.8)))
        elif kind == "invoke_context_menu_item":
            # Invoke the real shell verb via UI Automation, not a fixed menu coordinate.
            item = str(step.get("name", ""))
            escaped = item.replace("'", "''")
            ps = ("Add-Type -AssemblyName UIAutomationClient; "
                  "Add-Type -AssemblyName UIAutomationTypes; "
                  "$n='" + escaped + "'; "
                  "$c=New-Object System.Windows.Automation.PropertyCondition("
                  "[System.Windows.Automation.AutomationElement]::NameProperty,$n); "
                  "$all=[System.Windows.Automation.AutomationElement]::RootElement.FindAll("
                  "[System.Windows.Automation.TreeScope]::Descendants,$c); $ok=$false; "
                  "foreach($e in $all){ if($e.Current.ControlType -eq "
                  "[System.Windows.Automation.ControlType]::MenuItem){ "
                  "try{$e.GetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern).Invoke(); "
                  "$ok=$true; break}catch{} } }; "
                  "if($ok){'UIA_INVOKED='+$n; exit 0}else{'UIA_NOT_FOUND='+$n; exit 2}")
            r = subprocess.run(["powershell", "-NoProfile", "-Command", ps],
                               capture_output=True, text=True, timeout=15)
            log(f"UIA context-menu invoke '{item}': rc={r.returncode} "
                f"stdout={r.stdout.strip()} stderr={r.stderr.strip()[:300]}")
            if r.returncode != 0:
                SCENARIO_ACTION_ERRORS.append(f"Desktop context-menu item not invoked: {item}")
                continue
            time.sleep(float(step.get("waitSeconds", 3)))
            wins = enum_all_windows()
            log(f"Windows after desktop verb '{item}': " +
                json.dumps(wins, ensure_ascii=True)[:6000])
            safe_name = re.sub(r"[^a-z0-9]+", "-", item.lower()).strip("-")
            snap = os.path.join(RESULTS_DIR, f"context-after-{safe_name}.json")
            with open(snap, "w", encoding="utf-8") as fh:
                json.dump(wins, fh, indent=2, ensure_ascii=False)
        elif kind == "move":
            rx = step.get("x", 100)
            ry = step.get("y", 100)
            mouse_move(screen_w + rx if rx < 0 else rx, screen_h + ry if ry < 0 else ry)
        elif kind == "click":
            rx = step.get("x", 100)
            ry = step.get("y", 100)
            mouse_click(
                screen_w + rx if rx < 0 else rx,
                screen_h + ry if ry < 0 else ry,
                right=bool(step.get("right", False)),
            )
        elif kind == "edge_gesture_up":
            # Risale lungo il bordo destro: offset=1 sta DENTRO la striscia di attivazione,
            # offset>=3 ne sta fuori. Serve a provare che la barra non si apra per sbaglio.
            offset = int(step.get("offset", 1))
            step_px = int(step.get("step", 8))
            span = int(step.get("span", 300))
            duration = float(step.get("dragMs", 400))
            x = screen_w - offset
            y = screen_h // 2 + span
            mouse_move(x, y)
            time.sleep(0.25)
            steps = max(1, span // step_px)
            pause = duration / 1000.0 / steps
            while y >= screen_h // 2 - span:
                mouse_move(x, y)
                y -= step_px
                time.sleep(pause)
        elif kind == "edge_hold":
            # Sosta sul bordo destro per ms millisecondi (dentro la striscia).
            offset = int(step.get("offset", 1))
            target = (screen_w - offset, screen_h // 2)
            mouse_move(*target)
            time.sleep(0.15)
            # Il cursore si e' spostato davvero? Se no, l'input sintetico non arriva e
            # nessuna asserzione sull'hover puo' avere senso.
            log(f"Cursor after the move to {target}: {cursor_pos()} (screen {screen_w}x{screen_h})")
            time.sleep(step.get("ms", 900) / 1000.0)
        elif kind == "move_to_right_edge":
            offset = int(step.get("offset", 1))
            mouse_move(screen_w - offset, int(step.get("y", screen_h // 2)))
        elif kind == "key_escape":
            tap_key(0x1B)
        elif kind == "key_combo":
            keys = str(step.get("keys", "")).lower().split("+")
            vk_map = {"win": 0x5B, "ctrl": 0x11, "alt": 0x12, "shift": 0x10,
                      "esc": 0x1B, "c": 0x43, "f4": 0x73}
            for key in keys:
                if key.strip() not in vk_map:
                    log(f"Unknown key in combo: {key}")
                    break
            else:
                press_combo([vk_map[k.strip()] for k in keys])
        elif kind == "screenshot":
            name = step.get("name", f"extra-{len(screenshots_taken)+1}.png")
            out = os.path.join(RESULTS_DIR, name)
            if take_screenshot(out):
                screenshots_taken.append(name)



# --------------------------------------------------------------------------------------
# Validazione: lo scenario dichiara cosa deve succedere, il laboratorio lo verifica
# --------------------------------------------------------------------------------------
def snapshot_state() -> dict:
    """Fotografia oggettiva dello stato: finestre della mod (visibili e nascoste), tray, processi."""
    wins = enum_mod_windows_all()
    visible = [w["class"] for w in wins if w["visible"]]
    every = enum_all_windows()
    return {
        "mod_windows": wins,
        "mod_window_classes": sorted(set(visible)),
        "mod_windows_all_classes": sorted({w["class"] for w in wins}),
        "all_windows": every,
        "tray_windows": [w for w in every if w["class"] in ("Shell_TrayWnd", "Shell_SecondaryTrayWnd")],
        "explorer_pids": explorer_pids(),
    }


def run_scenario(actions: list[dict], screen_w: int, screen_h: int,
                 screenshots_taken: list[str], hooks: dict | None = None) -> list[dict]:
    """Esegue gli step e valuta le asserzioni, restituendo i risultati ordinati."""
    results = []
    for index, step in enumerate(actions):
        kind = step.get("type", "")
        if kind == "assert":
            expect = step.get("expect", "present")
            classes = step.get("classes")
            family = step.get("family")
            state = snapshot_state()
            # "visibility": "visible" (default) guarda solo le finestre mostrate, "any"
            # guarda anche quelle esistenti ma nascoste. Serve per distinguere "la barra
            # non c'e'" da "la barra c'e' ed e' nascosta", che e' il comportamento
            # normale quando e' chiusa.
            scope = step.get("visibility", "visible")
            present = (state["mod_window_classes"] if scope == "visible"
                       else state["mod_windows_all_classes"])
            if family:
                present = sorted({w["class"] for w in windows_of_family(family, state["all_windows"])})
            if classes:
                present = [c for c in present if c in classes]
            if expect == "present":
                ok = bool(present)
            elif expect == "absent":
                ok = not present
            else:  # pragma: no cover - errore di scenario
                raise RuntimeError(f"Unknown expectation: {expect}")
            # Un'asserzione che dipende dall'input sintetico non puo' dire "fallita" se
            # nemmeno il laboratorio riesce a installare gli hook: in quel caso e' "skipped".
            skipped = False
            if not ok and step.get("requiresInputHook"):
                broken = [name for name, info in (hooks or {}).items()
                          if isinstance(info, dict) and not info.get("installed")]
                if len(broken) == 2:
                    skipped = True
                    log(f"ASSERT {step.get('name')}: SKIPPED, the environment refuses "
                        f"low-level input hooks ({broken})")
            entry = {
                "step": index,
                "name": step.get("name", f"assert-{index}"),
                "expect": expect,
                "classes": classes,
                "family": family,
                "visibility": scope,
                "found": present,
                "ok": ok,
                "skipped": skipped,
            }
            results.append(entry)
            log(f"ASSERT {entry['name']}: {expect} {classes or 'any mod window'} "
                f"({scope}) -> {'PASS' if ok else 'FAIL'} (found {present})")
            if not ok and step.get("screenshotOnFailure", True):
                name = step.get("screenshot", f"{index:02d}-failed-{entry['name']}.png")
                if take_screenshot(os.path.join(RESULTS_DIR, name)):
                    screenshots_taken.append(name)
            continue
        run_actions([step], screen_w, screen_h, screenshots_taken)
    return results


def explorer_processes() -> list[dict]:
    """Tutti i processi di nome explorer.exe, senza guardare la riga di comando."""
    ps = ("Get-CimInstance Win32_Process | Where-Object { $_.Name -eq 'explorer.exe' } | "
          "Select-Object ProcessId,Name,CommandLine | ConvertTo-Json -Compress")
    r = subprocess.run(["powershell", "-NoProfile", "-Command", ps],
                       capture_output=True, text=True, errors="replace")
    out = (r.stdout or "").strip()
    if not out:
        return []
    try:
        data = json.loads(out)
    except json.JSONDecodeError:
        return []
    return data if isinstance(data, list) else [data]


# L'ordine di inizializzazione puo' contare: la mod Start aspetta in modo asincrono il
# processo che possiede Shell_TrayWnd, mentre la barra apre un mutex di single-instance e
# crea le sue finestre subito. Se Explorer ricicla la shell, la barra puo' restare a meta'.
explorer_state: list[dict] = []


def note_explorers(stage: str) -> list[dict]:
    procs = explorer_processes()
    for proc in procs:
        log(f"explorer [{stage}] pid={proc.get('ProcessId')} "
            f"cmd={str(proc.get('CommandLine', ''))[:160]}")
    explorer_state.append({"stage": stage, "explorer": procs})
    return procs


def main() -> int:
    os.makedirs(RESULTS_DIR, exist_ok=True)
    for old in glob.glob(os.path.join(RESULTS_DIR, "*")):
        if os.path.isfile(old):
            os.remove(old)

    configured_scenario = os.environ.get("WINDHAWK_SCENARIO", "mods/scenario.json")
    scenario_path = os.path.join(REPO_ROOT, configured_scenario)
    with open(scenario_path, "r", encoding="utf-8") as f:
        scenario = json.load(f)

    mod_rel = scenario.get("modFile", "mods/active_mod.wh.cpp")
    mod_path = os.path.join(REPO_ROOT, mod_rel)
    with open(mod_path, "r", encoding="utf-8", errors="replace") as f:
        source_text = f.read()

    meta = parse_windhawk_mod(source_text)
    log(f"Loaded mod metadata: id={meta['id']} version={meta['version']} include={meta['include']}")

    if os.name != "nt":
        log("Local syntax/parser dry-run on non-Windows completed successfully.")
        print(json.dumps(meta, indent=2))
        return 0

    init_dpi_awareness()
    start_time = datetime.datetime.now()
    ensure_explorer_desktop()
    screen_w, screen_h = get_screen_size()
    os_ver = subprocess.check_output(["cmd", "/c", "ver"], text=True).strip()
    log(f"Interactive desktop ready: {screen_w}x{screen_h} on {os_ver}")

    # L'installazione standard e' quella vera: registra servizio e chiavi HKLM, e dalla
    # 2.0.0 porta anche windhawk-cli.exe. Si prova prima quella, e la portatile resta
    # solo come ripiego (non registra niente e va pilotata a mano).
    wh = install_windhawk_standard()
    if wh:
        log(f"Using the standard installation: {json.dumps(wh)}")
    else:
        log("Standard install unavailable: falling back to the portable build")
        wh = ensure_windhawk_installed()

    layout = dump_install_layout(wh)
    with open(os.path.join(RESULTS_DIR, "install-layout.json"), "w", encoding="utf-8") as f:
        json.dump(layout, f, indent=2)
    log(f"Executables found: {layout['exes']}")
    # Prima di tutto: com'e' configurato il logging dell'applicazione. Wh_Log passa dal
    # logger dell'engine, che sta zitto finche' LoggingVerbosity e' 0.
    rc_v, out_v = _reg("query", WH_REG_ROOT + r"\Settings", "/v", "LoggingVerbosity")
    log(f"App setting LoggingVerbosity: rc={rc_v} "
        f"{(out_v.strip().splitlines()[-1].strip()[:120] if out_v.strip() else '')}")

    # I file di configurazione veri: windhawk.ini dice come si chiama la cartella dei dati,
    # warning.txt dice perche' l'engine non parte (di solito "run the installer first").
    for rel in ("windhawk.ini", os.path.join("AppData", "settings.ini"),
                os.path.join("AppData", "Engine", "settings.ini"),
                os.path.join("AppData", "Engine", "warning.txt")):
        path = os.path.join(WINDHAWK_DIR, rel)
        if os.path.isfile(path):
            with open(path, "rb") as fh:
                raw = fh.read()
            for enc in ("utf-16-le", "utf-8-sig", "utf-8"):
                try:
                    text = raw.decode(enc).lstrip("\ufeff")
                    break
                except UnicodeDecodeError:
                    text = raw.decode("latin-1", "replace")
            log(f"--- {rel} ---")
            log(text[:1200])
            with open(os.path.join(RESULTS_DIR, "cfg-" + rel.replace(os.sep, "_")), "w",
                      encoding="utf-8") as f:
                f.write(text)
    log(f"Engine dir: {wh['engine_dir']}, AppData: {wh['engine_appdata']}")
    dll_name = f"{meta['id']}_{meta['version']}_100001.dll"
    dll_path = os.path.join(wh["engine_appdata"], "Mods", "64", dll_name)

    compile_ok, compile_log = compile_mod_dll(wh, meta, mod_path, dll_path)
    with open(os.path.join(RESULTS_DIR, "compile.log"), "w", encoding="utf-8") as f:
        f.write(compile_log + "\n")

    if not compile_ok:
        log("COMPILATION FAILED! Writing report.md so the AI agent can inspect the compiler errors.")
        report = [
            f"# Windhawk AI Testbench Report — `{meta['id']}`",
            "",
            "- **Status:** ❌ `COMPILE_FAILED`",
            f"- **Timestamp (UTC):** `{datetime.datetime.utcnow().isoformat()}Z`",
            f"- **OS:** `{os_ver}`",
            f"- **Mod file:** `{mod_rel}`",
            "",
            "## Compiler Errors (`clang++`)",
            "```text",
            compile_log[-8000:] if compile_log else "(No compiler output)",
            "```",
        ]
        with open(os.path.join(RESULTS_DIR, "report.md"), "w", encoding="utf-8") as f:
            f.write("\n".join(report) + "\n")
        return 0

    log("Compilation succeeded!")
    dbg_exe = compile_dbgcapture(wh["clang_exe"], wh["compiler_dir"])
    dbg_log_path = os.path.join(RESULTS_DIR, "windhawk-debug.log")

    test_procs = []
    if scenario.get("openTestWindows", True):
        test_procs.append(subprocess.Popen(["notepad.exe"]))
        time.sleep(1.5)

    screenshots = []
    trays_before = enum_tray_windows()
    if take_screenshot(os.path.join(RESULTS_DIR, "01-before-mod.png")):
        screenshots.append("01-before-mod.png")

    write_portable_mod_ini(wh, meta, dll_name, scenario.get("settings", {}))

    # Prima la via ufficiale: il CLI installa la mod e registra il servizio.
    cli_ok = install_mod_with_cli(wh, mod_path, meta["id"], scenario.get("settings", {}))
    if not cli_ok:
        log("Falling back to the registry: writing the mod entry by hand")
        write_engine_registry(wh, meta, dll_name, dll_out_path=dll_path)
    dump_engine_ini(wh)
    for ini in (os.path.join(r"C:\Program Files\Windhawk\Engine", "*", "engine.ini"),
                os.path.join(WINDHAWK_DIR, "Engine", "*", "engine.ini")):
        for path in glob.glob(ini):
            try:
                with open(path, "rb") as fh:
                    raw = fh.read()
                text = raw.decode("utf-16-le" if raw.startswith(b"\xff\xfe") else "utf-8", "replace")
                log(f"--- {path} ---")
                log(text.replace("\r\n", " ")[:300])
            except Exception as exc:  # noqa: BLE001
                log(f"Could not read {path}: {exc}")
    enable_engine_logging(wh)
    restart_engine_service()

    # La cattura deve essere attiva GIA' prima che il servizio parta: l'engine scrive su
    # OutputDebugString il caricamento delle mod all'avvio, e avviando dbgcapture dopo si
    # perdono proprio le righe che servono.
    dbg_proc = subprocess.Popen([dbg_exe, dbg_log_path])
    time.sleep(1.5)
    # Se questo marcatore non compare nel file, la cattura non funziona e "nessun log"
    # non vuol dire "la mod non scrive".
    ods_mark("LAB-ODS-SELF-TEST")
    writer = os.path.join(REPO_ROOT, "ci", "odswriter.exe")
    if os.path.isfile(writer):
        subprocess.run([writer, "LAB-ODS-WRITER"], capture_output=True)
        time.sleep(0.5)

    # Che apartment ha il thread che esegue il test: informazione, non una leva. Il thread
    # web puo' sempre creare finestre, e' D3D11CreateDevice a volere uno STA, e quello che
    # conta e' l'apartment del thread della mod, che lei si crea da sola.
    log(f"Thread apartment: {probe_thread_apartment()}")

    log("Starting the Windhawk engine (it needs to run as a service)...")
    start_engine(wh)

    # L'iniezione avviene quando il processo parte: explorer.exe esisteva gia' da prima
    # dell'engine, quindi lo si riavvia per dare all'iniezione un processo nuovo su cui
    # lavorare (e' lo stesso trucco del workflow ufficiale, che riavvia Explorer).
    log("Restarting explorer.exe so the engine injects into a fresh process...")
    restart_explorer_single()
    time.sleep(8.0)

    # Ogni explorer.exe con la sua riga di comando: e' l'unico modo per sapere se il processo
    # che ospita la shell e quello che ospita la mod sono lo stesso.
    every_explorer = processes_with_command("explorer", image="explorer.exe")
    for proc in every_explorer:
        log(f"explorer.exe pid={proc.get('ProcessId')} cmd={str(proc.get('CommandLine', ''))[:200]}")
    if not every_explorer:
        log("explorer.exe: nessun processo con quella riga di comando (query senza immagine)")

    # Ogni explorer.exe, anche quelli che non hanno "explorer" nella riga di comando.
    rc, out = _reg("query", r"HKLM\SOFTWARE\Windhawk", "/s")
    log(f"Chiavi Windhawk sotto HKLM: rc={rc}")
    for line in (out or "").splitlines():
        if "REG_" in line:
            log("  " + line.strip()[:200])


    target_pids = wait_for_target_process(meta)
    log(f"Target processes running: {target_pids}")

    # La tool mod lancia explorer.exe -tool-mod <id>: quello e' il processo in cui la mod
    # costruisce la barra, ed e' quello da guardare (e da fotografare come finestre).
    tool_pids: list[int] = []
    tool_procs: list[dict] = []
    deadline = time.time() + 20.0
    while time.time() < deadline:
        tool_procs = processes_with_command("-tool-mod", image="explorer.exe")
        tool_pids = [int(p["ProcessId"]) for p in tool_procs]
        if tool_pids:
            break
        time.sleep(2.0)
    log(f"Tool mod host processes: {tool_pids} "
        f"({[str(p.get('CommandLine', ''))[:120] for p in tool_procs]})")

    note_explorers("before-warmup")
    warmup = float(scenario.get("warmupSeconds", 8))
    log(f"Waiting {warmup}s for mod injection and taskbar initialization...")
    time.sleep(warmup)
    note_explorers("after-warmup")

    # Lo stato per-mod lo scrive l'engine (non portatile) in questa chiave: ogni valore
    # e' "<tempo>|<tempo processo>|<immagine>|<stato>", dove stato e' Pending/Loading/
    # Loaded/Unloaded. E' la risposta diretta alla domanda "l'engine ha provato?".
    sessions_rc, sessions_out = _reg("query", r"HKLM\\SOFTWARE\\WindhawkSessions", "/s")
    log(f"WindhawkSessions: rc={sessions_rc}")
    with open(os.path.join(RESULTS_DIR, "windhawk-sessions.txt"), "w", encoding="utf-8") as f:
        f.write(sessions_out or "(missing)\n")
    for line in (sessions_out or "").splitlines():
        if line.strip() and ("REG_SZ" in line or "HKEY" in line):
            log("  " + line.strip()[:220])

    # Il controllo che decide tutto: la DLL e' dentro explorer.exe o no?
    host_pid = tool_pids[0] if tool_pids else (target_pids[0] if target_pids else 0)
    mod_state = dump_mod_state(wh, host_pid, meta)
    # Se l'host trovato non ha la DLL, la si cerca in ogni altro explorer.exe prima di
    # concludere che l'iniezione non e' avvenuta.
    if not mod_state.get("mod_dll_loaded"):
        for proc in every_explorer:
            other = int(proc.get("ProcessId", 0))
            if other and other != host_pid:
                state2 = dump_mod_state(wh, other, meta)
                if state2.get("mod_dll_loaded"):
                    log(f"La DLL e' dentro explorer.exe pid={other}, non in {host_pid}")
                    mod_state = state2
                    host_pid = other
                    mod_state["target_pid"] = other
                    break
    mod_state["tool_mod_pids"] = tool_pids
    mod_log = read_engine_log_lines(wh)
    with open(os.path.join(RESULTS_DIR, "mod-log.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(mod_log) + "\n" if mod_log else "(no mod log)\n")
    with open(os.path.join(RESULTS_DIR, "mod-state.json"), "w", encoding="utf-8") as f:
        json.dump(mod_state, f, indent=2)

    ods_mark("LAB-ODS-AFTER-START")
    time.sleep(0.3)
    engine_logs = read_debug_log_tail(dbg_log_path) or collect_engine_logs(wh)
    log(f"OutputDebugString capture works: "
        f"in-process={'LAB-ODS-SELF-TEST' in engine_logs} "
        f"console-writer={'LAB-ODS-WRITER' in engine_logs} ({len(engine_logs)} chars)")
    engine_facts = classify_engine_log(engine_logs)
    with open(os.path.join(RESULTS_DIR, "engine-logs.txt"), "w", encoding="utf-8") as f:
        f.write(engine_logs or "(no engine log captured)\n")
    log(f"Engine log: {engine_facts}")

    trays_during = enum_tray_windows()
    if take_screenshot(os.path.join(RESULTS_DIR, "02-mod-active.png")):
        screenshots.append("02-mod-active.png")

    hooks = probe_input_hooks()
    with open(os.path.join(RESULTS_DIR, "input-hooks.json"), "w", encoding="utf-8") as f:
        json.dump(hooks, f, indent=2)

    SCENARIO_ACTION_ERRORS.clear()
    assertions = run_scenario(scenario.get("actions", []), screen_w, screen_h, screenshots,
                              hooks)
    for action_error in SCENARIO_ACTION_ERRORS:
        assertions.append({
            "step": len(assertions),
            "name": "scenario-action-error",
            "expect": "desktop context-menu action completes",
            "found": action_error,
            "ok": False,
            "skipped": False,
        })
    if scenario.get("expectedModLog"):
        post_action_mod_log = read_engine_log_lines(wh)
        with open(os.path.join(RESULTS_DIR, "mod-log-after-scenario.txt"),
                  "w", encoding="utf-8") as f:
            f.write("\n".join(post_action_mod_log) + "\n")
        combined_mod_log = "\n".join(post_action_mod_log)
        for expected in scenario["expectedModLog"]:
            ok = expected in combined_mod_log
            assertions.append({
                "step": len(assertions),
                "name": "mod-log:" + expected,
                "expect": "mod log contains exact redirect marker",
                "found": ok,
                "ok": ok,
                "skipped": False,
            })
            log(f"ASSERT mod-log '{expected}': {'PASS' if ok else 'FAIL'}")

    mod_windows = enum_mod_windows()
    diag = {
        "explorer_pids": explorer_pids(),
        "visible_windows": list_visible_windows(),
        "windhawk_processes": subprocess.run(
            ["tasklist", "/FI", "IMAGENAME eq windhawk.exe", "/FO", "CSV", "/NH"],
            capture_output=True, text=True, errors="replace").stdout,
    }
    with open(os.path.join(RESULTS_DIR, "diagnostics.json"), "w", encoding="utf-8") as f:
        json.dump(diag, f, indent=2)
    log(f"explorer.exe pids: {diag['explorer_pids']}")
    with open(os.path.join(RESULTS_DIR, "mod-windows.json"), "w", encoding="utf-8") as f:
        json.dump(mod_windows, f, indent=2)
    log(f"Mod windows after the scenario: {mod_windows}")

    crashes = query_recent_crashes(start_time)

    log("Unloading mod and stopping Windhawk...")
    mod_ini = os.path.join(wh["engine_appdata"], "Mods", f"{meta['id']}.ini")
    if os.path.isfile(mod_ini):
        os.remove(mod_ini)
    time.sleep(2.5)
    subprocess.run([wh["windhawk_exe"], "-service-stop"], capture_output=True)
    subprocess.run(["taskkill", "/F", "/IM", "windhawk.exe"], capture_output=True)
    remove_engine_registry(meta)
    time.sleep(2.0)

    engine_logs += "\n\n===== after unload =====\n" + read_debug_log_tail(dbg_log_path)
    with open(os.path.join(RESULTS_DIR, "engine-logs.txt"), "w", encoding="utf-8") as f:
        f.write(engine_logs or "(no engine log files found)\n")

    trays_after = enum_tray_windows()
    if take_screenshot(os.path.join(RESULTS_DIR, "99-after-unload.png")):
        screenshots.append("99-after-unload.png")

    # Stop dbgcapture cleanly
    try:
        ev = ctypes.windll.kernel32.OpenEventW(0x0002, False, "Local\\WindhawkAiLabStopDbg")
        if ev:
            ctypes.windll.kernel32.SetEvent(ev)
            ctypes.windll.kernel32.CloseHandle(ev)
        dbg_proc.wait(timeout=3)
    except Exception:
        dbg_proc.kill()

    for p in test_procs:
        try:
            p.terminate()
        except Exception:
            pass

    dbg_tail = ""
    if os.path.isfile(dbg_log_path):
        with open(dbg_log_path, "r", encoding="utf-8", errors="replace") as f:
            dbg_lines = f.readlines()
            dbg_tail = "".join(dbg_lines[-120:])

    failed_assertions = [a for a in assertions if not a["ok"] and not a.get("skipped")]
    skipped_assertions = [a for a in assertions if a.get("skipped")]
    if crashes:
        status_badge = "⚠️ `CRASH_DETECTED_IN_EVENT_LOG`"
        verdict = "FAIL"
    elif failed_assertions:
        status_badge = f"❌ `{len(failed_assertions)} ASSERTION(S) FAILED`"
        verdict = "FAIL"
    elif skipped_assertions:
        # Un risultato parziale va detto, non nascosto: le asserzioni che dipendono
        # dall'input sintetico non sono state misurate.
        status_badge = (f"⚠️ `PARTIAL: {len(assertions) - len(skipped_assertions)} passed, "
                        f"{len(skipped_assertions)} skipped (no low-level input hooks here)`")
        verdict = "PARTIAL"
    elif assertions:
        status_badge = f"✅ `PASS ({len(assertions)} assertions, 0 crashes)`"
        verdict = "PASS"
    else:
        status_badge = "✅ `PASS (Compiled & Loaded, 0 Crashes)`"
        verdict = "PASS"
    with open(os.path.join(RESULTS_DIR, "verdict.txt"), "w", encoding="utf-8") as f:
        f.write(verdict + "\n")

    report = [
        f"# Windhawk AI Testbench Report — `{meta['id']}` (`v{meta['version']}`)",
        "",
        f"- **Status:** {status_badge}",
        f"- **Timestamp (UTC):** `{datetime.datetime.utcnow().isoformat()}Z`",
        f"- **OS & Screen:** `{os_ver}` (`{screen_w}x{screen_h}`)",
        f"- **Mod Source:** `{mod_rel}`",
        f"- **Screenshots Captured:** {', '.join(f'`{s}`' for s in screenshots)}",
        "",
        "## Assertions",
        "```json",
        json.dumps(assertions, indent=2),
        "```",
        "",
        "## explorer.exe Processes Across the Run",
        "```json",
        json.dumps([{"stage": e["stage"],
                     "pids": [p.get("ProcessId") for p in e["explorer"]],
                     "cmd": [str(p.get("CommandLine", ""))[:120] for p in e["explorer"]]}
                    for e in explorer_state], indent=2),
        "```",
        "",
        "## Every Window Whose Class Starts with the Mod's Prefixes",
        "```json",
        json.dumps(enum_mod_windows_all(), indent=2),
        "```",
        "",
        "## Is the Mod Inside Explorer? (injection, not behaviour)",
        "```json",
        json.dumps({k: mod_state.get(k) for k in
                    ("target_pid", "tool_mod_pids", "windhawk_dll", "mod_dll_loaded")}, indent=2),
        "```",
        "",
        "## Mod Windows After the Scenario",
        "```json",
        json.dumps(mod_windows, indent=2),
        "```",
        "",
        "## Taskbar Windows (`Shell_TrayWnd`) Telemetry",
        f"- **Before mod:** `{json.dumps(trays_before)}`",
        f"- **While mod active:** `{json.dumps(trays_during)}`",
        f"- **After mod unload:** `{json.dumps(trays_after)}`",
        "",
        "## Compiler Warnings",
        "```text",
        compile_log if compile_log else "(0 warnings)",
        "```",
        "",
        "## Windows Application Crash Check (Event IDs 1000/1001/1002)",
        "```text",
        crashes if crashes else "No application crashes or hangs detected during the session.",
        "```",
        "",
        "## Engine Log Summary",
        "```json",
        json.dumps(engine_facts, indent=2),
        "```",
        "",
        "## Engine Log (raw)",
        "```text",
        (engine_logs[-6000:] if engine_logs else "(no engine log files found)"),
        "```",
        "",
        "## `Wh_Log` / `OutputDebugString` Tail (last 120 lines)",
        "```text",
        dbg_tail.strip() if dbg_tail.strip() else "(No debug lines emitted)",
        "```",
    ]

    with open(os.path.join(RESULTS_DIR, "report.md"), "w", encoding="utf-8") as f:
        f.write("\n".join(report) + "\n")

    log("Testbench run complete! Report written to results/latest/report.md")
    return 0


if __name__ == "__main__":
    sys.exit(main())
