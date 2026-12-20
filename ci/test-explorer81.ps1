param([string]$OutDir = "$env:TEMP\e81", [string]$CustomDll = '')
$ErrorActionPreference = 'Continue'
New-Item -ItemType Directory -Force $OutDir | Out-Null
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
  [DllImport("user32")] static extern void keybd_event(byte vk, byte scan, uint flags, UIntPtr extra);
  [DllImport("user32")] static extern bool IsWindowVisible(IntPtr h);
  static string T(IntPtr h){var s=new StringBuilder(256);GetWindowText(h,s,256);return s.ToString().Replace("&","");}
  static string C(IntPtr h){var s=new StringBuilder(256);GetClassName(h,s,256);return s.ToString();}
  static List<IntPtr> All(uint pid){
    var r=new List<IntPtr>();
    EnumWindows((h,l)=>{uint p;GetWindowThreadProcessId(h,out p);
      if(p==pid&&IsWindowVisible(h)){r.Add(h);EnumChildWindows(h,(c,l2)=>{r.Add(c);return true;},IntPtr.Zero);}
      return true;},IntPtr.Zero);
    return r;}
  [DllImport("user32")] static extern bool GetWindowRect(IntPtr h, out RC r);
  [DllImport("user32")] static extern IntPtr SendMessage(IntPtr h,uint m,IntPtr w,IntPtr l);
  [StructLayout(LayoutKind.Sequential)] public struct RC { public int L,T,R,B; }
  static void Walk(IntPtr h,int d,StringBuilder sb){
    RC r; GetWindowRect(h,out r);
    string extra = C(h)=="ToolbarWindow32" ? " tbcount="+SendMessage(h,0x0418,IntPtr.Zero,IntPtr.Zero).ToInt64() : "";
    sb.AppendLine(new string(' ',d*2)+h.ToInt64().ToString("x")+" ["+C(h)+"] '"+T(h)+"' vis="+(IsWindowVisible(h)?1:0)+" rect="+r.L+","+r.T+","+r.R+","+r.B+extra);
    EnumChildWindows(h,(c,l)=>{ IntPtr par=GetParent(c); if(par==h) Walk(c,d+1,sb); return true;},IntPtr.Zero);}
  [DllImport("user32")] static extern IntPtr GetParent(IntPtr h);
  public static string DumpDetail(uint pid){var sb=new StringBuilder();
    EnumWindows((h,l)=>{uint p;GetWindowThreadProcessId(h,out p); if(p==pid) Walk(h,0,sb); return true;},IntPtr.Zero);
    return sb.ToString();}
  public static void Minimize(uint pid){
    EnumWindows((h,l)=>{uint p;GetWindowThreadProcessId(h,out p); if(p==pid&&IsWindowVisible(h)) PostMessage(h,0x112,(IntPtr)0xF020,IntPtr.Zero); return true;},IntPtr.Zero);}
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
  public static bool ClickIndicator(uint pid,string parentClass){
    bool clicked=false;
    foreach(var h in All(pid)){
      if(C(h)!=parentClass) continue;
      EnumChildWindows(h,(child,l)=>{
        if(C(child)=="Button") { clicked=PostMessage(child,0xF5,IntPtr.Zero,IntPtr.Zero); return false; }
        return true;
      },IntPtr.Zero);
      if(clicked) return true;
    }
    return false;}
  public static void BeginWinSpace(){
    keybd_event(0x5B,0,0,UIntPtr.Zero); keybd_event(0x20,0,0,UIntPtr.Zero);
    keybd_event(0x20,0,2,UIntPtr.Zero); }
  public static void EndWin(){ keybd_event(0x5B,0,2,UIntPtr.Zero); }
}
'@

Add-Type -Path (Resolve-Path 'ci/TrayIconProbe.cs')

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

$start = Get-Date
$env:WRP81_SEH_SELFTEST = '1'   # letto solo dalla build con guardia SEH
$p = Start-Process $exe -ArgumentList @('--manifest',$man,'--cache',$cache,'--log',$log) -PassThru
Start-Sleep 5
Shot '01-controller.png'
$cpid = [uint32]$p.Id
[W]::Dump($cpid) | Tee-Object -FilePath (Join-Path $OutDir 'controls.txt')
# Baseline evidence from the genuine Windows Explorer taskbar before switching shells.
$nativeProc = Get-CimInstance Win32_Process -Filter "Name='explorer.exe'" -ErrorAction SilentlyContinue |
  Where-Object { $_.ExecutablePath -ieq "$env:WINDIR\explorer.exe" } | Select-Object -First 1
if ($nativeProc) {
  [W]::DumpDetail([uint32]$nativeProc.ProcessId) | Out-File (Join-Path $OutDir 'native-shell-windows.txt')
  Shot '00-native.png'
}

