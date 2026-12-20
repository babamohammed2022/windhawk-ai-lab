using System;
using System.Runtime.InteropServices;
using System.Text;

[StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
public struct TrayNotifyItem
{
    [MarshalAs(UnmanagedType.LPWStr)] public string exeName;
    [MarshalAs(UnmanagedType.LPWStr)] public string tip;
    public IntPtr icon;
    public IntPtr hwnd;
    public uint preference;
    public uint id;
    public Guid guid;
}

[ComVisible(true), Guid("D782CCBA-AFB0-43F1-94DB-FDA3779EACCB"),
 InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
public interface ITrayNotificationCallback
{
    [PreserveSig] int Notify(uint eventId, ref TrayNotifyItem item);
}

[ComImport, Guid("D133CE13-3537-48BA-93A7-AFCD5D2053B4"),
 InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
public interface ITrayNotifyWin8
{
    [PreserveSig] int RegisterCallback(
        [MarshalAs(UnmanagedType.Interface)] ITrayNotificationCallback callback,
        out uint cookie);
    [PreserveSig] int UnregisterCallback(ref uint cookie);
    [PreserveSig] int SetPreference(ref TrayNotifyItem item);
    [PreserveSig] int EnableAutoTray([MarshalAs(UnmanagedType.Bool)] bool enabled);
    [PreserveSig] int DoAction([MarshalAs(UnmanagedType.Bool)] bool enabled);
}

[ComVisible(true), ClassInterface(ClassInterfaceType.None)]
public sealed class TrayNotificationCollector : ITrayNotificationCallback
{
    private readonly StringBuilder items = new StringBuilder();
    public int Notify(uint eventId, ref TrayNotifyItem item)
    {
        string exe = (item.exeName ?? String.Empty).Replace("\r", " ").Replace("\n", " ");
        string tip = (item.tip ?? String.Empty).Replace("\r", " ").Replace("\n", " ");
        items.AppendLine(String.Format(
            "event={0} exe={1} id={2} hwnd=0x{3:X} pref={4} icon=0x{5:X} guid={6} tip={7}",
            eventId, exe, item.id, item.hwnd.ToInt64(), item.preference,
            item.icon.ToInt64(), item.guid, tip));
        return 0;
    }
    public string Items { get { return items.ToString(); } }
}

// Temporary CI-only icon registration. This creates no child windows or tray controls;
// it asks the active Explorer shell to display one system-supplied test glyph, then removes it.
public static class TrayIconProbe
{
    private const uint NIM_ADD = 0x00000000;
    private const uint NIM_DELETE = 0x00000002;
    private const uint NIF_ICON = 0x00000002;
    private const uint NIF_TIP = 0x00000004;
    private const uint TEST_ID = 0x813181;
    private static IntPtr owner;
    private static string lastStatus = "not-run";

    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    private struct NOTIFYICONDATAW
    {
        public uint cbSize;
        public IntPtr hWnd;
        public uint uID;
        public uint uFlags;
        public uint uCallbackMessage;
        public IntPtr hIcon;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 128)] public string szTip;
        public uint dwState;
        public uint dwStateMask;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 256)] public string szInfo;
        public uint uTimeoutOrVersion;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 64)] public string szInfoTitle;
        public uint dwInfoFlags;
        public Guid guidItem;
        public IntPtr hBalloonIcon;
    }

    private delegate bool EnumWindowsProc(IntPtr hwnd, IntPtr lParam);

    [DllImport("user32.dll")] private static extern bool EnumWindows(EnumWindowsProc callback, IntPtr lParam);
    [DllImport("user32.dll")] private static extern uint GetWindowThreadProcessId(IntPtr hwnd, out uint processId);
    [DllImport("user32.dll")] private static extern bool IsWindowVisible(IntPtr hwnd);
    [DllImport("user32.dll", CharSet = CharSet.Unicode)] private static extern IntPtr LoadIconW(IntPtr instance, IntPtr name);
    [DllImport("shell32.dll", CharSet = CharSet.Unicode, SetLastError = true)] private static extern bool Shell_NotifyIconW(uint message, ref NOTIFYICONDATAW data);
    [DllImport("kernel32.dll")] private static extern uint GetLastError();

    private static IntPtr FindVisibleWindow(uint pid)
    {
        IntPtr found = IntPtr.Zero;
        EnumWindows(delegate(IntPtr hwnd, IntPtr unused) {
            uint ownerPid;
            GetWindowThreadProcessId(hwnd, out ownerPid);
            if (ownerPid == pid && IsWindowVisible(hwnd)) {
                found = hwnd;
                return false;
            }
            return true;
        }, IntPtr.Zero);
        return found;
    }

    private static NOTIFYICONDATAW MakeData(IntPtr hwnd)
    {
        NOTIFYICONDATAW data = new NOTIFYICONDATAW();
        data.cbSize = (uint)Marshal.SizeOf(typeof(NOTIFYICONDATAW));
        data.hWnd = hwnd;
        data.uID = TEST_ID;
        data.uFlags = NIF_ICON | NIF_TIP;
        data.hIcon = LoadIconW(IntPtr.Zero, new IntPtr(32516)); // IDI_INFORMATION, shared system icon
        data.szTip = "Temporary Explorer tray diagnostic";
        data.szInfo = String.Empty;
        data.szInfoTitle = String.Empty;
        return data;
    }

    public static bool Add(uint ownerPid)
    {
        owner = FindVisibleWindow(ownerPid);
        if (owner == IntPtr.Zero) {
            lastStatus = "FAIL no visible owner HWND for pid=" + ownerPid;
            return false;
        }
        NOTIFYICONDATAW data = MakeData(owner);
        bool ok = data.hIcon != IntPtr.Zero && Shell_NotifyIconW(NIM_ADD, ref data);
        uint error = GetLastError();
        lastStatus = String.Format("ADD={0} pid={1} hwnd=0x{2:X} nid-size={3} icon=0x{4:X} last-error={5}",
            ok, ownerPid, owner.ToInt64(), data.cbSize, data.hIcon.ToInt64(), error);
        return ok;
    }

    public static bool Remove()
    {
        if (owner == IntPtr.Zero) return true;
        NOTIFYICONDATAW data = MakeData(owner);
        bool ok = Shell_NotifyIconW(NIM_DELETE, ref data);
        uint error = GetLastError();
        lastStatus += String.Format("; DELETE={0} last-error={1}", ok, error);
        owner = IntPtr.Zero;
        return ok;
    }

    public static string EnumerateTrayItems()
    {
        object instance = null;
        try
        {
            Type trayType = Type.GetTypeFromCLSID(
                new Guid("25DEAD04-1EAC-4911-9E3A-AD0A4AB560FD"), false);
            if (trayType == null) return "ACTIVATION=NO_CLASS_REGISTERED";
            instance = Activator.CreateInstance(trayType);
            ITrayNotifyWin8 tray = instance as ITrayNotifyWin8;
            if (tray == null) return "ACTIVATION=OK IID_ITrayNotifyWin8=E_NOINTERFACE";
            TrayNotificationCollector callback = new TrayNotificationCollector();
            uint cookie = 0;
            int registerHr = tray.RegisterCallback(callback, out cookie);
            int unregisterHr = tray.UnregisterCallback(ref cookie);
            return String.Format(
                "ACTIVATION=OK register=0x{0:X8} unregister=0x{1:X8} cookie={2}\n{3}",
                unchecked((uint)registerHr), unchecked((uint)unregisterHr),
                cookie, callback.Items);
        }
        catch (COMException ex)
        {
            return String.Format("COM_EXCEPTION=0x{0:X8} {1}",
                unchecked((uint)ex.ErrorCode), ex.Message);
        }
        catch (Exception ex)
        {
            return "EXCEPTION=" + ex.GetType().FullName + " " + ex.Message;
        }
        finally
        {
            if (instance != null && Marshal.IsComObject(instance))
                Marshal.ReleaseComObject(instance);
        }
    }

    public static string Status { get { return lastStatus; } }
    public static uint StructSize { get { return (uint)Marshal.SizeOf(typeof(NOTIFYICONDATAW)); } }
}
