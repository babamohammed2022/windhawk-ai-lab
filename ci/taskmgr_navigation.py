"""Read-only keyboard navigation of the actual classic Task Manager window."""
import ctypes as C
from ctypes import wintypes as W
import json
import os
import time


def navigate(pid, screenshot, results_dir):
    u = C.WinDLL('user32', use_last_error=True)
    u.SendMessageW.argtypes = [W.HWND, W.UINT, W.WPARAM, W.LPARAM]
    u.SendMessageW.restype = C.c_ssize_t
    u.GetForegroundWindow.restype = W.HWND
    u.SetForegroundWindow.argtypes = [W.HWND]
    u.IsHungAppWindow.argtypes = [W.HWND]
    u.IsWindow.argtypes = [W.HWND]
    u.GetWindowThreadProcessId.argtypes = [W.HWND, C.POINTER(W.DWORD)]
    callback = C.WINFUNCTYPE(W.BOOL, W.HWND, W.LPARAM)
    tops, tabs = [], []
    @callback
    def top(h, _):
        p = W.DWORD()
        u.GetWindowThreadProcessId(h, C.byref(p))
        if p.value == pid and u.IsWindowVisible(h): tops.append(h)
        return True
    u.EnumWindows(top, 0)
    if not tops: return {'ok': False, 'error': 'No visible target window'}
    hwnd = tops[0]
    @callback
    def child(h, _):
        b = C.create_unicode_buffer(256)
        u.GetClassNameW(h, b, 256)
        if b.value == 'SysTabControl32': tabs.append(h)
        return True
    u.EnumChildWindows(hwnd, child, 0)
    if len(tabs) != 1: return {'ok': False, 'error': 'Expected one tab control', 'count': len(tabs)}
    tab = tabs[0]
    def health():
        return bool(u.IsWindow(hwnd) and not u.IsHungAppWindow(hwnd))
    def keys(*vks):
        for vk in vks: u.keybd_event(vk, 0, 0, 0)
        time.sleep(.12)
        for vk in reversed(vks): u.keybd_event(vk, 0, 2, 0)
        time.sleep(.7)
    u.ShowWindow(hwnd, 9)
    u.SetForegroundWindow(hwnd)
    time.sleep(.5)
    if u.GetForegroundWindow() != hwnd:
        return {'ok': False, 'error': 'Could not obtain foreground; no keys sent'}
    count = int(u.SendMessageW(tab, 0x1304, 0, 0))
    initial = int(u.SendMessageW(tab, 0x130B, 0, 0))
    steps = []
    # Ctrl+Tab lets the application handle selection/page notifications itself.
    for i in range(count):
        keys(0x11, 0x09)
        selected = int(u.SendMessageW(tab, 0x130B, 0, 0)) if health() else -1
        expected = (initial + i + 1) % count
        ok = selected == expected and health()
        steps.append({'action': 'Ctrl+Tab', 'expected': expected, 'selected': selected, 'responsive': health(), 'ok': ok})
        screenshot(os.path.join(results_dir, 'navigation-tab-%d.png' % selected))
        if not ok: break
    class GUIINFO(C.Structure):
        _fields_ = [('cbSize', W.DWORD), ('flags', W.DWORD), ('hwndActive', W.HWND), ('hwndFocus', W.HWND), ('hwndCapture', W.HWND), ('hwndMenuOwner', W.HWND), ('hwndMoveSize', W.HWND), ('hwndCaret', W.HWND), ('rcCaret', W.RECT)]
    thread = u.GetWindowThreadProcessId(hwnd, None)
    for key, label in [(0x46, 'File'), (0x4F, 'Options'), (0x56, 'View')]:
        if not health() or u.GetForegroundWindow() != hwnd:
            steps.append({'action': label, 'ok': False, 'error': 'Target not foreground/responsive'})
            break
        keys(0x12, key)
        info = GUIINFO(); info.cbSize = C.sizeof(info)
        opened = bool(u.GetGUIThreadInfo(thread, C.byref(info)) and info.flags & 0x1C)
        screenshot(os.path.join(results_dir, 'navigation-menu-' + label.lower() + '.png'))
        keys(0x1B); keys(0x1B)
        after = GUIINFO(); after.cbSize = C.sizeof(after)
        closed = bool(u.GetGUIThreadInfo(thread, C.byref(after)) and not after.flags & 0x1C)
        steps.append({'action': 'Open/close ' + label, 'menu_opened': opened, 'menu_closed': closed, 'responsive': health(), 'ok': opened and closed and health()})
    result = {'ok': count == (5 if os.environ.get('TASKMGR_XP_STYLE') == 'true' else 6) and len(steps) == count + 3 and all(x['ok'] for x in steps), 'pid': pid, 'tab_count': count, 'xp_style': os.environ.get('TASKMGR_XP_STYLE') == 'true', 'steps': steps, 'scope': 'Read-only six-tab and three-menu keyboard smoke test; not full functionality, localization, XP-style, UAC or stress certification'}
    with open(os.path.join(results_dir, 'navigation.json'), 'w', encoding='utf-8') as f: json.dump(result, f, indent=2)
    return result
