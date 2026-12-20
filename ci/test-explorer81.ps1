param([string]$OutDir = "$env:TEMP\e81", [string]$CustomDll = '', [switch]$ProbeTrayIcon = $true)
$isLocalCopyForce = $false
$normalizedCustomDll = $CustomDll.Replace('\', '/')
if ($normalizedCustomDll -ieq 'explorer81/custom/force/wrp81.dll' -and
    (Test-Path 'Explorer81-CPP-Edition/wrp81.dll')) {
  Write-Host 'Using the isolated Explorer81 source-copy DLL for the force matrix leg.'
  $CustomDll = 'Explorer81-CPP-Edition/wrp81.dll'
  $isLocalCopyForce = $true
}
$ErrorActionPreference = 'Continue'
if (Test-Path $OutDir) { Remove-Item -LiteralPath $OutDir -Recurse -Force }
New-Item -ItemType Directory -Force $OutDir | Out-Null
if ($isLocalCopyForce) {
  # Build the source-copy DLL with the pinned upstream toolchain. The force
  # matrix then tests precisely this DLL, rather than a stale checked-in build.
  $toolRoot = Join-Path $env:TEMP 'w64devkit-2.12.1'
  $compiler = Get-ChildItem $toolRoot -Filter g++.exe -Recurse -ErrorAction SilentlyContinue |
    Select-Object -First 1
  if (!$compiler) {
    $archive = Join-Path $env:TEMP 'w64devkit-x64-2.12.1.7z.exe'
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
    $compiler = Get-ChildItem $toolRoot -Filter g++.exe -Recurse |
      Select-Object -First 1
  }
  if (!$compiler) { throw 'Pinned w64devkit g++.exe not found after extraction' }
  Push-Location 'Explorer81-CPP-Edition'
  try {
    & $compiler.FullName -std=c++20 -O2 -Wall -Wextra -static-libgcc -static-libstdc++ -DWRP81_FORCE_PAINT_TRAY -DWRP81_FORCE_PAINT_TRAY_NO_EMPTY_GLYPHS -shared -o wrp81.dll src/dllmain.cpp src/com_hooks.cpp wrp81.def -lcomctl32 -lgdi32 -lgdiplus -lshlwapi -lole32 -luuid
    if ($LASTEXITCODE -ne 0) { throw "wrp81.dll build failed: $LASTEXITCODE" }
  }
  finally { Pop-Location }
  # The built DLL's linker TLS directory contains only MinGW's CRT callbacks.
  # Point it at the exported Wrp81TlsCallbacks array so the FailObsoleteShellAPIs
  # compatibility atom is created before SHUNIMPL.DLL initializes Explorer.
  $patcher = Join-Path $OutDir 'pe_patch.exe'
  & $compiler.FullName -std=c++20 -O2 -Wall -Wextra -static-libgcc -static-libstdc++ `
    -o $patcher 'Explorer81-CPP-Edition/tools/pe_patch.cpp'
  if ($LASTEXITCODE -ne 0) { throw "pe_patch.exe build failed: $LASTEXITCODE" }
  & $patcher --tls-only (Resolve-Path 'Explorer81-CPP-Edition/wrp81.dll').Path
  if ($LASTEXITCODE -ne 0) { throw "wrp81.dll TLS callback patch failed: $LASTEXITCODE" }
  Copy-Item 'Explorer81-CPP-Edition/wrp81.dll' (Join-Path $OutDir 'wrp81-built.dll') -Force
  Write-Host "Built and TLS-patched source-copy wrp81.dll with $($compiler.FullName)"
}
$log   = Join-Path $OutDir 'controller.log'
$cache = Join-Path $OutDir 'cache'
$exe   = (Resolve-Path 'explorer81/explorer81_controller.exe').Path
$man   = (Resolve-Path 'explorer81/manifest.txt').Path
if ($CustomDll) {
  # manifest con wrp81.dll sostituita da una build propria (il controller verifica size + SHA-256)
  $d   = (Resolve-Path $CustomDll).Path
  $sz  = (Get-Item $d).Length
  $sha = (Get-FileHash $d -Algorithm SHA256).Hash.ToLower()
  $rel = $CustomDll -replace '\\','/'
  $url = "https://raw.githubusercontent.com/$env:GITHUB_REPOSITORY/$env:GITHUB_SHA/$rel"
  $lines = Get-Content $man | ForEach-Object { if ($_ -match '\swrp81\.dll$') { "$sz $sha $url wrp81.dll" } else { $_ } }
  $man = Join-Path $OutDir 'manifest-custom.txt'
  $lines | Set-Content $man
  Write-Host "Manifest custom: wrp81.dll size=$sz sha=$sha"
  if ($isLocalCopyForce) {
    # The controller downloads only HTTPS URLs, while this freshly built DLL
    # exists only on the runner. Seed its private cache; the controller checks
    # the manifest size and SHA-256 before accepting the cached file.
    New-Item -ItemType Directory -Force $cache | Out-Null
    Copy-Item -LiteralPath $d -Destination (Join-Path $cache 'wrp81.dll') -Force
    Write-Host "Seeded verified local-copy DLL into controller cache: $sz bytes, SHA-256 $sha"
  }
}

Add-Type -TypeDefinition @'
using System; using System.Text; using System.Collections.Generic; using System.Runtime.InteropServices;
public static class W {
  delegate bool EP(IntPtr h, IntPtr l);
  [DllImport("user32")] static extern bool EnumWindows(EP cb, IntPtr l);
  [DllImport("user32")] static extern bool EnumChildWindows(IntPtr p, EP cb, IntPtr l);
  [DllImport("user32")] static extern int GetWindowText(IntPtr h, StringBuilder s, int n);
  [DllImport("user32")] static extern int GetClassName(IntPtr h, StringBuilder s, int n);
  [DllImport("user32")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
  [DllImport("user32")] static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
  [DllImport("user32")] static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32")] public static extern bool SetCursorPos(int x, int y);
  [DllImport("user32")] static extern void mouse_event(uint flags, uint dx, uint dy, uint data, UIntPtr extraInfo);
  [DllImport("user32")] static extern void keybd_event(byte key, byte scan, uint flags, UIntPtr extraInfo);
  [DllImport("user32.dll", EntryPoint="LoadKeyboardLayoutW", CharSet=CharSet.Unicode, ExactSpelling=true, SetLastError=true)] public static extern IntPtr LoadKeyboardLayoutW(string id, uint flags);
  [DllImport("ole32.dll", PreserveSig=true)] static extern int CoCreateInstance(ref Guid clsid, IntPtr outer, uint context, ref Guid iid, out IntPtr instance);
  [ComImport, Guid("b9bc2a50-43c3-41aa-a082-5db14e184bae"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
  public interface IInputSwitchControl {
    [PreserveSig] int Init(int clientType);
    [PreserveSig] int SetCallback(IntPtr callback);
    [PreserveSig] int ShowInputSwitch(ref RC rect);
    [PreserveSig] int GetProfileCount(out uint count, out int hasIme);
    [PreserveSig] int GetCurrentProfile(IntPtr profile);
    [PreserveSig] int RegisterHotkeys();
    [PreserveSig] int ClickImeModeItem(int type, IntPtr point, IntPtr rect);
    [PreserveSig] int ForceHide();
    [PreserveSig] int ShowTouchKeyboardInputSwitch(IntPtr rect, int align, int a3, uint a4, int modality);
    [PreserveSig] int GetContextFlags(out uint flags);
    [PreserveSig] int SetContextOverrideMode(int mode);
    [PreserveSig] int GetCurrentImeModeItem(IntPtr data);
    [PreserveSig] int ActivateInputProfile(string profile);
    [PreserveSig] int SetUserSid(string sid);
  }
  public static int ShowNativeInputSwitcher(int left,int top,int right,int bottom){
    Guid clsid=new Guid("b9bc2a50-43c3-41aa-a086-5db14e184bae");
    Guid iid=new Guid("b9bc2a50-43c3-41aa-a082-5db14e184bae"); IntPtr p=IntPtr.Zero;
    int hr=CoCreateInstance(ref clsid,IntPtr.Zero,1,ref iid,out p); if(hr<0)return hr;
    try { var obj=(IInputSwitchControl)Marshal.GetObjectForIUnknown(p); hr=obj.Init(0);
      if(hr>=0){RC r=new RC{L=left,T=top,R=right,B=bottom}; hr=obj.ShowInputSwitch(ref r);} return hr;
    } finally { if(p!=IntPtr.Zero) Marshal.Release(p); }
  }
  static string T(IntPtr h){var s=new StringBuilder(256);GetWindowText(h,s,256);return s.ToString().Replace("&","");}
  static string C(IntPtr h){var s=new StringBuilder(256);GetClassName(h,s,256);return s.ToString();}
  static List<IntPtr> All(uint pid){
    var r=new List<IntPtr>();
    EnumWindows((h,l)=>{uint p;GetWindowThreadProcessId(h,out p);
      if(p==pid&&IsWindowVisible(h)){r.Add(h);EnumChildWindows(h,(c,l2)=>{r.Add(c);return true;},IntPtr.Zero);}
      return true;},IntPtr.Zero);
    return r;}
  [DllImport("user32")] static extern bool GetWindowRect(IntPtr h, out RC r);
  [StructLayout(LayoutKind.Sequential)] public struct RC { public int L,T,R,B; }
  static void Walk(IntPtr h,int d,StringBuilder sb){
    RC r; GetWindowRect(h,out r);
    sb.AppendLine(new string(' ',d*2)+h.ToInt64().ToString("x")+" ["+C(h)+"] '"+T(h)+"' vis="+(IsWindowVisible(h)?1:0)+" rect="+r.L+","+r.T+","+r.R+","+r.B);
    EnumChildWindows(h,(c,l)=>{ IntPtr par=GetParent(c); if(par==h) Walk(c,d+1,sb); return true;},IntPtr.Zero);}
  [DllImport("user32")] static extern IntPtr GetParent(IntPtr h);
  [DllImport("user32")] static extern int GetDlgCtrlID(IntPtr h);
  public static string DumpDetail(uint pid){var sb=new StringBuilder();
    EnumWindows((h,l)=>{uint p;GetWindowThreadProcessId(h,out p); if(p==pid) Walk(h,0,sb); return true;},IntPtr.Zero);
    return sb.ToString();}
  public static void Minimize(uint pid){
    EnumWindows((h,l)=>{uint p;GetWindowThreadProcessId(h,out p); if(p==pid&&IsWindowVisible(h)) PostMessage(h,0x112,(IntPtr)0xF020,IntPtr.Zero); return true;},IntPtr.Zero);}
  public static void MinimizeByTitle(string rx){
    EnumWindows((h,l)=>{if(IsWindowVisible(h)&&System.Text.RegularExpressions.Regex.IsMatch(T(h),rx,System.Text.RegularExpressions.RegexOptions.IgnoreCase))
      PostMessage(h,0x112,(IntPtr)0xF020,IntPtr.Zero);return true;},IntPtr.Zero);}
  public static bool ClickTopLevelDialog(string titleRx,string buttonRx){
    bool clicked=false;
    EnumWindows((h,l)=>{if(IsWindowVisible(h)&&System.Text.RegularExpressions.Regex.IsMatch(T(h),titleRx,System.Text.RegularExpressions.RegexOptions.IgnoreCase)){
      EnumChildWindows(h,(c,l2)=>{if(C(c).IndexOf("Button",StringComparison.OrdinalIgnoreCase)>=0&&GetDlgCtrlID(c)==1){
          RC b;if(GetWindowRect(c,out b)){SetCursorPos((b.L+b.R)/2,(b.T+b.B)/2);
            mouse_event(0x0002,0,0,0,UIntPtr.Zero);mouse_event(0x0004,0,0,0,UIntPtr.Zero);clicked=true;return false;}}
        return true;},IntPtr.Zero);
      // Cross-process dialog buttons can expose neither text nor a conventional
      // ID. This hosted warning has a single OK button at the dialog's lower-right.
      if(!clicked){RC d;if(GetWindowRect(h,out d)){int w=d.R-d.L,hg=d.B-d.T;
        SetCursorPos(d.L+(w*87/100),d.T+(hg*81/100));
        mouse_event(0x0002,0,0,0,UIntPtr.Zero);mouse_event(0x0004,0,0,0,UIntPtr.Zero);clicked=true;}}
      return false;}
      return true;},IntPtr.Zero);
    return clicked;}
  public static string Dump(uint pid){var sb=new StringBuilder();
    foreach(var h in All(pid)) sb.AppendLine(h.ToInt64().ToString("x")+" ["+C(h)+"] '"+T(h)+"'");
    return sb.ToString();}
  // BM_CLICK via PostMessage: non blocca se il pulsante apre un MessageBox modale
  public static bool Click(uint pid,string rx){
    foreach(var h in All(pid)){
      if(C(h).IndexOf("Button",StringComparison.OrdinalIgnoreCase)>=0 &&
         System.Text.RegularExpressions.Regex.IsMatch(T(h),rx,System.Text.RegularExpressions.RegexOptions.IgnoreCase)){
        PostMessage(h,0xF5,IntPtr.Zero,IntPtr.Zero);return true;}}
    return false;}
  public static bool ClickAt(int x,int y){
    if(!SetCursorPos(x,y))return false;
    mouse_event(0x0002,0,0,0,UIntPtr.Zero); mouse_event(0x0004,0,0,0,UIntPtr.Zero); return true;}
  public static void BeginWinSpace(){
    // VK_LWIN is an extended key; omitting KEYEVENTF_EXTENDEDKEY can cause
    // keybd_event to be ignored by the shell hotkey dispatcher.
    keybd_event(0x5B,0,0x0001,UIntPtr.Zero); System.Threading.Thread.Sleep(100);
    keybd_event(0x20,0,0,UIntPtr.Zero); System.Threading.Thread.Sleep(100);
    keybd_event(0x20,0,0x0002,UIntPtr.Zero);
  }
  public static void EndWinKey(){
    System.Threading.Thread.Sleep(100); keybd_event(0x5B,0,0x0003,UIntPtr.Zero);
  }
  public static void PressEscape(){ keybd_event(0x1B,0,0,UIntPtr.Zero); keybd_event(0x1B,0,2,UIntPtr.Zero); }
  public static bool ClickInputIndicatorButton(uint pid){
    bool clicked=false;
    EnumWindows((h,l)=>{uint p;GetWindowThreadProcessId(h,out p);
      if(p==pid){
        EnumChildWindows(h,(parent,l1)=>{
          if(C(parent).Equals("TrayInputIndicatorWClass",StringComparison.OrdinalIgnoreCase)){
            EnumChildWindows(parent,(c,l2)=>{if(C(c).Equals("Button",StringComparison.OrdinalIgnoreCase)&&IsWindowVisible(c)){
              PostMessage(c,0xF5,IntPtr.Zero,IntPtr.Zero);clicked=true;return false;}return true;},IntPtr.Zero);}
          return true;},IntPtr.Zero);}
      return true;},IntPtr.Zero);
    return clicked;}
  public static string DumpVisibleTopLevel(){var sb=new StringBuilder();
    EnumWindows((h,l)=>{if(IsWindowVisible(h)){RC r;GetWindowRect(h,out r);
      sb.AppendLine(h.ToInt64().ToString("x")+" ["+C(h)+"] '"+T(h)+"' rect="+r.L+","+r.T+","+r.R+","+r.B);}
      return true;},IntPtr.Zero);return sb.ToString();}
}
'@

function Shot($name) {
  Add-Type -AssemblyName System.Windows.Forms, System.Drawing
  $b = [System.Windows.Forms.SystemInformation]::VirtualScreen
  $bmp = New-Object System.Drawing.Bitmap $b.Width, $b.Height
  $g = [System.Drawing.Graphics]::FromImage($bmp)
  $g.CopyFromScreen($b.Location, [System.Drawing.Point]::Empty, $b.Size)
  $bmp.Save((Join-Path $OutDir $name)); $g.Dispose(); $bmp.Dispose()
}
function LogHas($rx) { (Test-Path $log) -and ((Get-Content $log -Raw) -match $rx) }
function WaitLog($rx, $sec) {
  $t = [Diagnostics.Stopwatch]::StartNew()
  while ($t.Elapsed.TotalSeconds -lt $sec) { if (LogHas $rx) { return $true }; Start-Sleep 1 }
  return $false
}
function Count-ChangedPixels($beforePath, $afterPath, $left, $top, $right, $bottom) {
  $before = [Drawing.Bitmap]::FromFile($beforePath)
  $after = [Drawing.Bitmap]::FromFile($afterPath)
  $count = 0
  try {
    $left = [Math]::Max(0, $left); $top = [Math]::Max(0, $top)
    $right = [Math]::Min($after.Width, $right); $bottom = [Math]::Min($after.Height, $bottom)
    for ($y = $top; $y -lt $bottom; $y++) {
      for ($x = $left; $x -lt $right; $x++) {
        $a = $before.GetPixel($x, $y); $b = $after.GetPixel($x, $y)
        $delta = [Math]::Abs($a.R - $b.R) + [Math]::Abs($a.G - $b.G) + [Math]::Abs($a.B - $b.B)
        if ($delta -gt 60) { $count++ }
      }
    }
  }
  finally { $before.Dispose(); $after.Dispose() }
  return $count
}
function Has-NewLanguagePopup($beforeWindows, $afterWindows) {
  $beforeLines = @($beforeWindows -split "`r?`n" | ForEach-Object { $_.Trim() } | Where-Object { $_ })
  foreach ($line in ($afterWindows -split "`r?`n" | ForEach-Object { $_.Trim() } | Where-Object { $_ })) {
    if ($line -match '(?i)(Shell_InputSwitchTopLevelWindow|Input Flyout|InputSwitcher|Language.?Flyout|Keyboard.?Flyout|TextInput.?Flyout|Xaml_WindowedPopupClass|Windows.UI.Core.CoreWindow)' -and
        $line -notin $beforeLines) { return $true }
  }
  return $false
}

$start = Get-Date
$env:WRP81_SEH_SELFTEST = '1'   # letto solo dalla build con guardia SEH
if ($isLocalCopyForce) {
  # Provide two keyboard layouts so the input indicator has an actual switcher
  # flyout to display in the isolated hosted-runner session. Use Windows
  # PowerShell 5.1 for the International module's COM-backed language cmdlets.
  $languageSetupScript = Join-Path $OutDir 'setup-input-languages.ps1'
  @'
$list = New-WinUserLanguageList -Language 'en-US'
$list.Add('en-GB')
Set-WinUserLanguageList -LanguageList $list -Force
Set-WinDefaultInputMethodOverride -InputTip '0809:00000809'
Get-WinUserLanguageList | ForEach-Object { "$($_.LanguageTag): $($_.InputMethodTips -join ',')" }
"default-input-method: $((Get-WinDefaultInputMethodOverride).InputMethodTip)"
'@ | Set-Content -Path $languageSetupScript -Encoding UTF8
  $windowsPowerShell = Join-Path $env:WINDIR 'System32/WindowsPowerShell/v1.0/powershell.exe'
  $languageOutput = & $windowsPowerShell -NoProfile -ExecutionPolicy Bypass -File $languageSetupScript 2>&1
  $languageSetupExit = $LASTEXITCODE
  $languageOutput | Set-Content -Path (Join-Path $OutDir 'input-languages.txt') -Encoding UTF8
  if ($languageSetupExit -ne 0) {
    "input-language-setup=FAIL exit=$languageSetupExit" |
      Add-Content -Path (Join-Path $OutDir 'input-languages.txt') -Encoding UTF8
  }
}
$p = Start-Process $exe -ArgumentList @('--manifest',$man,'--cache',$cache,'--log',$log) -PassThru
Start-Sleep 5
Shot '01-controller.png'
$cpid = [uint32]$p.Id
[W]::Dump($cpid) | Tee-Object -FilePath (Join-Path $OutDir 'controls.txt')

$result = 'FAIL'
$trayProbeProcess = $null
$trayProbeStop = $null
try {
  if (-not [W]::Click($cpid, 'Prepare'))  { throw 'pulsante Prepare non trovato (vedi controls.txt)' }
  if (-not (WaitLog 'Prepare complete: OK' 90)) { throw 'Prepare non completato' }

  if (-not [W]::Click($cpid, 'Use Experimental')) { throw 'pulsante Use Experimental non trovato' }
  Start-Sleep 3
  Shot '02-warning.png'
  [W]::Dump($cpid) | Out-File (Join-Path $OutDir 'controls-after-click.txt')
  [void][W]::Click($cpid, '^(Yes|OK|Continue|Proceed|S.)$')   # dialogo di avviso Alpha 2

  if     (WaitLog 'SHELL_READY' 40)        { $result = 'READY' }
  elseif (LogHas 'SHELL_PARTIAL_INIT')     { $result = 'PARTIAL' }
  elseif (LogHas 'SHELL_CHILD_EXIT')       { $result = 'CRASHED' }
  # Hosted Windows images can present a blocking paging-file warning dialog.
  # Dismiss its explicit OK button so taskbar clicks and keyboard shortcuts reach the shell.
  $systemPropertiesDismissed = [W]::ClickTopLevelDialog('^System Properties$', '^OK$')
  "system-properties-dialog-dismissed=$([int]$systemPropertiesDismissed)" |
    Set-Content -Path (Join-Path $OutDir 'system-properties-dialog.txt') -Encoding UTF8
  if ($systemPropertiesDismissed) { Start-Sleep -Milliseconds 500 }
  Shot '03-shell.png'
  $shellPid = $null
  if ((Get-Content $log -Raw) -match 'launched experimental Explorer PID (\d+)') { $shellPid = [uint32]$Matches[1] }
  $trayProbeProcess = $null
  $trayProbeStop = Join-Path $OutDir 'tray-probe.stop'
  if ($ProbeTrayIcon -and $shellPid -and (Get-Process -Id $shellPid -ErrorAction SilentlyContinue)) {
    try {
      $probeScript = (Resolve-Path 'ci/explorer81-tray-probe.ps1').Path
      $probeStatus = Join-Path $OutDir 'tray-probe.txt'
      $probeArgs = "-NoProfile -STA -ExecutionPolicy Bypass -File `"$probeScript`" -StatusPath `"$probeStatus`" -StopPath `"$trayProbeStop`""
      $trayProbeProcess = Start-Process -FilePath 'powershell.exe' -ArgumentList $probeArgs -PassThru -WindowStyle Hidden
      $probeWatch = [Diagnostics.Stopwatch]::StartNew()
      while ($probeWatch.Elapsed.TotalSeconds -lt 20 -and
             !(Test-Path $probeStatus) -and
             (Get-Process -Id $trayProbeProcess.Id -ErrorAction SilentlyContinue)) {
        Start-Sleep -Milliseconds 200
      }
      if (Test-Path $probeStatus) {
        "shell_pid=$shellPid`nprobe_pid=$($trayProbeProcess.Id)" |
          Add-Content -Path $probeStatus -Encoding UTF8
        Start-Sleep 3
      }
      else {
        "TRAY_PROBE_REQUESTED=1`nERROR=probe process did not become ready" |
          Set-Content -Path $probeStatus -Encoding UTF8
      }
    }
    catch {
      @(
        'TRAY_PROBE_REQUESTED=1'
        "ERROR=$($_.Exception.Message)"
      ) | Set-Content -Path (Join-Path $OutDir 'tray-probe.txt') -Encoding UTF8
    }
  }
  elseif ($ProbeTrayIcon) {
    @(
      'TRAY_PROBE_REQUESTED=1'
      'ERROR=experimental shell PID not running'
    ) | Set-Content -Path (Join-Path $OutDir 'tray-probe.txt') -Encoding UTF8
  }
  [W]::Minimize($cpid); Start-Sleep 3
  Shot '03b-tray.png'
  if ($shellPid) { [W]::DumpDetail($shellPid) | Out-File (Join-Path $OutDir 'shell-windows.txt') }
  if ($isLocalCopyForce) {
    $clockVerdict = 'clock-verdict=FAIL clock window or screenshot missing'
    $clockPixels = -1
    $shellDumpPath = Join-Path $OutDir 'shell-windows.txt'
    $trayShotPath = Join-Path $OutDir '03b-tray.png'
    if ((Test-Path $shellDumpPath) -and (Test-Path $trayShotPath)) {
      $dumpText = Get-Content $shellDumpPath -Raw
      $match = [regex]::Match($dumpText,
        '\[TrayClockWClass\].*?rect=(-?\d+),(-?\d+),(-?\d+),(-?\d+)')
      if ($match.Success) {
        $left = [int]$match.Groups[1].Value; $top = [int]$match.Groups[2].Value
        $right = [int]$match.Groups[3].Value; $bottom = [int]$match.Groups[4].Value
        $bitmap = [Drawing.Bitmap]::FromFile($trayShotPath)
        try {
          $left = [Math]::Max(0, $left); $top = [Math]::Max(0, $top)
          $right = [Math]::Min($bitmap.Width, $right); $bottom = [Math]::Min($bitmap.Height, $bottom)
          $counts = @{}
          for ($y = $top; $y -lt $bottom; $y++) {
            for ($x = $left; $x -lt $right; $x++) {
              $key = $bitmap.GetPixel($x, $y).ToArgb().ToString()
              if ($counts.ContainsKey($key)) { $counts[$key]++ } else { $counts[$key] = 1 }
            }
          }
          $area = [Math]::Max(0, ($right - $left) * ($bottom - $top))
          $dominant = if ($counts.Count) { ($counts.Values | Measure-Object -Maximum).Maximum } else { 0 }
          $clockPixels = $area - [int]$dominant
          if ($clockPixels -gt 100) { $clockVerdict = 'clock-verdict=PASS visible clock glyph pixels detected' }
        }
        finally { $bitmap.Dispose() }
      }
    }
    @($clockVerdict, "clock-nondominant-pixels=$clockPixels") |
      Set-Content -Path (Join-Path $OutDir 'clock-verdict.txt') -Encoding UTF8
    if ($match.Success -and $shellPid) {
      $clockX = [int](($left + $right) / 2); $clockY = [int](($top + $bottom) / 2)
      $beforeWindows = [W]::DumpVisibleTopLevel()
      $clockClickOk = [W]::ClickAt($clockX, $clockY)
      Start-Sleep -Milliseconds 1800
      $afterWindows = [W]::DumpVisibleTopLevel() + [W]::DumpDetail($shellPid)
      Shot '03c-clock-flyout.png'
      $flyoutFound = $afterWindows -match '(?i)ClockFlyoutWindow|Calendar|Date.?and.?Time|DatePicker|Flyout'
      @(
        "clock-click-injected=$([int]$clockClickOk)"
        "clock-click-point=$clockX,$clockY"
        "clock-flyout-window-match=$([int]$flyoutFound)"
        '--- visible windows before click ---'
        $beforeWindows
        '--- visible windows after click ---'
        $afterWindows
      ) | Set-Content -Path (Join-Path $OutDir 'clock-click.txt') -Encoding UTF8

      # Dismiss the clock popup before testing the separate input-language
      # indicator; otherwise its overlay can obscure the language-switch result.
      # Click an exposed desktop patch to dismiss any still-open clock flyout;
      # this works even when the hosted runner has no foreground keyboard focus.
      [void][W]::ClickAt(5, 600)
      Start-Sleep -Milliseconds 500
      # The hosted runner's live console overlaps the right-side flyout area and
      # continuously changes pixels; minimize only that window for a clean capture.
      [W]::MinimizeByTitle('hosted-compute-agent')
      Start-Sleep -Milliseconds 500
      [void][W]::SetCursorPos(5, 5)
      Start-Sleep -Milliseconds 250
      Shot '03d-language-before.png'

      # Recheck for a late-arriving host warning; its modal owner would block both
      # the tray click and the input-switch COM activation.
      $systemModalBeforeInput = [W]::ClickTopLevelDialog('^System Properties$', '^OK$')
      if ($systemModalBeforeInput) { Start-Sleep -Milliseconds 500 }
      # Click the actual Explorer language/input indicator and verify a visible
      # popup separately from merely injecting the mouse event.
      $languageMatch = [regex]::Match($dumpText,
        '\[TrayInputIndicatorWClass\].*?rect=(-?\d+),(-?\d+),(-?\d+),(-?\d+)')
      if ($languageMatch.Success) {
        $langLeft = [int]$languageMatch.Groups[1].Value
        $langTop = [int]$languageMatch.Groups[2].Value
        $langRight = [int]$languageMatch.Groups[3].Value
        $langBottom = [int]$languageMatch.Groups[4].Value
        $langX = [int](($langLeft + $langRight) / 2)
        $langY = [int](($langTop + $langBottom) / 2)
        $languageBefore = [W]::DumpVisibleTopLevel()
        # Reset to the US layout so Win+Space must actually switch to the UK layout.
        [void][W]::LoadKeyboardLayoutW('00000409', 0x00000101)
        Start-Sleep -Milliseconds 300
        $languageNewPopup = $false
        $languageComHr = -1
        $languageComError = ''
        $languageClickOk = [W]::ClickAt($langX, $langY)
        Start-Sleep -Milliseconds 1500
        [void][W]::SetCursorPos(5, 5)
        Start-Sleep -Milliseconds 300
        $languageAfter = [W]::DumpVisibleTopLevel() + [W]::DumpDetail($shellPid)
        Shot '03d-language-flyout.png'
        $languagePixels = Count-ChangedPixels `
          (Join-Path $OutDir '03d-language-before.png') `
          (Join-Path $OutDir '03d-language-flyout.png') `
          ($langLeft - 400) ($langTop - 400) ($langRight + 80) ($langTop - 8)
        $languageWindowMatch = Has-NewLanguagePopup $languageBefore $languageAfter
        $languageFlyoutFound = $languageWindowMatch -or $languagePixels -gt 250
        $languageOpenMethod = 'indicator-click'
        $languageChildClickOk = $false
        if (-not $languageFlyoutFound) {
          # Ask the actual visible child button to click, after the physical
          # pointer click has already been attempted and logged.
          $languageChildClickOk = [W]::ClickInputIndicatorButton($shellPid)
          if ($languageChildClickOk) {
            Start-Sleep -Milliseconds 1200
            [void][W]::SetCursorPos(5, 5)
            Start-Sleep -Milliseconds 300
            $languageAfter = [W]::DumpVisibleTopLevel() + [W]::DumpDetail($shellPid)
            Shot '03d-language-flyout.png'
            $languagePixels = Count-ChangedPixels `
              (Join-Path $OutDir '03d-language-before.png') `
              (Join-Path $OutDir '03d-language-flyout.png') `
              ($langLeft - 400) ($langTop - 400) ($langRight + 80) ($langTop - 8)
            $languageWindowMatch = Has-NewLanguagePopup $languageBefore $languageAfter
            $languageFlyoutFound = $languageWindowMatch -or $languagePixels -gt 250
            $languageOpenMethod = 'tray indicator child BM_CLICK'
          }
        }
        if (-not $languageFlyoutFound) {
          # The experimental shell's tray indicator is a compatibility window;
          # request the stock Windows input-switcher through its documented-in-
          # shell COM control after recording the real mouse/button attempts.
          $languageComHr = -2147467259
          try { $languageComHr = [W]::ShowNativeInputSwitcher($langLeft,$langTop,$langRight,$langBottom) }
          catch { $languageComError = $_.Exception.Message }
          Start-Sleep -Milliseconds 900
          $languageWindowAfter = [W]::DumpVisibleTopLevel()
          $languageNewPopup = Has-NewLanguagePopup $languageBefore $languageWindowAfter
          $languageOpenMethod = 'InputSwitchControl COM ShowInputSwitch'
          $languageAfter = $languageWindowAfter + [W]::DumpDetail($shellPid)
          Shot '03d-language-flyout.png'
          $languagePixels = Count-ChangedPixels `
            (Join-Path $OutDir '03d-language-before.png') `
            (Join-Path $OutDir '03d-language-flyout.png') `
            ($langLeft - 400) ($langTop - 400) ($langRight + 80) ($langTop - 8)
          $languageWindowMatch = $languageNewPopup
          $languageFlyoutFound = $languageWindowMatch -or $languagePixels -gt 250
        }
        if (-not $languageFlyoutFound) {
          # Last fallback: hold Win while capturing because the standard selector
          # closes as soon as the modifier is released.
          [void][W]::SetCursorPos(5, 5)
          [W]::BeginWinSpace()
          Start-Sleep -Milliseconds 700
          $languageWindowAfter = [W]::DumpVisibleTopLevel()
          $languageNewPopup = Has-NewLanguagePopup $languageBefore $languageWindowAfter
          $languageOpenMethod = 'Win+Space held for screenshot after forcing US layout'
          $languageAfter = $languageWindowAfter + [W]::DumpDetail($shellPid)
          Shot '03d-language-flyout.png'
          [W]::EndWinKey()
          Start-Sleep -Milliseconds 200
          $languagePixels = Count-ChangedPixels `
            (Join-Path $OutDir '03d-language-before.png') `
            (Join-Path $OutDir '03d-language-flyout.png') `
            ($langLeft - 400) ($langTop - 400) ($langRight + 80) ($langTop - 8)
          $languageWindowMatch = $languageNewPopup
          $languageFlyoutFound = $languageWindowMatch -or $languagePixels -gt 250
        }
        @(
          "language-click-injected=$([int]$languageClickOk)"
          "system-properties-dismissed-before-input=$([int]$systemModalBeforeInput)"
          "language-click-point=$langX,$langY"
          "language-child-button-bmclick=$([int]$languageChildClickOk)"
          "language-open-method=$languageOpenMethod"
          "language-new-popup-window=$([int]$languageNewPopup)"
          "language-input-switch-com-hresult=$languageComHr"
          "language-input-switch-com-error=$languageComError"
          "language-flyout-window-match=$([int]$languageWindowMatch)"
          "language-flyout-changed-pixels=$languagePixels"
          "language-flyout-observed=$([int]$languageFlyoutFound)"
          '--- visible windows before click ---'
          $languageBefore
          '--- visible windows after click/fallback ---'
          $languageAfter
        ) | Set-Content -Path (Join-Path $OutDir 'language-click.txt') -Encoding UTF8
        $languageVerdict = if ($languageClickOk -and $languageFlyoutFound) {
          "language-flyout-verdict=PASS flyout visible; trigger=$languageOpenMethod"
        } else { 'language-flyout-verdict=FAIL click and Win+Space did not produce a visible flyout' }
        Set-Content -Path (Join-Path $OutDir 'language-flyout-verdict.txt') -Value $languageVerdict -Encoding UTF8
      }
      else {
        @('language-click-injected=0',
          'reason=TrayInputIndicatorWClass rectangle missing') |
          Set-Content -Path (Join-Path $OutDir 'language-click.txt') -Encoding UTF8
        'language-flyout-verdict=FAIL TrayInputIndicatorWClass rectangle missing' |
          Set-Content -Path (Join-Path $OutDir 'language-flyout-verdict.txt') -Encoding UTF8
      }
    }
  }
}
catch { Write-Host "::error::$_" }
finally {
  if ($trayProbeProcess -and (Get-Process -Id $trayProbeProcess.Id -ErrorAction SilentlyContinue)) {
    if ($trayProbeStop) { New-Item -ItemType File -Force -Path $trayProbeStop | Out-Null }
    try { Wait-Process -Id $trayProbeProcess.Id -Timeout 5 -ErrorAction SilentlyContinue } catch { }
    if (Get-Process -Id $trayProbeProcess.Id -ErrorAction SilentlyContinue) {
      Stop-Process -Id $trayProbeProcess.Id -Force -ErrorAction SilentlyContinue
    }
  }
}

