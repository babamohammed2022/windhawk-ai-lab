param(
  [string]$ArchivePath = 'explorer81/Temi_Windows_8.1_x64.zip',
  [string]$OutDir = "$env:TEMP\e81-theme"
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$extract = Join-Path $env:TEMP ('e81-theme-' + [guid]::NewGuid().ToString('N'))
$stageRoot = Join-Path $env:WINDIR 'Resources\Themes\Explorer81Preview'
$wallpaperRoot = Join-Path $env:WINDIR 'Web\Wallpaper\Explorer81Preview'
$previousTheme = (Get-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Themes' `
  -Name CurrentTheme -ErrorAction SilentlyContinue).CurrentTheme
$themeApplied = $false
try {
  Expand-Archive -LiteralPath (Resolve-Path $ArchivePath).Path -DestinationPath $extract -Force
  $sumFile = Join-Path $extract 'SHA256SUMS.txt'
  foreach ($line in Get-Content $sumFile) {
    if ($line -match '^([0-9a-fA-F]{64})\s+(.+)$') {
      $relative = $Matches[2].Trim().TrimStart('*').Trim()
      $actual = (Get-FileHash -LiteralPath (Join-Path $extract $relative) -Algorithm SHA256).Hash
      if ($actual -ne $Matches[1]) { throw "Theme asset hash mismatch: $relative" }
    }
  }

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

  Start-Process -FilePath $themePath | Out-Null
  Start-Sleep -Seconds 8
  $bounds = [Windows.Forms.SystemInformation]::VirtualScreen
  $bitmap = New-Object Drawing.Bitmap($bounds.Width, $bounds.Height)
  $graphics = [Drawing.Graphics]::FromImage($bitmap)
  try {
    $graphics.CopyFromScreen($bounds.Left, $bounds.Top, 0, 0, $bitmap.Size)
    $bitmap.Save((Join-Path $OutDir 'win81-theme-preview.png'),
      [Drawing.Imaging.ImageFormat]::Png)
  }
  finally { $graphics.Dispose(); $bitmap.Dispose() }
  $current = (Get-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Themes' `
    -Name CurrentTheme -ErrorAction SilentlyContinue).CurrentTheme
  @(
    'theme-test=APPLIED_ATTEMPTED'
    "theme-file=$themePath"
    "current-theme=$current"
    'theme-style-source=Windows 8.1 extracted Aero.msstyles; files hash-verified against archive manifest'
  ) | Set-Content -Path (Join-Path $OutDir 'win81-theme-result.txt') -Encoding UTF8
  $themeApplied = $true
}
catch {
  "theme-test=FAILED`nerror=$($_.Exception.ToString())" |
    Set-Content -Path (Join-Path $OutDir 'win81-theme-result.txt') -Encoding UTF8
  throw
}
finally {
  if ($themeApplied) {
    if ($previousTheme -and (Test-Path $previousTheme)) {
      Start-Process -FilePath $previousTheme | Out-Null
      Start-Sleep -Seconds 4
    }
  }
  Remove-Item -LiteralPath $stageRoot,$wallpaperRoot,$extract -Recurse -Force -ErrorAction SilentlyContinue
}
