param(
  [Parameter(Mandatory = $true)][string]$StatusPath,
  [Parameter(Mandatory = $true)][string]$StopPath
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public static class Explorer81TrayRectProbe {
  [StructLayout(LayoutKind.Sequential)]
  public struct NotifyIconIdentifier {
    public uint cbSize;
    public IntPtr hWnd;
    public uint uID;
    public Guid guidItem;
  }
  [StructLayout(LayoutKind.Sequential)]
  public struct Rect { public int left, top, right, bottom; }
  [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Unicode)]
  public struct NotifyIconData {
    public uint cbSize;
    public IntPtr hWnd;
    public uint uID;
    public uint uFlags;
    public uint uCallbackMessage;
    public IntPtr hIcon;
    [MarshalAs(UnmanagedType.ByValTStr, SizeConst=128)] public string szTip;
    public uint dwState;
    public uint dwStateMask;
    [MarshalAs(UnmanagedType.ByValTStr, SizeConst=256)] public string szInfo;
    public uint uTimeoutOrVersion;
    [MarshalAs(UnmanagedType.ByValTStr, SizeConst=64)] public string szInfoTitle;
    public uint dwInfoFlags;
    public Guid guidItem;
    public IntPtr hBalloonIcon;
  }
  [DllImport("shell32.dll", ExactSpelling=true)]
  [return: MarshalAs(UnmanagedType.Bool)]
  public static extern bool Shell_NotifyIcon(uint message, ref NotifyIconData data);
  [DllImport("shell32.dll", ExactSpelling=true)]
  public static extern int Shell_NotifyIconGetRect(
    ref NotifyIconIdentifier identifier, out Rect iconLocation);
  [DllImport("user32.dll", EntryPoint="FindWindowW", CharSet=CharSet.Unicode)]
  public static extern IntPtr FindWindow(string className, string windowName);
  [DllImport("user32.dll", EntryPoint="FindWindowExW", CharSet=CharSet.Unicode)]
  public static extern IntPtr FindWindowEx(IntPtr parent, IntPtr after, string className, string windowName);
  [DllImport("user32.dll")]
  [return: MarshalAs(UnmanagedType.Bool)]
  public static extern bool GetWindowRect(IntPtr hwnd, out Rect rect);
  [DllImport("user32.dll")]
  [return: MarshalAs(UnmanagedType.Bool)]
  public static extern bool SetCursorPos(int x, int y);
  [DllImport("user32.dll")]
  public static extern void mouse_event(uint flags, uint dx, uint dy, uint data, UIntPtr extraInfo);
  public static bool ClickPoint(int x, int y) {
    if (!SetCursorPos(x, y)) return false;
    mouse_event(0x0002, 0, 0, 0, UIntPtr.Zero);
    mouse_event(0x0004, 0, 0, 0, UIntPtr.Zero);
    return true;
  }
  public static bool ClickOverflowCaret(out Rect clickedRect) {
    clickedRect = new Rect();
    IntPtr tray = FindWindow("Shell_TrayWnd", null);
    IntPtr notify = FindWindowEx(tray, IntPtr.Zero, "TrayNotifyWnd", null);
    IntPtr button = IntPtr.Zero;
    while (notify != IntPtr.Zero) {
      button = FindWindowEx(notify, button, "Button", null);
      if (button == IntPtr.Zero) break;
      Rect r;
      if (GetWindowRect(button, out r) && r.right - r.left > 0 &&
          r.right - r.left <= 40 && r.bottom - r.top > 10) {
        clickedRect = r;
        SetCursorPos((r.left + r.right) / 2, (r.top + r.bottom) / 2);
        mouse_event(0x0002, 0, 0, 0, UIntPtr.Zero);
        mouse_event(0x0004, 0, 0, 0, UIntPtr.Zero);
        return true;
      }
    }
    return false;
  }
}
'@
$icon = New-Object System.Windows.Forms.NotifyIcon
$icon.Icon = [System.Drawing.SystemIcons]::Information
$icon.Text = 'Explorer81 real tray probe'
$clickState = [hashtable]::Synchronized(@{ clicked = $false })
$clickHandler = { $clickState['clicked'] = $true }.GetNewClosure()
$icon.add_Click($clickHandler)
try {
  $icon.Visible = $true
  [System.Windows.Forms.Application]::DoEvents()
  $windowField = [System.Windows.Forms.NotifyIcon].GetField(
    'window', [System.Reflection.BindingFlags]'Instance,NonPublic')
  if ($null -eq $windowField) { throw 'NotifyIcon native window field not found' }
  $nativeWindow = $windowField.GetValue($icon)
  $handleProperty = $nativeWindow.GetType().GetProperty('Handle')
  if ($null -eq $handleProperty) { throw 'NotifyIcon native HWND property not found' }
  $hwnd = [IntPtr]$handleProperty.GetValue($nativeWindow, $null)
  $identifier = New-Object Explorer81TrayRectProbe+NotifyIconIdentifier
  $identifier.cbSize = [Runtime.InteropServices.Marshal]::SizeOf($identifier)
  $identifier.hWnd = $hwnd
  $idField = [System.Windows.Forms.NotifyIcon].GetField(
    'id', [System.Reflection.BindingFlags]'Instance,NonPublic')
  if ($null -eq $idField) { throw 'NotifyIcon identifier field not found' }
  $identifier.uID = [uint32]$idField.GetValue($icon)
  $lines = [System.Collections.Generic.List[string]]::new()
  $lines.Add('TRAY_PROBE_VISIBLE_REQUESTED=1')
  $lines.Add("pid=$PID")
  $lines.Add("probe_hwnd=0x$($hwnd.ToInt64().ToString('X'))")
  $lines.Add("probe_uid=$($identifier.uID)")
  $data = New-Object Explorer81TrayRectProbe+NotifyIconData
  $data.cbSize = [Runtime.InteropServices.Marshal]::SizeOf($data)
  $data.hWnd = $hwnd
  $data.uID = $identifier.uID
  $data.uFlags = 0x4 # NIF_TIP; a modify succeeds only if the shell has the icon.
  $data.szTip = $icon.Text
  $modifyAccepted = [Explorer81TrayRectProbe]::Shell_NotifyIcon(1, [ref]$data)
  $lines.Add("SHELL_NOTIFYICON_MODIFY_ACCEPTED=$([int]$modifyAccepted)")
  $rect = New-Object Explorer81TrayRectProbe+Rect
  $hr = [Explorer81TrayRectProbe]::Shell_NotifyIconGetRect([ref]$identifier, [ref]$rect)
  $verified = $hr -eq 0 -and $rect.right -gt $rect.left -and $rect.bottom -gt $rect.top
  if (!$verified -and $modifyAccepted) {
    $caretRect = New-Object Explorer81TrayRectProbe+Rect
    $caretClicked = [Explorer81TrayRectProbe]::ClickOverflowCaret([ref]$caretRect)
    $lines.Add("OVERFLOW_CARET_CLICKED=$([int]$caretClicked)")
    if ($caretClicked) {
      $lines.Add("OVERFLOW_CARET_RECT=$($caretRect.left),$($caretRect.top),$($caretRect.right),$($caretRect.bottom)")
      Start-Sleep -Milliseconds 700
      $deadline = [DateTime]::UtcNow.AddSeconds(5)
      do {
        [System.Windows.Forms.Application]::DoEvents()
        $hr = [Explorer81TrayRectProbe]::Shell_NotifyIconGetRect([ref]$identifier, [ref]$rect)
        if ($hr -eq 0 -and $rect.right -gt $rect.left -and $rect.bottom -gt $rect.top) {
          $verified = $true
          break
        }
        Start-Sleep -Milliseconds 200
      } while ([DateTime]::UtcNow -lt $deadline)
    }
  }
  $lines.Add(('SHELL_NOTIFYICON_GETRECT_HRESULT=0x{0:X8}' -f $hr))
  $lines.Add("SHELL_NOTIFYICON_RECT=$($rect.left),$($rect.top),$($rect.right),$($rect.bottom)")
  $lines.Add("TRAY_ICON_RECT_VERIFIED=$([int]$verified)")
  $callbackReceived = $false
  if ($verified) {
    [void][Explorer81TrayRectProbe]::ClickPoint(
      [int](($rect.left + $rect.right) / 2), [int](($rect.top + $rect.bottom) / 2))
    $clickDeadline = [DateTime]::UtcNow.AddSeconds(2)
    do {
      [System.Windows.Forms.Application]::DoEvents()
      if ($clickState['clicked']) { $callbackReceived = $true; break }
      Start-Sleep -Milliseconds 100
    } while ([DateTime]::UtcNow -lt $clickDeadline)
  }
  $lines.Add("TRAY_ICON_CLICK_CALLBACK=$([int]$callbackReceived)")
  $lines | Set-Content -Path $StatusPath -Encoding UTF8
  while (!(Test-Path $StopPath)) {
    [System.Windows.Forms.Application]::DoEvents()
    Start-Sleep -Milliseconds 100
  }
}
finally {
  $icon.Visible = $false
  $icon.Dispose()
  'TRAY_PROBE_REMOVED=1' | Add-Content -Path $StatusPath -Encoding UTF8
}