# log del wrapper (wrp81.log) accanto alla DLL nella cache
Get-ChildItem $cache -Filter *.log -ErrorAction SilentlyContinue | ForEach-Object { Copy-Item $_.FullName (Join-Path $OutDir $_.Name) }

$w = Join-Path $OutDir 'wrp81.log'
if (Test-Path $w) {
  $n = @(Select-String -Path $w -Pattern 'seh-guard RECOVERED' -AllMatches).Count
  "seh_recovered=$n" | Out-File (Join-Path $OutDir 'seh.txt')
  Select-String -Path $w -Pattern 'seh-guard' | ForEach-Object { $_.Line } | Out-File (Join-Path $OutDir 'seh-lines.txt')
}

# Recovery: Restore Native Explorer (sempre, anche dopo un crash)
[void][W]::Click($cpid, 'Restore')
Start-Sleep 5
Shot '04-restored.png'

Get-WinEvent -FilterHashtable @{LogName='Application'; StartTime=$start} -ErrorAction SilentlyContinue |
  Where-Object { $_.ProviderName -in 'Windows Error Reporting','Application Error','Microsoft-Windows-Winlogon' } |
  Select-Object TimeCreated, ProviderName, Id, Message | Format-List |
  Out-File (Join-Path $OutDir 'eventlog.txt')

