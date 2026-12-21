param([string]$BuildDirectory = 'controller/build-ci')
$ErrorActionPreference = 'Stop'
$evidenceDirectory = Join-Path $env:RUNNER_TEMP 'e81-current'
New-Item -ItemType Directory -Force -Path $evidenceDirectory | Out-Null
$transcriptPath = Join-Path $evidenceDirectory 'controller-build-transcript.txt'
Start-Transcript -Path $transcriptPath -Force | Out-Null
trap {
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
& cmake -S (Join-Path $repoRoot 'controller') -B $buildPath -G 'MinGW Makefiles' `
  "-DCMAKE_CXX_COMPILER=$($compiler.FullName)" `
  "-DCMAKE_MAKE_PROGRAM=$($make.FullName)" `
  '-DCMAKE_BUILD_TYPE=Release' '-DBUILD_TESTING=ON'
if ($LASTEXITCODE -ne 0) { throw "CMake configure failed: $LASTEXITCODE" }
& cmake --build $buildPath --parallel 2
if ($LASTEXITCODE -ne 0) { throw "Controller/core-test build failed: $LASTEXITCODE" }
& ctest --test-dir $buildPath --output-on-failure
if ($LASTEXITCODE -ne 0) { throw "Native Windows core tests failed: $LASTEXITCODE" }
Write-Host "Built updated controller: $(Join-Path $buildPath 'explorer81_controller.exe')"
Stop-Transcript | Out-Null
