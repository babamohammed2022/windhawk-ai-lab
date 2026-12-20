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
  [DllImport("user32")] static extern bool GetClientRect(IntPtr h, out RC r);
  [DllImport("user32")] static extern int MapWindowPoints(IntPtr from, IntPtr to, ref RC r, uint count);
  [DllImport("user32")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int cx, int cy, uint flags);
  [DllImport("user32")] static extern IntPtr FindWindow(string cls, string title);
  [DllImport("user32")] static extern IntPtr FindWindowEx(IntPtr parent, IntPtr after, string cls, string title);
  [DllImport("user32")] static extern IntPtr SendMessage(IntPtr h,uint m,IntPtr w,IntPtr l);
  [StructLayout(LayoutKind.Sequential)] public struct RC { public int L,T,R,B; }
  static void Place(IntPtr h, IntPtr p, int x, int y, int w, int ht, StringBuilder sb) {
    if (h == IntPtr.Zero) return;
    SetWindowPos(h, IntPtr.Zero, x, y, w, ht, 0x0014);
    sb.AppendLine("place hwnd="+h.ToInt64().ToString("x")+" class="+C(h)+" rect="+x+","+y+","+(x+w)+","+(y+ht));
  }
  public static string ExpandExistingTray() {
    var sb=new StringBuilder();
    IntPtr tray=FindWindow("Shell_TrayWnd",null);
    IntPtr notify=FindWindowEx(tray,IntPtr.Zero,"TrayNotifyWnd",null);
    IntPtr rebar=FindWindowEx(tray,IntPtr.Zero,"ReBarWindow32",null);
    if(tray==IntPtr.Zero||notify==IntPtr.Zero) return "tray/notify missing";
    RC tr; GetClientRect(tray,out tr);
    int taskH=tr.B-tr.T, desired=Math.Min(256,Math.Max(220,tr.R/4));
    int left=tr.R-desired;
    Place(notify,tray,left,0,desired,taskH,sb);
    if(rebar!=IntPtr.Zero) Place(rebar,tray,50,0,left-50,taskH,sb);
    IntPtr arrow=FindWindowEx(notify,IntPtr.Zero,"Button",null);
    IntPtr clock=FindWindowEx(notify,IntPtr.Zero,"TrayClockWClass",null);
    IntPtr desk=FindWindowEx(notify,IntPtr.Zero,"TrayShowDesktopButtonWClass",null);
    IntPtr input=FindWindowEx(notify,IntPtr.Zero,"TrayInputIndicatorWClass",null);
    IntPtr pager=FindWindowEx(notify,IntPtr.Zero,"SysPager",null);
    IntPtr sys=FindWindowEx(notify,IntPtr.Zero,"ToolbarWindow32","System Promoted Notification Area");
    IntPtr user=pager==IntPtr.Zero?IntPtr.Zero:FindWindowEx(pager,IntPtr.Zero,"ToolbarWindow32",null);
    int arrowW=13, inputW=36, clockW=70, deskW=8;
    Place(arrow,notify,0,(taskH-38)/2,arrowW,38,sb);
    int inputX=desired-deskW-clockW-inputW;
    int iconsW=Math.Max(0,inputX-arrowW);
    int userW=iconsW/2, sysW=iconsW-userW;
    Place(pager,notify,arrowW,0,userW,taskH,sb);
    Place(user,pager,0,0,userW,taskH,sb);
    Place(sys,notify,arrowW+userW,0,sysW,taskH,sb);
    Place(input,notify,inputX,(taskH-38)/2,inputW,38,sb);
    Place(clock,notify,desired-deskW-clockW,(taskH-38)/2,clockW,38,sb);
    Place(desk,notify,desired-deskW,0,deskW,taskH,sb);
    // SetWindowPos delivers WM_SIZE to each existing HWND; avoid TB_AUTOSIZE,
    // which can collapse a toolbar before its hosted buttons are enumerated.
    return sb.ToString();
  }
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