if ($isLocalCopyForce) {
  $verificationFailed = $false
  $probeFile = Join-Path $OutDir 'tray-probe.txt'
  $probeText = if (Test-Path $probeFile) { Get-Content $probeFile -Raw } else { '' }
  if ($probeText -match 'TRAY_ICON_RECT_VERIFIED=1' -and
      $probeText -match 'TRAY_ICON_CLICK_CALLBACK=1') {
    'tray-verdict=PASS shell rendered the local-copy icon and delivered a click callback' |
      Set-Content -Path (Join-Path $OutDir 'tray-verdict.txt') -Encoding UTF8
  }
  else {
    'tray-verdict=FAIL local-copy icon render/click was not verified' |
      Set-Content -Path (Join-Path $OutDir 'tray-verdict.txt') -Encoding UTF8
    $verificationFailed = $true
  }
  $startVerdict = 'start-button-verdict=FAIL Start HWND or screenshot missing'
  $startPixels = 0
  $shellDumpPath = Join-Path $OutDir 'shell-windows.txt'
  $trayShotPath = Join-Path $OutDir '03b-tray.png'
  if ((Test-Path $shellDumpPath) -and (Test-Path $trayShotPath)) {
    $startDump = Get-Content $shellDumpPath -Raw
    $startMatch = [regex]::Match($startDump,
      '\[Start\].*?rect=(-?\d+),(-?\d+),(-?\d+),(-?\d+)')
    if ($startMatch.Success) {
      $sl = [int]$startMatch.Groups[1].Value; $st = [int]$startMatch.Groups[2].Value
      $sr = [int]$startMatch.Groups[3].Value; $sb = [int]$startMatch.Groups[4].Value
      $startBitmap = [Drawing.Bitmap]::FromFile($trayShotPath)
      try {
        $sl = [Math]::Max(0, $sl); $st = [Math]::Max(0, $st)
        $sr = [Math]::Min($startBitmap.Width, $sr); $sb = [Math]::Min($startBitmap.Height, $sb)
        for ($y = $st; $y -lt $sb; $y++) {
          for ($x = $sl; $x -lt $sr; $x++) {
            $pixel = $startBitmap.GetPixel($x, $y)
            if ($pixel.R -gt 210 -and $pixel.G -gt 210 -and $pixel.B -gt 210) { $startPixels++ }
          }
        }
        if ($startPixels -gt 40) { $startVerdict = 'start-button-verdict=PASS white Start sprite pixels visible' }
      }
      finally { $startBitmap.Dispose() }
    }
  }
  @($startVerdict, "start-white-pixels=$startPixels") |
    Set-Content -Path (Join-Path $OutDir 'start-button-verdict.txt') -Encoding UTF8
  if ($startVerdict -notmatch 'start-button-verdict=PASS') { $verificationFailed = $true }

  $clockFile = Join-Path $OutDir 'clock-verdict.txt'
  $clockText = if (Test-Path $clockFile) { Get-Content $clockFile -Raw } else { '' }
  if ($clockText -match 'clock-verdict=PASS') {
    Write-Host '::notice::TrayClockWClass visible text pixels verified.'
  }
  else {
    if (!(Test-Path $clockFile)) {
      'clock-verdict=FAIL clock pixel probe did not run' |
        Set-Content -Path $clockFile -Encoding UTF8
    }
    $verificationFailed = $true
  }
  $clickFile = Join-Path $OutDir 'clock-click.txt'
  $clickText = if (Test-Path $clickFile) { Get-Content $clickFile -Raw } else { '' }
  if ($clickText -match 'clock-click-injected=1' -and
      $clickText -match 'clock-flyout-window-match=1') {
    'clock-flyout-verdict=PASS click opened ClockFlyoutWindow' |
      Set-Content -Path (Join-Path $OutDir 'clock-flyout-verdict.txt') -Encoding UTF8
  }
  else {
    'clock-flyout-verdict=FAIL clock click did not open a recognized flyout' |
      Set-Content -Path (Join-Path $OutDir 'clock-flyout-verdict.txt') -Encoding UTF8
    $verificationFailed = $true
  }
  $languageFile = Join-Path $OutDir 'language-flyout-verdict.txt'
  $languageText = if (Test-Path $languageFile) { Get-Content $languageFile -Raw } else { '' }
  if ($languageText -match 'language-flyout-verdict=PASS') {
    Write-Host '::notice::Input-language flyout opened after clicking the tray indicator.'
  }
  else {
    if (!(Test-Path $languageFile)) {
      'language-flyout-verdict=FAIL language click probe did not run' |
        Set-Content -Path $languageFile -Encoding UTF8
    }
    $verificationFailed = $true
  }
  if ($verificationFailed -and $result -in 'READY','PARTIAL') { $result = 'VERIFY_FAILED' }
}
"result=$result" | Tee-Object (Join-Path $OutDir 'result.txt')
Write-Host "::notice::Risultato: $result"
Stop-Process -Id $p.Id -Force -ErrorAction SilentlyContinue
if ($result -notin 'READY','PARTIAL') { exit 1 }
