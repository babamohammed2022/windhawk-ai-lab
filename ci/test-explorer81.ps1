param(
  [string]$OutDir = "$env:TEMP\e81",
  [string]$CustomDll = '',
  [switch]$ProbeTrayIcon = $true,
  [string]$ControllerPath = 'explorer81/explorer81_controller.exe',
  [string]$ManifestPath = 'explorer81/manifest.txt'
)
$isLocalCopyForce = $false
$normalizedCustomDll = $CustomDll.Replace('\', '/')
if ($normalizedCustomDll -ieq 'explorer81/custom/force/wrp81.dll') {
  Write-Host 'Using the isolated Explorer81 source-copy DLL for the force matrix leg.'
  $CustomDll = 'Explorer81-CPP-Edition/wrp81.dll'
  $isLocalCopyForce = $true
}
$ErrorActionPreference = 'Continue'
if (Test-Path $OutDir) {
  # Keep the controller bundle created by the preceding build step; clear only
  # stale test evidence before starting this run.
  Get-ChildItem -LiteralPath $OutDir -Force | Where-Object {
    $_.Name -notin @('Explorer81-Controller', 'Explorer81-Controller-Windows-x64.zip',
      'win81-theme-restore-state.txt', 'win81-theme-result.txt')
  } | Remove-Item -Recurse -Force
}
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
    & $compiler.FullName -std=c++20 -O2 -Wall -Wextra -static-libgcc -static-libstdc++ -DWRP81_FORCE_PAINT_TRAY -DWRP81_FORCE_PAINT_TRAY_NO_EMPTY_GLYPHS -DWRP81_SEH_GUARD -DWRP81_SEH_DEFAULT_VEH -DWRP81_TRAY_REGISTRY -shared -o wrp81.dll src/dllmain.cpp src/language_flyout.cpp src/com_hooks.cpp wrp81.def -lcomctl32 -lgdi32 -lgdiplus -lshlwapi -lshell32 -ladvapi32 -lole32 -luuid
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
$exe   = (Resolve-Path $ControllerPath).Path
$man   = (Resolve-Path $ManifestPath).Path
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
using System; using System.Text; using System.Collections.Generic; using System.Runtime.InteropServices; using System.Threading;
public static class W {
  delegate bool EP(IntPtr h, IntPtr l);
  [StructLayout(LayoutKind.Sequential)] struct MSG { public IntPtr hwnd; public uint message; public UIntPtr wParam; public IntPtr lParam; public uint time; public int x; public int y; }
  static IntPtr languageTargetWindow=IntPtr.Zero;
  static readonly ManualResetEvent languageTargetReady=new ManualResetEvent(false);
  const uint LanguageTargetQueryMessage=0x0571;
  delegate IntPtr LanguageTargetWndProc(IntPtr h,uint m,IntPtr w,IntPtr l);
  static IntPtr languageTargetOldWndProc=IntPtr.Zero;
  static readonly LanguageTargetWndProc languageTargetWndProc=TargetWindowProc;
  [DllImport("user32")] static extern bool EnumWindows(EP cb, IntPtr l);
  [DllImport("user32")] static extern bool EnumChildWindows(IntPtr p, EP cb, IntPtr l);
  [DllImport("user32")] static extern int GetWindowText(IntPtr h, StringBuilder s, int n);
  [DllImport("user32")] static extern int GetClassName(IntPtr h, StringBuilder s, int n);
  [DllImport("user32")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
  [DllImport("user32")] static extern IntPtr GetForegroundWindow();
  [DllImport("user32")] static extern IntPtr GetKeyboardLayout(uint threadId);
  [DllImport("user32")] static extern IntPtr GetDesktopWindow();
  [DllImport("user32", EntryPoint="SetForegroundWindow")] static extern bool SetForegroundWindowNative(IntPtr h);
  [DllImport("user32", EntryPoint="CreateWindowExW", CharSet=CharSet.Unicode)] static extern IntPtr CreateWindowEx(uint exStyle,string cls,string title,uint style,int x,int y,int w,int h,IntPtr parent,IntPtr menu,IntPtr instance,IntPtr param);
  [DllImport("user32")] static extern bool ShowWindow(IntPtr h,int cmd);
  [DllImport("user32")] static extern bool UpdateWindow(IntPtr h);
  [DllImport("user32", EntryPoint="SetWindowLongPtrW")] static extern IntPtr SetWindowLongPtr(IntPtr h,int index,IntPtr value);
  [DllImport("user32", EntryPoint="CallWindowProcW")] static extern IntPtr CallWindowProc(IntPtr proc,IntPtr h,uint m,IntPtr w,IntPtr l);
  [DllImport("user32", EntryPoint="SendMessageW")] static extern IntPtr SendMessage(IntPtr h,uint m,IntPtr w,IntPtr l);
  [DllImport("user32", EntryPoint="GetMessageW")] static extern int GetMessage(out MSG m,IntPtr h,uint min,uint max);
  [DllImport("user32", EntryPoint="TranslateMessage")] static extern bool TranslateMessage(ref MSG m);
  [DllImport("user32", EntryPoint="DispatchMessageW")] static extern IntPtr DispatchMessage(ref MSG m);
  [DllImport("kernel32", EntryPoint="GetModuleHandleW", CharSet=CharSet.Unicode)] static extern IntPtr GetModuleHandle(string name);
  [DllImport("user32", EntryPoint="GetPropW", CharSet=CharSet.Unicode)] static extern IntPtr GetProp(IntPtr h, string name);
  [DllImport("user32")] static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
  [DllImport("user32")] static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32")] public static extern bool SetCursorPos(int x, int y);
  [DllImport("user32")] static extern void mouse_event(uint flags, uint dx, uint dy, uint data, UIntPtr extraInfo);
  [DllImport("user32")] static extern void keybd_event(byte key, byte scan, uint flags, UIntPtr extraInfo);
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
  static IntPtr TargetWindowProc(IntPtr h,uint m,IntPtr w,IntPtr l){
    if(m==LanguageTargetQueryMessage)return GetKeyboardLayout(0);
    return CallWindowProc(languageTargetOldWndProc,h,m,w,l);
  }
  public static ulong TargetKeyboardLayout(){
    if(languageTargetWindow==IntPtr.Zero)return 0;
    return unchecked((ulong)SendMessage(languageTargetWindow,LanguageTargetQueryMessage,IntPtr.Zero,IntPtr.Zero).ToInt64());
  }
  public static bool StartLanguageTargetWindow(){
    var t=new Thread(()=>{
      languageTargetWindow=CreateWindowEx(0,"EDIT","Input language test target",
        0x00CF0000|0x10000000|0x00000004,50,50,360,150,IntPtr.Zero,IntPtr.Zero,
        GetModuleHandle(null),IntPtr.Zero);
      if(languageTargetWindow!=IntPtr.Zero){
        languageTargetOldWndProc=SetWindowLongPtr(languageTargetWindow,-4,
          Marshal.GetFunctionPointerForDelegate(languageTargetWndProc));
        ShowWindow(languageTargetWindow,5);UpdateWindow(languageTargetWindow);
      }
      languageTargetReady.Set(); MSG m;
      while(GetMessage(out m,IntPtr.Zero,0,0)>0){TranslateMessage(ref m);DispatchMessage(ref m);}
    });
    t.IsBackground=true;t.SetApartmentState(ApartmentState.STA);t.Start();
    return languageTargetReady.WaitOne(5000)&&languageTargetWindow!=IntPtr.Zero;
  }
  public static bool FocusLanguageTargetWindow(){return languageTargetWindow!=IntPtr.Zero&&SetForegroundWindowNative(languageTargetWindow);}
  public static uint LanguageTargetWindowThread(){uint pid;return languageTargetWindow!=IntPtr.Zero?GetWindowThreadProcessId(languageTargetWindow,out pid):0;}
  public static uint LanguageTargetThread(uint shellPid){
    IntPtr h=GetForegroundWindow(); uint pid=0; uint tid=h!=IntPtr.Zero?GetWindowThreadProcessId(h,out pid):0;
    if(tid==0||pid==shellPid){h=GetDesktopWindow();tid=GetWindowThreadProcessId(h,out pid);}
    return tid;
  }
  public static ulong KeyboardLayout(uint tid){return unchecked((ulong)GetKeyboardLayout(tid).ToInt64());}
  public static ulong FlyoutProp(string name){
    IntPtr value=IntPtr.Zero;
    EnumWindows((h,l)=>{if(C(h).Equals("WH_Taskbar81LanguageFlyout",StringComparison.OrdinalIgnoreCase)){
      value=GetProp(h,name);return false;}return true;},IntPtr.Zero);
    return unchecked((ulong)value.ToInt64());
  }
  public static bool ClickLanguageFlyoutRow(int row){
    bool clicked=false;
    EnumWindows((h,l)=>{if(IsWindowVisible(h)&&C(h).Equals("WH_Taskbar81LanguageFlyout",StringComparison.OrdinalIgnoreCase)){
      RC r;if(GetWindowRect(h,out r)){uint dpi=GetDpiForWindow(h);if(dpi==0)dpi=96;
        int x=r.L+(r.R-r.L)/2;int y=r.T+(int)(7*dpi/96)+(int)((row*60+30)*dpi/96);
        clicked=ClickAt(x,y);}return false;}return true;},IntPtr.Zero);
    return clicked;}
  [DllImport("user32")] static extern uint GetDpiForWindow(IntPtr h);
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
  public static bool CloseLanguageFlyout(){
    bool found=false;
    EnumWindows((h,l)=>{if(IsWindowVisible(h)&&C(h).Equals("WH_Taskbar81LanguageFlyout",StringComparison.OrdinalIgnoreCase)){
      PostMessage(h,0x0010,IntPtr.Zero,IntPtr.Zero);found=true;return false;}return true;},IntPtr.Zero);
    return found;}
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
  static int FallbackListCount(IntPtr host,uint controllerPid){
    uint owner;GetWindowThreadProcessId(host,out owner);
    if(owner!=controllerPid||!C(host).Equals("Wrp81IndependentDesktopWallpaper",StringComparison.OrdinalIgnoreCase))return -1;
    int count=-1;
    EnumChildWindows(host,(c,l)=>{if(C(c).Equals("SysListView32",StringComparison.OrdinalIgnoreCase)){
      count=SendMessage(c,0x1004,IntPtr.Zero,IntPtr.Zero).ToInt32();return false;}return true;},IntPtr.Zero);
    return count;}
  public static int FallbackIconCount(uint pid){
    int count=-1;
    EnumWindows((h,l)=>{
      count=FallbackListCount(h,pid);
      if(count>=0)return false;
      EnumChildWindows(h,(c,l2)=>{count=FallbackListCount(c,pid);return count<0;},IntPtr.Zero);
      return count<0;},IntPtr.Zero);
    return count;}
  static bool IsFallbackVisible(IntPtr h,uint pid){
    uint owner;GetWindowThreadProcessId(h,out owner);
    if(owner!=pid||!C(h).Equals("Wrp81IndependentDesktopWallpaper",StringComparison.OrdinalIgnoreCase)||!IsWindowVisible(h))return false;
    RC r;return GetWindowRect(h,out r)&&r.R>r.L&&r.B>r.T;}
  public static bool FallbackWindowVisible(uint pid){
    bool visible=false;
    EnumWindows((h,l)=>{
      if(IsFallbackVisible(h,pid)){visible=true;return false;}
      EnumChildWindows(h,(c,l2)=>{if(IsFallbackVisible(c,pid)){visible=true;return false;}return true;},IntPtr.Zero);
      return !visible;},IntPtr.Zero);
    return visible;}
  public static int VisibleShellTrayCount(){
    int count=0;
    EnumWindows((h,l)=>{if(IsWindowVisible(h)&&C(h).Equals("Shell_TrayWnd",StringComparison.OrdinalIgnoreCase))count++;return true;},IntPtr.Zero);
    return count;}
  public static int ShellDesktopIconCount(uint shellPid){
    int count=-1;
    EnumWindows((host,l)=>{
      uint owner;GetWindowThreadProcessId(host,out owner);
      if(owner!=shellPid)return true;
      EnumChildWindows(host,(view,l1)=>{
        if(!C(view).Equals("SHELLDLL_DefView",StringComparison.OrdinalIgnoreCase))return true;
        EnumChildWindows(view,(list,l2)=>{
          if(!C(list).Equals("SysListView32",StringComparison.OrdinalIgnoreCase)||!IsWindowVisible(list))return true;
          RC r;if(!GetWindowRect(list,out r)||r.R<=r.L||r.B<=r.T)return true;
          count=SendMessage(list,0x1004,IntPtr.Zero,IntPtr.Zero).ToInt32();return false;
        },IntPtr.Zero);
        return count<0;
      },IntPtr.Zero);
      return count<0;
    },IntPtr.Zero);
    return count;}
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
    if ($line -match '(?i)(WH_Taskbar81LanguageFlyout|Shell_InputSwitchTopLevelWindow|Input Flyout|InputSwitcher|Language.?Flyout|Keyboard.?Flyout|TextInput.?Flyout|Xaml_WindowedPopupClass|Windows.UI.Core.CoreWindow)' -and
        $line -notin $beforeLines) { return $true }
  }
  return $false
}

$start = Get-Date
$desktopProbePath = Join-Path ([Environment]::GetFolderPath('Desktop')) "arena-fallback-probe-$env:GITHUB_RUN_ID.txt"
Set-Content -LiteralPath $desktopProbePath -Value 'Explorer81 fallback icon enumeration probe' -Encoding UTF8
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
$desktopFallbackFailed = $false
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

  if (WaitLog 'SHELL_READY|SHELL_PARTIAL_INIT|SHELL_CHILD_EXIT|SHELL_DESKTOP_EMPTY' 40) {
    if     (LogHas 'SHELL_READY')          { $result = 'READY' }
    elseif (LogHas 'SHELL_DESKTOP_EMPTY')  { $result = 'PARTIAL' }
    elseif (LogHas 'SHELL_PARTIAL_INIT')   { $result = 'PARTIAL' }
    elseif (LogHas 'SHELL_CHILD_EXIT')     { $result = 'CRASHED' }
  }
  # Hosted Windows images can present a blocking paging-file warning dialog.
  # Dismiss its explicit OK button so taskbar clicks and keyboard shortcuts reach the shell.
  $systemPropertiesDismissed = [W]::ClickTopLevelDialog('^System Properties$', '^OK$')
  "system-properties-dialog-dismissed=$([int]$systemPropertiesDismissed)" |
    Set-Content -Path (Join-Path $OutDir 'system-properties-dialog.txt') -Encoding UTF8
  if ($systemPropertiesDismissed) { Start-Sleep -Milliseconds 500 }
  Shot '03-shell.png'
  $shellPid = $null
  if ((Get-Content $log -Raw) -match 'launched experimental Explorer PID (\d+)') { $shellPid = [uint32]$Matches[1] }
  if ($isLocalCopyForce) {
    $nativeIconCount = -1
    $fallbackIconCount = -1
    $fallbackVisible = $false
    $trayCount = 0
    $fallbackTriggered = $false
    for ($i = 0; $i -lt 12; $i++) {
      if ($shellPid) { $nativeIconCount = [W]::ShellDesktopIconCount($shellPid) }
      $trayCount = [W]::VisibleShellTrayCount()
      $fallbackTriggered = LogHas 'SHELL_PARTIAL_INIT|SHELL_CHILD_EXIT|SHELL_DESKTOP_EMPTY'
      if ($nativeIconCount -ge 1 -and $trayCount -eq 1) { break }
      if ($fallbackTriggered) {
        $fallbackIconCount = [W]::FallbackIconCount($cpid)
        $fallbackVisible = [W]::FallbackWindowVisible($cpid)
        if ($fallbackIconCount -ge 1 -and $fallbackVisible -and $trayCount -eq 1) { break }
      }
      Start-Sleep -Seconds 1
    }
    if ($nativeIconCount -ge 1 -and $trayCount -eq 1) {
      "desktop-icon-verdict=PASS mode=native-shell visible-real-items=$nativeIconCount shell-tray-count=$trayCount" |
        Set-Content -Path (Join-Path $OutDir 'desktop-icon-verdict.txt') -Encoding UTF8
      'desktop-fallback-verdict=NOT_REQUIRED native desktop icons are visible' |
        Set-Content -Path (Join-Path $OutDir 'desktop-fallback-verdict.txt') -Encoding UTF8
    }
    elseif ($fallbackIconCount -ge 1 -and $fallbackVisible -and $trayCount -eq 1) {
      "desktop-icon-verdict=PASS mode=real-folder-fallback visible-real-items=$fallbackIconCount shell-tray-count=$trayCount" |
        Set-Content -Path (Join-Path $OutDir 'desktop-icon-verdict.txt') -Encoding UTF8
      "desktop-fallback-verdict=PASS visible=1 real-icon-count=$fallbackIconCount probe=$([IO.Path]::GetFileName($desktopProbePath)) shell-tray-count=$trayCount" |
        Set-Content -Path (Join-Path $OutDir 'desktop-fallback-verdict.txt') -Encoding UTF8
    }
    else {
      "desktop-icon-verdict=FAIL native-items=$nativeIconCount fallback-visible=$([int]$fallbackVisible) fallback-real-items=$fallbackIconCount shell-tray-count=$trayCount" |
        Set-Content -Path (Join-Path $OutDir 'desktop-icon-verdict.txt') -Encoding UTF8
      "desktop-fallback-verdict=FAIL native-items=$nativeIconCount fallback-visible=$([int]$fallbackVisible) fallback-real-items=$fallbackIconCount shell-tray-count=$trayCount" |
        Set-Content -Path (Join-Path $OutDir 'desktop-fallback-verdict.txt') -Encoding UTF8
      $desktopFallbackFailed = $true
    }
  }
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
  # Capture the experimental Explorer itself; the current-controller workflow
  # activates the Windows 8.1 theme before switching shells.
  if (Test-Path (Join-Path $OutDir 'win81-theme-restore-state.txt')) {
    Shot '03h-win81-explorer-themed.png'
  } else {
    Shot '03h-explorer-shell.png'
  }
  # The tray probe opens the overflow panel. On the hosted 1024x768 Windows
  # desktop the speaker glyph is the middle status icon in its top row. Click
  # it to exercise the real shell callback and preserve the resulting flyout.
  $screen = [Windows.Forms.Screen]::PrimaryScreen.Bounds
  $volumeX = $screen.Width - 254
  $volumeY = $screen.Height - 146
  $volumeClick = [W]::ClickAt($volumeX, $volumeY)
  "volume-flyout-click=$([int]$volumeClick) point=$volumeX,$volumeY" |
    Set-Content -Path (Join-Path $OutDir 'volume-flyout-click.txt') -Encoding UTF8
  Start-Sleep -Seconds 2
  Shot '03g-volume-flyout.png'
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
        # Use an explicit, responsive foreground GUI thread so the test can
        # observe its active HKL before and after the layout-selection click.
        $languageTargetWindowReady = [W]::StartLanguageTargetWindow()
        $languageTargetWindowFocused = $languageTargetWindowReady -and [W]::FocusLanguageTargetWindow()
        Start-Sleep -Milliseconds 300
        $languageBefore = [W]::DumpVisibleTopLevel()
        $languageNewPopup = $false
        # Snapshot the focused input thread before the indicator click. The
        # injected shell's hook captures this same foreground target on WM_LBUTTONDOWN.
        $languageTargetThread = [W]::LanguageTargetThread($shellPid)
        $languageLayoutBefore = [W]::TargetKeyboardLayout()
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
        $languageFlyoutFound = $languageWindowMatch -and ($languagePixels -gt 250)
        $languageOpenMethod = 'indicator-click'
        $languageChildClickOk = $false
        $languageClickVerified = $false
        $languageHotkeyVerified = $false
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
            $languageFlyoutFound = $languageWindowMatch -and ($languagePixels -gt 250)
            $languageOpenMethod = 'tray indicator child BM_CLICK'
          }
        }
        $languageClickVerified = $languageFlyoutFound
        if ($languageClickVerified) {
          $flyoutTargetThread = [W]::FlyoutProp('Wrp81.LanguageTargetThread')
          $flyoutInitialLayout = [W]::FlyoutProp('Wrp81.LanguageInitialHKL')
          if ($flyoutTargetThread -ne 0) { $languageTargetThread = [uint32]$flyoutTargetThread }
          if ($flyoutInitialLayout -ne 0) { $languageLayoutBefore = [uint64]$flyoutInitialLayout }
        }
        $languageSelectionClicked = $false
        $languageLayoutAfter = $languageLayoutBefore
        $languageRequestedLayout = [uint64]0
        $languageLayoutCrossProcess = [uint64]0
        $languageSwitchRequestStatus = [uint64]0
        $languageSwitchVerified = $false
        if ($languageClickVerified -and $languageTargetThread -ne 0) {
          # The implementation orders the target thread's active HKL first;
          # selecting row 2 therefore requests a real switch to another layout.
          [void][W]::SetCursorPos(5, 5)
          $languageSelectionClicked = [W]::ClickLanguageFlyoutRow(1)
          for ($i = 0; $i -lt 80; $i++) {
            $languageRequestedLayout = [W]::FlyoutProp('Wrp81.LanguageSelectedHKL')
            $languageSwitchRequestStatus = [W]::FlyoutProp('Wrp81.LanguageSwitchResult')
            $languageLayoutAfter = [W]::TargetKeyboardLayout()
            if ($languageSwitchRequestStatus -eq 2) { break }
            if ($languageSwitchRequestStatus -eq 1 -and
                $languageRequestedLayout -ne 0 -and
                $languageLayoutAfter -eq $languageRequestedLayout) { break }
            Start-Sleep -Milliseconds 100
          }
          Start-Sleep -Milliseconds 250
          $languageLayoutAfter = [W]::TargetKeyboardLayout()
          $languageLayoutCrossProcess = [W]::KeyboardLayout($languageTargetThread)
          $languageSwitchVerified = $languageSelectionClicked -and
            ($languageSwitchRequestStatus -eq 1) -and
            ($languageLayoutAfter -eq $languageRequestedLayout) -and
            ($languageLayoutAfter -ne $languageLayoutBefore)
          Shot '03f-language-after-switch.png'
          @(
            'language-switch-trigger=flyout-row-2'
            "language-test-target-window-ready=$([int]$languageTargetWindowReady)"
            "language-test-target-window-focused=$([int]$languageTargetWindowFocused)"
            "language-test-window-thread=$([W]::LanguageTargetWindowThread())"
            "language-switch-target-thread=$languageTargetThread"
            ('language-switch-hkl-before=0x{0:X16}' -f $languageLayoutBefore)
            ('language-switch-hkl-requested=0x{0:X16}' -f $languageRequestedLayout)
            ('language-switch-hkl-after=0x{0:X16}' -f $languageLayoutAfter)
            ('language-switch-hkl-cross-process=0x{0:X16}' -f $languageLayoutCrossProcess)
            "language-switch-request-status=$languageSwitchRequestStatus"
            "language-switch-row-clicked=$([int]$languageSelectionClicked)"
            "language-switch-observed=$([int]$languageSwitchVerified)"
          ) | Set-Content -Path (Join-Path $OutDir 'language-switch.txt') -Encoding UTF8
        }
        if (-not $languageFlyoutFound) {
          # The taskbar module implements Win+Space too. Capture the recreated
          # flyout while the hotkey is being handled, before releasing Win.
          [void][W]::SetCursorPos(5, 5)
          [W]::BeginWinSpace()
          Start-Sleep -Milliseconds 700
          $languageWindowAfter = [W]::DumpVisibleTopLevel()
          $languageNewPopup = Has-NewLanguagePopup $languageBefore $languageWindowAfter
          $languageOpenMethod = 'Win+Space custom taskbar hotkey flyout'
          $languageAfter = $languageWindowAfter + [W]::DumpDetail($shellPid)
          Shot '03d-language-flyout.png'
          [W]::EndWinKey()
          Start-Sleep -Milliseconds 200
          $languagePixels = Count-ChangedPixels `
            (Join-Path $OutDir '03d-language-before.png') `
            (Join-Path $OutDir '03d-language-flyout.png') `
            ($langLeft - 400) ($langTop - 400) ($langRight + 80) ($langTop - 8)
          $languageWindowMatch = $languageNewPopup
          $languageFlyoutFound = $languageWindowMatch -and ($languagePixels -gt 250)
          $languageHotkeyVerified = $languageFlyoutFound
          @(
            'language-hotkey-trigger=Win+Space custom taskbar hotkey'
            "language-hotkey-flyout-window-match=$([int]$languageWindowMatch)"
            "language-hotkey-changed-pixels=$languagePixels"
            "language-hotkey-observed=$([int]$languageHotkeyVerified)"
            '--- visible windows while Win held ---'
            $languageAfter
          ) | Set-Content -Path (Join-Path $OutDir 'language-hotkey.txt') -Encoding UTF8
        }
        $languageHotkeyMatch = $false
        $languageHotkeyPixels = 0
        if ($languageClickVerified) {
          # Hide the click-opened instance explicitly, verify it is absent, then
          # exercise Win+Space as an independent opening path.
          $languageHotkeyCloseRequested = [W]::CloseLanguageFlyout()
          Start-Sleep -Milliseconds 350
          $languageHotkeyBefore = [W]::DumpVisibleTopLevel()
          $languageHotkeyWindowClear = $languageHotkeyBefore -notmatch '(?i)WH_Taskbar81LanguageFlyout'
          [void][W]::SetCursorPos(5, 5)
          if ($languageHotkeyWindowClear) {
            [W]::BeginWinSpace()
            Start-Sleep -Milliseconds 700
            $languageHotkeyAfter = [W]::DumpVisibleTopLevel() + [W]::DumpDetail($shellPid)
            Shot '03e-language-hotkey.png'
            [W]::EndWinKey()
            Start-Sleep -Milliseconds 200
            $languageHotkeyMatch = Has-NewLanguagePopup $languageHotkeyBefore $languageHotkeyAfter
            $languageHotkeyPixels = Count-ChangedPixels `
              (Join-Path $OutDir '03d-language-before.png') `
              (Join-Path $OutDir '03e-language-hotkey.png') `
              ($langLeft - 400) ($langTop - 400) ($langRight + 80) ($langTop - 8)
            $languageHotkeyVerified = $languageHotkeyMatch -and ($languageHotkeyPixels -gt 250)
          } else {
            $languageHotkeyAfter = $languageHotkeyBefore
            Shot '03e-language-hotkey.png'
          }
          @(
            "language-hotkey-trigger=Win+Space"
            "language-hotkey-close-requested=$([int]$languageHotkeyCloseRequested)"
            "language-hotkey-window-clear-before=$([int]$languageHotkeyWindowClear)"
            "language-hotkey-flyout-window-match=$([int]$languageHotkeyMatch)"
            "language-hotkey-changed-pixels=$languageHotkeyPixels"
            "language-hotkey-observed=$([int]$languageHotkeyVerified)"
            '--- visible windows before Win+Space ---'
            $languageHotkeyBefore
            '--- visible windows while Win held ---'
            $languageHotkeyAfter
          ) | Set-Content -Path (Join-Path $OutDir 'language-hotkey.txt') -Encoding UTF8
        }
        @(
          "language-click-injected=$([int]$languageClickOk)"
          "system-properties-dismissed-before-input=$([int]$systemModalBeforeInput)"
          "language-click-point=$langX,$langY"
          "language-child-button-bmclick=$([int]$languageChildClickOk)"
          "language-open-method=$languageOpenMethod"
          "language-new-popup-window=$([int]$languageNewPopup)"
          "language-flyout-window-match=$([int]$languageWindowMatch)"
          "language-flyout-changed-pixels=$languagePixels"
          "language-flyout-observed=$([int]$languageFlyoutFound)"
          "language-click-verified=$([int]$languageClickVerified)"
          "language-switch-row-clicked=$([int]$languageSelectionClicked)"
          ('language-switch-hkl-before=0x{0:X16}' -f $languageLayoutBefore)
          ('language-switch-hkl-requested=0x{0:X16}' -f $languageRequestedLayout)
          ('language-switch-hkl-after=0x{0:X16}' -f $languageLayoutAfter)
          ('language-switch-hkl-cross-process=0x{0:X16}' -f $languageLayoutCrossProcess)
          "language-switch-request-status=$languageSwitchRequestStatus"
          "language-switch-verified=$([int]$languageSwitchVerified)"
          "language-hotkey-verified=$([int]$languageHotkeyVerified)"
          '--- visible windows before click ---'
          $languageBefore
          '--- visible windows after click/fallback ---'
          $languageAfter
        ) | Set-Content -Path (Join-Path $OutDir 'language-click.txt') -Encoding UTF8
        $languageVerdict = if ($languageClickOk -and $languageClickVerified -and
            $languageOpenMethod -eq 'indicator-click' -and
            $languageSwitchVerified -and $languageHotkeyVerified) {
          'language-flyout-verdict=PASS indicator click, actual input-language change, and fresh Win+Space opening verified'
        } else { 'language-flyout-verdict=FAIL click, layout change, and Win+Space were not all verified' }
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
Remove-Item -LiteralPath $desktopProbePath -Force -ErrorAction SilentlyContinue

Get-WinEvent -FilterHashtable @{LogName='Application'; StartTime=$start} -ErrorAction SilentlyContinue |
  Where-Object { $_.ProviderName -in 'Windows Error Reporting','Application Error','Microsoft-Windows-Winlogon' } |
  Select-Object TimeCreated, ProviderName, Id, Message | Format-List |
  Out-File (Join-Path $OutDir 'eventlog.txt')

if ($isLocalCopyForce) {
  $verificationFailed = $desktopFallbackFailed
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