$start = Get-Date
# Test temporaneo della preferenza Windows che disabilita l'overflow automatico
# delle icone inattive. Salviamo e ripristiniamo il valore HKCU al termine.
$trayReg = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Explorer'
$oldAutoTray = Get-ItemPropertyValue -Path $trayReg -Name EnableAutoTray -ErrorAction SilentlyContinue
$hadAutoTray = $null -ne $oldAutoTray
New-Item -Path $trayReg -Force | Out-Null
New-ItemProperty -Path $trayReg -Name EnableAutoTray -PropertyType DWord -Value 0 -Force | Out-Null
"EnableAutoTray=0; original_present=$hadAutoTray; original_value=$oldAutoTray" | Set-Content (Join-Path $OutDir 'tray-policy.txt')
$env:WRP81_SEH_SELFTEST = '1'   # letto solo dalla build con guardia SEH
$p = Start-Process $exe -ArgumentList @('--manifest',$man,'--cache',$cache,'--log',$log) -PassThru
Start-Sleep 5
Shot '01-controller.png'
$cpid = [uint32]$p.Id
[W]::Dump($cpid) | Tee-Object -FilePath (Join-Path $OutDir 'controls.txt')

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
  $trayProbe = $null
  [W]::Minimize($cpid); Start-Sleep 3
  if ($shellPid) {
    try {
      # Add one temporary notification icon through the documented WinForms
      # NotifyIcon/Shell_NotifyIcon path. This tests the shell's existing tray;
      # it does not create or replace TrayNotifyWnd, SysPager, or the clock.
      Add-Type -AssemblyName System.Windows.Forms, System.Drawing
      $trayProbe = New-Object System.Windows.Forms.NotifyIcon
      $trayProbe.Icon = [System.Drawing.SystemIcons]::Information
      $trayProbe.Text = 'Explorer8.1 tray probe'
      $trayProbe.Visible = $true
      'NotifyIcon.Visible=true; probe icon requested through the native shell API' | Set-Content (Join-Path $OutDir 'tray-probe.txt')
      Start-Sleep 2
      $layoutPath = Join-Path $OutDir 'tray-layout-experiment.txt'
      1..16 | ForEach-Object {
        [W]::ExpandExistingTray() | Set-Content $layoutPath
        Start-Sleep -Milliseconds 250
      }
      Start-Sleep 1
    } catch {
      ("NotifyIcon probe failed: " + $_.Exception.Message) | Set-Content (Join-Path $OutDir 'tray-probe.txt')
    }
    [W]::DumpDetail($shellPid) | Out-File (Join-Path $OutDir 'shell-windows.txt')
  }
  Shot '03b-tray.png'
  if (LogHas 'SHELL_CHILD_EXIT') { 'SHELL_CHILD_EXIT observed after tray probe' | Add-Content (Join-Path $OutDir 'tray-probe.txt') }
  if ($trayProbe) { $trayProbe.Visible = $false; $trayProbe.Dispose() }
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

# Recovery: Restore Native Explorer (sempre, anche dopo un crash)
[void][W]::Click($cpid, 'Restore')
Start-Sleep 5
if ($hadAutoTray) {
  Set-ItemProperty -Path $trayReg -Name EnableAutoTray -Value $oldAutoTray
} else {
  Remove-ItemProperty -Path $trayReg -Name EnableAutoTray -ErrorAction SilentlyContinue
}
Shot '04-restored.png'

Get-WinEvent -FilterHashtable @{LogName='Application'; StartTime=$start} -ErrorAction SilentlyContinue |
  Where-Object { $_.ProviderName -in 'Windows Error Reporting','Application Error','Microsoft-Windows-Winlogon' } |
  Select-Object TimeCreated, ProviderName, Id, Message | Format-List |
  Out-File (Join-Path $OutDir 'eventlog.txt')

"result=$result" | Tee-Object (Join-Path $OutDir 'result.txt')
Write-Host "::notice::Risultato: $result"
Stop-Process -Id $p.Id -Force -ErrorAction SilentlyContinue
if ($result -notin 'READY','PARTIAL') { exit 1 }
