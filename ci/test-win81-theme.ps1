param(
  [ValidateSet('Apply','Restore')][string]$Mode = 'Apply',
  [string]$ArchivePath = 'explorer81/Temi_Windows_8.1_x64.zip',
  [string]$OutDir = "$env:TEMP\e81-theme"
)
$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$stateFile = Join-Path $OutDir 'win81-theme-restore-state.txt'
$stageRoot = Join-Path $env:WINDIR 'Resources\Themes\Explorer81Preview'
$wallpaperRoot = Join-Path $env:WINDIR 'Web\Wallpaper\Explorer81Preview'

if ($Mode -eq 'Restore') {
  $previousTheme = if (Test-Path $stateFile) { (Get-Content $stateFile -Raw).Trim() } else { '' }
  if ($previousTheme -and (Test-Path $previousTheme)) {
    Start-Process -FilePath $previousTheme | Out-Null
    Start-Sleep -Seconds 6
  }
  Remove-Item -LiteralPath $stageRoot,$wallpaperRoot -Recurse -Force -ErrorAction SilentlyContinue
  Remove-Item -LiteralPath $stateFile -Force -ErrorAction SilentlyContinue
  'theme-restored=1' | Set-Content -Path (Join-Path $OutDir 'win81-theme-restore-result.txt') -Encoding UTF8
  exit 0
}

$extract = Join-Path $env:TEMP ('e81-theme-' + [guid]::NewGuid().ToString('N'))
try {
  Expand-Archive -LiteralPath (Resolve-Path $ArchivePath).Path -DestinationPath $extract -Force
  $sumFile = Join-Path $extract 'SHA256SUMS.txt'
  foreach ($line in Get-Content $sumFile) {
    if ($line -match '^([0-9a-fA-F]{64})\s+(.+)$') {
      $expectedHash = $Matches[1]
      $relative = $Matches[2].Trim().TrimStart('*').Trim()
      $actualHash = (Get-FileHash -LiteralPath (Join-Path $extract $relative) -Algorithm SHA256).Hash
      if ($actualHash -ne $expectedHash) { throw "Theme asset hash mismatch: $relative" }
    }
  }

  $previousTheme = (Get-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Themes' `
    -Name CurrentTheme -ErrorAction SilentlyContinue).CurrentTheme
  if (!$previousTheme) { $previousTheme = Join-Path $env:WINDIR 'Resources\Themes\aero.theme' }
  Set-Content -Path $stateFile -Value $previousTheme -Encoding UTF8

  New-Item -ItemType Directory -Force -Path $stageRoot, $wallpaperRoot | Out-Null
  Copy-Item (Join-Path $extract 'Windows\Resources\Themes\aero') `
    (Join-Path $stageRoot 'Aero') -Recurse -Force
  Copy-Item (Join-Path $extract 'Windows\Web\Wallpaper\Theme1') `
    (Join-Path $wallpaperRoot 'Theme1') -Recurse -Force
  $sourceTheme = Join-Path $extract 'Windows\Resources\Themes\theme1.theme'
  $themePath = Join-Path $stageRoot 'Explorer81-Theme1.theme'
  $content = [IO.File]::ReadAllText($sourceTheme)
  $content = $content.Replace('%SystemRoot%\resources\Themes\Aero\Aero.msstyles',
    (Join-Path $stageRoot 'Aero\aero.msstyles'))
  $content = $content.Replace('%SystemRoot%\Web\Wallpaper\Theme1',
    (Join-Path $wallpaperRoot 'Theme1'))
  $content = $content.Replace('%SystemRoot%\Web\Wallpaper', $wallpaperRoot)
  [IO.File]::WriteAllText($themePath, $content, [Text.Encoding]::UTF8)

  # Like the reference Explorer-restoration project, activate the matching
  # visual theme BEFORE launching the private Explorer shell. Never overwrite
  # the installed Windows Aero files; use an isolated, reversible theme path.
  Start-Process -FilePath $themePath | Out-Null
  Start-Sleep -Seconds 7
  Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
using System.Text;
public static class MinimizeThemeSettings {
  delegate bool EnumProc(IntPtr h, IntPtr p);
  [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc cb, IntPtr p);
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder s, int n);
  [DllImport("user32.dll")] static extern bool ShowWindow(IntPtr h, int cmd);
  public static void Run() {
    EnumWindows((h,p)=>{var s=new StringBuilder(256);GetWindowText(h,s,s.Capacity);
      if(s.ToString().StartsWith("Settings",StringComparison.OrdinalIgnoreCase)) ShowWindow(h,6);
      return true;},IntPtr.Zero);
  }
}
'@
  [MinimizeThemeSettings]::Run()
  $current = (Get-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Themes' `
    -Name CurrentTheme -ErrorAction SilentlyContinue).CurrentTheme
  @(
    'theme-setup=PASS'
    "theme-file=$themePath"
    "previous-theme=$previousTheme"
    "current-theme=$current"
    'Use this active theme while starting the experimental Explorer shell; restore with Mode Restore.'
  ) | Set-Content -Path (Join-Path $OutDir 'win81-theme-result.txt') -Encoding UTF8
}
catch {
  "theme-setup=FAIL`nerror=$($_.Exception.ToString())" |
    Set-Content -Path (Join-Path $OutDir 'win81-theme-result.txt') -Encoding UTF8
  throw
}
finally {
  Remove-Item -LiteralPath $extract -Recurse -Force -ErrorAction SilentlyContinue
}