# Test the legacy auto-hide policy without leaving user settings changed.
$trayRegPath = 'Software\Microsoft\Windows\CurrentVersion\Explorer'
$trayReg = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey($trayRegPath, $true)
if (-not $trayReg) { $trayReg = [Microsoft.Win32.Registry]::CurrentUser.CreateSubKey($trayRegPath) }
$trayPolicyBefore = $trayReg.GetValue('EnableAutoTray', $null)
$trayPolicyHadValue = $null -ne $trayPolicyBefore
$trayPolicyKind = if ($trayPolicyHadValue) { $trayReg.GetValueKind('EnableAutoTray') } else { [Microsoft.Win32.RegistryValueKind]::DWord }
$trayReg.SetValue('EnableAutoTray', 0, [Microsoft.Win32.RegistryValueKind]::DWord)
$trayReg.Flush(); $trayReg.Dispose()
"EnableAutoTray_before=$trayPolicyBefore`nEnableAutoTray_during=0" | Set-Content (Join-Path $OutDir 'tray-policy.txt')

# Temporarily add Italian as a second input layout so the language switcher
# flyout can be exercised on runners configured with a single US layout.
$preloadPath = 'Keyboard Layout\Preload'
$preload = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey($preloadPath, $true)
if (-not $preload) { $preload = [Microsoft.Win32.Registry]::CurrentUser.CreateSubKey($preloadPath) }
$preloadValues = @($preload.GetValueNames())
$existingLayouts = @($preloadValues | ForEach-Object { [string]$preload.GetValue($_) })
$addedLayoutValue = $null
if ($existingLayouts -notcontains '00000410') {
  $layoutIndex = 1
  while ($preloadValues -contains [string]$layoutIndex) { $layoutIndex++ }
  $preload.SetValue([string]$layoutIndex, '00000410', [Microsoft.Win32.RegistryValueKind]::String)
  $addedLayoutValue = [string]$layoutIndex
  $preload.Flush()
}
$preload.Dispose()
$originalUserLanguageList = $null
$languageListConfigured = $false
$languageListNote = 'Set-WinUserLanguageList unavailable'
try {
  if (Get-Command Set-WinUserLanguageList -ErrorAction Stop) {
    $originalUserLanguageList = Get-WinUserLanguageList
    $testUserLanguageList = Get-WinUserLanguageList
    if (@($testUserLanguageList | ForEach-Object { $_.LanguageTag }) -notcontains 'it-IT') {
      $testUserLanguageList.Add('it-IT')
    }
    Set-WinUserLanguageList -LanguageList $testUserLanguageList -Force -ErrorAction Stop
    $languageListConfigured = $true
    $languageListNote = 'user input language list updated'
  }
} catch { $languageListNote = $_.Exception.Message }
"temporary_italian_layout_added=$([bool]$addedLayoutValue)`nadded_value_name=$addedLayoutValue`nexisting_layouts=$($existingLayouts -join ',')`nuser_language_list_configured=$languageListConfigured`nuser_language_list_note=$languageListNote" | Set-Content (Join-Path $OutDir 'input-layout-test.txt')

