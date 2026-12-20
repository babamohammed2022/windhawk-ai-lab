using System;
using System.Runtime.InteropServices;
using System.Text;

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

    public static string Status { get { return lastStatus; } }
    public static uint StructSize { get { return (uint)Marshal.SizeOf(typeof(NOTIFYICONDATAW)); } }
}
