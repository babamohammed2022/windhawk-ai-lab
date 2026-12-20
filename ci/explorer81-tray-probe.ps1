param(
  [Parameter(Mandatory = $true)][string]$StatusPath,
  [Parameter(Mandatory = $true)][string]$StopPath
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$icon = New-Object System.Windows.Forms.NotifyIcon
$icon.Icon = [System.Drawing.SystemIcons]::Information
$icon.Text = 'Explorer81 real tray probe'
try {
  $icon.Visible = $true
  @("TRAY_PROBE_VISIBLE_REQUESTED=1", "pid=$PID") |
    Set-Content -Path $StatusPath -Encoding UTF8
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