$result = 'FAIL'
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
  Shot '03-shell.png'
  $shellPid = $null
  if ((Get-Content $log -Raw) -match 'launched experimental Explorer PID (\d+)') { $shellPid = [uint32]$Matches[1] }
  [W]::Minimize($cpid); Start-Sleep 3
  if ($shellPid) {
    $before = [W]::DumpDetail($shellPid)
    $before | Out-File (Join-Path $OutDir 'shell-windows-before-probe.txt')
    # The Explorer 8.1 Start button is an existing child of Shell_TrayWnd.
    # Assert its visibility and non-zero bounds; do not create a duplicate.
    $startLine = [regex]::Match($before, '(?m)^\s*[0-9a-fA-F]+ \[Start\].*$').Value
    $startRect = [regex]::Match($startLine, 'vis=1 rect=(-?\d+),(-?\d+),(-?\d+),(-?\d+)')
    $startVisible = $false
    if ($startRect.Success) {
      $startVisible = ([int]$startRect.Groups[3].Value -gt [int]$startRect.Groups[1].Value) -and
                      ([int]$startRect.Groups[4].Value -gt [int]$startRect.Groups[2].Value)
    }
    $wrapperLog = Join-Path $cache 'wrp81.log'
    $spriteLoaded = (Test-Path $wrapperLog) -and
      ((Get-Content $wrapperLog -Raw -ErrorAction SilentlyContinue) -match 'loaded 3-frame Win8.1 Start sprite')
    @("existing_start_hwnd_found=$([bool]$startLine)",
      "visible_with_nonzero_bounds=$startVisible",
      "taskbar_recreation_sprite_loaded=$spriteLoaded",
      "start_window=$startLine") | Set-Content (Join-Path $OutDir 'start-button.txt')
    if (-not $startVisible) { throw 'pulsante Start esistente non visibile o senza dimensioni (vedi start-button.txt)' }
    if (-not $spriteLoaded) { throw 'sprite Start 8.1 da Taskbar Recreation non caricato (vedi start-button.txt e wrp81.log)' }
    $beforeCount = 0
    [regex]::Matches($before, 'tbcount=(\d+)') | ForEach-Object { $beforeCount += [int]$_.Groups[1].Value }
    $probeAdded = $false
    try {
      [TrayIconProbe]::EnumerateTrayItems() | Set-Content (Join-Path $OutDir 'tray-notify-items-before.txt')
      $probeAdded = [TrayIconProbe]::Add($cpid)
      [TrayIconProbe]::EnumerateTrayItems() | Set-Content (Join-Path $OutDir 'tray-notify-items-after.txt')
      Start-Sleep 4
      $after = [W]::DumpDetail($shellPid)
      $after | Out-File (Join-Path $OutDir 'shell-windows.txt')
      $afterCount = 0
      [regex]::Matches($after, 'tbcount=(\d+)') | ForEach-Object { $afterCount += [int]$_.Groups[1].Value }
      $delta = $afterCount - $beforeCount
      "probe_added=$probeAdded`nbefore_toolbar_buttons=$beforeCount`nafter_toolbar_buttons=$afterCount`nprobe_toolbar_delta=$delta`nprobe_visible=$(($probeAdded -and $delta -gt 0))`n" | Set-Content (Join-Path $OutDir 'tray-layout-experiment.txt')
      Shot '03b-tray.png'
      $inputClicked = [W]::ClickIndicator($shellPid, 'TrayInputIndicatorWClass')
      "input_indicator_clicked=$inputClicked`nsecond_layout_added=$([bool]$addedLayoutValue)" | Set-Content (Join-Path $OutDir 'language-flyout-test.txt')
      Start-Sleep 3
      [W]::DumpDetail($shellPid) | Out-File (Join-Path $OutDir 'language-flyout-windows.txt')
      Shot '05-language-flyout.png'
      [W]::BeginWinSpace()
      try { Start-Sleep 1; Shot '06-language-winspace.png' }
      finally { [W]::EndWin() }
    }
    finally {
      [void][TrayIconProbe]::Remove()
      [TrayIconProbe]::Status | Set-Content (Join-Path $OutDir 'tray-probe.txt')
    }
  }
}
catch { Write-Host "::error::$_" }

# log del wrapper (wrp81.log) accanto alla DLL nella cache
Get-ChildItem $cache -Filter *.log -ErrorAction SilentlyContinue | ForEach-Object { Copy-Item $_.FullName (Join-Path $OutDir $_.Name) }

$w = Join-Path $OutDir 'wrp81.log'
if (Test-Path $w) {
  $n = @(Select-String -Path $w -Pattern 'seh-guard RECOVERED' -AllMatches).Count
  "seh_recovered=$n" | Out-File (Join-Path $OutDir 'seh.txt')
  Select-String -Path $w -Pattern 'seh-guard' | ForEach-Object { $_.Line } | Out-File (Join-Path $OutDir 'seh-lines.txt')
}

# Restore the original per-user setting before the native shell is relaunched.
$trayReg = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey($trayRegPath, $true)
if (-not $trayReg) { $trayReg = [Microsoft.Win32.Registry]::CurrentUser.CreateSubKey($trayRegPath) }
if ($trayPolicyHadValue) { $trayReg.SetValue('EnableAutoTray', $trayPolicyBefore, $trayPolicyKind) }
else { $trayReg.DeleteValue('EnableAutoTray', $false) }
$trayReg.Flush(); $trayReg.Dispose()
"EnableAutoTray_after_restore=$trayPolicyBefore`noriginal_value_restored=True" | Add-Content (Join-Path $OutDir 'tray-policy.txt')
if ($addedLayoutValue) {
  $preload = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey($preloadPath, $true)
  if ($preload) { $preload.DeleteValue($addedLayoutValue, $false); $preload.Flush(); $preload.Dispose() }
}
if ($languageListConfigured -and $originalUserLanguageList) {
  Set-WinUserLanguageList -LanguageList $originalUserLanguageList -Force -ErrorAction SilentlyContinue
}

# Recovery: Restore Native Explorer (sempre, anche dopo un crash)
[void][W]::Click($cpid, 'Restore')
Start-Sleep 5
Shot '04-restored.png'

Get-WinEvent -FilterHashtable @{LogName='Application'; StartTime=$start} -ErrorAction SilentlyContinue |
  Where-Object { $_.ProviderName -in 'Windows Error Reporting','Application Error','Microsoft-Windows-Winlogon' } |
  Select-Object TimeCreated, ProviderName, Id, Message | Format-List |
  Out-File (Join-Path $OutDir 'eventlog.txt')

"result=$result" | Tee-Object (Join-Path $OutDir 'result.txt')
Write-Host "::notice::Risultato: $result"
Stop-Process -Id $p.Id -Force -ErrorAction SilentlyContinue
if ($result -notin 'READY','PARTIAL') { exit 1 }
