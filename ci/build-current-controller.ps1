param([string]$BuildDirectory = 'controller/build-ci')
$ErrorActionPreference = 'Stop'
$evidenceDirectory = Join-Path $env:RUNNER_TEMP 'e81-current'
New-Item -ItemType Directory -Force -Path $evidenceDirectory | Out-Null
$transcriptPath = Join-Path $evidenceDirectory 'controller-build-transcript.txt'
$buildOutputPath = Join-Path $evidenceDirectory 'controller-build-output.txt'
Set-Content -Path $buildOutputPath -Value ''
Start-Transcript -Path $transcriptPath -Force | Out-Null
function Invoke-LoggedNative {
  param([string]$Executable, [string[]]$NativeArgs, [string]$FailureMessage)
  & $Executable @NativeArgs 2>&1 | Tee-Object -FilePath $buildOutputPath -Append
  $nativeExitCode = $LASTEXITCODE
  if ($nativeExitCode -ne 0) { throw "$FailureMessage (exit $nativeExitCode)" }
}
trap {
  try { "BUILD SCRIPT ERROR: $($_.Exception.ToString())" | Add-Content -Path $buildOutputPath } catch {}
  try { Stop-Transcript | Out-Null } catch {}
  throw
}
$repoRoot = Split-Path -Parent $PSScriptRoot
Set-Location $repoRoot

$toolRoot = Join-Path $env:RUNNER_TEMP 'w64devkit-2.12.1'
$compiler = Get-ChildItem $toolRoot -Filter g++.exe -Recurse -ErrorAction SilentlyContinue | Select-Object -First 1
if (!$compiler) {
  $archive = Join-Path $env:RUNNER_TEMP 'w64devkit-x64-2.12.1.7z.exe'
  $url = 'https://github.com/skeeto/w64devkit/releases/download/v2.12.1/w64devkit-x64-2.12.1.7z.exe'
  Invoke-WebRequest -Uri $url -OutFile $archive
  $toolSha = (Get-FileHash $archive -Algorithm SHA256).Hash.ToLower()
  if ($toolSha -ne '4b83a2d99084cd47a63d7845cfcf6cb21423a2b941ef59f7b17d152d82e3333a') {
    throw "w64devkit SHA-256 mismatch: $toolSha"
  }
  $sevenZip = 'C:\Program Files\7-Zip\7z.exe'
  if (!(Test-Path $sevenZip)) { $sevenZip = (Get-Command 7z.exe -ErrorAction Stop).Source }
  New-Item -ItemType Directory -Force -Path $toolRoot | Out-Null
  & $sevenZip x -y "-o$toolRoot" $archive | Out-Null
  if ($LASTEXITCODE -ne 0) { throw "w64devkit extraction failed: $LASTEXITCODE" }
  $compiler = Get-ChildItem $toolRoot -Filter g++.exe -Recurse | Select-Object -First 1
}
if (!$compiler) { throw 'Pinned w64devkit g++.exe not found' }
$toolBin = $compiler.Directory.FullName
$make = Get-ChildItem $toolRoot -Filter mingw32-make.exe -Recurse | Select-Object -First 1
if (!$make) { throw 'Pinned w64devkit mingw32-make.exe not found' }
$env:Path = "$toolBin;$env:Path"

$buildPath = Join-Path $repoRoot $BuildDirectory
Invoke-LoggedNative -Executable 'cmake' -NativeArgs @(
  '-S', (Join-Path $repoRoot 'controller'), '-B', $buildPath,
  '-G', 'MinGW Makefiles',
  "-DCMAKE_CXX_COMPILER=$($compiler.FullName)",
  "-DCMAKE_MAKE_PROGRAM=$($make.FullName)",
  '-DCMAKE_BUILD_TYPE=Release', '-DBUILD_TESTING=ON'
) -FailureMessage 'CMake configure failed'
Invoke-LoggedNative -Executable 'cmake' -NativeArgs @(
  '--build', $buildPath, '--parallel', '2'
) -FailureMessage 'Controller/core-test build failed'
Invoke-LoggedNative -Executable 'ctest' -NativeArgs @(
  '--test-dir', $buildPath, '--output-on-failure'
) -FailureMessage 'Native Windows core tests failed'
$controllerExe = Join-Path $buildPath 'explorer81_controller.exe'
Write-Host "Built updated controller: $controllerExe"

# Produce a ready-to-run Windows x64 bundle for manual user testing as well as
# the CI evidence artifact. Keep it out of the source tree.
$package = Join-Path $evidenceDirectory 'Explorer81-Controller'
New-Item -ItemType Directory -Force -Path $package | Out-Null
Copy-Item $controllerExe (Join-Path $package 'explorer81_controller.exe') -Force
Copy-Item (Join-Path $repoRoot 'controller/manifest.txt') (Join-Path $package 'manifest.txt') -Force
Copy-Item (Join-Path $repoRoot 'explorer81/Temi_Windows_8.1_x64.zip') `
  (Join-Path $package 'Temi_Windows_8.1_x64.zip') -Force
@'
Explorer81 Controller - experimental test build

1. Extract this folder on a Windows x64 PC.
2. Run explorer81_controller.exe. Keep this controller window open while
   Explorer 8.1 is active.
3. The included Temi_Windows_8.1_x64.zip contains the original Windows 8.1
   theme assets. For the visual test, use the companion CI screenshot/report;
   the controller does not install or replace theme files automatically.
4. Use "Prepare Files" to download and verify the pinned shell files.
5. Choose "Use Experimental Explorer 8.1" only in a disposable test session.
6. Use "Restore Native Explorer" to return to normal Windows Explorer.

This is an experimental, non-final shell replacement. Test only if you can
restore the native shell; do not use on a production-critical session. The
controller does not modify Winlogon Shell or HKLM and operates per session.
The volume flyout behavior is still under investigation.
'@ | Set-Content -Path (Join-Path $package 'README.txt') -Encoding UTF8

# Include any non-Windows GCC runtime DLLs required by the executable.
$objdump = Join-Path $toolBin 'objdump.exe'
if (Test-Path $objdump) {
  $dependencies = & $objdump -p $controllerExe 2>$null |
    ForEach-Object { if ($_ -match '^\s*DLL Name:\s*(.+)$') { $Matches[1].Trim() } } |
    Sort-Object -Unique
  foreach ($dependency in $dependencies) {
    $runtimeDll = Join-Path $toolBin $dependency
    if ((Test-Path $runtimeDll) -and !(Test-Path (Join-Path $env:WINDIR "System32\$dependency"))) {
      Copy-Item $runtimeDll (Join-Path $package $dependency) -Force
    }
  }
}
$zipPath = Join-Path $evidenceDirectory 'Explorer81-Controller-Windows-x64.zip'
Compress-Archive -Path (Join-Path $package '*') -DestinationPath $zipPath -Force
Write-Host "Ready-to-test package: $zipPath"
Stop-Transcript | Out-Null
