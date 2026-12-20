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
}
'@
$icon = New-Object System.Windows.Forms.NotifyIcon
$icon.Icon = [System.Drawing.SystemIcons]::Information
$icon.Text = 'Explorer81 real tray probe'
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
  $deadline = [DateTime]::UtcNow.AddSeconds(8)
  $verified = $false
  do {
    [System.Windows.Forms.Application]::DoEvents()
    $rect = New-Object Explorer81TrayRectProbe+Rect
    $hr = [Explorer81TrayRectProbe]::Shell_NotifyIconGetRect([ref]$identifier, [ref]$rect)
    if ($hr -eq 0 -and $rect.right -gt $rect.left -and $rect.bottom -gt $rect.top) {
      $verified = $true
      break
    }
    Start-Sleep -Milliseconds 200
  } while ([DateTime]::UtcNow -lt $deadline)
  $lines.Add(('SHELL_NOTIFYICON_GETRECT_HRESULT=0x{0:X8}' -f $hr))
  $lines.Add("SHELL_NOTIFYICON_RECT=$($rect.left),$($rect.top),$($rect.right),$($rect.bottom)")
  $lines.Add("TRAY_ICON_RECT_VERIFIED=$([int]$verified)")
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
