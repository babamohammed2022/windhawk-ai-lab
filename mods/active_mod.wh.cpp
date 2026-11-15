// ==WindhawkMod==
// @id              win81-update3-shell-recreation
// @name            Windows 8.1 Update 3 Shell Recreation
// @name:it         Ricreazione del menu Start di Windows 8.1 Update 3
// @name:es         Recreación del menú Inicio de Windows 8.1 Update 3
// @name:fr         Recréation du menu Démarrer de Windows 8.1 Update 3
// @name:pt         Recriação do menu Iniciar do Windows 8.1 Atualização 3
// @description     Recreates the Windows 8.1 Update 3 shell on Windows 10 and 11: the Start menu, the Charms bar with its search pane, Settings, Devices and Share
// @description:it  Ricrea su Windows 10 e Windows 11 il menu Start di Windows 8.1 Update 3 (quello spedito con Windows RT 8.1 Update 3: layout di Windows 7, stile Metro piatto, con tile)
// @description:es  Recrea en Windows 10 y Windows 11 el menú Inicio de Windows 8.1 Actualización 3 (el que llegó con Windows RT 8.1 Update 3: diseño de Windows 7, estilo Metro plano, con mosaicos)
// @description:fr  Recrée sous Windows 10 et Windows 11 le menu Démarrer de Windows 8.1 Update 3 (celui livré avec Windows RT 8.1 Update 3 : disposition Windows 7, style Metro plat, avec vignettes)
// @description:pt  Recria no Windows 10 e no Windows 11 o menu Iniciar do Windows 8.1 Atualização 3 (aquele que veio com o Windows RT 8.1 Update 3: layout do Windows 7, estilo Metro plano, com blocos)
// @version         1.6.0
// @author          babamohammed
// @github          https://github.com/babamohammed2022
// @license         GPL-3.0-or-later
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luser32 -lgdi32 -ldwmapi -lshell32 -loleaut32 -luuid -lshcore -lcomctl32 -lshlwapi -ladvapi32 -lgdiplus -lpowrprof -lsecur32 -lmsimg32 -luxtheme -ldcomp -ld3d11 -ldxgi -ld2d1 -ldwrite -lwindowscodecs -lcrypt32 -lwbemuuid -ldxva2
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows 8.1 Update 3 Shell Recreation

This mod recreates the **Windows 8.1 Update 3 Start menu** on Windows 10 and
Windows 11: the hybrid menu Microsoft previewed at Build 2014 and, in its final
form, shipped only with **Windows RT 8.1 Update 3** (September 2015). It is the
Windows 7 Start menu layout — a narrow left column with the programs list, All
apps and a search box, the account row and the power button — redrawn flat and
Metro-styled, with a grid of colored tiles on the right. Not the Start screen:
the menu.

The native Start menu is neither themed nor patched: this mod builds its own
window inside Explorer and opens it in place of the system one.

## What this mod is

One mod, one DLL. The Windows 8.1 Update 3 Start menu and the Charms bar with
its search pane are built by the same module, in the same Explorer process, and
share one set of settings.

## Version history

* **1.6.0** — The Charms bar, its search pane and the Settings, Devices and Share
  panels move into this mod: the two mods were merged into one DLL. Start is
  unchanged.


* **1.5.0** — All apps no longer narrows the menu and no longer hides the
  tiles: as in DirectStart (whose GridPrograms/GridTogglable swap only
  changes the left column's content), pressing "Tutte le app" leaves the
  window wide with every tile in place while the left column shows the flat
  alphabetical programs list; the account row and the power button stay too.
  The 273 px narrow state is now reserved for what DirectStart uses it for:
  no pinned tiles at all ("Hiding tiles section"), applied live when the
  last tile is unpinned and reverted when one is pinned again.
* **1.4.0** — the context menus are now a port of the Windows 8.1 Start Screen
  Recreation mod's menus: the same window logic (owned popup with
  CS_DROPSHADOW, modal loop, cascading submenu with 220/350 ms timers) and the
  same render (white panel, 1 px #C8C8C8 border, Segoe UI 15 px, 34 px rows,
  full-accent hover with white text, #D6D6D6 separators, check mark and
  chevron); the Resize submenu of the tile menu carries the check mark on the
  current size. The search row is drawn straight on the left column: the white
  rectangle is gone for good, only the hint, the white query with its caret
  and the magnifier remain, and the pointer becomes the text I-beam over it.
  Clicking the empty search box no longer blanks the app list: the normal
  Start content stays until the first character is typed. Privacy mode now
  replaces the account name with the localized generic "Utente" label instead
  of hiding it. Going to All apps now reliably narrows the window (the
  minimum track width drops to the narrow width and a clamped resize is
  retried), so the tiles always disappear.
* **1.3.0** — the search box is no longer a full-width white slab: following
  Win7Taskbar and DirectStart it is now an inset field (8 px side margins,
  32 px tall) with a translucent 1 px border that darkens the column color
  behind it (#33000000 in DirectStart), white interior, gray hint and the
  magnifier inside the box. The account and power flyouts are restyled like
  the Windows 8.1 RT3 user menu (image reference): a light steel panel whose
  tint, like the original, follows the system color, headed by the circular
  account picture and the account name, with rows that highlight in the
  system accent.
* **1.2.0** — the All apps view becomes the Win7-style "Back" section of the
  leaked Update 3 menu: opening it narrows the window to the left column alone
  (273 px, like DirectStart's tiles-less state) and shows a flat alphabetical
  programs list — compact 30 px rows, 16 px icons, yellow shell folders
  interleaved with the apps, no letter headers — with a light Win7-style
  scrollbar; the account and power buttons return when going back. The left
  column text (app lists, account name, toggle labels) and the tile group
  names are now set in **Segoe UI Light**, the typeface of the leaked menu.
  Privacy mode now hides the account name completely instead of replacing it
  with a placeholder. The open/close slide animation has been removed: the
  Update 3 menu pops in and out instantly.
* **1.1.0** — structural rework to match the RT Update 3 menu exactly: the menu
  is now 533 px wide with the two-column tile pane built from 56 px small cells
  (8 px gutter) so small, medium, wide and large tiles flow like on the Start
  screen; the left column is drawn on the darkened menu color like on the
  original; the default tile set mixes small and medium tiles; tile colors are
  assigned from each app's icon (closest Windows 8 palette color, with
  DirectStart's per-app overrides); the search magnifier is mirrored to point
  right and drawn in the original 50% gray; the All apps toggle uses the
  Update 3 arrows; the tile rim is blended at 40% and the hover ring is 3 px
  of 24% white, as in DirectStart's Metro skin.
* **1.0.0** — first release.

## Where everything comes from

This mod is a recombination of existing recreations, following the same fork
approach as the *Windows 11 Settings Styler (Vista Aero Edition)* project:

* The engine — the Explorer integration (Win key and Start button hooks), the
  app catalog (Most used, Recently added, All apps with folders, search), the
  tile grid with drag & drop and resizing, the keyboard model and the storage —
  is **babamohammed2022's Windows 10 1507 Start Menu Recreation** Windhawk mod,
  copied and re-laid-out.
* The flat Metro styling — the Windows 8.1 background colors, the tile shading,
  the hover treatment — is taken from **babamohammed2022's Windows 8.1 Start
  Screen Recreation** Windhawk mod.
* The interface itself — the 267 px left column, the darkened left column
  background, the account and power buttons in the header row, the All apps
  toggle with its Segoe UI Symbol arrows, the white search box, the small-cell
  tile grid (56 px cells, 8 px gutter, 56/120/248 px tiles) and the Windows 8
  tile palette assigned from each app's icon — follows **lixkote's
  DirectStart**, the Windows RT Update 3 Start menu recreation for Windows 8.1.

The styling engine of the mod is therefore unchanged upstream code; what this
fork adds is the Update 3 layout, the Metro rendering and the new settings.

## Getting started

* Enable the mod in Windhawk. The new menu becomes active immediately, with no
  need to restart Explorer or sign out.
* The menu opens with the Win key or with a click on the Start button, exactly
  like the system one.
* The window can be resized by dragging its top or right edge, and the chosen
  size is remembered.

## The menu

* **Left column** — the Windows 7 arrangement of the Update 3 menu: your
  account picture and name with the power button in the top row (both open
  Metro menus: change account / lock / sign out, and sleep / shut down /
  restart / hibernate), the programs list (Most used and Recently added, or
  All apps with expandable folders), the All apps toggle and the white search
  box at the bottom. Typing anywhere searches; the box mirrors the query with
  a blinking caret, and Enter opens the best match.
* **All apps (the "Back" section)** — Win7 All Programs style, as in the
  leaked Update 3 photos: the menu narrows to the left column alone (273 px),
  the list becomes a flat alphabetical flow of compact 30 px rows with 16 px
  icons and the classic yellow folder icon, folders expand in place, and the
  scrollbar is the light Win7 one. The toggle turns into "Back" and the
  account/power row reappears as soon as you go back.
* **Tiles** — colored tiles in the four Windows 8 sizes (Small, Medium, Wide,
  Large) on a Metro grid. By default each app gets a color from the Windows 8
  default palette (the ten colors DirectStart documents), shaded like a
  Windows 8.1 tile; the settings can switch to the accent color or to colors
  sampled from each app's icon. Tiles are dragged between cells, resized and
  pinned/unpinned with the context menu, and an optional live-tile flip is
  available for the Calendar tile.
* **Presentation** — one flat Metro background over the whole menu (the
  Windows 8.1 Start screen purple by default, the accent color, or a custom
  color), white **Segoe UI Light** text in the left column and the tile group
  names, resizable window, instant (animation-free) open and close, and
  per-monitor DPI awareness.
* **Storage** — tile layout, window size and launch counts are kept in
  Windhawk's mod storage. Nothing is written outside it.

## Keyboard

* **Win** — opens or closes the menu.
* **Any character** — starts a search straight away; the best match is
  selected automatically.
* **Up / Down** — move the selection through the app list, then on to the
  account button, the power button, or the bottom bar (All apps, search box).
* **Right / Left** — enter the tile grid and return to the left column. Inside
  the grid, the arrow keys move between neighbouring tiles and across groups.
* **Tab / Shift+Tab** — cycle through the areas of the menu: account button,
  power button, app list, All apps, search box, tiles.
* **Page Up / Page Down** — scroll the list one screen at a time.
* **Home / End** — jump to the first or last entry of the list, or of the
  focused tile group.
* **Enter** — opens the selected item; on a folder of All apps it expands or
  collapses it; on the account or power buttons it opens their menu; in the
  search box it opens the best match.
* **Menu key or Shift+F10** — opens the context menu of the selected item (pin,
  unpin, resize, run as administrator, open file location).
* **Esc** — clears an active search, otherwise closes the menu.
* **Ctrl+A** — selects the whole search text so that it can be replaced.

Keyboard focus and mouse hover share a single highlight: moving the pointer
hands the highlight back to the mouse, and the next arrow key takes it over
again.

## Notes

* Default tiles only contain applications found on the system. A missing
  legacy app leaves a gap in the default layout; this is expected behaviour
  rather than a defect.
* The menu is opened by intercepting the Win key and clicks on the Start button
  through low-level hooks that run on a dedicated thread. Clicks are
  intercepted only when a taskbar window is actually under the pointer, so
  full-screen applications covering the taskbar keep receiving them.
* Unlike the 1507 menu this recreation is based on, the Update 3 menu has no
  File Explorer / Settings row at the bottom of the left column: as on the
  original, those live in the tiles and the app list. Pin your own tiles for
  one-click access.
* Windhawk must already be running with this mod enabled at sign-in. Portable
  installations need a Startup-folder shortcut to `windhawk.exe -tray-only`.

## Known limitations

* Live tiles are limited: Windows does not provide a documented API that lets a
  third-party Start menu read another app's live tile content. Only the Calendar
  tile is animated, showing today's weekday and date computed locally; all other
  tiles stay static.
* The context menus are light Win32 owner-drawn approximations of the immersive
  Windows 8.1 menus, not the real DirectUI ones (same technique as the Start
  screen recreation mod).
* Segoe UI Light is used through its family name; if the font is missing, GDI
  substitutes the closest match (plain Segoe UI).

## Credits

* **cips** — contribution: the concept, the source material and the feedback
  that shaped this recombination
* **babamohammed2022** — the Windows 10 1507 Start Menu Recreation mod (the
  engine this mod is a fork of) and the Windows 8.1 Start Screen Recreation
  mod (the Metro styling): https://github.com/babamohammed2022
* **lixkote** — DirectStart, the Windows RT Update 3 Start menu recreation
  whose layout, tile sizes and palette define this menu's interface:
  https://github.com/lixkote/DirectStart — which itself builds on Nazgul07's
  AFSM and Splitwirez's Start9
* **AdmnistratoX** — the original Windows 8 (8045) Start Screen mod the
  recreation mods build upon
* **m417z** — Windhawk itself, and the Start Menu Styler mods used as a
  technical reference
* The **Windows 11 Settings Styler (Vista Aero Edition)** fork project — the
  fork template this recombination follows

## Trademark note

This modification is not affiliated with, endorsed by, or sponsored by
Microsoft. It represents a community contribution to help users improve their
Windows experience by recreating a legacy component of an old operating system.
Windows is a trademark owned by Microsoft Corporation. This modification is an
independent companion project intended to complement, not replace, the standard
Windows experience, and is provided free of charge for personal, non-commercial
use. For problems, please report an issue on GitHub.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
# ------------------------------------------------------------------ Start menu

- accentMode: auto
  $name: Accent color
  $description: This setting controls which accent color is used for Start menu highlights, the search selection and the accent-colored tiles. "System accent" follows the color configured in Windows personalisation settings, while "Windows 8.1 Update 3 default" restores the fixed blue of the Windows 8 tile palette (#0A5BC4, as documented by DirectStart) for a more authentic retro appearance.
  $options:
  - auto: System accent
  - classic: Windows 8.1 Update 3 default
- backgroundColorMode: classic
  $name: Start menu background
  $description: The Update 3 menu was painted with the Start screen color. "Windows 8.1 default" uses the purple of a fresh Windows 8.1 Start screen (#4617B4), "Accent color" follows the Windows accent color like the 8.1 "Show accent color on Start" option (very light accents are darkened so white text stays readable), and "Custom color" uses the color below.
  $options:
  - classic: Windows 8.1 default (purple)
  - accent: Accent color
  - custom: Custom color
- backgroundColorCustom: "4617B4"
  $name: Custom background color (RRGGBB)
  $description: The background color used when "Start menu background" is set to "Custom color", written as hexadecimal RRGGBB (for example 4617B4). Invalid values fall back to the Windows 8.1 default purple.
- tileColorMode: metro
  $name: Tile colors
  $description: The "Windows 8 default palette" gives every tile a color from the ten-color Windows 8 Start palette (as documented by DirectStart), assigned per app so an app always keeps its color. "Accent color" paints every tile with the accent color, like Windows 10. "Sampled from the app icon" derives each tile's color from its app icon.
  $options:
  - metro: Windows 8 default palette (per app)
  - accent: Accent color
  - icon: Sampled from the app icon
- tileGradients: true
  $name: Windows 8.1 tile shading
  $description: Windows 8 and 8.1 never drew flat tiles — each tile is slightly darker towards one edge and lighter towards the other. This setting applies that shading (the left-to-right sweep DirectStart draws, derived from the palette) to every tile. Turning it off restores a flat fill.
- liveTileAnimation: false
  $name: Calendar tile flip animation
  $description: This setting enables the periodic flip animation on the Calendar tile only, which then alternates between its icon and today's weekday and date, computed locally. It is disabled by default. Microsoft documents tile notifications as a write-only API for an app's own tile (TileUpdateManager.CreateTileUpdaterForApplication), so there is no supported way for a third-party Start menu to read the live content of Mail, Photos, Weather or other apps; those tiles therefore stay static instead of showing made-up content.
- liveTileIntervalMs: 4000
  $name: Live tile flip interval (ms)
  $description: This setting defines how many milliseconds elapse between each Calendar tile flip when the flip animation is enabled. Lower values make the tiles cycle more rapidly and feel busier, while higher values produce a calmer, more subdued effect. The default of 4000 ms matches the pacing used by the original live tiles.
- menuWidthOverride: 0
  $name: Menu width override in px (0 = default)
  $description: This setting overrides the width of the Start menu in pixels (measured at 100% scaling). A value of 0 keeps the default width, or the width the menu was last resized to. Any positive value forces the menu to that width, even if the menu was resized by dragging its edge. The default 533 px holds the 267 px left column plus the 266 px tile pane (two medium tile columns of small 56 px cells), as on the RT Update 3 menu.
- profilePicturePath: ""
  $name: Profile picture file path (empty = use Windows account picture, then bundled avatar fallback)
  $description: This setting specifies a custom file path to an image that will be used as the profile picture shown in the Start menu. When left empty, the mod falls back to the Windows account picture, and if that is unavailable it uses the bundled fallback avatar shipped with the mod, ensuring a picture is always displayed.
- privacyMode: false
  $name: Privacy mode (generic account name)
  $description: This setting replaces the Windows account name in the Start menu with a generic localized label ("Utente" on an Italian system, "User" on an English one), which is useful when taking screenshots, recording videos, or streaming without exposing personal information. The account picture is still shown. When enabled, the real name is never even read from the system.
- tileLayout: ""
  $name: Import tile layout (one-time, empty = none)
  $description: This setting allows to paste a serialized tile layout here (a "WHSM2#..." string) to import it. The layout is applied once, the first time the value changes; after that, your own tile drags, resizes and pins take precedence again. The current layout is otherwise saved automatically in Windhawk's mod storage, so most users can leave this empty.

# -------------------------------------------------------------- Charms bar

- panelColor: "0096BB"
  $name: Panel colour
- resultHighlightColor: ""
  $name: Result highlight colour
- animScalePct: 100
  $name: Animation speed
- flashColor: ""
  $name: Flash start colour
- flashDelayMs: 50
  $name: Delay before the colour starts fading
- followThemeContentFade: true
  $name: Follow current theme for content fade
- useThemeContentAnimation: false
  $name: Use current theme for content slide
- contentSlidePx: -1
  $name: Extra slide distance of the title and search box
- titleSlidePct: 40
  $name: Title slide distance
- contentGroupStagger: 0
  $name: Everywhere and search box stagger index
- maxResults: 8
  $name: Maximum number of app results
- showFilesRow: true
  $name: TESTTTT
- fileTemplate: "search-ms:displayname=Search%20Results&query={q}"
  $name: Command for files row and Enter without results
- webTemplate: ""
  $name: Optional web search row
- notificationTestSeconds: 0
  $name: Notifications test duration
- testHotkey: true
  $name: Test hotkeys

- startButton: custom
  $name: Start button
  $options:
  - custom: Own 8102-style Start button
  - windows: The real Windows Start button
- cornerSize: 2
  $name: Hot corner size (pixels)
- showDelay: 150
  $name: Open delay (ms)
- hideDelay: 300
  $name: Close delay (ms)
- hostWindow: chain
  $name: Window handed to Search / Settings / Start
  $options:
  - chain: default
  - foreground: The window that had focus when the charm was clicked
  - desktop: The desktop window
- debugLog: false
  $name: Debug log
*/
// ==/WindhawkModSettings==


// ============================== Mod 1: Windows 8.1 Update 3 Start menu ==============================

/*
 Overview of how the mod works
 ----------------------------
 * Anchoring: the Start button rectangle is read from the Win32 "Start" child
   window (Windows 10), from UI Automation (AutomationId "StartButton", Windows 11
   XAML taskbar) or, as a last resort, derived from the taskbar rectangle. Primary
   and secondary taskbars are both handled. The menu is placed against the
   taskbar edge, clamped to the monitor work area, and laid out at that monitor's
   DPI (GetDpiForMonitor / WM_DPICHANGED).
 * Opening the menu: a WH_KEYBOARD_LL hook turns a bare Win tap into a toggle of
   the custom menu (an inert key, VK 0xE8, is injected before the Win release so
   the native menu is not opened; the release itself is passed through). A
   WH_MOUSE_LL hook swallows a left click on the Start button only when the
   window under the cursor belongs to a taskbar. Both hooks live on a dedicated
   thread that does nothing but pump messages, so slow work on the UI thread can
   never trip LowLevelHooksTimeout. WH_GETMESSAGE hooks on the Progman and
   taskbar threads drop WM_SYSCOMMAND/SC_TASKLIST. The cached Start rectangles are
   recomputed on the UI thread when the mouse enters a taskbar, when the menu
   opens, and on display/work-area changes; there is no periodic UIA polling.
 * Keyboard: the menu window takes the focus when it opens, so arrow keys,
   Tab, Home/End, Page Up/Down, Enter and the context-menu key are handled by
   its own window procedure. The keyboard highlight reuses the hover state, so
   only one element is ever highlighted; moving the mouse hands the highlight
   back to the pointer.
 * Tiles: front face = icon + name. Only the Calendar tile has a back face
   (weekday + date from GetDateFormatEx), because that is the only live content
   that can be computed locally: the documented tile APIs (TileUpdateManager /
   TileUpdater) are write-only and scoped to the calling app, so the real
   content of other apps' live tiles cannot be read. The flip is off by default
   and is a cosine deformation drawn into a GDI double buffer.
 * Lifetime: the menu window, catalog, GDI+ objects and hooks are created and
   destroyed on the mod's own threads. Globals with non-trivial teardown are
   marked [[clang::no_destroy]] and released explicitly when the UI thread exits,
   so nothing runs under the loader lock when Explorer exits.
*/

#ifndef NOMINMAX
#define NOMINMAX
#endif
#define SECURITY_WIN32

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <knownfolders.h>
#include <sddl.h>
#include <uiautomation.h>
#include <uxtheme.h>
#include <shellscalingapi.h>
#include <powrprof.h>
// ---------------------------------------------------------------------------------------
// Due mod, un compilatore: <endpointvolume.h> (Charms bar) e <security.h> (Start menu)
// dichiarano entrambi Network, per due cose diverse. Caricare <security.h> con le guardie di
// ntsecapi.h gia' in posizione evita la ridefinizione; nessuna delle due parti usa
// SECURITY_LOGON_TYPE.
// ---------------------------------------------------------------------------------------
#define _NTLSA_IFS_
#include <security.h>
#undef _NTLSA_IFS_
#include <windhawk_utils.h>
#include <wrl/client.h>

#include <algorithm>
#include <cwctype>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <climits>
#include <exception>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

using Microsoft::WRL::ComPtr;
using namespace Gdiplus;

static ULONG_PTR g_gdiplusToken = 0;
static HICON g_stockFolderIcon = nullptr;
static HICON g_stockFolderIconSmall = nullptr;
static bool g_stockFolderIconTriedSmall = false;
static bool g_stockFolderIconTriedLarge = false;
static HICON g_stockAppIcon = nullptr;
// Populated and used on the menu UI thread only. Cleared before catalog icon
// handles are replaced, so a recycled HICON value cannot return a stale bitmap.
// [[clang::no_destroy]]: the GDI+ bitmaps are released explicitly by the UI
// thread before GdiplusShutdown; the automatic destructor must not run at
// process exit (see the Windhawk wiki, "Global objects and process shutdown").
[[clang::no_destroy]] static std::optional<
    std::unordered_map<HICON, std::unique_ptr<Gdiplus::Bitmap>>>
    g_iconBitmapCache{std::in_place};
static void DrawAppIconOrFallback(HDC dc, HICON icon, int x, int y, int size);

constexpr UINT WM_APP_TOGGLE = WM_APP + 101;
constexpr UINT WM_APP_HIDE = WM_APP + 102;
constexpr UINT WM_APP_REFRESH = WM_APP + 103;
constexpr UINT WM_APP_PROFILE_PHOTO_READY = WM_APP + 104;
constexpr UINT WM_APP_REFRESH_ANCHOR = WM_APP + 105;
constexpr UINT_PTR TIMER_LIVE_FLIP = 2001;
constexpr UINT_PTR TIMER_LIVE_TICK = 2002;
constexpr UINT_PTR TIMER_ALL_APPS_SCROLL_REPEAT = 2004;
constexpr UINT_PTR TIMER_TILE_ANIM = 2005;
constexpr UINT_PTR TIMER_SEARCH_CARET = 2006;
constexpr int TILE_PRESSED_SCALE_PERCENT = 94; // subtle press feedback; inspired by the 8045 reference mod.

// Tile movement animations, ported from the Windows 8 (8045) Start screen mod:
// a tile keeps an animated offset from its slot and eases into it exponentially
// instead of jumping, the pressed tile shrinks a little and the dragged one is
// lifted above the grid, slightly enlarged and semi-transparent. Only painting
// is animated: hit testing and the saved layout keep using the slot rectangles.
constexpr UINT TILE_ANIM_INTERVAL_MS = 16;      // ~60 frames per second
constexpr float TILE_ANIM_GLIDE_RATE = 16.0f;   // k = 1 - exp(-dt * rate)
constexpr float TILE_ANIM_SCALE_RATE = 22.0f;   // press/lift scale easing
constexpr float TILE_ANIM_SETTLE_PX = 0.3f;     // below this the glide is over
constexpr float TILE_ANIM_SETTLE_SCALE = 0.001f;
constexpr float TILE_PRESSED_SCALE = TILE_PRESSED_SCALE_PERCENT / 100.0f;
constexpr float TILE_DRAG_SCALE = 1.05f;        // the lifted tile grows by 5%
constexpr BYTE TILE_DRAG_ALPHA = 235;           // ~92% opacity, as in the reference
constexpr BYTE kMenuOpacity = 255; // the Update 3 menu was fully opaque
// The original 1507 Showing/Hiding paths pass 0x50 to private DWM calls.
// The RT Update 3 menu, however, appears and disappears with no slide at all:
// the leaked hardware photos and the reference recreations show an instant
// popup, so no animation is played here either.

// Context menu command identifiers
constexpr UINT IDM_OPEN_APP         = 3001;
constexpr UINT IDM_RUNAS_ADMIN      = 3002;
constexpr UINT IDM_OPEN_LOCATION    = 3003;
constexpr UINT IDM_PIN_TO_START     = 3004;
constexpr UINT IDM_UNPIN_FROM_START = 3005;
constexpr UINT IDM_RESIZE_SMALL     = 3006;
constexpr UINT IDM_RESIZE_MEDIUM    = 3007;
constexpr UINT IDM_RESIZE_WIDE      = 3008;
constexpr UINT IDM_RESIZE_LARGE     = 3009;
constexpr UINT IDM_TOGGLE_LIVE      = 3010;

constexpr UINT IDM_USER_SETTINGS    = 3101;
constexpr UINT IDM_USER_LOCK        = 3102;
constexpr UINT IDM_USER_SIGNOUT     = 3103;

constexpr UINT IDM_POWER_SLEEP      = 3201;
constexpr UINT IDM_POWER_SHUTDOWN   = 3202;
constexpr UINT IDM_POWER_RESTART    = 3203;
constexpr UINT IDM_POWER_HIBERNATE  = 3204;

// ===================== ERROR HANDLING =====================
#define GUARDED(label, ...)                                                     \
    try {                                                                        \
        __VA_ARGS__                                                              \
    } catch (const std::exception& _e) {                                         \
        Wh_Log(L"[%s] C++ Exception: %S", label, _e.what());                     \
    } catch (...) {                                                              \
        Wh_Log(L"[%s] Unknown exception caught", label);                         \
    }

// ===================== RAII WRAPPERS =====================
template <typename T, typename Deleter>
class UniqueRes {
    T h_{};
public:
    UniqueRes() = default;
    explicit UniqueRes(T h) : h_(h) {}
    UniqueRes(const UniqueRes&) = delete;
    UniqueRes& operator=(const UniqueRes&) = delete;
    UniqueRes(UniqueRes&& o) noexcept : h_(o.h_) { o.h_ = T{}; }
    UniqueRes& operator=(UniqueRes&& o) noexcept {
        if (this != &o) reset(o.release());
        return *this;
    }
    ~UniqueRes() { reset(); }

    T get() const { return h_; }
    T release() { T t = h_; h_ = T{}; return t; }
    void reset(T h = T{}) {
        if (h_) Deleter()(h_);
        h_ = h;
    }
    explicit operator bool() const { return h_ != T{}; }
};

struct DelObj  { void operator()(HGDIOBJ h) const { DeleteObject(h); } };
struct DelIcon { void operator()(HICON h)   const { DestroyIcon(h); } };
struct DelWnd  { void operator()(HWND h)    const { DestroyWindow(h); } };
struct DelHnd  { void operator()(HANDLE h)  const { CloseHandle(h); } };
struct DelDC   { void operator()(HDC h)     const { DeleteDC(h); } };

using UniqueBitmap = UniqueRes<HBITMAP, DelObj>;
using UniqueFont   = UniqueRes<HFONT, DelObj>;
using UniqueBrush  = UniqueRes<HBRUSH, DelObj>;
using UniqueRegion = UniqueRes<HRGN, DelObj>;
using UniquePen    = UniqueRes<HPEN, DelObj>;
using UniqueIcon   = UniqueRes<HICON, DelIcon>;
using UniqueHwnd   = UniqueRes<HWND, DelWnd>;
using UniqueHandle = UniqueRes<HANDLE, DelHnd>;
using UniqueMemDC  = UniqueRes<HDC, DelDC>;

// FromHICON can lose semitransparent edge pixels on some legacy Shell icons.
// Copy the documented ICONINFO color bitmap and, when its alpha plane is empty,
// reconstruct transparency from the documented AND mask before handing pixels
// to GDI+ as straight 32-bit ARGB.
static std::unique_ptr<Gdiplus::Bitmap> CreateGdiplusBitmapFromIcon(HICON icon) {
    ICONINFO iconInfo{};
    if (!icon || !GetIconInfo(icon, &iconInfo)) return {};
    UniqueBitmap color(iconInfo.hbmColor);
    UniqueBitmap mask(iconInfo.hbmMask);
    if (!color) return {}; // monochrome icon; caller uses the native fallback

    BITMAP sourceInfo{};
    if (GetObjectW(color.get(), sizeof(sourceInfo), &sourceInfo) != sizeof(sourceInfo) ||
        sourceInfo.bmWidth <= 0 || sourceInfo.bmHeight <= 0 ||
        sourceInfo.bmWidth > 512 || sourceInfo.bmHeight > 512) return {};
    const int width = sourceInfo.bmWidth;
    const int height = sourceInfo.bmHeight;
    const size_t pixelBytes = static_cast<size_t>(width) * static_cast<size_t>(height) * 4;
    std::vector<BYTE> pixels(pixelBytes);

    BITMAPINFO colorInfo{};
    colorInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    colorInfo.bmiHeader.biWidth = width;
    colorInfo.bmiHeader.biHeight = -height; // top-down rows
    colorInfo.bmiHeader.biPlanes = 1;
    colorInfo.bmiHeader.biBitCount = 32;
    colorInfo.bmiHeader.biCompression = BI_RGB;
    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return {};
    const int colorLines = GetDIBits(screenDc, color.get(), 0, static_cast<UINT>(height),
                                    pixels.data(), &colorInfo, DIB_RGB_COLORS);
    ReleaseDC(nullptr, screenDc);
    if (colorLines != height) return {};

    bool hasAlpha = false;
    bool hasPartialAlpha = false;
    bool alphaAllOpaque = true;
    for (size_t i = 3; i < pixels.size(); i += 4) {
        const BYTE a = pixels[i];
        hasAlpha = hasAlpha || a != 0;
        hasPartialAlpha = hasPartialAlpha || (a != 0 && a != 255);
        alphaAllOpaque = alphaAllOpaque && a == 255;
    }

    std::vector<BYTE> maskBits;
    size_t maskStride = ((static_cast<size_t>(width) + 31u) / 32u) * 4u;
    bool hasTransparentMaskPixel = false;
    if (mask) {
        maskBits.resize(maskStride * static_cast<size_t>(height));
        struct MaskBitmapInfo {
            BITMAPINFOHEADER header;
            RGBQUAD colors[2];
        } maskInfo{};
        maskInfo.header.biSize = sizeof(BITMAPINFOHEADER);
        maskInfo.header.biWidth = width;
        maskInfo.header.biHeight = -height;
        maskInfo.header.biPlanes = 1;
        maskInfo.header.biBitCount = 1;
        maskInfo.header.biCompression = BI_RGB;
        maskInfo.colors[0] = RGBQUAD{0, 0, 0, 0};
        maskInfo.colors[1] = RGBQUAD{255, 255, 255, 0};
        screenDc = GetDC(nullptr);
        if (screenDc) {
            const int maskLines = GetDIBits(screenDc, mask.get(), 0, static_cast<UINT>(height),
                                            maskBits.data(), reinterpret_cast<BITMAPINFO*>(&maskInfo), DIB_RGB_COLORS);
            ReleaseDC(nullptr, screenDc);
            if (maskLines == height) {
                for (int y = 0; y < height && !hasTransparentMaskPixel; ++y) {
                    const BYTE* row = maskBits.data() + static_cast<size_t>(y) * maskStride;
                    for (int x = 0; x < width; ++x) {
                        if ((row[x / 8] & (0x80u >> (x % 8))) != 0) {
                            hasTransparentMaskPixel = true;
                            break;
                        }
                    }
                }
            } else {
                maskBits.clear();
            }
        } else {
            maskBits.clear();
        }
    }

    // 32-bit icons with genuine partial alpha use that channel. Older icons
    // commonly have an all-zero alpha plane (or an opaque plane plus AND mask).
    // If neither a useful alpha plane nor a readable AND mask exists, let
    // DrawIconEx render the HICON rather than caching a potentially black box.
    if (!hasAlpha && maskBits.empty()) return {};
    const bool useMask = !hasPartialAlpha &&
                         ((!hasAlpha && !maskBits.empty()) ||
                          (alphaAllOpaque && hasTransparentMaskPixel));
    auto bitmap = std::make_unique<Gdiplus::Bitmap>(width, height, PixelFormat32bppARGB);
    if (bitmap->GetLastStatus() != Gdiplus::Ok) return {};
    Gdiplus::Rect bounds(0, 0, width, height);
    Gdiplus::BitmapData dst{};
    if (bitmap->LockBits(&bounds, Gdiplus::ImageLockModeWrite,
                         PixelFormat32bppARGB, &dst) != Gdiplus::Ok) return {};
    for (int y = 0; y < height; ++y) {
        const BYTE* src = pixels.data() + static_cast<size_t>(y) * static_cast<size_t>(width) * 4;
        BYTE* out = static_cast<BYTE*>(dst.Scan0) + static_cast<ptrdiff_t>(y) * dst.Stride;
        const BYTE* maskRow = maskBits.empty() ? nullptr : maskBits.data() + static_cast<size_t>(y) * maskStride;
        for (int x = 0; x < width; ++x) {
            BYTE alpha = src[x * 4 + 3];
            if (useMask && maskRow) {
                alpha = (maskRow[x / 8] & (0x80u >> (x % 8))) ? 0 : 255;
            } else if (!hasAlpha && !maskRow) {
                alpha = 255;
            }
            out[x * 4 + 0] = alpha ? src[x * 4 + 0] : 0;
            out[x * 4 + 1] = alpha ? src[x * 4 + 1] : 0;
            out[x * 4 + 2] = alpha ? src[x * 4 + 2] : 0;
            out[x * 4 + 3] = alpha;
        }
    }
    bitmap->UnlockBits(&dst);
    return bitmap;
}

// Derive a stable brand-like tile fill from the icon's dominant saturated hue.
// Called when a tile is attached/refreshed, never from the paint loop.
static COLORREF GetIconAccentColor(HICON icon, COLORREF fallback = RGB(10, 91, 196)) {
    try {
        auto bitmap = CreateGdiplusBitmapFromIcon(icon);
        if (!bitmap || bitmap->GetLastStatus() != Gdiplus::Ok) return fallback;
        const int width = static_cast<int>(bitmap->GetWidth());
        const int height = static_cast<int>(bitmap->GetHeight());
        if (width <= 0 || height <= 0) return fallback;

        Gdiplus::Rect bounds(0, 0, width, height);
        Gdiplus::BitmapData data{};
        if (bitmap->LockBits(&bounds, Gdiplus::ImageLockModeRead,
                             PixelFormat32bppARGB, &data) != Gdiplus::Ok) return fallback;
        double weight[24]{};
        double sumR[24]{}, sumG[24]{}, sumB[24]{};
        const int stepX = std::max(1, width / 32);
        const int stepY = std::max(1, height / 32);
        for (int y = 0; y < height; y += stepY) {
            const BYTE* row = static_cast<const BYTE*>(data.Scan0) + static_cast<ptrdiff_t>(y) * data.Stride;
            for (int x = 0; x < width; x += stepX) {
                const BYTE* px = row + static_cast<ptrdiff_t>(x) * 4;
                const double b = px[0] / 255.0, g = px[1] / 255.0, r = px[2] / 255.0;
                const double alpha = px[3] / 255.0;
                if (alpha < 0.38) continue;
                const double hi = std::max(r, std::max(g, b));
                const double lo = std::min(r, std::min(g, b));
                const double delta = hi - lo;
                if (hi < 0.18 || delta < 0.12) continue; // ignore shadows and neutral pixels
                double hue = 0.0;
                if (hi == r) hue = 60.0 * std::fmod((g - b) / delta, 6.0);
                else if (hi == g) hue = 60.0 * ((b - r) / delta + 2.0);
                else hue = 60.0 * ((r - g) / delta + 4.0);
                if (hue < 0.0) hue += 360.0;
                const int bin = std::min(23, static_cast<int>(hue / 15.0));
                const double w = alpha * (delta / std::max(0.01, hi));
                weight[bin] += w;
                sumR[bin] += r * w;
                sumG[bin] += g * w;
                sumB[bin] += b * w;
            }
        }
        bitmap->UnlockBits(&data);
        int best = 0;
        for (int i = 1; i < 24; ++i) if (weight[i] > weight[best]) best = i;
        if (weight[best] < 0.5) return fallback;
        const auto toByte = [](double value) {
            return static_cast<BYTE>((std::max)(0.0, (std::min)(255.0, value * 255.0)));
        };
        return RGB(toByte(sumR[best] / weight[best]),
                   toByte(sumG[best] / weight[best]),
                   toByte(sumB[best] / weight[best]));
    } catch (...) {
        return fallback;
    }
}

static void DrawAppIconOrFallback(HDC dc, HICON icon, int x, int y, int size) {
    if (!dc || size <= 0) return;
    RECT clip{}, iconRect{x, y, x + size, y + size}, visible{};
    if (GetClipBox(dc, &clip) == ERROR || !IntersectRect(&visible, &clip, &iconRect)) return;
    if (!icon && !g_stockAppIcon) {
        SHSTOCKICONINFO stock{}; stock.cbSize=sizeof(stock);
        if (SUCCEEDED(SHGetStockIconInfo(SIID_APPLICATION,SHGSI_ICON|SHGSI_LARGEICON,&stock)))
            g_stockAppIcon=stock.hIcon;
    }
    if (!icon) icon=g_stockAppIcon;
    if (!icon) return;

    if (g_gdiplusToken && g_iconBitmapCache) {
        auto it = g_iconBitmapCache->find(icon);
        if (it == g_iconBitmapCache->end()) {
            auto bitmap = CreateGdiplusBitmapFromIcon(icon);
            if (bitmap) it = g_iconBitmapCache->emplace(icon, std::move(bitmap)).first;
        }
        if (it != g_iconBitmapCache->end()) {
            Gdiplus::Graphics graphics(dc);
            if (graphics.GetLastStatus() == Gdiplus::Ok) {
                graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBilinear);
                graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
                if (graphics.DrawImage(it->second.get(), x, y, size, size) == Gdiplus::Ok)
                    return;
            }
        }
    }
    // Native fallback for monochrome/unsupported icons or GDI+ errors.
    DrawIconEx(dc, x, y, icon, size, size, 0, nullptr, DI_NORMAL);
}

// Flat manila folder drawn only when the shell exposes no stock folder icon
// at all (minimal Wine prefixes); on Windows the real shell image is used.
static void DrawFlatFolderGlyph(HDC dc, int x, int y, int size) {
    if (!dc || size <= 0) return;
    RECT clip{}, folderRect{x, y, x + size, y + size}, visible{};
    if (GetClipBox(dc, &clip) == ERROR || !IntersectRect(&visible, &clip, &folderRect)) return;
    const int backTop = y + (size * 3) / 16;
    const int backRight = x + size - (size * 2) / 16;
    const int backBottom = y + (size * 13) / 16;
    const int frontTop = y + (size * 6) / 16;
    const int frontBottom = y + (size * 15) / 16;
    RECT back = {x + (size * 1) / 16, backTop, backRight, backBottom};
    RECT front = {x, frontTop, x + size, frontBottom};
    UniqueBrush backBrush(CreateSolidBrush(RGB(0xCE, 0x9A, 0x2A)));
    UniqueBrush frontBrush(CreateSolidBrush(RGB(0xF5, 0xC2, 0x44)));
    if (backBrush) FillRect(dc, &back, backBrush.get());
    if (frontBrush) FillRect(dc, &front, frontBrush.get());
}

// The byte buffer handed over by the worker is protected by a mutex; the bitmap
// and its stream stay confined to the UI thread. The destruction order keeps the
// stream alive for as long as GDI+ uses the image.
static std::mutex g_profilePhotoMutex;
static std::mutex g_profilePhotoPathMutex;
static std::wstring g_profilePhotoPath;
static std::vector<BYTE> g_profilePhotoPending;
// Account display name resolved by the worker (GetUserNameExW may contact a
// domain controller, so it never runs on the UI thread). Guarded by
// g_profilePhotoMutex; g_accountNamePendingValid marks a fresh value.
static std::wstring g_accountNamePending;
static bool g_accountNamePendingValid = false;
static ComPtr<IStream> g_profilePhotoStream;
// Released explicitly by the UI thread before GdiplusShutdown; never at process exit.
[[clang::no_destroy]] static std::unique_ptr<Gdiplus::Bitmap> g_profilePhoto;
// Bundled copy of the supplied neutral profile-avatar PNG. Keeping its stream alive is
// required for the lifetime of the GDI+ Bitmap created from it.
static const BYTE g_defaultProfileAvatarPng[] = {
    0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, 0x00, 0x00, 0x00, 0x0D, 0x49, 0x48, 0x44, 0x52,
    0x00, 0x00, 0x00, 0x94, 0x00, 0x00, 0x00, 0x94, 0x08, 0x02, 0x00, 0x00, 0x00, 0xFA, 0x5E, 0x97,
    0x83, 0x00, 0x00, 0x10, 0x00, 0x49, 0x44, 0x41, 0x54, 0x78, 0x01, 0xEC, 0xDD, 0x09, 0x88, 0x96,
    0x55, 0xDB, 0x07, 0xF0, 0x98, 0x37, 0xDA, 0x43, 0x5B, 0xB4, 0xA8, 0x28, 0xDA, 0x24, 0x49, 0x24,
    0x4C, 0x22, 0x68, 0xCF, 0xB0, 0x98, 0xA2, 0x85, 0xA4, 0xC8, 0x8A, 0x0A, 0x4A, 0x5A, 0x6C, 0x37,
    0xA9, 0x14, 0x23, 0xD3, 0x16, 0x93, 0x4C, 0x9A, 0x0A, 0x6C, 0x33, 0x0A, 0x25, 0x29, 0x5A, 0xA8,
    0xA1, 0x24, 0xDB, 0xF7, 0xD2, 0x42, 0x02, 0xA5, 0xA0, 0x22, 0xEA, 0x6B, 0x99, 0x16, 0xA5, 0x68,
    0xB1, 0x82, 0xEF, 0x37, 0xDE, 0x76, 0x3C, 0xDE, 0xF3, 0xCC, 0xCC, 0x33, 0xCF, 0xDC, 0xDB, 0xE4,
    0x33, 0x9C, 0xEF, 0xFE, 0xAE, 0x73, 0xDD, 0xE7, 0x5C, 0xD7, 0xFF, 0xFA, 0xFF, 0xCF, 0xB9, 0xB7,
    0xE7, 0x7D, 0x7D, 0x5B, 0x36, 0x19, 0x98, 0x7F, 0x23, 0x47, 0x8E, 0x1C, 0x37, 0x6E, 0xDC, 0x05,
    0x17, 0x5C, 0x70, 0xFD, 0xF5, 0xD7, 0xCF, 0x99, 0x33, 0x67, 0xC1, 0x82, 0x05, 0xCF, 0x3F, 0xFF,
    0xFC, 0x1B, 0x6F, 0xBC, 0xF1, 0xF1, 0xC7, 0x1F, 0xAF, 0x58, 0xB1, 0xE2, 0x8B, 0x2F, 0xBE, 0xF8,
    0xBF, 0xE8, 0x4F, 0x97, 0xD3, 0x29, 0x03, 0x0C, 0x33, 0xD8, 0x14, 0x13, 0x4D, 0x17, 0x44, 0xA8,
    0x81, 0xC9, 0xC1, 0x26, 0x03, 0x49, 0xBC, 0xE1, 0xC3, 0x87, 0x63, 0xFC, 0x89, 0x27, 0x9E, 0xA0,
    0x01, 0x01, 0x66, 0xCF, 0x9E, 0x3D, 0x63, 0xC6, 0x8C, 0xC9, 0x93, 0x27, 0x9F, 0x77, 0xDE, 0x79,
    0x63, 0xC7, 0x8E, 0x1D, 0x3D, 0x7A, 0xF4, 0xBE, 0xFB, 0xEE, 0x3B, 0x64, 0xC8, 0x90, 0x41, 0x83,
    0x06, 0x6D, 0xB6, 0xD9, 0x66, 0xB1, 0x1E, 0xBA, 0x9C, 0x4E, 0x19, 0x60, 0x98, 0xC1, 0xA6, 0x98,
    0x68, 0xBA, 0x20, 0x42, 0x09, 0x28, 0xAC, 0xE0, 0x52, 0xC4, 0x13, 0x2B, 0x6E, 0x57, 0x5D, 0x3C,
    0x3B, 0x03, 0xC5, 0xB6, 0x8B, 0x8D, 0xB4, 0x74, 0xE9, 0x52, 0x8C, 0x1F, 0x71, 0xC4, 0x11, 0x34,
    0xA0, 0x04, 0x49, 0xFE, 0xF9, 0xE7, 0x9F, 0xDF, 0xD6, 0xFE, 0xAD, 0x59, 0xFB, 0xA7, 0xAB, 0x75,
    0xC7, 0xB8, 0x53, 0xDA, 0xDA, 0x81, 0x6B, 0xD6, 0x4E, 0xFA, 0x4D, 0x57, 0x10, 0xA1, 0x04, 0x14,
    0x56, 0x70, 0x29, 0x24, 0x92, 0x4E, 0x52, 0xA9, 0xBB, 0x0B, 0x55, 0x11, 0x7F, 0x45, 0xC5, 0x3B,
    0xF2, 0xC8, 0x23, 0xEF, 0xBF, 0xFF, 0xFE, 0x65, 0xCB, 0x96, 0xD9, 0x19, 0x13, 0x27, 0x4E, 0xB4,
    0x5D, 0xF0, 0xB5, 0x6A, 0xD5, 0x2A, 0xA4, 0x63, 0x1F, 0xE9, 0x1A, 0x4F, 0x26, 0x4D, 0x28, 0x4D,
    0x58, 0xC1, 0xA5, 0x10, 0x53, 0x3A, 0x49, 0xA5, 0x06, 0x00, 0x0C, 0x60, 0x38, 0x2B, 0xD8, 0xAA,
    0x25, 0xDE, 0x09, 0x27, 0x9C, 0x70, 0xCF, 0x3D, 0xF7, 0xB8, 0x39, 0xB5, 0xB7, 0xB7, 0x5B, 0xF8,
    0xBB, 0xEE, 0xBA, 0xAB, 0x9D, 0x81, 0x53, 0xCC, 0x16, 0xC9, 0x9D, 0x74, 0x92, 0x4A, 0x0D, 0x00,
    0x18, 0xC0, 0x80, 0x04, 0x18, 0x78, 0x45, 0xC2, 0xE8, 0x35, 0x57, 0x55, 0xC4, 0x3B, 0xE7, 0x9C,
    0x73, 0xDC, 0x78, 0xDA, 0xDA, 0xDA, 0xC6, 0x8F, 0x1F, 0xEF, 0x3A, 0x66, 0x07, 0xA0, 0xCF, 0x86,
    0xE8, 0xB5, 0x80, 0x5C, 0x07, 0x00, 0x00, 0x06, 0x30, 0x20, 0x01, 0x06, 0x1E, 0x90, 0xA0, 0xE6,
    0x9A, 0xB4, 0xFE, 0xE0, 0x25, 0x8B, 0x77, 0xD0, 0x41, 0x07, 0x79, 0xF0, 0xFB, 0xE4, 0x93, 0x4F,
    0xEE, 0xBD, 0xF7, 0x5E, 0x37, 0x1E, 0x8B, 0x1D, 0x59, 0x28, 0xAB, 0xBF, 0x80, 0x62, 0x46, 0x82,
    0x04, 0x18, 0x78, 0x40, 0x82, 0x0A, 0x30, 0xD8, 0xC0, 0x17, 0x93, 0xBD, 0xBB, 0x2C, 0xA5, 0x89,
    0xE7, 0xB9, 0xCE, 0x85, 0xE8, 0xD1, 0x47, 0x1F, 0x3D, 0xFB, 0xEC, 0xB3, 0x3D, 0x0A, 0x5A, 0xDD,
    0x08, 0xEA, 0x0E, 0x65, 0x75, 0xFC, 0x40, 0x82, 0x0A, 0x30, 0xD8, 0xC0, 0x2B, 0x41, 0x21, 0x65,
    0xC1, 0x2B, 0x41, 0x3C, 0xD5, 0xAA, 0x79, 0xC9, 0x92, 0x25, 0x2E, 0x44, 0xDB, 0x6C, 0xB3, 0x8D,
    0x1B, 0x0C, 0x46, 0xCA, 0xAA, 0xBF, 0xB1, 0xBC, 0x00, 0x83, 0x0D, 0xBC, 0x12, 0x14, 0xA2, 0x1C,
    0x45, 0x35, 0x16, 0xAA, 0x3F, 0xB3, 0x72, 0x14, 0xAF, 0x2B, 0xAC, 0xC1, 0x83, 0x07, 0x7B, 0x97,
    0x7A, 0xFA, 0xE9, 0xA7, 0x4F, 0x3B, 0xED, 0xB4, 0xFF, 0xFD, 0xEF, 0x7F, 0x2E, 0x44, 0x5D, 0xC7,
    0x0C, 0x2C, 0x8F, 0x12, 0x14, 0xA2, 0x1C, 0x45, 0x29, 0x4D, 0x81, 0x45, 0xE2, 0x2F, 0x4E, 0x3C,
    0xF7, 0xF9, 0x97, 0x5E, 0x7A, 0x69, 0xEA, 0xD4, 0xA9, 0xAE, 0x39, 0x96, 0xAD, 0xC5, 0x5B, 0x64,
    0x9D, 0xF9, 0xE5, 0x52, 0x88, 0x72, 0x14, 0xA5, 0x34, 0x05, 0x2A, 0x33, 0xBF, 0x5C, 0xA9, 0xC8,
    0x45, 0x88, 0xB7, 0xE7, 0x9E, 0x7B, 0xFA, 0x8A, 0x31, 0x6B, 0xD6, 0x2C, 0x4F, 0xDE, 0x6E, 0x18,
    0xAA, 0x4D, 0x81, 0xF8, 0x0F, 0x74, 0x15, 0xA5, 0x34, 0x05, 0x2A, 0x53, 0xB1, 0x4A, 0x2E, 0xA0,
    0xA8, 0xDC, 0xC5, 0xBB, 0xE4, 0x92, 0x4B, 0x5E, 0x78, 0xE1, 0x85, 0xD6, 0xD6, 0x56, 0xE5, 0x69,
    0x05, 0x94, 0x54, 0x62, 0x0A, 0x05, 0x6A, 0x8A, 0x55, 0xB2, 0xC2, 0xF3, 0x46, 0x92, 0xA3, 0x78,
    0x56, 0x9F, 0x0F, 0x86, 0xD3, 0xA6, 0x4D, 0x73, 0x49, 0x71, 0x6F, 0xC8, 0xBB, 0x92, 0xEA, 0xC4,
    0x57, 0xAC, 0x92, 0x15, 0xAE, 0x7C, 0x24, 0xE4, 0x07, 0x2C, 0x2F, 0xF1, 0x7C, 0x8C, 0x00, 0x7D,
    0xCC, 0x98, 0x31, 0x56, 0xA2, 0x96, 0x5F, 0x01, 0xD5, 0x8C, 0xAC, 0x64, 0x4D, 0xF9, 0x48, 0x40,
    0x45, 0x4E, 0x20, 0x73, 0x11, 0xCF, 0x73, 0xD7, 0xFC, 0xF9, 0xF3, 0xDD, 0x00, 0xAC, 0xC1, 0x9C,
    0x70, 0x0F, 0x88, 0xB0, 0xCA, 0x47, 0x02, 0x2A, 0x10, 0x92, 0x07, 0xE0, 0xEC, 0xC5, 0xB3, 0xD6,
    0xAE, 0xBA, 0xEA, 0xAA, 0x35, 0x6B, 0xD6, 0x58, 0x7A, 0x79, 0x20, 0x1E, 0x58, 0x31, 0x91, 0x80,
    0x0A, 0x84, 0xA0, 0x25, 0x73, 0xE4, 0x59, 0x8A, 0xE7, 0x57, 0x4D, 0x9F, 0xFE, 0xFC, 0xB6, 0x02,
    0x6E, 0xE6, 0x40, 0x07, 0x74, 0x40, 0x84, 0xA0, 0x05, 0x39, 0x28, 0xCA, 0xB0, 0x90, 0xCC, 0xC4,
    0x73, 0x67, 0x7E, 0xEC, 0xB1, 0xC7, 0xF6, 0xDB, 0x6F, 0x3F, 0x40, 0x33, 0xC4, 0x57, 0x3B, 0xD4,
    0x00, 0xF4, 0xA2, 0x05, 0x39, 0x28, 0x42, 0x54, 0x56, 0xF0, 0xB3, 0x11, 0xCF, 0x9B, 0xA9, 0x87,
    0xE3, 0xED, 0xB7, 0xDF, 0x1E, 0xC4, 0xAC, 0x90, 0xFD, 0xF7, 0xE2, 0x20, 0x07, 0x45, 0x88, 0x42,
    0x57, 0x26, 0xD5, 0x65, 0x20, 0x9E, 0xA7, 0xA9, 0x5B, 0x6E, 0xB9, 0xC5, 0xC3, 0xB1, 0xEB, 0x7B,
    0x26, 0x98, 0xFE, 0xC3, 0x41, 0x50, 0x84, 0x28, 0x74, 0x21, 0xAD, 0xFF, 0x65, 0xF6, 0x57, 0x3C,
    0xAF, 0xA2, 0xF3, 0xE6, 0xCD, 0xF3, 0x7D, 0x0F, 0xAC, 0xFE, 0xA3, 0xD9, 0x18, 0x22, 0x20, 0x0A,
    0x5D, 0x48, 0x43, 0x5D, 0x3F, 0xEB, 0xED, 0x97, 0x78, 0x96, 0xCF, 0x94, 0x29, 0x53, 0x40, 0x01,
    0xA8, 0x9F, 0x38, 0x36, 0xAA, 0xE9, 0xE8, 0x42, 0x1A, 0xEA, 0x10, 0xD8, 0x9F, 0xC2, 0x1B, 0x17,
    0xCF, 0x85, 0xDB, 0xF2, 0x01, 0x02, 0x94, 0xFE, 0x20, 0xD8, 0x38, 0xE7, 0x22, 0x0D, 0x75, 0x08,
    0x44, 0x63, 0xC3, 0x0C, 0x34, 0x28, 0x9E, 0x47, 0x26, 0x0B, 0x47, 0x7A, 0x20, 0x1A, 0xCE, 0xBD,
    0x91, 0x4F, 0x44, 0x1D, 0x02, 0xD1, 0x88, 0xCC, 0xC6, 0xA8, 0x68, 0x44, 0x3C, 0x2F, 0x2B, 0xED,
    0xED, 0xED, 0x6E, 0xBC, 0xD2, 0x37, 0x96, 0xB5, 0x39, 0x2B, 0x61, 0x00, 0x81, 0x68, 0x44, 0x26,
    0x4A, 0x13, 0x4F, 0x9F, 0x8E, 0x8D, 0x88, 0xE7, 0x87, 0xE3, 0x21, 0x43, 0x86, 0x48, 0xDC, 0xA7,
    0x4C, 0xCD, 0xC1, 0x35, 0x19, 0x40, 0x23, 0x32, 0x51, 0x5A, 0xF3, 0x6C, 0xCF, 0xCE, 0x3E, 0x8B,
    0xE7, 0x33, 0x8F, 0x97, 0x4D, 0xAF, 0x2C, 0x3D, 0xC7, 0x1D, 0xB0, 0x67, 0x4B, 0x00, 0x8E, 0x4C,
    0x94, 0x22, 0xB6, 0xAF, 0xB9, 0xFB, 0x26, 0x9E, 0x0F, 0xAC, 0x3E, 0xF3, 0x48, 0xD6, 0xD7, 0x34,
    0xCD, 0xF1, 0x3D, 0x33, 0x80, 0x52, 0xC4, 0xA2, 0xB7, 0xE7, 0x61, 0xA9, 0xB3, 0x7D, 0x10, 0xCF,
    0x73, 0xAD, 0x0F, 0xAC, 0xD2, 0xA4, 0x42, 0x34, 0xBB, 0x99, 0x30, 0x80, 0x58, 0xF4, 0x22, 0xB9,
    0xFE, 0x68, 0xF5, 0x8A, 0xE7, 0x89, 0x68, 0xFA, 0xF4, 0xE9, 0x2E, 0xD0, 0xF5, 0x87, 0x6E, 0x8E,
    0xEC, 0x2B, 0x03, 0xE8, 0x45, 0x32, 0xAA, 0xEB, 0x9C, 0x58, 0xAF, 0x78, 0xB3, 0x67, 0xCF, 0xDE,
    0x6B, 0xAF, 0xBD, 0x44, 0xAF, 0x33, 0x6E, 0x73, 0x58, 0x03, 0x0C, 0xA0, 0x17, 0xC9, 0xA8, 0xAE,
    0x73, 0x6E, 0x5D, 0xE2, 0xF9, 0x90, 0x73, 0xE8, 0xA1, 0x87, 0xFA, 0x69, 0xB1, 0xCE, 0xA0, 0xCD,
    0x61, 0x0D, 0x33, 0x80, 0x64, 0x54, 0x23, 0xBC, 0x9E, 0x08, 0xBD, 0x8B, 0x67, 0x17, 0x5F, 0x7E,
    0xF9, 0xE5, 0xF5, 0xC4, 0x6A, 0x8E, 0xC9, 0x8A, 0x01, 0x84, 0xA3, 0xBD, 0xD7, 0x68, 0xBD, 0x8B,
    0x37, 0x73, 0xE6, 0xCC, 0xA1, 0x43, 0x87, 0xDA, 0xD1, 0xBD, 0xC6, 0x6A, 0x0E, 0xC8, 0x84, 0x01,
    0x54, 0x23, 0x1C, 0xED, 0xBD, 0x46, 0xEB, 0x45, 0x3C, 0x5F, 0xDE, 0xC6, 0x8C, 0x19, 0x63, 0x2F,
    0xF7, 0x1A, 0xA8, 0x39, 0x20, 0x43, 0x06, 0x10, 0x8E, 0x76, 0xE4, 0xF7, 0x1C, 0xB3, 0x27, 0xF1,
    0x06, 0x0F, 0x1E, 0x6C, 0xFF, 0xF6, 0x3C, 0xBF, 0x3A, 0x67, 0x7D, 0x27, 0xDC, 0x6C, 0xB3, 0xCD,
    0x1C, 0x13, 0x48, 0x9E, 0xBC, 0x43, 0x4B, 0x3C, 0x4E, 0xC5, 0x03, 0x12, 0x67, 0x91, 0xC7, 0xBE,
    0xE6, 0x42, 0x3E, 0x09, 0x7A, 0x98, 0xD5, 0x93, 0x78, 0x17, 0x5F, 0x7C, 0xB1, 0x37, 0x7F, 0xBB,
    0xB8, 0x87, 0xF9, 0x55, 0x38, 0x45, 0x92, 0xAD, 0xB6, 0xDA, 0xAA, 0xA3, 0xA3, 0xE3, 0x83, 0x0F,
    0x3E, 0xF0, 0x9D, 0xA2, 0xAD, 0xAD, 0xED, 0xBA, 0xEB, 0xAE, 0x9B, 0x18, 0xFD, 0xE9, 0x72, 0x3A,
    0x65, 0x80, 0x61, 0x06, 0x9B, 0x52, 0x05, 0xE4, 0x3D, 0x60, 0x40, 0x3B, 0xF2, 0x49, 0xD0, 0xC3,
    0x98, 0x6E, 0xC5, 0x1B, 0x3E, 0x7C, 0xF8, 0xB9, 0xE7, 0x9E, 0xFB, 0xCB, 0x2F, 0xBF, 0xF4, 0x30,
    0xB9, 0xDC, 0x53, 0x76, 0x92, 0x66, 0x7B, 0xBD, 0xFA, 0xEA, 0xAB, 0x16, 0x29, 0xB1, 0x6E, 0xBC,
    0xF1, 0xC6, 0xF9, 0xF3, 0xE7, 0xBF, 0xFC, 0xF2, 0xCB, 0x9F, 0x7D, 0xF6, 0xD9, 0xEA, 0xE8, 0x4F,
    0x97, 0xD3, 0x29, 0x03, 0x0C, 0x33, 0xD8, 0x14, 0x13, 0x4D, 0xD7, 0xCA, 0xAD, 0xA2, 0x87, 0xEC,
    0xC8, 0x27, 0x01, 0x21, 0xBA, 0x1B, 0xD3, 0xAD, 0x78, 0x97, 0x5E, 0x7A, 0xE9, 0xF6, 0xDB, 0x6F,
    0x4F, 0xFF, 0xEE, 0x66, 0x96, 0xEB, 0xB7, 0x75, 0x7E, 0xFF, 0xFD, 0x77, 0x9B, 0x89, 0x18, 0x53,
    0xA7, 0x4E, 0x25, 0x0F, 0x3C, 0x9B, 0x6F, 0xBE, 0xB9, 0x5D, 0xE5, 0x48, 0x92, 0x54, 0xE3, 0x4C,
    0x4E, 0x19, 0x66, 0xB0, 0x29, 0x26, 0x9A, 0x2E, 0x88, 0x50, 0x9C, 0x15, 0x6C, 0xC8, 0x27, 0x01,
    0x21, 0xBA, 0xC3, 0x56, 0x5B, 0x3C, 0x6A, 0x9F, 0x7C, 0xF2, 0xC9, 0x26, 0x77, 0x37, 0xAD, 0x44,
    0x3F, 0x55, 0x64, 0x5F, 0xBC, 0x78, 0xB1, 0x55, 0x69, 0x33, 0xD9, 0x60, 0x3B, 0xED, 0xB4, 0x53,
    0xE2, 0xE4, 0xAF, 0xA7, 0x19, 0x6C, 0x8A, 0x89, 0xA6, 0x0B, 0x22, 0x94, 0x59, 0x9C, 0x8E, 0x55,
    0x6B, 0x24, 0x20, 0x04, 0x39, 0x6A, 0x02, 0xAB, 0x2D, 0x1E, 0xB5, 0xAD, 0x53, 0x33, 0x6B, 0xCE,
    0x29, 0xD1, 0x69, 0x97, 0x20, 0xDD, 0x63, 0xF4, 0xAD, 0xB7, 0xDE, 0x0A, 0x1E, 0x90, 0x35, 0x49,
    0x77, 0x2A, 0xD5, 0xBA, 0x62, 0x36, 0xD1, 0x74, 0xC3, 0x84, 0x12, 0x50, 0x58, 0xC1, 0xBB, 0x0E,
    0x2B, 0xD7, 0x03, 0x1E, 0x90, 0xE4, 0xA8, 0x09, 0xA3, 0x86, 0x78, 0x07, 0x1D, 0x74, 0xD0, 0x31,
    0xC7, 0x1C, 0xE3, 0x69, 0xB5, 0xE6, 0x84, 0x12, 0x9D, 0xC8, 0x5D, 0xB9, 0x72, 0xE5, 0x84, 0x09,
    0x13, 0x96, 0x2D, 0x5B, 0xE6, 0x7A, 0x82, 0xFD, 0x14, 0x98, 0x3F, 0xFF, 0xFC, 0xF3, 0xA7, 0x9F,
    0x7E, 0x72, 0xF4, 0x0B, 0xA7, 0xBD, 0x15, 0x9A, 0x2E, 0x67, 0x72, 0x2A, 0x35, 0x45, 0x10, 0xA1,
    0x04, 0x14, 0x56, 0x70, 0x29, 0x52, 0x03, 0x4A, 0xEF, 0x12, 0x82, 0x1C, 0x44, 0xE9, 0x8A, 0xA4,
    0x86, 0x78, 0x67, 0x9C, 0x71, 0x86, 0x7A, 0xBA, 0x0E, 0x2D, 0xD7, 0x63, 0x01, 0x7A, 0x56, 0xF4,
    0xDD, 0xDD, 0x62, 0x74, 0x03, 0x8B, 0xC1, 0xF0, 0xA8, 0xF0, 0xBB, 0xEF, 0xBE, 0x1B, 0x36, 0x6C,
    0xD8, 0xB5, 0xD7, 0x5E, 0x7B, 0xFB, 0xED, 0xB7, 0xDB, 0x4C, 0x37, 0xDF, 0x7C, 0xB3, 0x8F, 0x84,
    0x1A, 0x43, 0x97, 0xD3, 0x29, 0x03, 0x0C, 0x33, 0xD8, 0x94, 0x38, 0x82, 0x80, 0x3C, 0x82, 0x4B,
    0x21, 0x51, 0x7C, 0xAA, 0x0A, 0x36, 0x39, 0x88, 0xD2, 0x15, 0x49, 0x0D, 0xF1, 0x8E, 0x3F, 0xFE,
    0x78, 0x95, 0x74, 0x1D, 0x5A, 0xA2, 0xC7, 0x86, 0x78, 0xE7, 0x9D, 0x77, 0xA6, 0x4D, 0x9B, 0x86,
    0x65, 0x7B, 0x25, 0x46, 0x42, 0x09, 0x1B, 0xEB, 0xC4, 0x13, 0x4F, 0x7C, 0xFA, 0xE9, 0xA7, 0xE7,
    0xCE, 0x9D, 0x3B, 0x76, 0xEC, 0xD8, 0x7D, 0xF7, 0xDD, 0xD7, 0x6F, 0xD3, 0x9C, 0x66, 0x69, 0x0C,
    0x5D, 0x4E, 0xA7, 0x0C, 0x30, 0xCC, 0x60, 0x4E, 0x13, 0xE3, 0x38, 0xC2, 0x0A, 0x2E, 0x85, 0x44,
    0x66, 0xC5, 0xA7, 0x4A, 0xB7, 0xC9, 0x41, 0x94, 0xAE, 0x30, 0xD2, 0xE2, 0x79, 0xAB, 0xDF, 0x6D,
    0xB7, 0xDD, 0x8C, 0xEE, 0x3A, 0xB4, 0x2C, 0x0F, 0x2A, 0xBF, 0xFD, 0xF6, 0x5B, 0xB4, 0x22, 0x17,
    0xC5, 0x31, 0x0C, 0xDB, 0xC8, 0x25, 0xC5, 0xC6, 0xBA, 0xF0, 0xC2, 0x0B, 0x13, 0x3D, 0xBC, 0x00,
    0x00, 0x9F, 0xB4, 0x64, 0x64, 0x62, 0x3B, 0x3A, 0x45, 0x30, 0xC3, 0x0C, 0x36, 0xC5, 0x44, 0xD3,
    0x93, 0x31, 0xC9, 0x51, 0x70, 0x29, 0x24, 0x92, 0x4E, 0xD2, 0xC4, 0x59, 0x85, 0x23, 0xF0, 0x44,
    0x21, 0x4D, 0x0A, 0xCC, 0x7A, 0xF1, 0x92, 0x13, 0x17, 0x5C, 0x70, 0x81, 0xD7, 0x8B, 0xC4, 0xAE,
    0xC2, 0x11, 0xA1, 0xEE, 0x55, 0xAE, 0x78, 0x68, 0x65, 0x07, 0x48, 0xEA, 0x61, 0xCF, 0x99, 0x33,
    0x67, 0xF2, 0xE4, 0xC9, 0x36, 0x16, 0x61, 0x12, 0x0F, 0x67, 0xCF, 0xCD, 0x30, 0x83, 0x4D, 0x31,
    0xD1, 0x74, 0x83, 0x79, 0x1C, 0x93, 0x26, 0x85, 0x44, 0xD2, 0x49, 0xCA, 0x4E, 0x9C, 0x55, 0x38,
    0x12, 0x85, 0x34, 0x29, 0x24, 0x1B, 0x88, 0xE7, 0x67, 0x5C, 0x0A, 0xC7, 0xC5, 0xA4, 0x46, 0x17,
    0xDF, 0x45, 0xE5, 0xA2, 0x45, 0x8B, 0xBE, 0xFF, 0xFE, 0xFB, 0x98, 0xCA, 0x04, 0xE1, 0x8C, 0x19,
    0x33, 0x46, 0x8F, 0x1E, 0x6D, 0x33, 0x25, 0xDD, 0x3E, 0x61, 0x33, 0xC5, 0x44, 0xD3, 0x05, 0x31,
    0x51, 0xD7, 0x31, 0x69, 0x12, 0x49, 0x27, 0xA9, 0xD4, 0x89, 0xA7, 0x0A, 0x47, 0x08, 0x49, 0x43,
    0xA0, 0x18, 0xCC, 0x06, 0xE2, 0xB5, 0xB6, 0xB6, 0xF6, 0xFC, 0x31, 0x2D, 0x9E, 0x59, 0x80, 0xED,
    0xDA, 0xE5, 0x0E, 0xF4, 0xC0, 0x03, 0x0F, 0xC4, 0x0F, 0x11, 0xCA, 0x70, 0xE9, 0x9B, 0x37, 0x6F,
    0x9E, 0xAF, 0x47, 0xF6, 0x50, 0x7F, 0x60, 0x98, 0x2E, 0x88, 0x50, 0x02, 0x0A, 0x1B, 0x42, 0x49,
    0x27, 0xA9, 0xD4, 0x00, 0x04, 0x67, 0xE9, 0x06, 0x69, 0x08, 0x14, 0xC3, 0xD8, 0x40, 0xBC, 0xC3,
    0x0F, 0x3F, 0xDC, 0x23, 0x75, 0x7C, 0xBA, 0x5C, 0x1B, 0xB9, 0x3E, 0x82, 0x58, 0x71, 0x31, 0x0C,
    0x08, 0x5D, 0xD6, 0x5C, 0xF7, 0x9C, 0x8D, 0xFD, 0x8D, 0xD9, 0x82, 0x08, 0x25, 0xA0, 0xB0, 0x71,
    0x04, 0x49, 0xA5, 0x76, 0x36, 0x76, 0x96, 0x6B, 0x43, 0x48, 0xA0, 0x18, 0xC3, 0x7A, 0xF1, 0x8E,
    0x3C, 0xF2, 0x48, 0xBF, 0xC1, 0xC7, 0x0B, 0x30, 0x1E, 0x57, 0xBC, 0xED, 0xF2, 0xF5, 0xF6, 0xDB,
    0x6F, 0xBF, 0xFB, 0xEE, 0xBB, 0x8C, 0x90, 0xDD, 0xAD, 0xE8, 0x8A, 0x2B, 0xAE, 0x18, 0x31, 0x62,
    0x44, 0x86, 0xB4, 0x0A, 0x25, 0xA0, 0xB0, 0x82, 0x87, 0x44, 0x92, 0x4A, 0x0D, 0x00, 0x23, 0x38,
    0xCB, 0x35, 0x48, 0x43, 0x20, 0x32, 0x05, 0x18, 0xEB, 0xC5, 0x3B, 0xEB, 0xAC, 0xB3, 0x94, 0x11,
    0x4E, 0x94, 0x6E, 0xB8, 0xE5, 0x2C, 0x5C, 0xB8, 0x70, 0xEB, 0xAD, 0xB7, 0x0E, 0x48, 0x2C, 0xBD,
    0xC3, 0x0E, 0x3B, 0x0C, 0x7A, 0xB7, 0xAB, 0xE0, 0xCC, 0xC4, 0x10, 0x50, 0x58, 0xC1, 0xA5, 0x08,
    0x01, 0xA5, 0x06, 0x00, 0x8C, 0xE0, 0x29, 0xDD, 0x20, 0x10, 0x99, 0x02, 0x8C, 0xF5, 0xE2, 0x8D,
    0x1A, 0x35, 0x2A, 0x86, 0x1E, 0x46, 0x94, 0x62, 0x58, 0xEF, 0x3E, 0x1F, 0x2F, 0x5D, 0xBA, 0x34,
    0xE6, 0xCE, 0xD2, 0xF3, 0xAE, 0x9A, 0xD3, 0x7D, 0x48, 0x58, 0xC1, 0xA5, 0x08, 0xF5, 0x4A, 0x0D,
    0x00, 0x18, 0xC0, 0x04, 0x67, 0xB9, 0x06, 0x81, 0xC8, 0x14, 0x30, 0xAC, 0x13, 0x6F, 0xDC, 0xB8,
    0x71, 0x5E, 0xE3, 0x63, 0xE8, 0x61, 0x44, 0x29, 0x06, 0xE2, 0xFC, 0x6A, 0xE3, 0x6E, 0x14, 0xB2,
    0xC3, 0xED, 0xFB, 0xAC, 0xEB, 0x9B, 0xD5, 0x17, 0x9C, 0x19, 0x1A, 0xC2, 0x0A, 0x2E, 0x85, 0x44,
    0x21, 0x2C, 0x00, 0x60, 0x00, 0x13, 0x3C, 0xE5, 0x1A, 0x04, 0x22, 0x13, 0xB1, 0x12, 0x18, 0xEB,
    0xC4, 0x3B, 0xE0, 0x80, 0x03, 0x3C, 0xCC, 0x24, 0xAE, 0x2A, 0x1C, 0x57, 0xAD, 0x5A, 0xF5, 0xD1,
    0x47, 0x1F, 0xC5, 0xAC, 0xF1, 0xD8, 0x19, 0x7F, 0xFF, 0xFD, 0x77, 0x7E, 0xF0, 0x04, 0x97, 0x42,
    0xA2, 0x90, 0x02, 0x00, 0x30, 0x62, 0x4F, 0x38, 0x55, 0x96, 0x41, 0x26, 0x62, 0x25, 0xD9, 0xD7,
    0x89, 0xE7, 0x8D, 0x07, 0xF4, 0xC4, 0x95, 0xFD, 0xB1, 0x8F, 0x11, 0x5D, 0xA6, 0x3C, 0x3B, 0xFC,
    0xF8, 0xE3, 0x8F, 0x61, 0x9E, 0x15, 0xB7, 0xF7, 0xDE, 0x7B, 0xBB, 0x5D, 0xDB, 0x1F, 0xC1, 0x99,
    0xB9, 0x21, 0xB8, 0x14, 0x7B, 0xEF, 0xBD, 0xB7, 0x74, 0x21, 0x38, 0x18, 0xC0, 0x80, 0x14, 0x3C,
    0xE5, 0x1A, 0x64, 0x22, 0x56, 0x82, 0x61, 0x9D, 0x78, 0x23, 0x47, 0x8E, 0x04, 0x3D, 0x71, 0x55,
    0xE1, 0xE8, 0x35, 0xF9, 0xCB, 0x2F, 0xBF, 0x0C, 0x94, 0x41, 0x0C, 0xE1, 0x36, 0xDB, 0x6C, 0x93,
    0x37, 0x36, 0x29, 0x24, 0x92, 0x2E, 0x49, 0x04, 0x00, 0x18, 0xC0, 0x24, 0xDD, 0x2A, 0x1C, 0xC9,
    0x04, 0x61, 0x82, 0xA4, 0x53, 0x3C, 0x17, 0x7A, 0x9B, 0x31, 0xE9, 0x57, 0xE1, 0x88, 0x32, 0x8B,
    0x3D, 0x46, 0x62, 0x2B, 0x78, 0xF1, 0xF2, 0x4C, 0x11, 0x3B, 0xF3, 0xB0, 0xA5, 0x90, 0x48, 0xBA,
    0x38, 0x38, 0x30, 0x20, 0xC5, 0x9E, 0x72, 0x6D, 0x62, 0x91, 0x0C, 0x86, 0x4E, 0xF1, 0x4E, 0x39,
    0xE5, 0x14, 0x7A, 0xEA, 0x54, 0xA7, 0xF9, 0x64, 0xBC, 0xC5, 0x16, 0x5B, 0xC4, 0x78, 0xFC, 0x38,
    0x17, 0x77, 0xF3, 0xB3, 0x53, 0x89, 0xC0, 0x00, 0x26, 0xBF, 0x74, 0x0D, 0x44, 0x26, 0x16, 0xC9,
    0x4C, 0xEC, 0x14, 0xEF, 0xC0, 0x03, 0x0F, 0x0C, 0x17, 0x0A, 0xAE, 0xD2, 0xDB, 0xA6, 0x9B, 0x6E,
    0xDA, 0xD1, 0xD1, 0x91, 0x82, 0xE1, 0xAD, 0x2B, 0xE5, 0xC9, 0xA9, 0xDB, 0x35, 0x11, 0x30, 0x20,
    0xE5, 0x94, 0xAE, 0x81, 0xB0, 0xC4, 0x22, 0x99, 0x89, 0x9D, 0xE2, 0x59, 0x6B, 0xA9, 0x0B, 0x85,
    0x13, 0x55, 0x6B, 0xEE, 0x46, 0x05, 0x80, 0x94, 0x42, 0xA2, 0xAA, 0xD5, 0x9E, 0xC2, 0x03, 0x24,
    0xC9, 0x38, 0x5B, 0xDC, 0xFD, 0x5C, 0x43, 0x59, 0xCD, 0x36, 0x80, 0x18, 0x20, 0x19, 0xE1, 0x5A,
    0x86, 0x0D, 0x1B, 0x66, 0xAD, 0x11, 0xB3, 0x52, 0xD0, 0x7D, 0xD7, 0x4F, 0xE1, 0xF9, 0xF5, 0xD7,
    0x5F, 0x0B, 0x78, 0x6A, 0x90, 0x42, 0xA2, 0x54, 0xEA, 0xAE, 0x60, 0x52, 0x03, 0x0A, 0xEE, 0x12,
    0x8B, 0x64, 0x84, 0x6B, 0xD9, 0x6E, 0xBB, 0xED, 0xB6, 0xDC, 0x72, 0xCB, 0x82, 0xD3, 0xF7, 0x9C,
    0xCE, 0x35, 0x7D, 0xE7, 0x9D, 0x77, 0xFE, 0xE3, 0x8F, 0x3F, 0xE2, 0x61, 0x5F, 0x7D, 0xF5, 0x55,
    0xDC, 0xCD, 0xCF, 0x4E, 0x25, 0x02, 0x03, 0x18, 0x90, 0xF2, 0xCB, 0xD8, 0x40, 0x64, 0x92, 0x11,
    0xAE, 0xC5, 0x17, 0x20, 0xDF, 0x11, 0x1A, 0x98, 0x9F, 0xDF, 0x14, 0x2B, 0xCB, 0xF3, 0x7A, 0x2A,
    0xFE, 0xB7, 0xDF, 0x7E, 0xCB, 0x9F, 0x72, 0x6E, 0xB2, 0x49, 0xC6, 0x0E, 0x29, 0x24, 0x4A, 0x05,
    0x05, 0x86, 0x3F, 0xE5, 0x2C, 0xB7, 0x4B, 0x32, 0xC2, 0x75, 0x8A, 0x57, 0x2E, 0x8E, 0x9A, 0xD9,
    0x87, 0x0E, 0x1D, 0xEA, 0x07, 0xD2, 0x70, 0x0A, 0xD6, 0x4F, 0x3F, 0xFD, 0xF4, 0xF7, 0xDF, 0x7F,
    0x0F, 0x9E, 0x9C, 0x0C, 0x29, 0x24, 0x92, 0x2E, 0xC4, 0x07, 0x03, 0x98, 0xD0, 0xAD, 0x8E, 0xD1,
    0x29, 0x9E, 0xE7, 0x96, 0xAA, 0x5D, 0x13, 0x2C, 0x73, 0xD7, 0x74, 0xC0, 0x18, 0x09, 0x59, 0x6E,
    0x45, 0x1F, 0x7E, 0xF8, 0x61, 0xDE, 0x2F, 0xCB, 0xB2, 0x48, 0x21, 0x11, 0x23, 0xC9, 0x0B, 0x00,
    0x18, 0xC0, 0x30, 0x12, 0x4F, 0x45, 0x8E, 0x24, 0x03, 0xAC, 0xC5, 0x57, 0xEA, 0x8A, 0x00, 0x8A,
    0x61, 0x40, 0xE5, 0x86, 0x0C, 0x62, 0x70, 0x7A, 0x59, 0x6E, 0x6F, 0x6F, 0x8F, 0xF7, 0x44, 0x38,
    0x95, 0x95, 0x21, 0xB8, 0x14, 0x12, 0x85, 0x80, 0x00, 0x80, 0x01, 0x4C, 0xF0, 0x54, 0xC7, 0x80,
    0xAA, 0xA5, 0x82, 0xCB, 0x2A, 0x21, 0xC8, 0x4F, 0xFE, 0xF1, 0xE7, 0x7C, 0x8F, 0x7C, 0x2F, 0xBC,
    0xF0, 0x82, 0xCF, 0x8C, 0x61, 0x5B, 0x24, 0xC3, 0xB2, 0x3A, 0x0A, 0x2B, 0xB8, 0x14, 0x12, 0x85,
    0x98, 0x00, 0x80, 0x11, 0xBA, 0xD5, 0x31, 0x5C, 0x09, 0x08, 0xD7, 0xE2, 0x8D, 0xA1, 0x3A, 0x98,
    0x02, 0x12, 0x5F, 0x80, 0x0E, 0x3E, 0xF8, 0xE0, 0x6D, 0xB7, 0xDD, 0x36, 0x78, 0x18, 0x7E, 0x69,
    0x5B, 0xB4, 0x68, 0x11, 0x96, 0xD9, 0x99, 0x37, 0x61, 0x05, 0x97, 0x22, 0x8E, 0x0C, 0x00, 0x18,
    0xC0, 0xC4, 0xCE, 0x8A, 0xD8, 0x84, 0x6B, 0x01, 0x9A, 0x8C, 0x15, 0x01, 0x14, 0xC3, 0x70, 0xC9,
    0xF2, 0xEB, 0x9A, 0x9B, 0x50, 0x70, 0xDA, 0x13, 0xCF, 0x3C, 0xF3, 0x8C, 0xCF, 0xFC, 0x3E, 0x1F,
    0x07, 0x67, 0x26, 0x86, 0x80, 0xC2, 0x0A, 0x2E, 0x45, 0x08, 0x28, 0x35, 0x00, 0x60, 0x04, 0x4F,
    0x75, 0x0C, 0x92, 0x11, 0xAE, 0xC5, 0x1B, 0x43, 0x75, 0x30, 0xC5, 0x48, 0xE0, 0x3B, 0xEE, 0xB8,
    0xE3, 0x76, 0xDF, 0x7D, 0x77, 0x46, 0xF0, 0xBB, 0x2D, 0x4D, 0x9B, 0x36, 0xCD, 0x7B, 0x34, 0xE8,
    0xC1, 0xD9, 0x4F, 0x43, 0x28, 0x01, 0x85, 0x15, 0x3C, 0x84, 0x92, 0x54, 0x6A, 0x00, 0x18, 0xC1,
    0x59, 0x29, 0x83, 0x70, 0x2D, 0x16, 0x5D, 0xA5, 0x30, 0x05, 0x30, 0x58, 0xF3, 0x34, 0xDC, 0xDA,
    0xDA, 0xBA, 0x7A, 0xF5, 0xEA, 0xE0, 0x44, 0xB4, 0x3B, 0xD3, 0xBC, 0xB5, 0xFF, 0x30, 0x72, 0x70,
    0xF6, 0xD3, 0x10, 0x53, 0x40, 0x61, 0x19, 0x21, 0x94, 0xA4, 0x52, 0x03, 0x00, 0x46, 0x70, 0x56,
    0xCA, 0x20, 0x5C, 0xE7, 0x87, 0xE9, 0x4A, 0x61, 0x8A, 0xC1, 0xB8, 0xD9, 0x9C, 0x76, 0xDA, 0x69,
    0x9E, 0xF7, 0xE2, 0x5B, 0x91, 0x2B, 0xDB, 0xB3, 0xCF, 0x3E, 0x7B, 0xC3, 0x0D, 0x37, 0x18, 0x19,
    0xD3, 0xAD, 0xDB, 0xD7, 0x96, 0x4C, 0x17, 0x4A, 0x40, 0x61, 0xC3, 0x74, 0xE9, 0x86, 0x0D, 0x1B,
    0x26, 0x35, 0x00, 0xC1, 0x59, 0x41, 0xA3, 0xD2, 0xE2, 0xE1, 0xCB, 0xC2, 0xBF, 0xE2, 0x8A, 0x2B,
    0x18, 0x71, 0xF3, 0x94, 0xFC, 0xFE, 0xFB, 0xEF, 0xCF, 0x9C, 0x39, 0xD3, 0x59, 0x0B, 0x30, 0x3E,
    0x55, 0xBF, 0x6D, 0xA2, 0xE9, 0x82, 0x08, 0x25, 0x60, 0x6A, 0xA2, 0xA4, 0xCE, 0xA6, 0x9C, 0x55,
    0xEB, 0x0E, 0x00, 0xF1, 0x46, 0x8C, 0x18, 0x31, 0x69, 0xD2, 0xA4, 0xD4, 0x2F, 0xA2, 0x36, 0x0A,
    0xD2, 0x4F, 0x3D, 0xF5, 0xD4, 0x0F, 0x3E, 0xF8, 0xC0, 0x06, 0xA2, 0x44, 0xFD, 0xCC, 0x1A, 0x6C,
    0x8A, 0x89, 0xA6, 0x0B, 0x22, 0x54, 0x3C, 0x57, 0x22, 0xE9, 0x24, 0x1D, 0x00, 0xE2, 0x55, 0xFC,
    0xCA, 0x80, 0xD6, 0xDF, 0x7E, 0xFB, 0xED, 0x88, 0x23, 0x8E, 0x38, 0xF3, 0xCC, 0x33, 0x3D, 0xFE,
    0xE9, 0x86, 0x86, 0x74, 0xBF, 0x91, 0x7A, 0xD0, 0x98, 0x3B, 0x77, 0xAE, 0x67, 0x45, 0xDD, 0x44,
    0x95, 0x30, 0x20, 0x65, 0x10, 0xCC, 0x00, 0xC3, 0x0C, 0x36, 0xC5, 0x44, 0xD3, 0x75, 0xE3, 0x61,
    0x52, 0x48, 0x24, 0x9D, 0xA4, 0xB1, 0xBF, 0x82, 0x36, 0xE1, 0x5A, 0x7C, 0xCD, 0xAB, 0x20, 0xB2,
    0x14, 0x24, 0x40, 0x2F, 0xBC, 0xF0, 0xC2, 0xF3, 0xCE, 0x3B, 0xCF, 0xB6, 0x88, 0x4F, 0xD1, 0x03,
    0xFB, 0x2F, 0xBF, 0xFC, 0xB2, 0x3D, 0x74, 0xF9, 0xE5, 0x97, 0x2F, 0x5E, 0xBC, 0xF8, 0xEB, 0xAF,
    0xBF, 0x36, 0x38, 0x11, 0xC9, 0xA9, 0xA4, 0xE9, 0x72, 0x3A, 0x65, 0x80, 0x61, 0x06, 0x9B, 0xE2,
    0x94, 0xE9, 0x71, 0x34, 0xC1, 0xA5, 0x90, 0xC8, 0xE0, 0xD8, 0x5F, 0x4D, 0x9B, 0x70, 0x2D, 0x2E,
    0x0E, 0xA9, 0x1A, 0xAA, 0x89, 0x15, 0xA1, 0xE3, 0xC7, 0x8F, 0x9F, 0x30, 0x61, 0x82, 0xCD, 0x01,
    0x73, 0x0C, 0xD2, 0x23, 0xFE, 0x1E, 0x7B, 0xEC, 0xF1, 0xC9, 0x27, 0x9F, 0xDC, 0x7A, 0xEB, 0xAD,
    0xF6, 0x93, 0x07, 0x10, 0xAD, 0xAD, 0xAD, 0xED, 0xA1, 0xB5, 0x7F, 0xB3, 0x66, 0xCD, 0xD2, 0xD5,
    0x9C, 0x32, 0xC0, 0x30, 0x83, 0x4D, 0x89, 0x23, 0x08, 0x28, 0xAC, 0xE0, 0x52, 0x48, 0x14, 0x9F,
    0xAA, 0xA6, 0x4D, 0x32, 0x98, 0x5B, 0x7C, 0x01, 0xAA, 0x26, 0xBE, 0xAE, 0xA8, 0xC0, 0xB5, 0x33,
    0x88, 0x01, 0xBA, 0x07, 0xC2, 0xD4, 0x00, 0x7A, 0x78, 0xEE, 0xF0, 0xC6, 0xF6, 0xD9, 0x67, 0x9F,
    0x2D, 0x5F, 0xBE, 0xDC, 0x1B, 0xF7, 0xC2, 0xB5, 0x7F, 0x2F, 0xBE, 0xF8, 0xA2, 0x2E, 0xA7, 0x53,
    0x06, 0x18, 0x96, 0x9A, 0x28, 0x94, 0x80, 0xC2, 0x0A, 0x2E, 0x45, 0xEA, 0x6C, 0x65, 0xBB, 0x84,
    0x6B, 0x51, 0x12, 0xE8, 0x95, 0x85, 0x98, 0x02, 0xE6, 0x56, 0xE4, 0x7B, 0x95, 0xD7, 0xB2, 0x1E,
    0x1E, 0x28, 0x94, 0xA3, 0xB9, 0x2A, 0x86, 0xA6, 0xAB, 0xA5, 0x42, 0x25, 0x5D, 0x6A, 0x09, 0x25,
    0xA0, 0xB0, 0x82, 0x27, 0xCE, 0xEA, 0x1F, 0x95, 0x43, 0xB8, 0x16, 0x97, 0x8B, 0xEA, 0x63, 0x4D,
    0x10, 0x42, 0x4C, 0x0F, 0x7B, 0xE8, 0xB9, 0xE7, 0x9E, 0xFB, 0xE6, 0x9B, 0x6F, 0x74, 0x13, 0x7F,
    0x7F, 0x8E, 0x82, 0x08, 0x25, 0xA0, 0xB0, 0x82, 0xEB, 0xF6, 0x27, 0x5A, 0x91, 0x73, 0x09, 0xD7,
    0xE2, 0x2E, 0xED, 0xA1, 0xAB, 0xC8, 0xAC, 0x8D, 0xE5, 0xF2, 0xD0, 0xE1, 0x16, 0xED, 0x4E, 0x76,
    0xD5, 0x55, 0x57, 0xB9, 0x1C, 0xFA, 0x02, 0xD2, 0x58, 0x9C, 0xAE, 0xB3, 0x84, 0x12, 0x50, 0x58,
    0xC1, 0xA5, 0x90, 0xA8, 0xEB, 0x98, 0x8C, 0x3D, 0xFD, 0x0E, 0x47, 0x32, 0xC2, 0xB5, 0x74, 0x74,
    0xF9, 0x4F, 0x48, 0xF6, 0x3B, 0x72, 0xC6, 0x01, 0xEC, 0x06, 0x84, 0x7A, 0x50, 0x3C, 0xFB, 0xEC,
    0xB3, 0xDD, 0xC9, 0x44, 0xEF, 0x6E, 0x8B, 0xB8, 0x06, 0x6A, 0xAE, 0x7E, 0x56, 0xA5, 0xDA, 0x42,
    0xD3, 0xE5, 0x74, 0x4A, 0x33, 0x3D, 0xD5, 0xC4, 0x17, 0x90, 0x53, 0x70, 0x29, 0x24, 0x92, 0x8E,
    0x93, 0xA7, 0xCA, 0x8D, 0x70, 0x9D, 0xE2, 0xB9, 0x63, 0x57, 0x16, 0x25, 0x1E, 0x51, 0xEF, 0x59,
    0xF1, 0xCE, 0x3B, 0xEF, 0x04, 0x32, 0x61, 0x99, 0x11, 0x37, 0xF8, 0x69, 0xC3, 0x33, 0x68, 0xD0,
    0xA0, 0xFD, 0xF6, 0xDB, 0xEF, 0xC4, 0x13, 0x4F, 0xBC, 0xEC, 0xB2, 0xCB, 0x66, 0xCC, 0x98, 0x31,
    0x67, 0xED, 0x1F, 0x43, 0x97, 0xD3, 0x29, 0x03, 0x0C, 0x33, 0xD8, 0x14, 0x46, 0xAA, 0x25, 0xC1,
    0x25, 0x92, 0x4E, 0x52, 0xA9, 0x53, 0x03, 0xAA, 0xD3, 0x85, 0xBF, 0x53, 0xBC, 0x9F, 0x7F, 0xFE,
    0xD9, 0xB5, 0xA2, 0x3A, 0xB0, 0x62, 0x24, 0xD8, 0x5C, 0xB9, 0xF6, 0xDF, 0xAB, 0x4A, 0xBE, 0x83,
    0xA4, 0x76, 0x83, 0x6D, 0x84, 0x62, 0xED, 0xA8, 0xA3, 0x8E, 0xF2, 0x35, 0xEB, 0x8E, 0x3B, 0xEE,
    0xF0, 0xDC, 0x71, 0xFB, 0xED, 0xB7, 0x4F, 0x9C, 0x38, 0x71, 0xDC, 0xB8, 0x71, 0x5E, 0xB4, 0x47,
    0xAF, 0xFD, 0x63, 0xE8, 0x72, 0x3A, 0x65, 0x80, 0x61, 0x06, 0x9B, 0x62, 0xA2, 0x26, 0x48, 0x9C,
    0x51, 0x0A, 0x49, 0xA5, 0xF3, 0xDA, 0x20, 0x35, 0x3B, 0x3E, 0x5B, 0x1D, 0x9B, 0x64, 0x84, 0x6B,
    0xF1, 0xDE, 0xE3, 0xB9, 0x05, 0xE8, 0xEA, 0x20, 0x4B, 0x90, 0x58, 0xF8, 0xED, 0xED, 0xED, 0xD7,
    0x5C, 0x73, 0x8D, 0x6E, 0x8A, 0x44, 0x8C, 0xDB, 0x3D, 0xB6, 0x91, 0x17, 0xEA, 0xC7, 0x1F, 0x7F,
    0x9C, 0x30, 0x63, 0xC7, 0x8E, 0xDD, 0x75, 0xD7, 0x5D, 0x8D, 0xE4, 0x4F, 0x9A, 0xD7, 0xB5, 0xD0,
    0x12, 0x8F, 0xA3, 0x01, 0x86, 0x19, 0x6C, 0x8A, 0x89, 0xA6, 0x0B, 0xC2, 0x2F, 0xA0, 0x53, 0xA1,
    0x25, 0xE9, 0xA4, 0x06, 0x00, 0x8C, 0xE0, 0xAF, 0x88, 0x41, 0x2C, 0x92, 0x11, 0xAE, 0xC5, 0x3B,
    0x90, 0x37, 0x86, 0x8A, 0xC0, 0x0A, 0x30, 0xD0, 0xE7, 0xDE, 0x33, 0x65, 0xCA, 0x14, 0xAF, 0x65,
    0xB0, 0x06, 0x3F, 0x03, 0xD7, 0x8E, 0x76, 0x8F, 0xE7, 0x0B, 0xEF, 0xD4, 0xD8, 0xD7, 0xA5, 0x53,
    0x4A, 0x00, 0xCE, 0x9A, 0xCD, 0x30, 0x83, 0x9D, 0x32, 0xD1, 0x74, 0x41, 0x84, 0xD2, 0x4D, 0xC2,
    0x32, 0x92, 0x26, 0xA9, 0xD4, 0x00, 0x80, 0x01, 0x4C, 0xE2, 0xAC, 0xCE, 0x91, 0x64, 0x84, 0xEB,
    0xFC, 0x30, 0xED, 0xC6, 0x0E, 0x6B, 0x75, 0x90, 0x21, 0x6B, 0xC1, 0x82, 0x05, 0xEE, 0x3D, 0x3E,
    0x85, 0xC4, 0xA8, 0xF0, 0x8E, 0xE2, 0x63, 0x8E, 0x39, 0xE6, 0x81, 0x07, 0x1E, 0xB0, 0x7B, 0xFC,
    0x1A, 0xA9, 0xCB, 0x19, 0x8F, 0xA9, 0xDF, 0x36, 0xD1, 0x74, 0x41, 0x84, 0x12, 0x50, 0x58, 0x5D,
    0xCE, 0x38, 0x02, 0x00, 0x60, 0x00, 0x03, 0x52, 0xEC, 0x2F, 0xD7, 0x26, 0x16, 0xC9, 0x60, 0xE8,
    0x14, 0x6F, 0xE9, 0xD2, 0xA5, 0x1E, 0x3D, 0x75, 0xAA, 0xD0, 0xD0, 0xB4, 0x64, 0xC9, 0x12, 0xF7,
    0x27, 0x46, 0x8C, 0xC7, 0x2D, 0x5A, 0x9B, 0x3E, 0x7D, 0xBA, 0x67, 0x7A, 0x9B, 0xC6, 0xEE, 0x49,
    0x11, 0x1D, 0x0F, 0xAE, 0xDF, 0x16, 0x44, 0x28, 0x01, 0x85, 0x15, 0x5C, 0x0A, 0x2D, 0x9E, 0x0E,
    0x06, 0x30, 0x20, 0x31, 0x62, 0x7F, 0x89, 0x36, 0xB1, 0x05, 0x5A, 0x7F, 0xB9, 0x00, 0x00, 0x08,
    0xDD, 0x49, 0x44, 0x41, 0x54, 0x48, 0x06, 0x40, 0xA7, 0x78, 0x4F, 0x3E, 0xF9, 0x64, 0x45, 0xAE,
    0xEC, 0x60, 0xBC, 0xF3, 0xCE, 0x3B, 0xB7, 0xDD, 0x76, 0x9B, 0x25, 0x0F, 0x5C, 0x68, 0xF6, 0x84,
    0x7B, 0xD5, 0x83, 0x0F, 0x3E, 0xE8, 0x11, 0x04, 0xD7, 0x18, 0x0F, 0xA7, 0x32, 0x31, 0x04, 0x14,
    0x56, 0x70, 0x29, 0x24, 0x92, 0x2E, 0x0E, 0x0B, 0x0C, 0x48, 0x80, 0x81, 0x17, 0xFB, 0xCB, 0xB2,
    0xC1, 0x20, 0x99, 0xEC, 0x9D, 0xE2, 0xAD, 0x58, 0xB1, 0xC2, 0x35, 0x54, 0xA7, 0xDC, 0xE6, 0x6A,
    0xE0, 0x3E, 0xEC, 0xF3, 0xB1, 0x9B, 0x4D, 0x8C, 0xC4, 0x33, 0xE1, 0xF0, 0xE1, 0xC3, 0x67, 0xCF,
    0x9E, 0x3D, 0x64, 0xC8, 0x10, 0x14, 0xC7, 0xA7, 0xB2, 0xB5, 0x05, 0x97, 0x42, 0x22, 0xE9, 0x24,
    0x8D, 0x83, 0x83, 0x74, 0xE3, 0x8D, 0x37, 0x82, 0x07, 0x64, 0xEC, 0x2F, 0xC5, 0x26, 0x16, 0xC9,
    0xA4, 0xEE, 0x14, 0xCF, 0xFF, 0x5B, 0xBE, 0x7C, 0x39, 0x3D, 0x19, 0x9D, 0xAD, 0xA4, 0xFF, 0xB3,
    0xFC, 0x5D, 0xA0, 0xB0, 0xA3, 0x05, 0x08, 0x36, 0xC1, 0x61, 0x87, 0x1D, 0x86, 0x38, 0x37, 0x27,
    0x03, 0x82, 0x3F, 0x27, 0x43, 0x0A, 0x89, 0xA4, 0x93, 0x54, 0xEA, 0x90, 0x25, 0x81, 0x04, 0x9E,
    0x01, 0xC1, 0x59, 0x8A, 0x41, 0x26, 0x62, 0x25, 0xA9, 0xD7, 0x89, 0xE7, 0x67, 0x65, 0x57, 0xD2,
    0xC4, 0x55, 0xCA, 0xD1, 0x1D, 0xE5, 0x95, 0x57, 0x5E, 0x79, 0xFD, 0xF5, 0xD7, 0xAD, 0xF1, 0x00,
    0xC0, 0xED, 0x67, 0xE8, 0xD0, 0xA1, 0x1E, 0xD9, 0x11, 0x5A, 0x18, 0x6B, 0x12, 0x49, 0x27, 0xA9,
    0xD4, 0x00, 0x04, 0x30, 0x80, 0x81, 0x07, 0x24, 0xA8, 0xC1, 0x59, 0xBC, 0x41, 0x26, 0x62, 0x25,
    0x79, 0xD7, 0x89, 0x57, 0xEE, 0xBF, 0x36, 0x62, 0x5D, 0xBB, 0x14, 0xDC, 0x74, 0xD3, 0x4D, 0x7E,
    0xB2, 0x49, 0x60, 0x39, 0x22, 0x71, 0x87, 0x1D, 0x76, 0xF0, 0x0B, 0x1C, 0x2A, 0xD9, 0x3C, 0x85,
    0x35, 0xE9, 0x24, 0x95, 0x1A, 0x00, 0x76, 0xC8, 0x0B, 0x1E, 0x90, 0xA0, 0x02, 0x1C, 0x9C, 0x05,
    0x1B, 0xB2, 0x13, 0x2B, 0x49, 0xBA, 0x4E, 0x3C, 0x6F, 0xAC, 0xAE, 0xF2, 0x65, 0x61, 0x92, 0xF7,
    0xD1, 0x47, 0x1F, 0xDD, 0x76, 0xC3, 0xFF, 0x7C, 0xF4, 0x0F, 0x3F, 0xFC, 0xE0, 0x55, 0x7A, 0xE7,
    0x9D, 0x77, 0x8E, 0xE9, 0x4B, 0x40, 0x17, 0x70, 0x94, 0x54, 0x6A, 0x00, 0xC0, 0x88, 0xD3, 0x01,
    0x09, 0x2A, 0xC0, 0xB1, 0xB3, 0x30, 0x5B, 0x5E, 0x32, 0x11, 0x2B, 0xC9, 0xB8, 0x4E, 0x3C, 0x9D,
    0x65, 0xCB, 0x96, 0xB9, 0x32, 0x30, 0x0A, 0x6E, 0x00, 0x7D, 0xF9, 0xE5, 0x97, 0x7E, 0x94, 0x89,
    0x2F, 0x47, 0xEE, 0x37, 0xA7, 0x9C, 0x72, 0xCA, 0xE1, 0x87, 0x1F, 0xEE, 0x21, 0xA2, 0x60, 0x3C,
    0x21, 0x9D, 0xD4, 0x00, 0x80, 0x01, 0x4C, 0x70, 0x02, 0x09, 0x2A, 0xC0, 0x60, 0x07, 0x67, 0x61,
    0x06, 0x81, 0xC8, 0x14, 0xD2, 0xAD, 0x17, 0xCF, 0x82, 0x72, 0x33, 0x0C, 0x27, 0x0A, 0x33, 0x00,
    0xF2, 0x15, 0xCA, 0x4A, 0x0F, 0x19, 0xD9, 0x38, 0xF2, 0xF9, 0xE3, 0x97, 0xB2, 0xFF, 0xC7, 0x70,
    0x00, 0x00, 0x03, 0x18, 0x90, 0x62, 0x78, 0x00, 0x83, 0x1D, 0x3C, 0x85, 0x19, 0x04, 0x22, 0x53,
    0x48, 0xB7, 0x5E, 0x3C, 0xB7, 0x62, 0x3F, 0x48, 0x16, 0xBC, 0xA0, 0xA4, 0x73, 0x11, 0x5F, 0xB4,
    0x68, 0x11, 0x82, 0x02, 0x26, 0x3F, 0xB0, 0xF9, 0x2E, 0x5C, 0x85, 0xFF, 0x3E, 0x2A, 0xCD, 0xC0,
    0x00, 0x06, 0xA4, 0x00, 0x0F, 0x54, 0x80, 0xC1, 0x06, 0x3E, 0x38, 0x0B, 0x30, 0xA4, 0x23, 0x10,
    0x99, 0x42, 0xAE, 0xF5, 0xE2, 0x71, 0xBD, 0xF6, 0xDA, 0x6B, 0x05, 0x2F, 0x28, 0x80, 0xDE, 0x7A,
    0xEB, 0xAD, 0xF8, 0xBF, 0x12, 0x07, 0xC6, 0x5F, 0x7F, 0xFD, 0xE5, 0x93, 0x55, 0x7C, 0xB1, 0xE2,
    0x2C, 0xAB, 0x81, 0x01, 0x0C, 0x48, 0x31, 0x00, 0x80, 0xC1, 0x06, 0x3E, 0x76, 0xE6, 0x6D, 0x93,
    0x86, 0x40, 0x71, 0x96, 0x0D, 0xC4, 0x73, 0x35, 0xB0, 0xA0, 0xE2, 0xD3, 0x79, 0xDB, 0xEE, 0x2B,
    0x6F, 0xBE, 0xF9, 0x66, 0xCC, 0x82, 0x1B, 0xF2, 0xD5, 0x57, 0x5F, 0xED, 0x81, 0x38, 0xEF, 0xD4,
    0xF5, 0xC7, 0x07, 0x06, 0x24, 0xC0, 0xC2, 0x14, 0x80, 0xC1, 0x06, 0x3E, 0x78, 0x0A, 0x30, 0x48,
    0x43, 0xA0, 0x38, 0xD1, 0x06, 0xE2, 0x3D, 0xFB, 0xEC, 0xB3, 0x5F, 0x7D, 0xF5, 0x15, 0x64, 0xF1,
    0x88, 0x4C, 0xED, 0x0D, 0x82, 0x49, 0x84, 0x11, 0x3F, 0x9E, 0x59, 0x53, 0xE1, 0x84, 0xC7, 0xF1,
    0x51, 0x55, 0xFA, 0x67, 0x5B, 0x01, 0xF3, 0xB6, 0x07, 0x12, 0x60, 0xEC, 0xA4, 0x01, 0x0C, 0x36,
    0xF0, 0x4A, 0x48, 0x3C, 0x79, 0x1F, 0x25, 0x22, 0x0D, 0x81, 0xE2, 0x44, 0x1B, 0x88, 0xE7, 0xC4,
    0x7D, 0xF7, 0xDD, 0xE7, 0x69, 0x98, 0x51, 0x40, 0x03, 0xC8, 0xC7, 0x02, 0x0F, 0x05, 0x21, 0x97,
    0x7B, 0xCC, 0xFE, 0xFB, 0xEF, 0xEF, 0xEB, 0x22, 0x23, 0x38, 0x4B, 0x37, 0x80, 0x01, 0x09, 0x30,
    0x46, 0x00, 0x03, 0x36, 0xF0, 0x4A, 0x08, 0x9E, 0x5C, 0x0D, 0xA2, 0x90, 0x26, 0x95, 0x22, 0x2D,
    0xDE, 0xC3, 0x0F, 0x3F, 0x4C, 0xE1, 0x62, 0x30, 0xB9, 0x1C, 0x7D, 0xFC, 0xF1, 0xC7, 0x60, 0x05,
    0x4C, 0x9E, 0x0B, 0x0E, 0x39, 0xE4, 0x90, 0x62, 0xB2, 0x87, 0xA4, 0xF5, 0x18, 0x20, 0x01, 0x06,
    0x5E, 0x18, 0x0C, 0x36, 0xF0, 0x4A, 0x08, 0x9E, 0xFC, 0x0C, 0xD9, 0x89, 0x42, 0x9A, 0x54, 0x8A,
    0xB4, 0x78, 0x4E, 0x7B, 0x8F, 0x31, 0x9A, 0x51, 0x40, 0x73, 0xDB, 0xF7, 0xF0, 0x16, 0x12, 0x59,
    0xCE, 0x3E, 0xED, 0xC7, 0x0B, 0x3C, 0x9C, 0x2A, 0xD7, 0x00, 0x09, 0x30, 0xF0, 0x02, 0x0C, 0xB0,
    0x81, 0x0F, 0xDD, 0x5C, 0x0D, 0x72, 0x10, 0xA5, 0x6B, 0x8A, 0x1A, 0xE2, 0x2D, 0x5C, 0xB8, 0xD0,
    0xD5, 0xBC, 0xEB, 0xD0, 0x6C, 0x3D, 0x00, 0x7D, 0xFF, 0xFD, 0xF7, 0x6E, 0x27, 0x71, 0x58, 0xCB,
    0xD9, 0x17, 0x45, 0x4C, 0xC5, 0xCE, 0x2A, 0xD8, 0x20, 0x01, 0x06, 0x5E, 0x0C, 0x06, 0x78, 0x25,
    0x28, 0x24, 0x76, 0xE6, 0x61, 0x93, 0x83, 0x28, 0x5D, 0x23, 0xD7, 0x10, 0xEF, 0xBD, 0xF7, 0xDE,
    0x7B, 0xF1, 0xC5, 0x17, 0xAD, 0xAC, 0xAE, 0xA3, 0xB3, 0xF5, 0xA8, 0x3C, 0x0E, 0x88, 0x0B, 0xDF,
    0xF2, 0x63, 0x4F, 0xD5, 0x6C, 0xF0, 0x80, 0x8C, 0x51, 0xA5, 0x4A, 0x88, 0x4F, 0x65, 0x65, 0x13,
    0x82, 0x1C, 0x44, 0xE9, 0x1A, 0xB0, 0x86, 0x78, 0x06, 0xDD, 0x75, 0xD7, 0x5D, 0xDE, 0x6F, 0x72,
    0x5D, 0x53, 0x82, 0xFB, 0x2D, 0xDF, 0x8A, 0x96, 0x2E, 0x69, 0xEC, 0x7D, 0xF6, 0xD9, 0xA7, 0x9A,
    0xFF, 0x05, 0x7E, 0x08, 0x01, 0x03, 0x0F, 0x48, 0x76, 0xD2, 0xD8, 0x4A, 0x50, 0x48, 0xD2, 0xCD,
    0xE3, 0x28, 0x38, 0x21, 0xC8, 0x51, 0x33, 0x78, 0x6D, 0xF1, 0xFC, 0xD6, 0xF7, 0xD4, 0x53, 0x4F,
    0x99, 0x59, 0x73, 0x4E, 0x56, 0xCE, 0x9F, 0x7F, 0xFE, 0x39, 0x0E, 0xF5, 0xC7, 0x1F, 0x7F, 0xEC,
    0xB4, 0xD3, 0x4E, 0xB1, 0xA7, 0x6A, 0x36, 0x78, 0x40, 0xC6, 0xA8, 0x52, 0x25, 0xC4, 0xA7, 0x32,
    0xB1, 0x49, 0x40, 0x08, 0x72, 0xD4, 0x8C, 0x56, 0x5B, 0x3C, 0x43, 0xA9, 0xED, 0x52, 0x6B, 0x32,
    0x3B, 0xA7, 0x96, 0xBC, 0xE4, 0x5A, 0xBF, 0x49, 0xF3, 0x15, 0xC3, 0xFB, 0x13, 0x3B, 0xA7, 0x74,
    0xFD, 0x0C, 0x0B, 0x18, 0x78, 0x40, 0x32, 0x92, 0x26, 0x60, 0x52, 0x02, 0x23, 0x8F, 0x86, 0x7C,
    0x12, 0x10, 0xA2, 0xBB, 0xE0, 0xDD, 0x8A, 0x47, 0xED, 0xF9, 0xF3, 0xE7, 0xA7, 0x6E, 0xD1, 0xDD,
    0x45, 0x69, 0xD8, 0xEF, 0x82, 0x3E, 0xE8, 0xDF, 0xBF, 0x1D, 0x77, 0xDC, 0xB1, 0xEB, 0x3F, 0x11,
    0x5C, 0x7F, 0xE4, 0x02, 0x46, 0x82, 0x07, 0xE4, 0xBF, 0x78, 0x07, 0x01, 0x9F, 0x6B, 0x52, 0xE4,
    0x93, 0x80, 0x10, 0xDD, 0x65, 0xE9, 0x56, 0x3C, 0x13, 0xEE, 0xB9, 0xE7, 0x9E, 0x95, 0x2B, 0x57,
    0xD2, 0x9F, 0x9D, 0x79, 0xB3, 0x66, 0x5B, 0x5B, 0x5B, 0x81, 0x6B, 0xFB, 0xF7, 0xEF, 0x91, 0x47,
    0x1E, 0x19, 0x39, 0x72, 0xA4, 0x45, 0x9D, 0x79, 0xAE, 0x4C, 0x02, 0x02, 0x06, 0x1E, 0x90, 0xFF,
    0xE2, 0x6D, 0x03, 0x5E, 0x09, 0x0A, 0xC9, 0x24, 0x7E, 0x2A, 0x08, 0xDA, 0x91, 0x4F, 0x82, 0x94,
    0x3F, 0xEE, 0xF6, 0x24, 0x9E, 0x8F, 0x69, 0x73, 0xE7, 0xCE, 0x8D, 0x47, 0x67, 0x6B, 0xFB, 0x81,
    0x23, 0xD5, 0xB2, 0x8D, 0x9F, 0x47, 0xB4, 0x14, 0x60, 0xDD, 0x3C, 0xB2, 0x24, 0x31, 0x91, 0x4F,
    0x82, 0xC4, 0xAE, 0x79, 0xEC, 0x49, 0x3C, 0x13, 0xBC, 0xD5, 0x57, 0xEA, 0x3F, 0xB2, 0x08, 0xD2,
    0xC6, 0xD0, 0x5C, 0x90, 0xD1, 0x8E, 0xFC, 0x9E, 0x8B, 0xED, 0x45, 0x3C, 0x93, 0xA7, 0x4C, 0x99,
    0xE2, 0x6D, 0xC6, 0x2E, 0x66, 0x37, 0x5B, 0x01, 0x0C, 0xA0, 0x1A, 0xE1, 0x68, 0xEF, 0x35, 0x57,
    0xEF, 0xE2, 0x7D, 0xFE, 0xF9, 0xE7, 0xF6, 0x6F, 0xAF, 0x81, 0x9A, 0x03, 0x32, 0x64, 0x00, 0xE1,
    0x68, 0xEF, 0x35, 0x60, 0xEF, 0xE2, 0x09, 0x71, 0xF7, 0xDD, 0x77, 0xBF, 0xF1, 0xC6, 0x1B, 0xF6,
    0x32, 0xBB, 0xD9, 0x72, 0x65, 0x00, 0xC9, 0xA8, 0x46, 0x78, 0x3D, 0x59, 0xEA, 0x12, 0x4F, 0xA0,
    0x49, 0x93, 0x26, 0xF9, 0x0D, 0xDE, 0x8E, 0x66, 0x37, 0x5B, 0x4E, 0x0C, 0xA0, 0x17, 0xC9, 0xA8,
    0xAE, 0x33, 0x7E, 0xBD, 0xE2, 0xD9, 0xC5, 0xD3, 0xA6, 0x4D, 0x13, 0xBD, 0xCE, 0xB8, 0xCD, 0x61,
    0x0D, 0x30, 0x80, 0x5E, 0x24, 0xA3, 0xBA, 0xCE, 0xB9, 0xF5, 0x8A, 0x27, 0x9C, 0x9F, 0x71, 0xEF,
    0xB8, 0xE3, 0x8E, 0x5C, 0x1F, 0x8E, 0x65, 0xA9, 0x62, 0x2B, 0x04, 0x13, 0x62, 0xD1, 0x8B, 0xE4,
    0xFA, 0xB3, 0xF5, 0x41, 0x3C, 0x41, 0x6F, 0xBE, 0xF9, 0xE6, 0x57, 0x5F, 0x7D, 0x55, 0x1A, 0x76,
    0xB3, 0x65, 0xC8, 0x00, 0x4A, 0x11, 0x8B, 0xDE, 0x3E, 0xC5, 0xEC, 0x9B, 0x78, 0x42, 0x9F, 0x7A,
    0xEA, 0xA9, 0xDE, 0xFC, 0x25, 0x63, 0x37, 0x5B, 0x26, 0x0C, 0x20, 0x13, 0xA5, 0x88, 0xED, 0x6B,
    0xB4, 0x3E, 0x8B, 0x27, 0xC1, 0xC5, 0x17, 0x5F, 0xDC, 0xD1, 0xD1, 0xE1, 0x02, 0xCD, 0x6E, 0xB6,
    0x7E, 0x32, 0x80, 0x46, 0x64, 0xA2, 0xB4, 0x81, 0x38, 0x8D, 0x88, 0xB7, 0x7C, 0xF9, 0x72, 0xDF,
    0xF4, 0x56, 0xAF, 0x5E, 0x2D, 0x71, 0x03, 0x29, 0x9B, 0x53, 0x02, 0x03, 0x08, 0x44, 0x23, 0x32,
    0x51, 0x1A, 0x9C, 0xF5, 0x1B, 0x8D, 0x88, 0x27, 0xBA, 0x27, 0xA2, 0x99, 0x6B, 0xFF, 0xA1, 0x59,
    0xE9, 0x75, 0x9B, 0xAD, 0x01, 0x06, 0x50, 0xE7, 0x63, 0x37, 0x1A, 0x91, 0xD9, 0xC0, 0x74, 0x53,
    0x1A, 0x14, 0xCF, 0x4C, 0x5F, 0xDE, 0x26, 0x4C, 0x98, 0x20, 0x3D, 0x10, 0xBA, 0xCD, 0xD6, 0x27,
    0x06, 0x90, 0x86, 0x3A, 0x04, 0xA2, 0xB1, 0x4F, 0x13, 0xE3, 0xC1, 0x8D, 0x8B, 0x27, 0x8A, 0xE7,
    0x5A, 0x0B, 0x07, 0x08, 0x50, 0x74, 0x9B, 0xAD, 0x4E, 0x06, 0xD0, 0x85, 0x34, 0xD4, 0x21, 0xB0,
    0xCE, 0x29, 0x35, 0x87, 0xF5, 0x4B, 0x3C, 0x11, 0x7D, 0xC8, 0xB1, 0x7C, 0x40, 0x01, 0x48, 0xB7,
    0xD9, 0x7A, 0x65, 0x00, 0x51, 0xE8, 0x42, 0x1A, 0xEA, 0x7A, 0x1D, 0xDC, 0xF3, 0x80, 0xFE, 0x8A,
    0x27, 0xBA, 0xE5, 0x73, 0xDD, 0x75, 0xD7, 0xB9, 0xF1, 0x82, 0xA5, 0xDB, 0x6C, 0x3D, 0x30, 0x80,
    0x22, 0x44, 0xA1, 0x0B, 0x69, 0x6B, 0x87, 0xF5, 0xEB, 0x90, 0x81, 0x78, 0xF2, 0xBB, 0x70, 0x1F,
    0x7B, 0xEC, 0xB1, 0x3F, 0xFD, 0xF4, 0x93, 0x57, 0x16, 0xDD, 0x66, 0xAB, 0xC9, 0x00, 0x72, 0x50,
    0x84, 0x28, 0x74, 0xD5, 0x1C, 0xD0, 0x57, 0x67, 0x36, 0xE2, 0xC9, 0xEA, 0x91, 0xE9, 0xF4, 0xD3,
    0x4F, 0xF7, 0xB2, 0x09, 0xA2, 0x6E, 0xB3, 0xA5, 0x18, 0x40, 0x0B, 0x72, 0x50, 0x84, 0xA8, 0xD4,
    0xA9, 0x86, 0xBB, 0x99, 0x89, 0x07, 0x81, 0x97, 0x95, 0x43, 0x0F, 0x3D, 0xD4, 0x67, 0x1E, 0x40,
    0x75, 0x9B, 0x2D, 0x30, 0x80, 0x10, 0xB4, 0x20, 0x07, 0x45, 0xC1, 0xD9, 0x7F, 0x23, 0x4B, 0xF1,
    0x12, 0x34, 0x3E, 0xF3, 0xF8, 0xC0, 0x0A, 0xAE, 0xEB, 0x7B, 0xE2, 0xD9, 0x98, 0x8F, 0x48, 0x40,
    0x05, 0x42, 0xD0, 0x92, 0x39, 0x0F, 0xD9, 0x8B, 0x07, 0xA2, 0x0F, 0xAC, 0xE7, 0x9E, 0x7B, 0xEE,
    0xD7, 0x5F, 0x7F, 0xED, 0xA7, 0x45, 0xDD, 0x8D, 0xB6, 0x29, 0x1F, 0x09, 0xA8, 0x40, 0x48, 0x1E,
    0x24, 0xE4, 0x22, 0x1E, 0xA0, 0x9E, 0xA6, 0xAC, 0xB5, 0x25, 0x4B, 0x96, 0x58, 0x7A, 0x1A, 0xCF,
    0x46, 0xD5, 0x94, 0xAC, 0x29, 0x1F, 0x09, 0xA8, 0xC8, 0xA9, 0xF6, 0xBC, 0xC4, 0x03, 0xD7, 0x9D,
    0x19, 0xF4, 0xE9, 0xD3, 0xA7, 0x7B, 0x38, 0xB6, 0x06, 0x79, 0x36, 0x92, 0xA6, 0x58, 0x25, 0x2B,
    0x5C, 0xF9, 0x48, 0xC8, 0xAF, 0xEA, 0x1C, 0xC5, 0x4B, 0x40, 0x7B, 0x15, 0xF5, 0x70, 0xDC, 0xDE,
    0xDE, 0x6E, 0x25, 0x6A, 0x89, 0xF3, 0xBF, 0x7A, 0x54, 0xA0, 0xA6, 0x58, 0x25, 0x2B, 0x3C, 0xEF,
    0x32, 0x73, 0x17, 0x4F, 0x01, 0x56, 0xDF, 0xF8, 0xF1, 0xE3, 0x27, 0x4F, 0x9E, 0xEC, 0x06, 0x30,
    0x78, 0xF0, 0x60, 0xE5, 0x71, 0xFE, 0xC7, 0x9A, 0xA2, 0x94, 0xA6, 0x40, 0x65, 0x2A, 0x56, 0xC9,
    0x05, 0x14, 0xD8, 0xB3, 0x78, 0x59, 0x02, 0xF0, 0x66, 0x7A, 0xF4, 0xD1, 0x47, 0xCF, 0x98, 0x31,
    0xC3, 0x25, 0xC5, 0x03, 0x98, 0x6A, 0xB3, 0x8C, 0x5E, 0x5E, 0x2C, 0x85, 0x28, 0x47, 0x51, 0x4A,
    0x53, 0xA0, 0x32, 0x0B, 0xC3, 0x52, 0x9C, 0x78, 0x4A, 0x5A, 0xB5, 0x6A, 0x95, 0xE7, 0xAE, 0x93,
    0x4E, 0x3A, 0x69, 0xD1, 0xA2, 0x45, 0xBE, 0xEF, 0xB9, 0x37, 0x70, 0x0E, 0xE8, 0xA6, 0x04, 0x85,
    0x28, 0x47, 0x51, 0x4A, 0x53, 0x60, 0x91, 0xE5, 0x14, 0x2A, 0x5E, 0x52, 0xD8, 0x8A, 0x15, 0x2B,
    0xFC, 0x70, 0x3C, 0x66, 0xCC, 0x98, 0x05, 0x0B, 0x16, 0xFC, 0xFA, 0xEB, 0xAF, 0x96, 0xAD, 0xC5,
    0x9B, 0x9C, 0x1A, 0x28, 0x47, 0x80, 0xC1, 0x06, 0x5E, 0x09, 0x0A, 0x51, 0x8E, 0xA2, 0x8A, 0x07,
    0x5F, 0x82, 0x78, 0x49, 0x91, 0xAA, 0x55, 0xF3, 0x59, 0x67, 0x9D, 0xF5, 0xC8, 0x23, 0x8F, 0xB8,
    0xE6, 0xB8, 0x61, 0x60, 0x24, 0x39, 0x55, 0xE5, 0x23, 0x90, 0xA0, 0x02, 0x0C, 0x36, 0xF0, 0x4A,
    0x50, 0x48, 0x59, 0x80, 0x4B, 0x13, 0x2F, 0x29, 0xF8, 0xBD, 0xF7, 0xDE, 0xBB, 0xF2, 0xCA, 0x2B,
    0x87, 0x0D, 0x1B, 0x76, 0xD1, 0x45, 0x17, 0x7D, 0xFA, 0xE9, 0xA7, 0x6B, 0xD6, 0xAC, 0x71, 0x21,
    0x42, 0x50, 0x72, 0xB6, 0x3A, 0x47, 0x90, 0x00, 0x03, 0x0F, 0x48, 0x50, 0x01, 0x06, 0x1B, 0xF8,
    0x72, 0x11, 0x96, 0x2C, 0x5E, 0x28, 0xDE, 0x7D, 0xDE, 0xA7, 0xBF, 0x89, 0x13, 0x27, 0xBA, 0x10,
    0x75, 0x74, 0x74, 0x58, 0xDD, 0xC8, 0x42, 0x59, 0x18, 0x50, 0x8A, 0x01, 0x00, 0x18, 0xC0, 0x80,
    0x04, 0x18, 0x78, 0x40, 0x82, 0x5A, 0x0A, 0x98, 0xAE, 0x49, 0xAB, 0x22, 0x5E, 0x82, 0xCC, 0xC7,
    0x08, 0x17, 0xA2, 0x11, 0x23, 0x46, 0xB4, 0xB6, 0xB6, 0x3E, 0xFE, 0xF8, 0xE3, 0x9E, 0xBC, 0x2D,
    0x76, 0xF4, 0xB9, 0xC1, 0x24, 0x03, 0x8A, 0x39, 0x4A, 0x27, 0xA9, 0xD4, 0x00, 0x80, 0x01, 0x0C,
    0x48, 0x80, 0x81, 0x57, 0x0C, 0x80, 0x3A, 0xB3, 0x54, 0x4B, 0xBC, 0x00, 0xFA, 0x95, 0x57, 0x5E,
    0x39, 0xFF, 0xFC, 0xF3, 0x47, 0x8D, 0x1A, 0x35, 0x69, 0xD2, 0xA4, 0xB6, 0xB6, 0xB6, 0xE4, 0x5F,
    0x55, 0xB6, 0x03, 0x70, 0x8A, 0x59, 0x1B, 0x42, 0x0B, 0x83, 0xFB, 0x69, 0x08, 0xA5, 0x09, 0x2B,
    0xB8, 0x14, 0xA2, 0x49, 0x27, 0xA9, 0xD4, 0x00, 0x80, 0x01, 0x0C, 0x67, 0x05, 0x5B, 0x45, 0xC5,
    0x0B, 0x4C, 0x59, 0xF8, 0x53, 0xA7, 0x4E, 0x3D, 0xEE, 0xB8, 0xE3, 0x76, 0xD9, 0x65, 0x97, 0x03,
    0x0F, 0x3C, 0x70, 0xD6, 0xAC, 0x59, 0x7E, 0x5B, 0x71, 0xE3, 0x71, 0x1D, 0xB3, 0x33, 0x90, 0x8E,
    0x71, 0x0D, 0xF5, 0x9A, 0xAE, 0x16, 0xE6, 0xA6, 0x0C, 0xA7, 0x34, 0xC3, 0x34, 0x53, 0x34, 0x5D,
    0x41, 0x84, 0x12, 0x50, 0x58, 0xC1, 0xA5, 0x90, 0x48, 0x3A, 0x49, 0xA5, 0x4E, 0x45, 0xA8, 0x5A,
    0xB7, 0x34, 0xF1, 0x1A, 0x20, 0xC2, 0x73, 0x9D, 0x77, 0x29, 0x1F, 0x0C, 0xDD, 0x78, 0x7C, 0xC5,
    0xB0, 0x33, 0x50, 0x8C, 0xF1, 0x87, 0x1E, 0x7A, 0x68, 0xF1, 0xE2, 0xC5, 0xB6, 0x0B, 0x0D, 0x28,
    0xE1, 0x51, 0x90, 0x24, 0x71, 0x7C, 0x5D, 0x4E, 0xA7, 0x0C, 0x30, 0xCC, 0x60, 0x53, 0x4C, 0x34,
    0x5D, 0x10, 0xA1, 0x04, 0x14, 0x56, 0x70, 0x29, 0xE2, 0x89, 0x15, 0xB7, 0xFF, 0x1F, 0x00, 0x00,
    0xFF, 0xFF, 0x46, 0xEA, 0x19, 0x9B, 0x00, 0x00, 0x00, 0x06, 0x49, 0x44, 0x41, 0x54, 0x03, 0x00,
    0x83, 0xBA, 0xC0, 0x62, 0xE9, 0x01, 0xDE, 0x47, 0x00, 0x00, 0x00, 0x00, 0x49, 0x45, 0x4E, 0x44,
    0xAE, 0x42, 0x60, 0x82,
};
static ComPtr<IStream> g_defaultProfileAvatarStream;
[[clang::no_destroy]] static std::unique_ptr<Gdiplus::Bitmap> g_defaultProfileAvatar;
static UniqueHandle g_profilePhotoThread;
static std::atomic<bool> g_profilePhotoStop{ false };

class ScopedCom {
    bool ok_;
public:
    ScopedCom() : ok_(SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) {}
    ~ScopedCom() { if (ok_) CoUninitialize(); }
    bool IsOk() const { return ok_; }
};

class ScopedSelectObject {
    HDC hdc_;
    HGDIOBJ old_;
public:
    ScopedSelectObject(HDC hdc, HGDIOBJ obj) : hdc_(hdc), old_(SelectObject(hdc, obj)) {}
    ~ScopedSelectObject() { if (hdc_ && old_ && old_ != HGDI_ERROR) SelectObject(hdc_, old_); }
    bool IsValid() const { return old_ && old_ != HGDI_ERROR; }
    ScopedSelectObject(const ScopedSelectObject&) = delete;
    ScopedSelectObject& operator=(const ScopedSelectObject&) = delete;
};

class ScopedSaveDC {
    HDC dc_ = nullptr;
    int saved_ = 0;
public:
    explicit ScopedSaveDC(HDC dc) : dc_(dc), saved_(dc ? SaveDC(dc) : 0) {}
    ScopedSaveDC(const ScopedSaveDC&) = delete;
    ScopedSaveDC& operator=(const ScopedSaveDC&) = delete;
    ~ScopedSaveDC() { if (dc_ && saved_) RestoreDC(dc_, saved_); }
    explicit operator bool() const { return saved_ != 0; }
};

class ScopedDC {
    HWND hwnd_;
    HDC hdc_;
public:
    explicit ScopedDC(HWND hwnd) : hwnd_(hwnd), hdc_(GetDC(hwnd)) {}
    ~ScopedDC() { if (hwnd_ && hdc_) ReleaseDC(hwnd_, hdc_); }
    HDC get() const { return hdc_; }
    explicit operator bool() const { return hdc_ != nullptr; }
    ScopedDC(const ScopedDC&) = delete;
    ScopedDC& operator=(const ScopedDC&) = delete;
};

class ScopedPaint {
    HWND hwnd_;
    PAINTSTRUCT ps_{};
    HDC hdc_;
public:
    explicit ScopedPaint(HWND hwnd) : hwnd_(hwnd), hdc_(BeginPaint(hwnd, &ps_)) {}
    ~ScopedPaint() { if (hdc_) EndPaint(hwnd_, &ps_); }
    HDC get() const { return hdc_; }
    const RECT& PaintRect() const { return ps_.rcPaint; }
    ScopedPaint(const ScopedPaint&) = delete;
    ScopedPaint& operator=(const ScopedPaint&) = delete;
};

class ScopedTextColor {
    HDC hdc_;
    COLORREF old_;
public:
    ScopedTextColor(HDC hdc, COLORREF col) : hdc_(hdc), old_(SetTextColor(hdc, col)) {}
    ~ScopedTextColor() { if (hdc_) SetTextColor(hdc_, old_); }
    ScopedTextColor(const ScopedTextColor&) = delete;
    ScopedTextColor& operator=(const ScopedTextColor&) = delete;
};

class ScopedBkMode {
    HDC hdc_;
    int old_;
public:
    ScopedBkMode(HDC hdc, int mode) : hdc_(hdc), old_(SetBkMode(hdc, mode)) {}
    ~ScopedBkMode() { if (hdc_) SetBkMode(hdc_, old_); }
    ScopedBkMode(const ScopedBkMode&) = delete;
    ScopedBkMode& operator=(const ScopedBkMode&) = delete;
};


// ===================== SETTINGS =====================
// Windhawk string values are limited only by the backing store; the layout of
// a very large tile grid stays well below this buffer.
constexpr size_t kStorageStringMaxChars = 256 * 1024;

static std::wstring ReadStorageString(const wchar_t* name) {
    std::vector<wchar_t> buffer(kStorageStringMaxChars, L'\0');
    const size_t chars = Wh_GetStringValue(name, buffer.data(), buffer.size());
    if (chars == 0 || chars >= buffer.size()) return {};
    return std::wstring(buffer.data(), chars);
}

struct Settings {
    bool classicAccent = false;   // accentMode == classic (8.1 tile blue)
    bool liveTiles = false;
    bool tileGradients = true;    // Windows 8.1 tile shading
    int  bgMode = 0;              // 0 = 8.1 default purple, 1 = accent, 2 = custom
    COLORREF bgCustom = RGB(0x46, 0x17, 0xB4);
    int  tileColors = 0;          // 0 = Win8 palette, 1 = accent, 2 = icon-sampled
    int  liveTileIntervalMs = 4000;
    int  widthOverride = 0;
    bool privacyMode = false;
    std::wstring profilePicturePath;
    // Layout to apply to the tile grid. Either the stored layout from mod
    // storage, or a layout pasted in the tileLayout setting that has not been
    // imported yet (see tileLayoutImportPending).
    std::wstring tileLayout;
    bool tileLayoutImportPending = false;

    void Load() {
        using WindhawkUtils::StringSetting;
        classicAccent = _wcsicmp(StringSetting::make(L"accentMode").get(), L"classic") == 0;

        liveTiles = Wh_GetIntSetting(L"liveTileAnimation") != 0;
        tileGradients = Wh_GetIntSetting(L"tileGradients") != 0;

        {
            const std::wstring backgroundMode = StringSetting::make(L"backgroundColorMode").get();
            bgMode = (backgroundMode == L"accent") ? 1 : (backgroundMode == L"custom") ? 2 : 0;
        }
        {
            const std::wstring backgroundHex = StringSetting::make(L"backgroundColorCustom").get();
            unsigned parsed = 0;
            if (backgroundHex.size() == 6 &&
                swscanf_s(backgroundHex.c_str(), L"%06x", &parsed) == 1) {
                bgCustom = RGB((parsed >> 16) & 255, (parsed >> 8) & 255, parsed & 255);
            } else {
                bgCustom = RGB(0x46, 0x17, 0xB4);
            }
        }
        {
            const std::wstring tileColorMode = StringSetting::make(L"tileColorMode").get();
            tileColors = (tileColorMode == L"accent") ? 1 : (tileColorMode == L"icon") ? 2 : 0;
        }

        int interval = Wh_GetIntSetting(L"liveTileIntervalMs");
        liveTileIntervalMs = (interval >= 1000 && interval <= 60000) ? interval : 4000;

        widthOverride = Wh_GetIntSetting(L"menuWidthOverride");
        if (widthOverride < 0 || widthOverride > 3000) widthOverride = 0;
        privacyMode = Wh_GetIntSetting(L"privacyMode") != 0;

        profilePicturePath = StringSetting::make(L"profilePicturePath").get();
        { std::lock_guard<std::mutex> lock(g_profilePhotoPathMutex); g_profilePhotoPath = profilePicturePath; }

        // The tileLayout setting is a one-time import: it is applied only when its
        // value differs from the last value that was imported, so changing an
        // unrelated option never discards the user's own tile edits.
        const std::wstring importLayout = StringSetting::make(L"tileLayout").get();
        tileLayoutImportPending = false;
        if (!importLayout.empty() && importLayout != ReadStorageString(L"tileLayoutImported")) {
            tileLayout = importLayout;
            tileLayoutImportPending = true;
        } else {
            tileLayout = ReadStorageString(L"startMenuLayout");
        }

        Wh_Log(L"[Settings] Loaded: classicAccent=%d, liveTiles=%d, tileGradients=%d, bgMode=%d, tileColors=%d, privacyMode=%d, interval=%d ms, widthOverride=%d, layoutImport=%d",
               classicAccent ? 1 : 0, liveTiles ? 1 : 0,
               tileGradients ? 1 : 0, bgMode, tileColors, privacyMode ? 1 : 0,
               liveTileIntervalMs, widthOverride, tileLayoutImportPending ? 1 : 0);
    }
};

// ===================== DPI AND LAYOUT METRICS =====================
struct Metrics {
    UINT dpi = 96;

    int Scale(int v) const {
        return MulDiv(v, (int)dpi, 96);
    }

    // Base geometry constants (at 96 DPI). The left column follows DirectStart,
    // lixkote's Windows RT Update 3 Start menu recreation: 267 px wide, a 44 px
    // account/power row, 40 px program rows with 32 px icons, a 34 px All apps
    // toggle and a 34 px white search box at the bottom.
    static constexpr int BASE_LEFT_COL_W        = 267;
    static constexpr int BASE_USER_HEADER_H     = 44;
    static constexpr int BASE_PLACE_ITEM_H      = 34;
    static constexpr int BASE_APP_ITEM_H        = 40;
    static constexpr int BASE_SECTION_HEADER_H  = 26;
    static constexpr int BASE_ICON_SIZE         = 32;
    static constexpr int BASE_PLACE_ICON_SIZE   = 20;

    // All-apps view ("Back" section), Win7-style like the leaked RT Update 3
    // menu: the menu narrows to the left column alone (DirectStart hides the
    // tiles host and drops the window to 273 px when there is nothing to show
    // on the right), and the programs list becomes a flat alphabetical list of
    // compact 30 px rows with 16 px icons — no letter section headers, folders
    // interleaved with the apps as in the Windows 7 All Programs list.
    static constexpr int BASE_NARROW_MENU_W     = 273;
    static constexpr int BASE_ALLAPPS_ITEM_H    = 30;
    static constexpr int BASE_ALLAPPS_ICON      = 16;
    static constexpr int BASE_ALLAPPS_TEXT_X    = 32;
    static constexpr int BASE_ALLAPPS_SB_W      = 17;

    // Tile grid metrics (96 DPI), from DirectStart and the leaked RT Update 3
    // menu: the grid is built from 56 px small cells on a 64 px pitch (8 px
    // gutter), the way the Start screen flows tiles. Medium tiles span 2x2
    // cells, wide 4x2 and large 4x4, so the pane's two medium tile columns
    // share the group's four small columns.
    static constexpr int BASE_TILE_SMALL        = 56;
    static constexpr int BASE_TILE_GAP          = 8;
    static constexpr int BASE_TILE_MEDIUM       = 120;
    static constexpr int BASE_TILE_WIDE         = 248;
    static constexpr int BASE_TILE_LARGE        = 248;
    static constexpr int BASE_GROUP_HEADER_H    = 28;
    static constexpr int BASE_GROUP_GAP         = 24;
    static constexpr int BASE_GROUP_PAD_X       = 2;
    static constexpr int BASE_GROUP_PAD_Y       = 4;
    static constexpr int BASE_COLUMNS_PER_GROUP = 4;

    // Overall menu size (96 DPI): 267 (left column) + 2 + 4 * 56 + 3 * 8 (one
    // tile group = two medium columns) + 16 = 533 px wide; 520 px tall, exactly
    // DirectStart's window and the leaked RT Update 3 menu.
    static constexpr int BASE_DEFAULT_MENU_W    = 533;
    static constexpr int BASE_DEFAULT_MENU_H    = 520;
    static constexpr int BASE_SCROLLBAR_W       = 8;
};

// The original 1507 layout computes its actual pane size against available
// rectangles before positioning. Keep the custom window inside the monitor's
// work area while preserving its minimum size when the work area permits it.
static RECT FitRectToWorkArea(const RECT& candidate, const RECT& workArea,
                              LONG desiredMinWidth, LONG desiredMinHeight) {
    const LONG workW = (std::max)(1L, workArea.right - workArea.left);
    const LONG workH = (std::max)(1L, workArea.bottom - workArea.top);
    const LONG minW = (std::min)((std::max)(1L, desiredMinWidth), workW);
    const LONG minH = (std::min)((std::max)(1L, desiredMinHeight), workH);
    const int64_t requestedW = static_cast<int64_t>(candidate.right) - candidate.left;
    const int64_t requestedH = static_cast<int64_t>(candidate.bottom) - candidate.top;
    const LONG width = static_cast<LONG>((std::max<int64_t>)(minW,
        (std::min<int64_t>)(requestedW, workW)));
    const LONG height = static_cast<LONG>((std::max<int64_t>)(minH,
        (std::min<int64_t>)(requestedH, workH)));
    const LONG left = (std::max)(workArea.left,
        (std::min)(candidate.left, workArea.right - width));
    const LONG top = (std::max)(workArea.top,
        (std::min)(candidate.top, workArea.bottom - height));
    return RECT{ left, top, left + width, top + height };
}

// ===================== COLOR AND DWM HELPERS =====================
static COLORREF GetSystemAccentColor(bool forceClassic) {
    if (forceClassic) {
        return RGB(10, 91, 196); // The Windows 8 tile palette blue DirectStart uses
    }
    DWORD color = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque))) {
        return RGB((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
    }
    return RGB(10, 91, 196);
}

// Windows 8 and 8.1 never drew a flat surface: colors are shaded towards white
// or black. Ported from the Windows 8.1 Start Screen Recreation mod.
static COLORREF ShadeColor(COLORREF c, float k) {
    // Positive k shades toward white, negative k toward black (by |k|). The
    // Start Screen recreation's original lambda captured a negative k and
    // ended up multiplying away from the target; this port blends correctly.
    const auto toward = [](int value, int target, float a) {
        float mixed = (float)value + ((float)target - (float)value) * a;
        if (mixed < 0.0f) mixed = 0.0f;
        if (mixed > 255.0f) mixed = 255.0f;
        return (int)(mixed + 0.5f);
    };
    if (k >= 0.0f)
        return RGB(toward(GetRValue(c), 255, k), toward(GetGValue(c), 255, k),
                   toward(GetBValue(c), 255, k));
    const float a = -k;
    return RGB(toward(GetRValue(c), 0, a), toward(GetGValue(c), 0, a),
               toward(GetBValue(c), 0, a));
}

static COLORREF BlendColor(COLORREF from, COLORREF to, float k) {
    if (k < 0.0f) k = 0.0f;
    if (k > 1.0f) k = 1.0f;
    const auto channel = [k](int a, int b) {
        const float mixed = (float)a + ((float)b - (float)a) * k;
        if (mixed < 0.0f) return 0;
        if (mixed > 255.0f) return 255;
        return (int)(mixed + 0.5f);
    };
    return RGB(channel(GetRValue(from), GetRValue(to)),
               channel(GetGValue(from), GetGValue(to)),
               channel(GetBValue(from), GetBValue(to)));
}

// The ten default Windows 8 tile colors, as documented by DirectStart
// (TileColor.cs), lixkote's Windows RT Update 3 Start menu recreation.
struct MetroTilePaletteEntry {
    COLORREF left;   // darker end of the tile gradient
    COLORREF right;  // lighter end of the tile gradient
    COLORREF border; // the 1 px rim
};
static const MetroTilePaletteEntry kMetroTilePalette[] = {
    { RGB(0x09, 0x4A, 0xB2), RGB(0x0A, 0x5B, 0xC4), RGB(0x23, 0x6C, 0xCA) }, // Blue
    { RGB(0x00, 0x82, 0x99), RGB(0x00, 0xA0, 0xB1), RGB(0x1A, 0xAA, 0xB9) }, // Teal
    { RGB(0xD2, 0x47, 0x26), RGB(0xDC, 0x57, 0x2E), RGB(0xE0, 0x68, 0x43) }, // Pumpkin
    { RGB(0x00, 0x8A, 0x00), RGB(0x00, 0xA6, 0x00), RGB(0x1A, 0xAF, 0x1A) }, // Light green
    { RGB(0x12, 0x80, 0x23), RGB(0x15, 0x9E, 0x2A), RGB(0x2A, 0x8D, 0x39) }, // Pale green
    { RGB(0x59, 0x59, 0x59), RGB(0x6E, 0x6E, 0x6E), RGB(0x7D, 0x7D, 0x7D) }, // Gray
    { RGB(0x51, 0x33, 0xAB), RGB(0x64, 0x3E, 0xBF), RGB(0x74, 0x52, 0xC6) }, // Purple
    { RGB(0x8C, 0x00, 0x95), RGB(0xA7, 0x00, 0xAE), RGB(0xB0, 0x1A, 0xB6) }, // Pink
    { RGB(0x7B, 0x00, 0x00), RGB(0x98, 0x00, 0x00), RGB(0xA3, 0x1A, 0x1A) }, // Red
    { RGB(0x32, 0x32, 0x32), RGB(0x37, 0x37, 0x37), RGB(0x44, 0x44, 0x44) }, // Black
};

// DirectStart assigns the Windows 8 default palette by sampling the app icon
// and keeping the closest palette color in HSL space, with fixed overrides for
// a few well-known tiles (TileColorCalculator.cs). Ported with two robustness
// tweaks: the dominant icon color replaces the plain bitmap average (alpha
// padding would drag it to black) and the hue difference wraps around the
// wheel. The same app always keeps its color.
static bool MetroNameMatches(const std::wstring& name, const wchar_t* const* names, size_t count) {
    for (size_t i = 0; i < count; ++i)
        if (_wcsicmp(name.c_str(), names[i]) == 0) return true;
    return false;
}

static size_t MetroPaletteIndexForIcon(const std::wstring& name, COLORREF appColor) {
    // Fixed per-app overrides, verbatim from DirectStart's FindClosestColor,
    // plus the localized names the Shell can produce for those folders.
    static const wchar_t* kPinkNames[] = { L"GitHub Desktop" };
    static const wchar_t* kRedNames[] = { L"Snipping Tool", L"Strumento Cattura" };
    static const wchar_t* kPurpleNames[] = { L"winspy", L"Core Temp" };
    static const wchar_t* kTealNames[] = { L"Downloads", L"Download", L"Videos", L"Video",
                                           L"File Explorer", L"Windows Explorer", L"Esplora file",
                                           L"Calculator", L"Calcolatrice", L"Task Manager",
                                           L"Gestione attività", L"Paint", L"Notepad", L"Blocco note" };
    static const wchar_t* kBlueNames[] = { L"Pictures", L"Immagini", L"Music", L"Musica",
                                           L"Desktop", L"Scrivania" };
    static const wchar_t* kGrayNames[] = { L"Documents", L"Documenti", L"Command Prompt", L"cmd" };
    if (MetroNameMatches(name, kPinkNames, ARRAYSIZE(kPinkNames))) return 7;   // Pink
    if (MetroNameMatches(name, kRedNames, ARRAYSIZE(kRedNames))) return 8;     // Red
    if (MetroNameMatches(name, kPurpleNames, ARRAYSIZE(kPurpleNames))) return 6; // Purple
    if (MetroNameMatches(name, kTealNames, ARRAYSIZE(kTealNames))) return 1;   // Teal
    if (MetroNameMatches(name, kBlueNames, ARRAYSIZE(kBlueNames))) return 0;   // Blue
    if (MetroNameMatches(name, kGrayNames, ARRAYSIZE(kGrayNames))) return 5;   // Gray

    const double r = GetRValue(appColor) / 255.0, g = GetGValue(appColor) / 255.0,
                 b = GetBValue(appColor) / 255.0;
    const double hi = (std::max)(r, (std::max)(g, b)), lo = (std::min)(r, (std::min)(g, b));
    const double delta = hi - lo;
    double h = 0.0, s = 0.0;
    const double l = (hi + lo) / 2.0;
    if (delta > 0.0) {
        if (hi == r) h = 60.0 * std::fmod((g - b) / delta, 6.0);
        else if (hi == g) h = 60.0 * ((b - r) / delta + 2.0);
        else h = 60.0 * ((r - g) / delta + 4.0);
        if (h < 0.0) h += 360.0;
        s = delta / (1.0 - std::fabs(2.0 * l - 1.0));
    }
    size_t best = 0;
    double bestDistance = 1.0e30;
    constexpr size_t kCount = sizeof(kMetroTilePalette) / sizeof(kMetroTilePalette[0]);
    for (size_t i = 0; i < kCount; ++i) {
        const COLORREF right = kMetroTilePalette[i].right;
        const double pr = GetRValue(right) / 255.0, pg = GetGValue(right) / 255.0,
                     pb = GetBValue(right) / 255.0;
        const double phi = (std::max)(pr, (std::max)(pg, pb)), plo = (std::min)(pr, (std::min)(pg, pb));
        const double pdelta = phi - plo;
        double ph = 0.0, ps = 0.0;
        const double pl = (phi + plo) / 2.0;
        if (pdelta > 0.0) {
            if (phi == pr) ph = 60.0 * std::fmod((pg - pb) / pdelta, 6.0);
            else if (phi == pg) ph = 60.0 * ((pb - pr) / pdelta + 2.0);
            else ph = 60.0 * ((pr - pg) / pdelta + 4.0);
            if (ph < 0.0) ph += 360.0;
            ps = pdelta / (1.0 - std::fabs(2.0 * pl - 1.0));
        }
        double hd = std::fabs(h - ph);
        if (hd > 180.0) hd = 360.0 - hd;
        const double distance = std::sqrt(hd * hd + (s - ps) * (s - ps) + (l - pl) * (l - pl));
        if (distance < bestDistance) {
            bestDistance = distance;
            best = i;
        }
    }
    return best;
}

// The Start-screen-derived background of the Update 3 menu (DirectStart paints
// it with the 8.1 Start screen DUI color): the purple of a fresh Windows 8.1
// Start screen by default, the accent color like the 8.1 "Show accent color on
// Start" option, or a custom color.
static COLORREF ResolveMenuBackgroundColor(const Settings& settings) {
    switch (settings.bgMode) {
        case 1: {
            COLORREF accent = GetSystemAccentColor(false);
            // A very light accent would leave the white Metro text unreadable.
            const int luminance = (GetRValue(accent) * 299 +
                                   GetGValue(accent) * 587 +
                                   GetBValue(accent) * 114) / 1000;
            if (luminance > 176) accent = ShadeColor(accent, -0.35f);
            return accent;
        }
        case 2:
            return settings.bgCustom;
        default:
            return RGB(0x46, 0x17, 0xB4); // Windows 8.1 default Start screen purple
    }
}

// The gradient pair and rim a tile is painted with.
struct TileColors {
    COLORREF c1;     // left end of the Windows 8.1 sweep
    COLORREF c2;     // right end of the Windows 8.1 sweep
    COLORREF border; // 1 px rim, from the DirectStart palette
};

// ===================== APP AND TILE DATA MODEL =====================
enum class TileSize { Small, Medium, Wide, Large };

struct AppEntry {
    std::wstring name;
    std::wstring path;
    std::wstring aumid;
    std::wstring folder;
    std::wstring target; // raw shortcut target (shortcut entries only), used for identity matching
    FILETIME lastModified{};
    int launchCount = 0;
    HICON hIcon = nullptr; // Reference to the icon in the catalog cache
};

struct FolderGroup {
    std::wstring name;
    bool expanded = false;
    std::vector<AppEntry> apps;
};

struct LetterSection {
    wchar_t letter = 0;
    std::vector<AppEntry> apps;
    std::vector<FolderGroup> folders;
};

struct Tile {
    std::wstring name;
    std::wstring aumid;
    std::wstring path;
    TileSize size = TileSize::Medium;
    int col = 0; // column in tile units (0, 1, 2)
    int row = 0; // row in tile units (0, 1, 2, ...)
    HICON hIcon = nullptr;
    COLORREF appColor = RGB(0, 120, 215); // sampled from the icon once, outside the paint loop
    bool available = true; // runtime state, not serialized: persisted tiles are kept even when stale

    // Live tile flag. Only tiles for which HasLocalLiveContent() is true get a
    // back face (the Calendar tile: weekday + date computed locally); the live*
    // strings are kept for layout (de)serialization compatibility and are not
    // displayed.
    bool isLive = false;
    std::wstring liveTitle;
    std::wstring liveSubtitle;
    std::wstring liveDetail;
    float flipProgress = 0.0f; // 0.0f (fronte) a 1.0f (retro)
    bool flipping = false;
    bool showBack = false;

    // Animation state, never serialized: offset between the position the tile
    // is painted at and its slot, and the eased press/lift scale. Both are
    // driven by TIMER_TILE_ANIM and reset whenever the menu closes.
    float animOffsetX = 0.0f;
    float animOffsetY = 0.0f;
    float animScale = 1.0f;
};

// The only live content a third-party Start menu can legitimately produce is
// the Calendar tile's weekday and date. Microsoft's tile APIs only let an app
// update its own tile, so other apps' live content is not readable and those
// tiles are never flipped.
static bool CanHaveLocalLiveContent(const Tile& tile) {
    std::wstring aumid = tile.aumid;
    for (auto& ch : aumid) ch = static_cast<wchar_t>(towlower(ch));
    return aumid.find(L"windowslive.calendar") != std::wstring::npos ||
           _wcsicmp(tile.name.c_str(), L"Calendario") == 0 ||
           _wcsicmp(tile.name.c_str(), L"Calendar") == 0;
}

static bool HasLocalLiveContent(const Tile& tile) {
    return tile.isLive && CanHaveLocalLiveContent(tile);
}

struct TileGroup {
    std::wstring title;
    std::vector<Tile> tiles;
};

// Resolve a shortcut's own icon resource only when its Shell image-list entry
// is the generic .lnk glyph. This follows the same target/icon-location idea used
// by OpenStartScreen, but uses native documented Shell COM and HICON ownership.
// Loads the shortcut and returns its icon (never the composite .lnk image with
// the arrow overlay). The raw, unresolved target path is returned in
// `targetOut` so callers can identify the app without a slow IShellLink::Resolve.
// Resolves the colors of one tile: the Windows 8 default palette assigned per
// app (DirectStart), the accent color, or the color sampled from the app icon.
static TileColors ResolveTileColors(const Tile& tile, const Settings& settings) {
    if (settings.tileColors == 0) {
        const MetroTilePaletteEntry& entry =
            kMetroTilePalette[MetroPaletteIndexForIcon(tile.name, tile.appColor)];
        if (!settings.tileGradients) {
            const COLORREF mid = BlendColor(entry.left, entry.right, 0.5f);
            return TileColors{ mid, mid, entry.border };
        }
        return TileColors{ entry.left, entry.right, entry.border };
    }
    COLORREF base = GetSystemAccentColor(settings.classicAccent);
    if (settings.tileColors == 2 && tile.appColor) base = tile.appColor;
    if (!settings.tileGradients) return TileColors{ base, base, ShadeColor(base, -0.28f) };
    return TileColors{ ShadeColor(base, -0.08f), ShadeColor(base, 0.08f), ShadeColor(base, -0.28f) };
}

static HICON GetShortcutIconNoOverlay(LPCWSTR shortcut, std::wstring* targetOut = nullptr) {
    if (!shortcut || !*shortcut) return nullptr;
    ComPtr<IShellLinkW> link;
    if (FAILED(CoCreateInstance(CLSID_ShellLink,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&link)))) return nullptr;
    ComPtr<IPersistFile> file;
    if (FAILED(link.As(&file)) || FAILED(file->Load(shortcut,STGM_READ))) return nullptr;
    if (targetOut) {
        wchar_t rawTarget[MAX_PATH]={};
        if (SUCCEEDED(link->GetPath(rawTarget,ARRAYSIZE(rawTarget),nullptr,SLGP_RAWPATH))) *targetOut=rawTarget;
    }
    wchar_t iconPath[MAX_PATH]={}; int iconIndex=0;
    if (SUCCEEDED(link->GetIconLocation(iconPath,ARRAYSIZE(iconPath),&iconIndex))&&iconPath[0]) {
        wchar_t expanded[MAX_PATH]={}; DWORD n=ExpandEnvironmentStringsW(iconPath,expanded,ARRAYSIZE(expanded));
        LPCWSTR path=(n&&n<=ARRAYSIZE(expanded))?expanded:iconPath;
        HICON large=nullptr,small=nullptr;
        if (ExtractIconExW(path,iconIndex,&large,&small,1)>0) {
            if (small) DestroyIcon(small);
            if (large) return large;
        } else { if(large)DestroyIcon(large);if(small)DestroyIcon(small); }
    }
    wchar_t target[MAX_PATH]={}; WIN32_FIND_DATAW fd{};
    if (SUCCEEDED(link->GetPath(target,ARRAYSIZE(target),&fd,SLGP_RAWPATH))&&target[0]) {
        wchar_t expanded[MAX_PATH]={}; DWORD n=ExpandEnvironmentStringsW(target,expanded,ARRAYSIZE(expanded));
        LPCWSTR path=(n&&n<=ARRAYSIZE(expanded))?expanded:target;
        SHFILEINFOW sfi{};
        if (SHGetFileInfoW(path,0,&sfi,sizeof(sfi),SHGFI_ICON|SHGFI_SHELLICONSIZE)&&sfi.hIcon)
            return sfi.hIcon;
    }
    return nullptr;
}
// ===================== APP CATALOG =====================
// Extracts a Shell icon through the item's own icon provider instead of relying
// solely on the SHGetFileInfo cache for virtual AppsFolder items.
static HICON ExtractShellIconFromPidl(PCIDLIST_ABSOLUTE pidl) {
    if (!pidl) return nullptr;
    ComPtr<IShellFolder> parent;
    PCUITEMID_CHILD child = nullptr;
    if (FAILED(SHBindToParent(pidl, IID_PPV_ARGS(&parent), &child)) || !parent || !child)
        return nullptr;

    ComPtr<IExtractIconW> extractor;
    if (FAILED(parent->GetUIObjectOf(nullptr, 1, &child, IID_IExtractIconW, nullptr,
                                    reinterpret_cast<void**>(extractor.GetAddressOf()))) || !extractor)
        return nullptr;

    wchar_t location[MAX_PATH]{};
    int iconIndex = 0;
    UINT flags = 0;
    if (FAILED(extractor->GetIconLocation(GIL_FORSHELL, location, ARRAYSIZE(location),
                                          &iconIndex, &flags))) return nullptr;

    HICON largeRaw = nullptr, smallRaw = nullptr;
    const HRESULT hr = extractor->Extract(location, iconIndex, &largeRaw, &smallRaw,
                                           MAKELONG(48, 48));
    UniqueIcon large(largeRaw), small(smallRaw);
    if (SUCCEEDED(hr) && large) return large.release();
    if (small) return small.release();

    SHFILEINFOW info{};
    if (SHGetFileInfoW(reinterpret_cast<LPCWSTR>(pidl), 0, &info, sizeof(info),
                       SHGFI_PIDL | SHGFI_ICON | SHGFI_LARGEICON | SHGFI_SHELLICONSIZE))
        return info.hIcon;
    return nullptr;
}

static bool GetKnownFolderPathString(REFKNOWNFOLDERID folderId, std::wstring& result) {
    PWSTR rawPath = nullptr;
    if (FAILED(SHGetKnownFolderPath(folderId, KF_FLAG_DEFAULT, nullptr, &rawPath)) || !rawPath)
        return false;
    struct CoTaskMemPathDeleter { void operator()(wchar_t* p) const { CoTaskMemFree(p); } };
    std::unique_ptr<wchar_t, CoTaskMemPathDeleter> path(rawPath);
    result.assign(path.get());
    return !result.empty();
}

class AppCatalog {
public:
    void Refresh() {
        apps_.clear();
        iconCache_.clear();
        std::set<std::wstring> seenPaths;

        // 1. User shortcuts (documented Known Folder API).
        std::wstring userPrograms;
        if (GetKnownFolderPathString(FOLDERID_Programs, userPrograms)) {
            ScanDirectory(userPrograms, L"", seenPaths);
        }

        // 2. Common (all users) shortcuts.
        std::wstring commonPrograms;
        if (GetKnownFolderPathString(FOLDERID_CommonPrograms, commonPrograms)) {
            ScanDirectory(commonPrograms, L"", seenPaths);
        }

        // 3. UWP / Store apps from FOLDERID_AppsFolder
        ScanAppsFolder(seenPaths);

        // Sort alphabetically
        std::sort(apps_.begin(), apps_.end(), [](const AppEntry& a, const AppEntry& b) {
            return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
        });

        ApplyLaunchCounts();
        BuildSections();
        Wh_Log(L"[Catalog] Refreshed: total %u apps catalogued", (unsigned)apps_.size());
    }

    const std::vector<AppEntry>& Apps() const { return apps_; }
    const std::vector<LetterSection>& Sections() const { return sections_; }
    const std::vector<AppEntry>& MostUsed() const { return mostUsed_; }
    const std::vector<AppEntry>& RecentlyAdded() const { return recentlyAdded_; }

    const AppEntry* FindApp(const std::wstring& term) const {
        for (const auto& a : apps_) {
            if (_wcsicmp(a.name.c_str(), term.c_str()) == 0 ||
                (!a.aumid.empty() && _wcsicmp(a.aumid.c_str(), term.c_str()) == 0)) {
                return &a;
            }
        }
        return nullptr;
    }

    // Launch counts are keyed by path (shortcut entries) or AUMID (AppsFolder
    // entries) and persisted in mod storage, so Most used survives Explorer
    // restarts. BuildSections() preserves the expanded state of folders.
    void RecordLaunch(const std::wstring& pathOrAumid) {
        if (pathOrAumid.empty()) return;
        int& count = launchCounts_[pathOrAumid];
        ++count;
        for (auto& a : apps_) {
            if (a.path == pathOrAumid || (!a.aumid.empty() && a.aumid == pathOrAumid)) {
                a.launchCount = count;
                break;
            }
        }
        SaveLaunchCounts();
        BuildSections();
    }

    // Folder headers in All apps are toggled through the catalog so the
    // expanded state can be preserved when the sections are rebuilt.
    void ToggleFolder(size_t sectionIndex, size_t folderIndex) {
        if (sectionIndex >= sections_.size()) return;
        auto& folders = sections_[sectionIndex].folders;
        if (folderIndex >= folders.size()) return;
        FolderGroup& folder = folders[folderIndex];
        folder.expanded = !folder.expanded;
        const std::wstring key = FolderKey(sections_[sectionIndex].letter, folder.name);
        if (folder.expanded) expandedFolders_.insert(key);
        else expandedFolders_.erase(key);
    }

private:
    std::vector<AppEntry> apps_;
    std::vector<LetterSection> sections_;
    std::vector<AppEntry> mostUsed_;
    std::vector<AppEntry> recentlyAdded_;
    std::unordered_map<std::wstring, UniqueIcon> iconCache_;
    std::unordered_map<std::wstring, int> launchCounts_;
    std::set<std::wstring> expandedFolders_;
    bool launchCountsLoaded_ = false;

    // Case-insensitive match of a token against the AUMID (prefix, e.g. the
    // package family name) or against the shortcut's target/file name.
    static bool MatchesIdentityToken(const AppEntry& a, const wchar_t* token) {
        const size_t tokenLen = wcslen(token);
        if (!a.aumid.empty() && _wcsnicmp(a.aumid.c_str(), token, tokenLen) == 0) return true;
        if (a.aumid.empty() && !a.path.empty()) {
            if (StrStrIW(a.path.c_str(), token)) return true;
            if (!a.target.empty() && StrStrIW(a.target.c_str(), token)) return true;
        }
        return false;
    }

    static std::wstring FolderKey(wchar_t letter, const std::wstring& name) {
        std::wstring key(1, letter);
        key += L'|';
        key += name;
        return key;
    }

    // Storage format: "<key>=<count>\n" per entry; keys never contain '\n'
    // and the '=' separator is searched from the end because paths may contain it.
    void LoadLaunchCounts() {
        if (launchCountsLoaded_) return;
        launchCountsLoaded_ = true;
        launchCounts_.clear();
        const std::wstring stored = ReadStorageString(L"startMenuLaunchCounts");
        size_t pos = 0;
        while (pos < stored.size()) {
            size_t lineEnd = stored.find(L'\n', pos);
            if (lineEnd == std::wstring::npos) lineEnd = stored.size();
            const std::wstring line = stored.substr(pos, lineEnd - pos);
            pos = lineEnd + 1;
            const size_t sep = line.rfind(L'=');
            if (sep == std::wstring::npos || sep == 0) continue;
            const int count = _wtoi(line.c_str() + sep + 1);
            if (count > 0) launchCounts_[line.substr(0, sep)] = count;
        }
    }

    void SaveLaunchCounts() {
        // Keep the store bounded: only the 64 most launched entries matter.
        std::vector<std::pair<std::wstring, int>> entries(launchCounts_.begin(), launchCounts_.end());
        std::sort(entries.begin(), entries.end(),
                  [](const auto& a, const auto& b) { return a.second > b.second; });
        if (entries.size() > 64) entries.resize(64);
        std::wstring out;
        for (const auto& [key, count] : entries) {
            out += key;
            out += L'=';
            out += std::to_wstring(count);
            out += L'\n';
        }
        if (!Wh_SetStringValue(L"startMenuLaunchCounts", out.c_str()))
            Wh_Log(L"[Catalog] failed to persist launch counts");
    }

    void ApplyLaunchCounts() {
        LoadLaunchCounts();
        for (auto& a : apps_) {
            auto it = launchCounts_.find(a.path);
            if (it == launchCounts_.end() && !a.aumid.empty()) it = launchCounts_.find(a.aumid);
            a.launchCount = it != launchCounts_.end() ? it->second : 0;
        }
    }

    HICON CacheIcon(const std::wstring& key, HICON hIcon) {
        if (!hIcon) return nullptr;
        auto it = iconCache_.find(key);
        if (it != iconCache_.end()) {
            DestroyIcon(hIcon);
            return it->second.get();
        }
        iconCache_[key] = UniqueIcon(hIcon);
        return iconCache_[key].get();
    }

    void ScanDirectory(const std::wstring& rootDir, const std::wstring& subFolder, std::set<std::wstring>& seen) {
        std::wstring searchPattern = rootDir + (subFolder.empty() ? L"" : (L"\\" + subFolder)) + L"\\*";
        WIN32_FIND_DATAW fd{};
        HANDLE hFind = FindFirstFileW(searchPattern.c_str(), &fd);
        if (hFind == INVALID_HANDLE_VALUE) return;
        struct FindCloseGuard { HANDLE h; ~FindCloseGuard() { if (h != INVALID_HANDLE_VALUE) FindClose(h); } } findGuard{hFind};

        do {
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;

            std::wstring curRel = subFolder.empty() ? fd.cFileName : (subFolder + L"\\" + fd.cFileName);
            std::wstring fullPath = rootDir + L"\\" + curRel;

            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                ScanDirectory(rootDir, curRel, seen);
            } else {
                const wchar_t* ext = PathFindExtensionW(fd.cFileName);
                if (ext && _wcsicmp(ext, L".lnk") == 0) {
                    wchar_t baseName[MAX_PATH] = {};
                    wcscpy_s(baseName, fd.cFileName);
                    PathRemoveExtensionW(baseName);

                    std::wstring lowerName = baseName;
                    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::towlower);
                    if (seen.find(lowerName) != seen.end()) continue;
                    seen.insert(lowerName);

                    // Resolve the shortcut's explicit IconLocation or target icon.
                    // Do not ask the Shell for the .lnk's composite image, which
                    // may include the shortcut-arrow overlay.
                    std::wstring target;
                    HICON hIcon = GetShortcutIconNoOverlay(fullPath.c_str(), &target);
                    if (hIcon) hIcon=CacheIcon(fullPath,hIcon);

                    AppEntry entry;
                    entry.name = baseName;
                    entry.path = fullPath;
                    entry.target = std::move(target);
                    entry.folder = subFolder;
                    entry.lastModified = fd.ftLastWriteTime;
                    entry.hIcon = hIcon;
                    apps_.push_back(std::move(entry));
                }
            }
        } while (FindNextFileW(hFind, &fd));
    }

    void ScanAppsFolder(std::set<std::wstring>& seen) {
        PIDLIST_ABSOLUTE rawPidlApps = nullptr;
        if (FAILED(SHGetKnownFolderIDList(FOLDERID_AppsFolder, 0, nullptr, &rawPidlApps)) || !rawPidlApps) return;
        struct PidlScope { PIDLIST_ABSOLUTE p; ~PidlScope(){ if (p) ILFree(p); } } pidlAppsScope{rawPidlApps};
        PIDLIST_ABSOLUTE pidlApps = rawPidlApps;

        ComPtr<IShellFolder> desktop;
        if (SUCCEEDED(SHGetDesktopFolder(&desktop)) && desktop) {
            ComPtr<IShellFolder> appsFolder;
            if (SUCCEEDED(desktop->BindToObject(pidlApps, nullptr, IID_PPV_ARGS(&appsFolder))) && appsFolder) {
                ComPtr<IEnumIDList> enumList;
                if (SUCCEEDED(appsFolder->EnumObjects(nullptr, SHCONTF_NONFOLDERS | SHCONTF_FOLDERS, &enumList)) && enumList) {
                    PITEMID_CHILD child = nullptr;
                    ULONG fetched = 0;
                    while (enumList->Next(1, &child, &fetched) == S_OK && child) {
                        struct ChildPidlScope { PITEMID_CHILD p; ~ChildPidlScope(){ if (p) CoTaskMemFree(p); } } childScope{child};
                        wchar_t nameBuf[MAX_PATH] = {};
                        STRRET strret{};
                        if (SUCCEEDED(appsFolder->GetDisplayNameOf(child, SHGDN_NORMAL, &strret))) {
                            StrRetToBufW(&strret, child, nameBuf, ARRAYSIZE(nameBuf));
                        }

                        wchar_t aumidBuf[512] = {};
                        strret = {};
                        if (SUCCEEDED(appsFolder->GetDisplayNameOf(child, SHGDN_FORPARSING, &strret))) {
                            StrRetToBufW(&strret, child, aumidBuf, ARRAYSIZE(aumidBuf));
                        }

                        if (nameBuf[0] && aumidBuf[0]) {
                            std::wstring lower = nameBuf;
                            std::transform(lower.begin(), lower.end(), lower.begin(), ::towlower);
                            if (seen.find(lower) == seen.end()) {
                                seen.insert(lower);
                                std::wstring shellPath = std::wstring(L"shell:AppsFolder\\") + aumidBuf;

                                HICON hIcon = nullptr;
                                PIDLIST_ABSOLUTE parsedPidl = nullptr;
                                if (SUCCEEDED(SHParseDisplayName(shellPath.c_str(), nullptr, &parsedPidl, 0, nullptr)) && parsedPidl) {
                                    // SHParseDisplayName returns COM memory; it is released on
                                    // every path, including intermediate errors and early exits.
                                    struct PidlScope { PIDLIST_ABSOLUTE p; ~PidlScope(){ if (p) CoTaskMemFree(p); } } pidlScope{parsedPidl};
                                    hIcon = CacheIcon(shellPath, ExtractShellIconFromPidl(parsedPidl));
                                }

                                AppEntry entry;
                                entry.name = nameBuf;
                                entry.aumid = aumidBuf;
                                entry.path = shellPath;
                                entry.hIcon = hIcon;
                                apps_.push_back(std::move(entry));
                            }
                        }
                    }
                }
            }
        }
    }

    void BuildSections() {
        sections_.clear();
        std::map<wchar_t, std::vector<AppEntry>> groups;
        std::map<wchar_t, std::map<std::wstring, std::vector<AppEntry>>> folderGroups;

        for (const auto& a : apps_) {
            wchar_t initial = L'#';
            if (!a.name.empty()) {
                wchar_t ch = (wchar_t)::towupper(a.name[0]);
                if (ch >= L'A' && ch <= L'Z') initial = ch;
                else if (a.name[0] >= L'0' && a.name[0] <= L'9') initial = L'0';
                else if (a.name[0] > 0x7f) {
                    WORD charType = 0;
                    if (GetStringTypeW(CT_CTYPE1, a.name.data(), 1, &charType) && (charType & C1_ALPHA)) initial = L'~';
                    else initial = L'#';
                }
            }
            if (a.folder.empty()) {
                groups[initial].push_back(a);
            } else {
                folderGroups[initial][a.folder].push_back(a);
            }
        }

        // Add 0-9 only when a real app/folder starts with a digit, then A-Z;
        // punctuation stays in a separate # bucket and never creates a fake numeric section.
        std::vector<wchar_t> sectionOrder{ L'0' };
        for (wchar_t ch = L'A'; ch <= L'Z'; ++ch) sectionOrder.push_back(ch);
        sectionOrder.push_back(L'#');
        sectionOrder.push_back(L'~');
        for (wchar_t ch : sectionOrder) {
            auto appsIt = groups.find(ch);
            auto foldersIt = folderGroups.find(ch);
            bool hasApps = appsIt != groups.end() && !appsIt->second.empty();
            bool hasFolders = foldersIt != folderGroups.end() && !foldersIt->second.empty();
            if (!hasApps && !hasFolders) continue;
            LetterSection sec;
            sec.letter = ch;
            if (hasApps) sec.apps = appsIt->second;
            if (hasFolders) {
                for (auto& fg : foldersIt->second) {
                    FolderGroup group;
                    group.name = fg.first;
                    group.apps = fg.second;
                    group.expanded = expandedFolders_.count(FolderKey(ch, group.name)) != 0;
                    sec.folders.push_back(std::move(group));
                }
            }
            sections_.push_back(std::move(sec));
        }

        // Most used: top 6 by launch count.
        std::vector<AppEntry> sorted = apps_;
        std::sort(sorted.begin(), sorted.end(), [](const AppEntry& a, const AppEntry& b) {
            return a.launchCount > b.launchCount;
        });
        mostUsed_.clear();
        for (size_t i = 0; i < sorted.size() && i < 6; ++i) {
            if (sorted[i].launchCount <= 0) break;
            mostUsed_.push_back(sorted[i]);
        }

        // Until enough launches were recorded, fill Most used with well-known
        // system apps, matched by AUMID / executable name so the list does not
        // depend on the display language.
        if (mostUsed_.size() < 6) {
            struct DefaultApp { const wchar_t* tokens[4]; };
            static const DefaultApp defaults[] = {
                {{L"MSEdge", L"Microsoft.MicrosoftEdge", L"msedge.exe", nullptr}},
                {{L"Microsoft.Windows.Explorer", L"explorer.exe", nullptr, nullptr}},
                {{L"windows.immersivecontrolpanel", nullptr, nullptr, nullptr}},
                {{L"Microsoft.WindowsCalculator", L"calc.exe", nullptr, nullptr}},
                {{L"Microsoft.Windows.Photos", nullptr, nullptr, nullptr}},
                {{L"Microsoft.WindowsNotepad", L"Microsoft.Notepad", L"notepad.exe", nullptr}},
            };
            auto alreadyListed = [this](const AppEntry& a) {
                for (const auto& m : mostUsed_)
                    if (m.path == a.path && m.aumid == a.aumid) return true;
                return false;
            };
            for (const auto& def : defaults) {
                if (mostUsed_.size() >= 6) break;
                const AppEntry* match = nullptr;
                for (const wchar_t* token : def.tokens) {
                    if (!token) break;
                    for (const auto& a : apps_) {
                        if (MatchesIdentityToken(a, token)) { match = &a; break; }
                    }
                    if (match) break;
                }
                if (match && !alreadyListed(*match)) mostUsed_.push_back(*match);
            }
        }

        // Recently added: most recently modified entries.
        std::sort(sorted.begin(), sorted.end(), [](const AppEntry& a, const AppEntry& b) {
            return CompareFileTime(&a.lastModified, &b.lastModified) > 0;
        });
        recentlyAdded_.clear();
        for (size_t i = 0; i < sorted.size() && i < 3; ++i) {
            recentlyAdded_.push_back(sorted[i]);
        }
    }
};

// Validates classic tile targets. The presence of the .lnk is not enough: the
// shortcut is resolved silently and its target checked; namespace shortcuts are
// accepted when they carry a PIDL.
static bool IsUsableTileFileTarget(const std::wstring& path) {
    if (path.empty()) return false;
    const DWORD attributes = GetFileAttributesW(path.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) return false;
    const wchar_t* extension = PathFindExtensionW(path.c_str());
    if (!extension || _wcsicmp(extension, L".lnk") != 0) return true;

    ScopedCom com;
    if (!com.IsOk()) return false;
    ComPtr<IShellLinkW> link;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&link))) || !link) return false;
    ComPtr<IPersistFile> persist;
    if (FAILED(link.As(&persist)) || !persist || FAILED(persist->Load(path.c_str(), STGM_READ))) return false;
    const DWORD resolveFlags = SLR_NO_UI | SLR_NOUPDATE | SLR_NOSEARCH | SLR_NOTRACK | (400u << 16);
    if (FAILED(link->Resolve(nullptr, resolveFlags))) return false;

    wchar_t target[32768]{};
    WIN32_FIND_DATAW findData{};
    if (SUCCEEDED(link->GetPath(target, ARRAYSIZE(target), &findData, SLGP_RAWPATH)) && target[0]) {
        wchar_t expanded[32768]{};
        const DWORD n = ExpandEnvironmentStringsW(target, expanded, ARRAYSIZE(expanded));
        const wchar_t* resolved = (n && n <= ARRAYSIZE(expanded)) ? expanded : target;
        return GetFileAttributesW(resolved) != INVALID_FILE_ATTRIBUTES;
    }

    PIDLIST_ABSOLUTE pidl = nullptr;
    const HRESULT pidlHr = link->GetIDList(&pidl);
    struct PidlCleanup { PIDLIST_ABSOLUTE p; ~PidlCleanup(){ if (p) CoTaskMemFree(p); } } cleanup{pidl};
    return SUCCEEDED(pidlHr) && pidl != nullptr;
}

static bool IsUsableCatalogApp(const AppEntry& app) {
    // AppsFolder entries are enumerated at refresh time and carry an AUMID;
    // shortcut entries must also pass the target check above.
    if (!app.aumid.empty()) return true;
    return IsUsableTileFileTarget(app.path);
}

// ===================== TILE LAYOUT =====================
class TileLayout {
public:
    std::vector<TileGroup> groups;

    void LoadDefault(const AppCatalog& catalog) {
        groups.clear();

        // One unnamed group, as on the RT Update 3 menu: no group header, the
        // tiles start right below the top padding.
        TileGroup g1;
        g1.title = L"";

        // The RT Update 3 arrangement (leaked menu and DirectStart's gallery):
        // coordinates are small cells, so columns 0-3 span the pane's two
        // medium tile columns and rows step by 64 px. The left medium column
        // stacks two small tiles over three medium ones.
        Tile tPhotos;
        tPhotos.name = L"Foto";
        tPhotos.size = TileSize::Small;
        tPhotos.col = 0; tPhotos.row = 0;

        Tile tXbox;
        tXbox.name = L"Xbox";
        tXbox.size = TileSize::Small;
        tXbox.col = 0; tXbox.row = 1;

        Tile tMail;
        tMail.name = L"Posta";
        tMail.size = TileSize::Medium;
        tMail.col = 0; tMail.row = 2;

        Tile tCal;
        tCal.name = L"Calendario";
        tCal.size = TileSize::Medium;
        tCal.col = 0; tCal.row = 4;
        tCal.isLive = true;

        Tile tEdge;
        tEdge.name = L"Microsoft Edge";
        tEdge.size = TileSize::Medium;
        tEdge.col = 0; tEdge.row = 6;

        Tile tWeather;
        tWeather.name = L"Meteo";
        tWeather.size = TileSize::Medium;
        tWeather.col = 2; tWeather.row = 0;

        // A default tile is added only when the app exists in the installed
        // catalog (AppsFolder or Start shortcuts): no fake or unlaunchable tiles.
        // The right medium column: a medium tile, a pair of small tiles and
        // two more medium tiles, as on the leaked RT Update 3 menu.
        Tile tSol; tSol.name = L"Solitaire"; tSol.size = TileSize::Small; tSol.col = 2; tSol.row = 2;
        Tile tCalc; tCalc.name = L"Calcolatrice"; tCalc.size = TileSize::Small; tCalc.col = 3; tCalc.row = 2;
        Tile tMusic; tMusic.name = L"Groove Musica"; tMusic.size = TileSize::Medium; tMusic.col = 2; tMusic.row = 4;
        Tile tVideo; tVideo.name = L"Film e TV"; tVideo.size = TileSize::Medium; tVideo.col = 2; tVideo.row = 6;

        if (AttachAppDetails(tMail, catalog)) g1.tiles.push_back(tMail);
        if (AttachAppDetails(tCal, catalog)) g1.tiles.push_back(tCal);
        if (AttachAppDetails(tEdge, catalog)) g1.tiles.push_back(tEdge);
        if (AttachAppDetails(tPhotos, catalog)) g1.tiles.push_back(tPhotos);
        if (AttachAppDetails(tXbox, catalog)) g1.tiles.push_back(tXbox);
        if (AttachAppDetails(tWeather, catalog)) g1.tiles.push_back(tWeather);
        if (AttachAppDetails(tMusic, catalog)) g1.tiles.push_back(tMusic);
        if (AttachAppDetails(tVideo, catalog)) g1.tiles.push_back(tVideo);
        if (AttachAppDetails(tSol, catalog)) g1.tiles.push_back(tSol);
        if (AttachAppDetails(tCalc, catalog)) g1.tiles.push_back(tCalc);

        if (!g1.tiles.empty()) groups.push_back(std::move(g1));
    }

    bool AttachAppDetails(Tile& t, const AppCatalog& cat) {
        // Prefer exact name/AUMID matches, then known localized/legacy names and
        // package identity tokens. Tile captions are localized independently of AppsFolder.
        const AppEntry* app = cat.FindApp(t.name);
        if (!app && !t.aumid.empty()) app = cat.FindApp(t.aumid);
        if (!app) {
            struct AliasSet { const wchar_t* tile; const wchar_t* aliases[8]; };
            static const AliasSet sets[] = {
                {L"Posta", {L"Mail", L"Outlook", L"Microsoft.OutlookForWindows", nullptr}},
                {L"Calendario", {L"Calendar", L"Outlook Calendar", L"WindowsCommunicationsApps", nullptr}},
                {L"Microsoft Edge", {L"Edge", L"MSEdge", L"MicrosoftEdge", nullptr}},
                {L"Foto", {L"Photos", L"Microsoft.Windows.Photos", L"Microsoft Photos", nullptr}},
                {L"Meteo", {L"Weather", L"MSN Weather", L"BingWeather", nullptr}},
                {L"Xbox", {L"Xbox", L"XboxApp", L"Gaming", nullptr}},
                {L"Groove Musica", {L"Groove Music", L"ZuneMusic", L"Media Player", nullptr}},
                {L"Film e TV", {L"Movies & TV", L"Movies & Television", L"ZuneVideo", nullptr}},
                {L"Store", {L"Microsoft Store", L"WindowsStore", L"WinStore", nullptr}},
                {L"Solitaire", {L"Microsoft Solitaire Collection", L"SolitaireCollection", nullptr}},
                {L"Calcolatrice", {L"Calculator", L"WindowsCalculator", nullptr}},
            };
            const AliasSet* aliasSet = nullptr;
            for (const auto& set : sets) if (_wcsicmp(set.tile, t.name.c_str()) == 0) { aliasSet = &set; break; }
            if (aliasSet) {
                // First perform case-insensitive exact aliases; then package-token matching.
                for (const wchar_t* alias : aliasSet->aliases) {
                    if (!alias) break;
                    if ((app = cat.FindApp(alias))) break;
                    std::wstring needle(alias);
                    std::transform(needle.begin(), needle.end(), needle.begin(), ::towlower);
                    for (const auto& candidate : cat.Apps()) {
                        std::wstring identity = candidate.name + L" " + candidate.aumid + L" " + candidate.path;
                        std::transform(identity.begin(), identity.end(), identity.begin(), ::towlower);
                        if (identity.find(needle) != std::wstring::npos) { app = &candidate; break; }
                    }
                    if (app) break;
                }
            }
        }
        if (app && !IsUsableCatalogApp(*app)) app = nullptr;
        if (app) {
            t.path = app->path;
            t.aumid = app->aumid;
            t.hIcon = app->hIcon;
            t.appColor = GetIconAccentColor(t.hIcon);
            t.available = true;
            return true;
        }
        // Keep saved custom tiles rather than deleting them after an app refresh.
        // They are rendered with a fallback icon and are not launched until a
        // later refresh resolves the AUMID/path again.
        t.hIcon = nullptr; // the old HICON may belong to the catalog being replaced
        t.available = IsUsableTileFileTarget(t.path);
        return t.available;
    }

    // Refresh launchability/icons without deleting persisted groups or tiles.
    // Missing targets remain visible and editable, but cannot be launched until
    // a later catalog refresh resolves them again.
    void RefreshInstalledApps(const AppCatalog& cat) {
        for (auto& group : groups) {
            for (auto& tile : group.tiles)
                AttachAppDetails(tile, cat);
        }
    }

    static void AppendNumber(std::wstring& out, size_t value, wchar_t terminator) {
        out += std::to_wstring(value);
        out.push_back(terminator);
    }

    static void AppendField(std::wstring& out, const std::wstring& value) {
        AppendNumber(out, value.size(), L':');
        out += value;
    }

    static bool ReadNumber(const std::wstring& input, size_t& pos, wchar_t terminator,
                           size_t maximum, size_t& value) {
        if (pos >= input.size()) return false;
        size_t parsed = 0;
        bool haveDigit = false;
        while (pos < input.size() && input[pos] >= L'0' && input[pos] <= L'9') {
            const size_t digit = static_cast<size_t>(input[pos] - L'0');
            if (digit > maximum || parsed > (maximum - digit) / 10) return false;
            parsed = parsed * 10 + digit;
            ++pos;
            haveDigit = true;
        }
        if (!haveDigit || pos >= input.size() || input[pos] != terminator) return false;
        ++pos;
        value = parsed;
        return true;
    }

    static bool ReadField(const std::wstring& input, size_t& pos, std::wstring& value) {
        size_t length = 0;
        if (!ReadNumber(input, pos, L':', 32768, length) || length > input.size() - pos)
            return false;
        value.assign(input, pos, length);
        pos += length;
        return true;
    }

    static bool ParseBoundedInt(const std::wstring& text, int maximum, int& value) {
        if (text.empty()) return false;
        size_t parsed = 0;
        for (wchar_t ch : text) {
            if (ch < L'0' || ch > L'9') return false;
            const size_t digit = static_cast<size_t>(ch - L'0');
            if (digit > static_cast<size_t>(maximum) ||
                parsed > (static_cast<size_t>(maximum) - digit) / 10) return false;
            parsed = parsed * 10 + digit;
        }
        value = static_cast<int>(parsed);
        return true;
    }

    bool ParseV2(const std::wstring& str, const AppCatalog& cat) {
        static constexpr wchar_t kHeader[] = L"WHSM2#";
        constexpr size_t kHeaderLength = ARRAYSIZE(kHeader) - 1;
        if (str.compare(0, kHeaderLength, kHeader) != 0 || str.size() > 16 * 1024 * 1024)
            return false;

        size_t pos = kHeaderLength;
        size_t groupCount = 0;
        if (!ReadNumber(str, pos, L'#', 128, groupCount)) return false;
        std::vector<TileGroup> newGroups;
        newGroups.reserve(groupCount);
        size_t totalTiles = 0;

        for (size_t gi = 0; gi < groupCount; ++gi) {
            TileGroup group;
            if (!ReadField(str, pos, group.title)) return false;
            size_t tileCount = 0;
            if (!ReadNumber(str, pos, L'#', 4096, tileCount) ||
                tileCount > 8192 - totalTiles) return false;
            totalTiles += tileCount;
            group.tiles.reserve(tileCount);

            for (size_t ti = 0; ti < tileCount; ++ti) {
                std::wstring fields[10];
                for (auto& field : fields) {
                    if (!ReadField(str, pos, field)) return false;
                }

                int size = 0, col = 0, row = 0, live = 0;
                if (!ParseBoundedInt(fields[3], 3, size) ||
                    !ParseBoundedInt(fields[4], Metrics::BASE_COLUMNS_PER_GROUP - 1, col) ||
                    !ParseBoundedInt(fields[5], 100000, row) ||
                    !ParseBoundedInt(fields[6], 1, live)) return false;

                Tile tile;
                tile.name = std::move(fields[0]);
                tile.aumid = std::move(fields[1]);
                tile.path = std::move(fields[2]);
                tile.size = static_cast<TileSize>(size);
                tile.col = col;
                tile.row = row;
                tile.isLive = live != 0;
                tile.liveTitle = std::move(fields[7]);
                tile.liveSubtitle = std::move(fields[8]);
                tile.liveDetail = std::move(fields[9]);
                tile.available = AttachAppDetails(tile, cat);

                // Retain saved custom tiles even if their app is temporarily
                // absent. They remain removable/editable and are not launched
                // until a later catalog refresh resolves their target.
                if (!tile.name.empty() || !tile.path.empty() || !tile.aumid.empty())
                    group.tiles.push_back(std::move(tile));
            }
            newGroups.push_back(std::move(group));
        }
        if (pos != str.size()) return false;
        groups = std::move(newGroups); // an explicitly empty v2 layout is valid
        return true;
    }

    bool ParseLegacy(const std::wstring& str, const AppCatalog& cat) {
        try {
            std::vector<TileGroup> newGroups;
            size_t start = 0;
            while (start < str.size()) {
                size_t endGroup = str.find(L"||", start);
                if (endGroup == std::wstring::npos) endGroup = str.size();
                const std::wstring groupChunk = str.substr(start, endGroup - start);
                start = endGroup == str.size() ? str.size() : endGroup + 2;

                const size_t sep = groupChunk.find(L"@@");
                if (sep == std::wstring::npos) continue;
                TileGroup group;
                group.title = groupChunk.substr(0, sep);
                const std::wstring tilesChunk = groupChunk.substr(sep + 2);
                size_t tileStart = 0;
                while (tileStart < tilesChunk.size()) {
                    size_t tileEnd = tilesChunk.find(L";", tileStart);
                    if (tileEnd == std::wstring::npos) tileEnd = tilesChunk.size();
                    const std::wstring tileStr = tilesChunk.substr(tileStart, tileEnd - tileStart);
                    tileStart = tileEnd == tilesChunk.size() ? tilesChunk.size() : tileEnd + 1;

                    // The historical format has ten comma-separated fields.
                    // Split only the first nine separators so an empty final
                    // field remains present (the old parser silently lost it).
                    std::vector<std::wstring> fields;
                    size_t fieldStart = 0;
                    for (int field = 0; field < 9; ++field) {
                        const size_t comma = tileStr.find(L",", fieldStart);
                        if (comma == std::wstring::npos) break;
                        fields.push_back(tileStr.substr(fieldStart, comma - fieldStart));
                        fieldStart = comma + 1;
                    }
                    if (fields.size() == 9) fields.push_back(tileStr.substr(fieldStart));
                    if (fields.size() != 10) continue;

                    int size = 0, col = 0, row = 0, live = 0;
                    if (!ParseBoundedInt(fields[3], 3, size) ||
                        !ParseBoundedInt(fields[4], Metrics::BASE_COLUMNS_PER_GROUP - 1, col) ||
                        !ParseBoundedInt(fields[5], 100000, row) ||
                        !ParseBoundedInt(fields[6], 1, live)) continue;

                    Tile tile;
                    tile.name = std::move(fields[0]);
                    tile.aumid = std::move(fields[1]);
                    tile.path = std::move(fields[2]);
                    tile.size = static_cast<TileSize>(size);
                    tile.col = col;
                    tile.row = row;
                    tile.isLive = live != 0;
                    tile.liveTitle = std::move(fields[7]);
                    tile.liveSubtitle = std::move(fields[8]);
                    tile.liveDetail = std::move(fields[9]);
                    tile.available = AttachAppDetails(tile, cat);
                    if (!tile.name.empty() || !tile.path.empty() || !tile.aumid.empty())
                        group.tiles.push_back(std::move(tile));
                }
                if (!group.tiles.empty()) newGroups.push_back(std::move(group));
            }
            if (newGroups.empty()) return false;
            groups = std::move(newGroups);
            return true;
        } catch (...) {
            return false;
        }
    }

    std::wstring Serialize() const {
        // Length-prefixed fields avoid delimiter collisions in paths, names,
        // localized text, or custom tile content. The header also represents
        // an intentionally empty layout without falling back to defaults.
        std::wstring out = L"WHSM2#";
        AppendNumber(out, groups.size(), L'#');
        for (const auto& group : groups) {
            AppendField(out, group.title);
            AppendNumber(out, group.tiles.size(), L'#');
            for (const auto& tile : group.tiles) {
                AppendField(out, tile.name);
                AppendField(out, tile.aumid);
                AppendField(out, tile.path);
                AppendField(out, std::to_wstring(static_cast<int>(tile.size)));
                AppendField(out, std::to_wstring(tile.col));
                AppendField(out, std::to_wstring(tile.row));
                AppendField(out, tile.isLive ? L"1" : L"0");
                AppendField(out, tile.liveTitle);
                AppendField(out, tile.liveSubtitle);
                AppendField(out, tile.liveDetail);
            }
        }
        return out;
    }

    bool Deserialize(const std::wstring& str, const AppCatalog& cat) {
        if (str.empty()) return false;
        if (str.rfind(L"WHSM2#", 0) == 0) return ParseV2(str, cat);
        return ParseLegacy(str, cat);
    }

};

// ===================== ANCHORING AND POSITIONING =====================
struct StartAnchor {
    RECT startButton{};
    UINT edge = ABE_BOTTOM;
    HMONITOR monitor = nullptr;
    int method = 0; // 1=Win32 "Start" child, 2=UI Automation, 3=geometric fallback
    RECT taskbarRect{};
    HWND taskbarHwnd = nullptr;
    RECT workArea{};
};

static bool IsTaskbarClassName(const wchar_t* cls) {
    return _wcsicmp(cls, L"Shell_TrayWnd") == 0 || _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0;
}

static bool IsTaskbarWindow(HWND hwnd) {
    if (!hwnd) return false;
    wchar_t cls[64]{};
    return GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0 && IsTaskbarClassName(cls);
}

// Secondary taskbars are not reported by ABM_GETTASKBARPOS: derive the edge from
// the taskbar rectangle relative to its monitor.
static UINT DeriveTaskbarEdge(const RECT& taskbar, const RECT& monitor) {
    const LONG w = taskbar.right - taskbar.left;
    const LONG h = taskbar.bottom - taskbar.top;
    if (w >= h) return (taskbar.top - monitor.top) <= (monitor.bottom - taskbar.bottom) ? ABE_TOP : ABE_BOTTOM;
    return (taskbar.left - monitor.left) <= (monitor.right - taskbar.right) ? ABE_LEFT : ABE_RIGHT;
}

// Locates the Start button of `taskbar` (primary taskbar when null). Called on
// the UI thread only; may use UI Automation on Windows 11.
static bool GetStartAnchor(StartAnchor& out, HWND taskbar = nullptr) {
    HWND hTray = taskbar ? taskbar : FindWindowW(L"Shell_TrayWnd", nullptr);
    if (hTray && !IsWindow(hTray)) hTray = nullptr;
    out.taskbarHwnd = hTray;
    if (!hTray) {
        POINT pt{ 0, 0 };
        out.monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi{ sizeof(mi) };
        GetMonitorInfoW(out.monitor, &mi);
        out.workArea = mi.rcWork;
        out.edge = ABE_BOTTOM;
        out.taskbarRect = { mi.rcMonitor.left, mi.rcWork.bottom, mi.rcMonitor.right, mi.rcMonitor.bottom };
        out.startButton = { mi.rcMonitor.left, mi.rcWork.bottom, mi.rcMonitor.left + 48, mi.rcMonitor.bottom };
        out.method = 3;
        return false;
    }

    // 1. Taskbar rectangle and edge
    GetWindowRect(hTray, &out.taskbarRect);
    wchar_t cls[64]{};
    GetClassNameW(hTray, cls, ARRAYSIZE(cls));
    APPBARDATA abd{ sizeof(abd) };
    abd.hWnd = hTray;
    if (_wcsicmp(cls, L"Shell_TrayWnd") == 0 && SHAppBarMessage(ABM_GETTASKBARPOS, &abd)) {
        out.edge = abd.uEdge;
        out.taskbarRect = abd.rc;
    } else {
        HMONITOR mon = MonitorFromWindow(hTray, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{ sizeof(mi) };
        GetMonitorInfoW(mon, &mi);
        out.edge = DeriveTaskbarEdge(out.taskbarRect, mi.rcMonitor);
    }

    // 2. Start button rectangle
    bool foundButton = false;

    // Method A: Win32 child window (Windows 10 / classic taskbar)
    HWND hStart = FindWindowExW(hTray, nullptr, L"Start", nullptr);
    if (!hStart) {
        HWND hChild = nullptr;
        while ((hChild = FindWindowExW(hTray, hChild, nullptr, nullptr)) != nullptr) {
            wchar_t childCls[64] = {};
            GetClassNameW(hChild, childCls, ARRAYSIZE(childCls));
            if (_wcsicmp(childCls, L"Start") == 0 || _wcsicmp(childCls, L"Button") == 0) {
                hStart = hChild;
                break;
            }
        }
    }
    if (hStart && IsWindowVisible(hStart)) {
        RECT rc{};
        if (GetWindowRect(hStart, &rc) && (rc.right > rc.left) && (rc.bottom > rc.top)) {
            out.startButton = rc; out.method = 1;
            foundButton = true;
        }
    }

    // Method B: UI Automation (Windows 11 XAML taskbar)
    if (!foundButton) {
        ComPtr<IUIAutomation> uia;
        if (SUCCEEDED(CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&uia))) && uia) {
            ComPtr<IUIAutomationElement> trayElem;
            if (SUCCEEDED(uia->ElementFromHandle(hTray, &trayElem)) && trayElem) {
                VARIANT varId;
                varId.vt = VT_BSTR;
                varId.bstrVal = SysAllocString(L"StartButton");
                ComPtr<IUIAutomationCondition> cond;
                if (SUCCEEDED(uia->CreatePropertyCondition(UIA_AutomationIdPropertyId, varId, &cond)) && cond) {
                    ComPtr<IUIAutomationElement> btnElem;
                    if (SUCCEEDED(trayElem->FindFirst(TreeScope_Descendants, cond.Get(), &btnElem)) && btnElem) {
                        RECT uiaRc{};
                        if (SUCCEEDED(btnElem->get_CurrentBoundingRectangle(&uiaRc)) && (uiaRc.right > uiaRc.left)) {
                            out.startButton = uiaRc; out.method = 2;
                            foundButton = true;
                        }
                    }
                }
                SysFreeString(varId.bstrVal);
            }
        }
    }

    // Method C: geometric fallback (square at the taskbar's leading end)
    if (!foundButton) {
        out.method = 3;
        switch (out.edge) {
            case ABE_BOTTOM:
            case ABE_TOP:
                out.startButton.left = out.taskbarRect.left;
                out.startButton.top = out.taskbarRect.top;
                out.startButton.right = out.taskbarRect.left + (out.taskbarRect.bottom - out.taskbarRect.top);
                out.startButton.bottom = out.taskbarRect.bottom;
                break;
            case ABE_LEFT:
            case ABE_RIGHT:
                out.startButton.left = out.taskbarRect.left;
                out.startButton.top = out.taskbarRect.top;
                out.startButton.right = out.taskbarRect.right;
                out.startButton.bottom = out.taskbarRect.top + (out.taskbarRect.right - out.taskbarRect.left);
                break;
        }
    }

    // Monitor and work area
    out.monitor = MonitorFromRect(&out.startButton, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{ sizeof(mi) };
    GetMonitorInfoW(out.monitor, &mi);
    out.workArea = mi.rcWork;
    return true;
}

// Effective DPI of the monitor the menu will be shown on. Explorer keeps the
// system DPI it started with, so GetDeviceCaps(LOGPIXELSX) must not be used.
static UINT GetAnchorDpi(const StartAnchor& anchor) {
    UINT dpiX = 0, dpiY = 0;
    if (anchor.monitor && SUCCEEDED(GetDpiForMonitor(anchor.monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) && dpiX > 0)
        return dpiX;
    HDC screen = GetDC(nullptr);
    UINT dpi = 96;
    if (screen) {
        const int logical = GetDeviceCaps(screen, LOGPIXELSX);
        if (logical > 0) dpi = static_cast<UINT>(logical);
        ReleaseDC(nullptr, screen);
    }
    return dpi;
}

static POINT ComputeMenuOrigin(const StartAnchor& anchor, SIZE menuSize) {
    POINT pt{};
    switch (anchor.edge) {
        case ABE_BOTTOM:
            pt.x = anchor.startButton.left;
            pt.y = anchor.taskbarRect.top - menuSize.cy;
            break;
        case ABE_TOP:
            pt.x = anchor.startButton.left;
            pt.y = anchor.taskbarRect.bottom;
            break;
        case ABE_LEFT:
            pt.x = anchor.taskbarRect.right;
            pt.y = anchor.startButton.top;
            break;
        case ABE_RIGHT:
            pt.x = anchor.taskbarRect.left - menuSize.cx;
            pt.y = anchor.startButton.top;
            break;
    }

    // Clamp the origin to the monitor work area
    if (pt.x + menuSize.cx > anchor.workArea.right) {
        pt.x = anchor.workArea.right - menuSize.cx;
    }
    if (pt.x < anchor.workArea.left) {
        pt.x = anchor.workArea.left;
    }
    if (pt.y + menuSize.cy > anchor.workArea.bottom) {
        pt.y = anchor.workArea.bottom - menuSize.cy;
    }
    if (pt.y < anchor.workArea.top) {
        pt.y = anchor.workArea.top;
    }

    return pt;
}

// Command ids and localized strings for the flyout menus live in UiText and
// the IDM_* constants; the rendering is the MetroFlyout port.

// ===================== START BUTTON CACHE (shared with the hook thread) =====================
// The low-level mouse hook must decide synchronously, without COM/UIA, whether
// a click lands on a Start button. The UI thread computes the rectangles of the
// Start buttons of every taskbar and publishes them here. They are refreshed
// when the mouse enters a taskbar, when the menu is shown, and on display/work
// area changes (no periodic polling).
struct CachedStartButton {
    HWND taskbar = nullptr;
    RECT taskbarRect{};
    RECT startRect{};
    bool reliable = false; // false when the geometric fallback was used
};
static SRWLOCK g_startCacheLock = SRWLOCK_INIT;
static std::vector<CachedStartButton> g_startCache; // guarded by g_startCacheLock
static std::atomic<ULONGLONG> g_startCacheTick{ 0 };

static void RefreshStartRects(bool logIt);

// ===================== APP LAUNCH AND COMMANDS =====================
static bool LaunchApplication(const std::wstring& path, const std::wstring& aumid) {
    if (!aumid.empty()) {
        ComPtr<IApplicationActivationManager> aam;
        HRESULT hr = CoCreateInstance(CLSID_ApplicationActivationManager, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&aam));
        if (SUCCEEDED(hr) && aam) {
            DWORD pid = 0;
            hr = aam->ActivateApplication(aumid.c_str(), nullptr, AO_NONE, &pid);
            if (SUCCEEDED(hr)) return true;
        }
    }
    if (!path.empty()) {
        HINSTANCE hInst = ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        return ((INT_PTR)hInst > 32);
    }
    return false;
}

static bool LaunchAdmin(const std::wstring& path) {
    if (!path.empty()) {
        HINSTANCE hInst = ShellExecuteW(nullptr, L"runas", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        return ((INT_PTR)hInst > 32);
    }
    return false;
}

static bool OpenExplorerLocation(const std::wstring& path) {
    if (!path.empty()) {
        std::wstring param = L"/select,\"" + path + L"\"";
        HINSTANCE hInst = ShellExecuteW(nullptr, L"open", L"explorer.exe", param.c_str(), nullptr, SW_SHOWNORMAL);
        return ((INT_PTR)hInst > 32);
    }
    return false;
}

static void ExecutePowerAction(int cmd) {
    HANDLE token=nullptr; TOKEN_PRIVILEGES previous{}; DWORD previousSize=sizeof(previous);
    bool restore=false;
    if(OpenProcessToken(GetCurrentProcess(),TOKEN_ADJUST_PRIVILEGES|TOKEN_QUERY,&token)){
        TOKEN_PRIVILEGES enabled{}; enabled.PrivilegeCount=1;
        if(LookupPrivilegeValueW(nullptr,L"SeShutdownPrivilege",&enabled.Privileges[0].Luid)){
            enabled.Privileges[0].Attributes=SE_PRIVILEGE_ENABLED; SetLastError(ERROR_SUCCESS);
            if(AdjustTokenPrivileges(token,FALSE,&enabled,sizeof(previous),&previous,&previousSize)&&GetLastError()!=ERROR_NOT_ALL_ASSIGNED)restore=true;
        }
    }
    if(cmd==IDM_POWER_SLEEP||cmd==IDM_POWER_HIBERNATE){
        if(!SetSuspendState(cmd==IDM_POWER_HIBERNATE,FALSE,FALSE))Wh_Log(L"[Power] SetSuspendState failed (error=%u)",GetLastError());
    }else if(cmd==IDM_POWER_SHUTDOWN||cmd==IDM_POWER_RESTART){
        UINT flags=cmd==IDM_POWER_RESTART?EWX_REBOOT:EWX_SHUTDOWN;
        if(!ExitWindowsEx(flags,SHTDN_REASON_MAJOR_APPLICATION|SHTDN_REASON_MINOR_OTHER|SHTDN_REASON_FLAG_PLANNED))Wh_Log(L"[Power] ExitWindowsEx failed (error=%u)",GetLastError());
    }
    if(token){if(restore&&previousSize)AdjustTokenPrivileges(token,FALSE,&previous,0,nullptr,nullptr);CloseHandle(token);}
}

// Which power entries make sense on this machine (like the native menu).
// IsPwrSuspendAllowed/IsPwrHibernateAllowed (powrprof) already account for the
// supported S-states, modern standby and the presence of the hibernation file.
struct PowerMenuAvailability { bool sleep = true; bool hibernate = true; };
static PowerMenuAvailability QueryPowerMenuAvailability() {
    PowerMenuAvailability result;
    result.sleep = IsPwrSuspendAllowed() != FALSE;
    result.hibernate = IsPwrHibernateAllowed() != FALSE;
    return result;
}

// ===================== START MENU WINDOW =====================
// Owner-drawn opaque context-menu port, structurally following the supplied
// ImmersiveMenu (LoadApi/OpenMenuTheme/Begin/End/Prepare/Measure/Draw/OwnerProc/Track).
// Unlike the Start window, these popup menus are not layered and are always
// light, like the immersive Windows 8.1 menus DirectStart draws: a #F2F2F2
// background, black Segoe UI text and an #E6E6E6 highlight.
// ===================== Metro flyout menus =====================
// Port of the context menus of the "Windows 8.1 Start Screen Recreation"
// mod (windhawk.net/mods/win81-start-screen-recreation): the same window
// logic (an owned WS_POPUP with a CS_DROPSHADOW class, a modal message
// loop, a cascading submenu window with 220/350 ms timers) and the same
// render (white panel, 1 px #C8C8C8 border, Segoe UI 15 px, 34 px rows,
// 6/14 px paddings, full-accent hover with white text, #D6D6D6 separators,
// check mark and chevron glyphs). The only adaptations are the entry list
// and command ids, which come from this menu's own localized strings, and
// the accent color, which follows this mod's classicAccent setting.
namespace MetroFlyout {

struct Entry {
    std::wstring text;
    UINT cmd = 0;
    bool checked = false; // draws the \x2713 check mark at the left edge
    bool arrow = false;   // draws the \x203A chevron and opens the submenu
    bool sep = false;     // 9 px separator row
};

enum EndReason { kEndNone = 0, kEndInside, kEndOutside };
struct Result { UINT cmd = 0; EndReason reason = kEndNone; };

struct ShowParams {
    RECT anchor{};             // screen coordinates of the anchor element
    bool alignRight = false;   // true: right-align to the anchor (account and
                               // power buttons); false: open at anchor.left
    std::vector<Entry> entries;
    std::vector<Entry> subEntries; // rows of the cascading submenu
    int subParentRow = -1;         // row of `entries` that opens the submenu
};

static const wchar_t kFlyoutClass[] = L"Wh81U3StartMenuFlyout";
static const UINT_PTR kSubOpenTimer = 0xA1, kSubCloseTimer = 0xA2;
static HWND g_main = nullptr;
static HWND g_sub = nullptr;
static bool g_classRegistered = false;
static bool g_inMenu = false;
static std::vector<Entry> g_mainEntries;
static std::vector<Entry> g_subEntries;
static int g_mainHover = -1, g_subHover = -1, g_subParent = -1;
static UINT g_dpi = 96;
static COLORREF g_accent = RGB(0, 116, 203);
static UINT g_resultCmd = 0;
static EndReason g_endReason = kEndNone;
static HWND g_owner = nullptr;

static int Sc(int v) { return MulDiv(v, (int)g_dpi, 96); }
static int ItemHeight() { return Sc(34); }
static int PadY() { return Sc(6); }
static int PadX() { return Sc(14); }
static int RowHeight(const Entry& e) { return e.sep ? Sc(9) : ItemHeight(); }

static int ContentHeight(const std::vector<Entry>& v) {
    int s = PadY() * 2;
    for (const Entry& e : v) s += RowHeight(e);
    return s;
}
static int RowTop(const std::vector<Entry>& v, int idx) {
    int y = PadY();
    for (int i = 0; i < idx && i < (int)v.size(); ++i) y += RowHeight(v[i]);
    return y;
}
static const std::vector<Entry>& EntriesOf(HWND h) {
    return (h && h == g_sub) ? g_subEntries : g_mainEntries;
}
// True for the flyout windows themselves, so the Start menu can tell "the
// focus moved to my own flyout" from "the user clicked somewhere else".
static bool IsFlyoutWindow(HWND h) { return h && (h == g_main || h == g_sub); }
static int& HoverOf(HWND h) {
    return (h && h == g_sub) ? g_subHover : g_mainHover;
}

static UniqueFont MenuFont() {
    return UniqueFont(CreateFontW(-Sc(15), 0, 0, 0, FW_NORMAL, 0, 0, 0,
                                  DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0,
                                  L"Segoe UI"));
}

static int WidthOf(const std::vector<Entry>& v) {
    int maxW = Sc(220);
    ScopedDC dc(nullptr);
    if (dc.get()) {
        UniqueFont font = MenuFont();
        ScopedSelectObject sel(dc.get(), font.get());
        for (const Entry& e : v) {
            if (e.text.empty()) continue;
            SIZE sz = {};
            if (GetTextExtentPoint32W(dc.get(), e.text.c_str(),
                                      (int)e.text.size(), &sz))
                maxW = (std::max)(maxW, (int)sz.cx + PadX() * 2 + Sc(18));
        }
    }
    return (std::min)(Sc(520), maxW);
}

static bool Selectable(const std::vector<Entry>& v, int i) {
    return i >= 0 && i < (int)v.size() && !v[i].sep && !v[i].text.empty();
}

static int StepIn(const std::vector<Entry>& v, int from, int dir) {
    const int n = (int)v.size();
    if (n == 0) return -1;
    int i = (from < 0 || from >= n) ? (dir > 0 ? -1 : n) : from;
    for (int k = 0; k < n; k++) {
        i += dir;
        if (i < 0) i = n - 1;
        if (i >= n) i = 0;
        if (Selectable(v, i)) return i;
    }
    return -1;
}

static int HitTest(HWND h, int x, int y) {
    RECT rc;
    GetClientRect(h, &rc);
    if (x < 0 || x >= rc.right) return -1;
    const std::vector<Entry>& v = EntriesOf(h);
    int top = PadY();
    for (int i = 0; i < (int)v.size(); ++i) {
        int hh = RowHeight(v[i]);
        if (y >= top && y < top + hh) return Selectable(v, i) ? i : -1;
        top += hh;
    }
    return -1;
}

static void CloseSubMenu() {
    if (g_main) { KillTimer(g_main, kSubOpenTimer); KillTimer(g_main, kSubCloseTimer); }
    if (g_sub) { HWND s2 = g_sub; g_sub = nullptr; DestroyWindow(s2); }
    g_subParent = -1;
    g_subHover = -1;
}

static void Finish(HWND h, int reason, int entry) {
    if (g_endReason == kEndNone) {
        g_endReason = (EndReason)reason;
        g_resultCmd = 0;
        const std::vector<Entry>& v = EntriesOf(h);
        if (entry >= 0 && entry < (int)v.size())
            g_resultCmd = v[entry].cmd;
    }
    if (g_sub) PostMessageW(g_sub, WM_CLOSE, 0, 0);
    if (g_main) PostMessageW(g_main, WM_CLOSE, 0, 0);
    else if (h) PostMessageW(h, WM_CLOSE, 0, 0);
}

static void OpenSubMenu(int parentRow) {
    if (!g_main || g_subEntries.empty()) return;
    if (parentRow < 0 || parentRow >= (int)g_mainEntries.size()) return;
    if (!g_mainEntries[parentRow].arrow) return;
    if (g_sub && g_subParent == parentRow) return;
    CloseSubMenu();
    const int w = WidthOf(g_subEntries), hgt = ContentHeight(g_subEntries);
    RECT pr;
    GetWindowRect(g_main, &pr);
    int x = pr.right - Sc(3);
    int y = pr.top + RowTop(g_mainEntries, parentRow) - PadY();
    RECT work = { 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN) };
    POINT anchorPt = { pr.left, pr.top };
    HMONITOR mon = MonitorFromPoint(anchorPt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (mon && GetMonitorInfoW(mon, &mi)) work = mi.rcWork;
    if (x + w > work.right) x = pr.left - w + Sc(3);
    x = (std::max)((int)work.left, (std::min)(x, (int)work.right - w));
    y = (std::max)((int)work.top, (std::min)(y, (int)work.bottom - hgt));
    HWND sub = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kFlyoutClass,
                               L"", WS_POPUP, x, y, w, hgt, g_main, nullptr,
                               GetModuleHandleW(nullptr), nullptr);
    if (!sub) return;
    g_sub = sub;
    g_subParent = parentRow;
    g_subHover = -1;
    SetWindowPos(sub, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW | SWP_NOACTIVATE);
    InvalidateRect(g_main, nullptr, FALSE);
}

static void SetHover(HWND h, int idx) {
    int& hov = HoverOf(h);
    if (idx == hov) return;
    hov = idx;
    InvalidateRect(h, nullptr, FALSE);
    if (h == g_main) {
        const bool wantsSub = idx >= 0 && idx < (int)g_mainEntries.size() &&
                              g_mainEntries[idx].arrow;
        KillTimer(h, kSubCloseTimer);
        if (wantsSub) {
            if (!(g_sub && g_subParent == idx)) SetTimer(h, kSubOpenTimer, 220, nullptr);
        } else {
            KillTimer(h, kSubOpenTimer);
            if (g_sub) SetTimer(h, kSubCloseTimer, 350, nullptr);
        }
    } else if (h == g_sub && g_main) {
        KillTimer(g_main, kSubCloseTimer);
    }
}

// Same render as the Start Screen recreation mod's MenuPaint.
static void Paint(HWND h) {
    ScopedPaint dc(h);
    if (!dc.get()) return;
    RECT rc;
    GetClientRect(h, &rc);

    UniqueBrush bg(CreateSolidBrush(RGB(255, 255, 255)));
    FillRect(dc.get(), &rc, bg.get());

    UniquePen border(CreatePen(PS_SOLID, 1, RGB(200, 200, 200)));
    {
        ScopedSelectObject selPen(dc.get(), border.get());
        ScopedSelectObject selBrush(dc.get(), GetStockObject(NULL_BRUSH));
        Rectangle(dc.get(), rc.left, rc.top, rc.right, rc.bottom);
    }

    UniqueFont font = MenuFont();
    ScopedSelectObject selFont(dc.get(), font.get());
    ScopedBkMode bk(dc.get(), TRANSPARENT);

    int padY = PadY();
    int padX = PadX();

    const std::vector<Entry>& entries = EntriesOf(h);
    const int hoverIdx = HoverOf(h);
    bool anyChecked = false;
    for (const Entry& e : entries) if (e.checked) anyChecked = true;
    int rowY = padY;
    for (size_t i = 0; i < entries.size(); ++i) {
        const int rowH = RowHeight(entries[i]);
        RECT r = { 1, rowY, rc.right - 1, rowY + rowH };
        rowY += rowH;
        if (entries[i].sep) {
            RECT lr = { Sc(2), r.top + rowH / 2, rc.right - Sc(2), r.top + rowH / 2 + 1 };
            UniqueBrush lb(CreateSolidBrush(RGB(214, 214, 214)));
            FillRect(dc.get(), &lr, lb.get());
            continue;
        }
        const bool hover = ((int)i == hoverIdx) ||
            (entries[i].arrow && h == g_main && g_subParent == (int)i && g_sub);
        if (hover) {
            UniqueBrush hb(CreateSolidBrush(g_accent));
            FillRect(dc.get(), &r, hb.get());
        }
        ScopedTextColor tc(dc.get(), hover ? RGB(255, 255, 255) : RGB(32, 32, 32));
        if (entries[i].checked) {
            RECT cr = r;
            cr.left += Sc(3);
            cr.right = cr.left + Sc(20);
            DrawTextW(dc.get(), L"\x2713", -1, &cr,
                      DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
        }
        if (entries[i].arrow) {
            RECT ar = r;
            ar.right -= Sc(8);
            DrawTextW(dc.get(), L"\x203A", -1, &ar,
                      DT_SINGLELINE | DT_VCENTER | DT_RIGHT | DT_NOPREFIX);
        }
        RECT tr = r;
        tr.left += padX + (anyChecked ? Sc(17) : 0);
        tr.right -= padX;
        SIZE tsz = {};
        GetTextExtentPoint32W(dc.get(), entries[i].text.c_str(),
                              (int)entries[i].text.size(), &tsz);
        const UINT fit = (tsz.cx <= tr.right - tr.left)
            ? (DT_SINGLELINE | DT_VCENTER)
            : (DT_WORDBREAK | DT_EDITCONTROL | DT_END_ELLIPSIS);
        DrawTextW(dc.get(), entries[i].text.c_str(), -1, &tr, fit | DT_NOPREFIX);
    }
}

static void Deactivated(HWND h, HWND to) {
    if (!to || to == h) return;
    if (to == g_sub || to == g_main) return;
    // The owner window is this menu's own Start menu: clicking it keeps the
    // Start menu open; anything else ends the flyout and dismisses Start.
    Finish(h, to == g_owner ? kEndInside : kEndOutside, -1);
}

static LRESULT CALLBACK FlyoutWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    try {
        switch (msg) {
        case WM_PAINT:
            Paint(h);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEMOVE:
            SetHover(h, HitTest(h, (short)LOWORD(lp), (short)HIWORD(lp)));
            return 0;
        case WM_LBUTTONDOWN: {
            int idx = HitTest(h, (short)LOWORD(lp), (short)HIWORD(lp));
            if (idx >= 0) {
                if (h == g_main && g_mainEntries[idx].arrow) OpenSubMenu(idx);
                else Finish(h, kEndInside, idx);
            }
            return 0;
        }
        case WM_RBUTTONDOWN:
            Finish(h, kEndInside, -1);
            return 0;
        case WM_KEYDOWN: {
            const std::vector<Entry>& v = EntriesOf(h);
            int& hov = HoverOf(h);
            switch (wp) {
            case VK_ESCAPE:
                if (h == g_sub) { CloseSubMenu(); if (g_main) SetFocus(g_main); }
                else if (g_sub) CloseSubMenu();
                else Finish(h, kEndInside, -1);
                break;
            case VK_DOWN: SetHover(h, StepIn(v, hov, +1)); break;
            case VK_UP:   SetHover(h, StepIn(v, hov, -1)); break;
            case VK_HOME: SetHover(h, StepIn(v, -1, +1)); break;
            case VK_END:  SetHover(h, StepIn(v, -1, -1)); break;
            case VK_RIGHT:
                if (h == g_main && hov >= 0 && hov < (int)v.size() && v[hov].arrow) {
                    OpenSubMenu(hov);
                    if (g_sub) {
                        int first = -1;
                        for (int i2 = 0; i2 < (int)g_subEntries.size(); ++i2)
                            if (g_subEntries[i2].checked) { first = i2; break; }
                        if (first < 0) first = StepIn(g_subEntries, -1, +1);
                        SetFocus(g_sub);
                        SetHover(g_sub, first);
                    }
                }
                break;
            case VK_LEFT:
                if (h == g_sub) { CloseSubMenu(); if (g_main) SetFocus(g_main); }
                else if (g_sub) CloseSubMenu();
                break;
            case VK_RETURN:
            case VK_SPACE:
                if (hov >= 0) {
                    if (h == g_main && g_mainEntries[hov].arrow) {
                        // Same as VK_RIGHT: expand and enter the submenu.
                        OpenSubMenu(hov);
                        if (g_sub) {
                            int first = -1;
                            for (int i2 = 0; i2 < (int)g_subEntries.size(); ++i2)
                                if (g_subEntries[i2].checked) { first = i2; break; }
                            if (first < 0) first = StepIn(g_subEntries, -1, +1);
                            SetFocus(g_sub);
                            SetHover(g_sub, first);
                        }
                    } else {
                        Finish(h, kEndInside, hov);
                    }
                }
                break;
            default:
                // First-character navigation, like the HMENU menus had.
                if (wp >= 'A' && wp <= 'Z' || wp >= 'a' && wp <= 'z') {
                    wchar_t ch = (wchar_t)wp;
                    int found = -1, matches = 0;
                    for (int i = 0; i < (int)v.size(); ++i) {
                        if (!Selectable(v, i) || !v[i].text[0] ||
                            towupper(v[i].text[0]) != towupper(ch)) continue;
                        found = i;
                        if (++matches > 1) break;
                    }
                    if (matches == 1 && found >= 0) Finish(h, kEndInside, found);
                }
                break;
            }
            return 0;
        }
        case WM_TIMER:
            if (wp == kSubOpenTimer) { KillTimer(h, kSubOpenTimer); OpenSubMenu(g_mainHover); }
            else if (wp == kSubCloseTimer) { KillTimer(h, kSubCloseTimer); CloseSubMenu(); InvalidateRect(g_main, nullptr, FALSE); }
            return 0;
        case WM_SYSKEYDOWN:
            Finish(h, kEndInside, -1);
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) Deactivated(h, (HWND)lp);
            return 0;
        case WM_KILLFOCUS:
            Deactivated(h, (HWND)wp);
            return 0;
        case WM_CLOSE:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            if (g_main == h) g_main = nullptr;
            if (g_sub == h) { g_sub = nullptr; g_subParent = -1; g_subHover = -1; }
            return 0;
        }
        return DefWindowProcW(h, msg, wp, lp);
    } catch (const std::exception& e) {
        Wh_Log(L"[MetroFlyout] C++ Exception: %S", e.what());
    } catch (...) {
        Wh_Log(L"[MetroFlyout] Unknown exception caught");
    }
    return 0;
}

static bool EnsureClass() {
    if (g_classRegistered) return true;
    WNDCLASSW wc = {};
    wc.style = CS_DROPSHADOW;
    wc.lpfnWndProc = FlyoutWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kFlyoutClass;
    if (!RegisterClassW(&wc)) return false;
    g_classRegistered = true;
    return true;
}

static void UnregisterFlyoutClass() {
    if (g_classRegistered) {
        UnregisterClassW(kFlyoutClass, GetModuleHandleW(nullptr));
        g_classRegistered = false;
    }
}

// Clamps the flyout to the monitor work area, like PlaceUserMenu in the
// Start Screen recreation mod.
static void Place(int& x, int& y, int w, int hgt) {
    POINT pt = { x, y };
    RECT work = { 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN) };
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = { sizeof(mi) };
    if (mon && GetMonitorInfoW(mon, &mi)) work = mi.rcWork;
    if (x + w > work.right) x -= w;
    if (y + hgt > work.bottom) y -= hgt;
    x = (std::max)((int)work.left, (std::min)(x, (int)work.right - w));
    y = (std::max)((int)work.top, (std::min)(y, (int)work.bottom - hgt));
}

// Shows the flyout and runs its modal loop, like ShowMenuFor in the Start
// Screen recreation mod. Returns the chosen command and why the menu ended.
static Result Show(HWND owner, const ShowParams& p, UINT dpi, COLORREF accent) {
    Result res;
    if (g_inMenu || !owner || p.entries.empty()) return res;
    if (!EnsureClass()) return res;
    if (g_main) { HWND old = g_main; g_main = nullptr; DestroyWindow(old); }
    CloseSubMenu();

    g_owner = owner;
    g_dpi = (dpi >= 96 && dpi <= 480) ? dpi : 96;
    g_accent = accent;
    g_mainEntries = p.entries;
    g_subEntries = p.subEntries;
    g_subParent = p.subParentRow;

    int w = WidthOf(g_mainEntries);
    int hgt = ContentHeight(g_mainEntries);
    int x = p.alignRight ? (p.anchor.right - w) : p.anchor.left;
    int y = p.anchor.bottom + 2;
    Place(x, y, w, hgt);

    g_inMenu = true;
    g_mainHover = -1;
    g_resultCmd = 0;
    g_endReason = kEndNone;

    HWND menu = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kFlyoutClass,
                               L"", WS_POPUP, x, y, w, hgt, owner, nullptr,
                               GetModuleHandleW(nullptr), nullptr);
    if (!menu) {
        g_inMenu = false;
        return res;
    }
    g_main = menu;
    SetWindowPos(menu, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
    SetForegroundWindow(menu);
    SetFocus(menu);

    MSG msg;
    while (g_main) {
        BOOL ret = GetMessageW(&msg, nullptr, 0, 0);
        if (ret == 0) {
            PostQuitMessage((int)msg.wParam);
            break;
        }
        if (ret == -1) break;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_main) { HWND mm = g_main; g_main = nullptr; DestroyWindow(mm); }
    g_inMenu = false;

    // TrackPopupMenuEx returns the focus to the owner window when the menu
    // ends; do the same, or the Start menu stays on screen with no keyboard
    // input and its WM_KILLFOCUS auto-hide can misfire while the flyout dies.
    if (owner && IsWindow(owner) && IsWindowVisible(owner)) {
        SetForegroundWindow(owner);
        SetFocus(owner);
    }

    res.cmd = g_resultCmd;
    res.reason = g_endReason;
    return res;
}

} // namespace MetroFlyout

struct DelMenu { void operator()(HMENU h) const { if(h) DestroyMenu(h); } };
using UniqueMenu = UniqueRes<HMENU,DelMenu>;


enum class ViewMode { Normal, AllApps, Search };

enum class UiText : size_t {
    Explorer, Settings, Power, AllApps, Back, MostUsed, RecentlyAdded, SearchPrefix, SearchPlaceholder,
    DefaultUser, GroupApps, GroupLeisure, Pinned, Unpin, Resize, Small, Medium, Wide,
    Large, EnableLive, DisableLive, RunAsAdmin, OpenLocation, Open, PinToStart,
    EditAccount, Lock, SignOut, Sleep, Shutdown, Restart, Hibernate,
    TileMail, TileCalendar, TilePhotos, TileWeather, TileGrooveMusic, TileMoviesTV,
    TileCalculator, Count
};

// Translation columns follow the requested order: Italian, English, Spanish, French,
// Persian, Arabic, Portuguese, Simplified Chinese, Japanese, Polish, Russian.
static int GetUiLanguageIndex() {
    switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
        case 0x10: return 0; // Italian
        case 0x09: return 1; // English
        case 0x0A: return 2; // Spanish
        case 0x0C: return 3; // French
        case 0x29: return 4; // Persian
        case 0x01: return 5; // Arabic
        case 0x16: return 6; // Portuguese
        case 0x04: return 7; // Chinese
        case 0x11: return 8; // Japanese
        case 0x15: return 9; // Polish
        case 0x19: return 10; // Russian
        default: return 1;
    }
}

static const wchar_t* Ui(UiText text) {
    static const wchar_t* const strings[][11] = {
        {L"Esplora file",L"File Explorer",L"Explorador de archivos",L"Explorateur de fichiers",L"\u0641\u0627\u06CC\u0644 \u0627\u06A9\u0633\u067E\u0644\u0648\u0631",L"\u0645\u0633\u062A\u0643\u0634\u0641 \u0627\u0644\u0645\u0644\u0641\u0627\u062A",L"Explorador de Arquivos",L"\u6587\u4EF6\u8D44\u6E90\u7BA1\u7406\u5668",L"\u30D5\u30A1\u30A4\u30EB \u30A8\u30AF\u30B9\u30D7\u30ED\u30FC\u30E9\u30FC",L"Eksplorator plik\u00F3w",L"\u041F\u0440\u043E\u0432\u043E\u0434\u043D\u0438\u043A"},
        {L"Impostazioni",L"Settings",L"Configuraci\u00F3n",L"Param\u00E8tres",L"\u062A\u0646\u0638\u06CC\u0645\u0627\u062A",L"\u0627\u0644\u0625\u0639\u062F\u0627\u062F\u0627\u062A",L"Configura\u00E7\u00F5es",L"\u8BBE\u7F6E",L"\u8A2D\u5B9A",L"Ustawienia",L"\u041F\u0430\u0440\u0430\u043C\u0435\u0442\u0440\u044B"},
        {L"Alimentazione",L"Power",L"Inicio/apagado",L"Marche/arr\u00EAt",L"\u062A\u0648\u0627\u0646",L"\u0627\u0644\u0637\u0627\u0642\u0629",L"Ligar/desligar",L"\u7535\u6E90",L"\u96FB\u6E90",L"Zasilanie",L"\u041F\u0438\u0442\u0430\u043D\u0438\u0435"},
        {L"Tutte le app",L"All apps",L"Todas las aplicaciones",L"Toutes les applications",L"\u0647\u0645\u0647 \u0628\u0631\u0646\u0627\u0645\u0647\u200C\u0647\u0627",L"\u0643\u0644 \u0627\u0644\u062A\u0637\u0628\u064A\u0642\u0627\u062A",L"Todas as aplica\u00E7\u00F5es",L"\u6240\u6709\u5E94\u7528",L"\u3059\u3079\u3066\u306E\u30A2\u30D7\u30EA",L"Wszystkie aplikacje",L"Все приложения"},
        {L"Indietro",L"Back",L"Atr\u00E1s",L"Retour",L"\u0628\u0627\u0632\u06AF\u0634\u062A",L"\u0631\u062C\u0648\u0639",L"Voltar",L"\u8FD4\u56DE",L"\u623B\u308B",L"Wstecz",L"\u041D\u0430\u0437\u0430\u0434"},
        {L"Pi\u00F9 usate",L"Most used",L"M\u00E1s usadas",L"Les plus utilis\u00E9es",L"\u067E\u0631\u06A9\u0627\u0631\u0628\u0631\u062F\u062A\u0631\u06CC\u0646",L"\u0627\u0644\u0623\u0643\u062B\u0631 \u0627\u0633\u062A\u062E\u062F\u0627\u0645\u064B\u0627",L"Mais usadas",L"\u6700\u5E38\u7528",L"\u3088\u304F\u4F7F\u3046\u30A2\u30D7\u30EA",L"Najcz\u0119\u015Bciej u\u017Cywane",L"\u0427\u0430\u0441\u0442\u043E \u0438\u0441\u043F\u043E\u043B\u044C\u0437\u0443\u0435\u043C\u044B\u0435"},
        {L"Aggiunte di recente",L"Recently added",L"Agregadas recientemente",L"R\u00E9cemment ajout\u00E9es",L"\u0627\u0641\u0632\u0648\u062F\u0647\u200C\u0634\u062F\u0647\u200C\u0647\u0627\u06CC \u0627\u062E\u06CC\u0631",L"\u0627\u0644\u0645\u0636\u0627\u0641\u0629 \u0645\u0624\u062E\u0631\u064B\u0627",L"Adicionadas recentemente",L"\u6700\u8FD1\u6DFB\u52A0",L"\u6700\u8FD1\u8FFD\u52A0\u3057\u305F\u30A2\u30D7\u30EA",L"Ostatnio dodane",L"\u041D\u0435\u0434\u0430\u0432\u043D\u043E \u0434\u043E\u0431\u0430\u0432\u043B\u0435\u043D\u043D\u044B\u0435"},
        {L"Ricerca: ",L"Search: ",L"Buscar: ",L"Rechercher : ",L"\u062C\u0633\u062A\u062C\u0648: ",L"\u0628\u062D\u062B: ",L"Pesquisar: ",L"\u641C\u7D22: ",L"\u691C\u7D22: ",L"Szukaj: ",L"\u041F\u043E\u0438\u0441\u043A: "},
        {L"Cerca",L"Search",L"Buscar",L"Rechercher",L"\u062C\u0633\u062A\u062C\u0648",L"\u0628\u062D\u062B",L"Pesquisar",L"\u641C\u7D22",L"\u691C\u7D22",L"Szukaj",L"\u041F\u043E\u0438\u0441\u043A"},
        {L"Utente",L"User",L"Usuario",L"Utilisateur",L"\u06A9\u0627\u0631\u0628\u0631",L"\u0645\u0633\u062A\u062E\u062F\u0645",L"Usu\u00E1rio",L"\u7528\u6237",L"\u30E6\u30FC\u30B6\u30FC",L"U\u017Cytkownik",L"\u041F\u043E\u043B\u044C\u0437\u043E\u0432\u0430\u0442\u0435\u043B\u044C"},
        {L"Applicazioni",L"Apps",L"Aplicaciones",L"Applications",L"\u0628\u0631\u0646\u0627\u0645\u0647\u200C\u0647\u0627",L"\u0627\u0644\u062A\u0637\u0628\u064A\u0642\u0627\u062A",L"Aplica\u00E7\u00F5es",L"\u5E94\u7528",L"\u30A2\u30D7\u30EA",L"Aplikacje",L"\u041F\u0440\u0438\u043B\u043E\u0436\u0435\u043D\u0438\u044F"},
        {L"Tempo libero",L"Play and explore",L"Jugar y explorar",L"Divertissement",L"\u0633\u0631\u06AF\u0631\u0645\u06CC \u0648 \u06A9\u0634\u0641",L"\u0627\u0644\u0644\u0639\u0628 \u0648\u0627\u0644\u0627\u0633\u062A\u0643\u0634\u0627\u0641",L"Divers\u00E3o e descoberta",L"\u5A31\u4E50\u4E0E\u63A2\u7D22",L"\u904A\u3073\u3068\u63A2\u7D22",L"Rozrywka i odkrywanie",L"\u0418\u0433\u0440\u044B \u0438 \u043E\u0442\u043A\u0440\u044B\u0442\u0438\u044F"},
        {L"Fissati",L"Pinned",L"Ancladas",L"\u00C9pingl\u00E9es",L"\u0633\u0646\u062C\u0627\u0642\u200C\u0634\u062F\u0647",L"\u0645\u062B\u0628\u062A",L"Fixados",L"\u5DF2\u56FA\u5B9A",L"\u30D4\u30F3\u7559\u3081\u6E08\u307F",L"Przypi\u0119te",L"Закрепленные"},
        {L"Rimuovi da Start",L"Unpin from Start",L"Desanclar de Inicio",L"D\u00E9tacher de l\u2019\u00E9cran de d\u00E9marrage",L"\u0628\u0631\u062F\u0627\u0634\u062A\u0646 \u0627\u0632 \u0645\u0646\u0648\u06CC \u0634\u0631\u0648\u0639",L"\u0625\u0644\u063A\u0627\u0621 \u0627\u0644\u062A\u062B\u0628\u064A\u062A \u0645\u0646 \u0627\u0628\u062F\u0623",L"Desafixar do Iniciar",L"\u4ECE\u201C\u5F00\u59CB\u201D\u53D6\u6D88\u56FA\u5B9A",L"\u30B9\u30BF\u30FC\u30C8\u304B\u3089\u30D4\u30F3\u7559\u3081\u3092\u5916\u3059",L"Odepnij od menu Start",L"Открепить от начального экрана"},
        {L"Ridimensiona",L"Resize",L"Cambiar tama\u00F1o",L"Redimensionner",L"\u062A\u063A\u06CC\u06CC\u0631 \u0627\u0646\u062F\u0627\u0632\u0647",L"\u062A\u063A\u064A\u064A\u0631 \u0627\u0644\u062D\u062C\u0645",L"Redimensionar",L"\u8C03\u6574\u5927\u5C0F",L"\u30B5\u30A4\u30BA\u5909\u66F4",L"Zmie\u0144 rozmiar",L"Изменить размер"},
        {L"Piccola",L"Small",L"Peque\u00F1a",L"Petite",L"\u06A9\u0648\u0686\u06A9",L"\u0635\u063A\u064A\u0631",L"Pequena",L"\u5C0F",L"\u5C0F\u3055\u3044",L"Ma\u0142y",L"Маленькая"},
        {L"Media",L"Medium",L"Mediana",L"Moyenne",L"\u0645\u062A\u0648\u0633\u0637",L"\u0645\u062A\u0648\u0633\u0637",L"M\u00E9dia",L"\u4E2D",L"\u4E2D",L"\u015Aredni",L"Средняя"},
        {L"Larga",L"Wide",L"Ancha",L"Large",L"\u0639\u0631\u06CC\u0636",L"\u0639\u0631\u064A\u0636",L"Larga",L"\u5BBD",L"\u5E45\u5E83",L"Szeroki",L"Широкая"},
        {L"Grande",L"Large",L"Grande",L"Grande",L"\u0628\u0632\u0631\u06AF",L"\u0643\u0628\u064A\u0631",L"Grande",L"\u5927",L"\u5927\u304D\u3044",L"Du\u017Cy",L"Большая"},
        {L"Attiva riquadro animato",L"Turn live tile on",L"Activar icono din\u00E1mico",L"Activer la vignette dynamique",L"\u0641\u0639\u0627\u0644\u200C\u0633\u0627\u0632\u06CC \u067E\u0627\u06CC\u0647 \u0632\u0646\u062F\u0647",L"\u062A\u0641\u0639\u064A\u0644 \u0627\u0644\u0628\u0644\u0627\u0637\u0629 \u0627\u0644\u062D\u064A\u0629",L"Ativar bloco din\u00E2mico",L"\u542F\u7528\u52A8\u6001\u78C1\u8D34",L"\u30E9\u30A4\u30D6\u30BF\u30A4\u30EB\u3092\u6709\u52B9\u306B\u3059\u308B",L"W\u0142\u0105cz kafelek dynamiczny",L"Включить живую плитку"},
        {L"Disattiva riquadro animato",L"Turn live tile off",L"Desactivar icono din\u00E1mico",L"D\u00E9sactiver la vignette dynamique",L"\u063A\u06CC\u0631\u0641\u0639\u0627\u0644\u200C\u0633\u0627\u0632\u06CC \u067E\u0627\u06CC\u0647 \u0632\u0646\u062F\u0647",L"\u062A\u0639\u0637\u064A\u0644 \u0627\u0644\u0628\u0644\u0627\u0637\u0629 \u0627\u0644\u062D\u064A\u0629",L"Desativar bloco din\u00E2mico",L"\u5173\u95ED\u52A8\u6001\u78C1\u8D34",L"\u30E9\u30A4\u30D6\u30BF\u30A4\u30EB\u3092\u7121\u52B9\u306B\u3059\u308B",L"Wy\u0142\u0105cz kafelek dynamiczny",L"Выключить живую плитку"},
        {L"Esegui come amministratore",L"Run as administrator",L"Ejecutar como administrador",L"Ex\u00E9cuter en tant qu\u2019administrateur",L"\u0627\u062C\u0631\u0627 \u0628\u0647\u200C\u0639\u0646\u0648\u0627\u0646 \u0645\u062F\u06CC\u0631",L"\u062A\u0634\u063A\u064A\u0644 \u0643\u0645\u0633\u0624\u0648\u0644",L"Executar como administrador",L"\u4EE5\u7BA1\u7406\u5458\u8EAB\u4EFD\u8FD0\u884C",L"\u7BA1\u7406\u8005\u3068\u3057\u3066\u5B9F\u884C",L"Uruchom jako administrator",L"Запуск от имени администратора"},
        {L"Apri percorso file",L"Open file location",L"Abrir ubicaci\u00F3n del archivo",L"Ouvrir l\u2019emplacement du fichier",L"\u06AF\u0634\u0648\u062F\u0646 \u0645\u062D\u0644 \u0641\u0627\u06CC\u0644",L"\u0641\u062A\u062D \u0645\u0648\u0642\u0639 \u0627\u0644\u0645\u0644\u0641",L"Abrir local do ficheiro",L"\u6253\u5F00\u6587\u4EF6\u4F4D\u7F6E",L"\u30D5\u30A1\u30A4\u30EB\u306E\u5834\u6240\u3092\u958B\u304F",L"Otw\u00F3rz lokalizacj\u0119 pliku",L"Открыть расположение файла"},
        {L"Apri",L"Open",L"Abrir",L"Ouvrir",L"\u06AF\u0634\u0648\u062F\u0646",L"\u0641\u062A\u062D",L"Abrir",L"\u6253\u5F00",L"\u958B\u304F",L"Otw\u00F3rz",L"Открыть"},
        {L"Aggiungi a Start",L"Pin to Start",L"Anclar a Inicio",L"\u00C9pingler \u00E0 l\u2019\u00E9cran de d\u00E9marrage",L"\u0633\u0646\u062C\u0627\u0642\u200C\u06A9\u0631\u062F\u0646 \u0628\u0647 \u0645\u0646\u0648\u06CC \u0634\u0631\u0648\u0639",L"\u062A\u062B\u0628\u064A\u062A \u0641\u064A \u0627\u0628\u062F\u0623",L"Afixar ao Iniciar",L"\u56FA\u5B9A\u5230\u201C\u5F00\u59CB\u201D",L"\u30B9\u30BF\u30FC\u30C8\u306B\u30D4\u30F3\u7559\u3081",L"Przypnij do menu Start",L"Закрепить на начальном экране"},
        {L"Modifica impostazioni account",L"Change account settings",L"Cambiar configuración de la cuenta",L"Modifier les paramètres du compte",L"\u062A\u063A\u06CC\u06CC\u0631 \u062A\u0646\u0638\u06CC\u0645\u0627\u062A \u062D\u0633\u0627\u0628",L"\u062A\u063A\u064A\u064A\u0631 \u0625\u0639\u062F\u0627\u062F\u0627\u062A \u0627\u0644\u062D\u0633\u0627\u0628",L"Alterar definições da conta",L"\u66F4\u6539\u8D26\u6237\u8BBE\u7F6E",L"\u30A2\u30AB\u30A6\u30F3\u30C8\u8A2D\u5B9A\u306E\u5909\u66F4",L"Zmie\u0144 ustawienia konta",L"Изменить параметры учетной записи"},
        {L"Blocca",L"Lock",L"Bloquear",L"Verrouiller",L"\u0642\u0641\u0644",L"\u0642\u0641\u0644",L"Bloquear",L"\u9501\u5B9A",L"\u30ED\u30C3\u30AF",L"Zablokuj",L"Заблокировать"},
        {L"Disconnetti",L"Sign out",L"Cerrar sesión",L"Se déconnecter",L"\u062E\u0631\u0648\u062C",L"\u062A\u0633\u062C\u064A\u0644 \u0627\u0644\u062E\u0631\u0648\u062C",L"Terminar sessão",L"\u6CE8\u9500",L"\u30B5\u30A4\u30F3\u30A2\u30A6\u30C8",L"Wyloguj",L"Выйти"},
        {L"Sospendi",L"Sleep",L"Suspender",L"Mettre en veille",L"\u0627\u0633\u062A\u0646\u0628\u0627\u062A",L"\u0627\u0633\u062A\u0639\u062F\u0627\u062F",L"Suspender",L"\u7761\u7720",L"\u30B9\u30EA\u30FC\u30D7",L"U\u015Bpij",L"Спящий режим"},
        {L"Arresta il sistema",L"Shut down",L"Apagar",L"Arrêter",L"\u062E\u0627\u0645\u0648\u0634 \u06A9\u0631\u062F\u0646",L"\u0625\u064A\u0642\u0627\u0641 \u0627\u0644\u062A\u0634\u063A\u064A\u0644",L"Encerrar",L"\u5173\u673A",L"\u30B7\u30E3\u30C3\u30C8\u30C0\u30A6\u30F3",L"Zamknij system",L"Завершение работы"},
        {L"Riavvia il sistema",L"Restart",L"Reiniciar",L"Redémarrer",L"\u0628\u0627\u0632\u0646\u0634\u0627\u0646\u06CC",L"\u0625\u0639\u0627\u062F\u0629 \u0627\u0644\u062A\u0634\u063A\u064A\u0644",L"Reiniciar",L"\u91CD\u542F",L"\u518D\u8D77\u52D5",L"Uruchom ponownie",L"Перезагрузка"},
        {L"Iberna",L"Hibernate",L"Hibernar",L"Mettre en veille prolongée",L"\u0632\u0645\u0633\u062A\u0627\u0646\u06CC",L"\u0625\u0633\u0628\u0627\u062A",L"Hibernar",L"\u4F11\u7720",L"\u4F11\u6B62\u72B6\u614B",L"Hibernuj",L"Гибернация"},
        {L"Posta",L"Mail",L"Correo",L"Courrier",L"\u067E\u0633\u062A",L"\u0627\u0644\u0628\u0631\u064A\u062F",L"Correio",L"\u90AE\u4EF6",L"\u30E1\u30FC\u30EB",L"Poczta",L"Почта"},
        {L"Calendario",L"Calendar",L"Calendario",L"Calendrier",L"تقویم",L"\u0627\u0644\u062A\u0642\u0648\u064A\u0645",L"Calendário",L"\u65E5\u5386",L"\u30AB\u30EC\u30F3\u30C0\u30FC",L"Kalendarz",L"Календарь"},
        {L"Foto",L"Photos",L"Fotos",L"Photos",L"\u0639\u06A9\u0633",L"\u0627\u0644\u0635\u0648\u0631",L"Fotografias",L"\u7167\u7247",L"\u5199\u771F",L"Zdjęcia",L"Фотографии"},
        {L"Meteo",L"Weather",L"El tiempo",L"Météo",L"\u0622\u0628\u200C\u0648\u0647\u0648\u0627",L"\u0627\u0644\u0637\u0642\u0633",L"Meteorologia",L"\u5929\u6C14",L"\u5929\u6C17",L"Pogoda",L"Погода"},
        {L"Groove Musica",L"Groove Music",L"Groove Música",L"Groove Musique",L"Groove Music",L"Groove Music",L"Groove Música",L"Groove \u97F3\u4E50",L"Groove \u30DF\u30E5\u30FC\u30B8\u30C3\u30AF",L"Groove Muzyka",L"Groove Музыка"},
        {L"Film e TV",L"Movies & TV",L"Películas y TV",L"Films et TV",L"\u0641\u06CC\u0644\u0645 \u0648 \u062A\u0644\u0648\u06CC\u0632\u06CC\u0648\u0646",L"\u0627\u0644\u0623\u0641\u0644\u0627\u0645 \u0648\u0627\u0644\u062A\u0644\u0641\u0632\u064A\u0648\u0646",L"Filmes e TV",L"\u7535\u5F71\u548C\u7535\u89C6",L"\u6620\u753B\u3068\u30C6\u30EC\u30D3",L"Filmy i TV",L"Фильмы и ТВ"},
        {L"Calcolatrice",L"Calculator",L"Calculadora",L"Calculatrice",L"\u062D\u0627\u0633\u0628",L"\u0627\u0644\u062D\u0627\u0633\u0628\u0629",L"Calculadora",L"\u8BA1\u7B97\u5668",L"\u96FB\u5353",L"Kalkulator",L"Калькулятор"},
    };
    const size_t index = static_cast<size_t>(text);
    return index < _countof(strings) ? strings[index][GetUiLanguageIndex()] : L"";
}

static const wchar_t* TranslateTileCaption(const std::wstring& caption) {
    if (_wcsicmp(caption.c_str(), L"Posta") == 0) return Ui(UiText::TileMail);
    if (_wcsicmp(caption.c_str(), L"Calendario") == 0) return Ui(UiText::TileCalendar);
    if (_wcsicmp(caption.c_str(), L"Foto") == 0) return Ui(UiText::TilePhotos);
    if (_wcsicmp(caption.c_str(), L"Meteo") == 0) return Ui(UiText::TileWeather);
    if (_wcsicmp(caption.c_str(), L"Groove Musica") == 0) return Ui(UiText::TileGrooveMusic);
    if (_wcsicmp(caption.c_str(), L"Film e TV") == 0) return Ui(UiText::TileMoviesTV);
    if (_wcsicmp(caption.c_str(), L"Calcolatrice") == 0) return Ui(UiText::TileCalculator);
    return caption.c_str();
}


class StartMenuWindow {
public:
    StartMenuWindow() = default;
    ~StartMenuWindow() {
        Destroy();
        if (classRegistered_ && hInst_) {
            UnregisterClassW(kWindowClassName, hInst_);
            classRegistered_ = false;
        }
    }

    static constexpr const wchar_t* kWindowClassName = L"Win81_Update3_StartMenu_WndClass";

    // The class is registered under the mod's own module handle, so a class left
    // behind by a previous instance (same name, different module) is never
    // reused with a dangling WndProc. Registration failure fails Create().
    bool Create(HINSTANCE hInstance) {
        hInst_ = hInstance;
        WNDCLASSW wc{};
        wc.style = CS_DBLCLKS;
        wc.lpfnWndProc = WndProc;
        wc.hInstance = hInst_;
        wc.lpszClassName = kWindowClassName;
        wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
        if (!RegisterClassW(&wc)) {
            DWORD error = GetLastError();
            if (error == ERROR_CLASS_ALREADY_EXISTS) {
                // Stale registration from a previous instance of this module
                // (e.g. after a crash): drop it and register the current WndProc.
                UnregisterClassW(kWindowClassName, hInst_);
                if (RegisterClassW(&wc)) error = ERROR_SUCCESS;
                else error = GetLastError();
            }
            if (error != ERROR_SUCCESS) {
                Wh_Log(L"[StartMenu] RegisterClass failed: %u", error);
                return false;
            }
        }
        classRegistered_ = true;

        // Keep Start above ordinary applications. A per-frame window region clips
        // the moving edge so the taskbar remains visually in front during the slide.
        HWND h = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED,
            wc.lpszClassName,
            L"Windows 8.1 Start Menu",
            WS_POPUP | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
            0, 0, 100, 100,
            nullptr, nullptr, hInst_, this
        );

        if (!h) {
            Wh_Log(L"[StartMenu] CreateWindowEx failed: %u", GetLastError());
            return false;
        }

        hwnd_.reset(h);
        if (!ApplyWindowOpacity()) {
            // Do not expose a Start window if its fixed alpha could not be set.
            hwnd_.reset();
            return false;
        }
        InitFonts();
        catalog_.Refresh();
        lastCatalogScanTick_ = GetTickCount64();
        layout_.LoadDefault(catalog_);
        NormalizeTileLayout();

        const size_t savedSizeChars = Wh_GetStringValue(L"startMenuWindowSize", savedWindowSize_, ARRAYSIZE(savedWindowSize_));
        int savedWidth = 0, savedHeight = 0;
        if (savedSizeChars > 0 && savedSizeChars < ARRAYSIZE(savedWindowSize_) &&
            swscanf_s(savedWindowSize_, L"%d,%d", &savedWidth, &savedHeight) == 2 &&
            savedWidth >= 540 && savedHeight >= 420 && savedWidth <= 5000 && savedHeight <= 5000) {
            savedWidth96_ = savedWidth;
            savedHeight96_ = savedHeight;
            hasUserSized_ = true;
        }

        Wh_Log(L"[StartMenu] Window created successfully (HWND=%p)", hwnd_.get());
        return true;
    }

    void Destroy() {
        if (hwnd_) {
            StopAllAppsArrowRepeat(true);
            KillTimer(hwnd_.get(), TIMER_LIVE_FLIP);
            KillTimer(hwnd_.get(), TIMER_LIVE_TICK);
            KillTimer(hwnd_.get(), TIMER_TILE_ANIM);
            KillTimer(hwnd_.get(), TIMER_SEARCH_CARET);
            tileAnimActive_ = false;
            HWND h = hwnd_.release();
            if (h && IsWindow(h)) {
                DestroyWindow(h);
            }
        }
    }

    HWND GetHwnd() const { return hwnd_.get(); }
    bool IsVisible() const { return visible_; }

    // `taskbar` is the taskbar whose Start button was activated (nullptr = primary).
    void Toggle(HWND taskbar = nullptr) {
        if (visible_) Hide();
        else Show(taskbar);
    }

    void Show(HWND taskbar = nullptr) {
        if (!hwnd_) return;
        GUARDED(L"Show", {
            StartAnchor anchor;
            GetStartAnchor(anchor, taskbar);
            requestedTaskbar_ = anchor.taskbarHwnd;

            // Lay out at the DPI of the monitor the menu is shown on.
            const UINT targetDpi = GetAnchorDpi(anchor);
            if (targetDpi > 0) metrics_.dpi = targetDpi;
            ApplyWindowOpacity();
            InitFonts();

            // The explicit width override wins over a saved drag-resize width;
            // the saved height is kept.
            int menuW = (settings_.widthOverride > 0) ? metrics_.Scale(settings_.widthOverride)
                      : hasUserSized_ ? metrics_.Scale(savedWidth96_)
                      : metrics_.Scale(Metrics::BASE_DEFAULT_MENU_W);
            int menuH = hasUserSized_ ? metrics_.Scale(savedHeight96_)
                                      : metrics_.Scale(Metrics::BASE_DEFAULT_MENU_H);

            // Clamp to the work area without altering tile sizes (which are
            // controlled exclusively by TileSize and the context menu).
            const int maxW = (std::max)(1L, anchor.workArea.right - anchor.workArea.left);
            const int maxH = (std::max)(1L, anchor.workArea.bottom - anchor.workArea.top);
            const int minW = (std::min)(metrics_.Scale(420), maxW);
            const int minH = (std::min)(metrics_.Scale(420), maxH);
            menuW = (std::max)(minW, (std::min)(menuW, maxW));
            menuH = (std::max)(minH, (std::min)(menuH, maxH));

            SIZE sz{ menuW, menuH };
            POINT pt = ComputeMenuOrigin(anchor, sz);

            // Publish fresh Start rectangles for the hook thread, unless the
            // mouse hook just had them refreshed.
            if (GetTickCount64() - g_startCacheTick.load() > 1000) RefreshStartRects(false);
            showTick_ = GetTickCount64();
            Wh_Log(L"[StartMenu] Show: pos=(%ld,%ld) size=%dx%d anchorMethod=%d edge=%u", pt.x, pt.y, menuW, menuH, anchor.method, (unsigned)anchor.edge);
            visible_ = true;
            visibleAnchorEdge_ = anchor.edge;
            visibleTaskbarHwnd_ = anchor.taskbarHwnd;
            visibleTaskbarRect_ = anchor.taskbarRect;
            // The Update 3 menu pops in place instantly: no slide, no fade.
            wideWidthPx_ = menuW;
            programmaticResize_ = true;
            SetWindowPos(hwnd_.get(), HWND_TOPMOST, pt.x, pt.y,
                         menuW, menuH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
            UpdateTaskbarWindowRegion();
            programmaticResize_ = false;
            viewMode_ = ViewMode::Normal;
            searchQuery_.clear();
            searchAllSelected_ = false;
            KillSearchCaretTimer();
            allAppsScrollY_ = 0;
            hoverArea_ = -1;
            hoverIndex_ = -1;
            hoverGroup_ = -1;
            ResetKeyboardNavigation();

            if (settings_.liveTiles) {
                SetTimer(hwnd_.get(), TIMER_LIVE_FLIP, settings_.liveTileIntervalMs, nullptr);
            }

            BOOL fgOk = SetForegroundWindow(hwnd_.get());
            SetFocus(hwnd_.get());
            Wh_Log(L"[StartMenu] SetForegroundWindow=%d, foreground is menu=%d", fgOk ? 1 : 0, GetForegroundWindow() == hwnd_.get() ? 1 : 0);
            InvalidateRect(hwnd_.get(), nullptr, FALSE);
        })
    }

    // Blinking caret of the white search box, Win7-style: a slow timer that
    // only runs while the search view is active.
    void EnsureSearchCaretTimer() {
        if (hwnd_) SetTimer(hwnd_.get(), TIMER_SEARCH_CARET, 530, nullptr);
    }

    void KillSearchCaretTimer() {
        if (hwnd_) KillTimer(hwnd_.get(), TIMER_SEARCH_CARET);
    }

    void Hide() {
        if (!visible_ || !hwnd_) return;
        GUARDED(L"Hide", {
            StopAllAppsArrowRepeat(true);
            KillTimer(hwnd_.get(), TIMER_LIVE_FLIP);
            KillTimer(hwnd_.get(), TIMER_LIVE_TICK);
            KillSearchCaretTimer();
            // A closed menu reopens with the tiles already in place.
            SettleTileAnimations();
            visible_ = false;
            ResetKeyboardNavigation();
            // The Update 3 menu disappears instantly: no slide, no fade.
            ShowWindow(hwnd_.get(), SW_HIDE);
            ClearTaskbarWindowRegion();
            Wh_Log(L"[StartMenu] Hide");
            // Refresh the app list once the menu is out of the way: either a
            // change notification arrived while it was open, or the catalog is
            // old enough that Store apps may have been installed or removed.
            constexpr ULONGLONG kStaleCatalogMs = 15ull * 60 * 1000;
            if (catalogRefreshPending_ || GetTickCount64() - lastCatalogScanTick_ > kStaleCatalogMs)
                PostMessageW(hwnd_.get(), WM_APP_REFRESH, 0, 0);
        })
    }

    void ApplySettings(const Settings& s) {
        settings_ = s;
        // Apply a layout only on first creation (restore from storage) or when a
        // new layout was pasted into the tileLayout setting. Other settings
        // changes leave the user's current tile arrangement untouched.
        if (!settings_.tileLayout.empty() && (!layoutApplied_ || settings_.tileLayoutImportPending)) {
            if (layout_.Deserialize(settings_.tileLayout, catalog_)) {
                if (settings_.tileLayoutImportPending) {
                    Wh_Log(L"[TileLayout] imported layout from the tileLayout setting");
                    Wh_SetStringValue(L"tileLayoutImported", settings_.tileLayout.c_str());
                }
            } else {
                Wh_Log(L"[TileLayout] stored/imported layout could not be parsed; keeping current layout");
            }
        }
        layoutApplied_ = true;
        NormalizeTileLayout();
        PersistTileLayout();
        if (!settings_.liveTiles) {
            for (auto& group : layout_.groups) {
                for (auto& tile : group.tiles) {
                    tile.flipping = false;
                    tile.flipProgress = 0.0f;
                    tile.showBack = false;
                }
            }
        }
        if (hwnd_) ApplyWindowOpacity();
        if (hwnd_) {
            if (visible_ && settings_.liveTiles) {
                SetTimer(hwnd_.get(), TIMER_LIVE_FLIP, settings_.liveTileIntervalMs, nullptr);
            } else {
                KillTimer(hwnd_.get(), TIMER_LIVE_FLIP);
                KillTimer(hwnd_.get(), TIMER_LIVE_TICK);
            }
            InvalidateRect(hwnd_.get(), nullptr, FALSE);
        }
    }

    void InvalidateTileRect(int groupIndex, int tileIndex) {
        if (!hwnd_ || groupIndex < 0 || groupIndex >= static_cast<int>(layout_.groups.size())) return;
        const auto& group = layout_.groups[groupIndex];
        if (tileIndex < 0 || tileIndex >= static_cast<int>(group.tiles.size())) return;
        const int leftW = metrics_.Scale(Metrics::BASE_LEFT_COL_W);
        const int startX = leftW + metrics_.Scale(Metrics::BASE_GROUP_PAD_X);
        const int groupW = Metrics::BASE_COLUMNS_PER_GROUP * metrics_.Scale(Metrics::BASE_TILE_SMALL) +
            (Metrics::BASE_COLUMNS_PER_GROUP - 1) * metrics_.Scale(Metrics::BASE_TILE_GAP);
        const int groupGap = metrics_.Scale(Metrics::BASE_GROUP_GAP);
        const int groupX = startX + groupIndex * (groupW + groupGap);
        const int tileY = metrics_.Scale(Metrics::BASE_GROUP_PAD_Y) +
            GroupHeaderHeight(groupIndex) + metrics_.Scale(4);
        RECT rect = ComputeTileRect(groupX, tileY, group.tiles[tileIndex]);
        InvalidateRect(hwnd_.get(), &rect, FALSE);
    }

    void OnLiveTimer() {
        if (!settings_.liveTiles) return;
        size_t liveCount = 0;
        for (const auto& group : layout_.groups)
            for (const auto& tile : group.tiles)
                if (HasLocalLiveContent(tile) && !tile.flipping) ++liveCount;
        if (!liveCount) return;

        static size_t nextLiveIndex = 0;
        size_t selected = nextLiveIndex++ % liveCount;
        for (size_t gi = 0; gi < layout_.groups.size(); ++gi) {
            auto& group = layout_.groups[gi];
            for (size_t ti = 0; ti < group.tiles.size(); ++ti) {
                auto& tile = group.tiles[ti];
                if (!HasLocalLiveContent(tile) || tile.flipping) continue;
                if (selected-- == 0) {
                    tile.flipping = true;
                    tile.flipProgress = 0.0f;
                    InvalidateTileRect(static_cast<int>(gi), static_cast<int>(ti));
                    SetTimer(hwnd_.get(), TIMER_LIVE_TICK, 25, nullptr);
                    return;
                }
            }
        }
    }

    void OnTick() {
        bool stillFlipping = false;
        for (size_t gi = 0; gi < layout_.groups.size(); ++gi) {
            auto& group = layout_.groups[gi];
            for (size_t ti = 0; ti < group.tiles.size(); ++ti) {
                auto& tile = group.tiles[ti];
                if (!tile.flipping) continue;
                tile.flipProgress += 0.06f;
                if (tile.flipProgress >= 1.0f) {
                    tile.flipProgress = 0.0f;
                    tile.flipping = false;
                    tile.showBack = !tile.showBack;
                } else {
                    stillFlipping = true;
                }
                InvalidateTileRect(static_cast<int>(gi), static_cast<int>(ti));
            }
        }
        if (!stillFlipping) KillTimer(hwnd_.get(), TIMER_LIVE_TICK);
    }

    void PersistWindowSize() {
        if (!hasUserSized_) return;
        wchar_t value[64]{};
        swprintf_s(value, L"%d,%d", savedWidth96_, savedHeight96_);
        if (!Wh_SetStringValue(L"startMenuWindowSize", value))
            Wh_Log(L"[StartMenu] failed to persist custom window size");
    }

    // Full rescan of the app catalog (Programs folders + AppsFolder). Launch
    // counts come from storage and expanded folders are preserved by the catalog.
    void RefreshCatalog() {
        catalogRefreshPending_ = false;
        lastCatalogScanTick_ = GetTickCount64();
        if (g_iconBitmapCache) g_iconBitmapCache->clear();
        catalog_.Refresh();
        layout_.RefreshInstalledApps(catalog_);
        allAppsRowsDirty_ = true; // cached rows point into the replaced catalog
        searchResults_.clear();
        if (!searchQuery_.empty()) FilterSearch();
        // Row and tile indices held by the keyboard focus refer to the catalog
        // that has just been replaced.
        ClearKeyboardFocus();
        keyboardTileGroup_ = -1;
        keyboardTileIndex_ = -1;
        if (hwnd_) InvalidateRect(hwnd_.get(), nullptr, FALSE);
    }

    void PersistTileLayout() {
        const std::wstring serialized = layout_.Serialize();
        if (!Wh_SetStringValue(L"startMenuLayout", serialized.c_str()))
            Wh_Log(L"[TileLayout] failed to save layout to Windhawk mod storage");
    }

    const AppEntry* GetListAppByIndex(int index) const {
        if (index < 0) return nullptr;
        const ViewMode view = EffectiveViewMode();
        if (view == ViewMode::Normal) {
            const int frequent = static_cast<int>(catalog_.MostUsed().size());
            if (index < frequent) return &catalog_.MostUsed()[index];
            const int recent = index - frequent;
            return recent >= 0 && recent < static_cast<int>(catalog_.RecentlyAdded().size())
                ? &catalog_.RecentlyAdded()[recent] : nullptr;
        }
        if (view == ViewMode::Search)
            return index < static_cast<int>(searchResults_.size()) ? &searchResults_[index] : nullptr;
        if (view == ViewMode::AllApps) return FindAllAppsAppByIndex(index);
        return nullptr;
    }

    static void GetTileFootprint(TileSize size, int& columns, int& rows) {
        // The Update 3 grid is built from 56 px small cells with an 8 px
        // gutter, the way the Start screen flows tiles: medium tiles span
        // 2x2 cells, wide 4x2 and large 4x4, so a wide or large tile fills
        // the whole group exactly like on the leaked RT Update 3 menu.
        switch (size) {
            case TileSize::Small:  columns = 1; rows = 1; break;
            case TileSize::Medium: columns = 2; rows = 2; break;
            case TileSize::Wide:   columns = 4; rows = 2; break;
            default:               columns = 4; rows = 4; break; // Large
        }
    }

    bool IsTilePlacementFree(int groupIndex, int exceptTile, int col, int row,
                             TileSize size, bool onlyPriorTiles = false) const {
        if (groupIndex < 0 || groupIndex >= static_cast<int>(layout_.groups.size()) || row < 0)
            return false;
        int candidateW = 1, candidateH = 1;
        GetTileFootprint(size, candidateW, candidateH);
        if (col < 0 || col + candidateW > Metrics::BASE_COLUMNS_PER_GROUP) return false;
        const auto& tiles = layout_.groups[groupIndex].tiles;
        for (size_t i = 0; i < tiles.size(); ++i) {
            if (static_cast<int>(i) == exceptTile || (onlyPriorTiles && static_cast<int>(i) >= exceptTile))
                continue;
            const Tile& other = tiles[i];
            int otherW = 1, otherH = 1;
            GetTileFootprint(other.size, otherW, otherH);
            if (col < other.col + otherW && other.col < col + candidateW &&
                row < other.row + otherH && other.row < row + candidateH)
                return false;
        }
        return true;
    }

    bool FindTilePlacement(int groupIndex, int exceptTile, int preferredCol, int preferredRow,
                           TileSize size, bool onlyPriorTiles, int& resultCol, int& resultRow) const {
        int tileW = 1, tileH = 1;
        GetTileFootprint(size, tileW, tileH);
        const int lastCol = Metrics::BASE_COLUMNS_PER_GROUP - tileW;
        if (lastCol < 0) return false;
        preferredCol = std::max(0, std::min(lastCol, preferredCol));
        preferredRow = std::max(0, std::min(100000 - tileH + 1, preferredRow));
        for (int row = preferredRow; row <= 100000 - tileH + 1; ++row) {
            for (int delta = 0; delta <= lastCol; ++delta) {
                const int left = preferredCol - delta;
                if (left >= 0 && IsTilePlacementFree(groupIndex, exceptTile, left, row, size, onlyPriorTiles)) {
                    resultCol = left; resultRow = row; return true;
                }
                const int right = preferredCol + delta;
                if (delta && right <= lastCol &&
                    IsTilePlacementFree(groupIndex, exceptTile, right, row, size, onlyPriorTiles)) {
                    resultCol = right; resultRow = row; return true;
                }
            }
        }
        return false;
    }

    bool ApplyDraggedTilePlacement(int groupIndex, int movingIndex, int wantedCol, int wantedRow) {
        if (groupIndex < 0 || groupIndex >= static_cast<int>(layout_.groups.size())) return false;
        auto& tiles = layout_.groups[groupIndex].tiles;
        if (movingIndex < 0 || movingIndex >= static_cast<int>(tiles.size()) ||
            dragOriginalTilePositions_.size() != tiles.size()) return false;

        auto restoreOriginalPositions = [&]() {
            for (size_t i = 0; i < tiles.size(); ++i) {
                tiles[i].col = dragOriginalTilePositions_[i].x;
                tiles[i].row = dragOriginalTilePositions_[i].y;
            }
        };
        restoreOriginalPositions();

        int movingW = 1, movingH = 1;
        GetTileFootprint(tiles[movingIndex].size, movingW, movingH);
        wantedCol = std::max(0, std::min(Metrics::BASE_COLUMNS_PER_GROUP - movingW, wantedCol));
        wantedRow = std::max(0, std::min(100000 - movingH + 1, wantedRow));
        tiles[movingIndex].col = wantedCol;
        tiles[movingIndex].row = wantedRow;

        std::vector<int> displaced;
        for (int i = 0; i < static_cast<int>(tiles.size()); ++i) {
            if (i == movingIndex) continue;
            int otherW = 1, otherH = 1;
            GetTileFootprint(tiles[i].size, otherW, otherH);
            const bool overlaps = wantedCol < tiles[i].col + otherW &&
                tiles[i].col < wantedCol + movingW &&
                wantedRow < tiles[i].row + otherH &&
                tiles[i].row < wantedRow + movingH;
            if (overlaps) displaced.push_back(i);
        }

        // Park only the colliding neighbors beyond the legal grid while finding
        // new cells; the search range ends at row 100000, so these sentinels can
        // never be selected or collide with a valid tile.
        for (int i : displaced) tiles[i].row = 200000 + i;
        for (int i : displaced) {
            int newCol = 0, newRow = 0;
            const POINT original = dragOriginalTilePositions_[i];
            if (!FindTilePlacement(groupIndex, i, original.x, original.y,
                                   tiles[i].size, false, newCol, newRow)) {
                restoreOriginalPositions();
                return false;
            }
            tiles[i].col = newCol;
            tiles[i].row = newRow;
        }
        return true;
    }

    // ---- Tile movement animations -----------------------------------------

    static int TileAnimOffset(float value) {
        return static_cast<int>(value >= 0.0f ? value + 0.5f : value - 0.5f);
    }

    bool IsTileLifted(int groupIndex, int tileIndex) const {
        return tileDragging_ && groupIndex >= 0 && tileIndex >= 0 &&
               groupIndex == dragGroup_ && tileIndex == dragTile_;
    }

    // Rectangle the tile is painted at: its slot shifted by the running glide,
    // or the position under the pointer while the tile is being dragged.
    bool GetTileDrawRect(int groupIndex, int tileIndex, RECT& out) const {
        if (!GetTileClientRect(groupIndex, tileIndex, out)) return false;
        if (IsTileLifted(groupIndex, tileIndex)) {
            const LONG width = out.right - out.left;
            const LONG height = out.bottom - out.top;
            out.left = dragPointer_.x - dragTileGrabOffset_.x;
            out.top = dragPointer_.y - dragTileGrabOffset_.y;
            out.right = out.left + width;
            out.bottom = out.top + height;
            ClampTileToGrid(out);
            return true;
        }
        const Tile& tile = layout_.groups[groupIndex].tiles[tileIndex];
        OffsetRect(&out, TileAnimOffset(tile.animOffsetX), TileAnimOffset(tile.animOffsetY));
        return true;
    }

    // Keeps the dragged tile inside the tile area, whatever the pointer does:
    // it can never cover the app list or the group titles, and it cannot leave
    // the menu when the pointer is dragged outside the window.
    void ClampTileToGrid(RECT& rect) const {
        RECT client{};
        if (!hwnd_ || !GetClientRect(hwnd_.get(), &client)) return;
        const int width = static_cast<int>(rect.right - rect.left);
        const int height = static_cast<int>(rect.bottom - rect.top);
        if (width <= 0 || height <= 0) return;
        // The lifted tile is painted slightly larger than its slot, so that
        // growth is kept inside the grid as well.
        const int grow = static_cast<int>((TILE_DRAG_SCALE - 1.0f) * std::max(width, height) / 2.0f) + 1;
        const int minLeft = metrics_.Scale(Metrics::BASE_LEFT_COL_W) +
                            metrics_.Scale(Metrics::BASE_GROUP_PAD_X) + grow;
        const int minTop = metrics_.Scale(Metrics::BASE_GROUP_PAD_Y) +
                           metrics_.Scale(Metrics::BASE_GROUP_HEADER_H) + metrics_.Scale(4) + grow;
        const int maxLeft = std::max(minLeft, static_cast<int>(client.right) -
                                     metrics_.Scale(Metrics::BASE_GROUP_PAD_X) - grow - width);
        const int maxTop = std::max(minTop, static_cast<int>(client.bottom) -
                                    metrics_.Scale(Metrics::BASE_GROUP_PAD_Y) - grow - height);
        const int left = std::max(minLeft, std::min(maxLeft, static_cast<int>(rect.left)));
        const int top = std::max(minTop, std::min(maxTop, static_cast<int>(rect.top)));
        rect.left = left;
        rect.top = top;
        rect.right = left + width;
        rect.bottom = top + height;
    }

    // Where a group's tiles are painted right now. The result is handed to
    // StartTileGlide once the layout has changed.
    std::vector<POINT> CaptureTileRenderPositions(int groupIndex) const {
        std::vector<POINT> positions;
        if (groupIndex < 0 || groupIndex >= static_cast<int>(layout_.groups.size())) return positions;
        const auto& tiles = layout_.groups[groupIndex].tiles;
        positions.reserve(tiles.size());
        for (int i = 0; i < static_cast<int>(tiles.size()); ++i) {
            RECT rect{};
            if (!GetTileDrawRect(groupIndex, i, rect)) rect = RECT{};
            positions.push_back(POINT{rect.left, rect.top});
        }
        return positions;
    }

    // Turns a layout change into a movement: every tile keeps the position it
    // was painted at and eases from there into its new slot.
    void StartTileGlide(int groupIndex, const std::vector<POINT>& before) {
        if (groupIndex < 0 || groupIndex >= static_cast<int>(layout_.groups.size())) return;
        auto& tiles = layout_.groups[groupIndex].tiles;
        if (before.size() != tiles.size()) return;
        bool moved = false;
        for (size_t i = 0; i < tiles.size(); ++i) {
            // A lifted tile follows the pointer, so it is never glided.
            if (IsTileLifted(groupIndex, static_cast<int>(i))) {
                tiles[i].animOffsetX = 0.0f;
                tiles[i].animOffsetY = 0.0f;
                continue;
            }
            RECT slot{};
            if (!GetTileClientRect(groupIndex, static_cast<int>(i), slot)) continue;
            const float dx = static_cast<float>(before[i].x - slot.left);
            const float dy = static_cast<float>(before[i].y - slot.top);
            if (fabsf(dx) < TILE_ANIM_SETTLE_PX && fabsf(dy) < TILE_ANIM_SETTLE_PX) continue;
            tiles[i].animOffsetX = dx;
            tiles[i].animOffsetY = dy;
            moved = true;
        }
        if (moved) EnsureTileAnimationTimer();
    }

    void EnsureTileAnimationTimer() {
        if (!hwnd_ || tileAnimActive_) return;
        tileAnimLastTick_ = GetTickCount64();
        if (!SetTimer(hwnd_.get(), TIMER_TILE_ANIM, TILE_ANIM_INTERVAL_MS, nullptr)) {
            Wh_Log(L"[TileAnim] timer unavailable (%u): tiles move without animation", GetLastError());
            SettleTileAnimations();
            InvalidateRect(hwnd_.get(), nullptr, FALSE);
            return;
        }
        tileAnimActive_ = true;
    }

    void StopTileAnimationTimer() {
        if (hwnd_ && tileAnimActive_) KillTimer(hwnd_.get(), TIMER_TILE_ANIM);
        tileAnimActive_ = false;
    }

    // Drops every animation to its final state: used when the menu closes and
    // whenever the timer cannot be created.
    void SettleTileAnimations() {
        for (auto& group : layout_.groups) {
            for (auto& tile : group.tiles) {
                tile.animOffsetX = 0.0f;
                tile.animOffsetY = 0.0f;
                tile.animScale = 1.0f;
                tile.flipping = false;
                tile.flipProgress = 0.0f;
            }
        }
        StopTileAnimationTimer();
    }

    // Scale the tile is easing towards: reduced while pressed, enlarged while
    // lifted by a drag, otherwise its natural size.
    float WantedTileScale(int groupIndex, int tileIndex) const {
        if (IsTileLifted(groupIndex, tileIndex)) return TILE_DRAG_SCALE;
        if (tileDragCandidate_ && !tileDragging_ &&
            groupIndex == dragGroup_ && tileIndex == dragTile_) return TILE_PRESSED_SCALE;
        return 1.0f;
    }

    // One animation frame: advances offsets and scales, then repaints only the
    // rectangles that actually changed.
    void OnTileAnimationTick() {
        const ULONGLONG now = GetTickCount64();
        const ULONGLONG elapsed = now > tileAnimLastTick_ ? now - tileAnimLastTick_ : 0;
        tileAnimLastTick_ = now;
        // The step is clamped so that a stalled UI thread cannot make the tiles
        // jump across the grid in a single frame.
        const float dt = std::min(0.05f, std::max(0.001f, static_cast<float>(elapsed) / 1000.0f));
        const float glide = 1.0f - expf(-dt * TILE_ANIM_GLIDE_RATE);
        const float scaleStep = std::min(1.0f, dt * TILE_ANIM_SCALE_RATE);

        bool animating = false;
        bool dirty = false;
        RECT dirtyRect{};
        const auto addDirty = [&dirty, &dirtyRect](const RECT& rect) {
            if (!dirty) {
                dirtyRect = rect;
                dirty = true;
                return;
            }
            RECT merged{};
            if (UnionRect(&merged, &dirtyRect, &rect)) dirtyRect = merged;
        };

        for (int gi = 0; gi < static_cast<int>(layout_.groups.size()); ++gi) {
            auto& tiles = layout_.groups[gi].tiles;
            for (int ti = 0; ti < static_cast<int>(tiles.size()); ++ti) {
                Tile& tile = tiles[ti];
                const bool lifted = IsTileLifted(gi, ti);
                const float wantedScale = WantedTileScale(gi, ti);
                const bool glidePending = !lifted &&
                    (tile.animOffsetX != 0.0f || tile.animOffsetY != 0.0f);
                const bool scalePending = fabsf(tile.animScale - wantedScale) > TILE_ANIM_SETTLE_SCALE;
                if (!glidePending && !scalePending) continue;

                RECT before{};
                const bool hadBefore = GetTileDrawRect(gi, ti, before);
                if (glidePending) {
                    if (fabsf(tile.animOffsetX) < TILE_ANIM_SETTLE_PX &&
                        fabsf(tile.animOffsetY) < TILE_ANIM_SETTLE_PX) {
                        tile.animOffsetX = 0.0f;
                        tile.animOffsetY = 0.0f;
                    } else {
                        tile.animOffsetX -= tile.animOffsetX * glide;
                        tile.animOffsetY -= tile.animOffsetY * glide;
                        animating = true;
                    }
                }
                if (scalePending) {
                    tile.animScale += (wantedScale - tile.animScale) * scaleStep;
                    if (fabsf(tile.animScale - wantedScale) <= TILE_ANIM_SETTLE_SCALE)
                        tile.animScale = wantedScale;
                    else
                        animating = true;
                }
                if (hadBefore) addDirty(before);
                RECT after{};
                if (GetTileDrawRect(gi, ti, after)) addDirty(after);
            }
        }

        if (dirty && hwnd_) {
            // The scale makes a tile slightly larger than its slot.
            InflateRect(&dirtyRect, metrics_.Scale(8), metrics_.Scale(8));
            InvalidateRect(hwnd_.get(), &dirtyRect, FALSE);
        }
        // While a tile is lifted the timer stays alive: the pointer can start a
        // new glide at any moment. Otherwise it stops as soon as everything has
        // settled and is restarted on demand.
        if (!animating && !tileDragging_) StopTileAnimationTimer();
    }

    void NormalizeTileLayout() {
        // Indices must stay stable while a tile is being dragged, so the
        // duplicate cleanup is skipped until the drag is over.
        bool changed = !tileDragCandidate_ && RemoveDuplicateTiles();
        for (size_t gi = 0; gi < layout_.groups.size(); ++gi) {
            auto& tiles = layout_.groups[gi].tiles;
            for (size_t ti = 0; ti < tiles.size(); ++ti) {
                auto& tile = tiles[ti];
                int tileW = 1, tileH = 1;
                GetTileFootprint(tile.size, tileW, tileH);
                const int wantedCol = std::max(0, std::min(Metrics::BASE_COLUMNS_PER_GROUP - tileW, tile.col));
                const int wantedRow = std::max(0, std::min(100000 - tileH + 1, tile.row));
                int placedCol = wantedCol, placedRow = wantedRow;
                if (IsTilePlacementFree(static_cast<int>(gi), static_cast<int>(ti),
                                        wantedCol, wantedRow, tile.size, true)) {
                    if (tile.col != wantedCol || tile.row != wantedRow) changed = true;
                    tile.col = wantedCol; tile.row = wantedRow;
                    continue;
                }
                if (FindTilePlacement(static_cast<int>(gi), static_cast<int>(ti), wantedCol,
                                      wantedRow, tile.size, true, placedCol, placedRow)) {
                    tile.col = placedCol; tile.row = placedRow; changed = true;
                    Wh_Log(L"[TileLayout] moved overlapping/out-of-bounds tile to free grid cell (group=%u, tile=%u)",
                           static_cast<unsigned>(gi), static_cast<unsigned>(ti));
                }
            }
        }
        if (changed) PersistTileLayout();
    }

    // Two tiles are the same application when they start the same target: the
    // AUMID is compared first, the shortcut path when either side has none.
    static bool SameTileTarget(const std::wstring& pathA, const std::wstring& aumidA,
                               const std::wstring& pathB, const std::wstring& aumidB) {
        if (!aumidA.empty() && !aumidB.empty())
            return _wcsicmp(aumidA.c_str(), aumidB.c_str()) == 0;
        if (!pathA.empty() && !pathB.empty())
            return _wcsicmp(pathA.c_str(), pathB.c_str()) == 0;
        return false;
    }

    bool FindPinnedTile(const std::wstring& path, const std::wstring& aumid,
                        int& groupOut, int& tileOut) const {
        for (size_t gi = 0; gi < layout_.groups.size(); ++gi) {
            const auto& tiles = layout_.groups[gi].tiles;
            for (size_t ti = 0; ti < tiles.size(); ++ti) {
                if (SameTileTarget(path, aumid, tiles[ti].path, tiles[ti].aumid)) {
                    groupOut = static_cast<int>(gi);
                    tileOut = static_cast<int>(ti);
                    return true;
                }
            }
        }
        return false;
    }

    // A layout saved by an earlier build can hold the same application twice;
    // only the first tile of each application is kept.
    bool RemoveDuplicateTiles() {
        bool removed = false;
        for (size_t gi = 0; gi < layout_.groups.size(); ++gi) {
            auto& tiles = layout_.groups[gi].tiles;
            for (size_t ti = 0; ti < tiles.size();) {
                int firstGroup = -1, firstTile = -1;
                if (FindPinnedTile(tiles[ti].path, tiles[ti].aumid, firstGroup, firstTile) &&
                    (firstGroup != static_cast<int>(gi) || firstTile != static_cast<int>(ti))) {
                    Wh_Log(L"[TileLayout] duplicate tile '%s' removed (already pinned in group %d)",
                           tiles[ti].name.c_str(), firstGroup);
                    tiles.erase(tiles.begin() + ti);
                    removed = true;
                    continue;
                }
                ++ti;
            }
        }
        return removed;
    }

    bool PinAppInGroup(const AppEntry& app, int groupIndex, int wantedCol, int wantedRow) {
        if (!IsUsableCatalogApp(app) || groupIndex < 0 ||
            groupIndex >= static_cast<int>(layout_.groups.size())) return false;

        // An application is pinned only once: a second pin would create two
        // tiles starting the same target, so the existing one is kept.
        int pinnedGroup = -1, pinnedTile = -1;
        if (FindPinnedTile(app.path, app.aumid, pinnedGroup, pinnedTile)) {
            Wh_Log(L"[TileLayout] '%s' is already pinned (group %d, tile %d); no duplicate added",
                   app.name.c_str(), pinnedGroup, pinnedTile);
            InvalidateTileRect(pinnedGroup, pinnedTile);
            return true;
        }
        auto& tiles = layout_.groups[groupIndex].tiles;
        wantedCol = std::max(0, std::min(Metrics::BASE_COLUMNS_PER_GROUP - 1, wantedCol));
        wantedRow = std::max(0, std::min(100000, wantedRow));

        auto cellFree = [&tiles](int col, int row) {
            for (const auto& existing : tiles) {
                const int existingW = (existing.size == TileSize::Wide || existing.size == TileSize::Large) ? 2 : 1;
                const int existingH = existing.size == TileSize::Large ? 2 : 1;
                if (col < existing.col + existingW && col + 1 > existing.col &&
                    row < existing.row + existingH && row + 1 > existing.row) return false;
            }
            return true;
        };
        int chosenCol = -1, chosenRow = -1;
        for (int distance = 0; distance < 64 && chosenCol < 0; ++distance) {
            const int firstRow = std::max(0, wantedRow - distance);
            const int lastRow = std::min(100000, wantedRow + distance);
            for (int row = firstRow; row <= lastRow && chosenCol < 0; ++row) {
                for (int col = 0; col < Metrics::BASE_COLUMNS_PER_GROUP; ++col) {
                    if (std::abs(col - wantedCol) + std::abs(row - wantedRow) == distance && cellFree(col, row)) {
                        chosenCol = col; chosenRow = row; break;
                    }
                }
            }
        }
        if (chosenCol < 0) return false;

        Tile tile;
        tile.name = app.name;
        tile.path = app.path;
        tile.aumid = app.aumid;
        tile.hIcon = app.hIcon;
        tile.appColor = GetIconAccentColor(app.hIcon);
        tile.size = TileSize::Medium;
        tile.col = chosenCol;
        tile.row = chosenRow;
        tile.available = true;
        tiles.push_back(std::move(tile));
        PersistTileLayout();
        InvalidateTileRect(groupIndex, static_cast<int>(tiles.size()) - 1);
        return true;
    }

    bool PinAppAtPoint(const AppEntry& app, POINT point) {
        if (!IsUsableCatalogApp(app) || point.x < metrics_.Scale(Metrics::BASE_LEFT_COL_W)) return false;
        if (layout_.groups.empty()) {
            TileGroup group;
            group.title = L"Applicazioni";
            layout_.groups.push_back(std::move(group));
        }
        const int leftW = metrics_.Scale(Metrics::BASE_LEFT_COL_W);
        const int groupStartX = leftW + metrics_.Scale(Metrics::BASE_GROUP_PAD_X);
        const int cellW = metrics_.Scale(Metrics::BASE_TILE_SMALL) + metrics_.Scale(Metrics::BASE_TILE_GAP);
        const int groupW = Metrics::BASE_COLUMNS_PER_GROUP * metrics_.Scale(Metrics::BASE_TILE_SMALL) +
            (Metrics::BASE_COLUMNS_PER_GROUP - 1) * metrics_.Scale(Metrics::BASE_TILE_GAP);
        const int groupStep = groupW + metrics_.Scale(Metrics::BASE_GROUP_GAP);
        const int offsetX = point.x - groupStartX;
        const int groupIndex = offsetX >= 0 ? offsetX / std::max(1, groupStep) : -1;
        if (groupIndex < 0 || groupIndex >= static_cast<int>(layout_.groups.size()) ||
            offsetX % std::max(1, groupStep) >= groupW) return false;

        const int tileStartY = metrics_.Scale(Metrics::BASE_GROUP_PAD_Y) +
            GroupHeaderHeight(groupIndex) + metrics_.Scale(4);
        if (point.y < tileStartY) return false;
        const int pointX = static_cast<int>(point.x);
        const int pointY = static_cast<int>(point.y);
        const int wantedCol = std::max(0, std::min(Metrics::BASE_COLUMNS_PER_GROUP - 1,
            (pointX - (groupStartX + groupIndex * groupStep)) / std::max(1, cellW)));
        const int wantedRow = std::max(0, (pointY - tileStartY) / std::max(1, cellW));
        return PinAppInGroup(app, groupIndex, wantedCol, wantedRow);
    }

private:
    HINSTANCE hInst_ = nullptr;
    UniqueHwnd hwnd_;
    UniqueMemDC renderDc_;
    UniqueBitmap renderBitmap_;
    int renderBufferWidth_ = 0;
    int renderBufferHeight_ = 0;
    Metrics metrics_;
    Settings settings_;
    AppCatalog catalog_;
    TileLayout layout_;
    enum class PendingContext { None, Tile, App, User, Power };
    PendingContext pendingContext_ = PendingContext::None;
    int pendingGroup_ = -1;
    int pendingTile_ = -1;
    std::wstring pendingAppName_;
    std::wstring pendingAppPath_;
    std::wstring pendingAppAumid_;
    std::wstring accountDisplayName_; // cached; resolved off the UI thread

    bool visible_ = false;
    bool programmaticResize_ = false;
    bool customResizeActive_ = false;
    bool customResizeTop_ = false;
    bool customResizeRight_ = false;
    POINT customResizeStartPoint_{};
    RECT customResizeStartRect_{};
    bool hasUserSized_ = false;
    bool classRegistered_ = false;
    bool layoutApplied_ = false;      // stored/imported layout applied once per window
    bool catalogRefreshPending_ = false; // refresh requested while the menu was open
    ULONGLONG lastCatalogScanTick_ = 0;
    HWND requestedTaskbar_ = nullptr; // taskbar whose Start button was clicked (0 = primary)
    int savedWidth96_ = Metrics::BASE_DEFAULT_MENU_W;
    int savedHeight96_ = Metrics::BASE_DEFAULT_MENU_H;
    wchar_t savedWindowSize_[64]{};
    ULONGLONG showTick_ = 0;
    UINT visibleAnchorEdge_ = ABE_BOTTOM;
    HWND visibleTaskbarHwnd_ = nullptr;
    RECT visibleTaskbarRect_{};
    bool taskbarClipActive_ = false;
    // Width of the wide (tiles) state, restored when leaving the All-apps view.
    int wideWidthPx_ = 0;

    ViewMode viewMode_ = ViewMode::Normal;
    std::wstring searchQuery_;
    bool searchAllSelected_ = false;
    RECT dragPreviewRect_{};
    POINT dragPreviewPoint_{};
    std::vector<AppEntry> searchResults_;

    int mainListScrollY_ = 0;
    int totalMainListH_ = 0;
    bool mainListScrollDragging_ = false;
    int allAppsScrollY_ = 0;
    int totalAllAppsH_ = 0;
    bool allAppsScrollDragging_ = false;
    bool allAppsScrollArrowPressed_ = false;
    int allAppsScrollRepeatDirection_ = 0;
    int scrollDragTrackTop_ = 0;
    int scrollDragTrackHeight_ = 0;
    int scrollDragThumbHeight_ = 0;
    int scrollDragThumbOffset_ = 0;
    int scrollDragMaxScroll_ = 0;

    int hoverArea_ = -1;  // 0=User, 1=Places, 2=AppList, 3=Tile, 4=GroupHeader
    int hoverIndex_ = -1;
    int hoverGroup_ = -1;

    // Keyboard navigation. The focused element is stored in the hover fields
    // above, so a pointer hover and a keyboard focus can never be displayed at
    // the same time; keyboardNav_ only records which of the two owns the
    // highlight and whether the focus ring has to be drawn.
    bool keyboardNav_ = false;
    int keyboardTileGroup_ = -1; // tile the keyboard left the grid from
    int keyboardTileIndex_ = -1;
    bool tileDragCandidate_ = false;
    bool tileDragging_ = false;
    bool appDragCandidate_ = false;
    bool appDragging_ = false;
    AppEntry draggedApp_;
    int dragGroup_ = -1, dragTile_ = -1;
    std::vector<POINT> dragOriginalTilePositions_;
    POINT dragStart_{};
    POINT dragTileGrabOffset_{}; // pointer position within tile, retained while snapping to grid.
    POINT dragPointer_{};        // last pointer position while a tile is lifted.
    bool tileAnimActive_ = false;      // TIMER_TILE_ANIM currently running
    ULONGLONG tileAnimLastTick_ = 0;   // tick of the previous animation frame

    UniqueFont fontNormal_;
    UniqueFont fontLight_;
    UniqueFont fontBold_;
    UniqueFont fontTitle_;
    UniqueFont fontSmall_;
    UniqueFont fontHeader_;

    void ClearTaskbarWindowRegion() {
        if (!hwnd_ || !taskbarClipActive_) return;
        if (SetWindowRgn(hwnd_.get(), nullptr, TRUE)) taskbarClipActive_ = false;
        else Wh_Log(L"[StartMenu] clearing taskbar clip failed: %u", GetLastError());
    }

    void UpdateTaskbarWindowRegion() {
        if (!hwnd_) return;
        if (!visibleTaskbarHwnd_ || !IsWindow(visibleTaskbarHwnd_) ||
            !IsWindowVisible(visibleTaskbarHwnd_)) {
            ClearTaskbarWindowRegion();
            return;
        }
        RECT windowRect{}, taskbarRect{};
        if (!GetWindowRect(hwnd_.get(), &windowRect)) return;
        if (!GetWindowRect(visibleTaskbarHwnd_, &taskbarRect)) taskbarRect = visibleTaskbarRect_;
        RECT overlap{};
        if (!IntersectRect(&overlap, &windowRect, &taskbarRect)) {
            ClearTaskbarWindowRegion();
            return;
        }
        const int width = windowRect.right - windowRect.left;
        const int height = windowRect.bottom - windowRect.top;
        UniqueRegion windowRegion(CreateRectRgn(0, 0, width, height));
        UniqueRegion taskbarCut(CreateRectRgn(overlap.left - windowRect.left,
            overlap.top - windowRect.top, overlap.right - windowRect.left,
            overlap.bottom - windowRect.top));
        if (!windowRegion || !taskbarCut ||
            CombineRgn(windowRegion.get(), windowRegion.get(), taskbarCut.get(), RGN_DIFF) == ERROR) {
            Wh_Log(L"[StartMenu] failed to create taskbar clip region");
            return;
        }
        if (SetWindowRgn(hwnd_.get(), windowRegion.get(), TRUE)) {
            windowRegion.release(); // ownership transfers to the system on success
            taskbarClipActive_ = true;
        } else {
            Wh_Log(L"[StartMenu] SetWindowRgn failed: %u", GetLastError());
        }
    }

    // Win7-style "Back" section: while the All-apps list is open the menu
    // narrows to the left column alone (DirectStart's 273 px tiles-less
    // window), keeping its top-left corner and height. Leaving the view
    // restores the full width the menu had before (override, saved drag
    // width, or the default 533 px).
    void ApplyViewWindowSize() {
        if (!hwnd_ || !visible_) return;
        RECT rc{};
        if (!GetWindowRect(hwnd_.get(), &rc)) return;
        const int currentW = rc.right - rc.left;
        // The view mode never changes the width: All apps only swaps the left
        // column's list, tiles in place (DirectStart's GridPrograms/
        // GridTogglable). The menu is narrow only while no tiles are pinned
        // at all, like DirectStart's "Hiding tiles section".
        const int newW = TilesHiddenNarrow()
            ? metrics_.Scale(Metrics::BASE_NARROW_MENU_W) : WideMenuWidthPx();
        if (newW == currentW) return;
        programmaticResize_ = true;
        SetWindowPos(hwnd_.get(), nullptr, rc.left, rc.top, newW, rc.bottom - rc.top,
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
        // Some Windows builds clamp programmatic resizes to the window's
        // minimum track width even with SWP_NOSENDCHANGING; if that happened,
        // retry once without the flag so WM_WINDOWPOSCHANGING (and our
        // All-apps minimum) runs, and verify the result either way.
        {
            RECT after{};
            if (GetWindowRect(hwnd_.get(), &after) && after.right - after.left != newW) {
                Wh_Log(L"[StartMenu] All-apps resize was clamped to %d, retrying",
                       after.right - after.left);
                SetWindowPos(hwnd_.get(), nullptr, rc.left, rc.top, newW, rc.bottom - rc.top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
        UpdateTaskbarWindowRegion();
        programmaticResize_ = false;
        // The mouse-hook Start rectangles must follow the new geometry, or a
        // click on the hidden tile pane would fall inside the stale rect.
        RefreshStartRects(false);
        InvalidateRect(hwnd_.get(), nullptr, FALSE);
        Wh_Log(L"[StartMenu] All-apps view resize: width %d -> %d", currentW, newW);
    }

    int WideMenuWidthPx() const {
        if (wideWidthPx_ > 0) return wideWidthPx_;
        if (settings_.widthOverride > 0) return metrics_.Scale(settings_.widthOverride);
        if (hasUserSized_) return metrics_.Scale(savedWidth96_);
        return metrics_.Scale(Metrics::BASE_DEFAULT_MENU_W);
    }

    bool ApplyWindowOpacity() {
        if (!hwnd_) return false;
        // SetLayeredWindowAttributes uses a documented alpha byte: 255 opaque,
        // 0 transparent. 242/255 is approximately 95% opacity.
        if (!SetLayeredWindowAttributes(hwnd_.get(), 0, kMenuOpacity, LWA_ALPHA)) {
            Wh_Log(L"[StartMenu] SetLayeredWindowAttributes failed: %u", GetLastError());
            return false;
        }
        return true;
    }

    RECT ClampRectToWorkArea(const RECT& candidate) const {
        HMONITOR monitor = MonitorFromRect(&candidate, MONITOR_DEFAULTTONEAREST);
        MONITORINFO info{ sizeof(info) };
        if (!monitor || !GetMonitorInfoW(monitor, &info)) return candidate;
        return FitRectToWorkArea(candidate, info.rcWork,
                                 static_cast<LONG>(metrics_.Scale(420)),
                                 static_cast<LONG>(metrics_.Scale(420)));
    }

    bool BeginCustomResize(int x, int y) {
        if (!hwnd_ || !visible_ || TilesHiddenNarrow()) return false; // no tiles: fixed width
        RECT client{};
        if (!GetClientRect(hwnd_.get(), &client)) return false;
        const int border = std::max(5, static_cast<int>(metrics_.dpi ? metrics_.dpi : 96) / 12);
        customResizeTop_ = y >= 0 && y < border;
        customResizeRight_ = x >= client.right - border && x < client.right;
        if (!customResizeTop_ && !customResizeRight_) return false;
        if (!GetWindowRect(hwnd_.get(), &customResizeStartRect_)) return false;
        if (!GetCursorPos(&customResizeStartPoint_)) return false;
        customResizeActive_ = true;
        SetCapture(hwnd_.get());
        return true;
    }

    void ApplyCustomResize() {
        if (!customResizeActive_ || !hwnd_) return;
        POINT point{};
        if (!GetCursorPos(&point)) return;
        const LONG dx = point.x - customResizeStartPoint_.x;
        const LONG dy = point.y - customResizeStartPoint_.y;
        RECT r = customResizeStartRect_;
        MONITORINFO mi{sizeof(mi)};
        HMONITOR monitor = MonitorFromWindow(hwnd_.get(), MONITOR_DEFAULTTONEAREST);
        const bool haveWorkArea = monitor && GetMonitorInfoW(monitor, &mi);
        const LONG workW = haveWorkArea ? (std::max)(1L, mi.rcWork.right - mi.rcWork.left) : LONG_MAX;
        const LONG workH = haveWorkArea ? (std::max)(1L, mi.rcWork.bottom - mi.rcWork.top) : LONG_MAX;
        const LONG minHeight = (std::min)(static_cast<LONG>(metrics_.Scale(420)), workH);
        const LONG minWidth = (std::min)(static_cast<LONG>(metrics_.Scale(420)), workW);
        if (customResizeTop_) {
            const LONG topLimit = haveWorkArea ? mi.rcWork.top : LONG_MIN;
            r.top = (std::max)(topLimit, (std::min)(r.bottom - minHeight, r.top + dy));
        }
        if (customResizeRight_) {
            const LONG rightLimit = haveWorkArea ? mi.rcWork.right : LONG_MAX;
            r.right = (std::max)(r.left + minWidth, (std::min)(rightLimit, r.right + dx));
        }
        r = ClampRectToWorkArea(r);
        SetWindowPos(hwnd_.get(), nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }

    void InitFonts() {
        fontNormal_.reset(CreateFontW(-metrics_.Scale(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                      ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI"));
        // Segoe UI Light: the typeface of the leaked Update 3 menu's left
        // column (app lists, account name) and of the Windows 8 tile group
        // names. It ships as its own family (segoeuil.ttf) on every Windows
        // since 7, so the explicit family name is safe; on systems without
        // it GDI's mapper substitutes the closest match.
        fontLight_.reset(CreateFontW(-metrics_.Scale(12), 0, 0, 0, FW_REGULAR, FALSE, FALSE, FALSE,
                                     DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                     ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI Light"));
        fontBold_.reset(CreateFontW(-metrics_.Scale(13), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI"));
        fontTitle_.reset(CreateFontW(-metrics_.Scale(16), 0, 0, 0, FW_REGULAR, FALSE, FALSE, FALSE,
                                     DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                     ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI Light"));
        fontSmall_.reset(CreateFontW(-metrics_.Scale(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                     DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                     ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI"));
        fontHeader_.reset(CreateFontW(-metrics_.Scale(14), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                      ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI"));
    }

    static LRESULT CALLBACK WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        StartMenuWindow* pThis = nullptr;
        if (uMsg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            pThis = reinterpret_cast<StartMenuWindow*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
            return DefWindowProcW(hwnd, uMsg, wParam, lParam);
        } else {
            pThis = reinterpret_cast<StartMenuWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        }
        if (pThis) {
            try {
                return pThis->HandleMessage(hwnd, uMsg, wParam, lParam);
            } catch (const std::exception& e) {
                Wh_Log(L"[WndProc] C++ exception in message %u: %S", uMsg, e.what());
            } catch (...) {
                Wh_Log(L"[WndProc] unknown C++ exception in message %u", uMsg);
            }
        }
        return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }

    LRESULT HandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        switch (uMsg) {
            case WM_SETCURSOR: {
                if (LOWORD(lParam) == HTCLIENT && hwnd_ && visible_) {
                    POINT p{}; GetCursorPos(&p); ScreenToClient(hwnd_.get(), &p);
                    RECT c{}; GetClientRect(hwnd_.get(), &c);
                    const int edge=std::max(5, static_cast<int>(metrics_.dpi ? metrics_.dpi : 96)/12);
                    if (p.y >= 0 && p.y < edge) { SetCursor(LoadCursorW(nullptr, IDC_SIZENS)); return TRUE; }
                    if (p.x >= c.right-edge && p.x < c.right) { SetCursor(LoadCursorW(nullptr, IDC_SIZEWE)); return TRUE; }
                    // Over the search row the pointer becomes the text I-beam,
                    // like every other editable field (Win7's Start search box
                    // does the same).
                    int area = -1, idx = -1, grp = -1;
                    HitTest(p, area, idx, grp);
                    if (area == 1 && idx == 1) {
                        SetCursor(LoadCursorW(nullptr, IDC_IBEAM));
                        return TRUE;
                    }
                }
                break;
            }
            case WM_APP_PROFILE_PHOTO_READY: {
                std::vector<BYTE> bytes;
                {
                    std::lock_guard<std::mutex> lock(g_profilePhotoMutex);
                    bytes.swap(g_profilePhotoPending);
                    if (g_accountNamePendingValid) {
                        accountDisplayName_ = g_accountNamePending;
                        g_accountNamePendingValid = false;
                        InvalidateRect(hwnd, nullptr, FALSE);
                    }
                }
                if (!bytes.empty() && bytes.size() <= 32u * 1024u * 1024u) {
                    ComPtr<IStream> stream;
                    stream.Attach(SHCreateMemStream(bytes.data(), static_cast<UINT>(bytes.size())));
                    if (stream) {
                        auto bitmap = std::make_unique<Gdiplus::Bitmap>(stream.Get(), FALSE);
                        if (bitmap->GetLastStatus() == Gdiplus::Ok && bitmap->GetWidth() && bitmap->GetHeight()) {
                            g_profilePhoto.reset();
                            g_profilePhotoStream = std::move(stream);
                            g_profilePhoto = std::move(bitmap);
                            InvalidateRect(hwnd, nullptr, FALSE);
                        } else {
                            Wh_Log(L"[Profile] GDI+ could not decode account image (status=%d)",
                                   bitmap ? static_cast<int>(bitmap->GetLastStatus()) : -1);
                        }
                    } else {
                        Wh_Log(L"[Profile] SHCreateMemStream failed for account image");
                    }
                }
                return 0;
            }
            case WM_PAINT: {
                ScopedPaint paint(hwnd);
                if (paint.get()) Render(paint.get(), paint.PaintRect());
                return 0;
            }
            case WM_PRINT:
            case WM_PRINTCLIENT: {
                HDC printDc = reinterpret_cast<HDC>(wParam);
                RECT client{};
                if (printDc && GetClientRect(hwnd, &client)) Render(printDc, client);
                return 0;
            }
            case WM_ERASEBKGND:
                return 1;

            case WM_ACTIVATE:
                if (LOWORD(wParam) == WA_INACTIVE) {
                    // a context popup can steal the focus for an instant
                    if (MetroFlyout::IsFlyoutWindow((HWND)lParam)) {
                        // our own flyout (MetroFlyout port) took the focus:
                        // the Start menu stays open behind it
                    } else if (GetTickCount64() - showTick_ > 300) Hide();
                    else Wh_Log(L"[StartMenu] WM_ACTIVATE(inactive) ignored during grace period");
                }
                return 0;

            case WM_KILLFOCUS:
                if (!MetroFlyout::IsFlyoutWindow((HWND)wParam) &&
                    GetTickCount64() - showTick_ > 300) Hide();
                return 0;

            case WM_KEYDOWN:
                OnKeyDown((UINT)wParam);
                return 0;

            case WM_SYSKEYDOWN:
                // F10 and Shift+F10 arrive as system keys; every other system
                // key combination keeps its default handling.
                if (wParam == VK_F10) {
                    OnKeyDown((UINT)wParam);
                    return 0;
                }
                break;

            case WM_CLOSE:
                // Alt+F4 / SC_CLOSE only dismisses the menu; the window lives until unload.
                Hide();
                return 0;

            case WM_CHAR:
                OnChar((wchar_t)wParam);
                return 0;

            case WM_MOUSEMOVE:
                if (customResizeActive_) {
                    ApplyCustomResize();
                    return 0;
                }
                OnMouseMove(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
                return 0;

            case WM_MOUSELEAVE:
                if (!tileDragging_ && !allAppsScrollDragging_ && !mainListScrollDragging_) {
                    const int oldArea = hoverArea_, oldIndex = hoverIndex_, oldGroup = hoverGroup_;
                    hoverArea_ = hoverIndex_ = hoverGroup_ = -1;
                    InvalidateHoverTarget(oldArea, oldIndex, oldGroup);
                }
                return 0;

            case WM_LBUTTONDOWN: {
                int x = GET_X_LPARAM(lParam), y = GET_Y_LPARAM(lParam);
                if (BeginCustomResize(x, y)) return 0;
                if (viewMode_ == ViewMode::AllApps && BeginAllAppsScroll(x, y)) return 0;
                if ((EffectiveViewMode() == ViewMode::Normal || EffectiveViewMode() == ViewMode::Search) && BeginMainListScroll(x, y)) return 0;
                int area=-1, idx=-1, grp=-1; HitTest(POINT{x,y}, area, idx, grp);
                if (area == 3 && grp >= 0 && grp < static_cast<int>(layout_.groups.size()) &&
                    idx >= 0 && idx < static_cast<int>(layout_.groups[grp].tiles.size())) {
                    dragOriginalTilePositions_.clear();
                    dragOriginalTilePositions_.reserve(layout_.groups[grp].tiles.size());
                    for (const auto& tile : layout_.groups[grp].tiles)
                        dragOriginalTilePositions_.push_back(POINT{tile.col, tile.row});
                    tileDragCandidate_ = true;
                    tileDragging_ = false;
                    dragGroup_ = grp;
                    dragTile_ = idx;
                    dragStart_ = {x, y};
                    const int leftW = metrics_.Scale(Metrics::BASE_LEFT_COL_W);
                    const int groupW = Metrics::BASE_COLUMNS_PER_GROUP * metrics_.Scale(Metrics::BASE_TILE_SMALL) +
                        (Metrics::BASE_COLUMNS_PER_GROUP - 1) * metrics_.Scale(Metrics::BASE_TILE_GAP);
                    const int groupStep = groupW + metrics_.Scale(Metrics::BASE_GROUP_GAP);
                    const int groupX = leftW + metrics_.Scale(Metrics::BASE_GROUP_PAD_X) + grp * groupStep;
                    const int tileY = metrics_.Scale(Metrics::BASE_GROUP_PAD_Y) +
                        GroupHeaderHeight(grp) + metrics_.Scale(4);
                    const RECT grabbedTile = ComputeTileRect(groupX, tileY, layout_.groups[grp].tiles[idx]);
                    dragTileGrabOffset_ = {x - grabbedTile.left, y - grabbedTile.top};
                    dragPointer_ = POINT{x, y};
                    // Eases the press-in effect of the tile under the pointer.
                    EnsureTileAnimationTimer();
                    SetCapture(hwnd);
                } else if (area == 2) {
                    const AppEntry* app = GetListAppByIndex(idx);
                    if (app) {
                        draggedApp_ = *app;
                        appDragCandidate_ = true;
                        appDragging_ = false;
                        dragStart_ = {x, y};
                        SetCapture(hwnd);
                    } else {
                        OnLButtonDown(x,y); // e.g. expand/collapse an All Apps folder
                    }
                } else OnLButtonDown(x,y);
                return 0;
            }
            case WM_LBUTTONUP: {
                if (allAppsScrollArrowPressed_) {
                    StopAllAppsArrowRepeat(true);
                    return 0;
                }
                if (customResizeActive_) {
                    customResizeActive_ = false;
                    if (GetCapture() == hwnd) ReleaseCapture();
                    PersistWindowSize();
                    return 0;
                }
                if (appDragCandidate_) {
                    const bool wasDragging = appDragging_;
                    AppEntry app = std::move(draggedApp_);
                    const POINT clickStart = dragStart_;
                    appDragCandidate_ = appDragging_ = false;
                    ClearDragPreview();
                    draggedApp_ = AppEntry{};
                    if (GetCapture() == hwnd) ReleaseCapture();
                    if (wasDragging) {
                        POINT dropPoint{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                        if (!PinAppAtPoint(app, dropPoint))
                            Wh_Log(L"[TileLayout] app drag ended outside an available tile group");
                    } else {
                        OnLButtonDown(clickStart.x, clickStart.y);
                    }
                    return 0;
                }
                if (allAppsScrollDragging_ || mainListScrollDragging_) {
                    allAppsScrollDragging_ = false;
                    mainListScrollDragging_ = false;
                    if (GetCapture() == hwnd) ReleaseCapture();
                    InvalidateRect(hwnd, nullptr, FALSE);
                    return 0;
                }
                if (tileDragCandidate_) {
                    bool dragged=tileDragging_; int grp=dragGroup_, idx=dragTile_;
                    // Captured while the tile is still lifted: once the drag
                    // state is cleared it glides from the pointer into its slot
                    // instead of snapping there.
                    const std::vector<POINT> droppedFrom =
                        dragged ? CaptureTileRenderPositions(grp) : std::vector<POINT>();
                    tileDragCandidate_=tileDragging_=false; dragGroup_=dragTile_=-1;
                    if (dragged) StartTileGlide(grp, droppedFrom);
                    // Also lets the press-in effect ease back out.
                    EnsureTileAnimationTimer();
                    ClearDragPreview();
                    dragOriginalTilePositions_.clear();
                    if (GetCapture()==hwnd) ReleaseCapture();
                    if (!dragged && grp>=0 && grp<(int)layout_.groups.size() && idx>=0 && idx<(int)layout_.groups[grp].tiles.size()) {
                        auto& tile=layout_.groups[grp].tiles[idx];
                        if (tile.available) {
                            Hide(); catalog_.RecordLaunch(tile.path.empty()?tile.aumid:tile.path);
                            LaunchApplication(tile.path,tile.aumid);
                        } else {
                            Wh_Log(L"[TileLayout] retained tile target is currently unavailable; click ignored");
                        }
                    } else if (dragged) {
                        PersistTileLayout();
                    }
                    InvalidateRect(hwnd,nullptr,FALSE); return 0;
                }
                return 0;
            }

            case WM_RBUTTONUP:
                OnRButtonUp(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
                return 0;

            case WM_MOUSEWHEEL: {
                POINT wheelPt{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
                ScreenToClient(hwnd, &wheelPt);
                OnMouseWheel(GET_WHEEL_DELTA_WPARAM(wParam), wheelPt);
                return 0;
            }
            case WM_CAPTURECHANGED:
            case WM_CANCELMODE:
                StopAllAppsArrowRepeat(true);
                customResizeActive_ = false;
                ClearDragPreview();
                if (appDragCandidate_) {
                    appDragCandidate_ = appDragging_ = false;
                    ClearDragPreview();
                    draggedApp_ = AppEntry{};
                }
                if (tileDragCandidate_) {
                    const int cancelledGroup = dragGroup_;
                    const std::vector<POINT> cancelledFrom = CaptureTileRenderPositions(cancelledGroup);
                    if (dragGroup_ >= 0 && dragGroup_ < static_cast<int>(layout_.groups.size()) &&
                        dragOriginalTilePositions_.size() == layout_.groups[dragGroup_].tiles.size()) {
                        auto& tiles = layout_.groups[dragGroup_].tiles;
                        for (size_t i = 0; i < tiles.size(); ++i) {
                            tiles[i].col = dragOriginalTilePositions_[i].x;
                            tiles[i].row = dragOriginalTilePositions_[i].y;
                        }
                    }
                    dragOriginalTilePositions_.clear();
                    tileDragCandidate_ = tileDragging_ = false;
                    dragGroup_ = dragTile_ = -1;
                    // A cancelled drag puts the tiles back by gliding them.
                    StartTileGlide(cancelledGroup, cancelledFrom);
                    EnsureTileAnimationTimer();
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
                if (allAppsScrollDragging_ || mainListScrollDragging_) {
                    allAppsScrollDragging_ = false;
                    mainListScrollDragging_ = false;
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
                return 0;

            case WM_TIMER:
                if (wParam == TIMER_ALL_APPS_SCROLL_REPEAT) OnAllAppsArrowRepeatTimer();
                else if (wParam == TIMER_LIVE_FLIP) OnLiveTimer();
                else if (wParam == TIMER_LIVE_TICK) OnTick();
                else if (wParam == TIMER_TILE_ANIM) OnTileAnimationTick();
                else if (wParam == TIMER_SEARCH_CARET) {
                    // Repaint for the blinking caret of the search box.
                    if (viewMode_ == ViewMode::Search) InvalidateRect(hwnd, nullptr, FALSE);
                }
                return 0;

            case WM_DPICHANGED: {
                metrics_.dpi = HIWORD(wParam);
                InitFonts();
                RECT* prc = reinterpret_cast<RECT*>(lParam);
                const RECT suggested = ClampRectToWorkArea(*prc);
                programmaticResize_ = true;
                SetWindowPos(hwnd, nullptr, suggested.left, suggested.top,
                             suggested.right - suggested.left, suggested.bottom - suggested.top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
                programmaticResize_ = false;
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }

            case WM_NCCALCSIZE:
                // WS_POPUP has no native frame; keep all pixels in our client area.
                return 0;
            case WM_NCPAINT:
                return 0;
            case WM_NCACTIVATE:
                return TRUE;
            case WM_NCHITTEST:
                // Resizing is handled by our client-area drag code, never by Windows chrome.
                return HTCLIENT;
            case WM_GETMINMAXINFO: {
                auto* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
                MONITORINFO mi{ sizeof(mi) };
                HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
                if (!GetMonitorInfoW(monitor, &mi)) SystemParametersInfoW(SPI_GETWORKAREA, 0, &mi.rcWork, 0);
                const LONG workW = (std::max)(1L, mi.rcWork.right - mi.rcWork.left);
                const LONG workH = (std::max)(1L, mi.rcWork.bottom - mi.rcWork.top);
                // Match the original layout's monitor-bounded sizing behavior:
                // the minimum must never exceed the available work area. In
                // the All-apps view the minimum drops to the narrow column
                // width, or Windows would clamp away the programmatic
                // narrowing to 273 px and the tiles would never go away.
                const LONG narrowW = static_cast<LONG>(metrics_.Scale(Metrics::BASE_NARROW_MENU_W));
                const LONG minWidth = TilesHiddenNarrow() ? narrowW
                    : (std::max)(narrowW, static_cast<LONG>(metrics_.Scale(420)));
                mmi->ptMinTrackSize.x = (std::min)(minWidth, workW);
                mmi->ptMinTrackSize.y = (std::min)(static_cast<LONG>(metrics_.Scale(420)), workH);
                mmi->ptMaxTrackSize.x = workW;
                mmi->ptMaxTrackSize.y = workH;
                return 0;
            }
            case WM_SIZE:
                if (visible_ && !programmaticResize_ && wParam != SIZE_MINIMIZED) {
                    RECT client{};
                    if (GetClientRect(hwnd, &client)) {
                        const int width = client.right - client.left;
                        const int height = client.bottom - client.top;
                        if (width > 0 && height > 0) {
                            savedWidth96_ = MulDiv(width, 96, static_cast<int>(metrics_.dpi));
                            savedHeight96_ = MulDiv(height, 96, static_cast<int>(metrics_.dpi));
                            hasUserSized_ = true;
                        }
                    }
                }
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;

            case WM_NCDESTROY:
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
                return DefWindowProcW(hwnd, uMsg, wParam, lParam);

            case WM_APP_TOGGLE:
                Wh_Log(L"[StartMenu] WM_APP_TOGGLE received (visible=%d)", visible_ ? 1 : 0);
                Toggle(reinterpret_cast<HWND>(lParam));
                return 0;

            case WM_APP_HIDE:
                Hide();
                return 0;

            case WM_APP_REFRESH:
                // Posted by the Programs-folder watcher and by the stale-catalog
                // check. Defer while the menu is open so the lists don't change
                // under the user's cursor.
                if (visible_) { catalogRefreshPending_ = true; return 0; }
                RefreshCatalog();
                return 0;

            case WM_APP_REFRESH_ANCHOR:
                RefreshStartRects(false);
                return 0;

            case WM_DISPLAYCHANGE:
                PostMessageW(hwnd, WM_APP_REFRESH_ANCHOR, 0, 0);
                return 0;

            case WM_SETTINGCHANGE:
                if (wParam == SPI_SETWORKAREA) PostMessageW(hwnd, WM_APP_REFRESH_ANCHOR, 0, 0);
                return 0;
        }
        return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }

    int BottomPlaceItemCount() const {
        // The All apps / Back toggle and the search box are always visible,
        // as on the Update 3 menu (DirectStart AppsToggle + SearchBorder).
        return 2;
    }

    // Named tile groups keep the Windows 8.1 group header strip; the default,
    // unnamed group of the Update 3 menu starts the tiles right below the pad.
    int GroupHeaderHeight(int groupIndex) const {
        if (groupIndex < 0 || groupIndex >= static_cast<int>(layout_.groups.size()))
            return metrics_.Scale(Metrics::BASE_GROUP_HEADER_H);
        return layout_.groups[groupIndex].title.empty()
                   ? 0
                   : metrics_.Scale(Metrics::BASE_GROUP_HEADER_H);
    }

    // Flat Metro hover: a white veil over the darkened left column, where every
    // hoverable row lives (DirectStart uses a 30% white overlay on buttons and
    // a lighter one on list rows).
    COLORREF HoverFill(float k) const {
        return BlendColor(ShadeColor(ResolveMenuBackgroundColor(settings_), -0.32f),
                          RGB(255, 255, 255), k);
    }


    void InvalidateHoverTarget(int area, int index, int groupIndex) {
        if (!hwnd_) return;
        RECT client{};
        if (!GetClientRect(hwnd_.get(), &client)) return;
        const int leftW = metrics_.Scale(Metrics::BASE_LEFT_COL_W);
        const int userH = ListAreaTopPx();
        const int placeH = metrics_.Scale(Metrics::BASE_PLACE_ITEM_H);
        const int bottomY = static_cast<int>(client.bottom) - BottomPlaceItemCount() * placeH;
        RECT dirty{};
        switch (area) {
            case 0: dirty = RECT{0, 0, leftW, userH}; break;
            case 7:
                if (!PowerButtonRect(dirty)) return;
                break;
            case 1:
                if (index < 0 || index > 1) return;
                dirty = RECT{0, bottomY + index * placeH, leftW, bottomY + (index + 1) * placeH};
                break;
            case 2: dirty = RECT{0, userH, leftW, bottomY}; break;
            case 3:
                if (!GetTileClientRect(groupIndex, index, dirty)) return;
                break;
            case 4: {
                if (groupIndex < 0 || groupIndex >= static_cast<int>(layout_.groups.size())) return;
                const int startX = leftW + metrics_.Scale(Metrics::BASE_GROUP_PAD_X);
                const int groupW = Metrics::BASE_COLUMNS_PER_GROUP * metrics_.Scale(Metrics::BASE_TILE_SMALL) +
                    (Metrics::BASE_COLUMNS_PER_GROUP - 1) * metrics_.Scale(Metrics::BASE_TILE_GAP);
                const int groupX = startX + groupIndex * (groupW + metrics_.Scale(Metrics::BASE_GROUP_GAP));
                dirty = RECT{groupX, metrics_.Scale(Metrics::BASE_GROUP_PAD_Y),
                    groupX + groupW, metrics_.Scale(Metrics::BASE_GROUP_PAD_Y) + GroupHeaderHeight(groupIndex)};
                break;
            }
            default: return;
        }
        InvalidateRect(hwnd_.get(), &dirty, FALSE);
    }

    void OnMouseMove(int x, int y) {
        if (allAppsScrollDragging_ || mainListScrollDragging_) {
            const int travel = std::max(1, scrollDragTrackHeight_ - scrollDragThumbHeight_);
            const int thumbTop = std::max(scrollDragTrackTop_,
                std::min(y - scrollDragThumbOffset_, scrollDragTrackTop_ + travel));
            const int offset = thumbTop - scrollDragTrackTop_;
            const int newScroll = scrollDragMaxScroll_ > 0
                ? (offset * scrollDragMaxScroll_ + travel / 2) / travel : 0;
            if (mainListScrollDragging_) mainListScrollY_ = newScroll;
            else allAppsScrollY_ = newScroll;
            InvalidateRect(hwnd_.get(), nullptr, FALSE);
            return;
        }
        if (appDragCandidate_ && !appDragging_ &&
            (std::abs(x - dragStart_.x) > metrics_.Scale(6) || std::abs(y - dragStart_.y) > metrics_.Scale(6))) {
            appDragging_ = true;
        }
        if (appDragging_) {
            SetCursor(LoadCursorW(nullptr, MAKEINTRESOURCEW(32649)));
            UpdateDragPreview(x, y);
        }

        if (tileDragCandidate_ && dragGroup_ >= 0 && dragGroup_ < static_cast<int>(layout_.groups.size()) &&
            dragTile_ >= 0 && dragTile_ < static_cast<int>(layout_.groups[dragGroup_].tiles.size())) {
            const int dragThreshold = metrics_.Scale(6);
            if (!tileDragging_ &&
                (std::abs(x - dragStart_.x) > dragThreshold || std::abs(y - dragStart_.y) > dragThreshold))
                tileDragging_ = true;
            if (tileDragging_) {
                // The lifted tile follows the pointer: repaint the area it is
                // leaving and the one it now covers, not the whole grid.
                RECT liftedBefore{};
                const bool hadLifted = GetTileDrawRect(dragGroup_, dragTile_, liftedBefore);
                dragPointer_ = POINT{x, y};
                EnsureTileAnimationTimer();
                RECT liftedNow{};
                const bool haveLifted = GetTileDrawRect(dragGroup_, dragTile_, liftedNow);
                if (hadLifted && haveLifted && hwnd_) {
                    RECT dirty{};
                    if (UnionRect(&dirty, &liftedBefore, &liftedNow)) {
                        InflateRect(&dirty, metrics_.Scale(10), metrics_.Scale(10));
                        InvalidateRect(hwnd_.get(), &dirty, FALSE);
                    }
                }
                const int leftW = metrics_.Scale(Metrics::BASE_LEFT_COL_W);
                const int groupW = Metrics::BASE_COLUMNS_PER_GROUP * metrics_.Scale(Metrics::BASE_TILE_SMALL) +
                    (Metrics::BASE_COLUMNS_PER_GROUP - 1) * metrics_.Scale(Metrics::BASE_TILE_GAP);
                const int cell = std::max(1, metrics_.Scale(Metrics::BASE_TILE_SMALL) +
                                             metrics_.Scale(Metrics::BASE_TILE_GAP));
                const int groupX = leftW + metrics_.Scale(Metrics::BASE_GROUP_PAD_X) +
                    dragGroup_ * (groupW + metrics_.Scale(Metrics::BASE_GROUP_GAP));
                const int tilesTop = metrics_.Scale(Metrics::BASE_GROUP_PAD_Y) +
                    GroupHeaderHeight(dragGroup_) + metrics_.Scale(4);
                // The target cell follows the tile as it is drawn, which the
                // clamp keeps inside the grid, rather than the bare pointer.
                const int wantedLeft = haveLifted ? static_cast<int>(liftedNow.left)
                                                  : x - dragTileGrabOffset_.x;
                const int wantedTop = haveLifted ? static_cast<int>(liftedNow.top)
                                                 : y - dragTileGrabOffset_.y;
                int movingW = 1, movingH = 1;
                GetTileFootprint(layout_.groups[dragGroup_].tiles[dragTile_].size, movingW, movingH);
                const int lastCol = Metrics::BASE_COLUMNS_PER_GROUP - movingW;
                // Ignore positions outside this group's snap area instead of forcing
                // the tile to an edge while the pointer crosses the menu or group gap.
                const int minSnapX = groupX - cell / 2;
                const int maxSnapX = groupX + lastCol * cell + cell / 2;
                if (lastCol >= 0 && wantedLeft >= minSnapX && wantedLeft <= maxSnapX &&
                    wantedTop >= tilesTop - cell / 2) {
                    const int wantedCol = std::max(0, std::min(lastCol,
                        (wantedLeft - groupX + cell / 2) / cell));
                    const int wantedRow = std::max(0, (wantedTop - tilesTop + cell / 2) / cell);
                    const Tile& moving = layout_.groups[dragGroup_].tiles[dragTile_];
                    if (moving.col != wantedCol || moving.row != wantedRow) {
                        // Remember where the tiles are painted so that the
                        // neighbours pushed aside by the drop glide to their new
                        // slot instead of appearing there.
                        const std::vector<POINT> beforeReflow = CaptureTileRenderPositions(dragGroup_);
                        if (ApplyDraggedTilePlacement(dragGroup_, dragTile_, wantedCol, wantedRow))
                            StartTileGlide(dragGroup_, beforeReflow);
                        RECT client{};
                        if (GetClientRect(hwnd_.get(), &client)) {
                            RECT tileViewport{leftW, 0, client.right, client.bottom};
                            InvalidateRect(hwnd_.get(), &tileViewport, FALSE);
                        }
                    }
                }
                return;
            }
        }
        if (keyboardNav_) {
            // The pointer wins over the keyboard: drop the focus ring even when
            // the pointer lands on the element that was focused.
            keyboardNav_ = false;
            InvalidateHoverTarget(hoverArea_, hoverIndex_, hoverGroup_);
        }

        int oldArea = hoverArea_;
        int oldIdx = hoverIndex_;
        int oldGrp = hoverGroup_;

        POINT pt{ x, y };
        HitTest(pt, hoverArea_, hoverIndex_, hoverGroup_);

        if (oldArea != hoverArea_ || oldIdx != hoverIndex_ || oldGrp != hoverGroup_) {
            InvalidateHoverTarget(oldArea, oldIdx, oldGrp);
            InvalidateHoverTarget(hoverArea_, hoverIndex_, hoverGroup_);
        }

        TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hwnd_.get(), 0 };
        TrackMouseEvent(&tme);
    }

    void OnLButtonDown(int x, int y) {
        POINT pt{ x, y };
        int area = -1, idx = -1, grp = -1;
        HitTest(pt, area, idx, grp);
        ActivateItem(area, idx, grp, pt, false);
    }

    // Runs an element of the menu. Shared by the pointer (click) and by the
    // keyboard (Enter): `pt` only positions the flyouts.
    void ActivateItem(int area, int idx, int grp, POINT pt, bool /*explorerChevron*/) {
        if (area == 0) { // user button -> account menu
            ShowUserMenu();
        } else if (area == 7) { // power button -> power menu
            ShowPowerMenu();
        } else if (area == 1) { // All apps / Back toggle, and the search box
            if (idx == 0) { // All apps / Back
                SetViewMode(viewMode_ == ViewMode::Normal ? ViewMode::AllApps : ViewMode::Normal);
                if (viewMode_ != ViewMode::Search) KillSearchCaretTimer();
                // The list below changed: keep the focus on the row just used,
                // whose index is valid in both views.
                if (keyboardNav_) SetKeyboardFocus(1, 0, -1);
                InvalidateRect(hwnd_.get(), nullptr, FALSE);
            } else if (idx == 1) { // search box: focus it, Win7-style
                if (viewMode_ != ViewMode::Search) {
                    searchAllSelected_ = false;
                    SetViewMode(ViewMode::Search);
                    mainListScrollY_ = 0;
                    FilterSearch();
                    EnsureSearchCaretTimer();
                    InvalidateRect(hwnd_.get(), nullptr, FALSE);
                } else if (keyboardNav_ && !searchResults_.empty()) {
                    // Enter with the keyboard focus on the box opens the best
                    // match; a plain click just keeps the box focused.
                    LaunchCatalogEntry(searchResults_[0]);
                    return;
                }
                if (keyboardNav_) SetKeyboardFocus(1, 1, -1);
            }
        } else if (area == 2) { // App list / folders
            if (EffectiveViewMode() == ViewMode::Normal) {
                if (idx >= 0 && idx < (int)catalog_.MostUsed().size()) {
                    LaunchCatalogEntry(catalog_.MostUsed()[idx]);
                } else if (idx >= (int)catalog_.MostUsed().size() &&
                           idx < (int)(catalog_.MostUsed().size() + catalog_.RecentlyAdded().size())) {
                    int recentIdx = idx - (int)catalog_.MostUsed().size();
                    LaunchCatalogEntry(catalog_.RecentlyAdded()[recentIdx]);
                }
            } else if (EffectiveViewMode() == ViewMode::Search) {
                if (idx >= 0 && idx < (int)searchResults_.size()) {
                    LaunchCatalogEntry(searchResults_[idx]);
                }
            } else if (EffectiveViewMode() == ViewMode::AllApps) {
                HandleAllAppsClick(idx);
            }
        } else if (area == 3) { // Click on a tile
            if (grp >= 0 && grp < (int)layout_.groups.size()) {
                auto& group = layout_.groups[grp];
                if (idx >= 0 && idx < (int)group.tiles.size()) {
                    const auto& tile = group.tiles[idx];
                    Hide();
                    catalog_.RecordLaunch(tile.path.empty() ? tile.aumid : tile.path);
                    LaunchApplication(tile.path, tile.aumid);
                }
            }
        }
    }

    void OnRButtonUp(int x, int y) {
        POINT pt{ x, y };
        int area = -1, idx = -1, grp = -1;
        HitTest(pt, area, idx, grp);

        if (area == 0) { // Account button context menu
            ShowUserMenu();
        } else if (area == 7) { // Power button context menu
            ShowPowerMenu();
        } else if (area == 3 && grp >= 0 && idx >= 0) { // Tile context menu
            ShowTileContextMenu(pt, grp, idx);
        } else if (area == 2 && idx >= 0) { // App context menu
            ShowAppContextMenu(pt, idx);
        }
    }

    // Geometry is derived from the live client area, not the default menu size;
    // this keeps scrolling correct with DPI changes, short work areas and resizing.
    bool GetMainListScrollGeometry(RECT& track, RECT& thumb, int& maxScroll) const {
        track = {}; thumb = {}; maxScroll = 0;
        if ((EffectiveViewMode() != ViewMode::Normal && EffectiveViewMode() != ViewMode::Search) || !hwnd_) return false;
        RECT client{}; if (!GetClientRect(hwnd_.get(), &client)) return false;
        const int top = metrics_.Scale(Metrics::BASE_USER_HEADER_H);
        const int bottom = client.bottom - BottomPlaceItemCount() * metrics_.Scale(Metrics::BASE_PLACE_ITEM_H);
        const int visible = bottom - top;
        if (visible <= 0 || totalMainListH_ <= visible) return false;
        const int edge = std::min(static_cast<int>(client.right), metrics_.Scale(Metrics::BASE_LEFT_COL_W));
        const int width = std::max(4, metrics_.Scale(6));
        track = {std::max(0,edge-width),top,edge,bottom};
        const int trackH = track.bottom-track.top;
        const int thumbH = std::min(trackH,std::max(metrics_.Scale(20),trackH*visible/totalMainListH_));
        maxScroll=totalMainListH_-visible;
        const int travel=trackH-thumbH;
        const int thumbY=track.top+(maxScroll ? travel*std::max(0,std::min(mainListScrollY_,maxScroll))/maxScroll : 0);
        thumb={track.left,thumbY,track.right,thumbY+thumbH};
        return true;
    }

    // Scrollbar palette: a white veil over the menu background, so the bars
    // stay readable on the accent-colored Start background as well.
    COLORREF ScrollRailColor() const { return BlendColor(ResolveMenuBackgroundColor(settings_), RGB(255, 255, 255), 0.12f); }
    COLORREF ScrollThumbColor() const { return BlendColor(ResolveMenuBackgroundColor(settings_), RGB(255, 255, 255), 0.38f); }
    COLORREF ScrollThumbHotColor() const { return BlendColor(ResolveMenuBackgroundColor(settings_), RGB(255, 255, 255), 0.60f); }
    COLORREF ScrollArrowColor() const { return BlendColor(ResolveMenuBackgroundColor(settings_), RGB(255, 255, 255), 0.60f); }
    COLORREF ScrollArrowDimColor() const { return BlendColor(ResolveMenuBackgroundColor(settings_), RGB(255, 255, 255), 0.30f); }
    COLORREF ScrollArrowHotColor() const { return RGB(255, 255, 255); }

    // DrawFrameControl(DFC_SCROLL) always paints with the system 3D colors
    // (COLOR_BTNFACE, embossed glyph for DFCS_INACTIVE) and ignores the DC
    // colors, which produced light boxes and doubled arrows on the dark menu.
    // Draw a small antialiased triangle instead, with the menu's own palette.
    void DrawScrollArrow(HDC hdc, const RECT& button, bool up, COLORREF color) {
        const int w = button.right - button.left, h = button.bottom - button.top;
        if (w <= 0 || h <= 0 || !g_gdiplusToken) return;
        const float arrowW = static_cast<float>(std::max(5, std::min(w - 4, metrics_.Scale(7))));
        const float arrowH = arrowW / 2.0f;
        const float cx = button.left + w / 2.0f;
        const float cy = button.top + h / 2.0f;
        Gdiplus::PointF pts[3];
        if (up) {
            pts[0] = { cx - arrowW / 2, cy + arrowH / 2 };
            pts[1] = { cx + arrowW / 2, cy + arrowH / 2 };
            pts[2] = { cx, cy - arrowH / 2 };
        } else {
            pts[0] = { cx - arrowW / 2, cy - arrowH / 2 };
            pts[1] = { cx + arrowW / 2, cy - arrowH / 2 };
            pts[2] = { cx, cy + arrowH / 2 };
        }
        Gdiplus::Graphics g(hdc);
        if (g.GetLastStatus() != Gdiplus::Ok) return;
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        Gdiplus::SolidBrush brush(Gdiplus::Color(255, GetRValue(color), GetGValue(color), GetBValue(color)));
        g.FillPolygon(&brush, pts, 3);
    }

    void DrawScrollThumb(HDC hdc, RECT thumb, bool hot, bool lightStyle = false) {
        // Leave a 1 px gutter on both sides so the thumb never touches the
        // column border or the list text.
        const int gutter = std::max(1, metrics_.Scale(1));
        InflateRect(&thumb, -gutter, 0);
        if (thumb.right <= thumb.left || thumb.bottom <= thumb.top) return;
        // lightStyle: the Win7 All Programs scrollbar (light rail, gray thumb).
        UniqueBrush brush(CreateSolidBrush(lightStyle
            ? (hot ? RGB(120, 120, 120) : RGB(172, 172, 172))
            : (hot ? ScrollThumbHotColor() : ScrollThumbColor())));
        FillRect(hdc, &thumb, brush.get());
    }

    // Colors of the All-apps scrollbar, Win7 All Programs style: a light rail
    // on the darkened left column with a gray thumb and dark arrows, exactly
    // as in the leaked Update 3 photos.
    COLORREF AllAppsSbRailColor() const { return RGB(243, 243, 243); }
    COLORREF AllAppsSbArrowColor() const { return RGB(96, 96, 96); }
    COLORREF AllAppsSbArrowDimColor() const { return RGB(160, 160, 160); }
    COLORREF AllAppsSbArrowHotColor() const { return RGB(0, 0, 0); }

    void DrawMainListScrollbar(HDC hdc, const RECT&) {
        RECT track{},thumb{}; int maxScroll=0;
        if (!GetMainListScrollGeometry(track,thumb,maxScroll)) return;
        UniqueBrush rail(CreateSolidBrush(ScrollRailColor()));
        FillRect(hdc,&track,rail.get());
        DrawScrollThumb(hdc, thumb, mainListScrollDragging_);
    }

    bool BeginMainListScroll(int x, int y) {
        RECT track{},thumb{}; int maxScroll=0;
        if (!GetMainListScrollGeometry(track,thumb,maxScroll)) return false;
        if (x < track.left-metrics_.Scale(10) || x >= track.right+metrics_.Scale(2) || y < track.top || y >= track.bottom) return false;
        if (y >= thumb.top && y < thumb.bottom) {
            mainListScrollDragging_=true; scrollDragTrackTop_=track.top;
            scrollDragTrackHeight_=track.bottom-track.top; scrollDragThumbHeight_=thumb.bottom-thumb.top;
            scrollDragThumbOffset_=y-thumb.top; scrollDragMaxScroll_=maxScroll; SetCapture(hwnd_.get());
        } else {
            const int page=std::max(metrics_.Scale(32),static_cast<int>(track.bottom-track.top));
            mainListScrollY_=std::max(0,std::min(mainListScrollY_+(y<thumb.top?-page:page),maxScroll));
            InvalidateRect(hwnd_.get(),nullptr,FALSE);
        }
        return true;
    }

    bool GetAllAppsScrollGeometry(RECT& track, RECT& thumb, int& maxScroll,
                                  RECT* upButton = nullptr, RECT* downButton = nullptr) const {
        track = {}; thumb = {}; maxScroll = 0;
        if (upButton) *upButton = {};
        if (downButton) *downButton = {};
        if (viewMode_ != ViewMode::AllApps || !hwnd_) return false;
        RECT client{};
        if (!GetClientRect(hwnd_.get(), &client)) return false;
        // In the narrow All-apps view the list reaches the top of the menu;
        // there is no account header row.
        const int listTop = metrics_.Scale(2);
        const int bottomY = client.bottom - BottomPlaceItemCount() * metrics_.Scale(Metrics::BASE_PLACE_ITEM_H);
        const int visibleH = bottomY - listTop;
        const int contentH = std::max(0, totalAllAppsH_);
        if (visibleH <= 0 || contentH <= visibleH) return false;
        // Win7 All Programs scrollbar: 17 px rail with square 17 px arrow
        // buttons at both ends.
        const int sbW = std::max(14, metrics_.Scale(Metrics::BASE_ALLAPPS_SB_W));
        const int buttonH = std::min(sbW, std::max(1, visibleH / 4));
        const int leftEdge = std::min(static_cast<int>(client.right), metrics_.Scale(Metrics::BASE_LEFT_COL_W));
        const int trackTop = listTop + buttonH;
        const int trackBottom = bottomY - buttonH;
        track = { std::max(0, leftEdge - sbW), trackTop, leftEdge, trackBottom };
        const int trackH = track.bottom - track.top;
        if (trackH <= 0) return false;
        if (upButton) *upButton = { std::max(0, leftEdge - sbW), listTop, leftEdge, trackTop };
        if (downButton) *downButton = { std::max(0, leftEdge - sbW), trackBottom, leftEdge, bottomY };
        const int thumbH = std::min(trackH, std::max(metrics_.Scale(20), trackH * visibleH / contentH));
        maxScroll = contentH - visibleH;
        const int boundedScroll = std::max(0, std::min(allAppsScrollY_, maxScroll));
        const int travel = trackH - thumbH;
        const int thumbY = track.top + (maxScroll > 0 ? (travel * boundedScroll / maxScroll) : 0);
        thumb = { track.left, thumbY, track.right, thumbY + thumbH };
        return true;
    }

    void StopAllAppsArrowRepeat(bool releaseCapture) {
        if (hwnd_) KillTimer(hwnd_.get(), TIMER_ALL_APPS_SCROLL_REPEAT);
        const bool wasPressed = allAppsScrollArrowPressed_;
        allAppsScrollRepeatDirection_ = 0;
        allAppsScrollArrowPressed_ = false;
        if (releaseCapture && hwnd_ && GetCapture() == hwnd_.get()) ReleaseCapture();
        if (wasPressed && hwnd_) InvalidateRect(hwnd_.get(), nullptr, FALSE); // clear the pressed arrow highlight
    }

    void ScrollAllAppsArrowStep() {
        if (!allAppsScrollRepeatDirection_) return;
        RECT track{}, thumb{}; int maxScroll = 0;
        if (!GetAllAppsScrollGeometry(track, thumb, maxScroll)) {
            KillTimer(hwnd_.get(), TIMER_ALL_APPS_SCROLL_REPEAT);
            allAppsScrollRepeatDirection_ = 0;
            return;
        }
        const int oldScroll = allAppsScrollY_;
        const int step = std::max(1, metrics_.Scale(32));
        if (allAppsScrollRepeatDirection_ < 0)
            allAppsScrollY_ = std::max(0, allAppsScrollY_ - step);
        else
            allAppsScrollY_ = std::min(maxScroll, allAppsScrollY_ + step);
        if (allAppsScrollY_ == oldScroll) {
            KillTimer(hwnd_.get(), TIMER_ALL_APPS_SCROLL_REPEAT);
            allAppsScrollRepeatDirection_ = 0;
            return;
        }
        InvalidateRect(hwnd_.get(), nullptr, FALSE);
    }

    void BeginAllAppsArrowRepeat(int direction) {
        allAppsScrollArrowPressed_ = true;
        allAppsScrollRepeatDirection_ = direction;
        SetCapture(hwnd_.get());
        ScrollAllAppsArrowStep(); // immediate first line, followed by standard held-button repeat
        if (allAppsScrollRepeatDirection_ &&
            !SetTimer(hwnd_.get(), TIMER_ALL_APPS_SCROLL_REPEAT, 400, nullptr)) {
            Wh_Log(L"[AllApps] scrollbar arrow repeat timer unavailable; held repeat disabled");
            allAppsScrollRepeatDirection_ = 0;
        }
    }

    void OnAllAppsArrowRepeatTimer() {
        if (!allAppsScrollArrowPressed_ || !allAppsScrollRepeatDirection_) {
            KillTimer(hwnd_.get(), TIMER_ALL_APPS_SCROLL_REPEAT);
            return;
        }
        ScrollAllAppsArrowStep();
        if (allAppsScrollRepeatDirection_ &&
            !SetTimer(hwnd_.get(), TIMER_ALL_APPS_SCROLL_REPEAT, 50, nullptr)) {
            Wh_Log(L"[AllApps] scrollbar arrow repeat timer stopped");
            allAppsScrollRepeatDirection_ = 0;
        }
    }

    bool BeginAllAppsScroll(int x, int y) {
        RECT track{}, thumb{}, upButton{}, downButton{}; int maxScroll = 0;
        if (!GetAllAppsScrollGeometry(track, thumb, maxScroll, &upButton, &downButton)) return false;
        const int hitLeft = std::min(static_cast<int>(upButton.left), static_cast<int>(track.left)) - metrics_.Scale(10);
        if (x < hitLeft || x >= track.right + metrics_.Scale(2)) return false;
        const POINT point{ x, y };
        if (PtInRect(&upButton, point)) {
            BeginAllAppsArrowRepeat(-1);
            return true;
        }
        if (PtInRect(&downButton, point)) {
            BeginAllAppsArrowRepeat(1);
            return true;
        }
        if (y < track.top || y >= track.bottom) return false;
        if (y >= thumb.top && y < thumb.bottom) {
            allAppsScrollDragging_ = true;
            scrollDragTrackTop_ = track.top;
            scrollDragTrackHeight_ = track.bottom - track.top;
            scrollDragThumbHeight_ = thumb.bottom - thumb.top;
            scrollDragThumbOffset_ = y - thumb.top;
            scrollDragMaxScroll_ = maxScroll;
            SetCapture(hwnd_.get());
        } else {
            const int page = std::max(metrics_.Scale(32), static_cast<int>(track.bottom - track.top));
            allAppsScrollY_ = std::max(0, std::min(allAppsScrollY_ + (y < thumb.top ? -page : page), maxScroll));
            InvalidateRect(hwnd_.get(), nullptr, FALSE);
        }
        return true;
    }

    void OnMouseWheel(int delta, POINT clientPoint) {
        if (viewMode_ != ViewMode::AllApps && viewMode_ != ViewMode::Normal && viewMode_ != ViewMode::Search) return;
        RECT client{};
        if (!GetClientRect(hwnd_.get(), &client)) return;
        const int leftW = metrics_.Scale(Metrics::BASE_LEFT_COL_W);
        const int userH = ListAreaTopPx();
        const int bottomY = client.bottom - BottomPlaceItemCount() * metrics_.Scale(Metrics::BASE_PLACE_ITEM_H);
        if (clientPoint.x < 0 || clientPoint.x >= leftW || clientPoint.y < userH || clientPoint.y >= bottomY) return;
        const int visibleH = bottomY - userH;
        const bool allApps = viewMode_ == ViewMode::AllApps;
        const int maxScroll = std::max(0, (allApps ? totalAllAppsH_ : totalMainListH_) - visibleH);
        if (maxScroll == 0) return;
        const int notches = delta / WHEEL_DELTA;
        if (notches == 0) return;
        if (allApps) allAppsScrollY_ = std::max(0, std::min(allAppsScrollY_ - notches * metrics_.Scale(40), maxScroll));
        else mainListScrollY_ = std::max(0, std::min(mainListScrollY_ - notches * metrics_.Scale(40), maxScroll));
        InvalidateRect(hwnd_.get(), nullptr, FALSE);
    }

    void OnChar(wchar_t ch) {
        if (ch >= 32 && ch != 127) {
            if (searchAllSelected_) searchQuery_.clear();
            searchAllSelected_ = false;
            searchQuery_.push_back(ch);
            mainListScrollY_ = 0;
            SetViewMode(ViewMode::Search);
            EnsureSearchCaretTimer();
            FilterSearch();
            // As in the original menu, the best match is preselected so that
            // Enter launches it and the arrow keys walk the other results.
            FocusFirstSearchResult();
            InvalidateRect(hwnd_.get(), nullptr, FALSE);
        }
    }

    void OnKeyDown(UINT vk) {
        const bool control = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        const bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;

        if (vk == 'A' && control && !searchQuery_.empty()) {
            viewMode_ = ViewMode::Search;
            searchAllSelected_ = true;
            InvalidateRect(hwnd_.get(), nullptr, FALSE);
            return;
        }

        switch (vk) {
            case VK_ESCAPE:
                searchAllSelected_ = false;
                ClearKeyboardFocus();
                if (viewMode_ == ViewMode::Search) {
                    searchQuery_.clear();
                    searchResults_.clear();
                    SetViewMode(ViewMode::Normal);
                    KillSearchCaretTimer();
                    mainListScrollY_ = 0;
                    InvalidateRect(hwnd_.get(), nullptr, FALSE);
                } else {
                    Hide();
                }
                return;

            case VK_BACK:
                if (viewMode_ == ViewMode::Search && !searchQuery_.empty()) {
                    if (searchAllSelected_) {
                        searchQuery_.clear();
                        searchResults_.clear();
                        searchAllSelected_ = false;
                        SetViewMode(ViewMode::Normal);
                        KillSearchCaretTimer();
                        ClearKeyboardFocus();
                        InvalidateRect(hwnd_.get(), nullptr, FALSE);
                        return;
                    }
                    searchQuery_.pop_back();
                    searchAllSelected_ = false;
                    if (searchQuery_.empty()) {
                        SetViewMode(ViewMode::Normal);
                        KillSearchCaretTimer();
                        ClearKeyboardFocus();
                    } else {
                        FilterSearch();
                        FocusFirstSearchResult();
                    }
                    InvalidateRect(hwnd_.get(), nullptr, FALSE);
                }
                return;

            case VK_UP:    MoveFocusVertical(-1); return;
            case VK_DOWN:  MoveFocusVertical(1); return;
            case VK_LEFT:  MoveFocusHorizontal(-1); return;
            case VK_RIGHT: MoveFocusHorizontal(1); return;
            case VK_PRIOR: MoveFocusPage(-1); return;
            case VK_NEXT:  MoveFocusPage(1); return;
            case VK_HOME:  MoveFocusToEdge(false); return;
            case VK_END:   MoveFocusToEdge(true); return;
            case VK_TAB:   MoveFocusToNextArea(shift ? -1 : 1); return;

            case VK_RETURN:
                ActivateKeyboardFocus();
                return;

            case VK_APPS:
                ShowKeyboardContextMenu();
                return;

            case VK_F10:
                if (shift) ShowKeyboardContextMenu();
                return;

            default:
                return;
        }
    }

    // ===================== KEYBOARD NAVIGATION =====================
    // Arrow keys, Tab, Home/End and Page Up/Down move a single highlight over
    // the account header (area 0), the bottom bar (area 1), the app list
    // (area 2), the tile grid (area 3) and the A-Z grid of All apps (area 6).
    // The highlight is stored in the hover fields, so the existing painting
    // code highlights a focused element exactly like a hovered one; only the
    // focus ring is added on top of it.

    int ListItemHeight() const {
        // Compact Win7-style rows in the All-apps list, regular 40 px rows in
        // the Most used and Search lists.
        return viewMode_ == ViewMode::AllApps ? metrics_.Scale(Metrics::BASE_ALLAPPS_ITEM_H)
                                              : metrics_.Scale(Metrics::BASE_APP_ITEM_H);
    }

    // Top of the scrollable list in client coordinates: the account header
    // row, or 2 px below the menu's top edge in the narrow All-apps view
    // where there is no header at all (as in the leaked Update 3 photos).
    int ListAreaTopPx() const {
        return viewMode_ == ViewMode::AllApps ? metrics_.Scale(2)
                                              : metrics_.Scale(Metrics::BASE_USER_HEADER_H);
    }

    // DirectStart narrows the menu to the bare 273 px left column only when
    // there are no pinned tiles at all ("No pinned tiles were detected...
    // Hiding tiles section" -> Menu.Width = 273). The All-apps view never
    // hides the tiles: like DirectStart's GridPrograms/GridTogglable swap it
    // only changes what the left column's list shows.
    bool TilesHiddenNarrow() const {
        for (const auto& g : layout_.groups)
            if (!g.tiles.empty()) return false;
        return true;
    }

    // While the search box is focused but nothing has been typed yet, the
    // list keeps showing the normal Start content — Win7 behaves exactly the
    // same way until the first character arrives, and the RT Update 3 menu
    // inherits it. Clicking the empty search must not blank the menu.
    bool SearchListActive() const {
        return viewMode_ == ViewMode::Search && !searchQuery_.empty();
    }
    ViewMode EffectiveViewMode() const {
        return viewMode_ == ViewMode::Search && searchQuery_.empty()
            ? ViewMode::Normal : viewMode_;
    }

    // Every view transition goes through here so the window always matches
    // the view: narrow (273 px) while the All-apps list is open, wide (tiles)
    // otherwise.
    void SetViewMode(ViewMode mode) {
        if (viewMode_ == mode) return;
        viewMode_ = mode;
        ApplyViewWindowSize();
    }

    // ---- flat All-apps row cache (Win7 All Programs order) ----
    // One entry per visible top-level row: a loose app or a folder, merged
    // alphabetically inside each letter section. Expanded folder children are
    // walked on the fly, so expanding a folder never rebuilds this cache; it
    // is only rebuilt when the catalog itself is replaced (RefreshCatalog).
    struct AllAppsRow {
        bool isFolder = false;
        int section = 0; // index into catalog_.Sections()
        int index = 0;   // app index in section.apps, or folder index in section.folders
    };

    void EnsureAllAppsRows() const {
        if (!allAppsRowsDirty_) return;
        allAppsRows_.clear();
        const auto& sections = catalog_.Sections();
        for (size_t si = 0; si < sections.size(); ++si) {
            const auto& sec = sections[si];
            std::vector<std::pair<std::wstring, AllAppsRow>> merged;
            merged.reserve(sec.apps.size() + sec.folders.size());
            for (size_t ai = 0; ai < sec.apps.size(); ++ai)
                merged.push_back({sec.apps[ai].name, AllAppsRow{false, (int)si, (int)ai}});
            for (size_t fi = 0; fi < sec.folders.size(); ++fi)
                merged.push_back({sec.folders[fi].name, AllAppsRow{true, (int)si, (int)fi}});
            std::stable_sort(merged.begin(), merged.end(),
                [](const auto& a, const auto& b) { return _wcsicmp(a.first.c_str(), b.first.c_str()) < 0; });
            for (auto& entry : merged) allAppsRows_.push_back(entry.second);
        }
        allAppsRowsDirty_ = false;
    }

    mutable std::vector<AllAppsRow> allAppsRows_;
    mutable bool allAppsRowsDirty_ = true;

    // Walks the rows of the left column that the keyboard can reach. The
    // callback receives (index, top), where `top` is measured from the top of
    // the scrollable area before the scroll offset is applied, and returns
    // false to stop the walk. One extra call is made past the last row, so the
    // same walk also yields the row count and the total content height.
    template <typename Callback>
    void ForEachListRow(Callback callback) const {
        const int itemH = ListItemHeight();
        int index = 0;
        int top = 0;
        const ViewMode view = EffectiveViewMode();
        if (view == ViewMode::Normal) {
            top = metrics_.Scale(8) + metrics_.Scale(24);
            for (size_t i = 0; i < catalog_.MostUsed().size(); ++i) {
                if (!callback(index++, top)) return;
                top += itemH;
            }
            if (!catalog_.RecentlyAdded().empty()) {
                top += metrics_.Scale(8) + metrics_.Scale(24);
                for (size_t i = 0; i < catalog_.RecentlyAdded().size(); ++i) {
                    if (!callback(index++, top)) return;
                    top += itemH;
                }
            }
        } else if (view == ViewMode::Search) {
            top = metrics_.Scale(8) + metrics_.Scale(26);
            for (size_t i = 0; i < searchResults_.size(); ++i) {
                if (!callback(index++, top)) return;
                top += itemH;
            }
        } else if (viewMode_ == ViewMode::AllApps) {
            // Flat alphabetical list (the Win7 All Programs arrangement):
            // folders interleaved with the loose apps, no letter headers. The
            // expanded folder children follow their folder row.
            EnsureAllAppsRows();
            const auto& sections = catalog_.Sections();
            for (const auto& row : allAppsRows_) {
                if (!callback(index++, top)) return;
                top += itemH;
                if (!row.isFolder) continue;
                const auto& folder = sections[row.section].folders[row.index];
                if (!folder.expanded) continue;
                for (size_t sub = 0; sub < folder.apps.size(); ++sub) {
                    if (!callback(index++, top)) return;
                    top += itemH;
                }
            }
        }
        callback(index, top); // one past the last row
    }

    int ListItemCount() const {
        int count = 0;
        ForEachListRow([&](int index, int) { count = index; return true; });
        return count;
    }

    int ListContentHeight() const {
        int height = 0;
        ForEachListRow([&](int, int top) { height = top; return true; });
        return height;
    }

    int ListItemOffset(int index) const {
        int offset = 0;
        ForEachListRow([&](int current, int top) {
            if (current != index) return true;
            offset = top;
            return false;
        });
        return offset;
    }

    // Row closest to a position expressed in content coordinates.
    int ListIndexAtOffset(int contentY) const {
        const int itemH = ListItemHeight();
        const int count = ListItemCount();
        int best = -1;
        int bestDistance = INT_MAX;
        ForEachListRow([&](int index, int top) {
            const int distance = std::abs(top + itemH / 2 - contentY);
            if (distance < bestDistance) { bestDistance = distance; best = index; }
            return true;
        });
        if (best >= count) best = count - 1; // the past-the-end call
        return best;
    }

    bool ListViewportRect(RECT& out) const {
        RECT client{};
        if (!hwnd_ || !GetClientRect(hwnd_.get(), &client)) return false;
        const int leftW = std::min(static_cast<int>(client.right),
                                   metrics_.Scale(Metrics::BASE_LEFT_COL_W));
        const int userH = ListAreaTopPx();
        const int bottomY = static_cast<int>(client.bottom) -
                            BottomPlaceItemCount() * metrics_.Scale(Metrics::BASE_PLACE_ITEM_H);
        if (leftW <= 0 || bottomY <= userH) return false;
        out = RECT{0, userH, leftW, bottomY};
        return true;
    }

    int CurrentListScroll() const {
        return viewMode_ == ViewMode::AllApps ? allAppsScrollY_ : mainListScrollY_;
    }

    void SetCurrentListScroll(int value) {
        if (viewMode_ == ViewMode::AllApps) allAppsScrollY_ = value;
        else mainListScrollY_ = value;
    }

    bool ListItemRect(int index, RECT& out) const {
        RECT viewport{};
        if (index < 0 || index >= ListItemCount() || !ListViewportRect(viewport)) return false;
        const int top = static_cast<int>(viewport.top) + ListItemOffset(index) - CurrentListScroll();
        out = RECT{viewport.left, top, viewport.right, top + ListItemHeight()};
        return true;
    }

    // Scrolls by the smallest amount that brings a row fully into view.
    void EnsureListItemVisible(int index) {
        RECT viewport{};
        if (index < 0 || !ListViewportRect(viewport)) return;
        const int visibleH = static_cast<int>(viewport.bottom - viewport.top);
        const int maxScroll = std::max(0, ListContentHeight() - visibleH);
        const int top = ListItemOffset(index);
        const int bottom = top + ListItemHeight();
        const int current = CurrentListScroll();
        int scroll = current;
        if (top < scroll) {
            // Scrolling upwards also reveals the heading that sits above the
            // row ("Most used", "Recently added", or the A-Z letter).
            scroll = index > 0 ? ListItemOffset(index - 1) + ListItemHeight() : 0;
        } else if (bottom > scroll + visibleH) {
            scroll = bottom - visibleH;
        }
        scroll = std::max(0, std::min(scroll, maxScroll));
        if (scroll != current) {
            SetCurrentListScroll(scroll);
            if (hwnd_) InvalidateRect(hwnd_.get(), nullptr, FALSE);
        }
    }

    bool PlaceItemRect(int index, RECT& out) const {
        RECT client{};
        if (index < 0 || index > 1 || !hwnd_ || !GetClientRect(hwnd_.get(), &client)) return false;
        const int leftW = std::min(static_cast<int>(client.right),
                                   metrics_.Scale(Metrics::BASE_LEFT_COL_W));
        const int placeH = metrics_.Scale(Metrics::BASE_PLACE_ITEM_H);
        const int bottomY = static_cast<int>(client.bottom) - BottomPlaceItemCount() * placeH;
        out = RECT{0, bottomY + index * placeH, leftW, bottomY + (index + 1) * placeH};
        return true;
    }

    // Client rectangle of a tile, shared by hit testing, repainting and
    // keyboard navigation so that all three always agree.
    bool GetTileClientRect(int groupIndex, int tileIndex, RECT& out) const {
        if (groupIndex < 0 || groupIndex >= static_cast<int>(layout_.groups.size())) return false;
        const auto& tiles = layout_.groups[groupIndex].tiles;
        if (tileIndex < 0 || tileIndex >= static_cast<int>(tiles.size())) return false;
        const int leftW = metrics_.Scale(Metrics::BASE_LEFT_COL_W);
        const int groupW = Metrics::BASE_COLUMNS_PER_GROUP * metrics_.Scale(Metrics::BASE_TILE_SMALL) +
            (Metrics::BASE_COLUMNS_PER_GROUP - 1) * metrics_.Scale(Metrics::BASE_TILE_GAP);
        const int groupX = leftW + metrics_.Scale(Metrics::BASE_GROUP_PAD_X) +
            groupIndex * (groupW + metrics_.Scale(Metrics::BASE_GROUP_GAP));
        const int tilesY = metrics_.Scale(Metrics::BASE_GROUP_PAD_Y) +
            GroupHeaderHeight(groupIndex) + metrics_.Scale(4);
        out = ComputeTileRect(groupX, tilesY, tiles[tileIndex]);
        return true;
    }

    // A tile scrolled out of the grid viewport must not receive the focus.
    bool IsTileRectReachable(const RECT& tile) const {
        RECT client{};
        if (!hwnd_ || !GetClientRect(hwnd_.get(), &client)) return false;
        RECT viewport{metrics_.Scale(Metrics::BASE_LEFT_COL_W), 0, client.right, client.bottom};
        RECT intersection{};
        return IntersectRect(&intersection, &tile, &viewport) != FALSE;
    }

    bool FocusTargetRect(int area, int index, int group, RECT& out) const {
        RECT client{};
        switch (area) {
            case 0: {
                if (!hwnd_ || !GetClientRect(hwnd_.get(), &client)) return false;
                        const int right = std::min(static_cast<int>(client.right),
                                           metrics_.Scale(Metrics::BASE_LEFT_COL_W)) -
                                  metrics_.Scale(44);
                out = RECT{0, 0, std::max(1, right),
                           metrics_.Scale(Metrics::BASE_USER_HEADER_H)};
                return true;
            }
            case 1: return PlaceItemRect(index, out);
            case 7: return PowerButtonRect(out);
            case 2: return ListItemRect(index, out);
            case 3: return GetTileClientRect(group, index, out);
            default: return false;
        }
    }

    void SetKeyboardFocus(int area, int index, int group) {
        const int oldArea = hoverArea_, oldIndex = hoverIndex_, oldGroup = hoverGroup_;
        hoverArea_ = area;
        hoverIndex_ = index;
        hoverGroup_ = group;
        keyboardNav_ = area >= 0;
        if (area == 3) {
            keyboardTileGroup_ = group;
            keyboardTileIndex_ = index;
        }
        if (area == 2) EnsureListItemVisible(index);
        InvalidateHoverTarget(oldArea, oldIndex, oldGroup);
        InvalidateHoverTarget(area, index, group);
    }

    void ClearKeyboardFocus() {
        if (!keyboardNav_) return;
        const int oldArea = hoverArea_, oldIndex = hoverIndex_, oldGroup = hoverGroup_;
        keyboardNav_ = false;
        hoverArea_ = hoverIndex_ = hoverGroup_ = -1;
        InvalidateHoverTarget(oldArea, oldIndex, oldGroup);
    }

    void ResetKeyboardNavigation() {
        keyboardNav_ = false;
        keyboardTileGroup_ = -1;
        keyboardTileIndex_ = -1;
    }

    void FocusFirstSearchResult() {
        if (!searchResults_.empty()) SetKeyboardFocus(2, 0, -1);
        else ClearKeyboardFocus();
    }

    int FirstPlaceIndex() const { return 0; }

    bool FocusPlace(int index) {
        if (index < 0 || index > 1) return false;
        SetKeyboardFocus(1, index, -1);
        return true;
    }

    bool FocusListRow(int index) {
        const int count = ListItemCount();
        if (count <= 0) return false;
        SetKeyboardFocus(2, std::max(0, std::min(index, count - 1)), -1);
        return true;
    }


    // ---- tile grid ----
    // Picks the reachable tile that best continues the requested direction:
    // the closest one along the axis of travel, with lateral drift penalised.
    bool MoveTileFocus(int dx, int dy) {
        RECT currentRect{};
        if (hoverArea_ != 3 || !GetTileClientRect(hoverGroup_, hoverIndex_, currentRect))
            return FocusTileFromColumn();
        const int fromX = static_cast<int>(currentRect.left + currentRect.right) / 2;
        const int fromY = static_cast<int>(currentRect.top + currentRect.bottom) / 2;
        int bestGroup = -1, bestTile = -1;
        long long bestScore = 0;
        for (size_t gi = 0; gi < layout_.groups.size(); ++gi) {
            const auto& tiles = layout_.groups[gi].tiles;
            for (size_t ti = 0; ti < tiles.size(); ++ti) {
                if (static_cast<int>(gi) == hoverGroup_ && static_cast<int>(ti) == hoverIndex_) continue;
                RECT rect{};
                if (!GetTileClientRect(static_cast<int>(gi), static_cast<int>(ti), rect)) continue;
                if (!IsTileRectReachable(rect)) continue;
                const int centerX = static_cast<int>(rect.left + rect.right) / 2;
                const int centerY = static_cast<int>(rect.top + rect.bottom) / 2;
                const long long along = dx != 0 ? static_cast<long long>(centerX - fromX) * dx
                                                : static_cast<long long>(centerY - fromY) * dy;
                if (along <= 0) continue; // not in the requested direction
                const long long across = dx != 0 ? std::abs(centerY - fromY) : std::abs(centerX - fromX);
                const long long score = along + across * 3;
                if (bestTile < 0 || score < bestScore) {
                    bestScore = score;
                    bestGroup = static_cast<int>(gi);
                    bestTile = static_cast<int>(ti);
                }
            }
        }
        if (bestTile >= 0) {
            SetKeyboardFocus(3, bestTile, bestGroup);
            return true;
        }
        if (dx < 0) return FocusLeftColumnFromTile(); // leaving the grid on its left
        return false;
    }

    // Enters the tile grid from the left column, keeping the vertical position
    // or, when available, the tile the grid was last left from.
    bool FocusTileFromColumn() {
        RECT remembered{};
        if (GetTileClientRect(keyboardTileGroup_, keyboardTileIndex_, remembered) &&
            IsTileRectReachable(remembered)) {
            SetKeyboardFocus(3, keyboardTileIndex_, keyboardTileGroup_);
            return true;
        }
        RECT origin{};
        const int wantedY = FocusTargetRect(hoverArea_, hoverIndex_, hoverGroup_, origin)
            ? static_cast<int>(origin.top + origin.bottom) / 2 : 0;
        int bestGroup = -1, bestTile = -1;
        long long bestScore = 0;
        for (size_t gi = 0; gi < layout_.groups.size(); ++gi) {
            const auto& tiles = layout_.groups[gi].tiles;
            for (size_t ti = 0; ti < tiles.size(); ++ti) {
                RECT rect{};
                if (!GetTileClientRect(static_cast<int>(gi), static_cast<int>(ti), rect)) continue;
                if (!IsTileRectReachable(rect)) continue;
                const int centerY = static_cast<int>(rect.top + rect.bottom) / 2;
                const long long score =
                    static_cast<long long>(std::abs(centerY - wantedY)) * 4 + rect.left;
                if (bestTile < 0 || score < bestScore) {
                    bestScore = score;
                    bestGroup = static_cast<int>(gi);
                    bestTile = static_cast<int>(ti);
                }
            }
        }
        if (bestTile < 0) return false;
        SetKeyboardFocus(3, bestTile, bestGroup);
        return true;
    }

    // Returns from the tile grid to the row of the left column at the same height.
    bool FocusLeftColumnFromTile() {
        RECT tileRect{};
        int wantedY = -1;
        if (GetTileClientRect(hoverGroup_, hoverIndex_, tileRect))
            wantedY = static_cast<int>(tileRect.top + tileRect.bottom) / 2;
        RECT viewport{};
        if (ListItemCount() > 0 && ListViewportRect(viewport)) {
            int index = 0;
            if (wantedY >= 0) {
                const int clampedY = std::max(static_cast<int>(viewport.top),
                    std::min(wantedY, static_cast<int>(viewport.bottom) - 1));
                index = std::max(0, ListIndexAtOffset(clampedY - static_cast<int>(viewport.top) +
                                                      CurrentListScroll()));
            }
            return FocusListRow(index);
        }
        return FocusPlace(FirstPlaceIndex());
    }

    // ---- movement ----
    // First target when navigation starts without a highlight.
    void FocusFirstTarget(int direction) {
        const int count = ListItemCount();
        if (count > 0) {
            SetKeyboardFocus(2, direction < 0 ? count - 1 : 0, -1);
            return;
        }
        if (!FocusPlace(direction < 0 ? 1 : FirstPlaceIndex())) FocusTileFromColumn();
    }

    void MoveFocusVertical(int delta) {
        if (!keyboardNav_ || hoverArea_ < 0) {
            FocusFirstTarget(delta);
            return;
        }
        switch (hoverArea_) {
            case 0: // account button: down to the list, up to the power button
                if (delta > 0) {
                    if (!FocusListRow(0)) FocusPlace(FirstPlaceIndex());
                } else {
                    SetKeyboardFocus(7, -1, -1);
                }
                return;
            case 7: // power button: only back down to the account button
                if (delta > 0) SetKeyboardFocus(0, -1, -1);
                return;
            case 1: {
                const int next = hoverIndex_ + delta;
                if (next >= 0 && next <= 1) {
                    SetKeyboardFocus(1, next, -1);
                    return;
                }
                if (delta < 0) {
                    const int count = ListItemCount();
                    if (count > 0) FocusListRow(count - 1);
                    else SetKeyboardFocus(0, -1, -1);
                }
                return;
            }
            case 2: {
                const int count = ListItemCount();
                const int next = hoverIndex_ + delta;
                if (next >= 0 && next < count) {
                    SetKeyboardFocus(2, next, -1);
                    return;
                }
                if (delta < 0) SetKeyboardFocus(0, -1, -1); // above the list: account header
                else if (delta < 0) FocusPlace(1);                            // narrow view: search box
                else FocusPlace(FirstPlaceIndex());                           // below the list: bottom bar
                return;
            }
            case 3: MoveTileFocus(0, delta); return;
            default: FocusFirstTarget(delta); return;
        }
    }

    void MoveFocusHorizontal(int delta) {
        if (!keyboardNav_ || hoverArea_ < 0) {
            if (delta > 0 && FocusTileFromColumn()) return;
            FocusFirstTarget(1);
            return;
        }
        switch (hoverArea_) {
            case 0:
            case 7:
            case 1:
            case 2:
                if (delta > 0) FocusTileFromColumn(); // step into the tile grid
                return;
            case 3: MoveTileFocus(delta, 0); return;
            default: return;
        }
    }

    void MoveFocusPage(int delta) {
        if (keyboardNav_ && hoverArea_ == 3) { // in the grid a page is one row
            MoveTileFocus(0, delta);
            return;
        }
        RECT viewport{};
        const int count = ListItemCount();
        if (count <= 0 || !ListViewportRect(viewport)) {
            MoveFocusVertical(delta);
            return;
        }
        const int rows = std::max(1, static_cast<int>(viewport.bottom - viewport.top) /
                                         std::max(1, ListItemHeight()) - 1);
        const int current = (keyboardNav_ && hoverArea_ == 2) ? hoverIndex_
                                                              : (delta > 0 ? -1 : count);
        const int next = std::max(0, std::min(current + delta * rows, count - 1));
        SetKeyboardFocus(2, next, -1);
    }

    void MoveFocusToEdge(bool last) {
        if (keyboardNav_ && hoverArea_ == 3 && hoverGroup_ >= 0 &&
            hoverGroup_ < static_cast<int>(layout_.groups.size())) {
            const auto& tiles = layout_.groups[hoverGroup_].tiles;
            int best = -1;
            for (size_t ti = 0; ti < tiles.size(); ++ti) {
                if (best < 0) { best = static_cast<int>(ti); continue; }
                const Tile& candidate = tiles[ti];
                const Tile& current = tiles[best];
                const bool better = last
                    ? (candidate.row > current.row ||
                       (candidate.row == current.row && candidate.col > current.col))
                    : (candidate.row < current.row ||
                       (candidate.row == current.row && candidate.col < current.col));
                if (better) best = static_cast<int>(ti);
            }
            if (best >= 0) {
                SetKeyboardFocus(3, best, hoverGroup_);
                return;
            }
        }
        const int count = ListItemCount();
        if (count > 0) {
            SetKeyboardFocus(2, last ? count - 1 : 0, -1);
            return;
        }
        FocusPlace(last ? 1 : FirstPlaceIndex());
    }

    // Tab and Shift+Tab walk the areas of the menu in a fixed order.
    void MoveFocusToNextArea(int delta) {
        constexpr int kStops = 6; // account button, power button, list, bottom bar, search box, tiles
        int current;
        switch (keyboardNav_ ? hoverArea_ : -1) {
            case 0: current = 0; break;
            case 7: current = 1; break;
            case 2:
            case 6: current = 2; break;
            case 1: current = hoverIndex_ == 1 ? 4 : 3; break;
            case 3: current = 5; break;
            default: current = delta > 0 ? 0 : kStops; break;
        }
        for (int step = 1; step <= kStops; ++step) {
            const int stop = ((current + delta * step) % kStops + kStops) % kStops;
            switch (stop) {
                case 0:
                    SetKeyboardFocus(0, -1, -1);
                    return;
                case 1:
                    SetKeyboardFocus(7, -1, -1);
                    return;
                case 2:
                    if (FocusListRow(0)) {
                        return;
                    }
                    break;
                case 3:
                    if (FocusPlace(0)) return;
                    break;
                case 4:
                    if (FocusPlace(1)) return;
                    break;
                default:
                    if (FocusTileFromColumn()) return;
                    break;
            }
        }
    }

    // ---- activation ----
    // Flyouts opened from the keyboard are anchored to the focused element.
    POINT FocusAnchorPoint() const {
        RECT rect{};
        if (!FocusTargetRect(hoverArea_, hoverIndex_, hoverGroup_, rect)) return POINT{0, 0};
        return POINT{rect.left + (rect.right - rect.left) / 2,
                     rect.top + (rect.bottom - rect.top) / 2};
    }

    void ActivateKeyboardFocus() {
        if (!keyboardNav_ || hoverArea_ < 0) {
            // No highlight: Enter keeps launching the best search match.
            if (viewMode_ == ViewMode::Search && !searchResults_.empty())
                LaunchCatalogEntry(searchResults_[0]);
            return;
        }
        ActivateItem(hoverArea_, hoverIndex_, hoverGroup_, FocusAnchorPoint(), false);
    }

    void ShowKeyboardContextMenu() {
        if (!keyboardNav_ || hoverArea_ < 0) return;
        const POINT anchor = FocusAnchorPoint();
        switch (hoverArea_) {
            case 0: ShowUserMenu(); return;
            case 7: ShowPowerMenu(); return;
            case 2:
                if (hoverIndex_ >= 0) ShowAppContextMenu(anchor, hoverIndex_);
                return;
            case 3:
                if (hoverGroup_ >= 0 && hoverIndex_ >= 0)
                    ShowTileContextMenu(anchor, hoverGroup_, hoverIndex_);
                return;
            default: return;
        }
    }

    // ---- focus ring ----
    // Tiles already get the white border of the hover state, which is also the
    // focus look of the original menu; the other areas receive a thin outline
    // on top of their highlight.
    void DrawKeyboardFocusRing(HDC hdc) {
        if (!keyboardNav_ || hoverArea_ < 0 || hoverArea_ == 3) return;
        RECT focus{};
        if (!FocusTargetRect(hoverArea_, hoverIndex_, hoverGroup_, focus)) return;
        if (hoverArea_ == 2 || hoverArea_ == 6) {
            // Rows and A-Z cells scroll: clip the outline to the visible area.
            RECT viewport{}, visible{};
            if (!ListViewportRect(viewport)) return;
            if (!IntersectRect(&visible, &focus, &viewport)) return;
            focus = visible;
        }
        const int thickness = std::max(1, metrics_.Scale(1));
        if (focus.right - focus.left <= 2 * thickness ||
            focus.bottom - focus.top <= 2 * thickness) return;
        UniquePen pen(CreatePen(PS_SOLID, thickness, RGB(255, 255, 255)));
        if (!pen) return;
        HBRUSH hollow = static_cast<HBRUSH>(GetStockObject(NULL_BRUSH));
        ScopedSelectObject selectPen(hdc, pen.get());
        ScopedSelectObject selectBrush(hdc, hollow);
        const int inset = thickness; // keep the outline inside the element
        Rectangle(hdc, focus.left + inset, focus.top + inset,
                  focus.right - inset, focus.bottom - inset);
    }

    void FilterSearch() {
        searchResults_.clear();
        if (searchQuery_.empty()) return;
        std::wstring q = searchQuery_;
        std::transform(q.begin(), q.end(), q.begin(), ::towlower);

        for (const auto& a : catalog_.Apps()) {
            std::wstring name = a.name;
            std::transform(name.begin(), name.end(), name.begin(), ::towlower);
            if (name.find(q) != std::wstring::npos) {
                searchResults_.push_back(a);
            }
        }
    }

    // ===================== DOUBLE-BUFFERED RENDERING =====================
    void Render(HDC hdc, const RECT& rcPaint) {
        RECT rcClient{};
        GetClientRect(hwnd_.get(), &rcClient);

        const int width = static_cast<int>(rcClient.right);
        const int height = static_cast<int>(rcClient.bottom);
        if (width <= 0 || height <= 0) return;
        if (!renderDc_) renderDc_.reset(CreateCompatibleDC(hdc));
        if (!renderDc_) return;
        if (!renderBitmap_ || renderBufferWidth_ != width || renderBufferHeight_ != height) {
            renderBitmap_.reset(CreateCompatibleBitmap(hdc, width, height));
            if (!renderBitmap_) { renderBufferWidth_ = renderBufferHeight_ = 0; return; }
            renderBufferWidth_ = width;
            renderBufferHeight_ = height;
        }
        ScopedSelectObject sBmp(renderDc_.get(), renderBitmap_.get());
        ScopedSaveDC savedDc(renderDc_.get());
        IntersectClipRect(renderDc_.get(), rcPaint.left, rcPaint.top, rcPaint.right, rcPaint.bottom);

        // GDI solid fills are cheaper than creating GDI+ Graphics objects for
        // each background on every hover/live-tile frame. One flat Metro
        // background covers the tile pane (DirectStart paints the Update 3
        // menu with the Start screen DUI color), while the left column sits
        // on the same color darkened about one third, as on the leaked RT
        // Update 3 menu, so the white list text keeps its contrast. A subtle
        // lighter rim replaces the 1507 dark frame.
        const COLORREF menuBackground = ResolveMenuBackgroundColor(settings_);
        UniqueBrush background(CreateSolidBrush(menuBackground));
        UniqueBrush leftBackground(CreateSolidBrush(
            ShadeColor(menuBackground, -0.32f)));
        UniqueBrush borderBrush(CreateSolidBrush(BlendColor(menuBackground, RGB(255, 255, 255), 0.22f)));
        FillRect(renderDc_.get(), &rcClient, background.get());

        int leftW = metrics_.Scale(Metrics::BASE_LEFT_COL_W);
        RECT rcLeft = { 0, 0, leftW, rcClient.bottom };
        FillRect(renderDc_.get(), &rcLeft, leftBackground.get());
        if (TilesHiddenNarrow()) {
            // No tiles pinned: the window is one full-height left column and
            // the strip right of it joins the column color.
            RECT rcRest = { leftW, 0, rcClient.right, rcClient.bottom };
            FillRect(renderDc_.get(), &rcRest, leftBackground.get());
        }
        FrameRect(renderDc_.get(), &rcClient, borderBrush.get());

        ScopedBkMode sBk(renderDc_.get(), TRANSPARENT);
        DrawLeftColumn(renderDc_.get(), rcLeft);

        {
            // The tiles pane exists whenever tiles are pinned (DrawTiles is a
            // no-op with none).
            RECT rcRight = { leftW, 0, rcClient.right, rcClient.bottom };
            DrawTiles(renderDc_.get(), rcRight);
        }
        DrawKeyboardFocusRing(renderDc_.get());
        DrawDragPreview(renderDc_.get());
        if (!savedDc) SelectClipRgn(renderDc_.get(), nullptr);

        BitBlt(hdc, rcPaint.left, rcPaint.top,
               rcPaint.right - rcPaint.left, rcPaint.bottom - rcPaint.top,
               renderDc_.get(), rcPaint.left, rcPaint.top, SRCCOPY);
    }

    bool DrawCircularProfilePhoto(HDC hdc, Gdiplus::Bitmap* source,
                                  int x, int y, int size) const {
        if (!hdc || !source || source->GetLastStatus() != Gdiplus::Ok || size <= 0) return false;
        const UINT imageW = source->GetWidth(), imageH = source->GetHeight();
        if (!imageW || !imageH || imageW > static_cast<UINT>(INT_MAX) ||
            imageH > static_cast<UINT>(INT_MAX)) return false;
        constexpr int kSupersample = 4;
        const int highSize = size * kSupersample;
        Gdiplus::Bitmap avatar(highSize, highSize, PixelFormat32bppARGB);
        if (avatar.GetLastStatus() != Gdiplus::Ok) return false;
        Gdiplus::Graphics graphics(&avatar);
        Gdiplus::GraphicsPath clip;
        if (graphics.GetLastStatus() != Gdiplus::Ok ||
            graphics.Clear(Gdiplus::Color(0, 0, 0, 0)) != Gdiplus::Ok) return false;
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        if (clip.AddEllipse(0.5f, 0.5f, static_cast<REAL>(highSize - 1),
                            static_cast<REAL>(highSize - 1)) != Gdiplus::Ok ||
            graphics.SetClip(&clip, Gdiplus::CombineModeReplace) != Gdiplus::Ok) return false;
        const UINT cropSide = (std::min)(imageW, imageH);
        const INT cropX = static_cast<INT>((imageW - cropSide) / 2);
        const INT cropY = static_cast<INT>((imageH - cropSide) / 2);
        const bool copied = graphics.DrawImage(source, Gdiplus::Rect(0, 0, highSize, highSize),
            cropX, cropY, static_cast<INT>(cropSide), static_cast<INT>(cropSide),
            Gdiplus::UnitPixel) == Gdiplus::Ok;
        graphics.ResetClip();
        if (!copied) return false;
        Gdiplus::Pen border(Gdiplus::Color(220, 255, 255, 255),
            (std::max<REAL>)(1.0f, static_cast<REAL>(metrics_.dpi) / 96.0f) * kSupersample);
        if (graphics.DrawEllipse(&border, 2.0f, 2.0f,
                                 static_cast<REAL>(highSize - 4),
                                 static_cast<REAL>(highSize - 4)) != Gdiplus::Ok) return false;
        Gdiplus::Graphics target(hdc);
        if (target.GetLastStatus() != Gdiplus::Ok) return false;
        target.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        target.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        return target.DrawImage(&avatar, Gdiplus::Rect(x, y, size, size),
            0, 0, highSize, highSize, Gdiplus::UnitPixel) == Gdiplus::Ok;
    }

    void DrawLeftColumn(HDC hdc, const RECT& rcLeft) {
        int leftW = rcLeft.right - rcLeft.left;
        int userH = metrics_.Scale(Metrics::BASE_USER_HEADER_H);

        // 1. Header row, in the Windows RT 8.1 Update 3 arrangement (DirectStart):
        //    the account button on the left, the power button on the right.
        //    In the narrow All-apps view the header is gone and the list
        //    starts right below the menu's top edge, as in the leaked photos.
        {
        RECT rcUser = { 0, 0, leftW - metrics_.Scale(44), userH };
        RECT paintClip{}, headerIntersection{};
        const bool headerNeedsPaint = GetClipBox(hdc, &paintClip) != ERROR &&
                                      IntersectRect(&headerIntersection, &paintClip, &rcUser);
        if (hoverArea_ == 0) {
            UniqueBrush brHov(CreateSolidBrush(HoverFill(0.13f)));
            FillRect(hdc, &rcUser, brHov.get());
        }

        // Real account photo (loaded off the UI thread). If the Shell exposes no
        // valid photo, the bundled fallback is kept without blocking the menu.
        const int avSize = metrics_.Scale(26);
        const int avX = metrics_.Scale(10);
        const int avY = (userH - avSize) / 2;
        if (headerNeedsPaint) {
            bool drewProfilePhoto = false;
            if (g_profilePhoto && g_profilePhoto->GetLastStatus() == Gdiplus::Ok)
                drewProfilePhoto = DrawCircularProfilePhoto(hdc, g_profilePhoto.get(), avX, avY, avSize);
            if (!drewProfilePhoto && g_defaultProfileAvatar)
                drewProfilePhoto = DrawCircularProfilePhoto(hdc, g_defaultProfileAvatar.get(), avX, avY, avSize);
            // If GDI+ cannot render either source, leave the avatar area blank rather
            // than substitute the old hand-drawn approximation.
        }

        // User name: resolved once by ProfilePhotoWorker (a domain lookup must
        // never run inside WM_PAINT); only the cached string is drawn here.
        // Privacy mode avoids even reading the real name and replaces it with
        // the localized generic "Utente" label, so the header always shows a
        // name (screenshots, recordings and streams stay generic).
        const wchar_t* userNameToDisplay = Ui(UiText::DefaultUser);
        if (!settings_.privacyMode && !accountDisplayName_.empty())
            userNameToDisplay = accountDisplayName_.c_str();

        RECT rcName = { avX + avSize + metrics_.Scale(10), 0, leftW - metrics_.Scale(48), userH };
        bool drewUserName = false;
        if (headerNeedsPaint) {
        {
            Gdiplus::Graphics graphics(hdc);
            // Segoe UI Light, the Update 3 menu's typeface for the account
            // name; fall back to plain Segoe UI where the Light family is
            // not installed.
            Gdiplus::FontFamily lightFamily(L"Segoe UI Light");
            Gdiplus::FontFamily regularFamily(L"Segoe UI");
            const Gdiplus::FontFamily* drawFamily =
                lightFamily.GetLastStatus() == Gdiplus::Ok ? &lightFamily :
                regularFamily.GetLastStatus() == Gdiplus::Ok ? &regularFamily : nullptr;
            Gdiplus::Font font(drawFamily, static_cast<REAL>(metrics_.Scale(20)),
                               Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
            Gdiplus::StringFormat format;
            Gdiplus::SolidBrush textBrush(Gdiplus::Color(255, 255, 255, 255));
            format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
            format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            format.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
            graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
            if (graphics.GetLastStatus() == Gdiplus::Ok && drawFamily &&
                font.GetLastStatus() == Gdiplus::Ok) {
                Gdiplus::RectF layout(static_cast<REAL>(rcName.left), 0.0f,
                    static_cast<REAL>(rcName.right - rcName.left), static_cast<REAL>(userH));
                drewUserName = graphics.DrawString(userNameToDisplay, -1, &font, layout, &format, &textBrush) == Gdiplus::Ok;
            }
        }
        if (!drewUserName) {
            ScopedSelectObject sFont(hdc, fontLight_.get());
            ScopedTextColor sCol(hdc, RGB(255, 255, 255));
            DrawTextW(hdc, userNameToDisplay, -1, &rcName, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }
        }

        // Power button: a 30x30 glyph button at the right edge of the header
        // row (DirectStart PowerButton), opening the power menu.
        RECT rcPower{};
        if (PowerButtonRect(rcPower)) {
            if (hoverArea_ == 7) {
                UniqueBrush brHov(CreateSolidBrush(HoverFill(0.13f)));
                FillRect(hdc, &rcPower, brHov.get());
            }
            if (GetClipBox(hdc, &paintClip) != ERROR &&
                IntersectRect(&headerIntersection, &paintClip, &rcPower)) {
                const int powerGlyphX = rcPower.left +
                    ((rcPower.right - rcPower.left) - metrics_.Scale(16)) / 2;
                DrawPlaceGlyph(hdc, 2, rcPower, powerGlyphX);
            }
        }

        }

        // 2. Bottom bar, in the Update 3 order (DirectStart): the All apps
        //    toggle above the white search box.
        int placeH = metrics_.Scale(Metrics::BASE_PLACE_ITEM_H);
        int bottomH = BottomPlaceItemCount() * placeH;
        int bottomY = rcLeft.bottom - bottomH;

        const bool allAppsView = viewMode_ == ViewMode::AllApps;
        {
            RECT rcItem = { 0, bottomY, leftW, bottomY + placeH };
            if (hoverArea_ == 1 && hoverIndex_ == 0) {
                UniqueBrush brHov(CreateSolidBrush(HoverFill(0.30f)));
                FillRect(hdc, &rcItem, brHov.get());
            }

            // Draw the toggle glyph: the right-pointing E2B7 arrow (or the
            // left-pointing E2B6 back arrow), 5 px from the left edge like
            // DirectStart's ToggleButtonGlyph, with the label at 40 px.
            DrawPlaceGlyph(hdc, 3, rcItem, metrics_.Scale(6));

            RECT rcText = { metrics_.Scale(40), rcItem.top, leftW - metrics_.Scale(8), rcItem.bottom };
            ScopedSelectObject sF(hdc, fontLight_.get());
            ScopedTextColor sC(hdc, RGB(255, 255, 255));
            DrawTextW(hdc, allAppsView ? Ui(UiText::Back) : Ui(UiText::AllApps), -1, &rcText,
                      DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        }
        {
            RECT rcSearch = { 0, bottomY + placeH, leftW, bottomY + 2 * placeH };
            DrawSearchBox(hdc, rcSearch);
        }

        // 3. Scrollable middle section (Most used / All apps / Search)
        RECT rcScroll = { 0, ListAreaTopPx(), leftW, bottomY };
        UniqueRegion rgnClip(CreateRectRgn(rcScroll.left, rcScroll.top, rcScroll.right, rcScroll.bottom));
        SelectClipRgn(hdc, rgnClip.get());

        if (EffectiveViewMode() == ViewMode::Normal) {
            DrawNormalAppList(hdc, rcScroll);
        } else if (EffectiveViewMode() == ViewMode::AllApps) {
            DrawAllApps(hdc, rcScroll);
        } else if (EffectiveViewMode() == ViewMode::Search) {
            DrawSearchResults(hdc, rcScroll);
        }

        SelectClipRgn(hdc, nullptr);
    }

    // Client rectangle of the power button in the header row.
    bool PowerButtonRect(RECT& out) const {
        RECT client{};
        if (!hwnd_ || !GetClientRect(hwnd_.get(), &client)) return false;
        const int leftW = std::min(static_cast<int>(client.right),
                                   metrics_.Scale(Metrics::BASE_LEFT_COL_W));
        const int userH = metrics_.Scale(Metrics::BASE_USER_HEADER_H);
        const int size = metrics_.Scale(30);
        out = RECT{ leftW - metrics_.Scale(38), (userH - size) / 2,
                    leftW - metrics_.Scale(8), (userH + size) / 2 };
        return true;
    }

    // The white search box of the Update 3 menu (DirectStart SearchBorder):
    // white fill, soft dark rim, grey placeholder, black query with a
    // blinking caret, and the magnifier glyph at the right.
    void DrawSearchBox(HDC hdc, const RECT& rcRow) {
        // The RT Update 3 search row is drawn straight on the darkened left
        // column - no white box, no border, no slab of any kind: only the
        // hint, the typed query and the magnifier, like the other rows of
        // the column. The colors blend with the column so the row reads as
        // part of it.
        const COLORREF columnColor =
            ShadeColor(ResolveMenuBackgroundColor(settings_), -0.32f);
        const COLORREF hintColor = BlendColor(columnColor, RGB(255, 255, 255), 0.55f);

        const bool searching = viewMode_ == ViewMode::Search;
        RECT rcText = { rcRow.left + metrics_.Scale(15), rcRow.top,
                        rcRow.right - metrics_.Scale(30), rcRow.bottom };
        ScopedSelectObject sFont(hdc, fontNormal_.get());
        if (searching && !searchQuery_.empty()) {
            if (searchAllSelected_) {
                // Ctrl+A selected the whole query: highlight it with the accent.
                SIZE querySize{};
                GetTextExtentPoint32W(hdc, searchQuery_.c_str(),
                                      static_cast<int>(searchQuery_.size()), &querySize);
                RECT rcSel = { rcText.left, rcRow.top + metrics_.Scale(4),
                               std::min(rcText.right, rcText.left + querySize.cx + metrics_.Scale(4)),
                               rcRow.bottom - metrics_.Scale(4) };
                UniqueBrush selectionBrush(CreateSolidBrush(GetSystemAccentColor(settings_.classicAccent)));
                if (selectionBrush) FillRect(hdc, &rcSel, selectionBrush.get());
                ScopedTextColor sCol(hdc, RGB(255, 255, 255));
                RECT rcSelText = rcSel;
                rcSelText.left += metrics_.Scale(2);
                DrawTextW(hdc, searchQuery_.c_str(), -1, &rcSelText,
                          DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            } else {
                ScopedTextColor sCol(hdc, RGB(255, 255, 255));
                DrawTextW(hdc, searchQuery_.c_str(), -1, &rcText,
                          DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                // Blinking caret right after the query, Win7-style.
                SIZE querySize{};
                GetTextExtentPoint32W(hdc, searchQuery_.c_str(),
                                      static_cast<int>(searchQuery_.size()), &querySize);
                if ((GetTickCount() / 530) % 2 == 0) {
                    const int caretX = std::min(rcText.left + querySize.cx + 1, rcText.right - 1);
                    RECT rcCaret = { caretX, rcRow.top + metrics_.Scale(9),
                                     caretX + std::max(1, metrics_.Scale(1)),
                                     rcRow.bottom - metrics_.Scale(9) };
                    UniqueBrush caretBrush(CreateSolidBrush(RGB(255, 255, 255)));
                    if (caretBrush) FillRect(hdc, &rcCaret, caretBrush.get());
                }
            }
        } else {
            ScopedTextColor sCol(hdc, hintColor);
            DrawTextW(hdc, Ui(UiText::SearchPlaceholder), -1, &rcText,
                      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }
        DrawSearchGlyph(hdc, rcRow);
    }

    // The magnifier at the right end of the search row, 10 px from the edge
    // like DirectStart's SearchGlyph. Mirrored from DirectStart's
    // searchglyph.png: the lens sits at the top right and the handle runs to
    // the bottom left, so the glass looks to the right. The stroke is a light
    // gray blended with the left column, since the row has no white field
    // behind it anymore.
    void DrawSearchGlyph(HDC hdc, const RECT& rcRow) {
        if (!g_gdiplusToken) return;
        Gdiplus::Graphics graphics(hdc);
        if (graphics.GetLastStatus() != Gdiplus::Ok) return;
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        const REAL size = static_cast<REAL>(metrics_.Scale(12));
        const REAL x = static_cast<REAL>(rcRow.right) - size - static_cast<REAL>(metrics_.Scale(10));
        const REAL y = static_cast<REAL>((rcRow.top + rcRow.bottom) / 2) - size / 2.0f;
        const COLORREF glyphColor = BlendColor(
            ShadeColor(ResolveMenuBackgroundColor(settings_), -0.32f),
            RGB(255, 255, 255), 0.62f);
        Gdiplus::Pen pen(Gdiplus::Color(255, GetRValue(glyphColor), GetGValue(glyphColor), GetBValue(glyphColor)),
            std::max<REAL>(1.25f, static_cast<REAL>(metrics_.dpi) / 96.0f));
        graphics.DrawEllipse(&pen, x + size * 0.22f, y, size * 0.78f, size * 0.78f);
        graphics.DrawLine(&pen, x + size * 0.40f, y + size * 0.62f, x, y + size);
    }

    void DrawPlaceGlyph(HDC hdc, int index, const RECT& rcItem, int glyphX = -1) {
        const REAL x = static_cast<REAL>(glyphX >= 0 ? glyphX : metrics_.Scale(18));
        const REAL sz = static_cast<REAL>(metrics_.Scale(16));
        const REAL u = sz / 16.0f;
        const REAL rowHeight = static_cast<REAL>(rcItem.bottom - rcItem.top);
        const REAL y = static_cast<REAL>(rcItem.top) + (rowHeight - sz) / 2.0f;
        Gdiplus::Graphics graphics(hdc);
        if (graphics.GetLastStatus() != Gdiplus::Ok) return;
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        Gdiplus::Pen pen(Gdiplus::Color(255, 230, 230, 230),
            std::max<REAL>(1.25f, static_cast<REAL>(metrics_.dpi) / 96.0f));
        pen.SetStartCap(Gdiplus::LineCapRound);
        pen.SetEndCap(Gdiplus::LineCapRound);
        pen.SetLineJoin(Gdiplus::LineJoinRound);

        if (index == 3) { // All apps / Back: the RT Update 3 toggle glyphs.
            // DirectStart labels the toggle with the Segoe UI Symbol
            // characters U+E2B7 ("All apps", a right-pointing arrow) and
            // U+E2B6 ("Back", a left-pointing one); both are plain arrows, so
            // they are drawn as vectors on the same 16 px grid as the glyph
            // instead of depending on the symbol font being installed.
            const REAL midY = y + 8.0f * u;
            if (viewMode_ == ViewMode::AllApps) {
                // Back (U+E2B6): a left-pointing arrow.
                graphics.DrawLine(&pen, x + 2.0f * u, midY, x + 13.5f * u, midY);
                graphics.DrawLine(&pen, x + 2.0f * u, midY, x + 7.5f * u, y + 2.5f * u);
                graphics.DrawLine(&pen, x + 2.0f * u, midY, x + 7.5f * u, y + 13.5f * u);
            } else {
                // All apps (U+E2B7): a right-pointing arrow.
                graphics.DrawLine(&pen, x + 2.5f * u, midY, x + 14.0f * u, midY);
                graphics.DrawLine(&pen, x + 14.0f * u, midY, x + 8.5f * u, y + 2.5f * u);
                graphics.DrawLine(&pen, x + 14.0f * u, midY, x + 8.5f * u, y + 13.5f * u);
            }
        } else if (index == 2) { // Power
            graphics.DrawArc(&pen, x + 2.0f * u, y + 2.0f * u,
                             sz - 4.0f * u, sz - 4.0f * u, 315.0f, 270.0f);
            graphics.DrawLine(&pen, x + sz / 2.0f, y + 1.0f * u,
                              x + sz / 2.0f, y + sz / 2.0f + 0.5f * u);
        } else if (index == 1) { // Settings: geometric gear
            Gdiplus::PointF teeth[16];
            const REAL cx = x + sz / 2.0f, cy = y + sz / 2.0f;
            for (int i = 0; i < 16; ++i) {
                const REAL angle = static_cast<REAL>(i) * 3.14159265f / 8.0f - 1.5707963f;
                const REAL radius = (i % 2 == 0) ? sz * 0.46f : sz * 0.34f;
                teeth[i] = {cx + std::cos(angle) * radius, cy + std::sin(angle) * radius};
            }
            Gdiplus::GraphicsPath gear;
            gear.AddPolygon(teeth, ARRAYSIZE(teeth));
            graphics.DrawPath(&pen, &gear);
            graphics.DrawEllipse(&pen, cx - sz * 0.13f, cy - sz * 0.13f, sz * 0.26f, sz * 0.26f);
        } else if (index == 0) { // File Explorer: folder with front flap
            Gdiplus::PointF folderPts[] = {
                {x + 0.5f * u,  y + 1.5f * u},
                {x + 6.5f * u,  y + 1.5f * u},
                {x + 8.0f * u,  y + 3.0f * u},
                {x + 15.5f * u, y + 3.0f * u},
                {x + 15.5f * u, y + 14.5f * u},
                {x + 0.5f * u,  y + 14.5f * u}
            };
            Gdiplus::GraphicsPath folder;
            folder.AddPolygon(folderPts, ARRAYSIZE(folderPts));
            graphics.DrawPath(&pen, &folder);

            Gdiplus::PointF archPts[] = {
                {x + 2.7f * u,  y + 8.0f * u},
                {x + 13.3f * u, y + 8.0f * u},
                {x + 13.3f * u, y + 14.5f * u},
                {x + 11.5f * u, y + 14.5f * u},
                {x + 11.5f * u, y + 9.8f * u},
                {x + 4.5f * u,  y + 9.8f * u},
                {x + 5.3f * u,  y + 14.5f * u},
                {x + 2.7f * u,  y + 14.5f * u}
            };
            Gdiplus::GraphicsPath arch;
            arch.AddPolygon(archPts, ARRAYSIZE(archPts));
            Gdiplus::SolidBrush archBrush(Gdiplus::Color(255, 230, 230, 230));
            graphics.FillPath(&archBrush, &arch);
        }
    }

    void DrawNormalAppList(HDC hdc, const RECT& rcArea) {
        const int itemH = metrics_.Scale(Metrics::BASE_APP_ITEM_H);
        int curY = rcArea.top + metrics_.Scale(8) - mainListScrollY_;
        int idx = 0;
        auto drawHeader = [&](const wchar_t* text) {
            RECT r{metrics_.Scale(16), curY, rcArea.right, curY + metrics_.Scale(22)};
            if (curY + metrics_.Scale(22) >= rcArea.top && curY <= rcArea.bottom) {
                ScopedSelectObject sf(hdc, fontSmall_.get());
                ScopedTextColor sc(hdc, RGB(160,160,160));
                DrawTextW(hdc, text, -1, &r, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
            }
            curY += metrics_.Scale(24);
        };
        auto drawApp = [&](const AppEntry& app) {
            if (curY + itemH >= rcArea.top && curY <= rcArea.bottom) {
                RECT item{0, curY, rcArea.right, curY + itemH};
                if (hoverArea_ == 2 && hoverIndex_ == idx) {
                    UniqueBrush hover(CreateSolidBrush(HoverFill(0.16f))); FillRect(hdc,&item,hover.get());
                }
                const int iconSize=metrics_.Scale(Metrics::BASE_ICON_SIZE);
                DrawAppIconOrFallback(hdc,app.hIcon,metrics_.Scale(12),curY+(itemH-iconSize)/2,iconSize);
                RECT text{metrics_.Scale(52),curY,rcArea.right-metrics_.Scale(8),curY+itemH};
                ScopedSelectObject sf(hdc,fontLight_.get()); ScopedTextColor sc(hdc,RGB(255,255,255));
                DrawTextW(hdc,app.name.c_str(),-1,&text,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
            }
            curY += itemH; ++idx;
        };
        drawHeader(Ui(UiText::MostUsed));
        for (const auto& app : catalog_.MostUsed()) drawApp(app);
        if (!catalog_.RecentlyAdded().empty()) {
            curY += metrics_.Scale(8);
            drawHeader(Ui(UiText::RecentlyAdded));
            for (const auto& app : catalog_.RecentlyAdded()) drawApp(app);
        }
        const int areaTop = static_cast<int>(rcArea.top);
        const int visibleHeight = static_cast<int>(rcArea.bottom - rcArea.top);
        totalMainListH_ = std::max(0, curY + mainListScrollY_ - areaTop);
        const int maxScroll = std::max(0, totalMainListH_ - visibleHeight);
        mainListScrollY_ = std::max(0,std::min(mainListScrollY_,maxScroll));
        DrawMainListScrollbar(hdc, rcArea);
    }

    void DrawAllApps(HDC hdc, const RECT& rcArea) {
        // Win7-style All Programs list: flat alphabetical rows with no letter
        // headers, compact 30 px rows, 16 px icons, folders interleaved with
        // the loose apps and expanding in place below their row.
        EnsureAllAppsRows();
        const auto& sections = catalog_.Sections();
        int curY = rcArea.top - allAppsScrollY_;
        const int itemH = metrics_.Scale(Metrics::BASE_ALLAPPS_ITEM_H);
        const int iconSz = metrics_.Scale(Metrics::BASE_ALLAPPS_ICON);
        const int textX = metrics_.Scale(Metrics::BASE_ALLAPPS_TEXT_X);
        const int textRight = rcArea.right - metrics_.Scale(26); // scrollbar column stays clear
        int totalH = 0;
        int renderIdx = 0;

        auto rowVisible = [&](int y) {
            return y + itemH >= rcArea.top && y <= rcArea.bottom;
        };

        for (const auto& row : allAppsRows_) {
            if (rowVisible(curY)) {
                RECT rcItem = { 0, curY, rcArea.right, curY + itemH };
                if (hoverArea_ == 2 && hoverIndex_ == renderIdx) {
                    UniqueBrush brHov(CreateSolidBrush(HoverFill(0.16f)));
                    FillRect(hdc, &rcItem, brHov.get());
                }
                const LetterSection& sec = sections[row.section];
                const int icY = curY + (itemH - iconSz) / 2;
                if (row.isFolder) {
                    const FolderGroup& folder = sec.folders[row.index];
                    // The classic shell folder icon, like the Win7 All Programs
                    // list: prefer the true 16 px shell image, then the 32 px
                    // one scaled down, and fall back to a flat vector folder
                    // where the shell exposes neither (e.g. minimal Wine).
                    if (!g_stockFolderIconSmall && !g_stockFolderIconTriedSmall) {
                        g_stockFolderIconTriedSmall = true;
                        SHSTOCKICONINFO si{}; si.cbSize=sizeof(si);
                        if (SUCCEEDED(SHGetStockIconInfo(SIID_FOLDER,SHGSI_ICON|SHGSI_SMALLICON,&si)))
                            g_stockFolderIconSmall=si.hIcon;
                    }
                    if (!g_stockFolderIconSmall && !g_stockFolderIcon && !g_stockFolderIconTriedLarge) {
                        g_stockFolderIconTriedLarge = true;
                        SHSTOCKICONINFO si{}; si.cbSize=sizeof(si);
                        if (SUCCEEDED(SHGetStockIconInfo(SIID_FOLDER,SHGSI_ICON|SHGSI_LARGEICON,&si)))
                            g_stockFolderIcon=si.hIcon;
                    }
                    const int icX = metrics_.Scale(6);
                    if (g_stockFolderIconSmall)
                        DrawIconEx(hdc, icX, icY, g_stockFolderIconSmall, iconSz, iconSz, 0, nullptr, DI_NORMAL);
                    else if (g_stockFolderIcon)
                        DrawIconEx(hdc, icX, icY, g_stockFolderIcon, iconSz, iconSz, 0, nullptr, DI_NORMAL);
                    else
                        DrawFlatFolderGlyph(hdc, icX, icY, iconSz);
                    RECT rcText = { textX, curY, textRight, curY + itemH };
                    ScopedSelectObject sF(hdc, fontLight_.get());
                    ScopedTextColor sC(hdc, RGB(255, 255, 255));
                    DrawTextW(hdc, folder.name.c_str(), -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                    // Chevron (v expanded, > collapsed) at the right edge.
                    RECT rcChev = { textRight - metrics_.Scale(14), curY, textRight, curY + itemH };
                    DrawTextW(hdc, folder.expanded ? L"\u25BE" : L"\u25B8", -1, &rcChev, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                } else {
                    const AppEntry& app = sec.apps[row.index];
                    DrawAppIconOrFallback(hdc, app.hIcon, metrics_.Scale(6), icY, iconSz);
                    RECT rcText = { textX, curY, textRight, curY + itemH };
                    ScopedSelectObject sF(hdc, fontLight_.get());
                    ScopedTextColor sC(hdc, RGB(255, 255, 255));
                    DrawTextW(hdc, app.name.c_str(), -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                }
            }
            curY += itemH;
            totalH += itemH;
            ++renderIdx;

            if (row.isFolder) {
                const FolderGroup& folder = sections[row.section].folders[row.index];
                if (folder.expanded) {
                    for (const auto& sub : folder.apps) {
                        if (rowVisible(curY)) {
                            RECT rcSub = { 0, curY, rcArea.right, curY + itemH };
                            if (hoverArea_ == 2 && hoverIndex_ == renderIdx) {
                                UniqueBrush brHov(CreateSolidBrush(HoverFill(0.16f)));
                                FillRect(hdc, &rcSub, brHov.get());
                            }
                            const int icY = curY + (itemH - iconSz) / 2;
                            DrawAppIconOrFallback(hdc, sub.hIcon, metrics_.Scale(22), icY, iconSz);
                            RECT rcText = { metrics_.Scale(48), curY, textRight, curY + itemH };
                            ScopedSelectObject sF(hdc, fontLight_.get());
                            ScopedTextColor sC(hdc, RGB(255, 255, 255));
                            DrawTextW(hdc, sub.name.c_str(), -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                        }
                        curY += itemH;
                        totalH += itemH;
                        ++renderIdx;
                    }
                }
            }
        }
        totalAllAppsH_ = totalH;

        // Scrollbar, Win7 All Programs style: light rail, gray thumb, dark
        // arrow buttons at both ends, with paging and dragging.
        const int visibleH = rcArea.bottom - rcArea.top;
        const int currentMaxScroll = std::max(0, totalAllAppsH_ - visibleH);
        allAppsScrollY_ = std::max(0, std::min(allAppsScrollY_, currentMaxScroll));
        RECT rcTrack{}, rcThumb{}, rcUpButton{}, rcDownButton{}; int maxScroll = 0;
        if (GetAllAppsScrollGeometry(rcTrack, rcThumb, maxScroll, &rcUpButton, &rcDownButton)) {
            UniqueBrush rail(CreateSolidBrush(AllAppsSbRailColor()));
            RECT rcBar{ rcTrack.left, rcUpButton.top, rcTrack.right, rcDownButton.bottom };
            FillRect(hdc, &rcBar, rail.get());
            const bool upDisabled = allAppsScrollY_ <= 0;
            const bool downDisabled = allAppsScrollY_ >= maxScroll;
            const bool upPressed = allAppsScrollArrowPressed_ && allAppsScrollRepeatDirection_ < 0;
            const bool downPressed = allAppsScrollArrowPressed_ && allAppsScrollRepeatDirection_ > 0;
            DrawScrollArrow(hdc, rcUpButton, true,
                upDisabled ? AllAppsSbArrowDimColor() : upPressed ? AllAppsSbArrowHotColor() : AllAppsSbArrowColor());
            DrawScrollArrow(hdc, rcDownButton, false,
                downDisabled ? AllAppsSbArrowDimColor() : downPressed ? AllAppsSbArrowHotColor() : AllAppsSbArrowColor());
            DrawScrollThumb(hdc, rcThumb, allAppsScrollDragging_, true);
        }
    }


    void UpdateDragPreview(int x, int y) {
        RECT client{};
        if (!hwnd_ || !GetClientRect(hwnd_.get(), &client)) return;
        const int width = metrics_.Scale(190), height = metrics_.Scale(58), gap = metrics_.Scale(12);
        RECT next{x + gap, y + gap, x + gap + width, y + gap + height};
        if (next.right > client.right) OffsetRect(&next, -(next.right - client.right), 0);
        if (next.bottom > client.bottom) OffsetRect(&next, 0, -(next.bottom - client.bottom));
        if (next.left < 0) OffsetRect(&next, -next.left, 0);
        if (next.top < 0) OffsetRect(&next, 0, -next.top);
        if (EqualRect(&next, &dragPreviewRect_)) return;
        RECT old = dragPreviewRect_;
        dragPreviewRect_ = next;
        dragPreviewPoint_ = {x, y};
        if (old.right > old.left && old.bottom > old.top) InvalidateRect(hwnd_.get(), &old, FALSE);
        InvalidateRect(hwnd_.get(), &dragPreviewRect_, FALSE);
    }

    void ClearDragPreview() {
        if (dragPreviewRect_.right > dragPreviewRect_.left && dragPreviewRect_.bottom > dragPreviewRect_.top && hwnd_)
            InvalidateRect(hwnd_.get(), &dragPreviewRect_, FALSE);
        dragPreviewRect_ = {};
    }

    void DrawDragPreview(HDC hdc) {
        if (TilesHiddenNarrow()) return; // no tile pane without tiles
        // Only an app dragged out of the list still needs the floating card: a
        // tile drag now lifts the tile itself.
        if (dragPreviewRect_.right <= dragPreviewRect_.left || dragPreviewRect_.bottom <= dragPreviewRect_.top ||
            !appDragging_) return;
        const int radius = metrics_.Scale(8);
        UniqueBrush fill(CreateSolidBrush(RGB(38, 43, 50)));
        UniquePen outline(CreatePen(PS_SOLID, std::max(1, metrics_.Scale(1)), RGB(100, 165, 220)));
        ScopedSelectObject sBrush(hdc, fill.get());
        ScopedSelectObject sPen(hdc, outline.get());
        RoundRect(hdc, dragPreviewRect_.left, dragPreviewRect_.top, dragPreviewRect_.right,
            dragPreviewRect_.bottom, radius, radius);
        HICON icon = draggedApp_.hIcon;
        const std::wstring* label = &draggedApp_.name;
        const int iconSize = metrics_.Scale(36);
        const int pad = metrics_.Scale(10);
        if (icon) DrawIconEx(hdc, dragPreviewRect_.left + pad,
            dragPreviewRect_.top + (dragPreviewRect_.bottom - dragPreviewRect_.top - iconSize) / 2,
            icon, iconSize, iconSize, 0, nullptr, DI_NORMAL);
        RECT textRect{dragPreviewRect_.left + pad + iconSize + metrics_.Scale(8), dragPreviewRect_.top,
            dragPreviewRect_.right - pad, dragPreviewRect_.bottom};
        DrawTextW(hdc, label->c_str(), -1, &textRect,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }

    void DrawSearchResults(HDC hdc, const RECT& rcArea) {
        // The query itself is shown in the white search box at the bottom of
        // the left column (DrawSearchBox); the results start right below the
        // top padding, as in DirectStart's filtered programs list.
        int curY = rcArea.top + metrics_.Scale(8) - mainListScrollY_;
        int itemH = metrics_.Scale(Metrics::BASE_APP_ITEM_H);

        int idx = 0;
        for (const auto& a : searchResults_) {
            if (curY + itemH >= rcArea.top && curY <= rcArea.bottom) {
            RECT rcItem = { 0, curY, rcArea.right, curY + itemH };
            if (hoverArea_ == 2 && hoverIndex_ == idx) {
                UniqueBrush brHov(CreateSolidBrush(HoverFill(0.16f)));
                FillRect(hdc, &rcItem, brHov.get());
            }
            int icSz = metrics_.Scale(Metrics::BASE_ICON_SIZE);
            int icY = curY + (itemH - icSz) / 2;
            DrawAppIconOrFallback(hdc,a.hIcon,metrics_.Scale(12),icY,icSz);
            RECT rcText = { metrics_.Scale(52), curY, rcArea.right - metrics_.Scale(8), curY + itemH };
            ScopedSelectObject sFont(hdc, fontLight_.get());
            ScopedTextColor sCol(hdc, RGB(255, 255, 255));
            DrawTextW(hdc, a.name.c_str(), -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            }
            curY += itemH;
            idx++;
        }
        totalMainListH_ = metrics_.Scale(8) + static_cast<int>(searchResults_.size()) * itemH;
        const int visibleHeight = static_cast<int>(rcArea.bottom - rcArea.top);
        const int maxScroll = std::max(0, totalMainListH_ - visibleHeight);
        mainListScrollY_ = std::max(0, std::min(mainListScrollY_, maxScroll));
        DrawMainListScrollbar(hdc, rcArea);
    }

    void DrawTiles(HDC hdc, const RECT& rcRight) {
        // CStartMenuGridPane::OnSize (explorer.exe 10240.16384, RVA 0x91f50)
        // resizes both the child window and its DirectUI grid element to the
        // available client rectangle. Mirror that viewport boundary here without
        // resizing user tiles: off-viewport groups/tiles are clipped and skipped.
        ScopedSaveDC savedGridDc(hdc);
        if (!savedGridDc) return;
        const int clipResult = IntersectClipRect(hdc, rcRight.left, rcRight.top,
                                                  rcRight.right, rcRight.bottom);
        if (clipResult == ERROR || clipResult == NULLREGION) return;

        const int startX = rcRight.left + metrics_.Scale(Metrics::BASE_GROUP_PAD_X);
        const int startY = metrics_.Scale(Metrics::BASE_GROUP_PAD_Y);
        const int groupW = Metrics::BASE_COLUMNS_PER_GROUP * metrics_.Scale(Metrics::BASE_TILE_SMALL) +
                           (Metrics::BASE_COLUMNS_PER_GROUP - 1) * metrics_.Scale(Metrics::BASE_TILE_GAP);
        const int groupGap = metrics_.Scale(Metrics::BASE_GROUP_GAP);
        const int groupStep = groupW + groupGap;
        const int tileGap = metrics_.Scale(4);

        for (size_t gi = 0; gi < layout_.groups.size(); ++gi) {
            // Group origins increase monotonically; stop once the grid viewport is passed.
            const int64_t gx64 = static_cast<int64_t>(startX) +
                                 static_cast<int64_t>(gi) * groupStep;
            if (gx64 >= rcRight.right) break;
            if (gx64 + groupW <= rcRight.left || gx64 > INT_MAX) continue;
            const int gx = static_cast<int>(gx64);
            auto& g = layout_.groups[gi];
            const int gy = startY;
            const int headerH = GroupHeaderHeight(static_cast<int>(gi));

            RECT rcHead{ gx, gy, gx + groupW, gy + headerH };
            RECT visibleHeader{};
            if (headerH > 0 && IntersectRect(&visibleHeader, &rcHead, &rcRight)) {
                ScopedSelectObject sFont(hdc, fontTitle_.get());
                ScopedTextColor sCol(hdc, (hoverArea_ == 4 && hoverGroup_ == static_cast<int>(gi))
                    ? RGB(255, 255, 255) : RGB(215, 215, 215));
                DrawTextW(hdc, (_wcsicmp(g.title.c_str(), L"Applicazioni") == 0 ? Ui(UiText::GroupApps) :
                    (_wcsicmp(g.title.c_str(), L"Tempo libero") == 0 ? Ui(UiText::GroupLeisure) : g.title.c_str())),
                    -1, &rcHead, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            }

            const int tilesStartY = gy + headerH + tileGap;
            for (size_t ti = 0; ti < g.tiles.size(); ++ti) {
                // The dragged tile is painted after every group, so that it
                // stays above the whole grid while it follows the pointer.
                if (IsTileLifted(static_cast<int>(gi), static_cast<int>(ti))) continue;
                auto& tile = g.tiles[ti];
                RECT rcTile = ComputeTileRect(gx, tilesStartY, tile);
                OffsetRect(&rcTile, TileAnimOffset(tile.animOffsetX), TileAnimOffset(tile.animOffsetY));
                RECT visibleTile{};
                if (!IntersectRect(&visibleTile, &rcTile, &rcRight)) continue;
                const bool isHovered = hoverArea_ == 3 && hoverGroup_ == static_cast<int>(gi) &&
                                       hoverIndex_ == static_cast<int>(ti);
                const TileColors colors = tile.available
                    ? ResolveTileColors(tile, settings_)
                    : TileColors{ RGB(72, 72, 72), RGB(72, 72, 72), RGB(56, 56, 56) };
                DrawSingleTile(hdc, tile, rcTile, isHovered, colors, tile.animScale);
            }
        }

        DrawLiftedTile(hdc, rcRight);
    }

    // The dragged tile floats above the grid: enlarged, slightly transparent
    // and painted last, the way the 8045 reference mod lifts its tiles.
    void DrawLiftedTile(HDC hdc, const RECT& rcRight) {
        if (!tileDragging_ || dragGroup_ < 0 ||
            dragGroup_ >= static_cast<int>(layout_.groups.size())) return;
        auto& tiles = layout_.groups[dragGroup_].tiles;
        if (dragTile_ < 0 || dragTile_ >= static_cast<int>(tiles.size())) return;
        RECT rcTile{};
        if (!GetTileDrawRect(dragGroup_, dragTile_, rcTile)) return;
        RECT visibleTile{};
        if (!IntersectRect(&visibleTile, &rcTile, &rcRight)) return;

        Tile& tile = tiles[dragTile_];
        const TileColors colors = tile.available
            ? ResolveTileColors(tile, settings_)
            : TileColors{ RGB(72, 72, 72), RGB(72, 72, 72), RGB(56, 56, 56) };
        const int width = rcTile.right - rcTile.left;
        const int height = rcTile.bottom - rcTile.top;
        if (width <= 0 || height <= 0) return;

        // GDI has no per-primitive alpha: the tile is painted once on a scratch
        // surface seeded with the background and blended back over it. The
        // margin leaves room for the 5% the lifted tile grows by.
        const int margin = metrics_.Scale(8);
        const int surfaceW = width + margin * 2;
        const int surfaceH = height + margin * 2;
        UniqueMemDC scratchDc(CreateCompatibleDC(hdc));
        UniqueBitmap scratchBitmap(scratchDc ? CreateCompatibleBitmap(hdc, surfaceW, surfaceH) : nullptr);
        if (scratchDc && scratchBitmap) {
            ScopedSelectObject selectScratch(scratchDc.get(), scratchBitmap.get());
            ScopedBkMode scratchBkMode(scratchDc.get(), TRANSPARENT);
            if (BitBlt(scratchDc.get(), 0, 0, surfaceW, surfaceH, hdc,
                       rcTile.left - margin, rcTile.top - margin, SRCCOPY)) {
                RECT rcScratchTile{margin, margin, margin + width, margin + height};
                DrawSingleTile(scratchDc.get(), tile, rcScratchTile, true, colors, tile.animScale);
                BLENDFUNCTION blend{AC_SRC_OVER, 0, TILE_DRAG_ALPHA, 0};
                if (AlphaBlend(hdc, rcTile.left - margin, rcTile.top - margin, surfaceW, surfaceH,
                               scratchDc.get(), 0, 0, surfaceW, surfaceH, blend))
                    return;
            }
        }
        // Without the scratch surface the lifted tile is simply drawn opaque.
        DrawSingleTile(hdc, tile, rcTile, true, colors, tile.animScale);
    }

    RECT ComputeTileRect(int groupOriginX, int groupOriginY, const Tile& t) const {
        int gap = metrics_.Scale(Metrics::BASE_TILE_GAP);
        int med = metrics_.Scale(Metrics::BASE_TILE_MEDIUM);
        int sm = metrics_.Scale(Metrics::BASE_TILE_SMALL);
        int wd = metrics_.Scale(Metrics::BASE_TILE_WIDE);
        int lg = metrics_.Scale(Metrics::BASE_TILE_LARGE);

        int x = groupOriginX + t.col * (sm + gap);
        int y = groupOriginY + t.row * (sm + gap);

        int w = med, h = med;
        switch (t.size) {
            case TileSize::Small:  w = sm; h = sm; break;
            case TileSize::Medium: w = med; h = med; break;
            case TileSize::Wide:   w = wd;  h = med; break;
            case TileSize::Large:  w = lg;  h = lg;  break;
        }
        return RECT{ x, y, x + w, y + h };
    }

    // `scale` is the animated press/lift factor: the tile is painted around
    // the centre of its rectangle, which itself never changes, so hit testing
    // and the layout are unaffected.
    void DrawSingleTile(HDC hdc, Tile& tile, const RECT& rcTile, bool hovered,
                        const TileColors& colors, float scale) {

        RECT drawRc = rcTile;
        bool drawBack = tile.showBack;

        // While the tile flips, apply the vertical cosine deformation
        if (tile.flipping) {
            float p = tile.flipProgress;
            float scaleY = 1.0f;
            if (p < 0.5f) {
                scaleY = cosf(p * 3.14159265f);
            } else {
                scaleY = cosf((1.0f - p) * 3.14159265f);
                drawBack = !tile.showBack;
            }
            if (scaleY < 0.05f) scaleY = 0.05f;

            int fullH = rcTile.bottom - rcTile.top;
            int squeezedH = (int)(fullH * scaleY);
            int midY = (rcTile.top + rcTile.bottom) / 2;
            drawRc.top = midY - squeezedH / 2;
            drawRc.bottom = midY + squeezedH / 2;
        }

        // Centered press-in and lift effects, inspired by AdmnistratoX's 8045
        // mod: only the painted rectangle changes, never the layout one.
        if (scale > 0.0f && fabsf(scale - 1.0f) > TILE_ANIM_SETTLE_SCALE) {
            const int width = drawRc.right - drawRc.left;
            const int height = drawRc.bottom - drawRc.top;
            const int scaledW = (std::max)(1, static_cast<int>(width * scale + 0.5f));
            const int scaledH = (std::max)(1, static_cast<int>(height * scale + 0.5f));
            drawRc.left -= (scaledW - width) / 2;
            drawRc.right = drawRc.left + scaledW;
            drawRc.top -= (scaledH - height) / 2;
            drawRc.bottom = drawRc.top + scaledH;
        }

        // The Windows 8.1 tile fill: a sweep from the darker left edge to the
        // lighter right one (DirectStart), or a flat fill when shading is off.
        if (colors.c1 == colors.c2) {
            UniqueBrush tileBrush(CreateSolidBrush(colors.c1));
            if (tileBrush) FillRect(hdc, &drawRc, tileBrush.get());
        } else {
            TRIVERTEX vertices[2] = {
                { drawRc.left, drawRc.top,
                  (COLOR16)(GetRValue(colors.c1) << 8), (COLOR16)(GetGValue(colors.c1) << 8),
                  (COLOR16)(GetBValue(colors.c1) << 8), 0 },
                { drawRc.right, drawRc.bottom,
                  (COLOR16)(GetRValue(colors.c2) << 8), (COLOR16)(GetGValue(colors.c2) << 8),
                  (COLOR16)(GetBValue(colors.c2) << 8), 0 },
            };
            GRADIENT_RECT gradient = { 0, 1 };
            GradientFill(hdc, vertices, 2, &gradient, 1, GRADIENT_FILL_RECT_H);
        }

        // 1 px rim over the sweep at 40% opacity, like DirectStart's Stroke
        // (BorderBrush with Opacity 0.4): the palette border color is blended
        // over the middle of the tile's own gradient.
        if (drawRc.right - drawRc.left > 2 && drawRc.bottom - drawRc.top > 2) {
            const COLORREF mid = BlendColor(colors.c1, colors.c2, 0.5f);
            UniqueBrush rimBrush(CreateSolidBrush(BlendColor(mid, colors.border, 0.40f)));
            if (rimBrush) FrameRect(hdc, &drawRc, rimBrush.get());
        }

        // Hover: a 3 px ring of white at 24%, DirectStart's TileHoverEffect
        if (hovered) {
            const COLORREF mid = BlendColor(colors.c1, colors.c2, 0.5f);
            UniqueBrush ringBrush(CreateSolidBrush(BlendColor(mid, RGB(255, 255, 255), 0.242f)));
            if (ringBrush) {
                const int t = (std::max)(1, metrics_.Scale(3));
                RECT rcTop{ drawRc.left, drawRc.top, drawRc.right, drawRc.top + t };
                RECT rcBottom{ drawRc.left, drawRc.bottom - t, drawRc.right, drawRc.bottom };
                RECT rcLeft{ drawRc.left, drawRc.top, drawRc.left + t, drawRc.bottom };
                RECT rcRight{ drawRc.right - t, drawRc.top, drawRc.right, drawRc.bottom };
                FillRect(hdc, &rcTop, ringBrush.get());
                FillRect(hdc, &rcBottom, ringBrush.get());
                FillRect(hdc, &rcLeft, ringBrush.get());
                FillRect(hdc, &rcRight, ringBrush.get());
            }
        }

        if (drawBack && HasLocalLiveContent(tile)) {
            // Back face of the Calendar tile: weekday and date computed locally
            // with GetDateFormatEx (day number large, as in Windows 10).
            ScopedTextColor sCol(hdc, RGB(255, 255, 255));
            wchar_t dayText[16]{}, weekdayText[64]{}, monthText[64]{};
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, nullptr, L"d", dayText, ARRAYSIZE(dayText), nullptr);
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, nullptr, L"dddd", weekdayText, ARRAYSIZE(weekdayText), nullptr);
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, nullptr, L"MMMM yyyy", monthText, ARRAYSIZE(monthText), nullptr);

            RECT rcDay = { drawRc.left + metrics_.Scale(8), drawRc.top + metrics_.Scale(6), drawRc.right - metrics_.Scale(8), drawRc.top + metrics_.Scale(40) };
            ScopedSelectObject sFT(hdc, fontTitle_.get());
            DrawTextW(hdc, dayText, -1, &rcDay, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

            RECT rcWeekday = { drawRc.left + metrics_.Scale(8), drawRc.top + metrics_.Scale(40), drawRc.right - metrics_.Scale(8), drawRc.top + metrics_.Scale(58) };
            ScopedSelectObject sFB(hdc, fontBold_.get());
            DrawTextW(hdc, weekdayText, -1, &rcWeekday, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

            RECT rcMonth = { drawRc.left + metrics_.Scale(8), drawRc.bottom - metrics_.Scale(22), drawRc.right - metrics_.Scale(8), drawRc.bottom - metrics_.Scale(4) };
            ScopedSelectObject sFS(hdc, fontSmall_.get());
            DrawTextW(hdc, monthText, -1, &rcMonth, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
        } else {
            // Standard front face (DirectStart): a 48 px icon lifted off the
            // caption, 32 px and centered on small tiles, and a 12 px caption
            // that wraps on two lines at the bottom left.
            int icSz = metrics_.Scale(tile.size == TileSize::Small ? 32 : 48);
            int icX = drawRc.left + ((drawRc.right - drawRc.left) - icSz) / 2;
            int icY = drawRc.top + ((drawRc.bottom - drawRc.top) - icSz) / 2;
            if (tile.size != TileSize::Small) icY -= metrics_.Scale(13);

            DrawAppIconOrFallback(hdc,tile.hIcon,icX,icY,icSz);

            if (tile.size != TileSize::Small) {
                RECT rcLabel = { drawRc.left + metrics_.Scale(16), drawRc.bottom - metrics_.Scale(32),
                                 drawRc.right - metrics_.Scale(6), drawRc.bottom - metrics_.Scale(6) };
                ScopedSelectObject sF(hdc, fontSmall_.get());
                ScopedTextColor sCol(hdc, RGB(255, 255, 255));
                DrawTextW(hdc, TranslateTileCaption(tile.name), -1, &rcLabel, DT_LEFT | DT_BOTTOM | DT_WORDBREAK);
            }
        }
    }

    int HitTestNormal(int relY) const {
        int curY = metrics_.Scale(8) + metrics_.Scale(24) - mainListScrollY_;
        int itemH = metrics_.Scale(Metrics::BASE_APP_ITEM_H);
        for (int i = 0; i < (int)catalog_.MostUsed().size(); ++i) {
            if (relY >= curY && relY < curY + itemH) return i;
            curY += itemH;
        }
        if (!catalog_.RecentlyAdded().empty()) {
            curY += metrics_.Scale(8) + metrics_.Scale(24);
            for (int j = 0; j < (int)catalog_.RecentlyAdded().size(); ++j) {
                if (relY >= curY && relY < curY + itemH) return (int)catalog_.MostUsed().size() + j;
                curY += itemH;
            }
        }
        return -1;
    }

    int HitTestAllApps(int relY) const {
        EnsureAllAppsRows();
        int curY = -allAppsScrollY_;
        const int itemH = ListItemHeight();
        int idx = 0;
        for (const auto& row : allAppsRows_) {
            if (relY >= curY && relY < curY + itemH) return idx;
            curY += itemH;
            idx++;
            if (row.isFolder) {
                const auto& folder = catalog_.Sections()[row.section].folders[row.index];
                if (folder.expanded) {
                    for (size_t sub = 0; sub < folder.apps.size(); ++sub) {
                        if (relY >= curY && relY < curY + itemH) return idx;
                        curY += itemH;
                        idx++;
                    }
                }
            }
        }
        return -1;
    }

    // ===================== HIT TESTING =====================
    void HitTest(POINT pt, int& outArea, int& outIndex, int& outGroup) const {
        outArea = -1; outIndex = -1; outGroup = -1;
        RECT rcClient{};
        GetClientRect(hwnd_.get(), &rcClient);

        int leftW = metrics_.Scale(Metrics::BASE_LEFT_COL_W);
        int userH = ListAreaTopPx();
        int placeH = metrics_.Scale(Metrics::BASE_PLACE_ITEM_H);
        int bottomH = BottomPlaceItemCount() * placeH;
        int bottomY = rcClient.bottom - bottomH;
        if (TilesHiddenNarrow() && pt.x >= leftW) return; // no tile pane without tiles

        if (pt.x < leftW) {
            if (pt.y < userH) {
                if (pt.x >= leftW - metrics_.Scale(44)) outArea = 7; // Power button
                else outArea = 0; // User
                return;
            }
            if (pt.y >= bottomY) {
                outArea = 1; // All apps / Back (0) and the search box (1)
                outIndex = std::max(0, std::min(1, static_cast<int>((pt.y - bottomY) / placeH)));
                return;
            }
            outArea = 2; // App list
            int relY = pt.y - userH;
            if (viewMode_ == ViewMode::Normal) {
                outIndex = HitTestNormal(relY);
            } else if (viewMode_ == ViewMode::AllApps) {
                outIndex = HitTestAllApps(relY);
            } else if (viewMode_ == ViewMode::Search) {
                { const int searchY = relY + mainListScrollY_ - metrics_.Scale(8); outIndex = searchY < 0 ? -1 : searchY / metrics_.Scale(Metrics::BASE_APP_ITEM_H); }
            }
            return;
        }

        // Tile column
        int startX = leftW + metrics_.Scale(Metrics::BASE_GROUP_PAD_X);
        int startY = metrics_.Scale(Metrics::BASE_GROUP_PAD_Y);
        int groupW = Metrics::BASE_COLUMNS_PER_GROUP * metrics_.Scale(Metrics::BASE_TILE_SMALL) +
                     (Metrics::BASE_COLUMNS_PER_GROUP - 1) * metrics_.Scale(Metrics::BASE_TILE_GAP);
        int groupGap = metrics_.Scale(Metrics::BASE_GROUP_GAP);

        for (size_t gi = 0; gi < layout_.groups.size(); ++gi) {
            int gx = startX + (int)gi * (groupW + groupGap);
            int gy = startY;

            const int headerH = GroupHeaderHeight((int)gi);
            RECT rcHead = { gx, gy, gx + groupW, gy + headerH };
            if (headerH > 0 && PtInRect(&rcHead, pt)) {
                outArea = 4; outGroup = (int)gi;
                return;
            }

            int tilesStartY = gy + headerH + metrics_.Scale(4);
            const auto& g = layout_.groups[gi];
            for (size_t ti = 0; ti < g.tiles.size(); ++ti) {
                RECT rcTile = ComputeTileRect(gx, tilesStartY, g.tiles[ti]);
                if (PtInRect(&rcTile, pt)) {
                    outArea = 3; outGroup = (int)gi; outIndex = (int)ti;
                    return;
                }
            }
        }
    }

    // Copies the identity of the entry first: RecordLaunch() rebuilds the
    // catalog sections, which would invalidate a reference into them.
    void LaunchCatalogEntry(const AppEntry& entry) {
        const std::wstring path = entry.path, aumid = entry.aumid;
        Hide();
        catalog_.RecordLaunch(path.empty() ? aumid : path);
        LaunchApplication(path, aumid);
    }

    void HandleAllAppsClick(int clickIdx) {
        EnsureAllAppsRows();
        const auto& sections = catalog_.Sections();
        int idx = 0;
        for (const auto& row : allAppsRows_) {
            if (idx == clickIdx) {
                if (row.isFolder) {
                    // Win7-like folders expand in place; the flat row order is
                    // unaffected, only the visible children change.
                    catalog_.ToggleFolder((size_t)row.section, (size_t)row.index);
                    InvalidateRect(hwnd_.get(), nullptr, FALSE);
                } else {
                    LaunchCatalogEntry(sections[row.section].apps[row.index]);
                }
                return;
            }
            idx++;
            if (row.isFolder) {
                const auto& f = sections[row.section].folders[row.index];
                if (f.expanded) {
                    for (const auto& sub : f.apps) {
                        if (idx == clickIdx) { LaunchCatalogEntry(sub); return; }
                        idx++;
                    }
                }
            }
        }
    }

    // ===================== CONTEXT MENUS: MetroFlyout port =====================
    // Runs a flyout built on the MetroFlyout port and forwards the result to
    // the shared command handler. Reason 2 (the menu ended because of a click
    // outside Start and the flyout) dismisses the Start menu as well.
    void TrackFlyout(MetroFlyout::ShowParams params) {
        if (!hwnd_) { HandleMetroPopupResult(0, 1); return; }
        const MetroFlyout::Result result = MetroFlyout::Show(
            hwnd_.get(), params, metrics_.dpi,
            GetSystemAccentColor(settings_.classicAccent));
        HandleMetroPopupResult(result.cmd,
            result.reason == MetroFlyout::kEndOutside ? 2 : 1);
    }

    // Anchor rect (screen coordinates) of the click point for the tile and
    // app context menus, which open at the pointer like every context menu.
    RECT FlyoutAnchorAtPoint(POINT pt) const {
        RECT anchor{ pt.x, pt.y, pt.x + 1, pt.y + 1 };
        if (!hwnd_) return anchor;
        POINT pts[2] = { { anchor.left, anchor.top }, { anchor.right, anchor.bottom } };
        ClientToScreen(hwnd_.get(), &pts[0]);
        ClientToScreen(hwnd_.get(), &pts[1]);
        return RECT{ pts[0].x, pts[0].y, pts[1].x, pts[1].y };
    }

    // Screen rect of the account or power button at the top of the left
    // column; the anchor the Start Screen recreation mod uses for those two
    // flyouts (they right-align to the anchor and drop below it).
    RECT HeaderButtonAnchor(bool power) const {
        if (!hwnd_) return RECT{};
        const int leftW = metrics_.Scale(Metrics::BASE_LEFT_COL_W);
        const int userH = ListAreaTopPx();
        RECT r = power ? RECT{ leftW - metrics_.Scale(44), 0, leftW, userH }
                       : RECT{ 0, 0, leftW - metrics_.Scale(44), userH };
        POINT pts[2] = { { r.left, r.top }, { r.right, r.bottom } };
        ClientToScreen(hwnd_.get(), &pts[0]);
        ClientToScreen(hwnd_.get(), &pts[1]);
        return RECT{ pts[0].x, pts[0].y, pts[1].x, pts[1].y };
    }

    void ClearPendingContext() {
        pendingContext_ = PendingContext::None;
        pendingGroup_ = pendingTile_ = -1;
        pendingAppName_.clear();
        pendingAppPath_.clear();
        pendingAppAumid_.clear();
    }

    void ShowTileContextMenu(POINT pt, int grp, int idx) {
        if (grp < 0 || grp >= static_cast<int>(layout_.groups.size())) return;
        auto& group = layout_.groups[grp];
        if (idx < 0 || idx >= static_cast<int>(group.tiles.size())) return;
        const auto& tile = group.tiles[idx];

        std::vector<MetroFlyout::Entry> menu;
        menu.push_back({ Ui(UiText::Unpin), IDM_UNPIN_FROM_START });
        // Offered only for tiles that have real local content (Calendar);
        // no other app's live tile can be read through documented APIs.
        if (CanHaveLocalLiveContent(tile))
            menu.push_back({ tile.isLive ? Ui(UiText::DisableLive)
                                         : Ui(UiText::EnableLive),
                             IDM_TOGGLE_LIVE });
        // The Windows 8.1 "Resize" cascade: an arrow row that opens the size
        // submenu, checked on the tile's current size (Start Screen mod).
        std::vector<MetroFlyout::Entry> sizes = {
            { Ui(UiText::Small),  IDM_RESIZE_SMALL,  tile.size == TileSize::Small  },
            { Ui(UiText::Medium), IDM_RESIZE_MEDIUM, tile.size == TileSize::Medium },
            { Ui(UiText::Wide),   IDM_RESIZE_WIDE,   tile.size == TileSize::Wide   },
            { Ui(UiText::Large),  IDM_RESIZE_LARGE,  tile.size == TileSize::Large  },
        };
        MetroFlyout::Entry resize{ Ui(UiText::Resize), 0 };
        resize.arrow = true;
        menu.push_back(resize);
        const int resizeRow = static_cast<int>(menu.size()) - 1;
        if (IsFileBackedEntry(tile.path)) {
            MetroFlyout::Entry sep{ L"", 0 };
            sep.sep = true;
            menu.push_back(sep);
            menu.push_back({ Ui(UiText::RunAsAdmin), IDM_RUNAS_ADMIN });
            menu.push_back({ Ui(UiText::OpenLocation), IDM_OPEN_LOCATION });
        }
        pendingContext_ = PendingContext::Tile;
        pendingGroup_ = grp;
        pendingTile_ = idx;
        MetroFlyout::ShowParams params;
        params.anchor = FlyoutAnchorAtPoint(pt);
        params.alignRight = false;
        params.entries = std::move(menu);
        params.subEntries = std::move(sizes);
        params.subParentRow = resizeRow;
        TrackFlyout(std::move(params));
    }

    const AppEntry* FindAllAppsAppByIndex(int targetIndex) const {
        if (targetIndex < 0) return nullptr;
        EnsureAllAppsRows();
        const auto& sections = catalog_.Sections();
        int index = 0;
        for (const auto& row : allAppsRows_) {
            if (index++ == targetIndex && !row.isFolder)
                return &sections[row.section].apps[row.index];
            if (row.isFolder) {
                const auto& folder = sections[row.section].folders[row.index];
                if (folder.expanded) {
                    for (const auto& app : folder.apps) {
                        if (index++ == targetIndex) return &app;
                    }
                }
            }
        }
        return nullptr;
    }

    void ShowAppContextMenu(POINT pt, int idx) {
        const AppEntry* app = nullptr;
        const ViewMode view = EffectiveViewMode();
        if (view == ViewMode::Normal) {
            const int frequentCount = static_cast<int>(catalog_.MostUsed().size());
            if (idx >= 0 && idx < frequentCount) app = &catalog_.MostUsed()[idx];
            else {
                const int recentIndex = idx - frequentCount;
                if (recentIndex >= 0 && recentIndex < static_cast<int>(catalog_.RecentlyAdded().size()))
                    app = &catalog_.RecentlyAdded()[recentIndex];
            }
        } else if (view == ViewMode::Search && idx >= 0 && idx < static_cast<int>(searchResults_.size())) {
            app = &searchResults_[idx];
        } else if (view == ViewMode::AllApps) {
            app = FindAllAppsAppByIndex(idx);
        }
        if (!app) return;
        std::vector<MetroFlyout::Entry> menu = {
            { Ui(UiText::Open), IDM_OPEN_APP },
            { Ui(UiText::PinToStart), IDM_PIN_TO_START } };
        // "Run as administrator" / "Open file location" only make sense for
        // shortcut entries; AppsFolder (shell:AppsFolder\<AUMID>) items have no
        // file to elevate or to select in Explorer.
        if (IsFileBackedEntry(app->path)) {
            menu.push_back({ Ui(UiText::RunAsAdmin), IDM_RUNAS_ADMIN });
            menu.push_back({ Ui(UiText::OpenLocation), IDM_OPEN_LOCATION });
        }
        pendingContext_ = PendingContext::App;
        pendingAppName_ = app->name;
        pendingAppPath_ = app->path;
        pendingAppAumid_ = app->aumid;
        MetroFlyout::ShowParams params;
        params.anchor = FlyoutAnchorAtPoint(pt);
        params.alignRight = false;
        params.entries = std::move(menu);
        TrackFlyout(std::move(params));
    }

    static bool IsFileBackedEntry(const std::wstring& path) {
        return !path.empty() && _wcsnicmp(path.c_str(), L"shell:", 6) != 0;
    }

    void ShowUserMenu() {
        std::vector<MetroFlyout::Entry> menu = {
            { Ui(UiText::EditAccount), IDM_USER_SETTINGS },
            { Ui(UiText::Lock), IDM_USER_LOCK },
            { Ui(UiText::SignOut), IDM_USER_SIGNOUT } };
        pendingContext_ = PendingContext::User;
        MetroFlyout::ShowParams params;
        params.anchor = HeaderButtonAnchor(false);
        params.alignRight = true;
        params.entries = std::move(menu);
        TrackFlyout(std::move(params));
    }

    void ShowPowerMenu() {
        const PowerMenuAvailability power = QueryPowerMenuAvailability();
        std::vector<MetroFlyout::Entry> menu;
        if (power.sleep) menu.push_back({ Ui(UiText::Sleep), IDM_POWER_SLEEP });
        menu.push_back({ Ui(UiText::Shutdown), IDM_POWER_SHUTDOWN });
        menu.push_back({ Ui(UiText::Restart), IDM_POWER_RESTART });
        if (power.hibernate) menu.push_back({ Ui(UiText::Hibernate), IDM_POWER_HIBERNATE });
        pendingContext_ = PendingContext::Power;
        MetroFlyout::ShowParams params;
        params.anchor = HeaderButtonAnchor(true);
        params.alignRight = true;
        params.entries = std::move(menu);
        TrackFlyout(std::move(params));
    }

    void HandleMetroPopupResult(UINT command,int reason) {
        if (reason == 2) { // outside the owner and flyout: dismiss Start as well
            ClearPendingContext();
            Hide();
            return;
        }
        const PendingContext context = pendingContext_;
        const int groupIndex = pendingGroup_;
        const int tileIndex = pendingTile_;
        const std::wstring appName = pendingAppName_;
        const std::wstring appPath = pendingAppPath_;
        const std::wstring appAumid = pendingAppAumid_;
        ClearPendingContext();
        if (!command || reason == 3) return;

        if (context == PendingContext::Tile) {
            if (groupIndex < 0 || groupIndex >= static_cast<int>(layout_.groups.size())) return;
            auto& tiles = layout_.groups[groupIndex].tiles;
            if (tileIndex < 0 || tileIndex >= static_cast<int>(tiles.size())) return;
            auto& tile = tiles[tileIndex];
            if (command == IDM_UNPIN_FROM_START) {
                tiles.erase(tiles.begin() + tileIndex);
                PersistTileLayout();
                // DirectStart hides the tiles section (273 px) when the last
                // tile is unpinned, and restores the wide menu when one
                // returns; follow the layout's tile count either way.
                ApplyViewWindowSize();
                InvalidateRect(hwnd_.get(), nullptr, FALSE);
            } else if (command >= IDM_RESIZE_SMALL && command <= IDM_RESIZE_LARGE) {
                const TileSize requestedSize = command == IDM_RESIZE_SMALL ? TileSize::Small :
                                               command == IDM_RESIZE_MEDIUM ? TileSize::Medium :
                                               command == IDM_RESIZE_WIDE ? TileSize::Wide : TileSize::Large;
                int placedCol = tile.col, placedRow = tile.row;
                if (!FindTilePlacement(groupIndex, tileIndex, tile.col, tile.row, requestedSize,
                                       false, placedCol, placedRow)) {
                    Wh_Log(L"[TileLayout] resize rejected because no collision-free cell is available");
                    return;
                }
                const std::vector<POINT> beforeResize = CaptureTileRenderPositions(groupIndex);
                tile.size = requestedSize;
                tile.col = placedCol;
                tile.row = placedRow;
                // The resized tile reaches its new cell with a short glide.
                StartTileGlide(groupIndex, beforeResize);
                PersistTileLayout();
                InvalidateRect(hwnd_.get(), nullptr, FALSE);
            } else if (command == IDM_TOGGLE_LIVE && CanHaveLocalLiveContent(tile)) {
                tile.isLive = !tile.isLive; tile.flipping = false; tile.showBack = false;
                PersistTileLayout();
                InvalidateRect(hwnd_.get(), nullptr, FALSE);
            } else if (command == IDM_RUNAS_ADMIN) {
                if (tile.available && !tile.path.empty()) {
                    const std::wstring path = tile.path; Hide(); LaunchAdmin(path);
                }
            } else if (command == IDM_OPEN_LOCATION) {
                if (!tile.path.empty()) {
                    const std::wstring path = tile.path; Hide(); OpenExplorerLocation(path);
                }
            }
            return;
        }

        if (context == PendingContext::App) {
            if (command == IDM_OPEN_APP) {
                Hide();
                catalog_.RecordLaunch(appPath.empty() ? appAumid : appPath);
                LaunchApplication(appPath, appAumid);
            } else if (command == IDM_PIN_TO_START) {
                const AppEntry* app = nullptr;
                for (const auto& candidate : catalog_.Apps()) {
                    if ((!appPath.empty() && candidate.path == appPath) ||
                        (!appAumid.empty() && candidate.aumid == appAumid)) { app = &candidate; break; }
                }
                if (app && IsUsableCatalogApp(*app)) {
                    if (layout_.groups.empty()) {
                        TileGroup group;
                        group.title = L"Applicazioni";
                        layout_.groups.push_back(std::move(group));
                    }
                    // Reuse the collision-aware placement path used by drag-to-pin.
                    PinAppInGroup(*app, 0, 0, 0);
                    // The first tile after a "no tiles" state widens the
                    // menu back (DirectStart's hiding tiles section).
                    ApplyViewWindowSize();
                }
            } else if (command == IDM_RUNAS_ADMIN) {
                Hide(); LaunchAdmin(appPath);
            } else if (command == IDM_OPEN_LOCATION) {
                Hide(); OpenExplorerLocation(appPath);
            }
            return;
        }

        if (context == PendingContext::User) {
            if (command == IDM_USER_SETTINGS) { Hide(); ShellExecuteW(nullptr,L"open",L"ms-settings:yourinfo",nullptr,nullptr,SW_SHOWNORMAL); }
            else if (command == IDM_USER_LOCK) { Hide(); LockWorkStation(); }
            else if (command == IDM_USER_SIGNOUT) { Hide(); ExitWindowsEx(EWX_LOGOFF,0); }
            return;
        }

        if (context == PendingContext::Power && command >= IDM_POWER_SLEEP && command <= IDM_POWER_HIBERNATE) {
            Hide(); ExecutePowerAction(static_cast<int>(command));
        }
    }

};

// ===================== UI THREAD, HOOKS AND NATIVE-MENU SUPPRESSION =====================
// Threads owned by the mod:
//  - UI thread: owns the menu window, the catalog, the icon cache and GDI+. All
//    slow work (catalog scans, .lnk resolution, UI Automation) happens here.
//  - Hook thread: installs WH_KEYBOARD_LL / WH_MOUSE_LL and only pumps messages,
//    so the hook procedures always return quickly (LowLevelHooksTimeout).
//  - Watcher thread: waits on change notifications for the Programs folders and
//    asks the UI thread to rescan the catalog.
//  - Profile-photo worker: loads the account picture in the background.
//  - WH_GETMESSAGE hooks on the Progman / taskbar threads drop
//    WM_SYSCOMMAND/SC_TASKLIST (classic Start activation) and toggle our menu.
//  - A 250 ms debounce avoids double toggles across sources.
// g_menu has a non-trivial destructor (DestroyWindow, UnregisterClass, GDI
// objects) and is released explicitly by the UI thread; see the Windhawk wiki
// page "Global objects and process shutdown".
[[clang::no_destroy]] static std::unique_ptr<StartMenuWindow> g_menu; // UI thread only
static Settings g_settings;

constexpr UINT WM_APP_SETTINGS_CHANGED = WM_APP + 110;
constexpr ULONG_PTR KEY_MARKER = 0x57484B31;
constexpr WORD VK_DUMMY = 0xE8; // unassigned virtual key

static bool g_winPressed = false;   // keyboard hook state (hook thread only)
static bool g_winChorded = false;
static bool g_swallowMouseUp = false; // mouse hook state (hook thread only)
static ULONGLONG g_lastAnchorRequestTick = 0; // hook thread only

static std::atomic<ULONGLONG> g_lastToggleTick{ 0 };
static std::atomic<DWORD> g_uiThreadId{ 0 };
static std::atomic<DWORD> g_hookThreadId{ 0 };
static std::atomic<HWND> g_menuHwnd{ nullptr };
static std::atomic<bool> g_stopRequested{ false };
static std::atomic<bool> g_settingsChangedPending{ false };

extern "C" IMAGE_DOS_HEADER __ImageBase;
static HINSTANCE GetModInstance() { return reinterpret_cast<HINSTANCE>(&__ImageBase); }

struct FindHandleScope {
    HANDLE h = INVALID_HANDLE_VALUE;
    ~FindHandleScope() { if (h != INVALID_HANDLE_VALUE) FindClose(h); }
};
struct LocalFreeScope {
    PWSTR p = nullptr;
    ~LocalFreeScope() { if (p) CoTaskMemFree(p); }
};

static bool ReadPictureFile(const std::wstring& path, std::vector<BYTE>& bytes) {
    UniqueHandle file(CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                   nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr));
    if (!file) return false;
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file.get(), &size) || size.QuadPart <= 0 || size.QuadPart > 32ll * 1024 * 1024) return false;
    bytes.resize(static_cast<size_t>(size.QuadPart));
    size_t offset = 0;
    while (offset < bytes.size()) {
        DWORD got = 0;
        DWORD chunk = static_cast<DWORD>(std::min<size_t>(bytes.size() - offset, 1u << 20));
        if (!ReadFile(file.get(), bytes.data() + offset, chunk, &got, nullptr) || !got) { bytes.clear(); return false; }
        offset += got;
    }
    return true;
}

// Compatibility fallback based on the Win7Taskbar approach: Windows currently
// stores per-SID account-picture file paths here, but this registry contract is
// undocumented and may change. Keep the fully user-configurable file path first.
static bool LoadRegistryAccountPhoto(std::vector<BYTE>& result) {
    HANDLE rawToken = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &rawToken)) {
        Wh_Log(L"[Profile] OpenProcessToken failed: %u", GetLastError());
        return false;
    }
    UniqueHandle token(rawToken);
    DWORD tokenBytes = 0;
    GetTokenInformation(token.get(), TokenUser, nullptr, 0, &tokenBytes);
    if (!tokenBytes) return false;
    std::vector<BYTE> tokenData(tokenBytes);
    if (!GetTokenInformation(token.get(), TokenUser, tokenData.data(), tokenBytes, &tokenBytes)) {
        Wh_Log(L"[Profile] GetTokenInformation(TokenUser) failed: %u", GetLastError());
        return false;
    }
    auto* tokenUser = reinterpret_cast<TOKEN_USER*>(tokenData.data());
    LPWSTR rawSid = nullptr;
    if (!ConvertSidToStringSidW(tokenUser->User.Sid, &rawSid) || !rawSid) {
        Wh_Log(L"[Profile] ConvertSidToStringSid failed: %u", GetLastError());
        return false;
    }
    struct LocalStringDeleter { void operator()(wchar_t* p) const { if (p) LocalFree(p); } };
    std::unique_ptr<wchar_t, LocalStringDeleter> sid(rawSid);

    std::wstring subkey = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AccountPicture\\Users\\";
    subkey += sid.get();
    HKEY rawKey = nullptr;
    LONG status = RegOpenKeyExW(HKEY_LOCAL_MACHINE, subkey.c_str(), 0,
                                KEY_QUERY_VALUE | KEY_WOW64_64KEY, &rawKey);
    if (status != ERROR_SUCCESS) {
        Wh_Log(L"[Profile] AccountPicture registry key unavailable (status=%ld)", status);
        return false;
    }
    struct RegistryKeyScope { HKEY h; ~RegistryKeyScope() { if (h) RegCloseKey(h); } };
    RegistryKeyScope key{rawKey};

    static const wchar_t* values[] = {L"Image1080", L"Image448", L"Image240", L"Image96", L"Image64", L"Image48"};
    for (const wchar_t* valueName : values) {
        DWORD type = 0, bytes = 0;
        status = RegQueryValueExW(key.h, valueName, nullptr, &type, nullptr, &bytes);
        if (status != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ) || bytes < sizeof(wchar_t))
            continue;
        std::vector<wchar_t> value((bytes / sizeof(wchar_t)) + 2, wchar_t{});
        status = RegQueryValueExW(key.h, valueName, nullptr, &type,
                                  reinterpret_cast<BYTE*>(value.data()), &bytes);
        if (status != ERROR_SUCCESS || !value[0]) continue;
        std::wstring path(value.data());
        if (type == REG_EXPAND_SZ) {
            DWORD needed = ExpandEnvironmentStringsW(path.c_str(), nullptr, 0);
            if (needed > 1 && needed < 32768) {
                std::vector<wchar_t> expanded(needed);
                if (ExpandEnvironmentStringsW(path.c_str(), expanded.data(), needed)) path.assign(expanded.data());
            }
        }
        if (ReadPictureFile(path, result)) {
            Wh_Log(L"[Profile] Loaded account picture from registry value %s (%u bytes)",
                   valueName, static_cast<unsigned>(result.size()));
            return true;
        }
    }
    Wh_Log(L"[Profile] AccountPicture registry key has no readable image values");
    return false;
}

static bool LoadImageFilesFromDirectory(const std::wstring& directory, std::vector<BYTE>& result) {
    const std::wstring pattern = directory + L"\\*";
    WIN32_FIND_DATAW data{};
    FindHandleScope find{FindFirstFileW(pattern.c_str(), &data)};
    if (find.h == INVALID_HANDLE_VALUE) return false;
    struct Candidate { std::wstring path; FILETIME time; };
    std::vector<Candidate> files;
    do {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        const wchar_t* dot = wcsrchr(data.cFileName, L'.');
        if (!dot || (_wcsicmp(dot, L".jpg") && _wcsicmp(dot, L".jpeg") &&
                     _wcsicmp(dot, L".png") && _wcsicmp(dot, L".bmp"))) continue;
        files.push_back({directory + L"\\" + data.cFileName, data.ftLastWriteTime});
    } while (FindNextFileW(find.h, &data));
    std::sort(files.begin(), files.end(), [](const Candidate& a, const Candidate& b) {
        return CompareFileTime(&a.time, &b.time) > 0;
    });
    if (files.size() > 32) files.resize(32);
    for (const auto& candidate : files) {
        if (ReadPictureFile(candidate.path, result)) {
            Wh_Log(L"[Profile] Loaded account picture from roaming folder (%u bytes)",
                   static_cast<unsigned>(result.size()));
            return true;
        }
    }
    return false;
}

static std::vector<BYTE> ExtractAccountPicturePayload(const std::vector<BYTE>& file) {
    // .accountpicture-ms files usually contain two concatenated images. Look for
    // JPEG/PNG markers and validate the final decode with GDI+.
    std::vector<BYTE> best;
    const BYTE pngSig[] = {0x89,0x50,0x4e,0x47,0x0d,0x0a,0x1a,0x0a};
    for (size_t i = 0; i + 8 < file.size(); ++i) {
        size_t end = 0;
        if (std::equal(std::begin(pngSig), std::end(pngSig), file.begin() + i)) {
            for (size_t j = i + 8; j + 8 <= file.size(); ++j) {
                if (file[j] == 'I' && file[j+1] == 'E' && file[j+2] == 'N' && file[j+3] == 'D') { end = j + 8; break; }
            }
        } else if (file[i] == 0xff && file[i+1] == 0xd8 && file[i+2] == 0xff) {
            for (size_t j = i + 3; j + 1 < file.size(); ++j) if (file[j] == 0xff && file[j+1] == 0xd9) { end = j + 2; break; }
        }
        if (end > i && end - i > best.size()) best.assign(file.begin() + i, file.begin() + end);
    }
    return best;
}

static bool LoadShellAccountPhoto(std::vector<BYTE>& result) {
    // CoInitializeEx is documented as a prerequisite for the known-folder APIs.
    ScopedCom com;
    if (!com.IsOk()) return false;
    PWSTR rawFolder = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_AccountPictures, KF_FLAG_DEFAULT, nullptr, &rawFolder)) || !rawFolder) return false;
    LocalFreeScope folder{rawFolder};
    std::wstring pattern = std::wstring(rawFolder) + L"\\*";
    WIN32_FIND_DATAW data{};
    FindHandleScope find{FindFirstFileW(pattern.c_str(), &data)};
    if (find.h == INVALID_HANDLE_VALUE) return false;
    struct Candidate { std::wstring path; FILETIME time; };
    std::vector<Candidate> files;
    do {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        const wchar_t* dot = wcsrchr(data.cFileName, L'.');
        if (!dot || (_wcsicmp(dot, L".accountpicture-ms") && _wcsicmp(dot, L".png") &&
                     _wcsicmp(dot, L".jpg") && _wcsicmp(dot, L".jpeg"))) continue;
        files.push_back({std::wstring(rawFolder) + L"\\" + data.cFileName, data.ftLastWriteTime});
    } while (FindNextFileW(find.h, &data));
    std::sort(files.begin(), files.end(), [](const Candidate& a, const Candidate& b) {
        return CompareFileTime(&a.time, &b.time) > 0;
    });
    if (files.size() > 16) files.resize(16);
    for (const auto& candidate : files) {
        std::vector<BYTE> raw;
        if (!ReadPictureFile(candidate.path, raw)) continue;
        std::vector<BYTE> image;
        if (PathMatchSpecW(candidate.path.c_str(), L"*.accountpicture-ms")) image = ExtractAccountPicturePayload(raw);
        else image = std::move(raw);
        if (!image.empty()) { result = std::move(image); return true; }
    }
    return false;
}


static bool InitializeDefaultProfileAvatar() {
    if (!g_gdiplusToken) return false;
    if (g_defaultProfileAvatar && g_defaultProfileAvatarStream) return true;
    g_defaultProfileAvatar.reset();
    g_defaultProfileAvatarStream.Reset();
    g_defaultProfileAvatarStream.Attach(SHCreateMemStream(
        g_defaultProfileAvatarPng, static_cast<UINT>(sizeof(g_defaultProfileAvatarPng))));
    if (!g_defaultProfileAvatarStream) {
        Wh_Log(L"[Profile] Could not create a stream for the bundled fallback avatar");
        return false;
    }
    // GDI+ objects must be allocated with GdiplusBase::operator new (GdipAlloc):
    // a global `::new` would pair a CRT allocation with GdipFree on delete and
    // crash when the bitmap is released at unload.
    g_defaultProfileAvatar.reset(new Gdiplus::Bitmap(g_defaultProfileAvatarStream.Get(), FALSE));
    if (!g_defaultProfileAvatar || g_defaultProfileAvatar->GetLastStatus() != Gdiplus::Ok ||
        !g_defaultProfileAvatar->GetWidth() || !g_defaultProfileAvatar->GetHeight()) {
        Wh_Log(L"[Profile] GDI+ could not decode the bundled fallback avatar");
        g_defaultProfileAvatar.reset();
        g_defaultProfileAvatarStream.Reset();
        return false;
    }
    return true;
}

// Like the native menu, prefer the display name over the logon name.
static std::wstring ResolveAccountDisplayName() {
    wchar_t name[256] = {};
    ULONG displayLen = ARRAYSIZE(name);
    if (GetUserNameExW(NameDisplay, name, &displayLen) && name[0]) return name;
    DWORD nameLen = ARRAYSIZE(name);
    name[0] = 0;
    if (GetUserNameW(name, &nameLen) && name[0]) return name;
    return {};
}

static DWORD WINAPI ProfilePhotoWorker(void*) {
    try {
    // Account name first: it is cheap locally but may wait for a domain
    // controller, which is exactly why it runs here and not on the UI thread.
    if (!g_settings.privacyMode) {
        std::wstring name = ResolveAccountDisplayName();
        if (!g_profilePhotoStop.load()) {
            {
                std::lock_guard<std::mutex> lock(g_profilePhotoMutex);
                g_accountNamePending = std::move(name);
                g_accountNamePendingValid = true;
            }
            if (HWND hwnd = g_menuHwnd.load()) PostMessageW(hwnd, WM_APP_PROFILE_PHOTO_READY, 0, 0);
        }
    }

    std::vector<BYTE> bytes;
    std::wstring explicitPath;
    { std::lock_guard<std::mutex> lock(g_profilePhotoPathMutex); explicitPath = g_profilePhotoPath; }
    if (!explicitPath.empty() && ReadPictureFile(explicitPath, bytes)) {
        Wh_Log(L"[Profile] Loaded configured picture file (%u bytes)", static_cast<unsigned>(bytes.size()));
    } else {
        if (!explicitPath.empty())
            Wh_Log(L"[Profile] Configured profilePicturePath could not be read; trying Windows account sources");
        // First try the per-user registry image paths, then the roaming
        // AccountPictures directory and the known-folder fallback.
        if (!LoadRegistryAccountPhoto(bytes)) {
            std::wstring roaming;
            bool loadedRoaming = GetKnownFolderPathString(FOLDERID_RoamingAppData, roaming) &&
                LoadImageFilesFromDirectory(roaming + L"\\Microsoft\\Windows\\AccountPictures", bytes);
            if (!loadedRoaming && !LoadShellAccountPhoto(bytes))
                Wh_Log(L"[Profile] No account photo source yielded an image; avatar remains fallback");
        }
    }
    if (!bytes.empty() && !g_profilePhotoStop.load()) {
        { std::lock_guard<std::mutex> lock(g_profilePhotoMutex); g_profilePhotoPending = std::move(bytes); }
        HWND hwnd = g_menuHwnd.load();
        if (hwnd && !g_profilePhotoStop.load()) PostMessageW(hwnd, WM_APP_PROFILE_PHOTO_READY, 0, 0);
    }
    return 0;
    } catch (const std::exception& e) {
        Wh_Log(L"[Profile] C++ exception in worker: %S", e.what());
    } catch (...) {
        Wh_Log(L"[Profile] unknown C++ exception in worker");
    }
    return 0;
}

static void RestartProfilePhotoWorker() {
    g_profilePhotoStop = true;
    if (g_profilePhotoThread) {
        WaitForSingleObject(g_profilePhotoThread.get(), INFINITE);
        g_profilePhotoThread.reset();
    }
    g_profilePhoto.reset();
    g_profilePhotoStream.Reset();
    { std::lock_guard<std::mutex> lock(g_profilePhotoMutex); g_profilePhotoPending.clear(); g_accountNamePending.clear(); g_accountNamePendingValid = false; }
    g_profilePhotoStop = false;
    g_profilePhotoThread.reset(CreateThread(nullptr, 0, ProfilePhotoWorker, nullptr, 0, nullptr));
    HWND hwnd = g_menuHwnd.load();
    if (hwnd) InvalidateRect(hwnd, nullptr, FALSE);
}

static UniqueHandle g_hUiThread;
static UniqueHandle g_hHookThread;
static UniqueHandle g_hWatcherThread;
static UniqueHandle g_hookReadyEvent;
static UniqueHandle g_watcherStopEvent;

static HHOOK g_hKbdHook = nullptr;   // hook thread
static HHOOK g_hMouseHook = nullptr; // hook thread
static HHOOK g_hProgHook = nullptr;  // UI thread
static HHOOK g_hTrayHook = nullptr;  // UI thread

static void RequestToggle(const wchar_t* source, HWND taskbar = nullptr) {
    ULONGLONG now = GetTickCount64();
    ULONGLONG last = g_lastToggleTick.load();
    if (now - last < 250) {
        Wh_Log(L"[Toggle] %s ignored (debounce, %u ms)", source, (unsigned)(now - last));
        return;
    }
    g_lastToggleTick = now;
    HWND h = g_menuHwnd.load();
    if (!h) {
        Wh_Log(L"[Toggle] %s: menu window not available", source);
        return;
    }
    Wh_Log(L"[Toggle] request from %s", source);
    PostMessageW(h, WM_APP_TOGGLE, 0, reinterpret_cast<LPARAM>(taskbar));
}

// UI thread: recompute the Start button rectangle of every taskbar and publish
// the result for the mouse hook.
static void RefreshStartRects(bool logIt) {
    std::vector<CachedStartButton> fresh;
    std::vector<HWND> taskbars;
    if (HWND primary = FindWindowW(L"Shell_TrayWnd", nullptr)) taskbars.push_back(primary);
    HWND secondary = nullptr;
    while ((secondary = FindWindowExW(nullptr, secondary, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr)
        taskbars.push_back(secondary);

    for (HWND taskbar : taskbars) {
        StartAnchor a;
        if (!GetStartAnchor(a, taskbar)) continue;
        CachedStartButton entry;
        entry.taskbar = taskbar;
        entry.taskbarRect = a.taskbarRect;
        entry.startRect = a.startButton;
        entry.reliable = a.method != 3; // the geometric fallback is not trusted for click capture
        fresh.push_back(entry);
        if (logIt)
            Wh_Log(L"[Anchor] taskbar=%p method=%d rect=(%ld,%ld,%ld,%ld) edge=%u valid=%d",
                   taskbar, a.method, a.startButton.left, a.startButton.top, a.startButton.right,
                   a.startButton.bottom, (unsigned)a.edge, entry.reliable ? 1 : 0);
        if (!entry.reliable && logIt)
            Wh_Log(L"[Anchor] Start button NOT found reliably on taskbar %p; its clicks will not be intercepted, only the Win key", taskbar);
    }

    AcquireSRWLockExclusive(&g_startCacheLock);
    g_startCache.swap(fresh);
    ReleaseSRWLockExclusive(&g_startCacheLock);
    g_startCacheTick = GetTickCount64();
}

// Hook thread helpers: read-only lookups in the published cache.
static bool PointInAnyTaskbar(POINT pt) {
    AcquireSRWLockShared(&g_startCacheLock);
    bool inside = false;
    for (const auto& e : g_startCache) {
        if (PtInRect(&e.taskbarRect, pt)) { inside = true; break; }
    }
    ReleaseSRWLockShared(&g_startCacheLock);
    return inside;
}

static bool FindStartButtonAt(POINT pt, HWND& taskbarOut) {
    AcquireSRWLockShared(&g_startCacheLock);
    bool hit = false;
    for (const auto& e : g_startCache) {
        if (e.reliable && PtInRect(&e.startRect, pt)) { taskbarOut = e.taskbar; hit = true; break; }
    }
    ReleaseSRWLockShared(&g_startCacheLock);
    return hit;
}

static LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* kbd = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        if (kbd->dwExtraInfo == KEY_MARKER) {
            return CallNextHookEx(nullptr, nCode, wParam, lParam); // event injected by us
        }
        bool isWin = (kbd->vkCode == VK_LWIN || kbd->vkCode == VK_RWIN);
        bool down = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
        bool up = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);

        if (down) {
            if (isWin) {
                if (!g_winPressed) { // ignore auto-repeat
                    g_winPressed = true;
                    g_winChorded = false;
                }
            } else if (g_winPressed) {
                g_winChorded = true; // Win+R, Win+E, ...
            }
        } else if (up && isWin) {
            bool tap = g_winPressed && !g_winChorded;
            g_winPressed = false;
            g_winChorded = false;
            if (tap) {
                Wh_Log(L"[Key] isolated Win tap detected");
                // Inert key BEFORE the Win release: cancels the native menu.
                INPUT inp[2]{};
                inp[0].type = INPUT_KEYBOARD;
                inp[0].ki.wVk = VK_DUMMY;
                inp[0].ki.dwExtraInfo = KEY_MARKER;
                inp[1].type = INPUT_KEYBOARD;
                inp[1].ki.wVk = VK_DUMMY;
                inp[1].ki.dwFlags = KEYEVENTF_KEYUP;
                inp[1].ki.dwExtraInfo = KEY_MARKER;
                SendInput(2, inp, sizeof(INPUT));
                RequestToggle(L"Win key");
                // the Win release passes through normally (no stuck key)
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* ms = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
        const POINT pt = ms->pt;
        if (wParam == WM_MOUSEMOVE) {
            // Ask the UI thread for fresh Start rectangles while the pointer is over
            // a taskbar (throttled), so a centered Windows 11 taskbar whose icons
            // shifted is measured again before the click arrives.
            if (PointInAnyTaskbar(pt)) {
                const ULONGLONG now = GetTickCount64();
                if (now - g_lastAnchorRequestTick > 600 && now - g_startCacheTick.load() > 600) {
                    g_lastAnchorRequestTick = now;
                    if (HWND h = g_menuHwnd.load()) PostMessageW(h, WM_APP_REFRESH_ANCHOR, 0, 0);
                }
            }
        } else if (wParam == WM_LBUTTONDOWN) {
            HWND taskbar = nullptr;
            if (FindStartButtonAt(pt, taskbar)) {
                // Only when a taskbar is really under the cursor: a fullscreen app
                // covering that corner must keep receiving its clicks.
                HWND root = GetAncestor(WindowFromPoint(pt), GA_ROOT);
                if (root && (root == taskbar || IsTaskbarWindow(root))) {
                    g_swallowMouseUp = true;
                    Wh_Log(L"[Mouse] click on Start button at (%ld,%ld)", pt.x, pt.y);
                    RequestToggle(L"Start click", taskbar);
                    return 1; // keeps the native menu from opening
                }
            }
            HWND menu = g_menuHwnd.load();
            if (menu && IsWindowVisible(menu)) {
                RECT rcMenu{};
                if (GetWindowRect(menu, &rcMenu) && !PtInRect(&rcMenu, pt)) {
                    PostMessageW(menu, WM_APP_HIDE, 0, 0); // light dismiss
                }
            }
        } else if (wParam == WM_LBUTTONUP && g_swallowMouseUp) {
            g_swallowMouseUp = false;
            return 1;
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

// Runs on the Progman / Shell_TrayWnd thread: PostMessage only in here.
static LRESULT CALLBACK ShellThreadGetMsgProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && wParam == PM_REMOVE) {
        MSG* msg = reinterpret_cast<MSG*>(lParam);
        if (msg->message == WM_SYSCOMMAND && (msg->wParam & 0xFFF0) == SC_TASKLIST) {
            msg->message = WM_NULL; // suppress the native activation
            RequestToggle(L"SC_TASKLIST");
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// Dedicated thread for the low-level hooks: it only pumps messages, so the
// hook procedures are never delayed by catalog scans or UI Automation.
static DWORD WINAPI HookThreadProc(LPVOID) {
    MSG queueInit{};
    PeekMessageW(&queueInit, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_hookThreadId = GetCurrentThreadId();

    const HINSTANCE hMod = GetModInstance();
    g_hKbdHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, hMod, 0);
    Wh_Log(L"[Hooks] WH_KEYBOARD_LL: %s (err=%u)", g_hKbdHook ? L"ok" : L"FAILED", g_hKbdHook ? 0 : GetLastError());
    g_hMouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, hMod, 0);
    Wh_Log(L"[Hooks] WH_MOUSE_LL: %s (err=%u)", g_hMouseHook ? L"ok" : L"FAILED", g_hMouseHook ? 0 : GetLastError());
    if (g_hookReadyEvent) SetEvent(g_hookReadyEvent.get());

    if (g_hKbdHook || g_hMouseHook) {
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    if (g_hKbdHook) { UnhookWindowsHookEx(g_hKbdHook); g_hKbdHook = nullptr; }
    if (g_hMouseHook) { UnhookWindowsHookEx(g_hMouseHook); g_hMouseHook = nullptr; }
    g_hookThreadId = 0;
    Wh_Log(L"[Hooks] hook thread finished");
    return 0;
}

static void InstallShellMessageHooks() {
    HWND prog = FindWindowW(L"Progman", nullptr);
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD tp = prog ? GetWindowThreadProcessId(prog, nullptr) : 0;
    DWORD tt = tray ? GetWindowThreadProcessId(tray, nullptr) : 0;
    if (tp) {
        g_hProgHook = SetWindowsHookExW(WH_GETMESSAGE, ShellThreadGetMsgProc, nullptr, tp);
        Wh_Log(L"[Hooks] WH_GETMESSAGE on Progman thread %u: %s", (unsigned)tp, g_hProgHook ? L"ok" : L"FAILED");
    }
    if (tt && tt != tp) {
        g_hTrayHook = SetWindowsHookExW(WH_GETMESSAGE, ShellThreadGetMsgProc, nullptr, tt);
        Wh_Log(L"[Hooks] WH_GETMESSAGE on taskbar thread %u: %s", (unsigned)tt, g_hTrayHook ? L"ok" : L"FAILED");
    }
}

static void RemoveShellMessageHooks() {
    if (g_hProgHook) { UnhookWindowsHookEx(g_hProgHook); g_hProgHook = nullptr; }
    if (g_hTrayHook) { UnhookWindowsHookEx(g_hTrayHook); g_hTrayHook = nullptr; }
}

static bool StartHookThread() {
    g_hookReadyEvent.reset(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    g_hHookThread.reset(CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, nullptr));
    if (!g_hHookThread) {
        Wh_Log(L"[Hooks] CreateThread failed: %u", GetLastError());
        return false;
    }
    if (g_hookReadyEvent) WaitForSingleObject(g_hookReadyEvent.get(), 5000);
    return g_hKbdHook != nullptr && g_hMouseHook != nullptr;
}

static void StopHookThread() {
    const DWORD tid = g_hookThreadId.load();
    if (tid) PostThreadMessageW(tid, WM_QUIT, 0, 0);
    if (g_hHookThread) {
        WaitForSingleObject(g_hHookThread.get(), INFINITE);
        g_hHookThread.reset();
    }
    g_hookReadyEvent.reset();
}

// Watches the user and common Programs folders; a change (install/uninstall of
// a Win32 app) asks the UI thread to rescan after a short quiet period.
static DWORD WINAPI ProgramsWatcherProc(LPVOID) {
    std::vector<HANDLE> waitHandles;
    waitHandles.push_back(g_watcherStopEvent.get());
    const KNOWNFOLDERID folders[] = { FOLDERID_Programs, FOLDERID_CommonPrograms };
    std::vector<HANDLE> notifications;
    for (const auto& id : folders) {
        std::wstring path;
        if (!GetKnownFolderPathString(id, path)) continue;
        HANDLE h = FindFirstChangeNotificationW(path.c_str(), TRUE,
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE);
        if (h != INVALID_HANDLE_VALUE) { notifications.push_back(h); waitHandles.push_back(h); }
    }
    struct Cleanup { std::vector<HANDLE>& h; ~Cleanup() { for (HANDLE x : h) FindCloseChangeNotification(x); } } cleanup{notifications};
    if (notifications.empty()) {
        Wh_Log(L"[Watcher] no Programs folder could be watched");
        return 0;
    }

    bool pending = false;
    while (true) {
        const DWORD wait = WaitForMultipleObjects(static_cast<DWORD>(waitHandles.size()), waitHandles.data(),
                                                  FALSE, pending ? 2000 : INFINITE);
        if (wait == WAIT_OBJECT_0) break; // stop
        if (wait == WAIT_TIMEOUT) {
            pending = false;
            if (HWND h = g_menuHwnd.load()) PostMessageW(h, WM_APP_REFRESH, 0, 0);
            continue;
        }
        const DWORD index = wait - WAIT_OBJECT_0;
        if (index >= 1 && index < waitHandles.size()) {
            pending = true; // debounce: wait for 2 s of quiet before refreshing
            if (!FindNextChangeNotification(waitHandles[index])) break;
        } else {
            break; // WAIT_FAILED / abandoned
        }
    }
    return 0;
}

static void StartProgramsWatcher() {
    g_watcherStopEvent.reset(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    if (!g_watcherStopEvent) return;
    g_hWatcherThread.reset(CreateThread(nullptr, 0, ProgramsWatcherProc, nullptr, 0, nullptr));
}

static void StopProgramsWatcher() {
    if (g_watcherStopEvent) SetEvent(g_watcherStopEvent.get());
    if (g_hWatcherThread) {
        WaitForSingleObject(g_hWatcherThread.get(), INFINITE);
        g_hWatcherThread.reset();
    }
    g_watcherStopEvent.reset();
}

static bool WaitForMainExplorerReady();

static DWORD WINAPI UiThreadProc(LPVOID) {
    // Create the thread message queue before publishing its ID, so settings
    // changes or unload requests can be posted while Explorer is initializing.
    MSG queueInit{};
    PeekMessageW(&queueInit, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_uiThreadId = GetCurrentThreadId();
    ScopedCom com;
    Wh_Log(L"[UI] bootstrap thread started (id=%u, COM=%d)", (unsigned)g_uiThreadId.load(), com.IsOk() ? 1 : 0);
    if (!WaitForMainExplorerReady()) {
        Wh_Log(L"[UI] shell did not become ready in this Explorer process; no UI hooks installed");
        g_uiThreadId = 0;
        return 0;
    }
    if (g_settingsChangedPending.exchange(false)) g_settings.Load();

    GdiplusStartupInput gdipInput;
    if (GdiplusStartup(&g_gdiplusToken, &gdipInput, nullptr) != Ok) {
        g_gdiplusToken = 0;
        Wh_Log(L"[GDI+] startup failed");
    }
    if (g_gdiplusToken && !InitializeDefaultProfileAvatar())
        Wh_Log(L"[Profile] bundled avatar unavailable; no drawn substitute will be used");
    Wh_Log(L"[UI] primary Explorer shell confirmed; initializing menu");

    bool ok = false;
    GUARDED(L"UiInit", {
        g_menu = std::make_unique<StartMenuWindow>();
        if (g_menu->Create(GetModInstance())) {
            g_menu->ApplySettings(g_settings);
            g_menuHwnd = g_menu->GetHwnd();
            g_profilePhotoStop = false;
            g_profilePhotoThread.reset(CreateThread(nullptr, 0, ProfilePhotoWorker, nullptr, 0, nullptr));
            RefreshStartRects(true);
            InstallShellMessageHooks();
            ok = StartHookThread();
            if (ok) StartProgramsWatcher();
        }
    })

    if (ok) {
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            if (!msg.hwnd && msg.message == WM_APP_SETTINGS_CHANGED) {
                GUARDED(L"Settings", {
                    g_settingsChangedPending = false;
                    g_settings.Load();
                    if (g_menu) g_menu->ApplySettings(g_settings);
                    RestartProfilePhotoWorker();
                })
                continue;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    } else {
        Wh_Log(L"[UI] initialization failed; the native Start menu stays active");
    }

    // Teardown, in dependency order, on the thread that owns the objects.
    // Each step is logged so a failure during unload can be located.
    Wh_Log(L"[UI] teardown: stopping hook thread");
    StopHookThread();
    Wh_Log(L"[UI] teardown: stopping Programs watcher");
    StopProgramsWatcher();
    Wh_Log(L"[UI] teardown: removing shell message hooks");
    RemoveShellMessageHooks();
    g_profilePhotoStop = true;
    if (g_profilePhotoThread) {
        WaitForSingleObject(g_profilePhotoThread.get(), INFINITE);
        g_profilePhotoThread.reset();
    }
    g_menuHwnd = nullptr;
    Wh_Log(L"[UI] teardown: destroying the Start window");
    GUARDED(L"Teardown", {
        g_menu.reset(); // destroys the window on the thread that created it
    })
    Wh_Log(L"[UI] teardown: releasing icon bitmap cache (%u entries)",
           g_iconBitmapCache ? (unsigned)g_iconBitmapCache->size() : 0u);
    g_iconBitmapCache.reset(); // GDI+ bitmaps destroyed before GdiplusShutdown
    Wh_Log(L"[UI] teardown: releasing stock icons");
    if (g_stockFolderIcon) { DestroyIcon(g_stockFolderIcon); g_stockFolderIcon=nullptr; }
    if (g_stockAppIcon) { DestroyIcon(g_stockAppIcon); g_stockAppIcon=nullptr; }
    Wh_Log(L"[UI] teardown: releasing profile photo");
    g_profilePhoto.reset();
    g_profilePhotoStream.Reset();
    Wh_Log(L"[UI] teardown: releasing default avatar");
    g_defaultProfileAvatar.reset();
    g_defaultProfileAvatarStream.Reset();
    { std::lock_guard<std::mutex> lock(g_profilePhotoMutex); g_profilePhotoPending.clear(); g_accountNamePending.clear(); g_accountNamePendingValid = false; }
    Wh_Log(L"[UI] teardown: GdiplusShutdown");
    if (g_gdiplusToken) { GdiplusShutdown(g_gdiplusToken); g_gdiplusToken=0; }
    Wh_Log(L"[UI] teardown: GDI+ shut down");
    g_uiThreadId = 0;
    Wh_Log(L"[UI] thread finished");
    return 0;
}

// Evaluated on the worker after Explorer started creating the shell. In
// Wh_ModInit the Shell_TrayWnd / GetShellWindow windows may not exist yet.
static bool IsMainExplorerProcess() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!tray) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(tray, &pid);
    return pid == GetCurrentProcessId();
}

static bool WaitForMainExplorerReady() {
    const DWORD currentPid = GetCurrentProcessId();
    const ULONGLONG start = GetTickCount64();
    constexpr ULONGLONG kShellStartupTimeoutMs = 120000;

    while (!g_stopRequested.load()) {
        if (IsMainExplorerProcess()) return true;

        // A different process already owns the shell: this Explorer is a folder
        // window process, not the desktop/taskbar host, so do not install hooks.
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        HWND shell = GetShellWindow();
        for (int i = 0; i < 2; ++i) {
            HWND candidate = i == 0 ? tray : shell;
            if (!candidate) continue;
            DWORD ownerPid = 0;
            GetWindowThreadProcessId(candidate, &ownerPid);
            if (ownerPid && ownerPid != currentPid) {
                Wh_Log(L"[Init] shell window belongs to Explorer PID %u, not PID %u",
                       (unsigned)ownerPid, (unsigned)currentPid);
                return false;
            }
        }

        MSG msg{};
        while (PeekMessageW(&msg, nullptr, WM_APP_SETTINGS_CHANGED,
                            WM_APP_SETTINGS_CHANGED, PM_REMOVE)) {
            g_settingsChangedPending = false;
            g_settings.Load();
        }
        if (GetTickCount64() - start >= kShellStartupTimeoutMs) {
            Wh_Log(L"[Init] timed out waiting for this Explorer process to own Shell_TrayWnd");
            return false;
        }
        Sleep(100);
    }
    return false;
}

// ===================== WINDHAWK ENTRY POINTS =====================
BOOL StartMenu_Init() {
    // Do not block Explorer's startup while its shell windows are being created.
    // The worker waits asynchronously for the process that owns Shell_TrayWnd.
    g_stopRequested = false;
    g_settingsChangedPending = false;
    g_settings.Load();
    HANDLE t = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    if (!t) {
        Wh_Log(L"[Init] CreateThread failed: %u", GetLastError());
        return FALSE;
    }
    g_hUiThread.reset(t);
    Wh_Log(L"[Init] bootstrap worker started; waiting asynchronously for the primary Explorer shell");
    return TRUE;
}

void StartMenu_SettingsChanged() {
    g_settingsChangedPending = true;
    DWORD tid = g_uiThreadId.load();
    if (tid && !PostThreadMessageW(tid, WM_APP_SETTINGS_CHANGED, 0, 0))
        Wh_Log(L"[Settings] PostThreadMessage failed: %u", GetLastError());
}

void StartMenu_Uninit() {
    Wh_Log(L"[Uninit] unloading");
    g_stopRequested = true;
    DWORD tid = g_uiThreadId.load();
    if (tid && !PostThreadMessageW(tid, WM_QUIT, 0, 0))
        Wh_Log(L"[Uninit] PostThreadMessage(WM_QUIT) failed: %u", GetLastError());
    if (g_hUiThread) {
        // The module must not unload while its worker is still executing code in it.
        WaitForSingleObject(g_hUiThread.get(), INFINITE);
        g_hUiThread.reset();
        Wh_Log(L"[Uninit] UI thread joined");
    }
    g_uiThreadId = 0;
    MetroFlyout::UnregisterFlyoutClass();
    Wh_Log(L"[Uninit] Mod successfully uninitialized.");
}

// ============================== Mod 2: Charms bar and search pane ==============================


#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <objbase.h>
#include <oleauto.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <msxml2.h>
#include <commctrl.h>
#include <shlobj.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <dwmapi.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dcomp.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <wincrypt.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <wbemcli.h>
#include <msctf.h>
#include <physicalmonitorenumerationapi.h>
#include <highlevelmonitorconfigurationapi.h>
#include <powrprof.h>
#include <wchar.h>
#include <wctype.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <utility>
#include <vector>

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

namespace Bar { static bool InvokeCharm(int id); }
namespace Pane {
static const int PANEL_W = 345, TITLE_X = 40, TITLE_Y = 30, TITLE_H = 36;
static const int LABEL_Y = 84, LABEL_H = 19;
static const int BOX_X = 40, BOX_Y = 117, BOX_W = 265, BOX_H = 32;
static const int EDIT_X = 42, EDIT_Y = 119, EDIT_W = 233, EDIT_H = 28;
static const int BTN_X = 275, BTN_W = 28;
static const int LIST_Y = 174, ROW_H = 60, ACTION_H = 40, ICON = 32;
static const wchar_t kClass[] = L"Win8UnifiedPaneRecreation";
static const wchar_t kEventName[] = L"Win8UnifiedSearchPane_Toggle";
enum { ID_EDIT = 100 };
enum State { HIDDEN, SHOWING, SHOWN, HIDING };

static CRITICAL_SECTION g_cs;
static std::wstring g_fileTpl, g_webTpl;
static COLORREF g_color = RGB(0, 150, 187);
static COLORREF g_flash = RGB(0, 0, 0);
static COLORREF g_resultColor = RGB(70, 23, 181);
static volatile LONG g_resultColorOn = 0;
static volatile LONG g_maxResults = 8, g_filesRow = 1, g_hotkey = 1;
static volatile LONG g_flashOn = 0, g_flashDelay = 50, g_scalePct = 100, g_contentPx = -1;
static volatile LONG g_titleSlidePct = 40, g_contentGroupStagger = 0, g_useThemeContent = 0, g_followThemeFade = 1;
static HANDLE g_evt = NULL, g_settingsEvt = NULL, g_thread = NULL, g_ready = NULL;
static DWORD g_tid = 0;

static std::wstring Lower(const wchar_t* s) {
    std::wstring r(s ? s : L"");
    for (auto& c : r) c = (wchar_t)towlower(c);
    return r;
}

static double NowMs() {
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return c.QuadPart * 1000.0 / (double)f.QuadPart;
}

static std::wstring UrlEncode(const std::wstring& s) {
    int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0, NULL, NULL);
    std::string u(n > 0 ? n : 0, '\0');
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), &u[0], n, NULL, NULL);
    std::wstring out;
    for (unsigned char c : u) {
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') || c == '-' || c == '_' || c == '.' || c == '~') {
            out += (wchar_t)c;
        } else {
            wchar_t t[8];
            _snwprintf(t, 7, L"%%%02X", c);
            t[7] = 0;
            out += t;
        }
    }
    return out;
}

static std::wstring Fill(std::wstring tpl, const std::wstring& q) {
    size_t p = tpl.find(L"{q}");
    if (p != std::wstring::npos) tpl.replace(p, 3, UrlEncode(q));
    return tpl;
}

static void Launch(const std::wstring& cmd) {
    const wchar_t prefix[] = L"shell:AppsFolder\\";
    if (_wcsnicmp(cmd.c_str(), prefix, wcslen(prefix)) == 0) {
        HINSTANCE r = ShellExecuteW(NULL, L"open", L"explorer.exe", cmd.c_str(), NULL, SW_SHOWNORMAL);
        if ((INT_PTR)r <= 32) Wh_Log(L"[search-pane] AppsFolder launch failed (%d)", (int)(INT_PTR)r);
        return;
    }
    if (cmd.compare(0, 3, L"::{") == 0 || cmd.compare(0, 6, L"shell:") == 0) {
        PIDLIST_ABSOLUTE pidl = NULL;
        if (SUCCEEDED(SHParseDisplayName(cmd.c_str(), NULL, &pidl, 0, NULL))) {
            SHELLEXECUTEINFOW si = {}; si.cbSize=sizeof(si);
            si.fMask=SEE_MASK_IDLIST; si.lpVerb=L"open"; si.lpIDList=pidl; si.nShow=SW_SHOWNORMAL;
            BOOL ok=ShellExecuteExW(&si); CoTaskMemFree(pidl);
            if (ok) return;
        }
    }
    HINSTANCE r = ShellExecuteW(NULL, L"open", cmd.c_str(), NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)r <= 32)
        Wh_Log(L"[search-pane] ShellExecute failed (%d) for %s", (int)(INT_PTR)r, cmd.c_str());
}

static COLORREF Mix(COLORREF a, COLORREF b, int pctB) {
    int r = (GetRValue(a) * (100 - pctB) + GetRValue(b) * pctB) / 100;
    int g = (GetGValue(a) * (100 - pctB) + GetGValue(b) * pctB) / 100;
    int bl = (GetBValue(a) * (100 - pctB) + GetBValue(b) * pctB) / 100;
    return RGB(r, g, bl);
}

static COLORREF MixF(COLORREF a, COLORREF b, double t) {
    t = std::max(0.0, std::min(1.0, t));
    return RGB((int)(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t + 0.5),
               (int)(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t + 0.5),
               (int)(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t + 0.5));
}

typedef HRESULT (WINAPI *Transform_t)(HTHEME, int, int, DWORD, TA_TRANSFORM*, DWORD, DWORD*);
typedef HRESULT (WINAPI *Timing_t)(HTHEME, int, TA_TIMINGFUNCTION*, DWORD, DWORD*);
typedef HRESULT (WINAPI *Prop_t)(HTHEME, int, int, int, void*, DWORD, DWORD*);
typedef HTHEME (WINAPI *OpenDpi_t)(HWND, LPCWSTR, UINT);
typedef HRESULT (WINAPI *Close_t)(HTHEME);

struct Bz { double v[4]; };
static const Bz kDefaultCurve = {{0.1, 0.9, 0.2, 1.0}};
static Bz g_bzSlide = kDefaultCurve, g_bzFade = kDefaultCurve;
static Bz g_bzContentFade = kDefaultCurve;
static double g_durContentFade = 170;
static Bz g_bzPanelShow = kDefaultCurve, g_bzPanelHide = kDefaultCurve;
static double g_durSlide = 1000, g_durFade = 170;
static double g_durPanelShow = 550, g_durPanelHide = 550;
static double g_stagger = 35, g_staggerCap = 333;

static double BezierY(const Bz& b, double t) {
    if (t <= 0) return 0;
    if (t >= 1) return 1;
    double lo = 0, hi = 1, s = 0;
    for (int i = 0; i < 24; i++) {
        s = (lo + hi) / 2;
        double u = 1 - s;
        double x = 3 * u * u * s * b.v[0] + 3 * u * s * s * b.v[2] + s * s * s;
        if (x < t) lo = s; else hi = s;
    }
    double u = 1 - s;
    return 3 * u * u * s * b.v[1] + 3 * u * s * s * b.v[3] + s * s * s;
}

static bool ReadBezier(Timing_t gtf, HTHEME ht, DWORD id, Bz& out) {
    DWORD b[16] = {};
    DWORD n = 0;
    if (FAILED(gtf(ht, (int)id, (TA_TIMINGFUNCTION*)b, sizeof(b), &n)) || b[0] != 1)
        return false;
    float f[4];
    memcpy(f, &b[1], sizeof(f));
    for (int i = 0; i < 4; i++) out.v[i] = f[i];
    return true;
}

static bool ReadThemeTransform(Transform_t gtr, Timing_t gtf, HTHEME animationTheme,
                               HTHEME timingTheme, int storyboard, DWORD index,
                               TA_TRANSFORM_TYPE expected, double& duration, Bz& curve) {
    DWORD buf[32] = {}; DWORD n = 0;
    HRESULT hr = gtr(animationTheme, storyboard, 1, index,
                     (TA_TRANSFORM*)buf, sizeof(buf), &n);
    if (FAILED(hr) || n < sizeof(TA_TRANSFORM)) return false;
    TA_TRANSFORM t; memcpy(&t, buf, sizeof(t));
    Bz c;
    if (t.eTransformType != expected || !t.dwDurationTime ||
        !ReadBezier(gtf, timingTheme, t.dwTimingFunctionId, c)) return false;
    duration = t.dwDurationTime; curve = c; return true;
}

// Only accept the observed kind of theme fade (0 -> 1, at time zero).
// These checks prevent interpreting an unrelated opacity transform as entrance.
// Even a matching shape is not proof that Win8 Search uses this Windows 11 ID.
static bool ReadCompatibleThemeFade(Transform_t gtr, Timing_t gtf, HTHEME ha,
                                    HTHEME ht, double& duration, Bz& curve) {
    DWORD data[32] = {}; DWORD size = 0;
    if (FAILED(gtr(ha,32,1,1,(TA_TRANSFORM*)data,sizeof(data),&size)) ||
        size < sizeof(TA_TRANSFORM_OPACITY)) return false;
    TA_TRANSFORM_OPACITY op; memcpy(&op,data,sizeof(op));
    if (op.header.eTransformType != TATT_OPACITY ||
        !(op.header.eFlags & TATF_HASINITIALVALUES) ||
        (op.header.eFlags & TATF_TARGETVALUES_USER) || op.header.dwStartTime != 0 ||
        op.header.dwDurationTime == 0 || op.header.dwDurationTime > 3000 ||
        !std::isfinite(op.rOpacity) || !std::isfinite(op.rInitialOpacity) ||
        std::abs(op.rOpacity - 1.0f) > 0.001f || std::abs(op.rInitialOpacity) > 0.001f) return false;
    Bz c;
    if (!ReadBezier(gtf,ht,op.header.dwTimingFunctionId,c)) return false;
    for (double x : c.v) if (!std::isfinite(x)) return false;
    if (c.v[0]<0 || c.v[0]>1 || c.v[2]<0 || c.v[2]>1 ||
        c.v[1]<0 || c.v[1]>1 || c.v[3]<0 || c.v[3]>1) return false;
    curve=c; duration=op.header.dwDurationTime; return true;
}

static void ReadThemeAnim(HWND hwnd) {
    g_bzSlide = g_bzFade = g_bzPanelShow = g_bzPanelHide = kDefaultCurve;
    g_durSlide = 1000; g_durFade = 170; g_durPanelShow = g_durPanelHide = 550;
    g_bzContentFade = kDefaultCurve; g_durContentFade = 170;
    g_stagger = 35; g_staggerCap = 333;
    HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
    if (!ux) return;
    auto openDpi = (OpenDpi_t)GetProcAddress(ux, "OpenThemeDataForDpi");
    auto close = (Close_t)GetProcAddress(ux, "CloseThemeData");
    auto gtr = (Transform_t)GetProcAddress(ux, "GetThemeAnimationTransform");
    auto gtf = (Timing_t)GetProcAddress(ux, "GetThemeTimingFunction");
    auto gprop = (Prop_t)GetProcAddress(ux, "GetThemeAnimationProperty");
    if (!close || !gtr || !gtf) {
        Wh_Log(L"[search-pane] theme animation exports missing; using defaults");
        return;
    }
    HTHEME ha = openDpi ? openDpi(NULL, L"animations", 96) : NULL;
    HTHEME ht = openDpi ? openDpi(NULL, L"timingfunction", 96) : NULL;
    if (!ha) ha = OpenThemeData(NULL, L"animations");
    if (!ht) ht = OpenThemeData(NULL, L"timingfunction");
    if (!ha) ha = OpenThemeData(hwnd, L"animations");
    if (!ht) ht = OpenThemeData(hwnd, L"timingfunction");
    bool content=false, fade=false, show=false, hide=false, contentFadeFromTheme=false;
    if (ha && ht) {
        if (g_useThemeContent) {
            content=ReadThemeTransform(gtr,gtf,ha,ht,32,0,TATT_TRANSLATE_2D,g_durSlide,g_bzSlide);
            fade=ReadThemeTransform(gtr,gtf,ha,ht,32,1,TATT_OPACITY,g_durFade,g_bzFade);
        }
        if (g_followThemeFade)
            contentFadeFromTheme=ReadCompatibleThemeFade(gtr,gtf,ha,ht,g_durContentFade,g_bzContentFade);
        show=ReadThemeTransform(gtr,gtf,ha,ht,84,0,TATT_TRANSLATE_2D,g_durPanelShow,g_bzPanelShow);
        hide=ReadThemeTransform(gtr,gtf,ha,ht,85,0,TATT_TRANSLATE_2D,g_durPanelHide,g_bzPanelHide);
    }
    if (ha && gprop) {
        DWORD v=0,n=0;
        if (SUCCEEDED(gprop(ha,32,1,2,&v,sizeof(v),&n)) && n>=sizeof(v) && v>0 && v<1000) g_stagger=v;
        v=0; n=0;
        if (SUCCEEDED(gprop(ha,32,1,3,&v,sizeof(v),&n)) && n>=sizeof(v) && v>0 && v<5000) g_staggerCap=v;
    }
    if (ha) close(ha); if (ht) close(ht);
    Wh_Log(L"[search-pane] theme: content32=%d %.0fms fade32=%d %.0fms panel-show84=%d %.0fms panel-hide85=%d %.0fms stagger=%.0f/%.0fms",
           (int)content,g_durSlide,(int)fade,g_durFade,(int)show,g_durPanelShow,(int)hide,g_durPanelHide,g_stagger,g_staggerCap);
    Wh_Log(L"[search-pane] content slide=%s; content fade=%s %.0fms curve=(%.3f,%.3f,%.3f,%.3f)",
           g_useThemeContent ? L"theme/experimental" : L"Win8.1 XAML",
           contentFadeFromTheme ? L"theme32" : L"Win8.1 fallback",
           g_durContentFade,g_bzContentFade.v[0],g_bzContentFade.v[1],g_bzContentFade.v[2],g_bzContentFade.v[3]);
}
static double ScaledDur(double ms) { return std::max(1.0, ms * (double)g_scalePct / 100.0); }
static double SlideDur() { return ScaledDur(g_durSlide); }
static double FadeDur() { return ScaledDur(g_durFade); }
static double ContentFadeDur() { return ScaledDur(g_durContentFade); }
static double PanelShowDur() { return ScaledDur(g_durPanelShow); }
static double HideDur() { return ScaledDur(g_durPanelHide); }
static double ElemDelay(int i) { return std::min(i * g_stagger, g_staggerCap) * (double)g_scalePct / 100.0; }

struct App { std::wstring name, lname, path, command; bool modern = false, setting = false, modernSetting = false; std::vector<BYTE> pidl; std::wstring activation, keywords; };
static std::vector<App> g_apps;
static DWORD g_appsTick = 0;
static bool g_appsScanned = false;
static HANDLE g_scanThread = NULL;
static HWND g_scanNotifyWindow = NULL;
static std::vector<App> g_stagedApps;
static std::map<std::wstring, HICON> g_iconCache;
static const UINT kAppsReadyMessage = WM_APP + 23;

static std::vector<App> g_modernSettings, g_stagedModernSettings;
static HANDLE g_modernThread=NULL;
static const UINT kModernReadyMessage=WM_APP+36;

static std::wstring XmlText(IXMLDOMNode* parent, const wchar_t* xpath) {
    if (!parent) return L"";
    IXMLDOMNode* n=NULL; BSTR query=SysAllocString(xpath); BSTR value=NULL;
    HRESULT hr=parent->selectSingleNode(query,&n); SysFreeString(query);
    std::wstring result;
    if (hr==S_OK && n && SUCCEEDED(n->get_text(&value)) && value) result.assign(value,SysStringLen(value));
    SysFreeString(value); if (n) n->Release(); return result;
}
static std::wstring ExpandSettingResource(const std::wstring& raw) {
    if (raw.empty() || raw[0]!=L'@') return raw;
    if (raw.size()>1 && raw[1]==L'@') {
        std::wstring out; size_t pos=1;
        while (pos<raw.size()) {
            size_t next=raw.find(L'@',pos+1);
            out+=ExpandSettingResource(raw.substr(pos,next==std::wstring::npos ? next : next-pos));
            out+=L' '; if (next==std::wstring::npos) break; pos=next;
        }
        return out;
    }
    wchar_t text[2048]={};
    HRESULT hr=SHLoadIndirectString(raw.c_str(),text,2048,NULL);
    if (FAILED(hr) && raw.size()>4 && raw.compare(0,2,L"@{")==0 && raw.back()==L'}') {
        size_t q=raw.find(L'?');
        if (q!=std::wstring::npos && q>2) {
            typedef LONG (WINAPI *GetFamilies)(PCWSTR,UINT32*,PWSTR*,UINT32*,PWSTR);
            auto fn=reinterpret_cast<GetFamilies>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"GetPackagesByPackageFamily"));
            if (fn) {
                std::wstring family=raw.substr(2,q-2); UINT32 count=0,length=0;
                if (fn(family.c_str(),&count,NULL,&length,NULL)==ERROR_INSUFFICIENT_BUFFER && count && count<1024 && length && length<262144) {
                    std::vector<PWSTR> names(count); std::vector<wchar_t> buffer(length);
                    if (fn(family.c_str(),&count,names.data(),&length,buffer.data())==ERROR_SUCCESS && count && names[0]) {
                        std::wstring full=L"@{"+std::wstring(names[0])+raw.substr(q);
                        hr=SHLoadIndirectString(full.c_str(),text,2048,NULL);
                    }
                }
            }
        }
    }
    return SUCCEEDED(hr) ? std::wstring(text) : L"";
}
static std::wstring XmlTranslated(IXMLDOMNode* node, const wchar_t* path) {
    return ExpandSettingResource(XmlText(node,path));
}
static std::wstring SafeSettingId(IXMLDOMNode* n, const wchar_t* leaf) {
    std::wstring modern=L"SettingIdentity/SettingPaths/Path/"+std::wstring(leaf);
    std::wstring old=L"SettingIdentity/"+std::wstring(leaf);
    std::wstring s=XmlTranslated(n,modern.c_str()); if (s.empty()) s=XmlTranslated(n,old.c_str());
    if (s.size()>256 || s.find_first_of(L"&=\r\n\t")!=std::wstring::npos) return L"";
    return s;
}
static DWORD WINAPI ModernSettingsWorker(LPVOID) {
    HRESULT co=CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);
    std::vector<App> out; IXMLDOMDocument* doc=NULL; CLSID clsid;
    HRESULT hr=SUCCEEDED(co) ? CLSIDFromProgID(L"Msxml2.FreeThreadedDOMDocument.6.0",&clsid) : co;
    if (FAILED(hr) && SUCCEEDED(co)) hr=CLSIDFromProgID(L"Msxml2.FreeThreadedDOMDocument",&clsid);
    if (SUCCEEDED(hr)) hr=CoCreateInstance(clsid,NULL,CLSCTX_INPROC_SERVER,__uuidof(IXMLDOMDocument),(void**)&doc);
    if (SUCCEEDED(hr) && doc) {
        doc->put_async(VARIANT_FALSE); doc->put_resolveExternals(VARIANT_FALSE); doc->put_validateOnParse(VARIANT_FALSE);
        wchar_t windir[MAX_PATH]={}; UINT n=GetWindowsDirectoryW(windir,MAX_PATH);
        const wchar_t* names[]={L"AllSystemSettings_{FDB289F3-FCFC-4702-8015-18926E996EC1}.xml",L"AllSystemSettings_{253E530E-387D-4BC2-959D-E6F86122E5F2}.xml"};
        bool loaded=false;
        for (auto name:names) if (n && n<MAX_PATH) {
            std::wstring file=std::wstring(windir)+L"\\ImmersiveControlPanel\\Settings\\"+name;
            VARIANT v; VariantInit(&v); v.vt=VT_BSTR; v.bstrVal=SysAllocString(file.c_str()); VARIANT_BOOL ok=VARIANT_FALSE;
            HRESULT r=doc->load(v,&ok); VariantClear(&v);
            if (SUCCEEDED(r) && ok==VARIANT_TRUE) {loaded=true; break;}
        }
        if (loaded) {
            IXMLDOMNode* root=NULL; BSTR xp=SysAllocString(L"PCSettings");
            doc->selectSingleNode(xp,&root); SysFreeString(xp);
            IXMLDOMNode* node=NULL; if (root) root->get_firstChild(&node);
            size_t count=0;
            while (node && count++<20000) {
                std::wstring page=SafeSettingId(node,L"PageID"), host=SafeSettingId(node,L"HostID");
                bool external=(_wcsicmp(host.c_str(),L"{12B1697E-D3A0-4DBC-B568-CCF64A3F934D}")==0 ||
                    _wcsicmp(host.c_str(),L"{7E0522FC-1AC4-41CA-AFD0-3610417A9C41}")==0 ||
                    _wcsicmp(host.c_str(),L"{6E6DDBCB-9C89-434B-A994-D5F22239523B}")==0);
                if (!page.empty() && !external) {
                    std::wstring name=XmlTranslated(node,L"SettingInformation/Description");
                    if (name.empty()) name=XmlTranslated(node,L"SettingInformation/Name");
                    if (!name.empty() && name.size()<512) {
                        App a; a.name=name; a.lname=Lower(name.c_str()); a.setting=true; a.modern=true; a.modernSetting=true;
                        a.keywords=Lower((XmlTranslated(node,L"SettingInformation/HighKeywords")+L" "+XmlTranslated(node,L"SettingInformation/LowKeywords")+L" "+XmlTranslated(node,L"SettingInformation/Keywords")).c_str());
                        a.activation=L"page="+page;
                        std::wstring id=SafeSettingId(node,L"SettingID"), group=SafeSettingId(node,L"GroupID");
                        if (!id.empty()) a.activation+=L"&target="+id; else if (!group.empty()) a.activation+=L"&group="+group;
                        a.activation+=L"&ActivationType=Search";
                        out.push_back(std::move(a));
                    }
                }
                IXMLDOMNode* next=NULL; node->get_nextSibling(&next); node->Release(); node=next;
            }
            if (node) node->Release(); if (root) root->Release();
        } else Wh_Log(L"[modern-settings] catalog XML not found or could not be loaded");
        doc->Release();
    } else Wh_Log(L"[modern-settings] MSXML unavailable hr=0x%08lx",(unsigned long)hr);
    Wh_Log(L"[modern-settings] catalog entries=%u",(unsigned)out.size());
    EnterCriticalSection(&g_cs); g_stagedModernSettings.swap(out); LeaveCriticalSection(&g_cs);
    if (SUCCEEDED(co)) CoUninitialize();
    PostMessageW(g_scanNotifyWindow,kModernReadyMessage,0,0);
    return 0;
}
static void FinishModernSettingsScan() {
    if (!g_modernThread) return;
    WaitForSingleObject(g_modernThread,INFINITE); CloseHandle(g_modernThread); g_modernThread=NULL;
    EnterCriticalSection(&g_cs); g_modernSettings.swap(g_stagedModernSettings); g_stagedModernSettings.clear(); LeaveCriticalSection(&g_cs);
}

static void ScanDir(const std::wstring& dir, std::vector<App>& out) {
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        const wchar_t* n = fd.cFileName;
        if (n[0] == L'.' && (!n[1] || (n[1] == L'.' && !n[2]))) continue;
        std::wstring p = dir + L"\\" + n;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) ScanDir(p, out);
        } else {
            size_t len = wcslen(n);
            if (len > 4 && _wcsicmp(n + len - 4, L".lnk") == 0) {
                App a;
                a.name.assign(n, len - 4);
                a.lname = Lower(a.name.c_str());
                a.path = p;
                out.push_back(std::move(a));
            }
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

// Enumerate Store/UWP/MSIX entries from the Windows AppsFolder. The AUMID
// identifies the installed app; no package-directory scanning is needed.
static size_t ScanModernApps(std::vector<App>& out) {
    IShellItem* folder = NULL;
    IEnumShellItems* items = NULL;
    HRESULT hr = SHCreateItemFromParsingName(L"shell:AppsFolder", NULL,
                                             __uuidof(IShellItem), (void**)&folder);
    if (SUCCEEDED(hr)) hr = folder->BindToHandler(NULL, BHID_EnumItems,
                                                   __uuidof(IEnumShellItems), (void**)&items);
    if (FAILED(hr) || !items) {
        Wh_Log(L"[search-pane] AppsFolder enumeration failed: 0x%08lx", (unsigned long)hr);
        if (items) items->Release();
        if (folder) folder->Release();
        return 0;
    }
    const PROPERTYKEY appIdKey = {{0x9f4c2855,0x9f79,0x4b39,{0xa8,0xd0,0xe1,0xd4,0x2d,0xe1,0xd5,0xf3}},5};
    size_t added = 0;
    IShellItem* item = NULL;
    ULONG fetched = 0;
    while (items->Next(1, &item, &fetched) == S_OK && fetched == 1) {
        PWSTR name = NULL, id = NULL;
        item->GetDisplayName(SIGDN_NORMALDISPLAY, &name);
        IShellItem2* item2 = NULL;
        if (SUCCEEDED(item->QueryInterface(__uuidof(IShellItem2), (void**)&item2))) {
            item2->GetString(appIdKey, &id);
            item2->Release();
        }
        if (!id || !*id) {
            CoTaskMemFree(id); id = NULL;
            item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &id);
        }
        if (name && *name && id && wcschr(id, L'!') && !wcschr(id, L'\\') && !wcschr(id, L'/')) {
            App a;
            a.name = name; a.lname = Lower(name);
            a.path = L"shell:AppsFolder\\" + std::wstring(id);
            a.modern = true;
            out.push_back(std::move(a));
            ++added;
        }
        CoTaskMemFree(id); CoTaskMemFree(name);
        item->Release(); item = NULL; fetched = 0;
    }
    items->Release(); folder->Release();
    return added;
}
static std::wstring ModernSettingsUri(const std::wstring& name) {
    std::wstring l=Lower(name.c_str());
    struct Entry { const wchar_t* key; const wchar_t* uri; };
    static const Entry entries[]={
        {L"game mode",L"ms-settings:gaming-gamemode"},{L"night light",L"ms-settings:nightlight"},{L"advanced display",L"ms-settings:display-advanced"},
        {L"graphics",L"ms-settings:display-advancedgraphics"},{L"display",L"ms-settings:display"},
        {L"taskbar",L"ms-settings:taskbar"},{L"lock screen",L"ms-settings:lockscreen"},
        {L"background",L"ms-settings:personalization-background"},{L"color",L"ms-settings:personalization-colors"},
        {L"theme",L"ms-settings:themes"},{L"personalization",L"ms-settings:personalization"},
        {L"default app",L"ms-settings:defaultapps"},{L"startup app",L"ms-settings:startupapps"},
        {L"installed app",L"ms-settings:appsfeatures"},{L"apps & features",L"ms-settings:appsfeatures"},
        {L"optional feature",L"ms-settings:optionalfeatures"},{L"uninstall",L"ms-settings:appsfeatures"},
        {L"wi-fi",L"ms-settings:network-wifi"},{L"wifi",L"ms-settings:network-wifi"},
        {L"ethernet",L"ms-settings:network-ethernet"},{L"vpn",L"ms-settings:network-vpn"},
        {L"proxy",L"ms-settings:network-proxy"},{L"hotspot",L"ms-settings:network-mobilehotspot"},
        {L"airplane",L"ms-settings:network-airplanemode"},{L"network",L"ms-settings:network-status"},
        {L"bluetooth",L"ms-settings:bluetooth"},{L"printer",L"ms-settings:printers"},
        {L"touchpad",L"ms-settings:devices-touchpad"},{L"mouse",L"ms-settings:mousetouchpad"},
        {L"typing",L"ms-settings:typing"},{L"camera",L"ms-settings:privacy-webcam"},
        {L"microphone",L"ms-settings:privacy-microphone"},{L"location",L"ms-settings:privacy-location"},
        {L"privacy",L"ms-settings:privacy"},{L"windows update",L"ms-settings:windowsupdate"},
        {L"update",L"ms-settings:windowsupdate"},{L"sound",L"ms-settings:sound"},
        {L"volume",L"ms-settings:sound"},{L"notification",L"ms-settings:notifications"},
        {L"battery",L"ms-settings:powersleep"},{L"power",L"ms-settings:powersleep"},
        {L"storage",L"ms-settings:storagesense"},{L"region",L"ms-settings:regionformatting"},
        {L"language",L"ms-settings:regionlanguage"},{L"time",L"ms-settings:dateandtime"},
        {L"sign-in",L"ms-settings:signinoptions"},{L"account",L"ms-settings:accounts"},
        {L"activation",L"ms-settings:activation"},{L"recovery",L"ms-settings:recovery"},
        {L"about",L"ms-settings:about"},{L"accessibility",L"ms-settings:easeofaccess"},
        {L"clipboard",L"ms-settings:clipboard"},{L"multitasking",L"ms-settings:multitasking"}
    };
    for (const auto& e:entries) if (l.find(e.key)!=std::wstring::npos) return e.uri;
    return L"ms-settings:";
}

static size_t ScanSettingsFolder(const wchar_t* parsingName, std::vector<App>& out, bool modernSettings=false) {
    IShellItem* folder=NULL; IEnumShellItems* items=NULL;
    HRESULT hr=SHCreateItemFromParsingName(parsingName,NULL,__uuidof(IShellItem),(void**)&folder);
    if (SUCCEEDED(hr)) hr=folder->BindToHandler(NULL,BHID_EnumItems,__uuidof(IEnumShellItems),(void**)&items);
    size_t n=0;
    if (SUCCEEDED(hr) && items) {
        IShellItem* item=NULL; ULONG got=0;
        while (items->Next(1,&item,&got)==S_OK && got==1) {
            PWSTR display=NULL, path=NULL;
            item->GetDisplayName(SIGDN_NORMALDISPLAY,&display);
            item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING,&path);
            if (display && *display && path && *path) {
                App a; a.name=display; a.lname=Lower(display); a.path=path; a.setting=true;
                PIDLIST_ABSOLUTE absolute=NULL;
                HRESULT pidlHr=SHGetIDListFromObject(item,&absolute);
                if (SUCCEEDED(pidlHr) && absolute) {
                    UINT cb=ILGetSize(absolute);
                    if (cb>=sizeof(USHORT) && cb<=1024*1024) {
                        const BYTE* bytes=reinterpret_cast<const BYTE*>(absolute);
                        a.pidl.assign(bytes,bytes+cb);
                    }
                    CoTaskMemFree(absolute);
                } else {
                    Wh_Log(L"[settings-pidl] get PIDL failed hr=0x%08lx name=%s", (unsigned long)pidlHr, display);
                    CoTaskMemFree(absolute);
                }
                if (modernSettings) a.command=ModernSettingsUri(a.name);
                IShellItem2* item2=NULL; PWSTR target=NULL;
                const PROPERTYKEY key={{0xb9b4b3fc,0x2b51,0x4a42,{0xb5,0xd8,0x32,0x41,0x46,0xaf,0xcf,0x25}},2};
                if (SUCCEEDED(item->QueryInterface(__uuidof(IShellItem2),(void**)&item2))) {
                    if (SUCCEEDED(item2->GetString(key,&target)) && target && _wcsnicmp(target,L"ms-settings:",12)==0 && wcslen(target)<512 && !wcspbrk(target,L" \t\r\n\"")) a.command=target;
                    CoTaskMemFree(target); item2->Release();
                }
                a.modernSetting=modernSettings || (!a.command.empty() && _wcsnicmp(a.command.c_str(),L"ms-settings:",12)==0);
                out.push_back(std::move(a)); ++n;
            }
            CoTaskMemFree(display); CoTaskMemFree(path); item->Release(); item=NULL; got=0;
        }
    }
    if (items) items->Release(); if (folder) folder->Release();
    return n;
}

static DWORD WINAPI AppScanWorker(LPVOID) {
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    std::vector<App> results;
    App pc; pc.name = L"This PC"; pc.lname = Lower(pc.name.c_str());
    pc.path = L"shell:MyComputerFolder"; results.push_back(std::move(pc));
    wchar_t buf[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_COMMON_PROGRAMS, NULL, 0, buf))) ScanDir(buf, results);
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_PROGRAMS, NULL, 0, buf))) ScanDir(buf, results);
    size_t modern = SUCCEEDED(com) ? ScanModernApps(results) : 0;
    size_t settings = 0;
    if (SUCCEEDED(com)) {
        settings += ScanSettingsFolder(L"shell:ControlPanelFolder", results);
        settings += ScanSettingsFolder(L"shell:::{ED7BA470-8E54-465E-825C-99712043E01C}", results);
        settings += ScanSettingsFolder(L"shell:::{82E749ED-B971-4550-BAF7-06AA2BF7E836}", results, true);
    }
    Wh_Log(L"[search-pane] enumerated %u shell settings", (unsigned)settings);
    EnterCriticalSection(&g_cs);
    g_stagedApps.swap(results);
    LeaveCriticalSection(&g_cs);
    Wh_Log(L"[search-pane] app scan finished: %u modern apps", (unsigned)modern);
    PostMessageW(g_scanNotifyWindow, kAppsReadyMessage, 0, 0);
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}
static void RefreshApps() {
    DWORD now = GetTickCount();
    if (g_scanThread || (g_appsScanned && now - g_appsTick < 30000)) return;
    g_scanThread = CreateThread(NULL, 0, AppScanWorker, NULL, 0, NULL);
    if (!g_scanThread) Wh_Log(L"[search-pane] app scan thread failed: %lu", GetLastError());
}
static void ClearIconCache() {
    for (auto& p : g_iconCache) if (p.second) DestroyIcon(p.second);
    g_iconCache.clear();
}
static void FinishAppScan() {
    if (!g_scanThread) return;
    WaitForSingleObject(g_scanThread, INFINITE);
    CloseHandle(g_scanThread); g_scanThread = NULL;
    EnterCriticalSection(&g_cs);
    g_apps.swap(g_stagedApps);
    g_stagedApps.clear();
    LeaveCriticalSection(&g_cs);
    ClearIconCache();
    g_appsTick = GetTickCount();
    g_appsScanned = true;
}

static HICON ImageListIcon(const std::wstring& path, bool isShellItem) {
    PIDLIST_ABSOLUTE pidl = NULL;
    if (isShellItem && FAILED(SHParseDisplayName(path.c_str(), NULL, &pidl, 0, NULL))) return NULL;
    SHFILEINFOW info = {};
    UINT flags = SHGFI_SYSICONINDEX | SHGFI_LARGEICON | (isShellItem ? SHGFI_PIDL : 0);
    HIMAGELIST list = (HIMAGELIST)SHGetFileInfoW(isShellItem ? (LPCWSTR)pidl : path.c_str(),
                                                  0, &info, sizeof(info), flags);
    if (pidl) CoTaskMemFree(pidl);
    return list ? ImageList_GetIcon(list, info.iIcon, ILD_NORMAL) : NULL;
}
static HICON ModernImageFactoryIcon(const std::wstring& path) {
    IShellItemImageFactory* factory = NULL;
    HRESULT hr = SHCreateItemFromParsingName(path.c_str(), NULL,
                     __uuidof(IShellItemImageFactory), (void**)&factory);
    if (FAILED(hr) || !factory) return NULL;
    SIZE size = {32, 32}; HBITMAP bitmap = NULL;
    hr = factory->GetImage(size, (SIIGBF)(SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK), &bitmap);
    factory->Release();
    if (FAILED(hr) || !bitmap) return NULL;
    BITMAP bm = {};
    HICON icon = NULL;
    if (GetObjectW(bitmap, sizeof(bm), &bm) && bm.bmWidth > 0 && bm.bmHeight > 0) {
        HBITMAP mask = CreateBitmap(bm.bmWidth, bm.bmHeight, 1, 1, NULL);
        if (mask) {
            ICONINFO ii = {}; ii.fIcon = TRUE; ii.hbmColor = bitmap; ii.hbmMask = mask;
            icon = CreateIconIndirect(&ii);
            DeleteObject(mask);
        }
    }
    DeleteObject(bitmap);
    return icon;
}
static HICON GetAppIcon(const std::wstring& path, bool modern) {
    auto it = g_iconCache.find(path);
    if (it != g_iconCache.end()) return it->second ? CopyIcon(it->second) : NULL;
    HICON icon = modern ? ModernImageFactoryIcon(path) : NULL;
    if (!icon) icon = ImageListIcon(path, modern);
    g_iconCache[path] = icon;
    return icon ? CopyIcon(icon) : NULL;
}

static int Score(const std::wstring& l, const std::wstring& q) {
    size_t p = l.find(q);
    if (p == std::wstring::npos) return -1;
    if (p == 0) return 0;
    wchar_t c = l[p - 1];
    return (c == L' ' || c == L'-' || c == L'_' || c == L'.') ? 1 : 2;
}

struct Row { std::wstring text, cmd, path; HICON icon = NULL; bool action = false, setting = false, file = false, modernSetting = false; std::vector<BYTE> pidl; std::wstring activation; };
struct AnimVals {
    COLORREF bg = 0, txt = 0;
    int dx[3] = {0, 0, 0};
    bool operator==(const AnimVals& o) const {
        return bg == o.bg && txt == o.txt && dx[0] == o.dx[0] && dx[1] == o.dx[1] && dx[2] == o.dx[2];
    }
};

enum PanelMode { MODE_SEARCH, MODE_SETTINGS, MODE_DEVICES };
static PanelMode p_mode = MODE_SEARCH;
static HWND p_wnd = NULL, p_edit = NULL;
static PVOID volatile p_previousWindow = NULL;
static HWND ExternalForeground(HWND fg) {
    HWND root=fg ? GetAncestor(fg,GA_ROOT) : NULL;
    if (root == p_wnd) return (HWND)InterlockedCompareExchangePointer(&p_previousWindow,NULL,NULL);
    return root ? root : fg;
}
static void RememberExternalForeground() {
    HWND fg=GetForegroundWindow(); HWND root=fg ? GetAncestor(fg,GA_ROOT) : NULL;
    if(root && root!=p_wnd) InterlockedExchangePointer(&p_previousWindow,root);
}
static const UINT kNativeDismissMessage=WM_APP+42;
static const UINT kDevicesOpenMessage=WM_APP+45;
static int devPage=0,devHover=-1,devDown=-1,devSelected=-1;
static int devPressed=-1, devPending=-1;
static bool devPressHeld=false, devReturning=false;
static double devPressStart=0;
static const UINT_PTR kDevicePressTimer=9217, kDeviceSwitchPhaseTimer=9218;
static bool p_deviceSwitchPending=false;
static PanelMode p_deviceSwitchTarget=MODE_SEARCH;
static void CancelDevicePress();
static const UINT_PTR kSwitchTimer=9197, kSettingPressTimer=9198;
static const UINT_PTR kVolumeCloseTimer=9199, kVolumePollTimer=9200;
static bool RequestPanel(PanelMode mode);
static void DismissForNative();
static void RequestSettingsViaBar();
static WNDPROC p_editProc = NULL;
static State p_state = HIDDEN;
static bool p_animating = false;
static UINT p_dpi = 96;
static int p_xFrom = 0, p_xTo = 0, p_y = 0, p_h = 0, p_editX = 0, p_editY = 0;
static int p_editDx = 0, p_hideFromX = 0, p_currentX = 0;
static double p_animStart = 0, p_graceUntil = 0;
static std::vector<Row> p_rows;
static unsigned long long p_rowsRevision = 0;
static int p_sel = -1, p_hover = -1;
static int p_scroll = 0, p_wheelRemainder = 0, p_dragStartY = 0, p_dragStartScroll = 0;
static bool p_scrollHover = false, p_scrollDrag = false;
static int p_scrollArrowDir = 0;
static bool p_scrollArrowInside = false;
static const UINT_PTR kScrollArrowTimer = 9195;
static std::wstring p_scrollQuery;
static int p_scrollScope = -1;
static int p_pressed = -1, p_pressButton = 0;
static bool p_mouseDown = false;
static double p_pressStart = 0;
static const UINT_PTR kPressTimer = 9191, kEditRestoreTimer = 9193, kContextApplyTimer = 9194;
static bool p_editRestorePending = false, p_editRegionHidden = false, p_editHiddenForFlyout = false;
static void PrefetchContextRows();
static void PrefetchContextRow(int i);
static void ClearQueuedContextPrefetch();
static void ResetPress();
static int p_scope = 0, p_scopeHover = -1;
static bool p_scopeOpen = false, p_shellMenuOpen = false;
static IContextMenu2* p_shellMenu2 = NULL;
static IContextMenu3* p_shellMenu3 = NULL;
enum ContextAction { CONTEXT_SHELL, CONTEXT_OPEN, CONTEXT_RUNAS, CONTEXT_LOCATION, CONTEXT_COPY, CONTEXT_APPS_SETTINGS, EDIT_UNDO, EDIT_CUT, EDIT_COPY, EDIT_PASTE, EDIT_DELETE, EDIT_SELECT_ALL };
struct ContextCommand { std::wstring label; ContextAction action; UINT shellId; std::wstring nativeLabel, nativeVerb; };
struct NativeCommand { std::wstring label, verb; UINT id; };
static std::vector<ContextCommand> p_contextCommands;
static std::wstring p_contextPath;
static bool p_contextOpen = false, p_contextResultsPending = false, p_contextIsEdit = false;
static const UINT kContextResultsMessage = WM_APP + 25;
static int p_contextHover = -1, p_contextX=0, p_contextY=0, p_contextW=0, p_contextH=0;
static const int CONTEXT_SURFACE_W=260, CONTEXT_SURFACE_H=344;
static void CloseContextMenu();
static void ExecuteContext(int index);
static void ShowEditContextMenu(POINT pt);

static const wchar_t* kScopeNames[] = {L"Everywhere", L"Settings", L"Files", L"Web images", L"Web videos"};
static const int SCOPE_X = 18, SCOPE_Y = 112, SCOPE_W = 310, SCOPE_H = 224;
static const int SCOPE_TOP = 12, SCOPE_ITEM_H = 40;
static HFONT p_fTitle = NULL, p_fLabel = NULL, p_fEdit = NULL, p_fRow = NULL;
static HBRUSH p_bRest = NULL, p_bWhite = NULL;
static COLORREF p_rest = RGB(204, 234, 241);
static UINT p_resDpi = 0;
static COLORREF p_resColor = 0;
static HDC p_mem = NULL;
static HBITMAP p_bmp = NULL, p_oldBmp = NULL;
static int p_bw = 0, p_bh = 0;
static AnimVals p_last;
static bool p_bufferDirty = true;
static bool p_hasFrame = false;
static HANDLE p_frameTimer = NULL;
static LONGLONG p_lastFrameDeadline = 0;
static bool c_refreshPosted = false;
static const UINT kRefreshMessage = WM_APP + 22;

struct IndexedFile { std::wstring name, path; };
static HANDLE g_indexWake = NULL, g_indexQuit = NULL, g_indexThread = NULL;
static std::wstring g_indexRequest;
static unsigned long long g_indexGeneration = 0, g_indexStagedGeneration = 0;
static bool g_indexStagedReady = false;
static std::vector<IndexedFile> g_indexStaged;
static std::vector<IndexedFile> p_indexFiles;
static std::wstring p_indexQuery, p_requestedQuery;
static const UINT kIndexReadyMessage = WM_APP + 24;
static const UINT_PTR kIndexTimer = 9192;

static HRESULT AutoCall(IDispatch* object, const wchar_t* name, WORD flags,
                        VARIANT* args, UINT count, VARIANT* result = NULL) {
    if (!object) return E_POINTER;
    DISPID id; LPOLESTR n = (LPOLESTR)name;
    HRESULT hr = object->GetIDsOfNames(IID_NULL, &n, 1, LOCALE_USER_DEFAULT, &id);
    if (FAILED(hr)) return hr;
    DISPID put = DISPID_PROPERTYPUT;
    DISPPARAMS dp = {args, (flags & DISPATCH_PROPERTYPUT) ? &put : NULL, count,
                     (flags & DISPATCH_PROPERTYPUT) ? 1u : 0u};
    EXCEPINFO ex = {}; UINT argError = 0;
    VARIANT tmp; VariantInit(&tmp);
    hr = object->Invoke(id, IID_NULL, LOCALE_USER_DEFAULT, flags, &dp, result ? result : &tmp, &ex, &argError);
    if (!result) VariantClear(&tmp);
    SysFreeString(ex.bstrSource); SysFreeString(ex.bstrDescription); SysFreeString(ex.bstrHelpFile);
    return hr;
}
static VARIANT StrVariant(const std::wstring& value) {
    VARIANT v; VariantInit(&v); v.vt=VT_BSTR; v.bstrVal=SysAllocStringLen(value.data(), (UINT)value.size()); return v;
}
static HRESULT AutoStringCall(IDispatch* obj, const wchar_t* name, WORD flags, const std::wstring& str, VARIANT* out = NULL) {
    VARIANT v=StrVariant(str); if (!v.bstrVal) return E_OUTOFMEMORY;
    HRESULT hr=AutoCall(obj,name,flags,&v,1,out); VariantClear(&v); return hr;
}
static std::wstring SqlLikeLiteral(const std::wstring& q, bool wildcards) {
    std::wstring s;
    for (wchar_t c : q) {
        if (c == L'\'') s += L"''";
        else if (wildcards && c == L'*') s += L"%";
        else if (wildcards && c == L'?') s += L"_";
        else if (c == L'%') s += L"[%]";
        else if (c == L'_') s += L"[_]";
        else if (c == L'[') s += L"[[]";
        else if (c >= 32) s += c;
    }
    return s;
}
static bool VariantString(const VARIANT& v, std::wstring& out) {
    if (v.vt == VT_BSTR && v.bstrVal) { out.assign(v.bstrVal, SysStringLen(v.bstrVal)); return true; }
    return false;
}
static bool AdoField(IDispatch* fields, LONG index, std::wstring& out) {
    VARIANT arg; VariantInit(&arg); arg.vt=VT_I4; arg.lVal=index;
    VARIANT field; VariantInit(&field);
    HRESULT hr=AutoCall(fields,L"Item",DISPATCH_PROPERTYGET,&arg,1,&field);
    if (FAILED(hr) || field.vt != VT_DISPATCH || !field.pdispVal) { VariantClear(&field); return false; }
    VARIANT value; VariantInit(&value);
    hr=AutoCall(field.pdispVal,L"Value",DISPATCH_PROPERTYGET,NULL,0,&value);
    bool ok=SUCCEEDED(hr) && VariantString(value,out);
    VariantClear(&value); VariantClear(&field); return ok;
}
static HRESULT QueryIndexFiles(const std::wstring& query, std::vector<IndexedFile>& out) {
    CLSID clsid; HRESULT hr=CLSIDFromProgID(L"ADODB.Connection", &clsid);
    IDispatch* connection = NULL;
    if (SUCCEEDED(hr)) hr=CoCreateInstance(clsid,NULL,CLSCTX_INPROC_SERVER,IID_IDispatch,(void**)&connection);
    if (FAILED(hr)) return hr;
    VARIANT timeout; VariantInit(&timeout); timeout.vt=VT_I4; timeout.lVal=4;
    AutoCall(connection,L"ConnectionTimeout",DISPATCH_PROPERTYPUT,&timeout,1);
    AutoCall(connection,L"CommandTimeout",DISPATCH_PROPERTYPUT,&timeout,1);
    hr=AutoStringCall(connection,L"Open",DISPATCH_METHOD,L"Provider=Search.CollatorDSO.1;Extended Properties='Application=Windows';");
    if (SUCCEEDED(hr)) {
        bool wild=query.find_first_of(L"*?")!=std::wstring::npos;
        std::wstring pattern=SqlLikeLiteral(query,wild);
        if (!wild) pattern=L"%"+pattern+L"%";
        std::wstring sql=L"SELECT TOP 200 System.ItemNameDisplay, System.ItemPathDisplay FROM SystemIndex WHERE System.Search.Store='FILE' AND System.FileName LIKE '" + pattern + L"' AND System.ItemType != '.settingcontent-ms' ORDER BY System.ItemNameDisplay ASC";
        VARIANT records; VariantInit(&records);
        hr=AutoStringCall(connection,L"Execute",DISPATCH_METHOD,sql,&records);
        if (SUCCEEDED(hr) && records.vt == VT_DISPATCH && records.pdispVal) {
            IDispatch* rs=records.pdispVal;
            VARIANT fields; VariantInit(&fields);
            hr=AutoCall(rs,L"Fields",DISPATCH_PROPERTYGET,NULL,0,&fields);
            if (SUCCEEDED(hr) && fields.vt == VT_DISPATCH && fields.pdispVal) {
                for (int n=0; n<200 && WaitForSingleObject(g_indexQuit,0)!=WAIT_OBJECT_0; ++n) {
                    VARIANT eof; VariantInit(&eof);
                    HRESULT eh=AutoCall(rs,L"EOF",DISPATCH_PROPERTYGET,NULL,0,&eof);
                    bool atEnd=FAILED(eh) || eof.vt != VT_BOOL || eof.boolVal != VARIANT_FALSE;
                    VariantClear(&eof); if (atEnd) break;
                    IndexedFile file;
                    if (AdoField(fields.pdispVal,0,file.name) && AdoField(fields.pdispVal,1,file.path) &&
                        !file.name.empty() && !file.path.empty()) out.push_back(std::move(file));
                    if (FAILED(AutoCall(rs,L"MoveNext",DISPATCH_METHOD,NULL,0))) break;
                }
            }
            VariantClear(&fields);
            AutoCall(rs,L"Close",DISPATCH_METHOD,NULL,0);
        } else if (SUCCEEDED(hr)) hr=E_NOINTERFACE;
        VariantClear(&records);
        AutoCall(connection,L"Close",DISPATCH_METHOD,NULL,0);
    }
    connection->Release();
    return hr;
}
static bool IsDrivePath(const std::wstring& q) {
    return q.size()>=3 && ((q[0]>=L'A'&&q[0]<=L'Z') || (q[0]>=L'a'&&q[0]<=L'z')) && q[1]==L':' && (q[2]==L'\\' || q[2]==L'/');
}
static void AppendFoundPath(const std::wstring& path, std::vector<IndexedFile>& out) {
    DWORD attr=GetFileAttributesW(path.c_str());
    if (attr==INVALID_FILE_ATTRIBUTES) return;
    size_t pos=path.find_last_of(L"\\/");
    std::wstring name=pos==std::wstring::npos ? path : path.substr(pos+1);
    if (name.empty()) name=path;
    std::wstring low=Lower(path.c_str());
    for (const auto& e:out) if (Lower(e.path.c_str())==low) return;
    out.push_back({name,path});
}
static void QueryExactPaths(const std::wstring& q, std::vector<IndexedFile>& out) {
    if (q.empty() || q.size()>32000) return;
    if (IsDrivePath(q)) {
        std::wstring path=q; std::replace(path.begin(),path.end(),L'/',L'\\');
        if (path.find_first_of(L"*?")==std::wstring::npos) AppendFoundPath(path,out);
        size_t sep=path.find_last_of(L'\\');
        if (sep==std::wstring::npos) return;
        std::wstring dir=path.substr(0,sep+1), prefix=path.substr(sep+1);
        std::wstring pattern=dir+prefix;
        if (prefix.find_first_of(L"*?")==std::wstring::npos) pattern+=L"*";
        WIN32_FIND_DATAW fd={}; HANDLE find=FindFirstFileW(pattern.c_str(),&fd);
        if (find==INVALID_HANDLE_VALUE) return;
        do {
            if (out.size()>=200 || WaitForSingleObject(g_indexQuit,0)==WAIT_OBJECT_0) break;
            if (wcscmp(fd.cFileName,L".")==0 || wcscmp(fd.cFileName,L"..")==0) continue;
            std::wstring candidate=dir+fd.cFileName, low=Lower(candidate.c_str());
            bool dup=false; for (const auto& e:out) if (Lower(e.path.c_str())==low) { dup=true; break; }
            if (!dup) out.push_back({fd.cFileName,candidate});
        } while (FindNextFileW(find,&fd));
        FindClose(find); return;
    }
    if (q.find(L'.')==std::wstring::npos || q.find_first_of(L"\\/:*?\"<>|")!=std::wstring::npos || q==L"." || q==L"..") return;
    wchar_t dirs[2][MAX_PATH]={};
    UINT len[2]={GetSystemDirectoryW(dirs[0],MAX_PATH),GetWindowsDirectoryW(dirs[1],MAX_PATH)};
    for (int i=0;i<2;++i) if (len[i] && len[i]<MAX_PATH) AppendFoundPath(std::wstring(dirs[i])+L"\\"+q,out);
}

static DWORD WINAPI IndexWorker(LPVOID) {
    HRESULT init=CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);
    HANDLE events[2]={g_indexQuit,g_indexWake};
    while (WaitForMultipleObjects(2,events,FALSE,INFINITE)==WAIT_OBJECT_0+1) {
        std::wstring query; unsigned long long generation;
        EnterCriticalSection(&g_cs); query=g_indexRequest; generation=g_indexGeneration; LeaveCriticalSection(&g_cs);
        std::vector<IndexedFile> files;
        if (!query.empty()) QueryExactPaths(query,files);
        if (!files.empty() && !IsDrivePath(query)) {
            bool partial=false;
            EnterCriticalSection(&g_cs);
            if (generation==g_indexGeneration) {
                g_indexStaged=files; g_indexStagedGeneration=generation; g_indexStagedReady=true; partial=true;
            }
            LeaveCriticalSection(&g_cs);
            if (partial) PostMessageW(g_scanNotifyWindow,kIndexReadyMessage,0,0);
        }
        HRESULT hr=S_OK;
        if (!query.empty() && !IsDrivePath(query)) hr=SUCCEEDED(init) ? QueryIndexFiles(query,files) : init;
        if (FAILED(hr)) Wh_Log(L"[search-pane] Windows Search query failed: 0x%08lx",(unsigned long)hr);
        bool publish=false;
        EnterCriticalSection(&g_cs);
        if (generation==g_indexGeneration) { g_indexStaged.swap(files); g_indexStagedGeneration=generation; g_indexStagedReady=true; publish=true; }
        LeaveCriticalSection(&g_cs);
        if (publish) PostMessageW(g_scanNotifyWindow,kIndexReadyMessage,0,0);
    }
    if (SUCCEEDED(init)) CoUninitialize();
    return 0;
}
static void QueueIndexQuery(const std::wstring& q) {
    if (q==p_requestedQuery) return;
    p_requestedQuery=q; p_indexFiles.clear(); p_indexQuery.clear();
    EnterCriticalSection(&g_cs); g_indexRequest=q; ++g_indexGeneration; LeaveCriticalSection(&g_cs);
    if (p_wnd) KillTimer(p_wnd,kIndexTimer);
    if (!q.empty() && g_indexWake && p_wnd) SetTimer(p_wnd,kIndexTimer,200,NULL);
}
static void AcceptIndexResults() {
    EnterCriticalSection(&g_cs);
    if (g_indexStagedReady && g_indexStagedGeneration == g_indexGeneration && g_indexRequest == p_requestedQuery) {
        p_indexFiles.swap(g_indexStaged); p_indexQuery=g_indexRequest;
        g_indexStaged.clear(); g_indexStagedReady=false;
    }
    LeaveCriticalSection(&g_cs);
}

static int S(int v) { return MulDiv(v, (int)p_dpi, 96); }
static int RowHeight(int index) { return S(p_rows[index].action ? ACTION_H : ROW_H); }
static int RowTop(int index) {
    int y = 0;
    for (int i = 0; i < index; ++i) {
        if (p_rows[i].action && i > 0 && !p_rows[i-1].action) y += S(20);
        y += RowHeight(i);
    }
    if (p_rows[index].action && index > 0 && !p_rows[index-1].action) y += S(20);
    return y;
}
static int ScrollViewport() { return std::max(0, p_h-S(LIST_Y)); }
static int ScrollContentHeight() {
    return p_rows.empty() ? 0 : RowTop((int)p_rows.size()-1)+RowHeight((int)p_rows.size()-1);
}
static int ScrollMax() { return std::max(0, ScrollContentHeight()-ScrollViewport()); }
struct ScrollGeometry { int track, thumb, offset, travel, button; };
static ScrollGeometry GetScrollGeometry() {
    ScrollGeometry g = {}; g.track=ScrollViewport();
    int content=ScrollContentHeight();
    if (g.track <= 0 || content <= g.track) return g;
    bool expanded=p_scrollHover || p_scrollDrag || p_scrollArrowDir!=0;
    if (expanded && g.track>=2*S(16)+S(30)) g.button=S(16);
    int available=std::max(0,g.track-2*g.button);
    g.thumb=std::min(available,std::max(S(30),(int)((long long)available*g.track/content)));
    g.travel=available-g.thumb;
    int max=ScrollMax();
    g.offset=g.button+(max ? (int)((long long)p_scroll*g.travel/max) : 0);
    return g;
}
static void InvalidatePane() {
    p_bufferDirty = true;
    if (p_wnd && !c_refreshPosted) {
        c_refreshPosted = true;
        if (!PostMessageW(p_wnd, kRefreshMessage, 0, 0)) c_refreshPosted = false;
    }
}
static void ClearRows() {
    CloseContextMenu();
    ++p_rowsRevision;
    ResetPress();
    for (auto& r : p_rows) if (r.icon) DestroyIcon(r.icon);
    p_rows.clear();
    p_sel = p_hover = -1;
    p_bufferDirty = true;
}
static void FreeResources() {
    HFONT* fs[] = {&p_fTitle, &p_fLabel, &p_fEdit, &p_fRow};
    for (HFONT* f : fs) if (*f) { DeleteObject(*f); *f = NULL; }
    HBRUSH* bs[] = {&p_bRest, &p_bWhite};
    for (HBRUSH* b : bs) if (*b) { DeleteObject(*b); *b = NULL; }
    p_resDpi = 0;
}
static void FreeBuffer() {
    if (p_mem) {
        if (p_oldBmp) SelectObject(p_mem, p_oldBmp);
        DeleteDC(p_mem);
        p_mem = NULL;
    }
    if (p_bmp) { DeleteObject(p_bmp); p_bmp = NULL; }
    p_oldBmp = NULL;
    p_bw = p_bh = 0;
    p_bufferDirty = true;
    p_hasFrame = false;
}
static void EnsureBuffer(int w, int h) {
    if (p_mem && p_bw == w && p_bh == h) return;
    FreeBuffer();
    HDC sdc = GetDC(p_wnd);
    if (!sdc) return;
    p_mem = CreateCompatibleDC(sdc);
    p_bmp = CreateCompatibleBitmap(sdc, w, h);
    ReleaseDC(p_wnd, sdc);
    if (!p_mem || !p_bmp) { FreeBuffer(); return; }
    p_oldBmp = (HBITMAP)SelectObject(p_mem, p_bmp);
    p_bw = w;
    p_bh = h;
    p_bufferDirty = true;
}
static HFONT MakeFont(double px, const wchar_t* face) {
    return CreateFontW(-(int)(px * p_dpi / 96.0 + 0.5), 0, 0, 0, FW_NORMAL, 0, 0, 0,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       ANTIALIASED_QUALITY, DEFAULT_PITCH, face);
}
static void BuildResources() {
    if (p_edit) SendMessageW(p_edit, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), FALSE);
    FreeResources();
    p_fTitle = MakeFont(26.67, L"Segoe UI Semilight");
    p_fLabel = MakeFont(14, L"Segoe UI");
    p_fEdit = CreateFontW(-(int)(14.0*p_dpi/96.0+0.5),0,0,0,FW_NORMAL,0,0,0,
                          DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
                          CLEARTYPE_NATURAL_QUALITY,DEFAULT_PITCH,L"Segoe UI");
    p_fRow = MakeFont(14, L"Segoe UI");
    p_rest = Mix(g_color, RGB(255, 255, 255), 80);
    p_bRest = CreateSolidBrush(p_rest);
    p_bWhite = CreateSolidBrush(RGB(255, 255, 255));
    p_resDpi = p_dpi;
    p_resColor = g_color;
    if (p_edit) SendMessageW(p_edit, WM_SETFONT, (WPARAM)p_fEdit, TRUE);
    p_bufferDirty = true;
}
static void LayoutEdit() {
    if (!p_edit) return;
    HDC dc = GetDC(p_wnd);
    if (!dc) return;
    HGDIOBJ old = SelectObject(dc, p_fEdit);
    TEXTMETRICW tm = {};
    GetTextMetricsW(dc, &tm);
    SelectObject(dc, old);
    ReleaseDC(p_wnd, dc);
    int th = tm.tmHeight;
    p_editX = S(EDIT_X) + S(6);
    int w = S(EDIT_W) - S(12);
    p_editY = S(EDIT_Y) + (S(EDIT_H) - th) / 2;
    SetWindowPos(p_edit, NULL, p_editX, p_editY, w, th, SWP_NOZORDER | SWP_NOACTIVATE);
    p_editDx = 0;
}
static void PlaceEdit(int dx) {
    if (!p_edit || dx == p_editDx) return;
    if (SetWindowPos(p_edit, NULL, p_editX + dx, p_editY, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE)) p_editDx = dx;
}

static void MovePaneX(int x) {
    if (x == p_currentX) return;
    if (SetWindowPos(p_wnd, NULL, x, p_y, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE)) {
        p_currentX = x;
    }
}

static double ContentPx() {
    double base = g_useThemeContent && g_contentPx >= 0 ? (double)g_contentPx : 100.0;
    return base * p_dpi / 96.0;
}
static double ContentTitlePx() {
    return g_useThemeContent ? ContentPx() * (double)g_titleSlidePct / 100.0 : 40.0 * p_dpi / 96.0;
}
static double ContentGroupDelay() {
    return g_useThemeContent ? ElemDelay((int)g_contentGroupStagger) : 0.0;
}
static AnimVals CurrentValsAt(double age) {
    AnimVals v;
    v.bg = g_color;
    v.txt = RGB(255, 255, 255);
    if (p_state != SHOWING) return v;
    if (g_flashOn) {
        v.bg = MixF(g_flash, g_color, BezierY(g_bzFade, (age - (double)g_flashDelay) / FadeDur()));
        v.txt = MixF(v.bg, RGB(255, 255, 255), BezierY(g_bzFade, age / FadeDur()));
    }
    double px = ContentPx();
    if (px > 0) {
        double dur = SlideDur();
        double remaining = (p_xFrom - p_xTo) * (1.0 - BezierY(g_bzPanelShow, age / PanelShowDur()));
        int roundedPanel = (int)(remaining + 0.5);
        for (int i = 0; i < 3; i++) {
            double distance = i == 0 ? ContentTitlePx() : px;
            double delay = i == 0 ? 0.0 : ContentGroupDelay();
            double remainingContent = distance * (1.0 - BezierY(g_bzSlide, (age - delay) / dur));
            v.dx[i] = (int)(remaining + remainingContent + 0.5) - roundedPanel;
        }
    }
    return v;
}
static AnimVals CurrentVals() {
    return CurrentValsAt(NowMs() - p_animStart);
}

template<typename T> static void ComRelease(T*& p) { if (p) { p->Release(); p = NULL; } }
static ID3D11Device* c_d3d = NULL;
static IDXGIDevice* c_dxgi = NULL;
static IDCompositionDevice* c_device = NULL;
static IDCompositionTarget* c_target = NULL;
static IDCompositionVisual *c_root = NULL, *c_bg = NULL, *c_fade = NULL;
static IDCompositionVisual *c_title = NULL, *c_label = NULL, *c_box = NULL, *c_rows = NULL;
static IDCompositionVisual *c_settingsGroup=NULL, *c_settingsTitle=NULL, *c_settingsBody=NULL, *c_settingsPressed=NULL;
static IDCompositionVisual *c_devicesTitle=NULL, *c_devicesBody=NULL, *c_devicesPressed=NULL;
static IDCompositionSurface *s_devicesTitle=NULL, *s_devicesBody=NULL, *s_devicesPressed=NULL;
static IDCompositionEffectGroup *e_devicesTitle=NULL, *e_devicesBody=NULL;
static IDCompositionScaleTransform* t_devicesPressed=NULL;
static IDCompositionSurface *s_settingsTitle=NULL, *s_settingsBody=NULL, *s_settingsPressed=NULL;
static IDCompositionEffectGroup *e_searchRows=NULL, *e_searchPressed=NULL, *e_searchScroll=NULL;
static IDCompositionEffectGroup *e_settingsGroup=NULL, *e_settingsTitle=NULL, *e_settingsBody=NULL;
static IDCompositionScaleTransform *t_settingsPressed=NULL;
static int settingsHover=-1,settingsPressed=-1,settingsPending=-1;
static double settingsPressStart=0;
static bool settingsMouseDown=false;
static int tileHover=-1, tileDown=-1;
static HANDLE brightWake=NULL, brightQuit=NULL, brightThread=NULL;
static unsigned brightSeq=0, brightSetSeq=0, brightReadSeq=0;
static HMONITOR brightSetTarget=NULL, brightReadTarget=NULL;
static bool brightSetPending=false, brightReadPending=false;
static int brightWorkValue=0;
static bool brightnessAvailable=false, brightnessMode=false, brightnessPointerEntered=false;
static int brightnessLevel=-1;
static const UINT kBrightResult=WM_APP+43;


static bool BrightStart();
static void BrightStop();
static void QueueBrightness(bool set,int value);

static HANDLE notifyWake=NULL,notifyQuit=NULL,notifyThread=NULL;
static int notifyCommand=-1,notifyCommandSeconds=0;
static LONG notificationTestSeconds=0;
static bool notificationsAvailable=false,notificationsActive=false;
static const UINT kNotifyResult=WM_APP+44;
static_assert(kDevicesOpenMessage != kBrightResult && kDevicesOpenMessage != kNotifyResult &&
              kDevicesOpenMessage != kNativeDismissMessage, "Devices message ID collision");
static bool NotificationStart();
static void NotificationStop();
static void NotificationRequest(int hours);
enum SettingsMenuKind { SM_NONE, SM_POWER, SM_KEYBOARD, SM_NOTIFICATIONS };
struct KeyboardChoice { HKL hkl; std::wstring code,language,layout; };
static std::vector<KeyboardChoice> keyboardChoices;
static HKL keyboardCurrent=NULL;
static HWND keyboardTarget=NULL, keyboardRoot=NULL;
static DWORD keyboardTargetTid=0,keyboardTargetPid=0;
static SettingsMenuKind settingsMenu=SM_NONE;
static int settingsMenuHover=-1,settingsMenuDown=-1,settingsMenuScroll=0;
static int settingsMenuX=0,settingsMenuY=0,settingsMenuW=0,settingsMenuH=0,settingsMenuShown=0;
static std::vector<int> powerActions;
static IDCompositionVisual* c_settingsMenu=NULL;
static IDCompositionSurface* s_settingsMenu=NULL;
static IDCompositionEffectGroup* e_settingsMenu=NULL;
static IDWriteTextFormat* f_settingsCode=NULL;
static void CloseSettingsMenu();
static HRESULT PaintSettingsMenu();
static bool RefreshKeyboard();
static void CaptureKeyboardTarget();
static LRESULT HandleSettingsMenu(HWND,UINT,WPARAM,LPARAM,bool*);

static bool volumeAvailable=false, volumeMuted=false, volumeOpen=false, volumeClosing=false;
static bool volumeDragging=false, volumeMuteHover=false, volumeMuteDown=false;
static int volumeLevel=-1;
static IAudioEndpointVolume* volumeEndpoint=NULL;
static IDCompositionVisual *c_volume=NULL,*c_volumeTip=NULL;
static IDCompositionSurface *s_volume=NULL,*s_volumeTip=NULL;
static IDCompositionEffectGroup* e_volume=NULL;
static bool PollVolume();
static HRESULT PaintVolume();
static HRESULT PaintVolumeTip();
static void PositionVolumeTip();
static void CloseVolumeImmediate();
static bool p_switchWaiting=false;
static HRESULT PaintSettingsBody(bool pressed);
static HRESULT PaintDevicesTitle();
static HRESULT PaintDevicesBody();
static LRESULT DevicesInput(HWND,UINT,WPARAM,LPARAM,bool*);
static HRESULT PaintSettingsTitle();
static HRESULT StartSettingsContent();
static HRESULT StartDevicesContent();
static void ResetSettingsPress();
static LRESULT SettingsInput(HWND,UINT,WPARAM,LPARAM,bool*);
static IDCompositionEffectGroup *e_fade = NULL, *e_title = NULL, *e_label = NULL, *e_box = NULL;
static IDCompositionSurface *s_bg = NULL, *s_fade = NULL, *s_title = NULL;
static IDCompositionSurface *s_label = NULL, *s_box = NULL, *s_rows = NULL;
static IDCompositionVisual* c_scroll = NULL;
static IDCompositionSurface* s_scroll = NULL;
static IDCompositionVisual* c_pressed = NULL;
static IDCompositionSurface* s_pressed = NULL;
static IDCompositionScaleTransform* t_pressed = NULL;
static IDCompositionRectangleClip* clip_pressed = NULL;
static IDCompositionVisual* c_context = NULL;
static IDCompositionSurface* s_context = NULL;
static IDCompositionEffectGroup* e_context = NULL;
static HRESULT PaintContextMenu();
static int ContextAt(int x,int y);
static IDCompositionVisual* c_edge = NULL;
static IDCompositionSurface* s_edge = NULL;
static IDCompositionVisual* c_scope = NULL;
static bool c_scopeAttached = false;
static IDCompositionSurface* s_scope = NULL;
static IDCompositionEffectGroup* e_scope = NULL;
static ID2D1Factory1* c_factory = NULL;
static ID2D1Device* c_d2d = NULL;
static ID2D1DeviceContext* c_ctx = NULL;
static IDWriteFactory* c_write = NULL;
static IDWriteTextFormat *f_title = NULL, *f_label = NULL, *f_row = NULL, *f_settingRow = NULL, *f_icon = NULL, *f_scrollArrow = NULL;
static IWICImagingFactory* c_wic = NULL;
static IDWriteTextFormat *f_settingsSymbol=NULL, *f_volumeSymbol=NULL, *f_settingsTileLabel=NULL;
static IDWriteTextFormat* f_devicesBack=NULL;
static ID2D1Bitmap *b_settingsNetwork=NULL, *b_settingsBrightness=NULL, *b_settingsNotifications=NULL, *b_brightActive=NULL, *b_brightDark=NULL;
static ID2D1Bitmap* b_devices[3]={};
static ID2D1Bitmap* b_projection[4]={};
static void LoadSettingsIcons();
static COLORREF VolumeTrackColor(COLORREF panel);
static const UINT_PTR kMotionTimer = 9190;
static const UINT_PTR kScopeFadeTimer=9210, kContextFadeTimer=9211, kSettingsFadeTimer=9212;
static const UINT_PTR kMenuActionTimer=9213, kKeyboardVerifyTimer=9214, kKeyboardFinalTimer=9215, kKeyboardDispatchTimer=9216;
static bool scopeFading=false,contextFading=false,settingsFading=false;
static int menuPendingAction=-1; // 0..2 power, 4 keyboard
static HKL pendingLayout=NULL;
static HWND pendingKeyboardRoot=NULL,pendingKeyboardTarget=NULL;
static DWORD pendingKeyboardTid=0,pendingKeyboardPid=0;
static bool keyboardSwitchInProgress=false;
static void CancelKeyboardSwitch() {
    if(p_wnd){KillTimer(p_wnd,kKeyboardDispatchTimer);KillTimer(p_wnd,kKeyboardVerifyTimer);KillTimer(p_wnd,kKeyboardFinalTimer);}
    keyboardSwitchInProgress=false;
}
static void FinishScopeFade();
static void FinishContextFade();
static void FinishSettingsFade();
static int c_w = 0, c_h = 0;

static D2D1_COLOR_F Col(COLORREF c, float a = 1.0f) {
    return D2D1::ColorF(GetRValue(c) / 255.0f, GetGValue(c) / 255.0f, GetBValue(c) / 255.0f, a);
}
static void GfxRelease() {
    CloseVolumeImmediate(); CloseSettingsMenu();
    if(p_wnd) {KillTimer(p_wnd,kScopeFadeTimer);KillTimer(p_wnd,kContextFadeTimer);KillTimer(p_wnd,kSettingsFadeTimer);KillTimer(p_wnd,kDevicePressTimer);}
    if(p_wnd) KillTimer(p_wnd,kDeviceSwitchPhaseTimer);
    p_deviceSwitchPending=false;
    devPressed=devPending=-1;devPressHeld=devReturning=false;
    scopeFading=contextFading=settingsFading=false;
    ComRelease(s_settingsMenu); ComRelease(c_settingsMenu); ComRelease(e_settingsMenu); ComRelease(f_settingsCode);
    ComRelease(s_volume); ComRelease(s_volumeTip); ComRelease(c_volume); ComRelease(c_volumeTip); ComRelease(e_volume);
    ComRelease(s_settingsTitle); ComRelease(s_settingsBody); ComRelease(s_settingsPressed);
    ComRelease(s_devicesTitle); ComRelease(s_devicesBody); ComRelease(s_devicesPressed);
    ComRelease(c_devicesTitle); ComRelease(c_devicesBody); ComRelease(c_devicesPressed);
    ComRelease(e_devicesTitle); ComRelease(e_devicesBody); ComRelease(t_devicesPressed);
    ComRelease(c_settingsTitle); ComRelease(c_settingsBody); ComRelease(c_settingsPressed);
    ComRelease(c_settingsGroup);
    ComRelease(e_searchRows); ComRelease(e_searchPressed); ComRelease(e_searchScroll);
    ComRelease(e_settingsGroup); ComRelease(e_settingsTitle); ComRelease(e_settingsBody);
    ComRelease(t_settingsPressed);
    ComRelease(s_edge); ComRelease(c_edge);
    ComRelease(s_context); ComRelease(c_context); ComRelease(e_context);
    ComRelease(s_scroll); ComRelease(c_scroll);
    ComRelease(s_pressed); ComRelease(c_pressed); ComRelease(t_pressed); ComRelease(clip_pressed);
    ComRelease(s_scope); ComRelease(c_scope); ComRelease(e_scope); c_scopeAttached=false;
    ComRelease(s_bg); ComRelease(s_fade); ComRelease(s_title); ComRelease(s_label); ComRelease(s_box); ComRelease(s_rows);
    ComRelease(c_bg); ComRelease(c_fade); ComRelease(c_title); ComRelease(c_label); ComRelease(c_box); ComRelease(c_rows);
    ComRelease(e_fade); ComRelease(e_title); ComRelease(e_label); ComRelease(e_box);
    ComRelease(c_root); ComRelease(c_target);
    ComRelease(b_settingsNetwork); ComRelease(b_settingsBrightness); ComRelease(b_settingsNotifications); ComRelease(b_brightActive); ComRelease(b_brightDark);
    for(auto& b:b_devices) ComRelease(b); for(auto& b:b_projection) ComRelease(b);
    ComRelease(f_settingsSymbol); ComRelease(f_volumeSymbol); ComRelease(f_settingsTileLabel); ComRelease(f_devicesBack);
    ComRelease(f_title); ComRelease(f_label); ComRelease(f_row); ComRelease(f_settingRow); ComRelease(f_icon); ComRelease(f_scrollArrow); ComRelease(c_write); ComRelease(c_wic);
    ComRelease(c_ctx); ComRelease(c_d2d); ComRelease(c_factory);
    ComRelease(c_device); ComRelease(c_dxgi); ComRelease(c_d3d);
    c_w = c_h = 0;
    c_refreshPosted = false;
}
static HRESULT NewVisualSurface(IDCompositionVisual** v, IDCompositionSurface** s, int w, int h) {
    HRESULT hr = c_device->CreateVisual(v);
    if (SUCCEEDED(hr)) hr = c_device->CreateSurface((UINT)std::max(1,w), (UINT)std::max(1,h),
                      DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, s);
    if (SUCCEEDED(hr)) hr = (*v)->SetContent(*s);
    if (SUCCEEDED(hr)) hr = (*v)->SetBitmapInterpolationMode(DCOMPOSITION_BITMAP_INTERPOLATION_MODE_LINEAR);
    if (SUCCEEDED(hr)) hr = c_root->AddVisual(*v, FALSE, NULL);
    return hr;
}
struct SurfaceDraw {
    IDCompositionSurface* surface = NULL;
    IDXGISurface* dxgi = NULL;
    ID2D1Bitmap1* bitmap = NULL;
    ID2D1SolidColorBrush* brush = NULL;
    bool begun = false, drawing = false;
    HRESULT Start(IDCompositionSurface* s, int w, int h, COLORREF bg, bool transparent) {
        surface = s;
        POINT off = {};
        HRESULT hr = s->BeginDraw(NULL, __uuidof(IDXGISurface), (void**)&dxgi, &off);
        if (FAILED(hr)) return hr;
        begun = true;
        D2D1_BITMAP_PROPERTIES1 props = {};
        props.pixelFormat = D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED);
        props.bitmapOptions = (D2D1_BITMAP_OPTIONS)(D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW);
        props.dpiX = props.dpiY = 96.0f;
        hr = c_ctx->CreateBitmapFromDxgiSurface(dxgi, &props, &bitmap);
        if (FAILED(hr)) return hr;
        c_ctx->SetTarget(bitmap);
        c_ctx->SetTransform(D2D1::Matrix3x2F::Translation((float)off.x, (float)off.y));
        c_ctx->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        c_ctx->BeginDraw(); drawing = true;
        hr = c_ctx->CreateSolidColorBrush(Col(bg, transparent ? 0.0f : 1.0f), &brush);
        if (FAILED(hr)) return hr;
        c_ctx->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_COPY);
        c_ctx->FillRectangle(D2D1::RectF(0, 0, (float)w, (float)h), brush);
        c_ctx->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
        return S_OK;
    }
    HRESULT Finish(HRESULT hr) {
        if (drawing) {
            HRESULT end = c_ctx->EndDraw();
            if (SUCCEEDED(hr)) hr = end;
            c_ctx->SetTarget(NULL);
            drawing = false;
        }
        ComRelease(brush); ComRelease(bitmap); ComRelease(dxgi);
        if (begun) {
            HRESULT end = surface->EndDraw();
            if (SUCCEEDED(hr)) hr = end;
            begun = false;
        }
        return hr;
    }
};
static HRESULT PaintSolid(IDCompositionSurface* surface, int w, int h, COLORREF color) {
    SurfaceDraw d;
    HRESULT hr = d.Start(surface, w, h, color, false);
    return d.Finish(hr);
}
static HRESULT PaintText(IDCompositionSurface* surface, int w, int h,
                         const wchar_t* text, IDWriteTextFormat* format) {
    SurfaceDraw d;
    HRESULT hr = d.Start(surface, w, h, 0, true);
    if (SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->DrawText(text, (UINT32)wcslen(text), format,
                         D2D1::RectF(0, 0, (float)w, (float)h), d.brush,
                         D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    return d.Finish(hr);
}
static HRESULT PaintScopeLabel() {
    int w = std::max(1, c_w-S(TITLE_X)), h = S(LABEL_H);
    SurfaceDraw d; HRESULT hr = d.Start(s_label, w, h, 0, true);
    if (SUCCEEDED(hr)) {
        const wchar_t* text = kScopeNames[p_scope];
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->DrawText(text, (UINT32)wcslen(text), f_label,
            D2D1::RectF(0,0,(float)w,(float)h), d.brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        IDWriteTextLayout* layout = NULL;
        float textWidth = (float)S(80);
        if (SUCCEEDED(c_write->CreateTextLayout(text, (UINT32)wcslen(text), f_label,
                                               (float)w, (float)h, &layout))) {
            DWRITE_TEXT_METRICS metrics = {};
            if (SUCCEEDED(layout->GetMetrics(&metrics))) textWidth = metrics.widthIncludingTrailingWhitespace;
            layout->Release();
        }
        float x = textWidth + S(10), y = (float)S(8);
        c_ctx->DrawLine(D2D1::Point2F(x,y), D2D1::Point2F(x+S(4),y+S(4)), d.brush, (float)std::max(1,S(1)));
        c_ctx->DrawLine(D2D1::Point2F(x+S(4),y+S(4)), D2D1::Point2F(x+S(8),y), d.brush, (float)std::max(1,S(1)));
    }
    return d.Finish(hr);
}
static HRESULT PaintScopeMenu() {
    SurfaceDraw d;
    HRESULT hr = d.Start(s_scope, S(SCOPE_W), S(SCOPE_H), RGB(42,42,42), false);
    if (SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->FillRectangle(D2D1::RectF((float)S(2),(float)S(2),(float)S(SCOPE_W-2),(float)S(SCOPE_H-2)),d.brush);
        for (int i=0; i<5; ++i) {
            float top = (float)S(SCOPE_TOP+i*SCOPE_ITEM_H);
            bool sel = i == p_scope;
            if (sel || i == p_scopeHover) {
                COLORREF color = sel ? (g_resultColorOn ? g_resultColor : Mix(g_color,RGB(255,255,255),14)) : RGB(220,220,220);
                d.brush->SetColor(Col(color));
                c_ctx->FillRectangle(D2D1::RectF((float)S(2),top,(float)S(SCOPE_W-2),top+S(SCOPE_ITEM_H)),d.brush);
            }
            d.brush->SetColor(Col(sel ? RGB(255,255,255) : RGB(0,0,0)));
            const wchar_t* text = kScopeNames[i];
            c_ctx->DrawText(text,(UINT32)wcslen(text),f_row,
                D2D1::RectF((float)S(22),top,(float)S(SCOPE_W-22),top+S(SCOPE_ITEM_H)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
    }
    return d.Finish(hr);
}
static HRESULT PaintBox() {
    int w = S(BOX_W), h = S(BOX_H);
    SurfaceDraw d;
    HRESULT hr = d.Start(s_box, w, h, RGB(255,255,255), false);
    if (SUCCEEDED(hr)) {
        bool focused = GetFocus() == p_edit || p_state == SHOWING || p_state == HIDING;
        d.brush->SetColor(Col(focused ? RGB(255,255,255) : p_rest));
        c_ctx->FillRectangle(D2D1::RectF((float)S(2), (float)S(2), (float)S(BTN_X-BOX_X), (float)S(30)), d.brush);
        d.brush->SetColor(Col(g_color));
        c_ctx->FillRectangle(D2D1::RectF((float)S(BTN_X-BOX_X), (float)S(2), (float)S(BOX_W-2), (float)S(30)), d.brush);
        d.brush->SetColor(Col(RGB(255,255,255)));
        float cx = (float)S(BOX_W-16), cy = (float)S(16), radius = (float)S(6);
        c_ctx->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx-S(2), cy-S(2)), radius, radius), d.brush, (float)std::max(2,S(2)));
        c_ctx->DrawLine(D2D1::Point2F(cx+S(2), cy+S(2)), D2D1::Point2F(cx+S(8), cy+S(8)), d.brush, (float)std::max(2,S(2)));
        if (p_state == SHOWING || p_state == HIDING || p_scopeOpen || p_contextOpen || scopeFading || contextFading || p_editRestorePending) {
            wchar_t text[512]; GetWindowTextW(p_edit, text, 512);
            if (text[0]) {
                d.brush->SetColor(Col(RGB(0,0,0)));
                c_ctx->DrawText(text, (UINT32)wcslen(text), f_label,
                    D2D1::RectF((float)S(8), (float)S(6), (float)S(EDIT_W-4), (float)S(27)),
                    d.brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }
    return d.Finish(hr);
}
static HRESULT PaintRowsPart(bool pressed) {
    int h = pressed ? S(ROW_H) : std::max(1, c_h - S(LIST_Y));
    SurfaceDraw d;
    HRESULT hr = d.Start(pressed ? s_pressed : s_rows, c_w, h, 0, true);
    if (SUCCEEDED(hr)) {
        for (int i = 0; i < (int)p_rows.size(); ++i) {
            Row& row = p_rows[i];
            float originalTop = (float)(RowTop(i)-p_scroll);
            if (!pressed && row.action && i > 0 && !p_rows[i - 1].action) {
                float y = originalTop - S(10);
                d.brush->SetColor(Col(Mix(g_color, RGB(255,255,255), 24)));
                c_ctx->FillRectangle(D2D1::RectF((float)S(TITLE_X), y,
                                                  (float)(c_w-S(TITLE_X)), y + S(1)), d.brush);
            }
            if ((pressed && i != p_pressed) || (!pressed && i == p_pressed)) continue;
            float top = pressed ? 0.0f : originalTop, bottom = top + (float)RowHeight(i);
            if (!pressed && (bottom <= 0 || top >= h)) continue;
            if (i == p_sel || i == p_hover || i == p_pressed) {
                COLORREF selected = g_resultColorOn ? g_resultColor : Mix(g_color, RGB(255,255,255), 14);
                d.brush->SetColor(Col(selected));
                c_ctx->FillRectangle(D2D1::RectF(0, top, (float)c_w, bottom), d.brush);
            }
            if (!row.action) {
                float tileX = (float)S(TITLE_X), tileY = top + S(10);
                COLORREF tile = row.setting ? Mix(g_color, RGB(255,255,255), 20) : RGB(0,130,153);
                d.brush->SetColor(Col(tile));
                c_ctx->FillRectangle(D2D1::RectF(tileX, tileY, tileX+S(40), tileY+S(40)), d.brush);
                if (row.modernSetting && f_icon) {
                    d.brush->SetColor(Col(RGB(255,255,255)));
                    const wchar_t gear[] = L"\xE713";
                    c_ctx->DrawText(gear, 1, f_icon,
                        D2D1::RectF(tileX, tileY, tileX+S(40), tileY+S(40)),
                        d.brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
                } else if (row.icon && c_wic) {
                    IWICBitmap* wicBitmap = NULL;
                    IWICFormatConverter* converter = NULL;
                    ID2D1Bitmap* iconBitmap = NULL;
                    HRESULT iconHr = c_wic->CreateBitmapFromHICON(row.icon, &wicBitmap);
                    if (SUCCEEDED(iconHr)) iconHr = c_wic->CreateFormatConverter(&converter);
                    if (SUCCEEDED(iconHr)) iconHr = converter->Initialize(wicBitmap, GUID_WICPixelFormat32bppPBGRA,
                        WICBitmapDitherTypeNone, NULL, 0.0, WICBitmapPaletteTypeCustom);
                    if (SUCCEEDED(iconHr)) iconHr = c_ctx->CreateBitmapFromWicBitmap(converter, NULL, &iconBitmap);
                    if (SUCCEEDED(iconHr)) {
                        c_ctx->DrawBitmap(iconBitmap, D2D1::RectF(tileX+S(4), tileY+S(4),
                                                                   tileX+S(36), tileY+S(36)));
                    }
                    ComRelease(iconBitmap); ComRelease(converter); ComRelease(wicBitmap);
                }
                d.brush->SetColor(Col(RGB(255,255,255)));
                c_ctx->DrawText(row.text.c_str(), (UINT32)row.text.size(), row.setting ? f_settingRow : f_row,
                    D2D1::RectF((float)S(90), top+S(3), (float)(c_w-S(TITLE_X)), top+S(row.setting ? 57 : 40)),
                    d.brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else {
                d.brush->SetColor(Col(Mix(g_color, RGB(255,255,255), 60)));
                c_ctx->DrawText(row.text.c_str(), (UINT32)row.text.size(), f_row,
                    D2D1::RectF((float)S(TITLE_X), top, (float)(c_w-S(TITLE_X)), bottom),
                    d.brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }
    return d.Finish(hr);//uhhhhh i tired of this shit
}
static HRESULT PaintScrollbar() {
    if (!s_scroll) return S_FALSE;
    int w=S(16), h=std::max(1,ScrollViewport());
    SurfaceDraw d; HRESULT hr=d.Start(s_scroll,w,h,0,true);
    if (SUCCEEDED(hr)) {
        ScrollGeometry g=GetScrollGeometry();
        if (g.thumb > 0) {
            if (p_scrollHover || p_scrollDrag || p_scrollArrowDir) {
                COLORREF trackColor=Mix(g_color,RGB(255,255,255),29);
                d.brush->SetColor(Col(trackColor));
                c_ctx->FillRectangle(D2D1::RectF(0,0,(float)w,(float)g.track),d.brush);
                d.brush->SetColor(Col(p_scrollDrag ? RGB(240,240,240) : RGB(218,218,218)));
                c_ctx->FillRectangle(D2D1::RectF(0,(float)g.offset,(float)w,(float)(g.offset+g.thumb)),d.brush);
                if (g.button>0) {
                    for (int dir=-1;dir<=1;dir+=2) {
                        int top=dir<0 ? 0 : g.track-g.button;
                        bool enabled=dir<0 ? p_scroll>0 : p_scroll<ScrollMax();
                        if (dir==p_scrollArrowDir && p_scrollArrowInside) {
                            d.brush->SetColor(Col(Mix(trackColor,RGB(0,0,0),18)));
                            c_ctx->FillRectangle(D2D1::RectF(0,(float)top,(float)w,(float)(top+g.button)),d.brush);
                        }
                        d.brush->SetColor(Col(Mix(trackColor,RGB(0,0,0),enabled ? 65 : 30)));
                        if (f_scrollArrow) {
                            const wchar_t* glyph=dir<0 ? L"\xE0E4" : L"\xE0E5";
                            c_ctx->DrawText(glyph,1,f_scrollArrow,D2D1::RectF(0,(float)top,(float)w,(float)(top+g.button)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                        } else {
                            float cx=(float)w/2.0f, cy=(float)top+(float)g.button/2.0f;
                            float a=(float)std::max(2,S(3)), b=(float)std::max(1,S(2));
                            c_ctx->DrawLine(D2D1::Point2F(cx-a,cy-dir*b),D2D1::Point2F(cx,cy+dir*b),d.brush,1.5f);
                            c_ctx->DrawLine(D2D1::Point2F(cx,cy+dir*b),D2D1::Point2F(cx+a,cy-dir*b),d.brush,1.5f);
                        }
                    }
                }
            } else {
                d.brush->SetColor(Col(Mix(g_color,RGB(220,220,220),55)));
                c_ctx->FillRectangle(D2D1::RectF((float)(w-std::max(1,S(2))), (float)g.offset,
                                                   (float)w,(float)(g.offset+g.thumb)),d.brush);
            }
        }
    }
    return d.Finish(hr);
}
static HRESULT PaintRows() { return PaintRowsPart(false); }
static void LoadVisibleIcons() {
    unsigned long long revision=p_rowsRevision;
    for (int i=0; i<(int)p_rows.size(); ++i) {
        int top=RowTop(i)-p_scroll;
        if (top+RowHeight(i)<=0 || top>=ScrollViewport()) continue;
        if (p_rows[i].action || p_rows[i].icon || p_rows[i].modernSetting) continue;
        std::wstring path=p_rows[i].path;
        if (path.empty() && p_rows[i].pidl.empty() && !p_rows[i].setting) continue;
        bool shell=path.compare(0,6,L"shell:")==0 || path.compare(0,3,L"::{")==0;
        HICON icon=NULL;
        if (p_rows[i].setting && !p_rows[i].pidl.empty()) {
            SHFILEINFOW info={};
            HIMAGELIST list=(HIMAGELIST)SHGetFileInfoW((LPCWSTR)p_rows[i].pidl.data(),0,&info,sizeof(info),SHGFI_PIDL|SHGFI_SYSICONINDEX|SHGFI_LARGEICON);
            if (list) icon=ImageList_GetIcon(list,info.iIcon,ILD_NORMAL);
        }
        if (!icon && !path.empty()) icon=GetAppIcon(path,shell);
        if (!icon && p_rows[i].setting) {
            wchar_t dir[MAX_PATH]={}; UINT n=GetSystemDirectoryW(dir,MAX_PATH);
            if (n && n<MAX_PATH) icon=GetAppIcon(std::wstring(dir)+L"\\control.exe",false);
        }
        if (p_rowsRevision!=revision || i >= (int)p_rows.size() || p_rows[i].path!=path) {
            if (icon) DestroyIcon(icon);
            return;
        }
        p_rows[i].icon=icon;
    }
}
static HRESULT GfxRefresh() {
    if (!c_device || !s_box || !s_rows) return S_FALSE;
    LoadVisibleIcons();
    if (!c_device || !s_box || !s_rows) return S_FALSE;
    HRESULT hr = PaintBox();
    if (SUCCEEDED(hr)) hr = PaintRows();
    if (SUCCEEDED(hr) && p_pressed >= 0 && p_pressed < (int)p_rows.size()) hr = PaintRowsPart(true);
    if (SUCCEEDED(hr)) hr = PaintScrollbar();
    if (SUCCEEDED(hr)) hr = PaintScopeLabel();
    if (SUCCEEDED(hr) && p_scopeOpen) hr = PaintScopeMenu();
    if (SUCCEEDED(hr) && p_contextOpen) hr = PaintContextMenu();
    if (SUCCEEDED(hr) && p_mode==MODE_SETTINGS) hr = PaintSettingsBody(false);
    if (SUCCEEDED(hr) && p_mode==MODE_DEVICES) hr = PaintDevicesTitle();
    if (SUCCEEDED(hr) && p_mode==MODE_DEVICES) hr = PaintDevicesBody();
    if (SUCCEEDED(hr) && p_mode==MODE_SETTINGS && settingsPressed>=0) hr = PaintSettingsBody(true);
    if (SUCCEEDED(hr) && p_mode==MODE_SETTINGS && settingsMenu!=SM_NONE) hr = PaintSettingsMenu();
    if (SUCCEEDED(hr) && volumeOpen) hr=PaintVolume();
    if (SUCCEEDED(hr) && volumeOpen && volumeDragging) hr=PaintVolumeTip();
    if (SUCCEEDED(hr) && volumeOpen) PositionVolumeTip();
    if (SUCCEEDED(hr)) hr = c_device->Commit();
    return hr;
}
static void ResetPress() {
    p_mouseDown = false; p_pressButton = 0; p_pressed = -1;
    if (p_wnd) {
        KillTimer(p_wnd, kPressTimer);
        if (GetCapture() == p_wnd) ReleaseCapture();
    }
    if (c_pressed) c_pressed->SetContent(NULL);
}
static HRESULT AnimatePressScale(float from, float to, double duration) {
    if (!c_device || !t_pressed) return E_FAIL;
    IDCompositionAnimation* anim = NULL;
    HRESULT hr = c_device->CreateAnimation(&anim);
    const int count = 20;
    for (int j=0; SUCCEEDED(hr) && j<count; ++j) {
        double t0=duration*j/count, t1=duration*(j+1)/count;
        double u0=t0/duration, u1=t1/duration;
        double a=1-(1-u0)*(1-u0)*(1-u0), b=1-(1-u1)*(1-u1)*(1-u1);
        double v0=from+(to-from)*a, v1=from+(to-from)*b;
        hr=anim->AddCubic(t0,(float)v0,(float)((v1-v0)/(t1-t0)),0,0);
    }
    if (SUCCEEDED(hr)) hr=anim->End(duration,to);
    if (SUCCEEDED(hr)) hr=t_pressed->SetScaleX(anim);
    if (SUCCEEDED(hr)) hr=t_pressed->SetScaleY(anim);
    ComRelease(anim);
    return hr;
}
static void BeginRowPress(int i, int button) {
    if (i < 0 || i >= (int)p_rows.size() || !c_pressed || !t_pressed || p_state != SHOWN) return;
    ResetPress();
    p_pressed=i; p_pressButton=button; p_mouseDown=true; p_sel=i; p_hover=i;
    p_pressStart=NowMs();
    SetCapture(p_wnd);
    int rowY=RowTop(i)-p_scroll;
    HRESULT hr=c_pressed->SetOffsetY((float)(S(LIST_Y)+rowY));
    if (SUCCEEDED(hr)) hr=clip_pressed->SetLeft(0.0f);
    if (SUCCEEDED(hr)) hr=clip_pressed->SetRight((float)c_w);
    if (SUCCEEDED(hr)) hr=clip_pressed->SetTop((float)std::max(0,-rowY));
    if (SUCCEEDED(hr)) hr=clip_pressed->SetBottom((float)std::min(RowHeight(i),ScrollViewport()-rowY));
    if (SUCCEEDED(hr)) hr=t_pressed->SetCenterX((float)c_w/2);
    if (SUCCEEDED(hr)) hr=t_pressed->SetCenterY((float)RowHeight(i)/2);
    if (SUCCEEDED(hr)) hr=c_pressed->SetContent(s_pressed);
    if (SUCCEEDED(hr)) hr=PaintRows();
    if (SUCCEEDED(hr)) hr=PaintRowsPart(true);
    if (SUCCEEDED(hr)) hr=AnimatePressScale(1.0f, 0.976f, 0.11);
    if (SUCCEEDED(hr)) hr=c_device->Commit();
    if (FAILED(hr)) { Wh_Log(L"[search-pane] row press animation failed: 0x%08lx",(unsigned long)hr); ResetPress(); InvalidatePane(); }
}
static void EndRowPress() {
    if (p_pressed < 0) return;
    p_mouseDown=false; p_pressButton=0;
    if (GetCapture() == p_wnd) ReleaseCapture();
    double u=std::max(0.0,std::min(1.0,(NowMs()-p_pressStart)/110.0));
    double eased=1-(1-u)*(1-u)*(1-u);
    float current=(float)(1.0-0.024*eased);
    HRESULT hr=AnimatePressScale(current,1.0f,0.14);
    if (SUCCEEDED(hr)) hr=c_device->Commit();
    if (FAILED(hr) || !SetTimer(p_wnd,kPressTimer,165,NULL)) { ResetPress(); InvalidatePane(); }
}
static HRESULT GfxInit(int w, int h) {
    GfxRelease(); c_w = w; c_h = h;
    D3D_FEATURE_LEVEL level;
    HRESULT hr = D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                   NULL, 0, D3D11_SDK_VERSION, &c_d3d, &level, NULL);
    if (FAILED(hr)) hr = D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_WARP, NULL, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                           NULL, 0, D3D11_SDK_VERSION, &c_d3d, &level, NULL);
    if (SUCCEEDED(hr)) hr = c_d3d->QueryInterface(__uuidof(IDXGIDevice), (void**)&c_dxgi);
    if (SUCCEEDED(hr)) hr = DCompositionCreateDevice(c_dxgi, __uuidof(IDCompositionDevice), (void**)&c_device);
    if (SUCCEEDED(hr)) hr = c_device->CreateTargetForHwnd(p_wnd, FALSE, &c_target);
    if (SUCCEEDED(hr)) hr = c_device->CreateVisual(&c_root);
    if (SUCCEEDED(hr)) hr = c_target->SetRoot(c_root);
    if (SUCCEEDED(hr)) hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1), NULL, (void**)&c_factory);
    if (SUCCEEDED(hr)) hr = c_factory->CreateDevice(c_dxgi, &c_d2d);
    if (SUCCEEDED(hr)) hr = c_d2d->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &c_ctx);
    if (SUCCEEDED(hr)) hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)&c_write);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_SEMI_LIGHT,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(26.67*p_dpi/96.0), L"en-us", &f_title);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)S(14), L"en-us", &f_label);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_SEMI_BOLD,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(14.0*p_dpi/96.0), L"en-us", &f_settingsCode);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(12.0*p_dpi/96.0), L"en-us", &f_settingsTileLabel);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(14.0*p_dpi/96.0), L"en-us", &f_row);
    if (SUCCEEDED(hr)) hr = c_write->CreateTextFormat(L"Segoe UI", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(14.0*p_dpi/96.0), L"en-us", &f_settingRow);
    if (SUCCEEDED(hr)) c_write->CreateTextFormat(L"Segoe MDL2 Assets", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)S(26), L"en-us", &f_icon);
    if (SUCCEEDED(hr)) c_write->CreateTextFormat(L"Segoe UI Symbol", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)S(13), L"en-us", &f_scrollArrow);
    if (SUCCEEDED(hr)) c_write->CreateTextFormat(L"Segoe UI Symbol", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)S(32), L"en-us", &f_settingsSymbol);
    if (SUCCEEDED(hr)) c_write->CreateTextFormat(L"Segoe UI Symbol", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)S(24), L"en-us", &f_volumeSymbol);
    if (SUCCEEDED(hr)) c_write->CreateTextFormat(L"Segoe UI Symbol", NULL, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (float)(26.67*p_dpi/96.0), L"en-us", &f_devicesBack);
    if (SUCCEEDED(hr)) {
        f_title->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f_label->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f_settingsCode->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f_settingsTileLabel->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f_settingsTileLabel->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        f_row->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f_row->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        f_settingRow->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        f_settingRow->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        if (f_icon) { f_icon->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER); f_icon->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); }
        if (f_settingsSymbol) {f_settingsSymbol->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);f_settingsSymbol->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);}
        if (f_volumeSymbol) {f_volumeSymbol->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);f_volumeSymbol->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);}
        if (f_devicesBack) {f_devicesBack->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);f_devicesBack->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);f_devicesBack->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);}
        if (f_scrollArrow) { f_scrollArrow->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER); f_scrollArrow->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); f_scrollArrow->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP); }
    }
    if (SUCCEEDED(hr)) CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, __uuidof(IWICImagingFactory), (void**)&c_wic);
    if (SUCCEEDED(hr) && c_wic) LoadSettingsIcons();
    int tw = std::max(1,w-S(TITLE_X)), rowH = std::max(1,h-S(LIST_Y));
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_bg, &s_bg, w, h);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_fade, &s_fade, w, h);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_title, &s_title, tw, S(TITLE_H));
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_label, &s_label, tw, S(LABEL_H));
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_box, &s_box, S(BOX_W), S(BOX_H));
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_rows, &s_rows, w, rowH);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_pressed, &s_pressed, w, S(ROW_H));
    if (SUCCEEDED(hr)) hr = c_device->CreateScaleTransform(&t_pressed);
    if (SUCCEEDED(hr)) hr = c_pressed->SetTransform(t_pressed);
    if (SUCCEEDED(hr)) hr = c_device->CreateRectangleClip(&clip_pressed);
    if (SUCCEEDED(hr)) hr = c_pressed->SetClip(clip_pressed);
    if (SUCCEEDED(hr)) hr = c_pressed->SetContent(NULL);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_scroll, &s_scroll, S(16), rowH);
    if (SUCCEEDED(hr)) hr = c_scroll->SetOffsetX((float)(w-S(16)));
    if (SUCCEEDED(hr)) hr = c_scroll->SetOffsetY((float)S(LIST_Y));
    if (SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_searchRows);
    if (SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_searchPressed);
    if (SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_searchScroll);
    if (SUCCEEDED(hr)) hr=c_rows->SetEffect(e_searchRows);
    if (SUCCEEDED(hr)) hr=c_pressed->SetEffect(e_searchPressed);
    if (SUCCEEDED(hr)) hr=c_scroll->SetEffect(e_searchScroll);
    float searchOpacity=p_mode==MODE_SEARCH ? 1.0f : 0.0f;
    if (SUCCEEDED(hr)) hr=e_searchRows->SetOpacity(searchOpacity);
    if (SUCCEEDED(hr)) hr=e_searchPressed->SetOpacity(searchOpacity);
    if (SUCCEEDED(hr)) hr=e_searchScroll->SetOpacity(searchOpacity);
    if(SUCCEEDED(hr)) hr=c_device->CreateVisual(&c_settingsGroup);
    if(SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_settingsGroup);
    if(SUCCEEDED(hr)) hr=c_settingsGroup->SetEffect(e_settingsGroup);
    if(SUCCEEDED(hr)) hr=c_root->AddVisual(c_settingsGroup,FALSE,NULL);
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_settingsTitle,&s_settingsTitle,tw,S(TITLE_H));
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_settingsBody,&s_settingsBody,w,h);
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_settingsPressed,&s_settingsPressed,w,S(50));
    IDCompositionVisual* settingsVisuals[]={c_settingsTitle,c_settingsBody,c_settingsPressed};
    for(auto v:settingsVisuals) {
        if(SUCCEEDED(hr)) hr=c_root->RemoveVisual(v);
        if(SUCCEEDED(hr)) hr=c_settingsGroup->AddVisual(v,FALSE,NULL);
    }
    if(SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_settingsTitle);
    if(SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_settingsBody);
    if(SUCCEEDED(hr)) hr=c_settingsTitle->SetEffect(e_settingsTitle);
    if(SUCCEEDED(hr)) hr=c_settingsBody->SetEffect(e_settingsBody);
    if(SUCCEEDED(hr)) hr=c_settingsTitle->SetOffsetY((float)S(TITLE_Y));
    if(SUCCEEDED(hr)) hr=c_device->CreateScaleTransform(&t_settingsPressed);
    if(SUCCEEDED(hr)) hr=c_settingsPressed->SetTransform(t_settingsPressed);
    if(SUCCEEDED(hr)) hr=c_settingsPressed->SetContent(NULL);
    if(SUCCEEDED(hr)) hr=e_settingsGroup->SetOpacity(p_mode==MODE_SETTINGS ? 1.f : 0.f);
    if(SUCCEEDED(hr)) hr=PaintSettingsTitle();
    if(SUCCEEDED(hr)) hr=PaintSettingsBody(false);
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_devicesTitle,&s_devicesTitle,tw,S(TITLE_H));
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_devicesBody,&s_devicesBody,w,h);
    if(SUCCEEDED(hr)) hr=NewVisualSurface(&c_devicesPressed,&s_devicesPressed,w,S(80));
    if(SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_devicesTitle);
    if(SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_devicesBody);
    if(SUCCEEDED(hr)) hr=c_devicesTitle->SetEffect(e_devicesTitle);
    if(SUCCEEDED(hr)) hr=c_devicesBody->SetEffect(e_devicesBody);
    if(SUCCEEDED(hr)) hr=c_devicesTitle->SetOffsetY((float)S(TITLE_Y));
    if(SUCCEEDED(hr)) hr=c_device->CreateScaleTransform(&t_devicesPressed);
    if(SUCCEEDED(hr)) hr=c_devicesPressed->SetTransform(t_devicesPressed);
    if(SUCCEEDED(hr)) hr=c_devicesPressed->SetContent(NULL);
    float devicesOpacity=p_mode==MODE_DEVICES ? 1.f : 0.f;
    if(SUCCEEDED(hr)) hr=e_devicesTitle->SetOpacity(devicesOpacity);
    if(SUCCEEDED(hr)) hr=e_devicesBody->SetOpacity(devicesOpacity);
    if(SUCCEEDED(hr)) hr=PaintDevicesTitle();
    if(SUCCEEDED(hr)) hr=PaintDevicesBody();
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_scope, &s_scope, S(SCOPE_W), S(SCOPE_H));
    if (SUCCEEDED(hr)) { c_scopeAttached=true; hr=c_root->RemoveVisual(c_scope); if (SUCCEEDED(hr)) c_scopeAttached=false; }
    if (SUCCEEDED(hr)) hr = c_scope->SetContent(NULL);
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_scope);
    if (SUCCEEDED(hr)) hr = c_scope->SetEffect(e_scope);
    if (SUCCEEDED(hr)) hr = c_scope->SetOffsetX((float)S(SCOPE_X));
    if (SUCCEEDED(hr)) hr = c_scope->SetOffsetY((float)S(SCOPE_Y));
    if (SUCCEEDED(hr)) hr = e_scope->SetOpacity(0.0f);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_context, &s_context, S(CONTEXT_SURFACE_W), S(CONTEXT_SURFACE_H));
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_context);
    if (SUCCEEDED(hr)) hr = c_context->SetEffect(e_context);
    if (SUCCEEDED(hr)) hr = e_context->SetOpacity(0.0f);
    if (SUCCEEDED(hr)) hr = NewVisualSurface(&c_edge, &s_edge, 1, h);
    if (SUCCEEDED(hr)) hr = PaintSolid(s_edge, 1, h, Mix(g_color,RGB(0,0,0),22));
    if (SUCCEEDED(hr)) hr=NewVisualSurface(&c_volume,&s_volume,S(68),S(252));
    if (SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_volume);
    if (SUCCEEDED(hr)) hr=c_volume->SetEffect(e_volume);
    if (SUCCEEDED(hr)) hr=c_volume->SetContent(NULL);
    if (SUCCEEDED(hr)) hr=NewVisualSurface(&c_volumeTip,&s_volumeTip,S(40),S(32));
    if (SUCCEEDED(hr)) hr=c_volumeTip->SetContent(NULL);
    if (SUCCEEDED(hr)) hr=NewVisualSurface(&c_settingsMenu,&s_settingsMenu,S(304),h);
    if (SUCCEEDED(hr)) hr=c_device->CreateEffectGroup(&e_settingsMenu);
    if (SUCCEEDED(hr)) hr=c_settingsMenu->SetEffect(e_settingsMenu);
    if (SUCCEEDED(hr)) hr=c_settingsMenu->SetContent(NULL);
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_fade);
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_title);
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_label);
    if (SUCCEEDED(hr)) hr = c_device->CreateEffectGroup(&e_box);
    if (SUCCEEDED(hr)) hr = c_fade->SetEffect(e_fade);
    if (SUCCEEDED(hr)) hr = c_title->SetEffect(e_title);
    if (SUCCEEDED(hr)) hr = c_label->SetEffect(e_label);
    if (SUCCEEDED(hr)) hr = c_box->SetEffect(e_box);
    if (SUCCEEDED(hr)) hr = c_title->SetOffsetY((float)S(TITLE_Y));
    if (SUCCEEDED(hr)) hr = c_label->SetOffsetY((float)S(LABEL_Y));
    if (SUCCEEDED(hr)) hr = c_box->SetOffsetY((float)S(BOX_Y));
    if (SUCCEEDED(hr)) hr = c_rows->SetOffsetY((float)S(LIST_Y));
    if (SUCCEEDED(hr)) hr = PaintSolid(s_bg, w, h, g_flashOn ? g_flash : g_color);
    if (SUCCEEDED(hr)) hr = PaintSolid(s_fade, w, h, g_color);
    if (SUCCEEDED(hr)) hr = PaintText(s_title, tw, S(TITLE_H), L"Search", f_title);
    if (SUCCEEDED(hr)) hr = PaintScopeLabel();
    if (SUCCEEDED(hr)) hr = PaintBox();
    if (SUCCEEDED(hr)) hr = PaintRows();
    if (SUCCEEDED(hr)) hr = PaintScrollbar();
    if (FAILED(hr)) GfxRelease();
    return hr;
}
static HRESULT AnimateScalar(IDCompositionVisual* visual, IDCompositionEffectGroup* effect, float base, float span,
                             double delayMs, double durationMs, const Bz& curve) {
    IDCompositionAnimation* a = NULL;
    HRESULT hr = c_device->CreateAnimation(&a);
    double end = (delayMs + durationMs) / 1000.0;
    const int n = 120;
    for (int i = 0; SUCCEEDED(hr) && i < n; ++i) {
        double t0 = end*i/n, t1 = end*(i+1)/n;
        double p0 = (t0*1000.0-delayMs)/durationMs, p1 = (t1*1000.0-delayMs)/durationMs;
        double y0 = base + span*(1.0-BezierY(curve,p0));
        double y1 = base + span*(1.0-BezierY(curve,p1));
        hr = a->AddCubic(t0, (float)y0, (float)((y1-y0)/(t1-t0)), 0.0f, 0.0f);
    }
    if (SUCCEEDED(hr)) hr = a->End(end, base);
    if (SUCCEEDED(hr)) hr = effect ? effect->SetOpacity(a) : visual->SetOffsetX(a);
    ComRelease(a);
    return hr;
}
static HRESULT GfxStartShow() {
    HRESULT hr = AnimateScalar(c_root, NULL, 0, (float)c_w, 0, PanelShowDur(), g_bzPanelShow);
    float content = (float)ContentPx();
    float titleContent = (float)ContentTitlePx();
    double groupDelay = ContentGroupDelay();
    if (SUCCEEDED(hr)) hr = AnimateScalar(c_title, NULL, (float)S(TITLE_X), titleContent, ElemDelay(0), SlideDur(), g_bzSlide);
//maybe vibecoding is easy but the resault are basiclly some shit
//aww man i fucked up my self
//maybe no sleep tonight heh?
    if (SUCCEEDED(hr)) hr = AnimateScalar(c_label, NULL, (float)S(TITLE_X), content, groupDelay, SlideDur(), g_bzSlide);
    if (SUCCEEDED(hr)) hr = AnimateScalar(c_box, NULL, (float)S(BOX_X), content, groupDelay, SlideDur(), g_bzSlide);
    if (g_flashOn) {
        if (SUCCEEDED(hr)) hr = AnimateScalar(NULL, e_fade, 1, -1, (double)g_flashDelay, FadeDur(), g_bzFade);
    } else if (SUCCEEDED(hr)) hr = e_fade->SetOpacity(1.0f);
    if(p_mode==MODE_SEARCH) {
        if (SUCCEEDED(hr)) hr = AnimateScalar(NULL, e_title, 1, -1, 0, ContentFadeDur(), g_bzContentFade);
        if (SUCCEEDED(hr)) hr = AnimateScalar(NULL, e_label, 1, -1, 0, ContentFadeDur(), g_bzContentFade);
        if (SUCCEEDED(hr)) hr = AnimateScalar(NULL, e_box, 1, -1, 0, ContentFadeDur(), g_bzContentFade);
    } else {
        if (SUCCEEDED(hr)) hr=e_title->SetOpacity(0.0f);
        if (SUCCEEDED(hr)) hr=e_label->SetOpacity(0.0f);
        if (SUCCEEDED(hr)) hr=e_box->SetOpacity(0.0f);
        if (SUCCEEDED(hr)) hr=p_mode==MODE_DEVICES ? StartDevicesContent() : StartSettingsContent();
    }
    if (SUCCEEDED(hr)) hr = c_device->Commit();
    return hr;
}
static HRESULT GfxStartHide(double currentX) {
    HRESULT hr = AnimateScalar(c_root, NULL, (float)c_w, (float)(currentX-c_w), 0, HideDur(), g_bzPanelHide);
    if (SUCCEEDED(hr)) hr = c_device->Commit();
    return hr;
}

struct SettingEntry { const wchar_t* name; const wchar_t* command; };
static const SettingEntry kSettings[] = {
    {L"Game Mode settings", L"ms-settings:gaming-gamemode"},
    {L"Connect to a network", L"ms-settings:network"},
    {L"Project to a second screen", L"DisplaySwitch.exe"},
    {L"Display settings", L"ms-settings:display"},
    {L"Sound settings", L"ms-settings:sound"},
    {L"Bluetooth settings", L"ms-settings:bluetooth"},
    {L"Wi-Fi settings", L"ms-settings:network-wifi"},
    {L"Windows Update settings", L"ms-settings:windowsupdate"},
    {L"Personalization settings", L"ms-settings:personalization"},
    {L"Power settings", L"ms-settings:powersleep"},
    {L"Installed apps", L"ms-settings:appsfeatures"},
};
static std::wstring ExactSystemExecutable(const std::wstring& q) {
    if (q.empty() || q.size() > 64) return L"";
    std::wstring base=q;
    if (base.size()>4 && _wcsicmp(base.c_str()+base.size()-4,L".exe")==0) base.resize(base.size()-4);
    if (base.empty()) return L"";
    for (wchar_t c:base) if (!((c>=L'a'&&c<=L'z') || (c>=L'A'&&c<=L'Z') || (c>=L'0'&&c<=L'9') || c==L'_' || c==L'-')) return L"";
    wchar_t dirs[2][MAX_PATH] = {};
    UINT a=GetSystemDirectoryW(dirs[0],MAX_PATH), b=GetWindowsDirectoryW(dirs[1],MAX_PATH);
    for (int i=0;i<2;++i) {
        UINT len=i==0?a:b; if (!len || len>=MAX_PATH) continue;
        std::wstring path=std::wstring(dirs[i])+L"\\"+base+L".exe";
        DWORD attrs=GetFileAttributesW(path.c_str());
        if (attrs!=INVALID_FILE_ATTRIBUTES && !(attrs&FILE_ATTRIBUTE_DIRECTORY)) return path;
    }
    return L"";
}
static void UpdateResults() {
    wchar_t buf[512];
    GetWindowTextW(p_edit, buf, 512);
    std::wstring q = buf;
    if (p_scrollQuery != q || p_scrollScope != p_scope) {
        ClearQueuedContextPrefetch();
        p_scroll=0; p_wheelRemainder=0; p_scrollQuery=q; p_scrollScope=p_scope;
    }
    ClearRows();
    QueueIndexQuery((p_scope == 0 || p_scope == 2) ? q : L"");
    if (!q.empty()) {
        RefreshApps();
        std::wstring lq = Lower(q.c_str());
        struct M { int score; std::wstring name, lname, cmd, path; bool setting, modern; std::vector<BYTE> pidl; bool modernSetting=false; std::wstring activation; };
        std::vector<M> matches;
        for (const auto& a : g_apps) {
            int score = Score(a.lname, lq);
            if (score >= 0 && (a.setting ? (p_scope == 0 || p_scope == 1) : p_scope == 0))
                matches.push_back({score, a.name, a.lname, a.command.empty()?a.path:a.command, a.path, a.setting, a.modern, a.pidl, a.modernSetting, a.activation});
        }
        if (p_scope == 0 || p_scope == 1) {
            for (const auto& a:g_modernSettings) {
                int score=Score(a.lname,lq);
                if (score<0 && !a.keywords.empty() && Score(a.keywords,lq)>=0) score=3;
                if (score>=0) matches.push_back({score,a.name,a.lname,L"",L"",true,true,{},true,a.activation});
            }
        }
        if (p_scope == 0) {
            std::wstring executable=ExactSystemExecutable(q);
            if (!executable.empty()) matches.push_back({0, q, Lower(q.c_str()), executable, executable, false, false});
        }
        for (const auto& setting : kSettings) {
            std::wstring lname = Lower(setting.name);
            int score = Score(lname, lq);
            if ((p_scope == 0 || p_scope == 1) && score >= 0) matches.push_back({score, setting.name, lname, setting.command, L"", true, false, {}, _wcsnicmp(setting.command,L"ms-settings:",12)==0, L""});
        }
        std::sort(matches.begin(), matches.end(), [](const M& x, const M& y) {
            if (x.setting != y.setting) return !x.setting;
            if (x.score != y.score) return x.score < y.score;
            if (x.lname != y.lname) return x.lname < y.lname;
            return x.modern && !y.modern;
        });
        std::vector<std::wstring> seen;
        size_t cap = (p_scope == 1 || p_scope == 2) ? 200 : (g_maxResults > 0 ? (size_t)g_maxResults : 8);
        for (const auto& entry : matches) {
            if (p_rows.size() >= cap) break;
            if (std::find(seen.begin(), seen.end(), entry.lname) != seen.end()) continue;
            seen.push_back(entry.lname);
            Row row;
            row.text = entry.name; row.cmd = entry.cmd; row.path = entry.path; row.setting = entry.setting; row.pidl = entry.pidl; row.modernSetting=entry.modernSetting; row.activation=entry.activation;
            p_rows.push_back(std::move(row));
        }
        //matched file system for example if you type "regedi" nothing appears but if you type "regedit" it shows regedit hahaha
        if ((p_scope == 0 || p_scope == 2) && p_indexQuery == q) {
            std::vector<std::wstring> seenPaths;
            for (const Row& existing : p_rows) if (!existing.path.empty()) seenPaths.push_back(Lower(existing.path.c_str()));
            wchar_t winDir[MAX_PATH] = {}; UINT winLen=GetWindowsDirectoryW(winDir,MAX_PATH);
            std::wstring winPrefix = winLen && winLen<MAX_PATH ? Lower(winDir) + L"\\" : L"";
            for (const auto& f : p_indexFiles) {
                if (p_rows.size() >= cap) break;
                std::wstring key=Lower(f.path.c_str());
                if (std::find(seenPaths.begin(),seenPaths.end(),key)!=seenPaths.end()) continue;
                if (!winPrefix.empty() && key.compare(0,winPrefix.size(),winPrefix)==0 &&
                    key.size()>4 && key.compare(key.size()-4,4,L".exe")==0) {
                    size_t slash=key.find_last_of(L"\\/");
                    std::wstring base=key.substr(slash==std::wstring::npos?0:slash+1);
                    if (base.size()>4) base.resize(base.size()-4);
                    std::wstring typed=Lower(q.c_str());
                    if (typed.size()>4 && typed.compare(typed.size()-4,4,L".exe")==0) typed.resize(typed.size()-4);
                    if (typed!=base) continue;
                }
                seenPaths.push_back(key);
                Row row; row.text=f.name; row.cmd=f.path; row.path=f.path; row.file=true;
                p_rows.push_back(std::move(row));
            }
        }
        std::wstring ft, wt;
        EnterCriticalSection(&g_cs); ft = g_fileTpl; wt = g_webTpl; LeaveCriticalSection(&g_cs);
        if ((p_scope == 0 && g_filesRow || p_scope == 2) && !ft.empty()) {
            Row row; row.text = q; row.cmd = Fill(ft, q); row.action = true;
            p_rows.push_back(std::move(row));
        }
        if (p_scope == 0 && !wt.empty()) {
            Row row; row.text = L"Search the web for \u201C" + q + L"\u201D";
            row.cmd = Fill(wt, q); row.action = true;
            p_rows.push_back(std::move(row));
        }
        if (p_scope == 3 || p_scope == 4) {
            Row row; row.text = q; row.action = true;
            row.cmd = (p_scope == 3 ? L"https://www.bing.com/images/search?q=" : L"https://www.bing.com/videos/search?q=") + UrlEncode(q);
            p_rows.push_back(std::move(row));
        }
        if (!p_rows.empty() && !p_rows[0].setting && !p_rows[0].file && !p_rows[0].action) p_sel = 0;
    }
    p_scroll=std::min(p_scroll,ScrollMax());
    PrefetchContextRows();
    InvalidatePane();
}
static void MoveEditOffscreen() {
    if (!p_edit) return;
    int dx = S(PANEL_W) + S(80);
    if (SetWindowPos(p_edit, NULL, p_editX + dx, p_editY, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE)) p_editDx = dx;
}
static void MaskEditSurface() {
    if (!p_edit || p_editRegionHidden) return;
    HRGN empty=CreateRectRgn(0,0,0,0);
    if (!empty) return;
    if (SetWindowRgn(p_edit,empty,TRUE)) p_editRegionHidden=true;
    else { DeleteObject(empty); Wh_Log(L"[search-pane] failed to mask EDIT surface: %lu",GetLastError()); }
}
static void UnmaskEditSurface() {
    if (!p_edit || !p_editRegionHidden) return;
    if (SetWindowRgn(p_edit,NULL,TRUE)) p_editRegionHidden=false;
    else Wh_Log(L"[search-pane] failed to restore EDIT surface: %lu",GetLastError());
}

static void HideEditForFlyout() {
    if (!p_edit || p_editHiddenForFlyout) return;
    p_editHiddenForFlyout=true;
    if (!SetLayeredWindowAttributes(p_edit,0,0,LWA_ALPHA))
        Wh_Log(L"[scope-fix] alpha hide failed error=%lu",GetLastError());
    if (GetFocus()==p_edit) SetFocus(p_wnd);
    ShowWindow(p_edit,SW_HIDE);
    MoveEditOffscreen();
}
static void RestoreEditAfterFlyout(bool focus) {
    if (!p_edit || p_scopeOpen) return;
    UnmaskEditSurface();
    if (p_editHiddenForFlyout) {
        if (!SetLayeredWindowAttributes(p_edit,0,255,LWA_ALPHA))
            Wh_Log(L"[scope-fix] alpha restore failed error=%lu",GetLastError());
        ShowWindow(p_edit,SW_SHOWNA); p_editHiddenForFlyout=false;
    }
    if (focus && (p_state==SHOWN || p_state==SHOWING)) SetFocus(p_edit);
}
static void CancelEditRestore() {
    if (p_wnd) KillTimer(p_wnd,kEditRestoreTimer);
    p_editRestorePending=false;
}
static void ScheduleEditRestore() {
    if (p_state!=SHOWN || p_scopeOpen || p_contextOpen || scopeFading || contextFading) return;
    p_editRestorePending=true;
    if (!SetTimer(p_wnd,kEditRestoreTimer,60,NULL)) {
        if (c_device) c_device->WaitForCommitCompletion();
        p_editRestorePending=false; PlaceEdit(0); RestoreEditAfterFlyout(true);
    }
}

static void FinishScopeFade() {
    if(p_wnd) KillTimer(p_wnd,kScopeFadeTimer);
    if(!scopeFading) return;
    scopeFading=false;
    if(c_scope) c_scope->SetContent(NULL);
    if(c_root && c_scope && c_scopeAttached && SUCCEEDED(c_root->RemoveVisual(c_scope))) c_scopeAttached=false;
    if(c_device) {HRESULT hr=c_device->Commit();if(SUCCEEDED(hr)) c_device->WaitForCommitCompletion();}
    ScheduleEditRestore();
}
static void CloseScopeMenu() {
    if(!p_scopeOpen) return;
    p_scopeOpen=false;p_scopeHover=-1;scopeFading=true;
    HRESULT hr=(c_device && e_scope)?AnimateScalar(NULL,e_scope,0,1,0,100,g_bzContentFade):E_FAIL;
    if(SUCCEEDED(hr))hr=c_device->Commit();
    if(FAILED(hr) || !SetTimer(p_wnd,kScopeFadeTimer,120,NULL))FinishScopeFade();
    InvalidatePane();
}
static void OpenScopeMenu() {
    if (p_contextOpen) CloseContextMenu();
    if (p_scopeOpen || p_state != SHOWN || !c_device) return;
    FinishScopeFade(); CancelEditRestore();
    p_scopeOpen = true; p_scopeHover = -1;
    HideEditForFlyout(); MaskEditSurface();
    HRESULT attach=c_scope->SetContent(s_scope);
    if (SUCCEEDED(attach) && !c_scopeAttached) {
        attach=c_root->AddVisual(c_scope,FALSE,NULL);
        if (SUCCEEDED(attach)) c_scopeAttached=true;
    }
    Wh_Log(L"[scope-fix] open attach=0x%08lx hidden=%d visible=%d",(unsigned long)attach,(int)p_editHiddenForFlyout,(int)IsWindowVisible(p_edit));
    if (FAILED(attach)) { CloseScopeMenu(); return; }
    GfxRefresh(); MoveEditOffscreen();
    HRESULT hr = PaintScopeMenu();
    if (SUCCEEDED(hr)) {
        IDCompositionAnimation *opacity = NULL, *offset = NULL;
        hr = c_device->CreateAnimation(&opacity);
        if (SUCCEEDED(hr)) hr = opacity->AddCubic(0, 0, 12.5f, 0, 0);
        if (SUCCEEDED(hr)) hr = opacity->End(0.08, 1);
        if (SUCCEEDED(hr)) hr = e_scope->SetOpacity(opacity);
        if (SUCCEEDED(hr)) hr = c_device->CreateAnimation(&offset);
        if (SUCCEEDED(hr)) {
            const double dur = 0.25; const int steps = 48;
            for (int i=0; SUCCEEDED(hr) && i<steps; ++i) {
                double t0=dur*i/steps, t1=dur*(i+1)/steps;
                double u0=t0/dur, u1=t1/dur;
                double y0=S(SCOPE_Y)-S(10)*(1-u0)*(1-u0)*(1-u0);
                double y1=S(SCOPE_Y)-S(10)*(1-u1)*(1-u1)*(1-u1);
                hr=offset->AddCubic(t0,(float)y0,(float)((y1-y0)/(t1-t0)),0,0);
            }
            if (SUCCEEDED(hr)) hr=offset->End(dur,(float)S(SCOPE_Y));
            if (SUCCEEDED(hr)) hr=c_scope->SetOffsetY(offset);
        }
        if (SUCCEEDED(hr)) hr=c_device->Commit();
        ComRelease(opacity); ComRelease(offset);
    }
    if (FAILED(hr)) { Wh_Log(L"[search-pane] scope flyout failed: 0x%08lx", (unsigned long)hr); CloseScopeMenu(); }
}
static int ScopeAt(int x, int y) {
    if (x < S(SCOPE_X+2) || x >= S(SCOPE_X+SCOPE_W-2)) return -1;
    int yy = y-S(SCOPE_Y+SCOPE_TOP);
    if (yy < 0 || yy >= S(5*SCOPE_ITEM_H)) return -1;
    return std::min(4, yy/std::max(1,S(SCOPE_ITEM_H)));
}
static void ChooseScope(int n) {
    if (n < 0 || n >= 5) return;
    p_scope=n; CloseScopeMenu(); UpdateResults();
}
static double ShowEndMs() {
    double end = std::max(PanelShowDur(), SlideDur() + (ContentPx() > 0 ? ContentGroupDelay() : 0.0));
    end = std::max(end, ContentFadeDur());
    if (g_flashOn) end = std::max(end, (double)g_flashDelay + FadeDur());
    return end;
}
static void ShowPane() {
    p_switchWaiting=false;
    RememberExternalForeground();
    CaptureKeyboardTarget();
    RefreshKeyboard();
    CancelEditRestore();
    KillTimer(p_wnd, kMotionTimer);
    POINT pt; GetCursorPos(&pt);
    MONITORINFO mi = {sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY), &mi)) return;
    SetWindowPos(p_wnd, HWND_TOPMOST, mi.rcMonitor.right-1, mi.rcMonitor.top, 1, 1,
                 SWP_NOACTIVATE);
    UINT dpi = GetDpiForWindow(p_wnd);
    p_dpi = dpi ? dpi : 96;
    if (!p_fTitle || p_resDpi != p_dpi || p_resColor != g_color) BuildResources();
    ReadThemeAnim(p_wnd);
    int w = S(PANEL_W);
    p_xTo = mi.rcMonitor.right - w; p_xFrom = mi.rcMonitor.right;
    p_y = mi.rcMonitor.top; p_h = mi.rcMonitor.bottom - mi.rcMonitor.top;
    SetWindowPos(p_wnd, HWND_TOPMOST, p_xTo, p_y, w, p_h, SWP_NOACTIVATE);
    p_scope = 0; p_scopeHover = -1; p_scopeOpen = false;
    p_scroll=0; p_scrollHover=false; p_scrollDrag=false; p_scrollQuery.clear(); p_scrollScope=-1;
    LayoutEdit(); ClearRows(); SetWindowTextW(p_edit, L"");
    p_state = SHOWING;
    if(p_mode==MODE_SETTINGS) {PollVolume(); brightnessAvailable=false; brightnessLevel=-1; QueueBrightness(false,0); SetTimer(p_wnd,kVolumePollTimer,800,NULL);}
    MoveEditOffscreen();
    RestoreEditAfterFlyout(false);
    HRESULT hr = GfxInit(w, p_h);
    if (SUCCEEDED(hr)) hr = GfxStartShow();
    if (FAILED(hr)) {
        Wh_Log(L"[search-pane] DirectComposition show failed: 0x%08lx", (unsigned long)hr);
        KillTimer(p_wnd,kVolumePollTimer); GfxRelease(); p_state = HIDDEN; ShowWindow(p_wnd, SW_HIDE); return;
    }
    p_animStart = NowMs(); p_animating = true;
    p_graceUntil = p_animStart + 400;
    ShowWindow(p_wnd, SW_SHOWNOACTIVATE);
    SetForegroundWindow(p_wnd);
    if(p_mode!=MODE_SEARCH) {HideEditForFlyout(); MaskEditSurface(); SetFocus(p_wnd);}
    else SetFocus(p_edit);
    InvalidatePane();
    if (!SetTimer(p_wnd, kMotionTimer, (UINT)(ShowEndMs()+25.0), NULL)) {
        p_state = SHOWN; p_animating = false; if(p_mode==MODE_SEARCH) {PlaceEdit(0); RestoreEditAfterFlyout(true);} InvalidatePane();
    }
}
static void HidePane() {
    if (p_state == HIDDEN || p_state == HIDING) return;
    if(p_deviceSwitchPending) {KillTimer(p_wnd,kDeviceSwitchPhaseTimer);p_deviceSwitchPending=false;}
    if(p_mode==MODE_DEVICES) CancelDevicePress();
    KillTimer(p_wnd,kMenuActionTimer);menuPendingAction=-1;CancelKeyboardSwitch();
    KillTimer(p_wnd,kSwitchTimer); p_switchWaiting=false; KillTimer(p_wnd,kSettingPressTimer); settingsPending=-1; ResetSettingsPress();
    KillTimer(p_wnd,kVolumePollTimer); CloseVolumeImmediate(); CloseSettingsMenu();
    CloseContextMenu();
    CloseScopeMenu();
    CancelEditRestore();
    KillTimer(p_wnd,kScrollArrowTimer);
    p_scrollArrowDir=0; p_scrollArrowInside=false; p_scrollDrag=false;
    if (GetCapture()==p_wnd) ReleaseCapture();
    ResetPress();
    KillTimer(p_wnd, kMotionTimer);
    double offset = p_state == SHOWING ? c_w * (1.0 - BezierY(g_bzPanelShow, (NowMs()-p_animStart)/PanelShowDur())) : 0.0;
    p_state = HIDING; p_animating = true; p_animStart = NowMs();
    HRESULT hr = GfxRefresh();
    MoveEditOffscreen();
    if (SUCCEEDED(hr)) hr = GfxStartHide(offset);
    if (FAILED(hr) || !SetTimer(p_wnd, kMotionTimer, (UINT)(HideDur()+25.0), NULL)) {
        ShowWindow(p_wnd, SW_HIDE); p_state = HIDDEN; p_animating = false;
        ClearRows(); GfxRelease();
    }
}
static void TogglePane() {
    if (p_state == SHOWN || p_state == SHOWING) HidePane(); else ShowPane();
}
static void RunRow(int i) {
    std::wstring cmd, resultName, activation;
    std::vector<BYTE> resultPidl;
    if (i >= 0 && i < (int)p_rows.size()) {
        cmd = p_rows[i].cmd;
        if (p_rows[i].setting) { resultName=p_rows[i].text; resultPidl=p_rows[i].pidl; activation=p_rows[i].activation; }
    } else {
        wchar_t buf[512];
        GetWindowTextW(p_edit, buf, 512);
        std::wstring ft;
        EnterCriticalSection(&g_cs); ft = g_fileTpl; LeaveCriticalSection(&g_cs);
        if (buf[0] && (p_scope == 0 || p_scope == 2) && !ft.empty()) cmd = Fill(ft, buf);
        else if (buf[0] && (p_scope == 3 || p_scope == 4))
            cmd = (p_scope == 3 ? L"https://www.bing.com/images/search?q=" : L"https://www.bing.com/videos/search?q=") + UrlEncode(buf);
    }
    if (cmd.empty() && resultPidl.empty() && activation.empty()) return;
    HidePane();
    if (!activation.empty()) {
        IApplicationActivationManager* manager=NULL;
        HRESULT hr=CoCreateInstance(CLSID_ApplicationActivationManager,NULL,CLSCTX_LOCAL_SERVER,__uuidof(IApplicationActivationManager),(void**)&manager);
        DWORD pid=0;
        if (SUCCEEDED(hr) && manager) {
            hr=manager->ActivateApplication(L"windows.immersivecontrolpanel_cw5n1h2txyewy!microsoft.windows.immersivecontrolpanel",activation.c_str(),AO_NONE,&pid);
            manager->Release();
        }
        Wh_Log(L"[modern-settings] activate name=%s hr=0x%08lx",resultName.c_str(),(unsigned long)hr);
        if (SUCCEEDED(hr)) return;
        std::wstring fallback=ModernSettingsUri(resultName);
        if (fallback!=L"ms-settings:") Launch(fallback);
        return;
    }
    if (!resultPidl.empty()) {
        SHELLEXECUTEINFOW si={}; si.cbSize=sizeof(si);
        si.fMask=SEE_MASK_INVOKEIDLIST; si.lpVerb=NULL;
        si.lpIDList=resultPidl.data(); si.nShow=SW_SHOWNORMAL;
        SetLastError(0);
        BOOL ok=ShellExecuteExW(&si); DWORD err=ok ? 0 : GetLastError();
        Wh_Log(L"[settings-pidl] name=%s bytes=%u dispatch=%d error=%lu", resultName.c_str(), (unsigned)resultPidl.size(), (int)ok, (unsigned long)err);
        if (ok) return;
    }
    if (!resultName.empty()) Wh_Log(L"[settings-pidl] fallback name=%s command=%s", resultName.c_str(), cmd.c_str());
    if (!cmd.empty()) Launch(cmd);
}
static void ScrollTo(int value) {
    int next=std::max(0,std::min(ScrollMax(),value));
    if (next==p_scroll) return;
    if (p_pressed>=0) ResetPress();
    p_scroll=next; p_hover=-1; PrefetchContextRows(); InvalidatePane();
}
static void EnsureRowVisible(int i) {
    if (i<0 || i >= (int)p_rows.size()) return;
    int top=RowTop(i), bottom=top+RowHeight(i), view=ScrollViewport();
    if (top<p_scroll) ScrollTo(top);
    else if (bottom>p_scroll+view) ScrollTo(bottom-view);
}
static void WheelScroll(WPARAM wp) {
    p_wheelRemainder += (short)HIWORD(wp);
    int ticks=p_wheelRemainder/WHEEL_DELTA;
    p_wheelRemainder %= WHEEL_DELTA;
    if (!ticks) return;
    UINT lines=3; SystemParametersInfoW(SPI_GETWHEELSCROLLLINES,0,&lines,0);
    int distance=(lines==WHEEL_PAGESCROLL) ? ScrollViewport() : S(ROW_H)*(int)std::min(lines,20u);
    ScrollTo(p_scroll-ticks*distance);
}
static void ShowRowContextMenu(int i, POINT pt);
static LRESULT CALLBACK EditProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CONTEXTMENU: {
        POINT pt={(int)(short)LOWORD(lp),(int)(short)HIWORD(lp)};
        if (pt.x==-1 && pt.y==-1) { RECT r={}; GetWindowRect(h,&r); pt.x=r.left; pt.y=r.top; }
        if (p_state==SHOWN && !p_scopeOpen) ShowEditContextMenu(pt);
        return 0;
    }
    case WM_MOUSEWHEEL:
        if (!p_scopeOpen && !p_contextOpen) WheelScroll(wp);
        return 0;
    case WM_KEYDOWN:
        if (p_contextOpen) {
            if (wp == VK_ESCAPE) { CloseContextMenu(); return 0; }
            if (wp == VK_DOWN || wp == VK_UP) {
                int count=(int)p_contextCommands.size();
                if (count) p_contextHover=std::max(0,std::min(count-1,(p_contextHover<0 ? 0 : p_contextHover+(wp==VK_DOWN?1:-1))));
                InvalidatePane(); return 0;
            }
            if (wp == VK_RETURN) { if (p_contextHover>=0) ExecuteContext(p_contextHover); else CloseContextMenu(); return 0; }
        }
        if (p_scopeOpen) {
            if (wp == VK_ESCAPE) { CloseScopeMenu(); return 0; }
            if (wp == VK_DOWN || wp == VK_UP) {
                int i = p_scopeHover >= 0 ? p_scopeHover : p_scope;
                p_scopeHover = std::max(0, std::min(4, i + (wp == VK_DOWN ? 1 : -1)));
                InvalidatePane(); return 0;
            }
            if (wp == VK_RETURN) { ChooseScope(p_scopeHover >= 0 ? p_scopeHover : p_scope); return 0; }
        }
        if ((wp == VK_F4 || (wp == VK_DOWN && (GetKeyState(VK_MENU)&0x8000))) && p_state == SHOWN) { OpenScopeMenu(); return 0; }
        if ((wp == VK_APPS || (wp == VK_F10 && (GetKeyState(VK_SHIFT)&0x8000))) && p_sel >= 0 && p_sel < (int)p_rows.size()) {
            EnsureRowVisible(p_sel);
            POINT pt = {S(90), S(LIST_Y)+RowTop(p_sel)-p_scroll+RowHeight(p_sel)/2};
            ClientToScreen(p_wnd, &pt); ShowRowContextMenu(p_sel, pt); return 0;
        }
        if (wp == VK_RETURN) { RunRow(p_sel); return 0; }
        if (wp == VK_ESCAPE) {
            if (GetWindowTextLengthW(h) > 0) SetWindowTextW(h, L""); else HidePane();
            return 0;
        }
        if (wp == VK_DOWN && !p_rows.empty()) { p_sel = std::min(p_sel + 1, (int)p_rows.size() - 1); EnsureRowVisible(p_sel); InvalidatePane(); return 0; }
        if (wp == VK_UP && !p_rows.empty()) { p_sel = std::max(p_sel - 1, 0); EnsureRowVisible(p_sel); InvalidatePane(); return 0; }
        break;
    case WM_CHAR:
        if (wp == VK_RETURN || wp == VK_ESCAPE) return 0;
        if (p_scopeOpen && wp >= 32) CloseScopeMenu();
        if (p_contextOpen && wp >= 32) CloseContextMenu();
        break;
    case WM_SETFOCUS:
    case WM_KILLFOCUS: {
        LRESULT r = CallWindowProcW(p_editProc, h, msg, wp, lp);
        InvalidatePane();
        return r;
    }
    }
    return CallWindowProcW(p_editProc, h, msg, wp, lp);
}
static int RowAt(int y) {
    int relative = y - S(LIST_Y);
    if (relative < 0 || relative >= ScrollViewport()) return -1;
    relative += p_scroll;
    for (int i = 0; i < (int)p_rows.size(); ++i) {
        int top = RowTop(i);
        if (relative >= top && relative < top + RowHeight(i)) return i;
    }
    return -1;
}
static void ReadNativeCommands(HMENU menu, IContextMenu* context, std::vector<NativeCommand>& out, int depth=0) {
    if (!menu || !context || depth>3) return;
    int count=GetMenuItemCount(menu);
    for (int i=0;i<count;++i) {
        wchar_t text[512] = {};
        MENUITEMINFOW mi = {}; mi.cbSize=sizeof(mi); mi.fMask=MIIM_FTYPE|MIIM_STATE|MIIM_ID|MIIM_SUBMENU|MIIM_STRING;
        mi.dwTypeData=text; mi.cch=511;
        if (!GetMenuItemInfoW(menu,i,TRUE,&mi) || (mi.fType & MFT_SEPARATOR) || (mi.fState & (MFS_DISABLED|MFS_GRAYED))) continue;
        if (mi.hSubMenu) { ReadNativeCommands(mi.hSubMenu,context,out,depth+1); continue; }
        if (mi.wID<1 || mi.wID>0x7fff) continue;
        wchar_t verb[256] = {};
        context->GetCommandString(mi.wID-1,GCS_VERBW,NULL,(LPSTR)verb,sizeof(verb)/sizeof(verb[0]));
        std::wstring label;
        for (const wchar_t* q=text; *q && *q!=L'\t'; ++q) if (*q!=L'&') label+=*q;
        out.push_back({label,Lower(verb),mi.wID});
    }
}
static bool FindNative(const std::vector<NativeCommand>& items, const wchar_t* words, const wchar_t* verb1,
                       const wchar_t* verb2, NativeCommand& found) {
    for (const auto& c : items) {
        std::wstring l=Lower(c.label.c_str());
        if ((words && l==words) || (verb1 && c.verb==verb1) || (verb2 && c.verb==verb2)) { found=c; return true; }
    }
    return false;
}
struct ContextJob { bool invoke=false; std::wstring path, label, verb; };
struct ContextCacheEntry { DWORD tick=0; std::vector<NativeCommand> commands; };
static HANDLE g_contextWake=NULL, g_contextQuit=NULL, g_contextWorker=NULL;
static std::deque<ContextJob> g_contextJobs;
static std::wstring g_contextInFlight;
static std::map<std::wstring,ContextCacheEntry> g_contextCache;
static bool p_contextPointerDown=false;
static int p_contextDownIndex=-1;
static bool p_contextIsFile=false, p_contextIsModern=false, p_contextIsPc=false;
static int p_contextAnchorX=0, p_contextRowTop=0, p_contextRowBottom=0;

static bool CachedContext(const std::wstring& path, std::vector<NativeCommand>& out) {
    std::wstring key=Lower(path.c_str()); bool ok=false;
    EnterCriticalSection(&g_cs);
    auto it=g_contextCache.find(key);
    if (it!=g_contextCache.end() && GetTickCount()-it->second.tick < 15000) { out=it->second.commands; ok=true; }
    LeaveCriticalSection(&g_cs);
    return ok;
}
static void QueueContextInspect(const std::wstring& path, bool priority) {
    if (!g_contextWake || !g_contextWorker || path.empty()) return;
    std::wstring key=Lower(path.c_str());
    EnterCriticalSection(&g_cs);
    auto cache=g_contextCache.find(key);
    bool cached=cache!=g_contextCache.end() && GetTickCount()-cache->second.tick<15000;
    bool duplicate=(g_contextInFlight==key);
    for (auto it=g_contextJobs.begin(); it!=g_contextJobs.end(); ++it) {
        if (!it->invoke && Lower(it->path.c_str())==key) {
            duplicate=true;
            if (priority) { ContextJob job=std::move(*it); g_contextJobs.erase(it); g_contextJobs.push_front(std::move(job)); }
            break;
        }
    }
    if (!cached && !duplicate) {
        int queued=0; for (const auto& job:g_contextJobs) if (!job.invoke) ++queued;
        if (queued>=12 && priority) {
            for (auto it=g_contextJobs.end(); it!=g_contextJobs.begin();) {
                --it; if (!it->invoke) { g_contextJobs.erase(it); --queued; break; }
            }
        }
        if (queued<12) {
            ContextJob job; job.path=path;
            if (priority) g_contextJobs.push_front(std::move(job)); else g_contextJobs.push_back(std::move(job));
        }
    }
    LeaveCriticalSection(&g_cs); SetEvent(g_contextWake);
}
static void QueueContextInvoke(const std::wstring& path, const std::wstring& label, const std::wstring& verb) {
    if (!g_contextWake || !g_contextWorker) { Wh_Log(L"[search-pane] shell worker unavailable"); return; }
    ContextJob job; job.invoke=true; job.path=path; job.label=label; job.verb=verb;
    EnterCriticalSection(&g_cs);
    g_contextCache.erase(Lower(path.c_str()));
    g_contextJobs.push_front(std::move(job));
    LeaveCriticalSection(&g_cs); SetEvent(g_contextWake);
}
static void ClearQueuedContextPrefetch() {
    if (!g_contextWorker) return;
    EnterCriticalSection(&g_cs);
    for (auto it=g_contextJobs.begin(); it!=g_contextJobs.end();) {
        if (!it->invoke) it=g_contextJobs.erase(it); else ++it;
    }
    LeaveCriticalSection(&g_cs);
}
static void PrefetchContextRow(int i) {
    if (i<0 || i >= (int)p_rows.size()) return;
    const Row& r=p_rows[i];
    if (r.action || r.setting || r.path.empty()) return;
    if (r.file && !(r.path.size()>4 && _wcsicmp(r.path.c_str()+r.path.size()-4,L".exe")==0)) return;
    QueueContextInspect(r.path,true);
}
static void PrefetchContextRows() {
    int queued=0;
    for (int i=0; i<(int)p_rows.size() && queued<6; ++i) {
        int top=RowTop(i)-p_scroll;
        if (top+RowHeight(i)<=0 || top>=ScrollViewport()) continue;
        const Row& r=p_rows[i];
        if (r.action || r.setting || r.path.empty()) continue;
        if (r.file && !(r.path.size()>4 && _wcsicmp(r.path.c_str()+r.path.size()-4,L".exe")==0)) continue;
        QueueContextInspect(r.path,false); ++queued;
    }
}
static DWORD WINAPI ContextWorker(LPVOID) {
    HRESULT co=CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);
    HANDLE handles[2]={g_contextQuit,g_contextWake};
    while (WaitForMultipleObjects(2,handles,FALSE,INFINITE)==WAIT_OBJECT_0+1) {
        for (;;) {
            ContextJob job; bool have=false;
            EnterCriticalSection(&g_cs);
            if (!g_contextJobs.empty()) {
                job=std::move(g_contextJobs.front()); g_contextJobs.pop_front(); have=true;
                if (!job.invoke) g_contextInFlight=Lower(job.path.c_str());
            }
            LeaveCriticalSection(&g_cs);
            if (!have || WaitForSingleObject(g_contextQuit,0)==WAIT_OBJECT_0) break;
            PIDLIST_ABSOLUTE pidl=NULL; IShellFolder* parent=NULL; PCUITEMID_CHILD child=NULL;
            IContextMenu* shell=NULL; HMENU menu=NULL;
            HRESULT hr=SUCCEEDED(co) ? SHParseDisplayName(job.path.c_str(),NULL,&pidl,0,NULL) : co;
            if (SUCCEEDED(hr)) hr=SHBindToParent(pidl,__uuidof(IShellFolder),(void**)&parent,&child);
            if (SUCCEEDED(hr)) hr=parent->GetUIObjectOf(NULL,1,&child,__uuidof(IContextMenu),NULL,(void**)&shell);
            if (SUCCEEDED(hr)) { menu=CreatePopupMenu(); if (!menu) hr=E_OUTOFMEMORY; }
            if (SUCCEEDED(hr)) hr=shell->QueryContextMenu(menu,0,1,0x7fff,CMF_NORMAL);
            std::vector<NativeCommand> commands;
            if (SUCCEEDED(hr) && shell && menu) ReadNativeCommands(menu,shell,commands);
            if (job.invoke) {
                bool invoked=false;
                for (const auto& item:commands) {
                    bool same=!job.verb.empty() && item.verb==job.verb;
                    if (!same && job.verb.empty()) same=Lower(item.label.c_str())==Lower(job.label.c_str());
                    if (!same) continue;
                    CMINVOKECOMMANDINFOEX ci={}; ci.cbSize=sizeof(ci); ci.fMask=CMIC_MASK_UNICODE;
                    ci.hwnd=NULL; ci.lpVerb=MAKEINTRESOURCEA(item.id-1); ci.lpVerbW=MAKEINTRESOURCEW(item.id-1); ci.nShow=SW_SHOWNORMAL;
                    hr=shell->InvokeCommand((LPCMINVOKECOMMANDINFO)&ci); invoked=true; break;
                }
                if (!invoked || FAILED(hr)) Wh_Log(L"[search-pane] requested shell command is unavailable or failed (0x%08lx)",(unsigned long)hr);
                EnterCriticalSection(&g_cs); g_contextCache.erase(Lower(job.path.c_str())); LeaveCriticalSection(&g_cs);
            } else {
                EnterCriticalSection(&g_cs);
                ContextCacheEntry entry; entry.tick=GetTickCount(); entry.commands.swap(commands);
                if (g_contextCache.size()>=128) g_contextCache.clear();
                g_contextCache[Lower(job.path.c_str())]=std::move(entry); g_contextInFlight.clear();
                LeaveCriticalSection(&g_cs);
            }
            if (menu) DestroyMenu(menu); if (shell) shell->Release(); if (parent) parent->Release(); CoTaskMemFree(pidl);
            if (job.invoke) QueueContextInspect(job.path,true);
        }
    }
    if (SUCCEEDED(co)) CoUninitialize();
    return 0;
}

//at least i'm not vibecoding😐

static void AddNativeChoice(const std::vector<NativeCommand>& entries,
                            const wchar_t* unpinLabel, const wchar_t* pinLabel,
                            const wchar_t* unpinVerb, const wchar_t* pinVerb) {
    NativeCommand c;
    if (FindNative(entries,unpinLabel,unpinVerb,NULL,c)) p_contextCommands.push_back({c.label,CONTEXT_SHELL,c.id,c.label,c.verb});
    else if (FindNative(entries,pinLabel,pinVerb,NULL,c)) p_contextCommands.push_back({c.label,CONTEXT_SHELL,c.id,c.label,c.verb});
}
static HRESULT PaintContextMenu() {
    if (!s_context) return S_FALSE;
    SurfaceDraw d; int w=S(CONTEXT_SURFACE_W),h=S(CONTEXT_SURFACE_H);
    HRESULT hr=d.Start(s_context,w,h,0,true);
    if (SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(42,42,42)));
        c_ctx->FillRectangle(D2D1::RectF(0,0,(float)p_contextW,(float)p_contextH),d.brush);
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->FillRectangle(D2D1::RectF((float)S(2),(float)S(2),(float)(p_contextW-S(2)),(float)(p_contextH-S(2))),d.brush);
        for (int i=0;i<(int)p_contextCommands.size();++i) {
            float y=(float)S(12+i*40);
            if (i==p_contextHover) {
                d.brush->SetColor(Col(RGB(220,220,220)));
                c_ctx->FillRectangle(D2D1::RectF((float)S(2),y,(float)(p_contextW-S(2)),y+S(40)),d.brush);
            }
            d.brush->SetColor(Col(RGB(0,0,0)));
            const std::wstring& text=p_contextCommands[i].label;
            c_ctx->DrawText(text.c_str(),(UINT32)text.size(),f_row,
                D2D1::RectF((float)S(20),y,(float)(p_contextW-S(12)),y+S(40)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
    }
    return d.Finish(hr);
}
static void FinishContextFade() {
    if(p_wnd) KillTimer(p_wnd,kContextFadeTimer);
    if(!contextFading)return;
    contextFading=false;
    if(c_context)c_context->SetContent(NULL);
    if(c_device){HRESULT hr=c_device->Commit();if(SUCCEEDED(hr))c_device->WaitForCommitCompletion();}
    ScheduleEditRestore();
}
static void CloseContextMenu() {
    if(!p_contextOpen)return;
    p_contextOpen=false;p_contextHover=-1;p_contextPointerDown=false;p_contextDownIndex=-1;
    contextFading=true;
    HRESULT hr=(c_device && e_context)?AnimateScalar(NULL,e_context,0,1,0,100,g_bzContentFade):E_FAIL;
    if(SUCCEEDED(hr))hr=c_device->Commit();
    if(FAILED(hr) || !SetTimer(p_wnd,kContextFadeTimer,120,NULL))FinishContextFade();
    p_contextCommands.clear();p_contextPath.clear();p_contextIsEdit=false;
    InvalidatePane();
    if(p_contextResultsPending){p_contextResultsPending=false;if(p_wnd)PostMessageW(p_wnd,kContextResultsMessage,0,0);}
}
static void CopyPathAsFile(const std::wstring& path) {
    size_t bytes=sizeof(DROPFILES)+(path.size()+2)*sizeof(wchar_t);
    HGLOBAL data=GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,bytes);
    if (!data) return;
    DROPFILES* drop=(DROPFILES*)GlobalLock(data);
    if (!drop) { GlobalFree(data); return; }
    drop->pFiles=sizeof(DROPFILES); drop->fWide=TRUE;
    memcpy((BYTE*)drop+sizeof(DROPFILES),path.c_str(),(path.size()+1)*sizeof(wchar_t)); GlobalUnlock(data);
    if (!OpenClipboard(p_wnd)) { GlobalFree(data); return; }
    if (!EmptyClipboard() || !SetClipboardData(CF_HDROP,data)) GlobalFree(data);
    CloseClipboard();
}
static void ExecuteContext(int index) {
    if (index<0 || index >= (int)p_contextCommands.size()) return;
    ContextCommand cmd=p_contextCommands[index]; std::wstring path=p_contextPath;
    CloseContextMenu();
    if (cmd.action==CONTEXT_SHELL) QueueContextInvoke(path,cmd.nativeLabel,cmd.nativeVerb);
    else if (cmd.action==CONTEXT_OPEN) Launch(path);
    else if (cmd.action==CONTEXT_APPS_SETTINGS) Launch(L"ms-settings:appsfeatures");
    else if (cmd.action==EDIT_UNDO) SendMessageW(p_edit,WM_UNDO,0,0);
    else if (cmd.action==EDIT_CUT) SendMessageW(p_edit,WM_CUT,0,0);
    else if (cmd.action==EDIT_COPY) SendMessageW(p_edit,WM_COPY,0,0);
    else if (cmd.action==EDIT_PASTE) SendMessageW(p_edit,WM_PASTE,0,0);
    else if (cmd.action==EDIT_DELETE) SendMessageW(p_edit,WM_CLEAR,0,0);
    else if (cmd.action==EDIT_SELECT_ALL) SendMessageW(p_edit,EM_SETSEL,0,-1);
    else if (cmd.action==CONTEXT_RUNAS) {
        HINSTANCE r=ShellExecuteW(p_wnd,L"runas",path.c_str(),NULL,NULL,SW_SHOWNORMAL);
        if ((INT_PTR)r<=32) Wh_Log(L"[search-pane] run as administrator failed: %d",(int)(INT_PTR)r);
    } else if (cmd.action==CONTEXT_LOCATION) {
        PIDLIST_ABSOLUTE pidl=NULL;
        if (SUCCEEDED(SHParseDisplayName(path.c_str(),NULL,&pidl,0,NULL))) { SHOpenFolderAndSelectItems(pidl,0,NULL,0); CoTaskMemFree(pidl); }
    } else if (cmd.action==CONTEXT_COPY) CopyPathAsFile(path);
}
static int ContextAt(int x,int y) {
    if (x<p_contextX+S(2) || x>=p_contextX+p_contextW-S(2)) return -1;
    int relative=y-p_contextY-S(12); if (relative<0) return -1;
    int i=relative/std::max(1,S(40));
    return i>=0 && i<(int)p_contextCommands.size() ? i : -1;
}
static void UpdateContextGeometry() {
    p_contextW=S(p_contextIsEdit ? 100 : 180);
    for (const auto& entry:p_contextCommands) {
        IDWriteTextLayout* layout=NULL;
        if (SUCCEEDED(c_write->CreateTextLayout(entry.label.c_str(),(UINT32)entry.label.size(),f_row,(float)S(240),(float)S(40),&layout))) {
            DWRITE_TEXT_METRICS m={}; if (SUCCEEDED(layout->GetMetrics(&m))) p_contextW=std::max(p_contextW,(int)(m.widthIncludingTrailingWhitespace+S(40)+0.5));
            layout->Release();
        }
    }
    p_contextW=std::min(p_contextW,S(CONTEXT_SURFACE_W));
    p_contextH=S(24+(int)p_contextCommands.size()*40);
    p_contextX=std::max(0,std::min(c_w-p_contextW,p_contextAnchorX));
    p_contextY=p_contextIsEdit ? p_contextRowTop-p_contextH+S(8) :
        ((p_contextRowTop>=p_contextH) ? p_contextRowTop-p_contextH : p_contextRowBottom);
    p_contextY=std::max(0,std::min(p_h-p_contextH,p_contextY));
}
static void BuildContextCommands(const std::vector<NativeCommand>& native) {
    p_contextCommands.clear();
    if (!p_contextIsFile) {
        AddNativeChoice(native,L"unpin from start",L"pin to start",L"startunpin",L"startpin");
        AddNativeChoice(native,L"unpin from taskbar",L"pin to taskbar",L"taskbarunpin",L"taskbarpin");
    }
    if (p_contextIsPc) {
        struct Pair { const wchar_t* label; const wchar_t* verb; };
        const Pair options[]={{L"manage",L"manage"},{L"properties",L"properties"},{L"map network drive",L"connect"},{L"disconnect network drive",L"disconnect"}};
        for (const auto& option:options) {
            NativeCommand c;
            if (FindNative(native,option.label,option.verb,NULL,c))
                p_contextCommands.push_back({c.label,CONTEXT_SHELL,c.id,c.label,c.verb});
        }
        if (p_contextCommands.empty()) p_contextCommands.push_back({L"Open",CONTEXT_OPEN,0});
    } else if (p_contextIsFile) {
        p_contextCommands.push_back({L"Open file location",CONTEXT_LOCATION,0});
        p_contextCommands.push_back({L"Copy",CONTEXT_COPY,0});
    } else if (p_contextIsModern) {
        //this boy launches the Installed apps page it does not uninstall anything (trust me)
        if (p_contextCommands.empty()) p_contextCommands.push_back({L"Open",CONTEXT_OPEN,0});
        p_contextCommands.push_back({L"Uninstall",CONTEXT_APPS_SETTINGS,0});
    } else {
        p_contextCommands.push_back({L"Open in new window",CONTEXT_OPEN,0});
        p_contextCommands.push_back({L"Run as administrator",CONTEXT_RUNAS,0});
        p_contextCommands.push_back({L"Open file location",CONTEXT_LOCATION,0});
    }
    UpdateContextGeometry();
}
static void StartContextAnimation();
static void ShowRowContextMenu(int i, POINT pt) {
    if (i<0 || i>=(int)p_rows.size() || p_rows[i].action || p_rows[i].setting || p_rows[i].path.empty() || p_state!=SHOWN) return;
    std::wstring path=p_rows[i].path; bool file=p_rows[i].file;
    if (file && path.size()>4 && _wcsicmp(path.c_str()+path.size()-4,L".exe")==0) file=false;
    bool modern=path.compare(0,17,L"shell:AppsFolder\\")==0;
    bool pc=_wcsicmp(path.c_str(),L"shell:MyComputerFolder")==0;
    unsigned long long revision=p_rowsRevision;
    CloseContextMenu(); CloseScopeMenu(); FinishContextFade(); CancelEditRestore();
    p_contextIsEdit=false; p_contextPath=path; p_contextIsFile=file; p_contextIsModern=modern; p_contextIsPc=pc;
    p_contextPointerDown=false;
    POINT local=pt; ScreenToClient(p_wnd,&local); p_contextAnchorX=local.x;
    p_contextRowTop=S(LIST_Y)+RowTop(i)-p_scroll; p_contextRowBottom=p_contextRowTop+RowHeight(i);
    std::vector<NativeCommand> native;
    if (!file && !CachedContext(path,native)) QueueContextInspect(path,true);
    BuildContextCommands(native);
    p_contextHover=-1; p_contextOpen=true; p_sel=i; p_hover=-1;
    MaskEditSurface();
    GfxRefresh();
    if (!p_contextOpen || p_rowsRevision!=revision || p_state!=SHOWN) return;
    MoveEditOffscreen();
    StartContextAnimation();
}
static void StartContextAnimation() {
    if (!c_device || !c_context || !s_context || !e_context || !p_contextOpen) return;
    HRESULT hr=c_context->SetContent(s_context);
    if (SUCCEEDED(hr)) hr=PaintContextMenu();
    if (SUCCEEDED(hr)) hr=c_context->SetOffsetX((float)p_contextX);
    IDCompositionAnimation *alpha=NULL,*offset=NULL;
    if (SUCCEEDED(hr)) hr=c_device->CreateAnimation(&alpha);
    if (SUCCEEDED(hr)) hr=alpha->AddCubic(0,0,12.5f,0,0);
    if (SUCCEEDED(hr)) hr=alpha->End(0.08,1);
    if (SUCCEEDED(hr)) hr=e_context->SetOpacity(alpha);
    if (SUCCEEDED(hr)) hr=c_device->CreateAnimation(&offset);
    if (SUCCEEDED(hr)) {
        const double dur=.25; const int steps=48;
        for (int k=0; SUCCEEDED(hr) && k<steps; ++k) {
            double t0=dur*k/steps,t1=dur*(k+1)/steps,u0=t0/dur,u1=t1/dur;
            double y0=p_contextY+S(10)*(1-u0)*(1-u0)*(1-u0), y1=p_contextY+S(10)*(1-u1)*(1-u1)*(1-u1);
            hr=offset->AddCubic(t0,(float)y0,(float)((y1-y0)/(t1-t0)),0,0);
        }
        if (SUCCEEDED(hr)) hr=offset->End(dur,(float)p_contextY);
        if (SUCCEEDED(hr)) hr=c_context->SetOffsetY(offset);
    }
    if (SUCCEEDED(hr)) hr=c_device->Commit();
    ComRelease(alpha); ComRelease(offset);
    if (FAILED(hr)) { Wh_Log(L"[search-pane] context flyout failed: 0x%08lx",(unsigned long)hr); CloseContextMenu(); return; }
}

static void ShowEditContextMenu(POINT pt) {
    if (p_state!=SHOWN || !p_edit || !c_device || !c_context || p_scopeOpen) return;
    CloseContextMenu(); FinishContextFade(); CancelEditRestore();
    DWORD start=0,end=0;
    SendMessageW(p_edit,EM_GETSEL,(WPARAM)&start,(LPARAM)&end);
    const int length=GetWindowTextLengthW(p_edit);
    p_contextIsEdit=true; p_contextPath.clear(); p_contextCommands.clear();
    if (start!=end) {
        p_contextCommands.push_back({L"Cut",EDIT_CUT,0});
        p_contextCommands.push_back({L"Copy",EDIT_COPY,0});
    }
    if (IsClipboardFormatAvailable(CF_UNICODETEXT) || IsClipboardFormatAvailable(CF_TEXT))
        p_contextCommands.push_back({L"Paste",EDIT_PASTE,0});
    if (SendMessageW(p_edit,EM_CANUNDO,0,0)) p_contextCommands.push_back({L"Undo",EDIT_UNDO,0});
    if (start!=end) p_contextCommands.push_back({L"Delete",EDIT_DELETE,0});
    if (length>0 && (start!=0 || end!=(DWORD)length)) p_contextCommands.push_back({L"Select All",EDIT_SELECT_ALL,0});
    if (p_contextCommands.empty()) { p_contextIsEdit=false; return; }
    POINT local=pt; ScreenToClient(p_wnd,&local);
    p_contextAnchorX=local.x; p_contextRowTop=local.y; p_contextRowBottom=local.y;
    p_contextHover=-1; p_contextPointerDown=false; p_contextDownIndex=-1;
    UpdateContextGeometry(); p_contextOpen=true;
    HideEditForFlyout(); MaskEditSurface();
    GfxRefresh();
    if (!p_contextOpen || p_state!=SHOWN) return;
    StartContextAnimation();
}

static int SettingsRowY(int i) { return i<4 ? S(120+50*i) : std::max(S(320),c_h-S(78)); }
static int SettingsRowAt(int x,int y) {
    if(x<0 || x>=S(PANEL_W)) return -1;
    for(int i=0;i<5;i++) if(y>=SettingsRowY(i) && y<SettingsRowY(i)+S(50)) return i;
    return -1;
}
static HRESULT PaintSettingsTitle() {
    return PaintText(s_settingsTitle,std::max(1,c_w-S(TITLE_X)),S(TITLE_H),L"Settings",f_title);
}
static COLORREF VolumeTrackColor(COLORREF panel) {
    double r=GetRValue(panel)/255.0, g=GetGValue(panel)/255.0, b=GetBValue(panel)/255.0;
    double high=std::max(r,std::max(g,b)), low=std::min(r,std::min(g,b)), delta=high-low;
    double newHigh=std::min(1.0,high+77.0/255.0);
    double saturation=high>0 ? delta/high : 0.0;
    double newLow=newHigh*(1.0-saturation*.875);
    auto convert=[&](double c)->int {
        double p=delta>1e-9 ? (c-low)/delta : 0.0;
        return (int)std::lround(255.0*(newLow+p*(newHigh-newLow)));
    };
    return RGB(convert(r),convert(g),convert(b));
}

//some icons
static const char kSettingsNetworkIcon[] =
    "iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAAlElEQVR42u1W0Q7AEBBzi///Bvel9TIJG8bYybbrk7iguaoy"
    "5u+gMACApEBEIgywo3V+NrbWQzEPLul0OJCIiuOcREO6R/LaO4tG5K5KsALLCdgl1ssRkLBcSQKu1FmMCQBX8urTj57Y65fb"
    "X22oBJSA7U2vL3SAmztQC6e4OyMhppfwHQQOSXkKlKufb48N2SgUwvCqadguYqQWogAAAABJRU5ErkJggg=="
;
static const char kSettingsBrightnessUnavailableIcon[] =
    "iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAB20lEQVR42t1Xq3LDQAxcZQwMDR2WwkJ/gmFgAssaGFjYD+gn"
    "BCasMIWB/gTDwJrFMDBMJfJUo97F58ekaW/GM+fHSXvalXQm9BzM/ADgWW53RPTZx84E/Ufqmf8DAMwcB6ydeuboYpMcH2YA"
    "FgAKIipaNPBt6IoGmDkHkAP4IKLSC0BQvqpHNYA9EdU9hZoCWBqK3ojo4qRAXhSG2+UAnVjnhXbu1ICEvVYR2A4AsNW2XJRS"
    "S+i2FrFoJAMwM8sqAKXlWGhd+aikDnwmAJ4CUq4G8E5E5xC71MH5GkAciPcCYBMCIhTA2uz8LGJtHCSSZomOBBFt2mxHAc4z"
    "47wEcHBo4whgLvoAgJSZM6uJPqU4Mzv/4Vyl8EFFxa51R0Aq2kx2OZVqpava7FoeWxDMXEgltWub6rkAcBKxVpFqqSHjPMI3"
    "iVyPQ7vhKCMCsJPwpwFdLQmwmQTUiYaCOhK+r51mKsVlzsxHnw6k6uVmre2Ym65ZUJrdzV29XZ7NTQTKuy9Ef6MU37wZ/Xo7"
    "VpzXLhAdotY4T32amHgOkKk6kq0G1JmVtiW2/QAceVwD2A8AsFdHsqaOxPd7LO/I74vK+9acZ+bYpaUhzejkmXtb9dj/hrVn"
    "frOf02oMAF/Q5vQnV2zbhwAAAABJRU5ErkJggg=="
;
static const char kSettingsNotificationsIcon[] =
    "iVBORw0KGgoAAAANSUhEUgAAACIAAAAgCAYAAAB3j6rJAAAAWUlEQVR42u2UMQ7AMAgDcdX/vyF5qbNWXTpEKhDdbUxY5kQE"
    "AHTF9vD/jHcO2XZGAZL0nK8qlykT5P6qbNM/928kS94zHdlpE0f4IzjS1pFSQWbC3hkAcAoLrDWULi+U3vMAAAAASUVORK5C"
    "YII="
;

static const char kBrightActiveIcon[] =
    "iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAABOUlEQVR42s1X7RGDIAwNvQ7ACN2gjkA3cRQ26QgdwW6gTuAI"
    "7Qavf9KWUqIgnPjuOHMi8PJBEolWAoDBF2btPgdaj0aQNyNwFuR8AgB0aQtE7kkEoGW/2ogY+IyFby3v2S6yxC96AE1GoDa8"
    "hwtNkWw/JDII+Ifb1IV9tO9ki/bJijim00KMdPhHF/KxQ6KhHAA4BUwaQg/gRCXBhz8Qj0dREgHNJ3bF+xq2/K5I8Ep54Y2r"
    "EBua51y0JQh0nuZ6IepdS3SxVc0CuPFi480naeRbLHDWxGdZAIYCAWRmMqOJVGiOwA8OVBlHIrpwNTv7VU0p9fSUiLlaS98M"
    "PEZ+Vg7C3V/D6oloF6l482JUvRxXbUiqtmR7aUrrteWJ2k0pbpI0zylGgyAHoZR6liYwCvJmP6f3FAtIeAHVgxt9oBoKsAAA"
    "AABJRU5ErkJggg=="
;
static const char kBrightDarkIcon[] =
    "iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAACG0lEQVR42t1XwXXCMAz94XGHTgBnX+INCBOUDWo2YAPCBmzQ"
    "dAM2aNggXHSGCaAb9CLeU1Ubmzi91O/lvUSJJVn60lcK9FzGmArAJz8uiajto2eE/ssG7v+BA8aY6dAOhHSOPB86AFdjTB3R"
    "uQGw5GsTMV6zTqffFR4vr0J0AuCIqOsJVAugAVAK8QsR3bwR4Bc7ISoBHDJwoo3vpHFvCoio5pPfI2AzHKikLtb9Y40DGx17"
    "X2mPOY8OwELtOQJoiKiREeV+0fIePMRAJJ9zTkcZ+fQEYEVE5xS9xRPGOwCTRH+/ANgUJ1Ib0UEZvwBYizJcs+y+JqngLRJO"
    "7wC8C9EHgI0HG1MAewBvQryWmOgbAadO/su4KOGNioSLKR8zSisuN8uNRzKbRHvtM65QX4uILTwM2jCeOgDtWFBqSv9OQXbs"
    "mxlfrwC2OWw4yBoziq24dEilaJ6gc57QJ+4p6FKqoBW5vHB93x6krOMQA8CRiKrcKmhU/vY+bhdlOAvszeqEnWrBFwC1ANyc"
    "n6XxExHZFAykrJVqxTPVnHyteDXYTMg93QpqjYHMZpERTzIHH+CeoWOBjTY0WRWRnJ98M8ETFH43XoYwMQoMkKUYybqMPtNK"
    "Xb5Bd+TxeKuHiwwHnMLNVpdw8YB+d74ZThGLBGobGcu3Pnou+h7NGHMWdR+teWPM1IelHDLqAvdBqh763/ApB/7i57QdwoFv"
    "a4PmyOV3gz0AAAAASUVORK5CYII="
;

static const char kDevIcon0[]=
    "iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAABAUlEQVR42u2XwQ2CQBBFH8a7lkAHWgJWoCVYAnaiFUAHYgWW"
    "oFagJWgF42VISEQDsiurzk/mRLJ5+bN/dkBEMmknnlQqIldxo6w8NxIRoZ2iF99iYA3M6a4IcA5YKgEyBXYKGNGvHlgGBK6f"
    "BzzrfQsWMAb2QAGMQ27xHLgAqWvArimuG1EnYAkcQ03xBDjowB6H6GBVN3WzCHUOjoCtBinuMyTeNPR8ftsWf9TBjba1CM3B"
    "LmPGq4M3YAVMXcG5dHCnrl1De+ouwAxY+ICzhfUvF1ZpUE2U6DIrLcu7g+VgfvvtrQPMHcGlOv9c/BPn1RRbSAzQAA3QAA3Q"
    "AA3wewHv8LTrih4+0s4AAAAASUVORK5CYII="
;
static const char kDevIcon1[]=
    "iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAAq0lEQVR42u1YsQ3DMAyjghySE3pCc0lfSz7pJ+4LuYBdPAQZ"
    "jDiAXRYhAUOLBoKiBFlBEhWoSi4gziYOEIc8wbFBmWgFOzeMPdhUbXvQHrQH7UExBaM3wb9Yt54AUvaU0ksAHkEyAZhEBfwM"
    "O3ILgDlHFUx7D64A3jlKdvHrECUQrPzWecxcHNStBjRvo6AvCyWCmzC/LXw8usO6ZYI95+D8i2XBJTZBEyzgC3u5SN3Th7xq"
    "AAAAAElFTkSuQmCC"
;
static const char kDevIcon2[]=
    "iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAA5ElEQVR42u2XzQ3CMAyFXxD3doRuAGzCCB2BjWCEbsAIpBN0"
    "hWzwuFCJA2r+nFCon2QpFyefbMdxDEkEygI4oK5GEwFIfEE7rFz7RD9TmIs/E0EFVEAF3FIfNBrBQED76uQSZnMBPw0L0kNB"
    "SmkwpAZza46brcG/GLeqpVxTnPsnqZlioylWwMg2w7VGcJS8hSWGBa3BHMAOgBOcBx2AVhLwCqARDEAD4Jb3gpOzXVhO57dz"
    "omxedCSd55BpYaPJ4+tItjmA94Ao9Asb9QH+QwqgIXkE8Kh0KU+xHyntgwqogB49ARP76Zm/LsTpAAAAAElFTkSuQmCC"
;
static const char kProjIcon0[]=
    "iVBORw0KGgoAAAANSUhEUgAAAFoAAAA8CAYAAADmBa1FAAAB1klEQVR42u2bMW7CMBiFPyqGjqEnqHqDngD1BGRkpDfoDUjF"
    "nivQkY2Wk3ACFE5Qxm7pgCtVbVKgxjG235O8BAl+fXp6v3879Oq6RnKvKyEQaIGWBFqgBVrqRP1A6rwGxsBtQGwrYAF8hOTo"
    "0CBj6h2HFh2hQf5Vdz/A4osQa1Qz1K5DoCWBFmiBFgL/oAug9rSKlEBPPdY1jQ30MQNLr+Oa6tSiQxJogZYEOk3QA2ACvALv"
    "sTbAU3cd5wZcGshJqUvQOTAHMkWHOxXAMlXIXYEuYpz0Li068gOQt8bpK4G2a3zzls92wMw0RjnaUmVLJu+AB2CtjD7fPlmQ"
    "HYMetTyfpQjZJei8pfGVJCpXoIcNz5Ypb+9cgW5qgquUQbvadfSQOh1YXE2aUUZH1zfgTaoCNXJ1DOhnjwX+/O1FgLArU/c+"
    "S/WHTr/RkePv5ZmvNYkJdJOjB8AG/2fHO+A+4Hw+6OhLuQXJgJdYoyP/45zCh4axRMj36LiUyGiKkDv2t+VRONomMrbAjZkI"
    "29baIkLmsUSHbWQ8HeG4R4vvH9F8IhhUdNhGxtsJEAr+f1EbdIT0jdMyS7d1MfVkptYyVEdrbPM4GUoCLdCSQAu0QEsCLdBS"
    "uz4Bp+Wo/sLHRs8AAAAASUVORK5CYII="
;
static const char kProjIcon1[]=
    "iVBORw0KGgoAAAANSUhEUgAAAFoAAAA8CAYAAADmBa1FAAACh0lEQVR42u2b21GDUBRFFw7/YAd0oB0YKxA70ArUCsQKtANj"
    "BSYVhA7UCqQErQA/cjLjOCFcXveBZ88w44/Dzcp2nwcY1XWNanodKQIFraBVClpBK2iVglbQ9pUCG6AO6NrIuQGIAhlYNsAi"
    "QCOXwHlIoEMeXyOAONSDh2YMLYZaDBW0SkH7q1gR9NYpkANnQCZXpKDHUQbcAhfy8yjRUTicqgoPAT8Dn8BNV8htA4vrISFq"
    "OIvtProA7jueue4zsNj+YLVHLl4BJ1oMpy10JZBoezedroC3MSGbZrSr6HCR0acCeWhd6ZXR/6l1K3v8XgWsgXcfMzqVZj9n"
    "u2dOcL+VW3WMiyXwYvrlxA4AP0oO+qSiQ3fxIUNLJ/fbzOhcXJAY5putjM5kEDF18R3w1aFFjWx2HQXwOnYlH0n3HSBfG0B2"
    "5mjTycqFo03dvIPcZ+iy0nXkLZB3FXvlyM23hpl853MfnQrIfXHxLU5/ctxHf9K+IDrv0fZZdfTjAciLtr7T0pidGURGOcbN"
    "piqGaUML5wvkXay16cX3XUd+oDD6ABm2T0baJr4yRNBVQya7HLkPaT3mzaYCvZj64BZAj/qXN1UxTBp2CT7J6m4lnsOHCEEh"
    "rklDe+ExA6ojww9m89qnMlAjl9IEHCyGDw4P+PfelwHCLuXcrSO4ykJ7l+P+XxOu5gR6n6NTmpdBNvUt+4hqro5e4seCPmH7"
    "GtYsoyNn+wKfL1rMJUJ+R4cvkbEvQjJ6PkLy0dFDIqMCjmUibLo+BkTIci7RMTQyTJ4MD4mAC8z2x15Hx9DIWHeAUGD+1HlW"
    "ERKL05KBbrMx9SRy1qe59NEqi5OhSkEraJWCVtAKWqWgg9QPyVseJbji2D4AAAAASUVORK5CYII="
;
static const char kProjIcon2[]=
    "iVBORw0KGgoAAAANSUhEUgAAAFoAAAA8CAYAAADmBa1FAAACsUlEQVR42u2b3XHaQBSFP3l4R+kAd5BUEFGBlQrsVJC4gsgV"
    "2KkAXEFCBeAKAhVEHSSuYPPAOsM4+lkk7Up3c8/MzpgZsO5+HM7eXUFijEHlXxeKQEEraJWCVtAKWqWgFXR4pcAWMILG1tYN"
    "QCJkw7IFMoFG3gFLSaAlb18TgJnUwqUZQxdDXQwVtEpBT1czwbUboLTjCfgO7Ce7ggts75KGlq8ENsCD/Xsy9TZFRzHirqro"
    "OMEF8An4Cazs40k7OgV+TahfdnV0le56vHGDOdoFdDJSkUOBBjgAecA4cQZdN2GpoAGeOZ6X7McA/T+1d3PgB3Azta4jNkef"
    "6p1nZ0fl6I/A1465uwvdkYzl6NQuTrnNzXmFU9scfaoMuD4zFg7A22B9vzGmbryIAUdqjFmZajVd1zjWkxlj9sZdxcDzq603"
    "pKNzYG3d29Q3d3H060/L/RnuvvTQ9o2W0QXwrQHykPpt83vt+PwvsWR04TiZoRx9qpWjs4d2dXBH5y2QS9s5LD1d/9Yuem36"
    "LNnRqQU5r9mlFfaUrWsf7aqM4110Wt7wS6mOvm+AnNVA9qGdQ14vPLZ6+ASd1mRjyPOGUz06xpw40HnDwhga8our2xa797GA"
    "LgPGRZU2DvEhDnTWYaK+tR8TtK+uo+qfLu1H2PW1Q3UdY+ifen3dBZcAI6gkft1A2hceF0B54TixkKOua5Cov91OE+i7EQt8"
    "fe0PAmHvbN2ti6EqQHuXM/5PE25iAl3l6JT6w6CQerbnD2Wsjl5PADK2hlWs0ZEDVxOqL4slQk6jYyqRURUhC463qKJwdJ/I"
    "KIE3dkdYNw49ImQdS3T0jYxbB8f1iYArPJ8Xh4iOvpGxOQNCQfe7zqIjZGadNu/pthC7nrmt9SGWPloVcGeoUtAKWqWgFbSC"
    "VilokfoDJGxtmuZUjdsAAAAASUVORK5CYII="
;
static const char kProjIcon3[]=
    "iVBORw0KGgoAAAANSUhEUgAAAFoAAAA8CAYAAADmBa1FAAACEklEQVR42u2bIVfCUBiGn3kING1WIiSJNrDZgKQRo01/gfwM"
    "m9JsQtPEok1M0iQaibYZ3BECymV3Y/vgfc/ZOYR7trtn33nv9467IIoipOy1JwQCLdCSQAu0QEsCLdCb1wEwAiJDxyieNwCB"
    "kcAyApoGCzkETiyBthxfA4CS1YlbKwwthloMBVoS6OKqJASJVQfaQAOoxEcg0OmoAlwBrfh3KhXdzDEkhPFRJMA3QDcLj84z"
    "iRUpBfaADx/IrtbRy+HGilLFA+BIi2G2C10I7Ku9y05d4DVNyAK9vJLv1Edn78lJOp0pMATGAu2mwZp2cQ/0XR+OQM87Hdfu"
    "4i0OLWtVvzx6HkZcq7iZxGJU0etBvlDXkbyau1lDFugfr3Xx5Gv10X5qOT6MmUD7hZOKg2WEaVxsl0G3Hcb0FcH91XBIfKFA"
    "p9Nx/KdhmhcT6L81TvNiuxxYNrrjSRF8Q7JY0dY2PFaAaRH/M1ymELvbdqerrCPMeYKL6lCs7Qeu99D5XRD05Wy+Hl0DznKe"
    "2yDtFitPLbOOMm4vW7LWKQvfgGwj6HYMO2+VcXsfYRJ0DagWrDWqbxvooljGMgspWwe92HWce1TzDLgFvv4ZcwkcJjz/BHjY"
    "hor2tYznFZABHj3OX43naBq0r2VMgHeHcZ+eoaNl2UKCKIqOYx+0oCfgxbpHSxvuoyWBFmhJoAVaoCWBNqtvbq6FNzPbdMIA"
    "AAAASUVORK5CYII="
;

static ID2D1Bitmap* DecodeSettingsIcon(const char* base64) {
    if(!c_wic || !c_ctx) return NULL;
    DWORD size=0;
    if(!CryptStringToBinaryA(base64,0,CRYPT_STRING_BASE64,NULL,&size,NULL,NULL) || !size) return NULL;
    std::vector<BYTE> bytes(size);
    if(!CryptStringToBinaryA(base64,0,CRYPT_STRING_BASE64,bytes.data(),&size,NULL,NULL)) return NULL;
    IStream* stream=SHCreateMemStream(bytes.data(),size);
    if(!stream) return NULL;
    IWICBitmapDecoder* decoder=NULL; IWICBitmapFrameDecode* frame=NULL; IWICFormatConverter* converter=NULL;
    ID2D1Bitmap* bitmap=NULL;
    HRESULT hr=c_wic->CreateDecoderFromStream(stream,NULL,WICDecodeMetadataCacheOnLoad,&decoder);
    if(SUCCEEDED(hr)) hr=decoder->GetFrame(0,&frame);
    if(SUCCEEDED(hr)) hr=c_wic->CreateFormatConverter(&converter);
    if(SUCCEEDED(hr)) hr=converter->Initialize(frame,GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,NULL,0,WICBitmapPaletteTypeCustom);
    if(SUCCEEDED(hr)) hr=c_ctx->CreateBitmapFromWicBitmap(converter,NULL,&bitmap);
    ComRelease(converter); ComRelease(frame); ComRelease(decoder); stream->Release();
    if(FAILED(hr)) Wh_Log(L"[unified] settings icon decode failed 0x%08lx",(unsigned long)hr);
    return bitmap;
}
static void LoadSettingsIcons() {
    b_settingsNetwork=DecodeSettingsIcon(kSettingsNetworkIcon);
    b_settingsBrightness=DecodeSettingsIcon(kSettingsBrightnessUnavailableIcon);
    b_settingsNotifications=DecodeSettingsIcon(kSettingsNotificationsIcon);
    b_brightActive=DecodeSettingsIcon(kBrightActiveIcon);
    b_brightDark=DecodeSettingsIcon(kBrightDarkIcon);
    const char* di[]={kDevIcon0,kDevIcon1,kDevIcon2};
    const char* pi[]={kProjIcon0,kProjIcon1,kProjIcon2,kProjIcon3};
    for(int i=0;i<3;i++) b_devices[i]=DecodeSettingsIcon(di[i]);
    for(int i=0;i<4;i++) b_projection[i]=DecodeSettingsIcon(pi[i]);
}

static std::wstring BrightMonitorHardwareId(HMONITOR mon) {
    MONITORINFOEXW mi={}; mi.cbSize=sizeof(mi);
    if(!GetMonitorInfoW(mon,&mi)) return L"";
    DISPLAY_DEVICEW dd={}; dd.cb=sizeof(dd);
    if(!EnumDisplayDevicesW(mi.szDevice,0,&dd,0)) return L"";
    std::wstring id=dd.DeviceID; size_t a=id.find(L'\\');
    if(a==std::wstring::npos) return L"";
    size_t b=id.find(L'\\',a+1);
    std::wstring model=id.substr(a+1,b==std::wstring::npos ? b : b-a-1);
    if(model.empty()) return L"";
    return model;
}
static int BrightAttachedModelCount(const std::wstring& model) {
    int count=0;
    for(DWORD i=0;;i++) {
        DISPLAY_DEVICEW adapter={};adapter.cb=sizeof(adapter);
        if(!EnumDisplayDevicesW(NULL,i,&adapter,0)) break;
        if(!(adapter.StateFlags & DISPLAY_DEVICE_ATTACHED_TO_DESKTOP)) continue;
        for(DWORD j=0;;j++) {
            DISPLAY_DEVICEW monitor={};monitor.cb=sizeof(monitor);
            if(!EnumDisplayDevicesW(adapter.DeviceName,j,&monitor,0)) break;
            std::wstring id=monitor.DeviceID;size_t a=id.find(L'\\');
            if(a==std::wstring::npos) continue;size_t b=id.find(L'\\',a+1);
            std::wstring part=id.substr(a+1,b==std::wstring::npos ? b : b-a-1);
            if(_wcsicmp(part.c_str(),model.c_str())==0) count++;
        }
    }
    return count;
}
static std::wstring WmiString(IWbemClassObject* obj,PCWSTR name) {
    VARIANT v;VariantInit(&v);std::wstring s;
    if(SUCCEEDED(obj->Get(name,0,&v,NULL,NULL)) && v.vt==VT_BSTR && v.bstrVal) s=v.bstrVal;
    VariantClear(&v);return s;
}
static int WmiInt(IWbemClassObject* obj,PCWSTR name,int fallback=-1) {
    VARIANT v;VariantInit(&v);int n=fallback;
    if(SUCCEEDED(obj->Get(name,0,&v,NULL,NULL))) {
        if(v.vt==VT_I4 || v.vt==VT_INT) n=v.lVal;
        else if(v.vt==VT_UI1) n=v.bVal;
        else if(v.vt==VT_BOOL) n=v.boolVal!=VARIANT_FALSE;
        else if(v.vt==VT_UI4) n=(int)v.ulVal;
    }
    VariantClear(&v);return n;
}
static bool WmiInstanceModel(const std::wstring& instance,const std::wstring& model) {
    size_t a=instance.find(L'\\'); if(a==std::wstring::npos) return false;
    size_t b=instance.find(L'\\',a+1); if(b==std::wstring::npos) return false;
    return _wcsicmp(instance.substr(a+1,b-a-1).c_str(),model.c_str())==0;
}
//fuck why it's keep crashing
static IWbemServices* BrightWmiConnect() {
    IWbemLocator* loc=NULL;IWbemServices* svc=NULL;
    HRESULT hr=CoCreateInstance(CLSID_WbemLocator,NULL,CLSCTX_INPROC_SERVER,IID_IWbemLocator,(void**)&loc);
    BSTR ns=SysAllocString(L"ROOT\\WMI");
    if(SUCCEEDED(hr) && loc && ns) hr=loc->ConnectServer(ns,NULL,NULL,NULL,0,NULL,NULL,&svc);
    else if(!ns) hr=E_OUTOFMEMORY;
    if(ns) SysFreeString(ns); ComRelease(loc);
    if(SUCCEEDED(hr) && svc) hr=CoSetProxyBlanket(svc,RPC_C_AUTHN_WINNT,RPC_C_AUTHN_NONE,NULL,RPC_C_AUTHN_LEVEL_CALL,RPC_C_IMP_LEVEL_IMPERSONATE,NULL,EOAC_NONE);
    if(FAILED(hr)) {ComRelease(svc);return NULL;} return svc;
}
static IEnumWbemClassObject* BrightWmiQuery(IWbemServices* svc,PCWSTR query) {
    BSTR lang=SysAllocString(L"WQL"), q=SysAllocString(query);IEnumWbemClassObject* en=NULL;
    HRESULT hr=(lang && q)?svc->ExecQuery(lang,q,WBEM_FLAG_FORWARD_ONLY|WBEM_FLAG_RETURN_IMMEDIATELY,NULL,&en):E_OUTOFMEMORY;
    if(lang)SysFreeString(lang);if(q)SysFreeString(q);
    if(FAILED(hr)) ComRelease(en);return en;
}
static bool BrightWmiResolve(IWbemServices* svc,HMONITOR mon,std::wstring& instance,int& level) {
    std::wstring model=BrightMonitorHardwareId(mon); if(model.empty() || BrightAttachedModelCount(model)!=1) return false;
    IEnumWbemClassObject* en=BrightWmiQuery(svc,L"SELECT InstanceName, Active, CurrentBrightness FROM WmiMonitorBrightness");
    if(!en) return false;
    int count=0; bool complete=true;
    for(;;) {IWbemClassObject* obj=NULL;ULONG got=0;HRESULT hr=en->Next(3000,1,&obj,&got);
        if(FAILED(hr) || (hr==WBEM_S_TIMEDOUT && !got)) {complete=false;break;}
        if(!got || !obj) break;
        std::wstring name=WmiString(obj,L"InstanceName");int cur=WmiInt(obj,L"CurrentBrightness");
        if(WmiInt(obj,L"Active",0) && cur>=0 && cur<=100 && WmiInstanceModel(name,model)) {instance=name;level=cur;count++;}
        obj->Release();
    }
    en->Release();return complete && count==1;
}
//gg i fixed it
static bool BrightWmiSet(IWbemServices* svc,const std::wstring& instance,int level) {
    BSTR clsname=SysAllocString(L"WmiMonitorBrightnessMethods"),method=SysAllocString(L"WmiSetBrightness");
    IWbemClassObject *cls=NULL,*sig=NULL;IEnumWbemClassObject* en=NULL;bool ok=false;
    HRESULT hr=clsname&&method ? svc->GetObject(clsname,0,NULL,&cls,NULL):E_OUTOFMEMORY;
    if(SUCCEEDED(hr) && cls) hr=cls->GetMethod(method,0,&sig,NULL);
    if(SUCCEEDED(hr) && sig) hr=svc->CreateInstanceEnum(clsname,WBEM_FLAG_FORWARD_ONLY|WBEM_FLAG_RETURN_IMMEDIATELY,NULL,&en);
    if(SUCCEEDED(hr) && en) for(;;) {
        IWbemClassObject* obj=NULL;ULONG got=0;hr=en->Next(3000,1,&obj,&got);if(FAILED(hr)||!got||!obj) break;
        std::wstring name=WmiString(obj,L"InstanceName"),path=WmiString(obj,L"__PATH");
        if(_wcsicmp(name.c_str(),instance.c_str())==0 && WmiInt(obj,L"Active",0) && !path.empty()) {
            IWbemClassObject *args=NULL,*out=NULL;hr=sig->SpawnInstance(0,&args);
            if(SUCCEEDED(hr) && args) {
                VARIANT v;VariantInit(&v);v.vt=VT_I4;v.lVal=1;hr=args->Put(L"Timeout",0,&v,0);
                v.lVal=level;if(SUCCEEDED(hr)) hr=args->Put(L"Brightness",0,&v,0);
                BSTR p=SysAllocString(path.c_str());
                if(SUCCEEDED(hr) && p) hr=svc->ExecMethod(p,method,0,NULL,args,&out,NULL);
                else if(!p) hr=E_OUTOFMEMORY;
                if(p)SysFreeString(p);
                int ret=out ? WmiInt(out,L"ReturnValue",-1) : -1;
                ok=SUCCEEDED(hr) && (ret==-1 || ret==0);
                Wh_Log(L"[brightness] WmiSetBrightness hr=0x%08lx return=%d output=%d",(unsigned long)hr,ret,out?1:0);
                ComRelease(out);ComRelease(args);
            }
            obj->Release();break;
        }
        obj->Release();
    }
    ComRelease(en);ComRelease(sig);ComRelease(cls);if(clsname)SysFreeString(clsname);if(method)SysFreeString(method);
    return ok;
}
static bool BrightDdc(HMONITOR mon,bool set,int value,int& result) {
    DWORD n=0;if(!mon || !GetNumberOfPhysicalMonitorsFromHMONITOR(mon,&n) || n!=1) return false;
    std::vector<PHYSICAL_MONITOR> p(n);
    if(!GetPhysicalMonitorsFromHMONITOR(mon,n,p.data())) return false;
    DWORD mn=0,cur=0,mx=0;bool ok=GetMonitorBrightness(p[0].hPhysicalMonitor,&mn,&cur,&mx) && mx>mn;
    if(ok && set) {
        DWORD newValue=mn+(DWORD)(((unsigned long long)(mx-mn)*std::max(0,std::min(100,value))+50)/100);
        ok=SetMonitorBrightness(p[0].hPhysicalMonitor,newValue)!=FALSE;
        if(ok) cur=newValue;
    }
    if(ok) result=(int)(((unsigned long long)(cur<=mn?0:std::min(cur,mx)-mn)*100+(mx-mn)/2)/(mx-mn));
    DestroyPhysicalMonitors(n,p.data());return ok;
}
static DWORD WINAPI BrightWorker(LPVOID) {
    HRESULT co=CoInitializeEx(NULL,COINIT_MULTITHREADED);bool initialized=SUCCEEDED(co);
    HANDLE handles[]={brightQuit,brightWake};
    while(WaitForMultipleObjects(2,handles,FALSE,INFINITE)==WAIT_OBJECT_0+1) {
        EnterCriticalSection(&g_cs);
        bool set=brightSetPending, work=brightSetPending || brightReadPending;
        int value=brightWorkValue;
        HMONITOR mon=set ? brightSetTarget : brightReadTarget;
        unsigned seq=set ? brightSetSeq : brightReadSeq;
        if(set) brightSetPending=false; else brightReadPending=false;
        bool more=brightSetPending || brightReadPending;
        LeaveCriticalSection(&g_cs);
        if(more) SetEvent(brightWake);
        if(!work) continue;
        int level=-1;bool ok=false;std::wstring instance;
        IWbemServices* svc=initialized?BrightWmiConnect():NULL;
        if(svc && BrightWmiResolve(svc,mon,instance,level)) {
            ok=!set || BrightWmiSet(svc,instance,value);
            if(ok && set) level=value;
            Wh_Log(L"[brightness] WMI %s result=%d level=%d",set ? L"set" : L"read",ok?1:0,level);
        } else {
            ok=BrightDdc(mon,set,value,level);
            Wh_Log(L"[brightness] DDC %s result=%d level=%d",set ? L"set" : L"read",ok?1:0,level);
        }
        ComRelease(svc);
        if(!ok) {
            level=set ? -2 : -1;
            Wh_Log(L"[brightness] read/set unsupported or failed (set=%d)",set?1:0);
        }
        HWND h=p_wnd;if(h)PostMessageW(h,kBrightResult,(WPARAM)seq,(LPARAM)level);
    }
    if(initialized) CoUninitialize();return 0;
}
static bool BrightStart() {
    brightWake=CreateEventW(NULL,FALSE,FALSE,NULL);brightQuit=CreateEventW(NULL,TRUE,FALSE,NULL);
    if(brightWake && brightQuit) brightThread=CreateThread(NULL,0,BrightWorker,NULL,0,NULL);
    if(!brightThread) {if(brightWake)CloseHandle(brightWake);if(brightQuit)CloseHandle(brightQuit);brightWake=brightQuit=NULL;return false;}
    return true;
}
static void BrightStop() {
    if(brightQuit)SetEvent(brightQuit);
    if(brightThread) {WaitForSingleObject(brightThread,INFINITE);CloseHandle(brightThread);brightThread=NULL;}
    if(brightWake){CloseHandle(brightWake);brightWake=NULL;}if(brightQuit){CloseHandle(brightQuit);brightQuit=NULL;}
}
static void QueueBrightness(bool set,int value) {
    if(!brightThread || !p_wnd) return;
    EnterCriticalSection(&g_cs);
    HMONITOR target=MonitorFromWindow(p_wnd,MONITOR_DEFAULTTONEAREST);
    unsigned seq=++brightSeq;
    if(set) {brightSetTarget=target;brightSetPending=true;brightWorkValue=std::max(0,std::min(100,value));brightSetSeq=seq;}
    else {brightReadTarget=target;brightReadPending=true;brightReadSeq=seq;}
    LeaveCriticalSection(&g_cs);SetEvent(brightWake);
}

struct QuietHoursSettings : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetSelected(PWSTR*)=0;
    virtual HRESULT STDMETHODCALLTYPE SetSelected(PCWSTR)=0;
};
static const GUID kQuietClsid={0xf53321fa,0x34f8,0x4b7f,{0xb9,0xa3,0x36,0x18,0x77,0xcb,0x94,0xcf}};
static const GUID kQuietIid={0x6bff4732,0x81ec,0x4ffb,{0xae,0x67,0xb6,0xc1,0xbc,0x29,0x63,0x1f}};
static const wchar_t kQuietOff[]=L"Microsoft.QuietHoursProfile.Unrestricted";
static const wchar_t kQuietOn[]=L"Microsoft.QuietHoursProfile.PriorityOnly";
typedef LONG (NTAPI *QueryQuietWnf)(const ULONGLONG*,const void*,const void*,ULONG*,void*,ULONG*);
static QueryQuietWnf notifyQuery=NULL;
static bool NotifySnapshot(QuietHoursSettings* q, std::wstring& profile, ULONG& active, ULONG& stamp) {
    if(!q || !notifyQuery) return false;
    PWSTR s=NULL;HRESULT hr=q->GetSelected(&s);
    if(FAILED(hr) || !s) {if(s)CoTaskMemFree(s);return false;}
    profile=s;CoTaskMemFree(s);
    const ULONGLONG name=0x0D83063EA3BF1C75ULL;ULONG size=sizeof(active);active=0;stamp=0;
    LONG st=notifyQuery(&name,NULL,NULL,&stamp,&active,&size);
    return st>=0 && size==sizeof(active) && active<=2;
}
static void NotifyUi(int kind, int value) {
    HWND h=p_wnd;if(h && IsWindow(h))PostMessageW(h,kNotifyResult,(WPARAM)kind,(LPARAM)value);
}
static bool NotifyOwnUnchanged(QuietHoursSettings* q, ULONG savedStamp) {
    std::wstring profile;ULONG active=0,stamp=0;
    return NotifySnapshot(q,profile,active,stamp) && profile==kQuietOn && active!=0 && stamp==savedStamp;
}
static DWORD WINAPI NotificationWorker(LPVOID) {
    HRESULT init=CoInitializeEx(NULL,COINIT_MULTITHREADED);bool initialized=SUCCEEDED(init);
    HMODULE ntdll=GetModuleHandleW(L"ntdll.dll");
    notifyQuery=ntdll?(QueryQuietWnf)GetProcAddress(ntdll,"NtQueryWnfStateData"):NULL;
    QuietHoursSettings* q=NULL;bool owns=false;ULONGLONG deadline=0;ULONG ownStamp=0;
    int last=-99;
    for(;;) {
        if(!q && initialized && notifyQuery) {
            HRESULT hr=CoCreateInstance(kQuietClsid,NULL,CLSCTX_ALL,kQuietIid,(void**)&q);
            if(FAILED(hr)) {q=NULL;Wh_Log(L"[notifications] COM unavailable hr=0x%08lx",(unsigned long)hr);}
        }
        std::wstring profile;ULONG active=0,stamp=0;
        bool available=NotifySnapshot(q,profile,active,stamp);
        int state=available?(active?1:0):-1;
        if(state!=last){last=state;NotifyUi(1,state);}
        if(owns && available && (profile!=kQuietOn || !active || stamp!=ownStamp)) {
            Wh_Log(L"[notifications] state changed outside timer; restore ownership released");
            owns=false;deadline=0;
        }
        if(owns && deadline && GetTickCount64()>=deadline) {
            if(available && NotifyOwnUnchanged(q,ownStamp)) {
                HRESULT hr=q->SetSelected(kQuietOff);
                Wh_Log(L"[notifications] timer expired; restore hr=0x%08lx",(unsigned long)hr);
                if(SUCCEEDED(hr)){owns=false;deadline=0;}
            }
        }
        HANDLE waiters[2]={notifyQuit,notifyWake};DWORD wait=WaitForMultipleObjects(2,waiters,FALSE,1000);
        if(wait==WAIT_OBJECT_0 || wait==WAIT_FAILED) break;
        if(wait!=WAIT_OBJECT_0+1)continue;
        EnterCriticalSection(&g_cs);int command=notifyCommand;notifyCommand=-1;int seconds=notifyCommandSeconds;LeaveCriticalSection(&g_cs);
        if(command<0)continue;
        available=NotifySnapshot(q,profile,active,stamp);
        if(!available){NotifyUi(2,1);continue;}
        if(command==0) {
            if(profile==kQuietOff) {owns=false;deadline=0;if(active)NotifyUi(2,2);continue;}
            HRESULT hr=q->SetSelected(kQuietOff);
            Wh_Log(L"[notifications] user requested on; hr=0x%08lx",(unsigned long)hr);
            if(FAILED(hr))NotifyUi(2,1);else {owns=false;deadline=0;}
        } else {
            if(profile!=kQuietOff || active) {NotifyUi(2,2);continue;}
            HRESULT hr=q->SetSelected(kQuietOn);
            Wh_Log(L"[notifications] hide for %d seconds; hr=0x%08lx",seconds,(unsigned long)hr);
            if(FAILED(hr)){NotifyUi(2,1);continue;}
            bool confirmed=false;
            for(int i=0;i<20;i++) {
                if(WaitForSingleObject(notifyQuit,100)==WAIT_OBJECT_0)break;
                if(NotifySnapshot(q,profile,active,stamp) && profile==kQuietOn && active==1){confirmed=true;break;}
            }
            if(confirmed) {owns=true;ownStamp=stamp;deadline=GetTickCount64()+(ULONGLONG)seconds*1000ULL;}
            else {
                std::wstring p;ULONG a=0,st=0;
                if(NotifySnapshot(q,p,a,st) && p==kQuietOn)q->SetSelected(kQuietOff);
                NotifyUi(2,1);
            }
        }
    }
    if(owns && NotifyOwnUnchanged(q,ownStamp)) {
        HRESULT hr=q->SetSelected(kQuietOff);
        Wh_Log(L"[notifications] worker unload restore hr=0x%08lx",(unsigned long)hr);
    }
    if(q)q->Release();if(initialized)CoUninitialize();return 0;
}
static bool NotificationStart() {
    notifyWake=CreateEventW(NULL,FALSE,FALSE,NULL);notifyQuit=CreateEventW(NULL,TRUE,FALSE,NULL);
    if(notifyWake && notifyQuit)notifyThread=CreateThread(NULL,0,NotificationWorker,NULL,0,NULL);
    return notifyThread!=NULL;
}
static void NotificationStop() {
    if(notifyQuit)SetEvent(notifyQuit);
    if(notifyThread){WaitForSingleObject(notifyThread,INFINITE);CloseHandle(notifyThread);notifyThread=NULL;}
    if(notifyWake){CloseHandle(notifyWake);notifyWake=NULL;}
    if(notifyQuit){CloseHandle(notifyQuit);notifyQuit=NULL;}
}
static void NotificationRequest(int hours) {
    if(!notifyThread || !notifyWake){MessageBoxW(p_wnd,L"Windows notification control is unavailable.",L"Notifications",MB_OK|MB_ICONWARNING);return;}
    LONG test=InterlockedCompareExchange(&notificationTestSeconds,0,0);
    int seconds=hours>0 ? (test>0 ? (int)test : hours*3600) : 0;
    EnterCriticalSection(&g_cs);notifyCommand=hours;notifyCommandSeconds=seconds;LeaveCriticalSection(&g_cs);
    SetEvent(notifyWake);
}

static std::wstring KbdLocale(LANGID lang,LCTYPE type) {
    wchar_t buf[192]={};
    if(GetLocaleInfoW(MAKELCID(lang,SORT_DEFAULT),type,buf,192)>0) return buf;
    return L"";
}
static std::wstring KbdLayoutName(HKL hkl,LANGID lang) {
    wchar_t path[120]={},value[192]={};DWORD size=sizeof(value),type=0;
    DWORD id=(DWORD)(ULONG_PTR)hkl;
    _snwprintf(path,120,L"SYSTEM\\CurrentControlSet\\Control\\Keyboard Layouts\\%08lX",(unsigned long)id);
    HKEY key=NULL;
    if(RegOpenKeyExW(HKEY_LOCAL_MACHINE,path,0,KEY_QUERY_VALUE,&key)==ERROR_SUCCESS) {
        if(RegQueryValueExW(key,L"Layout Text",NULL,&type,(BYTE*)value,&size)!=ERROR_SUCCESS || (type!=REG_SZ && type!=REG_EXPAND_SZ)) value[0]=0;
        RegCloseKey(key);
    }
    std::wstring out=value;
    if(out.empty()) out=KbdLocale(lang,LOCALE_SENGLANGUAGE);
    if(out.empty()) out=L"Input method";
    if(out.size()<9 || _wcsicmp(out.c_str()+out.size()-9,L" keyboard")!=0) out+=L" keyboard";
    return out;
}
static std::wstring KbdCode(LANGID lang) {
    std::wstring iso=KbdLocale(lang,LOCALE_SISO639LANGNAME);
    if(_wcsicmp(iso.c_str(),L"fa")==0) return L"فا";
    if(_wcsicmp(iso.c_str(),L"en")==0) return L"ENG";
    std::wstring code=KbdLocale(lang,LOCALE_SABBREVLANGNAME);
    if(code.empty()) code=iso;
    if(code.size()>3) code.resize(3);
    if(!code.empty()) CharUpperBuffW(&code[0],(DWORD)code.size());
    return code.empty()?L"?":code;
}
static void CaptureKeyboardTarget() {
    keyboardRoot=(HWND)InterlockedCompareExchangePointer(&p_previousWindow,NULL,NULL);
    keyboardTarget=NULL;keyboardTargetTid=keyboardTargetPid=0;
    if(!keyboardRoot || !IsWindow(keyboardRoot)) return;
    DWORD rootTid=GetWindowThreadProcessId(keyboardRoot,NULL);
    GUITHREADINFO gi={};gi.cbSize=sizeof(gi);
    HWND target=keyboardRoot;
    if(rootTid && GetGUIThreadInfo(rootTid,&gi) && gi.hwndFocus && IsWindow(gi.hwndFocus)) target=gi.hwndFocus;
    keyboardTarget=target;keyboardTargetTid=GetWindowThreadProcessId(target,&keyboardTargetPid);
}
static bool RefreshKeyboard() {
    int n=GetKeyboardLayoutList(0,NULL); if(n<0) n=0;if(n>256)n=256;
    std::vector<HKL> layouts(n); if(n>0){n=GetKeyboardLayoutList(n,layouts.data());layouts.resize(std::max(0,n));}
    std::vector<KeyboardChoice> next;
    for(HKL h:layouts) {
        if(!h)continue;
        bool duplicate=false;for(const auto& k:next)if(k.hkl==h)duplicate=true;
        if(duplicate)continue;
        LANGID lang=LOWORD((ULONG_PTR)h);
        KeyboardChoice k; k.hkl=h;k.code=KbdCode(lang);
        k.language=KbdLocale(lang,LOCALE_SENGLISHDISPLAYNAME);
        if(k.language.empty()) k.language=KbdLocale(lang,LOCALE_SENGLANGUAGE);
        if(k.language.empty()) k.language=L"Input language";
        k.layout=KbdLayoutName(h,lang);next.push_back(k);
    }
    HKL current=NULL;
    if(p_mode==MODE_SETTINGS && p_wnd && GetForegroundWindow()==p_wnd)
        current=GetKeyboardLayout(GetWindowThreadProcessId(p_wnd,NULL));
    if(!current && keyboardTarget && IsWindow(keyboardTarget) && GetWindowThreadProcessId(keyboardTarget,NULL)==keyboardTargetTid)
        current=GetKeyboardLayout(keyboardTargetTid);
    if(!current)current=GetKeyboardLayout(0);
    bool changed=current!=keyboardCurrent || next.size()!=keyboardChoices.size();
    if(!changed)for(size_t i=0;i<next.size();i++)if(next[i].hkl!=keyboardChoices[i].hkl){changed=true;break;}
    keyboardCurrent=current;keyboardChoices=std::move(next);return changed;
}
static int CurrentKeyboardIndex() {
    for(int i=0;i<(int)keyboardChoices.size();i++) if(keyboardChoices[i].hkl==keyboardCurrent) return i;
    return -1;
}
static int SettingsMenuAt(int x,int y) {
    if(settingsMenu==SM_NONE || x<settingsMenuX+S(2)||x>=settingsMenuX+settingsMenuW-S(2))return -1;
    int yy=y-settingsMenuY-S(7),height=S(settingsMenu==SM_KEYBOARD?60:40);
    if(yy<0 || yy>=settingsMenuShown*height)return -1;
    return yy/height+(settingsMenu==SM_KEYBOARD?settingsMenuScroll:0);
}
static HRESULT PaintSettingsMenu() {
    if(!s_settingsMenu || settingsMenu==SM_NONE)return S_FALSE;
    SurfaceDraw d;HRESULT hr=d.Start(s_settingsMenu,S(304),c_h,0,true);
    if(SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(42,42,42)));
        c_ctx->FillRectangle(D2D1::RectF(0,0,(float)settingsMenuW,(float)settingsMenuH),d.brush);
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->FillRectangle(D2D1::RectF((float)S(2),(float)S(2),(float)(settingsMenuW-S(2)),(float)(settingsMenuH-S(2))),d.brush);
        int rowH=S(settingsMenu==SM_KEYBOARD?60:40);
        for(int j=0;j<settingsMenuShown;j++) {
            int i=j+(settingsMenu==SM_KEYBOARD?settingsMenuScroll:0);float top=(float)(S(7)+j*rowH);
            bool selected=settingsMenu==SM_KEYBOARD && i==CurrentKeyboardIndex();
            if(selected || i==settingsMenuHover) {
                COLORREF color=selected ? VolumeTrackColor(g_color) : RGB(220,220,220);
                d.brush->SetColor(Col(color));c_ctx->FillRectangle(D2D1::RectF((float)S(2),top,(float)(settingsMenuW-S(2)),top+rowH),d.brush);
            }
            d.brush->SetColor(Col(selected?RGB(255,255,255):RGB(0,0,0)));
            if(settingsMenu==SM_POWER) {
                const wchar_t* labels[]={L"Sleep",L"Shut down",L"Restart",L"Hibernate"};
                int id=powerActions[i];const wchar_t* text=labels[id];
                c_ctx->DrawText(text,(UINT32)wcslen(text),f_row,D2D1::RectF((float)S(22),top,(float)(settingsMenuW-S(12)),top+rowH),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else if(settingsMenu==SM_NOTIFICATIONS && i>=0 && i<3) {
                const wchar_t* labels[]={L"Hide for 8 hours",L"Hide for 3 hours",L"Hide for 1 hour"};
                const wchar_t* text=labels[i];
                c_ctx->DrawText(text,(UINT32)wcslen(text),f_row,D2D1::RectF((float)S(20),top,(float)(settingsMenuW-S(8)),top+rowH),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else if(settingsMenu==SM_KEYBOARD && i>=0 && i<(int)keyboardChoices.size()) {
                const auto& k=keyboardChoices[i];
                if(f_settingsCode) c_ctx->DrawText(k.code.c_str(),(UINT32)k.code.size(),f_settingsCode,D2D1::RectF((float)S(16),top+S(10),(float)S(70),top+S(31)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                c_ctx->DrawText(k.language.c_str(),(UINT32)k.language.size(),f_label,D2D1::RectF((float)S(75),top+S(9),(float)(settingsMenuW-S(12)),top+S(29)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                c_ctx->DrawText(k.layout.c_str(),(UINT32)k.layout.size(),f_label,D2D1::RectF((float)S(75),top+S(29),(float)(settingsMenuW-S(12)),top+S(49)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }
    return d.Finish(hr);
}
static void FinishSettingsFade() {
    if(p_wnd)KillTimer(p_wnd,kSettingsFadeTimer);
    if(!settingsFading)return;
    settingsFading=false;
    if(c_settingsMenu)c_settingsMenu->SetContent(NULL);
    if(c_device)c_device->Commit();
}
static void CloseSettingsMenu() {
    if(settingsMenu==SM_NONE)return;
    settingsMenu=SM_NONE;settingsMenuHover=settingsMenuDown=-1;
    if(p_wnd && GetCapture()==p_wnd) ReleaseCapture();
    settingsFading=true;
    HRESULT hr=(c_device && e_settingsMenu)?AnimateScalar(NULL,e_settingsMenu,0,1,0,100,g_bzContentFade):E_FAIL;
    if(SUCCEEDED(hr))hr=c_device->Commit();
    if(FAILED(hr) || !SetTimer(p_wnd,kSettingsFadeTimer,120,NULL))FinishSettingsFade();
    InvalidatePane();
}
static void OpenSettingsMenu(SettingsMenuKind kind) {
    if(!c_device || !c_settingsMenu || p_state!=SHOWN || volumeOpen)return;
    FinishSettingsFade();
    if(kind==SM_KEYBOARD) {RefreshKeyboard();if(keyboardChoices.size()<2)return;}
    if(kind==SM_NOTIFICATIONS && (!notificationsAvailable || notificationsActive))return;
    powerActions.clear();
    if(kind==SM_POWER) {
        if(IsPwrSuspendAllowed())powerActions.push_back(0);
        powerActions.push_back(1);powerActions.push_back(2);
    }
    //language switcher 
    settingsMenu=kind;settingsMenuHover=settingsMenuDown=-1;settingsMenuScroll=0;
    int rows=kind==SM_POWER?(int)powerActions.size():(kind==SM_NOTIFICATIONS?3:(int)keyboardChoices.size());
    int rowH=S(kind==SM_KEYBOARD?60:40),bottom=std::max(0,c_h-S(178));
    int maxRows=std::max(1,(bottom-S(14))/std::max(1,rowH));
    settingsMenuShown=std::min(rows,maxRows);
    int selected=CurrentKeyboardIndex();
    if(kind==SM_KEYBOARD && selected>=settingsMenuShown)settingsMenuScroll=selected-settingsMenuShown+1;
    settingsMenuW=S(kind==SM_POWER?124:(kind==SM_NOTIFICATIONS?154:304));settingsMenuH=S(14)+settingsMenuShown*rowH;
    settingsMenuX=kind==SM_NOTIFICATIONS?S(8):(c_w-settingsMenuW)/2;settingsMenuY=std::max(0,bottom-settingsMenuH);
    HRESULT hr=c_settingsMenu->SetContent(s_settingsMenu);
    if(SUCCEEDED(hr))hr=PaintSettingsMenu();
    if(SUCCEEDED(hr))hr=c_settingsMenu->SetOffsetX((float)settingsMenuX);
    IDCompositionAnimation *alpha=NULL,*offset=NULL;
    if(SUCCEEDED(hr))hr=c_device->CreateAnimation(&alpha);
    if(SUCCEEDED(hr))hr=alpha->AddCubic(0,0,12.5f,0,0);
    if(SUCCEEDED(hr))hr=alpha->End(.08,1);
    if(SUCCEEDED(hr))hr=e_settingsMenu->SetOpacity(alpha);
    if(SUCCEEDED(hr))hr=c_device->CreateAnimation(&offset);
    if(SUCCEEDED(hr)) {
        const double dur=.25;const int steps=48;
        for(int k=0;SUCCEEDED(hr)&&k<steps;k++) {
            double t0=dur*k/steps,t1=dur*(k+1)/steps,u0=t0/dur,u1=t1/dur;
            double y0=settingsMenuY+S(10)*(1-u0)*(1-u0)*(1-u0),y1=settingsMenuY+S(10)*(1-u1)*(1-u1)*(1-u1);
            hr=offset->AddCubic(t0,(float)y0,(float)((y1-y0)/(t1-t0)),0,0);
        }
        if(SUCCEEDED(hr))hr=offset->End(dur,(float)settingsMenuY);
        if(SUCCEEDED(hr))hr=c_settingsMenu->SetOffsetY(offset);
    }
    if(SUCCEEDED(hr))hr=c_device->Commit();ComRelease(alpha);ComRelease(offset);
    if(FAILED(hr)){Wh_Log(L"[settings-menu] opening failed: 0x%08lx",(unsigned long)hr);CloseSettingsMenu();}
}
struct LocalProfileMgr : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE ActivateProfile(DWORD,LANGID,REFCLSID,REFGUID,HKL,DWORD)=0;
};
static const GUID kTsfProfilesClsid={0x33c53a50,0xf456,0x4884,{0xb0,0x49,0x85,0xfd,0x64,0x3e,0xcf,0xed}};
static const GUID kTsfMgrIid={0x71c6e74c,0x0f28,0x11d8,{0xa8,0x2a,0x00,0x06,0x5b,0x84,0x43,0x5c}};
static const GUID kTsfProfilesIid={0x1f02b6c5,0x7842,0x4ee6,{0x8a,0x0b,0x9a,0x24,0x18,0x3a,0x95,0xca}};
static const GUID kTsfThreadClsid={0xaa80e7f4,0x2021,0x11d2,{0x93,0xe0,0x00,0x60,0xb0,0x67,0xb8,0x6e}};
static const GUID kTsfThreadIid={0xaa80e801,0x2021,0x11d2,{0x93,0xe0,0x00,0x60,0xb0,0x67,0xb8,0x6e}};
static void ActivateKeyboardTsf(HKL layout) {
    ITfInputProcessorProfiles* profiles=NULL;LocalProfileMgr* mgr=NULL;ITfThreadMgr* threadMgr=NULL;
    LANGID lang=LOWORD((ULONG_PTR)layout),before=0,after=0;TfClientId client=0;
    bool threadActivated=false;
    HRESULT create=CoCreateInstance(kTsfProfilesClsid,NULL,CLSCTX_INPROC_SERVER,kTsfProfilesIid,(void**)&profiles);
    HRESULT change=create,readBefore=E_FAIL,readAfter=E_FAIL,activation=E_FAIL,threadStatus=E_FAIL;
    if(SUCCEEDED(create) && profiles) {
        readBefore=profiles->GetCurrentLanguage(&before);
        change=profiles->ChangeCurrentLanguage(lang);
        if(change==E_UNEXPECTED) {
            threadStatus=CoCreateInstance(kTsfThreadClsid,NULL,CLSCTX_INPROC_SERVER,kTsfThreadIid,(void**)&threadMgr);
            if(SUCCEEDED(threadStatus) && threadMgr) {
                threadStatus=threadMgr->Activate(&client);
                threadActivated=SUCCEEDED(threadStatus);
                if(threadActivated)change=profiles->ChangeCurrentLanguage(lang);
            }
        }
        HRESULT query=profiles->QueryInterface(kTsfMgrIid,(void**)&mgr);
        if(FAILED(query))query=CoCreateInstance(kTsfProfilesClsid,NULL,CLSCTX_INPROC_SERVER,kTsfMgrIid,(void**)&mgr);
        if(SUCCEEDED(query) && mgr) {
            const GUID zero={};
            activation=mgr->ActivateProfile(2,lang,zero,zero,layout,0x20000000);
        } else activation=query;
        readAfter=profiles->GetCurrentLanguage(&after);
    }
    Wh_Log(L"[settings-keyboard] TSF create=%08lx before=%04x/%08lx change=%08lx thread=%08lx activate=%08lx after=%04x/%08lx",(unsigned long)create,(unsigned)before,(unsigned long)readBefore,(unsigned long)change,(unsigned long)threadStatus,(unsigned long)activation,(unsigned)after,(unsigned long)readAfter);
    if(mgr)mgr->Release();if(profiles)profiles->Release();
    if(threadActivated)threadMgr->Deactivate();if(threadMgr)threadMgr->Release();
}
static void FinishKeyboardSwitch() {
    if(!keyboardSwitchInProgress)return;
    DWORD pid=0;DWORD tid=pendingKeyboardTarget && IsWindow(pendingKeyboardTarget)?GetWindowThreadProcessId(pendingKeyboardTarget,&pid):0;
    bool valid=tid && tid==pendingKeyboardTid && pid==pendingKeyboardPid;
    bool changed=valid && GetKeyboardLayout(tid)==pendingLayout;
    if(changed) ActivateKeyboardLayout(pendingLayout,0);
    RefreshKeyboard();InvalidatePane();
    Wh_Log(L"[settings-keyboard] finished verified=%d paneActive=%d",(int)changed,(int)(GetForegroundWindow()==p_wnd));
    CancelKeyboardSwitch();
}
static void KeyboardVerify(bool fallback) {
    if(!keyboardSwitchInProgress)return;
    DWORD pid=0;DWORD tid=pendingKeyboardTarget && IsWindow(pendingKeyboardTarget)?GetWindowThreadProcessId(pendingKeyboardTarget,&pid):0;
    HWND fg=GetForegroundWindow(); HWND fgRoot=fg?GetAncestor(fg,GA_ROOT):NULL;
    if(!tid || tid!=pendingKeyboardTid || pid!=pendingKeyboardPid || !IsWindow(pendingKeyboardRoot) ||
       fgRoot!=p_wnd) {
        Wh_Log(L"[settings-keyboard] verification cancelled: target/focus changed fg=%p root=%p",fg,fgRoot);FinishKeyboardSwitch();return;
    }
    HKL actual=GetKeyboardLayout(tid),paneActual=GetKeyboardLayout(0);
    Wh_Log(L"[settings-keyboard] verify desired=%p target=%p pane=%p tid=%lu",pendingLayout,actual,paneActual,tid);
    if((actual==pendingLayout && paneActual==pendingLayout) || !fallback){FinishKeyboardSwitch();return;}
    ActivateKeyboardTsf(pendingLayout);
    if(!p_wnd || !SetTimer(p_wnd,kKeyboardFinalTimer,250,NULL))KeyboardVerify(false);
}
static void DispatchKeyboardRequest() {
    HWND fg=GetForegroundWindow();HWND fgRoot=fg?GetAncestor(fg,GA_ROOT):NULL;
    DWORD pid=0;DWORD tid=pendingKeyboardTarget && IsWindow(pendingKeyboardTarget)?GetWindowThreadProcessId(pendingKeyboardTarget,&pid):0;
    if(!keyboardSwitchInProgress)return;
    if(!tid || tid!=pendingKeyboardTid || pid!=pendingKeyboardPid || !IsWindow(pendingKeyboardRoot) ||
       fgRoot!=p_wnd) {
        Wh_Log(L"[settings-keyboard] dispatch cancelled: target/focus changed fg=%p root=%p",fg,fgRoot);FinishKeyboardSwitch();return;
    }
    SetLastError(0);
    BOOL posted=PostMessageW(pendingKeyboardTarget,WM_INPUTLANGCHANGEREQUEST,0,(LPARAM)pendingLayout);
    DWORD postError=posted?0:GetLastError();
    SetLastError(0);HKL previous=ActivateKeyboardLayout(pendingLayout,0);
    DWORD activateError=previous?0:GetLastError();
    Wh_Log(L"[settings-keyboard] target=%p tid=%lu post=%d error=%lu panePrevious=%p paneNow=%p activateError=%lu",pendingKeyboardTarget,pendingKeyboardTid,(int)posted,postError,previous,GetKeyboardLayout(0),activateError);
    if(!SetTimer(p_wnd,kKeyboardVerifyTimer,250,NULL))KeyboardVerify(true);
}
static void RunMenuAction() {
    int action=menuPendingAction;menuPendingAction=-1;
    if(action<0)return;
    if(action>=8 && action<=10) {
        const int durations[]={8,3,1};NotificationRequest(durations[action-8]);return;
    }
    if(action==4) {
        DWORD pid=0;DWORD tid=pendingKeyboardTarget && IsWindow(pendingKeyboardTarget)?GetWindowThreadProcessId(pendingKeyboardTarget,&pid):0;
        if(!tid || tid!=pendingKeyboardTid || pid!=pendingKeyboardPid || !IsWindow(pendingKeyboardRoot)) {
            Wh_Log(L"[settings-keyboard] previous target no longer exists");return;
        }
        keyboardSwitchInProgress=true;
        Wh_Log(L"[settings-keyboard] switching without foreground transfer root=%p target=%p",pendingKeyboardRoot,pendingKeyboardTarget);
        DispatchKeyboardRequest();
        return;
    }
    HidePane();
    if(action==0 || action==3) {
        SetLastError(0);BOOL ok=SetSuspendState(action==3,FALSE,FALSE);
        if(!ok){DWORD err=GetLastError();Wh_Log(L"[settings-power] suspend failed=%lu",err);MessageBoxW(NULL,L"Windows could not enter the requested power state.",L"Power",MB_OK|MB_ICONWARNING);}
    } else {
        SHELLEXECUTEINFOW si={};si.cbSize=sizeof(si);si.fMask=SEE_MASK_FLAG_NO_UI;si.lpFile=L"shutdown.exe";
        si.lpParameters=action==1?L"/s /t 0":L"/r /t 0";si.nShow=SW_HIDE;
        if(!ShellExecuteExW(&si)){DWORD err=GetLastError();Wh_Log(L"[settings-power] action failed=%lu",err);MessageBoxW(NULL,L"Windows could not start the requested power action.",L"Power",MB_OK|MB_ICONWARNING);}
    }
}
static void ExecuteSettingsMenu(int index) {
    if(menuPendingAction>=0)return;
    if(settingsMenu==SM_POWER) {
        if(index<0 || index>=(int)powerActions.size())return;
        menuPendingAction=powerActions[index];
    } else if(settingsMenu==SM_NOTIFICATIONS) {
        if(index<0 || index>=3)return;
        menuPendingAction=8+index;
    } else if(settingsMenu==SM_KEYBOARD) {
        if(index<0 || index>=(int)keyboardChoices.size())return;
        pendingLayout=keyboardChoices[index].hkl;
        pendingKeyboardRoot=keyboardRoot;pendingKeyboardTarget=keyboardTarget;
        pendingKeyboardTid=keyboardTargetTid;pendingKeyboardPid=keyboardTargetPid;
        KillTimer(p_wnd,kKeyboardDispatchTimer);KillTimer(p_wnd,kKeyboardVerifyTimer);KillTimer(p_wnd,kKeyboardFinalTimer);
        menuPendingAction=4;
    } else return;
    CloseSettingsMenu();
    if(!SetTimer(p_wnd,kMenuActionTimer,125,NULL))RunMenuAction();
}
static LRESULT HandleSettingsMenu(HWND h,UINT msg,WPARAM wp,LPARAM lp,bool* handled) {
    *handled=true;
    switch(msg) {
    case WM_KEYDOWN:
        if(wp==VK_ESCAPE){CloseSettingsMenu();return 0;}
        if(wp==VK_DOWN || wp==VK_UP) {
            int size=settingsMenu==SM_POWER?(int)powerActions.size():(settingsMenu==SM_NOTIFICATIONS?3:(int)keyboardChoices.size());
            int start=settingsMenuHover>=0?settingsMenuHover:(settingsMenu==SM_KEYBOARD?std::max(0,CurrentKeyboardIndex()):0);
            settingsMenuHover=std::max(0,std::min(size-1,start+(wp==VK_DOWN?1:-1)));
            if(settingsMenu==SM_KEYBOARD)settingsMenuScroll=std::max(0,std::min(settingsMenuHover,std::max(settingsMenuHover-settingsMenuShown+1,settingsMenuScroll)));
            InvalidatePane();return 0;
        }
        if(wp==VK_RETURN){if(settingsMenuHover>=0)ExecuteSettingsMenu(settingsMenuHover);return 0;}
        *handled=false;return 0;
    case WM_MOUSEMOVE: {
        int hover=SettingsMenuAt((short)LOWORD(lp),(short)HIWORD(lp));
        if(hover!=settingsMenuHover){settingsMenuHover=hover;InvalidatePane();}
        TRACKMOUSEEVENT e={sizeof(e),TME_LEAVE,h,0};TrackMouseEvent(&e);return 0;
    }
    case WM_MOUSELEAVE:settingsMenuHover=-1;InvalidatePane();return 0;
    case WM_LBUTTONDOWN: {
        int i=SettingsMenuAt((short)LOWORD(lp),(short)HIWORD(lp));
        if(i<0){CloseSettingsMenu();return 0;}
        settingsMenuDown=i;settingsMenuHover=i;SetCapture(h);InvalidatePane();return 0;
    }
    case WM_LBUTTONUP: {
        int i=SettingsMenuAt((short)LOWORD(lp),(short)HIWORD(lp));int down=settingsMenuDown;settingsMenuDown=-1;
        if(GetCapture()==h)ReleaseCapture();
        if(i>=0 && i==down)ExecuteSettingsMenu(i);else InvalidatePane();return 0;
    }
    case WM_CAPTURECHANGED:settingsMenuDown=-1;InvalidatePane();return 0;
    case WM_MOUSEWHEEL:
        if(settingsMenu==SM_KEYBOARD && (int)keyboardChoices.size()>settingsMenuShown) {
            int delta=(short)HIWORD(wp);settingsMenuScroll=std::max(0,std::min((int)keyboardChoices.size()-settingsMenuShown,settingsMenuScroll+(delta>0?-1:1)));
            settingsMenuHover=-1;InvalidatePane();
        }return 0;
    case WM_RBUTTONDOWN:case WM_RBUTTONUP:return 0;
    default:*handled=false;return 0;
    }
}

static HRESULT PaintSettingsBody(bool pressed) {
    int h=pressed ? S(50) : c_h;
    SurfaceDraw d; HRESULT hr=d.Start(pressed?s_settingsPressed:s_settingsBody,c_w,h,0,true);
    if(SUCCEEDED(hr)) {
        const wchar_t* names[]={L"Control Panel",L"Personalization",L"PC info",L"Help",L"Change PC settings"};
        if(!pressed) {
            d.brush->SetColor(Col(Mix(g_color,RGB(255,255,255),50)));
            c_ctx->DrawText(L"Desktop",7,f_label,D2D1::RectF((float)S(40),(float)S(84),(float)(c_w-S(40)),(float)S(103)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        for(int i=0;i<5;i++) {
            if((pressed && i!=settingsPressed) || (!pressed && i==settingsPressed)) continue;
            float top=pressed ? 0.f : (float)SettingsRowY(i), bottom=top+S(50);
            if(i==settingsHover || i==settingsPressed) {
                d.brush->SetColor(Col(g_resultColorOn ? g_resultColor : Mix(g_color,RGB(255,255,255),14)));
                c_ctx->FillRectangle(D2D1::RectF(0,top,(float)c_w,bottom),d.brush);
            }
            d.brush->SetColor(Col(RGB(255,255,255)));
            f_row->SetTextAlignment(i==4 ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);
            c_ctx->DrawText(names[i],(UINT32)wcslen(names[i]),f_row,D2D1::RectF((float)S(40),top,(float)(c_w-S(40)),bottom),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        f_row->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        if(!pressed) {
            float y=(float)(c_h-S(283));
            d.brush->SetColor(Col(Mix(g_color,RGB(255,255,255),24)));
            c_ctx->FillRectangle(D2D1::RectF((float)S(40),y,(float)(c_w-S(40)),y+S(1)),d.brush);
            wchar_t levelLabel[32]={};
            if(!volumeAvailable) wcscpy(levelLabel,L"Unavailable");
            else if(volumeMuted) wcscpy(levelLabel,L"Muted");
            else _snwprintf(levelLabel,32,L"%d",volumeLevel);
            const wchar_t* labels[]={L"Network",levelLabel,brightnessAvailable ? L"Screen" : L"Unavailable",L"Notifications",L"Power",L"Keyboard"};
            const wchar_t* glyphs[]={L"\xE839",volumeMuted ? L"\xE198" : L"\xE15D",L"\xE706",L"\xE7E7",L"\xE07D",L"\xE090"};
            float col=(float)(c_w-S(80))/3.f;
            for(int i=0;i<6;i++) {
                float left=S(40)+col*(i%3),top=(float)(c_h-S(268)+S(90*(i/3)));
                if(!volumeOpen && (i==tileHover || i==tileDown)) {
                    d.brush->SetColor(Col(Mix(g_color,RGB(255,255,255),i==tileDown ? 24 : 13)));
                    c_ctx->FillRectangle(D2D1::RectF(left,top,left+col,top+S(90)),d.brush);
                }
                d.brush->SetColor(Col(RGB(255,255,255),((i==2 && !brightnessAvailable) || (i==1 && !volumeAvailable) || (i==3 && !notificationsAvailable) || (i==5 && keyboardChoices.size()<2)) ? .48f : 1.f));
                ID2D1Bitmap* originalIcon=(i==0 ? b_settingsNetwork : i==2 ? (brightnessAvailable ? b_brightActive : b_settingsBrightness) : i==3 ? b_settingsNotifications : NULL);
                if(i==5 && keyboardChoices.size()>1 && CurrentKeyboardIndex()>=0) {
                    const std::wstring& code=keyboardChoices[CurrentKeyboardIndex()].code;
                    f_settingsCode->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    c_ctx->DrawText(code.c_str(),(UINT32)code.size(),f_settingsCode,D2D1::RectF(left,top+S(20),left+col,top+S(43)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                    f_settingsCode->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                } else if(originalIcon) {
                    float iconW=(float)S(i==3 ? 34 : 32), x=left+(col-iconW)/2.f;
                    c_ctx->DrawBitmap(originalIcon,D2D1::RectF(x,top+S(15),x+iconW,top+S(47)),(i==3 && (notificationsActive || !notificationsAvailable)) ? .48f : 1.f,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                } else if((i==1 || i==4 || i==5) && f_settingsSymbol) {
                    c_ctx->DrawText(glyphs[i],1,f_settingsSymbol,D2D1::RectF(left,top+S(3),left+col,top+S(50)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                } else if(f_icon) {
                    const wchar_t* fallback=(i==1) ? (volumeMuted ? L"\xE74F" : L"\xE767") :
                                             (i==4 ? L"\xE7E8" : i==5 ? L"\xE765" : glyphs[i]);
                    c_ctx->DrawText(fallback,1,f_icon,D2D1::RectF(left,top+S(7),left+col,top+S(43)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
                c_ctx->DrawText(labels[i],(UINT32)wcslen(labels[i]),f_settingsTileLabel,
                    D2D1::RectF(left+S(2),top+S(52),left+col-S(2),top+S(68)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }
    return d.Finish(hr);
}
static HRESULT StartSettingsContent() {
    HRESULT hr=AnimateScalar(c_settingsTitle,NULL,(float)S(TITLE_X),(float)ContentTitlePx(),0,SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(c_settingsBody,NULL,0,(float)ContentPx(),ContentGroupDelay(),SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_settingsTitle,1,-1,0,ContentFadeDur(),g_bzContentFade);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_settingsBody,1,-1,0,ContentFadeDur(),g_bzContentFade);
    return hr;
}
static HRESULT StartDevicesContent() {
    if(!c_devicesTitle || !c_devicesBody || !e_devicesTitle || !e_devicesBody) return E_FAIL;
    HRESULT hr=AnimateScalar(c_devicesTitle,NULL,(float)S(TITLE_X),(float)ContentTitlePx(),0,SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(c_devicesBody,NULL,0,(float)ContentPx(),ContentGroupDelay(),SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_devicesTitle,1,-1,0,ContentFadeDur(),g_bzContentFade);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_devicesBody,1,-1,0,ContentFadeDur(),g_bzContentFade);
    return hr;
}
static HRESULT FadeDevicesOut() {
    if(!e_devicesTitle || !e_devicesBody) return E_FAIL;
    HRESULT hr=AnimateScalar(NULL,e_devicesTitle,0,1,0,100.0,g_bzContentFade);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_devicesBody,0,1,0,100.0,g_bzContentFade);
    return hr;
}
static HRESULT StartSearchContent() {
    HRESULT hr=AnimateScalar(c_title,NULL,(float)S(TITLE_X),(float)ContentTitlePx(),ElemDelay(0),SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(c_label,NULL,(float)S(TITLE_X),(float)ContentPx(),ContentGroupDelay(),SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(c_box,NULL,(float)S(BOX_X),(float)ContentPx(),ContentGroupDelay(),SlideDur(),g_bzSlide);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_title,1,-1,0,ContentFadeDur(),g_bzContentFade);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_label,1,-1,0,ContentFadeDur(),g_bzContentFade);
    if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,e_box,1,-1,0,ContentFadeDur(),g_bzContentFade);
    if(SUCCEEDED(hr)) hr=e_searchRows->SetOpacity(1.f);
    if(SUCCEEDED(hr)) hr=e_searchPressed->SetOpacity(1.f);
    if(SUCCEEDED(hr)) hr=e_searchScroll->SetOpacity(1.f);
    return hr;
}
//I HATE THIS FUCKING P LANGUAGE
static HRESULT FadeSearchOut() {
    IDCompositionEffectGroup* effects[]={e_title,e_label,e_box,e_searchRows,e_searchPressed,e_searchScroll};
    HRESULT hr=S_OK;
    for(auto effect:effects) if(SUCCEEDED(hr)) hr=AnimateScalar(NULL,effect,0,1,0,100.0,g_bzContentFade);
    return hr;
}
static void ResetSettingsPress() {
    settingsMouseDown=false; settingsPressed=-1;
    if(p_wnd && GetCapture()==p_wnd) ReleaseCapture();
    if(c_settingsPressed) c_settingsPressed->SetContent(NULL);
}
static HRESULT ScaleSettingsPress(float from,float to,double duration) {
    if(!c_device || !t_settingsPressed) return E_FAIL;
    IDCompositionAnimation* a=NULL; HRESULT hr=c_device->CreateAnimation(&a);
    for(int i=0;SUCCEEDED(hr) && i<20;i++) {
        double t0=duration*i/20,t1=duration*(i+1)/20,u0=t0/duration,u1=t1/duration;
        double v0=from+(to-from)*(1-(1-u0)*(1-u0)*(1-u0));
        double v1=from+(to-from)*(1-(1-u1)*(1-u1)*(1-u1));
        hr=a->AddCubic(t0,(float)v0,(float)((v1-v0)/(t1-t0)),0,0);
    }
    if(SUCCEEDED(hr)) hr=a->End(duration,to);
    if(SUCCEEDED(hr)) hr=t_settingsPressed->SetScaleX(a);
    if(SUCCEEDED(hr)) hr=t_settingsPressed->SetScaleY(a);
    ComRelease(a); return hr;
}
static void StartSettingsPress(int i) {
    if(i<0 || p_state!=SHOWN || p_switchWaiting || !c_settingsPressed) return;
    ResetSettingsPress(); settingsPressed=i; settingsHover=i; settingsMouseDown=true; settingsPressStart=NowMs(); SetCapture(p_wnd);
    HRESULT hr=c_settingsPressed->SetOffsetY((float)SettingsRowY(i));
    if(SUCCEEDED(hr)) hr=t_settingsPressed->SetCenterX((float)c_w/2);
    if(SUCCEEDED(hr)) hr=t_settingsPressed->SetCenterY((float)S(50)/2);
    if(SUCCEEDED(hr)) hr=c_settingsPressed->SetContent(s_settingsPressed);
    if(SUCCEEDED(hr)) hr=PaintSettingsBody(false);
    if(SUCCEEDED(hr)) hr=PaintSettingsBody(true);
    if(SUCCEEDED(hr)) hr=ScaleSettingsPress(1.f,.976f,.11);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) { ResetSettingsPress(); InvalidatePane(); }
}
static void EndSettingsPress() {
    if(settingsPressed<0) return;
    settingsMouseDown=false; if(GetCapture()==p_wnd) ReleaseCapture();
    double u=std::max(0.0,std::min(1.0,(NowMs()-settingsPressStart)/110.0));
    float current=(float)(1.0-.024*(1-(1-u)*(1-u)*(1-u)));
    HRESULT hr=ScaleSettingsPress(current,1.f,.14);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) {ResetSettingsPress(); InvalidatePane();}
}
static void RunSettingsAction(int id) {
    const wchar_t* targets[]={L"control.exe", L"shell:::{ED834ED6-4B5A-4BFE-8F11-A626DCB6A921}",
       L"shell:::{26EE0668-A00A-44D7-9371-BEB064C98683}\\5\\::{BB06C0E4-D293-4F75-8A90-CB05B6477EEE}",
       L"https://support.microsoft.com/",L"ms-settings:"};
    if(id<0 || id>=5) return;
    SHELLEXECUTEINFOW si={sizeof(si)}; si.fMask=SEE_MASK_FLAG_NO_UI; si.hwnd=p_wnd; si.nShow=SW_SHOWNORMAL;
    PIDLIST_ABSOLUTE pidl=NULL;
    if((id==1 || id==2) && SUCCEEDED(SHParseDisplayName(targets[id],NULL,&pidl,0,NULL)) && pidl) {si.fMask|=SEE_MASK_INVOKEIDLIST; si.lpIDList=pidl;}
    else si.lpFile=targets[id];
    HidePane(); BOOL ok=ShellExecuteExW(&si); DWORD error=ok?0:GetLastError(); if(pidl) CoTaskMemFree(pidl);
    if(!ok) {Wh_Log(L"[unified] settings action=%d failed error=%lu",id,error); MessageBoxW(NULL,L"Windows could not open this item. See Windhawk log.",L"Settings",MB_OK|MB_ICONWARNING);}
}
static void FinishDevicePanelSwitch() {
    if(p_wnd) KillTimer(p_wnd,kDeviceSwitchPhaseTimer);
    if(!p_deviceSwitchPending) return;
    PanelMode target=p_deviceSwitchTarget;p_deviceSwitchPending=false;
    if(p_state==HIDDEN || p_state==HIDING || !c_device) {p_switchWaiting=false;return;}
    p_mode=target;settingsHover=-1;SetFocus(p_wnd);
    HRESULT hr=S_OK;
    if(target==MODE_DEVICES) {
        devPage=0;devHover=devDown=-1;devSelected=-1;
        hr=PaintDevicesTitle();if(SUCCEEDED(hr)) hr=PaintDevicesBody();
    } else if(target==MODE_SETTINGS) {
        RefreshKeyboard();PollVolume();brightnessAvailable=false;brightnessLevel=-1;
        QueueBrightness(false,0);SetTimer(p_wnd,kVolumePollTimer,800,NULL);
        hr=PaintSettingsTitle();if(SUCCEEDED(hr)) hr=PaintSettingsBody(false);
    }
    if(target==MODE_SETTINGS) {
        if(SUCCEEDED(hr)) hr=e_settingsGroup->SetOpacity(1.f);
        if(SUCCEEDED(hr)) hr=StartSettingsContent();
    } else if(target==MODE_DEVICES) {
        if(SUCCEEDED(hr)) hr=StartDevicesContent();
    } else if(SUCCEEDED(hr)) hr=StartSearchContent();
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) {
        Wh_Log(L"[devices] content switch failed 0x%08lx",(unsigned long)hr);
        p_switchWaiting=false;HidePane();return;
    }
    p_switchWaiting=true;
    if(!SetTimer(p_wnd,kSwitchTimer,(UINT)(std::max(SlideDur()+ContentGroupDelay(),ContentFadeDur())+25),NULL)) {
        p_switchWaiting=false;
        if(target==MODE_SEARCH && p_state==SHOWN) {PlaceEdit(0);RestoreEditAfterFlyout(true);}
    }
    InvalidatePane();
}
static bool BeginDevicePanelSwitch(PanelMode target) {
    if(!c_device || !e_title || !e_searchRows || !e_settingsGroup) return false;
    CancelKeyboardSwitch();
    KillTimer(p_wnd,kSwitchTimer);p_switchWaiting=false;
    KillTimer(p_wnd,kSettingPressTimer);settingsPending=-1;ResetSettingsPress();
    KillTimer(p_wnd,kVolumePollTimer);CloseVolumeImmediate();CloseSettingsMenu();
    CloseContextMenu();CloseScopeMenu();CancelEditRestore();ResetPress();
    if(p_mode==MODE_DEVICES) CancelDevicePress();
    if(p_mode==MODE_SEARCH) {GfxRefresh();HideEditForFlyout();MaskEditSurface();}
    p_deviceSwitchTarget=target;p_deviceSwitchPending=true;p_switchWaiting=true;
    HRESULT hr=p_mode==MODE_SEARCH ? FadeSearchOut() :
               p_mode==MODE_DEVICES ? FadeDevicesOut() : AnimateScalar(NULL,e_settingsGroup,0,1,0,100.0,g_bzContentFade);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) {
        Wh_Log(L"[devices] outgoing fade failed 0x%08lx",(unsigned long)hr);
        FinishDevicePanelSwitch();return true;
    }
    if(!SetTimer(p_wnd,kDeviceSwitchPhaseTimer,120,NULL)) FinishDevicePanelSwitch();
    return true;
}

static bool RequestPanel(PanelMode mode) {
    CancelKeyboardSwitch();
    if(menuPendingAction>=0){KillTimer(p_wnd,kMenuActionTimer);menuPendingAction=-1;}
    if(p_deviceSwitchPending) return true;
    if(p_state==HIDDEN || p_state==HIDING) {p_mode=mode; ShowPane(); return true;}
    if(p_mode==mode) {HidePane(); return true;}
    if(p_mode==MODE_DEVICES || mode==MODE_DEVICES) return BeginDevicePanelSwitch(mode);
    if(!c_device || !e_title || !e_searchRows || !e_settingsGroup) return false;
    KillTimer(p_wnd,kSwitchTimer); p_switchWaiting=false; KillTimer(p_wnd,kSettingPressTimer); settingsPending=-1; ResetSettingsPress();
    KillTimer(p_wnd,kVolumePollTimer); CloseVolumeImmediate(); CloseSettingsMenu();
    CloseContextMenu(); CloseScopeMenu(); CancelEditRestore(); ResetPress();
    if(p_mode==MODE_SEARCH) { GfxRefresh(); HideEditForFlyout(); MaskEditSurface(); }
    p_mode=mode; settingsHover=-1; SetFocus(p_wnd);
    if(mode==MODE_SETTINGS) {RefreshKeyboard();PollVolume();brightnessAvailable=false;brightnessLevel=-1;QueueBrightness(false,0);SetTimer(p_wnd,kVolumePollTimer,800,NULL);}
    HRESULT hr=mode==MODE_SETTINGS ? FadeSearchOut() : AnimateScalar(NULL,e_settingsGroup,0,1,0,100.0,g_bzContentFade);
    if(SUCCEEDED(hr) && mode==MODE_SETTINGS) hr=e_settingsGroup->SetOpacity(1.f);
    if(SUCCEEDED(hr)) hr=(mode==MODE_SETTINGS ? StartSettingsContent() : StartSearchContent());
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) {Wh_Log(L"[unified] content switch failed 0x%08lx",(unsigned long)hr); HidePane();return false;}
    Wh_Log(L"[unified] content switch target=%s commit=0x%08lx",mode==MODE_SEARCH ? L"search" : L"settings",(unsigned long)hr);
    p_switchWaiting=true;
    if(!SetTimer(p_wnd,kSwitchTimer,(UINT)(std::max(SlideDur()+ContentGroupDelay(),ContentFadeDur())+25),NULL)) {
        p_switchWaiting=false;
        if(mode==MODE_SEARCH && p_state==SHOWN) {PlaceEdit(0); RestoreEditAfterFlyout(true);}
    }
    InvalidatePane(); return true;
}
static void DismissForNative() {
    if(p_deviceSwitchPending) {KillTimer(p_wnd,kDeviceSwitchPhaseTimer);p_deviceSwitchPending=false;}
    if(p_mode==MODE_DEVICES) CancelDevicePress();
    CancelKeyboardSwitch();
    if(p_state==HIDDEN) return;
    KillTimer(p_wnd,kSwitchTimer); p_switchWaiting=false; KillTimer(p_wnd,kMotionTimer); KillTimer(p_wnd,kSettingPressTimer); settingsPending=-1;
    KillTimer(p_wnd,kVolumePollTimer); CloseVolumeImmediate(); CloseSettingsMenu();
    CloseContextMenu(); CloseScopeMenu(); CancelEditRestore(); ResetPress(); ResetSettingsPress(); HideEditForFlyout();
    ShowWindow(p_wnd,SW_HIDE); p_state=HIDDEN; p_animating=false; ClearRows(); GfxRelease();
}
static IAudioEndpointVolume* OpenDefaultVolumeEndpoint() {
    IMMDeviceEnumerator* enumerator=NULL; IMMDevice* device=NULL; IAudioEndpointVolume* endpoint=NULL;
    HRESULT hr=CoCreateInstance(__uuidof(MMDeviceEnumerator),NULL,CLSCTX_ALL,__uuidof(IMMDeviceEnumerator),(void**)&enumerator);
    if(SUCCEEDED(hr)) hr=enumerator->GetDefaultAudioEndpoint(eRender,eMultimedia,&device);
    if(SUCCEEDED(hr)) hr=device->Activate(__uuidof(IAudioEndpointVolume),CLSCTX_ALL,NULL,(void**)&endpoint);
    if(device) device->Release(); if(enumerator) enumerator->Release();
    if(FAILED(hr)) { if(endpoint) endpoint->Release(); return NULL; }
    return endpoint;
}
static bool PollVolume() {
    IAudioEndpointVolume* e=volumeEndpoint ? volumeEndpoint : OpenDefaultVolumeEndpoint();
    float level=0; BOOL mute=FALSE;
    bool ok=e && SUCCEEDED(e->GetMasterVolumeLevelScalar(&level)) && SUCCEEDED(e->GetMute(&mute));
    if(e && e!=volumeEndpoint) e->Release();
    int value=ok ? (int)std::lround(std::max(0.f,std::min(1.f,level))*100.f) : -1;
    bool changed=(volumeAvailable!=ok || volumeLevel!=value || volumeMuted!=(mute!=FALSE));
    volumeAvailable=ok; volumeLevel=value; volumeMuted=ok && mute!=FALSE;
    return changed;
}
static int SettingsTileAt(int x,int y) {
    int left=S(40),width=c_w-S(80),top=c_h-S(268),height=S(90);
    if(x<left || x>=left+width || y<top || y>=top+2*height) return -1;
    int col=std::min(2,(int)((long long)(x-left)*3/width));
    int row=(y-top)/height; int id=row*3+col;
    return (id==2 && !brightnessAvailable) || (id==5 && keyboardChoices.size()<2) ? -1 : id;
}
static int VolumeX() { return (c_w-S(68))/2 + (brightnessMode ? (c_w-S(80))/3 : 0); }
static int VolumeY() { return std::max(0,c_h-S(310)); }
static bool VolumeInside(int x,int y) {return x>=VolumeX() && x<VolumeX()+S(68) && y>=VolumeY() && y<VolumeY()+S(252);}
static bool VolumeMuteInside(int x,int y) {
    return x>=VolumeX()+S(3) && x<VolumeX()+S(65) && y>=VolumeY()+S(3) && y<VolumeY()+S(54);
}
static HRESULT PaintVolume() {
    if(!s_volume || !c_ctx) return S_FALSE;
    SurfaceDraw d; HRESULT hr=d.Start(s_volume,S(68),S(252),RGB(42,42,42),false);
    if(SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->FillRectangle(D2D1::RectF((float)S(2),(float)S(2),(float)S(66),(float)S(250)),d.brush);
        if(!brightnessMode && (volumeMuteHover || volumeMuteDown)) {
            d.brush->SetColor(Col(volumeMuteDown ? RGB(200,200,200) : RGB(229,229,229)));
            c_ctx->FillRectangle(D2D1::RectF((float)S(3),(float)S(3),(float)S(65),(float)S(53)),d.brush);
        }
        d.brush->SetColor(Col(RGB(0,0,0)));
        const wchar_t* glyph=volumeMuted ? L"\xE198" : L"\xE15D";
        if(brightnessMode && b_brightDark) c_ctx->DrawBitmap(b_brightDark,D2D1::RectF((float)S(18),(float)S(10),(float)S(50),(float)S(42)),1.f,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        else if(brightnessMode && f_icon) { const wchar_t* sun=L"\xE706"; c_ctx->DrawText(sun,1,f_icon,D2D1::RectF((float)S(10),(float)S(5),(float)S(58),(float)S(48)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP); }
        else if(f_volumeSymbol) c_ctx->DrawText(glyph,1,f_volumeSymbol,D2D1::RectF((float)S(10),(float)S(5),(float)S(58),(float)S(48)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        else if(f_icon) { glyph=volumeMuted ? L"\xE74F" : L"\xE767"; c_ctx->DrawText(glyph,1,f_icon,D2D1::RectF((float)S(10),(float)S(5),(float)S(58),(float)S(48)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP); }
        d.brush->SetColor(Col(RGB(190,190,190)));
        c_ctx->FillRectangle(D2D1::RectF((float)S(11),(float)S(55),(float)S(57),(float)S(56)),d.brush);
        float top=(float)S(72), bottom=(float)S(236), left=(float)S(29), right=(float)S(40);
        d.brush->SetColor(Col(RGB(221,221,221)));c_ctx->FillRectangle(D2D1::RectF(left,top,right,bottom),d.brush);
        float level=(float)std::max(0,std::min(100,brightnessMode ? brightnessLevel : volumeLevel))/100.f;
        float thumb=bottom-(bottom-top)*level;
        if(brightnessMode ? brightnessAvailable : (!volumeMuted && volumeAvailable)) {
            d.brush->SetColor(Col(VolumeTrackColor(g_color)));c_ctx->FillRectangle(D2D1::RectF(left,thumb,right,bottom),d.brush);
        }
        d.brush->SetColor(Col(RGB(0,0,0)));
        thumb=std::max(top,std::min(bottom-(float)S(11),thumb-(float)S(5)));
        c_ctx->FillRectangle(D2D1::RectF(left,thumb,right,thumb+S(11)),d.brush);
    }
    return d.Finish(hr);
}
static HRESULT PaintVolumeTip() {
    if(!s_volumeTip) return S_FALSE;
    SurfaceDraw d; HRESULT hr=d.Start(s_volumeTip,S(40),S(32),RGB(85,85,85),false);
    if(SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(255,255,255)));c_ctx->FillRectangle(D2D1::RectF((float)S(2),(float)S(2),(float)S(38),(float)S(30)),d.brush);
        wchar_t text[8];_snwprintf(text,8,L"%d",std::max(0,brightnessMode ? brightnessLevel : volumeLevel));
        d.brush->SetColor(Col(RGB(0,0,0)));f_label->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        c_ctx->DrawText(text,(UINT32)wcslen(text),f_label,D2D1::RectF(0,(float)S(6),(float)S(40),(float)S(28)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        f_label->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    }
    return d.Finish(hr);
}
static void PositionVolumeTip() {
    if(!c_volumeTip) return;
    if(!volumeDragging) {c_volumeTip->SetContent(NULL);return;}
    float fraction=(float)std::max(0,std::min(100,brightnessMode ? brightnessLevel : volumeLevel))/100.f;
    int y=VolumeY()+S(72)+(int)((S(236)-S(72))*(1.f-fraction))-S(16);
    c_volumeTip->SetOffsetX((float)std::max(0,VolumeX()-S(46)));
    c_volumeTip->SetOffsetY((float)std::max(0,std::min(c_h-S(32),y)));
    c_volumeTip->SetContent(s_volumeTip);
}
static void CloseVolumeImmediate() {
    if(p_wnd) {KillTimer(p_wnd,kVolumeCloseTimer);}
    volumeOpen=false; volumeClosing=false; volumeDragging=false;volumeMuteDown=false;volumeMuteHover=false;tileDown=-1;tileHover=-1;brightnessMode=false;brightnessPointerEntered=false;
    if(p_wnd && GetCapture()==p_wnd) ReleaseCapture();
    if(c_volume) c_volume->SetContent(NULL);
    if(c_volumeTip) c_volumeTip->SetContent(NULL);
    if(volumeEndpoint) {volumeEndpoint->Release();volumeEndpoint=NULL;}
}
static void BeginVolumeClose() {
    if(!volumeOpen || volumeClosing) return;
    volumeClosing=true;volumeDragging=false;volumeMuteDown=false;volumeMuteHover=false;
    if(GetCapture()==p_wnd) ReleaseCapture();
    if(c_volumeTip) c_volumeTip->SetContent(NULL);
    HRESULT hr=AnimateScalar(NULL,e_volume,0,1,0,100,g_bzContentFade);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr) || !SetTimer(p_wnd,kVolumeCloseTimer,120,NULL)) {CloseVolumeImmediate();InvalidatePane();}
}
static void OpenVolume() {
    if(!c_device || !c_volume || p_state!=SHOWN) return;
    brightnessMode=false;
    if(volumeEndpoint) {volumeEndpoint->Release();volumeEndpoint=NULL;}
    volumeEndpoint=OpenDefaultVolumeEndpoint();
    if(!volumeEndpoint) {volumeAvailable=false;volumeLevel=-1;InvalidatePane();return;}
    PollVolume(); KillTimer(p_wnd,kVolumeCloseTimer);
    volumeOpen=true;volumeClosing=false;volumeDragging=false;volumeMuteHover=false;volumeMuteDown=false;
    tileDown=-1;tileHover=-1;
    HRESULT hr=c_volume->SetContent(s_volume);
    if(SUCCEEDED(hr)) hr=PaintVolume();
    if(SUCCEEDED(hr)) hr=c_volume->SetOffsetX((float)VolumeX());
    IDCompositionAnimation *alpha=NULL,*offset=NULL;
    if(SUCCEEDED(hr)) hr=c_device->CreateAnimation(&alpha);
    if(SUCCEEDED(hr)) hr=alpha->AddCubic(0,0,12.5f,0,0);
    if(SUCCEEDED(hr)) hr=alpha->End(.08,1);
    if(SUCCEEDED(hr)) hr=e_volume->SetOpacity(alpha);
    if(SUCCEEDED(hr)) hr=c_device->CreateAnimation(&offset);
    if(SUCCEEDED(hr)) {
        const double dur=.25; const int steps=48;
        for(int k=0;SUCCEEDED(hr)&&k<steps;k++) {
            double t0=dur*k/steps,t1=dur*(k+1)/steps,u0=t0/dur,u1=t1/dur;
            double y0=VolumeY()+S(10)*(1-u0)*(1-u0)*(1-u0), y1=VolumeY()+S(10)*(1-u1)*(1-u1)*(1-u1);
            hr=offset->AddCubic(t0,(float)y0,(float)((y1-y0)/(t1-t0)),0,0);
        }
        if(SUCCEEDED(hr)) hr=offset->End(dur,(float)VolumeY());
        if(SUCCEEDED(hr)) hr=c_volume->SetOffsetY(offset);
    }
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    ComRelease(alpha);ComRelease(offset);
    if(FAILED(hr)) {Wh_Log(L"[unified-volume] opening failed 0x%08lx",(unsigned long)hr);CloseVolumeImmediate();}
    InvalidatePane();
}
static void OpenBrightness() {
    if(!c_device || !c_volume || p_state!=SHOWN) return;
    if(!brightnessAvailable || brightnessLevel<0) return;
    brightnessMode=true; KillTimer(p_wnd,kVolumeCloseTimer);
    POINT cursor={};
    brightnessPointerEntered=GetCursorPos(&cursor) && ScreenToClient(p_wnd,&cursor) && VolumeInside(cursor.x,cursor.y);
    volumeOpen=true;volumeClosing=false;volumeDragging=false;volumeMuteHover=false;volumeMuteDown=false;
    tileDown=-1;tileHover=-1;
    HRESULT hr=c_volume->SetContent(s_volume);
    if(SUCCEEDED(hr)) hr=PaintVolume();
    if(SUCCEEDED(hr)) hr=c_volume->SetOffsetX((float)VolumeX());
    IDCompositionAnimation *alpha=NULL,*offset=NULL;
    if(SUCCEEDED(hr)) hr=c_device->CreateAnimation(&alpha);
    if(SUCCEEDED(hr)) hr=alpha->AddCubic(0,0,12.5f,0,0);
    if(SUCCEEDED(hr)) hr=alpha->End(.08,1);
    if(SUCCEEDED(hr)) hr=e_volume->SetOpacity(alpha);
    if(SUCCEEDED(hr)) hr=c_device->CreateAnimation(&offset);
    if(SUCCEEDED(hr)) {
        const double dur=.25; const int steps=48;
        for(int k=0;SUCCEEDED(hr)&&k<steps;k++) {
            double t0=dur*k/steps,t1=dur*(k+1)/steps,u0=t0/dur,u1=t1/dur;
            double y0=VolumeY()+S(10)*(1-u0)*(1-u0)*(1-u0), y1=VolumeY()+S(10)*(1-u1)*(1-u1)*(1-u1);
            hr=offset->AddCubic(t0,(float)y0,(float)((y1-y0)/(t1-t0)),0,0);
        }
        if(SUCCEEDED(hr)) hr=offset->End(dur,(float)VolumeY());
        if(SUCCEEDED(hr)) hr=c_volume->SetOffsetY(offset);
    }
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    ComRelease(alpha);ComRelease(offset);
    if(FAILED(hr)) {Wh_Log(L"[unified-brightness] opening failed 0x%08lx",(unsigned long)hr);CloseVolumeImmediate();}
    InvalidatePane();
}
static void SetVolumeFromY(int y) {
    if(!brightnessMode && !volumeEndpoint) return;
    if(brightnessMode && !brightnessAvailable) return;
    int a=VolumeY()+S(72),b=VolumeY()+S(236);
    int value=std::max(0,std::min(100,(int)std::lround(100.0*(b-y)/std::max(1,b-a))));
    if(brightnessMode) {
        if(value==brightnessLevel) return;
        brightnessLevel=value; QueueBrightness(true,value); InvalidatePane(); return;
    }
    if(value==volumeLevel) return;
    HRESULT hr=volumeEndpoint->SetMasterVolumeLevelScalar(value/100.f,NULL);
    if(FAILED(hr)) Wh_Log(L"[unified-volume] set failed 0x%08lx",(unsigned long)hr);
    PollVolume();InvalidatePane();
}
static void ToggleVolumeMute() {
    if(!volumeEndpoint) return;
    BOOL muted=FALSE;HRESULT hr=volumeEndpoint->GetMute(&muted);
    if(SUCCEEDED(hr)) hr=volumeEndpoint->SetMute(!muted,NULL);
    if(FAILED(hr)) Wh_Log(L"[unified-volume] mute failed 0x%08lx",(unsigned long)hr);
    PollVolume();InvalidatePane();
}

static void OpenNativeNetworkFlyout() {
    const int mods[]={VK_CONTROL,VK_MENU,VK_SHIFT,VK_LWIN,VK_RWIN};
    for(int key:mods) {
        if(GetAsyncKeyState(key)&0x8000) {
            MessageBoxW(p_wnd,L"Release the modifier keys, then try again.",L"Network",MB_OK|MB_ICONINFORMATION);
            return;
        }
    }
    HidePane();
    INPUT in[4]={};
    for(auto& e:in)e.type=INPUT_KEYBOARD;
    in[0].ki.wVk=VK_LWIN;
    in[1].ki.wVk='A';
    in[2].ki.wVk='A';in[2].ki.dwFlags=KEYEVENTF_KEYUP;
    in[3].ki.wVk=VK_LWIN;in[3].ki.dwFlags=KEYEVENTF_KEYUP;
    SetLastError(0);UINT sent=SendInput(4,in,sizeof(INPUT));DWORD error=sent==4?0:GetLastError();
    if(sent!=4) {
        if(sent>0) {INPUT release[2]={};release[0].type=release[1].type=INPUT_KEYBOARD;
            release[0].ki.wVk='A';release[0].ki.dwFlags=KEYEVENTF_KEYUP;
            release[1].ki.wVk=VK_LWIN;release[1].ki.dwFlags=KEYEVENTF_KEYUP;
            SendInput(2,release,sizeof(INPUT));}
        Wh_Log(L"[unified-network] could not send Win+A: sent=%u error=%lu",sent,error);
        MessageBoxW(NULL,L"Windows Quick Settings could not be opened.",L"Network",MB_OK|MB_ICONWARNING);
    } else Wh_Log(L"[unified-network] requested Windows Quick Settings using Win+A");
}

static int DeviceSelectedTopology() {
    UINT32 np=0,nm=0; LONG r=GetDisplayConfigBufferSizes(QDC_DATABASE_CURRENT,&np,&nm);
    if(r!=ERROR_SUCCESS || !np || !nm) return -1;
    std::vector<DISPLAYCONFIG_PATH_INFO> paths(np);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(nm);
    DISPLAYCONFIG_TOPOLOGY_ID topology=(DISPLAYCONFIG_TOPOLOGY_ID)0;
    r=QueryDisplayConfig(QDC_DATABASE_CURRENT,&np,paths.data(),&nm,modes.data(),&topology);
    if(r!=ERROR_SUCCESS) {Wh_Log(L"[devices] topology query failed %ld",r);return -1;}
    switch(topology) {
        case DISPLAYCONFIG_TOPOLOGY_INTERNAL:return 0;
        case DISPLAYCONFIG_TOPOLOGY_CLONE:return 1;
        case DISPLAYCONFIG_TOPOLOGY_EXTEND:return 2;
        case DISPLAYCONFIG_TOPOLOGY_EXTERNAL:return 3;
        default:return -1;
    }
}
static HRESULT PaintDevicesTitle() {
    int w=std::max(1,c_w-S(TITLE_X)), h=S(TITLE_H);
    SurfaceDraw d;HRESULT hr=d.Start(s_devicesTitle,w,h,0,true);
    if(SUCCEEDED(hr)) {
        d.brush->SetColor(Col(RGB(255,255,255)));
        if(devPage) {
            float cx=(float)S(15),cy=(float)S(18),rad=(float)S(14),t=(float)std::max(1,S(2));
            bool hover=devHover==10, down=devDown==10 && hover;
            if(hover && !down) {
                d.brush->SetColor(Col(RGB(255,255,255),.24f));
                c_ctx->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx,cy),rad,rad),d.brush);
            }
            d.brush->SetColor(Col(RGB(255,255,255)));
            if(f_devicesBack) {
                const wchar_t* glyph=down ? L"\xE0B3" : L"\xE0BA";
                c_ctx->DrawText(glyph,1,f_devicesBack,D2D1::RectF(0,0,(float)S(30),(float)h),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else {
                c_ctx->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx,cy),rad,rad),d.brush,t);
                c_ctx->DrawLine(D2D1::Point2F(S(9),cy),D2D1::Point2F(S(22),cy),d.brush,t);
                c_ctx->DrawLine(D2D1::Point2F(S(9),cy),D2D1::Point2F(S(15),cy-S(6)),d.brush,t);
                c_ctx->DrawLine(D2D1::Point2F(S(9),cy),D2D1::Point2F(S(15),cy+S(6)),d.brush,t);
            }
        }
        const wchar_t* title=devPage==0?L"Devices":devPage==1?L"Play":devPage==2?L"Print":L"Project";
        c_ctx->DrawText(title,(UINT32)wcslen(title),f_title,D2D1::RectF((float)S(devPage?40:0),0,(float)w,(float)h),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    return d.Finish(hr);
}
static COLORREF DevicesHoverColor(COLORREF panel) {
    COLORREF active=VolumeTrackColor(panel);
    auto lerp=[](int a,int b,double amount)->int { return std::max(0,std::min(255,(int)std::lround(a+(b-a)*amount))); };
    return RGB(lerp(GetRValue(panel),GetRValue(active),.49),
               lerp(GetGValue(panel),GetGValue(active),.304),
               lerp(GetBValue(panel),GetBValue(active),.571));
}
static HRESULT PaintDevicesBody() {
    SurfaceDraw d;HRESULT hr=d.Start(s_devicesBody,c_w,c_h,0,true);
    if(SUCCEEDED(hr)) {
        const wchar_t* caption=devPage==3?L"Project to a connected screen":L"Desktop";
        d.brush->SetColor(Col(RGB(255,255,255)));
        c_ctx->DrawText(caption,(UINT32)wcslen(caption),f_row,D2D1::RectF((float)S(40),(float)S(84),(float)(c_w-S(40)),(float)S(105)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        if(devPage==1 || devPage==2) {
            const wchar_t* text=devPage==1?L"You can only play from apps.":L"You can only print from apps.";
            c_ctx->DrawText(text,(UINT32)wcslen(text),f_row,D2D1::RectF((float)S(40),(float)S(120),(float)(c_w-S(40)),(float)S(150)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        } else {
            const wchar_t* devNames[]={L"Play",L"Print",L"Project"};
            const wchar_t* projNames[]={L"PC screen only",L"Duplicate",L"Extend",L"Second screen only"};
            const bool proj=devPage==3;int count=proj?4:3;
            for(int i=0;i<count;i++) {
                if(!proj && i==devPressed) continue;
                int top=proj?124+120*i:115+80*i,height=proj?120:80;
                if(i==devHover || i==devDown || (proj && i==devSelected)) {
                    COLORREF fill=proj ? VolumeTrackColor(g_color) : DevicesHoverColor(g_color);
                    d.brush->SetColor(Col(fill, proj && i==devDown ? 0.85f:1.f));
                    c_ctx->FillRectangle(D2D1::RectF(0,(float)S(top),(float)c_w,(float)S(top+height)),d.brush);
                }
                d.brush->SetColor(Col(RGB(255,255,255)));
                ID2D1Bitmap* b=proj?b_projection[i]:b_devices[i];
                if(b) {
                    int iconTop=proj?top+31:top+20, width=proj?90:40, ih=proj?60:40;
                    c_ctx->DrawBitmap(b,D2D1::RectF((float)S(40),(float)S(iconTop),(float)S(40+width),(float)S(iconTop+ih)),1.f,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                }
                const wchar_t* name=proj?projNames[i]:devNames[i];
                c_ctx->DrawText(name,(UINT32)wcslen(name),f_row,D2D1::RectF((float)S(proj?140:100),(float)S(proj?top+32:top+20),(float)(c_w-S(30)),(float)S(proj?top+72:top+60)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }
    return d.Finish(hr);
}
static int DeviceHit(int x,int y) {
    if(x<0 || x>=S(PANEL_W)) return -1;
    if(devPage && x>=S(40) && x<S(75) && y>=S(25) && y<S(72)) return 10;
    if(devPage==0 && y>=S(115) && y<S(355)) return std::min(2,(y-S(115))/std::max(1,S(80)));
    if(devPage==3 && y>=S(124) && y<S(604)) return std::min(3,(y-S(124))/std::max(1,S(120)));
    return -1;
}
static void DevicePage(int page) {
    devPage=page;devHover=devDown=-1;
    if(page==3) devSelected=DeviceSelectedTopology();
    HRESULT hr=PaintDevicesTitle(); if(SUCCEEDED(hr)) hr=PaintDevicesBody();
    if(SUCCEEDED(hr)) hr=StartDevicesContent();
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) Wh_Log(L"[devices] page transition failed 0x%08lx",(unsigned long)hr);
}
static HRESULT PaintDevicePressRow(int index) {
    SurfaceDraw d;HRESULT hr=d.Start(s_devicesPressed,c_w,S(80),0,true);
    if(SUCCEEDED(hr)) {
        d.brush->SetColor(Col(DevicesHoverColor(g_color)));
        c_ctx->FillRectangle(D2D1::RectF(0,0,(float)c_w,(float)S(80)),d.brush);
        d.brush->SetColor(Col(RGB(255,255,255)));
        if(b_devices[index])
            c_ctx->DrawBitmap(b_devices[index],D2D1::RectF((float)S(40),(float)S(20),(float)S(80),(float)S(60)),1.f,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        const wchar_t* names[]={L"Play",L"Print",L"Project"};
        c_ctx->DrawText(names[index],(UINT32)wcslen(names[index]),f_row,
            D2D1::RectF((float)S(100),(float)S(20),(float)(c_w-S(30)),(float)S(60)),d.brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    return d.Finish(hr);
}
static HRESULT AnimateDeviceScale(float from,float to,double duration) {
    if(!c_device || !t_devicesPressed) return E_FAIL;
    IDCompositionAnimation* a=NULL;HRESULT hr=c_device->CreateAnimation(&a);
    for(int i=0;SUCCEEDED(hr) && i<20;i++) {
        double t0=duration*i/20,t1=duration*(i+1)/20,u0=t0/duration,u1=t1/duration;
        double v0=from+(to-from)*(1-(1-u0)*(1-u0)*(1-u0));
        double v1=from+(to-from)*(1-(1-u1)*(1-u1)*(1-u1));
        hr=a->AddCubic(t0,(float)v0,(float)((v1-v0)/(t1-t0)),0,0);
    }
    if(SUCCEEDED(hr)) hr=a->End(duration,to);
    if(SUCCEEDED(hr)) hr=t_devicesPressed->SetScaleX(a);
    if(SUCCEEDED(hr)) hr=t_devicesPressed->SetScaleY(a);
    ComRelease(a);return hr;
}
static void CancelDevicePress() {
    if(p_wnd) KillTimer(p_wnd,kDevicePressTimer);
    devPressed=devPending=-1;devPressHeld=devReturning=false;devDown=-1;
    if(c_devicesPressed) c_devicesPressed->SetContent(NULL);
    if(p_wnd && GetCapture()==p_wnd) ReleaseCapture();
}
static bool StartDevicePress(int index) {
    if(index<0 || index>2 || !c_devicesPressed || !s_devicesPressed || !t_devicesPressed) return false;
    devPressed=index;devPressHeld=true;devReturning=false;devPending=-1;devPressStart=NowMs();
    HRESULT hr=c_devicesPressed->SetOffsetY((float)S(115+80*index));
    if(SUCCEEDED(hr)) hr=t_devicesPressed->SetCenterX((float)c_w/2.f);
    if(SUCCEEDED(hr)) hr=t_devicesPressed->SetCenterY((float)S(80)/2.f);
    if(SUCCEEDED(hr)) hr=PaintDevicePressRow(index);
    if(SUCCEEDED(hr)) hr=c_devicesPressed->SetContent(s_devicesPressed);
    if(SUCCEEDED(hr)) hr=PaintDevicesBody();
    if(SUCCEEDED(hr)) hr=AnimateDeviceScale(1.f,.976f,.11);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr)) {
        Wh_Log(L"[devices] press animation start failed 0x%08lx",(unsigned long)hr);
        devPressed=-1;devPressHeld=false;c_devicesPressed->SetContent(NULL);InvalidatePane();return false;
    }
    return true;
}
static void FinishDevicePress() {
    if(p_wnd) KillTimer(p_wnd,kDevicePressTimer);
    int action=devPending;
    devPending=-1;devPressed=-1;devReturning=devPressHeld=false;
    if(c_devicesPressed) c_devicesPressed->SetContent(NULL);
    if(c_device) c_device->Commit();
    InvalidatePane();
    if(action>=0 && action<3 && p_mode==MODE_DEVICES && devPage==0 && p_state==SHOWN)
        DevicePage(action+1);
}
static void EndDevicePress(int action) {
    if(devPressed<0) return;
    devPressHeld=false;devReturning=true;devPending=action;
    double u=std::max(0.0,std::min(1.0,(NowMs()-devPressStart)/110.0));
    float current=(float)(1.0-.024*(1-(1-u)*(1-u)*(1-u)));
    HRESULT hr=AnimateDeviceScale(current,1.f,.14);
    if(SUCCEEDED(hr)) hr=c_device->Commit();
    if(FAILED(hr) || !SetTimer(p_wnd,kDevicePressTimer,165,NULL)) FinishDevicePress();
}

static void DeviceApplyTopology(int index) {
    const UINT32 flags[]={SDC_TOPOLOGY_INTERNAL,SDC_TOPOLOGY_CLONE,SDC_TOPOLOGY_EXTEND,SDC_TOPOLOGY_EXTERNAL};
    if(index<0 || index>3) return;
//yes pepole can make mods using ai like me on 2 monts ago but bruh i don't want that bs way anyway
//but comminuty is hate me because of that Ep build
//waht's wrong with me why i'm speaking shit on the code
//just do you work dude
//be chill 
    LONG result=SetDisplayConfig(0,NULL,0,NULL,SDC_APPLY | flags[index]);
    Wh_Log(L"[devices] SetDisplayConfig index=%d result=%ld",index,result);
    if(result!=ERROR_SUCCESS) {
        wchar_t text[180];_snwprintf(text,180,L"Windows could not apply this display mode (error %ld). Check that the second screen is connected.",result);
        text[179]=0;MessageBoxW(p_wnd,text,L"Project",MB_OK|MB_ICONWARNING);
        devSelected=DeviceSelectedTopology();InvalidatePane();return;
    }
    devSelected=DeviceSelectedTopology();
    HidePane();
}
static LRESULT DevicesInput(HWND h,UINT msg,WPARAM wp,LPARAM lp,bool* handled) {
    *handled=true;
    switch(msg) {
      case WM_KEYDOWN:
        if(wp==VK_ESCAPE) {CancelDevicePress();if(devPage)DevicePage(0);else HidePane();return 0;}
        *handled=false;return 0;
      case WM_TIMER:
        if(wp==kDevicePressTimer) {FinishDevicePress();return 0;}
        *handled=false;return 0;
      case WM_MOUSEMOVE: {
        int hit=DeviceHit((int)(short)LOWORD(lp),(int)(short)HIWORD(lp));
        if(hit!=devHover) {devHover=hit;InvalidatePane();}
        TRACKMOUSEEVENT t={sizeof(t),TME_LEAVE,h,0};TrackMouseEvent(&t);return 0;}
      case WM_MOUSELEAVE:devHover=-1;InvalidatePane();return 0;
      case WM_LBUTTONDOWN:
        if(p_state!=SHOWN || devReturning) return 0;
        devDown=DeviceHit((int)(short)LOWORD(lp),(int)(short)HIWORD(lp));
        if(devDown>=0) {
            SetCapture(h);
            if(devPage==0 && devDown<3) StartDevicePress(devDown);
            InvalidatePane();
        }
        return 0;
      case WM_LBUTTONUP: {
        if(devReturning) return 0;
        int hit=DeviceHit((int)(short)LOWORD(lp),(int)(short)HIWORD(lp)),down=devDown;
        devDown=-1;bool animated=devPressed>=0 && devPressHeld;devPressHeld=false;
        if(GetCapture()==h)ReleaseCapture();InvalidatePane();
        if(animated) {EndDevicePress(down>=0 && hit==down ? down : -1);return 0;}
        if(down<0 || hit!=down)return 0;
        if(hit==10) DevicePage(0);
        else if(devPage==0) DevicePage(hit+1);
        else if(devPage==3) DeviceApplyTopology(hit);
        return 0;}
      case WM_CAPTURECHANGED:
        devDown=-1;
        if(devPressHeld && devPressed>=0) {devPressHeld=false;EndDevicePress(-1);}
        InvalidatePane();return 0;
      case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_MOUSEWHEEL:return 0;
      default:*handled=false;return 0;
    }
}

static LRESULT SettingsInput(HWND h,UINT msg,WPARAM wp,LPARAM lp,bool* handled) {
    if(settingsMenu!=SM_NONE) {
        bool used=false;LRESULT r=HandleSettingsMenu(h,msg,wp,lp,&used);
        if(used){*handled=true;return r;}
    }
    *handled=true;
    switch(msg) {
    case WM_KEYDOWN:
        if(wp==VK_ESCAPE) {if(volumeOpen) BeginVolumeClose();else HidePane();return 0;}
        *handled=false;return 0;
    case WM_MOUSEMOVE: {
        int x=(short)LOWORD(lp),y=(short)HIWORD(lp);
        if(volumeOpen && !volumeClosing) {
            if(volumeDragging) SetVolumeFromY(y);
            if(brightnessMode) {
                if(VolumeInside(x,y)) brightnessPointerEntered=true;
                else if(brightnessPointerEntered && !volumeDragging) {BeginVolumeClose();return 0;}
            }
            bool hover=!brightnessMode && VolumeMuteInside(x,y);if(hover!=volumeMuteHover) {volumeMuteHover=hover;InvalidatePane();}
        } else if(!volumeOpen) {
            int row=SettingsRowAt(x,y),tile=SettingsTileAt(x,y);
            if(row!=settingsHover || tile!=tileHover) {settingsHover=row;tileHover=tile;InvalidatePane();}
        }
        TRACKMOUSEEVENT t={sizeof(t),TME_LEAVE,h,0};TrackMouseEvent(&t);return 0;
    }
    case WM_MOUSELEAVE:
        settingsHover=-1;tileHover=-1;volumeMuteHover=false;
        if(brightnessMode && volumeOpen && !volumeClosing && !volumeDragging) BeginVolumeClose();
        InvalidatePane();return 0;
    case WM_LBUTTONDOWN: {
        int x=(short)LOWORD(lp),y=(short)HIWORD(lp);
        if(volumeOpen) {
            if(volumeClosing) return 0;
            if(!brightnessMode && VolumeMuteInside(x,y)) {volumeMuteDown=true;SetCapture(h);InvalidatePane();}
            else if(VolumeInside(x,y) && y>=VolumeY()+S(60)) {volumeDragging=true;SetCapture(h);SetVolumeFromY(y);InvalidatePane();}
            else if(!VolumeInside(x,y)) BeginVolumeClose();
            return 0;
        }
        if(p_state!=SHOWN || p_switchWaiting || settingsPending>=0) return 0;
        int tile=SettingsTileAt(x,y);
        if(tile>=0) {tileDown=tile;tileHover=tile;SetCapture(h);InvalidatePane();return 0;}
        StartSettingsPress(SettingsRowAt(x,y));return 0;
    }
    case WM_LBUTTONUP: {
        int x=(short)LOWORD(lp),y=(short)HIWORD(lp);
        if(volumeOpen && !volumeClosing) {
            if(volumeDragging) {
                SetVolumeFromY(y);volumeDragging=false;
                if(GetCapture()==h)ReleaseCapture();
                if(!brightnessMode || !VolumeInside(x,y)) BeginVolumeClose();
                else {brightnessPointerEntered=true;InvalidatePane();}
            }
            else if(volumeMuteDown) {bool over=VolumeMuteInside(x,y);volumeMuteDown=false;if(GetCapture()==h)ReleaseCapture();if(over){ToggleVolumeMute();BeginVolumeClose();} else InvalidatePane();}
            return 0;
        }
        if(tileDown>=0) {
            int id=tileDown; bool over=SettingsTileAt(x,y)==id;tileDown=-1;
            if(GetCapture()==h) ReleaseCapture();InvalidatePane();
            if(over && id==0) OpenNativeNetworkFlyout();
            else if(over && id==1 && volumeAvailable) OpenVolume();
            else if(over && id==2 && brightnessAvailable) OpenBrightness();
            else if(over && id==3 && notificationsAvailable) {
                if(notificationsActive)NotificationRequest(0);else OpenSettingsMenu(SM_NOTIFICATIONS);
            }
            else if(over && id==4) OpenSettingsMenu(SM_POWER);
            else if(over && id==5 && keyboardChoices.size()>1) OpenSettingsMenu(SM_KEYBOARD);
            return 0;
        }
        if(settingsMouseDown) {
            int i=settingsPressed;bool over=SettingsRowAt(x,y)==i;
            EndSettingsPress(); if(over) settingsPending=i;
            if(!SetTimer(h,kSettingPressTimer,165,NULL)) {int action=settingsPending;settingsPending=-1;ResetSettingsPress();if(action>=0)RunSettingsAction(action);}
            InvalidatePane();
        } return 0;
    }
    case WM_CAPTURECHANGED:
        if(settingsMouseDown) ResetSettingsPress();
        if(tileDown>=0 || volumeDragging || volumeMuteDown) {tileDown=-1;volumeDragging=false;volumeMuteDown=false;InvalidatePane();}
        return 0;
    case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_MOUSEWHEEL: return 0;
    case WM_TIMER:
        if(wp==kVolumePollTimer) {
            bool changed=PollVolume();
            if(settingsMenu==SM_NONE && RefreshKeyboard())changed=true;
            if(changed)InvalidatePane();return 0;
        }
        if(wp==kVolumeCloseTimer) {KillTimer(h,kVolumeCloseTimer);CloseVolumeImmediate();if(c_device)c_device->Commit();InvalidatePane();return 0;}
        if(wp==kSettingPressTimer) {KillTimer(h,kSettingPressTimer);int action=settingsPending;settingsPending=-1;ResetSettingsPress();InvalidatePane();if(action>=0)RunSettingsAction(action);return 0;}
        *handled=false;return 0;
    default: *handled=false;return 0;
    }
}
static LRESULT CALLBACK PaneProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if(msg==kNotifyResult) {
        if(wp==1) {
            notificationsAvailable=(int)lp>=0;notificationsActive=(int)lp>0;
            if(settingsMenu==SM_NOTIFICATIONS && (!notificationsAvailable || notificationsActive))CloseSettingsMenu();
            if(p_mode==MODE_SETTINGS && p_state!=HIDDEN)InvalidatePane();
        } else if(wp==2) {
            const wchar_t* text=lp==2 ? L"Do not disturb is already controlled by Windows or an automatic rule. Change it in Windows notification settings." : L"Windows could not change notification settings. See the Windhawk log.";
            MessageBoxW(h,text,L"Notifications",MB_OK|MB_ICONWARNING);
        }
        return 0;
    }
    if(msg==kBrightResult) {
        if((unsigned)wp==brightSeq && p_mode==MODE_SETTINGS && p_state!=HIDDEN && p_state!=HIDING) {
            int result=(int)lp;
            if(result==-2) {
                Wh_Log(L"[brightness] set failed; keeping the control available while reading the actual level");
                QueueBrightness(false,0);
                return 0;
            }
            brightnessAvailable=result>=0 && result<=100;
            if(!volumeDragging || !brightnessMode || !brightnessAvailable) brightnessLevel=brightnessAvailable ? result : -1;
            if(!brightnessAvailable && brightnessMode && volumeOpen) BeginVolumeClose();
            InvalidatePane();
        }
        return 0;
    }
    if(msg==WM_TIMER) {
        if(wp==kScopeFadeTimer){FinishScopeFade();return 0;}
        if(wp==kContextFadeTimer){FinishContextFade();return 0;}
        if(wp==kSettingsFadeTimer){FinishSettingsFade();return 0;}
        if(wp==kDeviceSwitchPhaseTimer){FinishDevicePanelSwitch();return 0;}
        if(wp==kMenuActionTimer){KillTimer(h,kMenuActionTimer);RunMenuAction();return 0;}
        if(wp==kKeyboardDispatchTimer){KillTimer(h,kKeyboardDispatchTimer);DispatchKeyboardRequest();return 0;}
        if(wp==kKeyboardVerifyTimer){KillTimer(h,kKeyboardVerifyTimer);KeyboardVerify(true);return 0;}
        if(wp==kKeyboardFinalTimer){KillTimer(h,kKeyboardFinalTimer);KeyboardVerify(false);return 0;}
    }
    if(menuPendingAction>=0 && (msg==WM_LBUTTONDOWN || msg==WM_LBUTTONUP || msg==WM_RBUTTONDOWN || msg==WM_RBUTTONUP || msg==WM_KEYDOWN))return 0;
    if(msg==kNativeDismissMessage) {KillTimer(h,kMenuActionTimer);menuPendingAction=-1;DismissForNative(); return 1;}
    if(msg==kDevicesOpenMessage) {
        Wh_Log(L"[devices] opening custom desktop pane, state=%d mode=%d",(int)p_state,(int)p_mode);
        if(!p_deviceSwitchPending && (p_mode!=MODE_DEVICES || p_state==HIDDEN || p_state==HIDING)) {
            devPage=0;devHover=devDown=-1;devSelected=-1;
        }
        if(!RequestPanel(MODE_DEVICES)) Wh_Log(L"[devices] panel request failed");
        return 1;
    }
    if(msg==WM_TIMER && wp==kSwitchTimer) {
        KillTimer(h,kSwitchTimer); p_switchWaiting=false;
        if(p_mode==MODE_SEARCH && (p_state==SHOWN || p_state==SHOWING)) {
            if(p_state==SHOWN) {PlaceEdit(0); RestoreEditAfterFlyout(true);}
        } else if(p_mode==MODE_DEVICES && (p_state==SHOWN || p_state==SHOWING) && c_device) {
            HRESULT hr=e_devicesTitle ? e_devicesTitle->SetOpacity(1.f) : E_FAIL;
            if(SUCCEEDED(hr)) hr=e_devicesBody ? e_devicesBody->SetOpacity(1.f) : E_FAIL;
            if(SUCCEEDED(hr)) hr=c_devicesTitle->SetOffsetX((float)S(TITLE_X));
            if(SUCCEEDED(hr)) hr=c_devicesBody->SetOffsetX(0.f);
            if(SUCCEEDED(hr)) hr=c_device->Commit();
            if(FAILED(hr)) Wh_Log(L"[devices] final visual state failed 0x%08lx",(unsigned long)hr);
        } return 0;
    }
    if((p_deviceSwitchPending || (p_switchWaiting && (p_mode==MODE_SEARCH || p_mode==MODE_DEVICES))) &&
       (msg==WM_LBUTTONDOWN || msg==WM_LBUTTONUP || msg==WM_RBUTTONDOWN || msg==WM_RBUTTONUP)) return 0;
    if(p_mode==MODE_DEVICES) {
        bool handled=false; LRESULT result=DevicesInput(h,msg,wp,lp,&handled);
        if(handled) return result;
    }
    if(p_mode==MODE_SETTINGS) {
        bool handled=false; LRESULT result=SettingsInput(h,msg,wp,lp,&handled);
        if(handled) return result;
    }
    switch (msg) {
    case WM_CREATE:
        p_wnd = h;
        p_edit = CreateWindowExW(WS_EX_LAYERED, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                 0, 0, 10, 10, h, (HMENU)(INT_PTR)ID_EDIT,
                                 ((CREATESTRUCTW*)lp)->hInstance, NULL);
        if (!p_edit) return -1;
        if (!SetLayeredWindowAttributes(p_edit, 0, 255, LWA_ALPHA))
            Wh_Log(L"[search-pane] layered EDIT setup failed: %lu", GetLastError());
        p_editProc = (WNDPROC)SetWindowLongPtrW(p_edit, GWLP_WNDPROC, (LONG_PTR)EditProc);
        return 0;
    case WM_CONTEXTMENU:
        if ((HWND)wp==p_edit && !p_contextOpen && !p_scopeOpen) {
            POINT pt={(int)(short)LOWORD(lp),(int)(short)HIWORD(lp)};
            if (pt.x==-1 && pt.y==-1) { RECT r={}; GetWindowRect(p_edit,&r); pt.x=r.left; pt.y=r.top; }
            ShowEditContextMenu(pt); return 0;
        }
        break;
    case WM_INITMENUPOPUP:
    case WM_DRAWITEM:
    case WM_MEASUREITEM:
    case WM_MENUCHAR:
        if (p_shellMenu3) {
            LRESULT result = 0;
            if (SUCCEEDED(p_shellMenu3->HandleMenuMsg2(msg, wp, lp, &result))) return result;
        } else if (p_shellMenu2 && msg != WM_MENUCHAR) {
            if (SUCCEEDED(p_shellMenu2->HandleMenuMsg(msg, wp, lp))) return 0;
        }
        break;
    case kContextResultsMessage:
        if (p_contextOpen) p_contextResultsPending=true;
        else if (p_edit && (p_state == SHOWING || p_state == SHOWN)) UpdateResults();
        return 0;
    case kIndexReadyMessage:
        AcceptIndexResults();
        if (p_contextOpen) p_contextResultsPending=true;
        else if (p_edit && (p_state == SHOWING || p_state == SHOWN)) UpdateResults();
        return 0;
    case kModernReadyMessage:
        FinishModernSettingsScan();
        if (p_contextOpen) p_contextResultsPending=true;
        else if (p_edit && (p_state==SHOWING || p_state==SHOWN) && GetWindowTextLengthW(p_edit)>0) UpdateResults();
        return 0;
    case kAppsReadyMessage:
        FinishAppScan();
        if (p_contextOpen) p_contextResultsPending=true;
        else if (p_edit && (p_state == SHOWING || p_state == SHOWN) && GetWindowTextLengthW(p_edit) > 0) UpdateResults();
        return 0;
    case WM_KEYDOWN:
    case WM_CHAR:
        if (p_editHiddenForFlyout && p_edit) return SendMessageW(p_edit,msg,wp,lp);
        break;
    case WM_ERASEBKGND: return 1;
    case WM_COMMAND:
        if (LOWORD(wp) == ID_EDIT && HIWORD(wp) == EN_CHANGE) UpdateResults();
        return 0;
    case WM_CTLCOLOREDIT: {
        HDC dc = (HDC)wp;
        bool focused = GetFocus() == p_edit;
        SetTextColor(dc, RGB(0, 0, 0));
        SetBkColor(dc, focused ? RGB(255, 255, 255) : p_rest);
        HBRUSH br = focused ? p_bWhite : p_bRest;
        return (LRESULT)(br ? br : (HBRUSH)GetStockObject(WHITE_BRUSH));
    }
    case WM_ACTIVATE:
        if (LOWORD(wp) == WA_INACTIVE && !p_shellMenuOpen && NowMs() > p_graceUntil && (p_state == SHOWN || p_state == SHOWING)) {
            Wh_Log(L"[settings-keyboard] pane deactivated next=%p fg=%p switching=%d",(HWND)lp,GetForegroundWindow(),(int)keyboardSwitchInProgress);
            HidePane();
        }
        return 0;
    case WM_MOUSEWHEEL:
        if (!p_scopeOpen && !p_contextOpen) WheelScroll(wp);
        return 0;
    case WM_MOUSEMOVE: {
        int x=(int)(short)LOWORD(lp), y=(int)(short)HIWORD(lp);
        if (p_contextOpen) {
            int i=ContextAt(x,y);
            if (i!=p_contextHover) { p_contextHover=i; InvalidatePane(); }
            TRACKMOUSEEVENT t={sizeof(t),TME_LEAVE,h,0}; TrackMouseEvent(&t);
            return 0;
        }
        if (p_scrollArrowDir) {
            int rel=y-S(LIST_Y), view=ScrollViewport(), button=S(16);
            bool inside=x>=S(PANEL_W-18) && x<S(PANEL_W) &&
                (p_scrollArrowDir<0 ? (rel>=0 && rel<button) : (rel>=view-button && rel<view));
            if (inside!=p_scrollArrowInside) { p_scrollArrowInside=inside; InvalidatePane(); }
            return 0;
        }
        if (p_scrollDrag) {
            ScrollGeometry g=GetScrollGeometry();
            if (g.travel>0) ScrollTo(p_dragStartScroll+(int)((long long)(y-p_dragStartY)*ScrollMax()/g.travel));
            return 0;
        }
        bool overBar=!p_scopeOpen && ScrollMax()>0 && x>=S(PANEL_W-18) && x<S(PANEL_W) && y>=S(LIST_Y) && y<p_h;
        if (overBar != p_scrollHover) { p_scrollHover=overBar; InvalidatePane(); }
        if (overBar) {
            if (p_hover!=-1) { p_hover=-1; InvalidatePane(); }
            TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, h, 0}; TrackMouseEvent(&t);
            return 0;
        }
        if (p_scopeOpen) {
            int i = ScopeAt((int)(short)LOWORD(lp), (int)(short)HIWORD(lp));
            if (i != p_scopeHover) { p_scopeHover=i; InvalidatePane(); }
            TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, h, 0}; TrackMouseEvent(&t);
            return 0;
        }
        int i = RowAt((int)(short)HIWORD(lp));
        if (i != p_hover) {
            p_hover = i; PrefetchContextRow(i); InvalidatePane();
            TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
        }
        return 0;
    }
    case WM_MOUSELEAVE: p_hover = -1; p_scopeHover = -1; p_contextHover = -1; if (p_scrollArrowDir) p_scrollArrowInside=false; if (!p_scrollDrag && !p_scrollArrowDir) p_scrollHover=false; InvalidatePane(); return 0;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN: {
        int x=(int)(short)LOWORD(lp), y=(int)(short)HIWORD(lp);
        if (p_contextOpen) { if (msg == WM_LBUTTONDOWN) { p_contextPointerDown=true; p_contextDownIndex=ContextAt(x,y); } return 0; }
        if (msg == WM_LBUTTONDOWN && !p_scopeOpen && ScrollMax()>0 && x>=S(PANEL_W-18) && x<S(PANEL_W) && y>=S(LIST_Y) && y<p_h) {
            if (p_pressed>=0) ResetPress();
            p_scrollHover=true;
            ScrollGeometry g=GetScrollGeometry(); int rel=y-S(LIST_Y);
            int dir=(g.button && rel<g.button) ? -1 : ((g.button && rel>=g.track-g.button) ? 1 : 0);
            if (dir) {
                p_scrollArrowDir=dir; p_scrollArrowInside=true; SetCapture(h);
                ScrollTo(p_scroll+dir*S(ROW_H));
                SetTimer(h,kScrollArrowTimer,350,NULL); InvalidatePane();
            } else if (rel >= g.offset && rel < g.offset+g.thumb) {
                p_scrollDrag=true; p_scrollHover=true; p_dragStartY=y; p_dragStartScroll=p_scroll;
                SetCapture(h); InvalidatePane();
            } else ScrollTo(p_scroll+(rel<g.offset ? -ScrollViewport() : ScrollViewport()));
            return 0;
        }
        if (!p_scopeOpen) {
            int i=RowAt(y);
            if (i >= 0) BeginRowPress(i, msg == WM_LBUTTONDOWN ? 1 : 2);
        }
        return 0;
    }
    case WM_CAPTURECHANGED:
        if (p_scrollArrowDir) { KillTimer(h,kScrollArrowTimer); p_scrollArrowDir=0; p_scrollArrowInside=false; InvalidatePane(); }
        if (p_scrollDrag) { p_scrollDrag=false; InvalidatePane(); }
        if (p_mouseDown) { ResetPress(); InvalidatePane(); }
        return 0;
    case WM_RBUTTONUP: {
        int x = (int)(short)LOWORD(lp), y = (int)(short)HIWORD(lp);
        if (p_contextOpen) { CloseContextMenu(); return 0; }
        if (p_scopeOpen) { CloseScopeMenu(); return 0; }
        if (p_mouseDown && p_pressButton == 2) {
            int i=p_pressed; bool over=(RowAt(y)==i && x>=0 && x<S(PANEL_W));
            EndRowPress();
            if (over) { POINT pt={x,y}; ClientToScreen(h,&pt); ShowRowContextMenu(i,pt); }
        }
        return 0;
    }
    case WM_LBUTTONUP: {
        int x = (int)(short)LOWORD(lp), y = (int)(short)HIWORD(lp);
        if (p_contextOpen) { p_contextPointerDown=false; int selected=ContextAt(x,y); if (selected>=0 && selected==p_contextDownIndex) ExecuteContext(selected); else CloseContextMenu(); return 0; }
        if (p_scrollArrowDir) {
            KillTimer(h,kScrollArrowTimer); p_scrollArrowDir=0; p_scrollArrowInside=false;
            if (GetCapture()==h) ReleaseCapture();
            p_scrollHover=(x>=S(PANEL_W-18) && x<S(PANEL_W) && y>=S(LIST_Y) && y<p_h);
            InvalidatePane(); return 0;
        }
        if (p_scrollDrag) {
            p_scrollDrag=false; if (GetCapture()==h) ReleaseCapture();
            p_scrollHover=(x>=S(PANEL_W-18) && x<S(PANEL_W) && y>=S(LIST_Y) && y<p_h);
            InvalidatePane(); return 0;
        }
        if (p_scopeOpen) {
            int n=ScopeAt(x,y);
            Wh_Log(L"[scope-fix] scope click x=%d y=%d item=%d hidden=%d visible=%d",x,y,n,(int)p_editHiddenForFlyout,(int)IsWindowVisible(p_edit));
            if (n>=0) ChooseScope(n);
            else {
                bool inside=x>=S(SCOPE_X) && x<S(SCOPE_X+SCOPE_W) &&
                            y>=S(SCOPE_Y) && y<S(SCOPE_Y+SCOPE_H);
                if (!inside) CloseScopeMenu();
            }
            return 0;
        }
        if (p_mouseDown && p_pressButton == 1) {
            int i=p_pressed; bool over=(RowAt(y)==i && x>=0 && x<S(PANEL_W));
            EndRowPress();
            if (over) RunRow(i);
            return 0;
        }
        if (x >= S(31) && x < S(314) && y >= S(74) && y < S(115)) { OpenScopeMenu(); return 0; }
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps; BeginPaint(h, &ps); EndPaint(h, &ps); return 0;
    }
    case kRefreshMessage: {
        c_refreshPosted = false;
        HRESULT hr = GfxRefresh();
        if (FAILED(hr)) Wh_Log(L"[search-pane] surface refresh failed: 0x%08lx", (unsigned long)hr);
        return 0;
    }
    case WM_TIMER:
        if (wp == kScrollArrowTimer) {
            if (!p_scrollArrowDir || GetCapture()!=h) { KillTimer(h,kScrollArrowTimer); return 0; }
            if (p_scrollArrowInside) ScrollTo(p_scroll+p_scrollArrowDir*S(ROW_H));
            SetTimer(h,kScrollArrowTimer,55,NULL);
            return 0;
        }
        if (wp == kEditRestoreTimer) {
            KillTimer(h,kEditRestoreTimer);
            if (p_editRestorePending && p_state==SHOWN && !p_scopeOpen && !p_contextOpen && !scopeFading && !contextFading) {
                p_editRestorePending=false; PlaceEdit(0); RestoreEditAfterFlyout(true);
                RedrawWindow(p_edit,NULL,NULL,RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
                InvalidatePane();
            } else p_editRestorePending=false;
            return 0;
        }
        if (wp == kIndexTimer) { KillTimer(h,kIndexTimer); if (g_indexWake) SetEvent(g_indexWake); return 0; }
        if (wp == kPressTimer) { KillTimer(h,kPressTimer); ResetPress(); InvalidatePane(); return 0; }
        if (wp == kMotionTimer) {
            KillTimer(h, kMotionTimer);
            p_animating = false;
            if (p_state == SHOWING) {
                p_state = SHOWN;
                if(p_mode==MODE_SEARCH && !p_switchWaiting) {
                    PlaceEdit(0); RestoreEditAfterFlyout(true);
                    RedrawWindow(p_edit, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
                }
                InvalidatePane();
            } else if (p_state == HIDING) {
                ShowWindow(h, SW_HIDE);
                p_state = HIDDEN;
                ClearRows(); GfxRelease();
            }
            return 0;
        }
        break;
    case WM_CLOSE: DestroyWindow(h); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static DWORD WINAPI UiThread(LPVOID) {
    MSG initialMessage;
    PeekMessageW(&initialMessage, NULL, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_ready);
    HRESULT coResult = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    bool coInitialized = SUCCEEDED(coResult);
    WNDCLASSEXW wc = {sizeof(wc)};
    wc.lpfnWndProc = PaneProc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(32512));
    wc.lpszClassName = kClass;
    RegisterClassExW(&wc);
    HWND h = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOREDIRECTIONBITMAP, kClass, L"Search Pane",
                             WS_POPUP | WS_CLIPCHILDREN, 0, 0, 10, 10,
                             NULL, NULL, wc.hInstance, NULL);
    if (!h) {
        Wh_Log(L"[search-pane] CreateWindow failed (%lu)", GetLastError());
        UnregisterClassW(kClass, wc.hInstance);
        if (coInitialized) CoUninitialize();
        return 0;
    }
    if (g_hotkey) {
        RegisterHotKey(NULL, 1, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'Q');
        RegisterHotKey(NULL, 2, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'I');
        if (!RegisterHotKey(NULL, 3, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'D'))
            Wh_Log(L"[devices] Ctrl+Alt+D registration failed error=%lu",GetLastError());
        else Wh_Log(L"[devices] Ctrl+Alt+D test shortcut registered");
    }
    g_scanNotifyWindow = h;
    if(!BrightStart()) Wh_Log(L"[brightness] worker unavailable");
    if(!NotificationStart()) Wh_Log(L"[notifications] worker unavailable");
    g_contextWake=CreateEventW(NULL,FALSE,FALSE,NULL);
    g_contextQuit=CreateEventW(NULL,TRUE,FALSE,NULL);
    if (g_contextWake && g_contextQuit) g_contextWorker=CreateThread(NULL,0,ContextWorker,NULL,0,NULL);
    if (!g_contextWorker) Wh_Log(L"[search-pane] context shell worker unavailable");
    g_indexWake=CreateEventW(NULL,FALSE,FALSE,NULL);
    g_indexQuit=CreateEventW(NULL,TRUE,FALSE,NULL);
    if (g_indexWake && g_indexQuit) g_indexThread=CreateThread(NULL,0,IndexWorker,NULL,0,NULL);
    if (!g_indexThread) Wh_Log(L"[search-pane] Windows Search worker unavailable");
    RefreshApps();
    g_modernThread=CreateThread(NULL,0,ModernSettingsWorker,NULL,0,NULL);
    if (!g_modernThread) Wh_Log(L"[modern-settings] worker unavailable");
    MSG m; bool quit = false;
    while (!quit) {
        HANDLE events[2]={g_evt,g_settingsEvt};
        DWORD r = MsgWaitForMultipleObjects(2, events, FALSE, INFINITE, QS_ALLINPUT);
        if (r == WAIT_FAILED) break;
        if (r == WAIT_OBJECT_0) RequestPanel(MODE_SEARCH);
        if (r == WAIT_OBJECT_0+1) RequestPanel(MODE_SETTINGS);
        while (PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) { quit = true; break; }
            if (m.message == WM_HOTKEY) {
                if(m.wParam==1) RequestPanel(MODE_SEARCH);
                else if(m.wParam==2) RequestSettingsViaBar();
                else if(m.wParam==3) {
                    Wh_Log(L"[devices] direct test shortcut requested");
                    if(!PostMessageW(h,kDevicesOpenMessage,0,0))
                        Wh_Log(L"[devices] shortcut post failed error=%lu",GetLastError());
                }
                continue;
            }
            TranslateMessage(&m); DispatchMessageW(&m);
        }
    }
    UnregisterHotKey(NULL, 1); UnregisterHotKey(NULL, 2); UnregisterHotKey(NULL, 3);
    NotificationStop();
    BrightStop();
    if (g_contextQuit) SetEvent(g_contextQuit);
    if (g_contextWorker) { WaitForSingleObject(g_contextWorker,INFINITE); CloseHandle(g_contextWorker); g_contextWorker=NULL; }
    if (g_contextWake) { CloseHandle(g_contextWake); g_contextWake=NULL; }
    if (g_contextQuit) { CloseHandle(g_contextQuit); g_contextQuit=NULL; }
    EnterCriticalSection(&g_cs); g_contextJobs.clear(); g_contextCache.clear(); LeaveCriticalSection(&g_cs);
    if (g_indexQuit) SetEvent(g_indexQuit);
    if (g_indexThread) { WaitForSingleObject(g_indexThread,INFINITE); CloseHandle(g_indexThread); g_indexThread=NULL; }
    if (g_indexWake) { CloseHandle(g_indexWake); g_indexWake=NULL; }
    if (g_indexQuit) { CloseHandle(g_indexQuit); g_indexQuit=NULL; }
    // Keep the module loaded until the background scans have left its code.
    if (g_modernThread) { WaitForSingleObject(g_modernThread,INFINITE); CloseHandle(g_modernThread); g_modernThread=NULL; }
    EnterCriticalSection(&g_cs); g_stagedModernSettings.clear(); LeaveCriticalSection(&g_cs);
    g_modernSettings.clear();
    if (g_scanThread) {
        WaitForSingleObject(g_scanThread, INFINITE);
        CloseHandle(g_scanThread); g_scanThread = NULL;
    }
    EnterCriticalSection(&g_cs); g_stagedApps.clear(); LeaveCriticalSection(&g_cs);
    ClearIconCache();
    GfxRelease();
    if (IsWindow(h)) DestroyWindow(h);
    ClearRows();
    FreeBuffer();
    FreeResources();
    UnregisterClassW(kClass, wc.hInstance);
    if (coInitialized) CoUninitialize();
    return 0;
}

static void LoadSettings() {
    g_maxResults = Wh_GetIntSetting(L"maxResults");
    g_filesRow = Wh_GetIntSetting(L"showFilesRow");
    g_hotkey = Wh_GetIntSetting(L"testHotkey");
    int notifTest=Wh_GetIntSetting(L"notificationTestSeconds");
    if(notifTest>0)notifTest=std::max(5,std::min(600,notifTest));else notifTest=0;
    InterlockedExchange(&notificationTestSeconds,notifTest);
    g_scalePct = Wh_GetIntSetting(L"animScalePct");
    if (g_scalePct < 1) g_scalePct = 100;
    g_flashDelay = Wh_GetIntSetting(L"flashDelayMs");
    if (g_flashDelay < 0) g_flashDelay = 0;
    g_followThemeFade = Wh_GetIntSetting(L"followThemeContentFade");
    g_useThemeContent = Wh_GetIntSetting(L"useThemeContentAnimation");
    g_contentPx = Wh_GetIntSetting(L"contentSlidePx");
    g_titleSlidePct = Wh_GetIntSetting(L"titleSlidePct");
    if (g_titleSlidePct < 0) g_titleSlidePct = 0;
    if (g_titleSlidePct > 200) g_titleSlidePct = 200;
    g_contentGroupStagger = Wh_GetIntSetting(L"contentGroupStagger");
    if (g_contentGroupStagger < 0) g_contentGroupStagger = 0;
    if (g_contentGroupStagger > 10) g_contentGroupStagger = 10;
    PCWSTR c = Wh_GetStringSetting(L"panelColor");
    PCWSTR hc = Wh_GetStringSetting(L"resultHighlightColor");
    PCWSTR fc = Wh_GetStringSetting(L"flashColor");
    PCWSTR ft = Wh_GetStringSetting(L"fileTemplate");
    PCWSTR wt = Wh_GetStringSetting(L"webTemplate");
    EnterCriticalSection(&g_cs);
    if (c && *c) {
        unsigned long v = wcstoul(c, NULL, 16);
        g_color = RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
    }
    if (hc && *hc) {
        unsigned long v = wcstoul(hc, NULL, 16);
        g_resultColor = RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
        g_resultColorOn = 1;
    } else g_resultColorOn = 0;
    if (fc && *fc) {
        unsigned long v = wcstoul(fc, NULL, 16);
        g_flash = RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
        g_flashOn = 1;
    } else g_flashOn = 0;
    g_fileTpl = ft ? ft : L"";
    g_webTpl = wt ? wt : L"";
    LeaveCriticalSection(&g_cs);
    Wh_FreeStringSetting(c); Wh_FreeStringSetting(hc); Wh_FreeStringSetting(fc);
    Wh_FreeStringSetting(ft); Wh_FreeStringSetting(wt);
}
void Pane_SettingsChanged() { LoadSettings(); }
BOOL Pane_Init() {
    InitializeCriticalSection(&g_cs);
    LoadSettings();
    g_evt = CreateEventW(NULL, FALSE, FALSE, kEventName);
    if (!g_evt) { DeleteCriticalSection(&g_cs); return FALSE; }
    g_settingsEvt=CreateEventW(NULL,FALSE,FALSE,L"Win8UnifiedSettingsPane_Toggle");
    if(!g_settingsEvt) {CloseHandle(g_evt); g_evt=NULL; DeleteCriticalSection(&g_cs); return FALSE;}
    g_ready = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!g_ready) {
        CloseHandle(g_settingsEvt); g_settingsEvt=NULL;
        CloseHandle(g_evt); g_evt = NULL;
        DeleteCriticalSection(&g_cs);
        return FALSE;
    }
    g_thread = CreateThread(NULL, 0, UiThread, NULL, 0, &g_tid);
    if (!g_thread) {
        CloseHandle(g_settingsEvt); g_settingsEvt=NULL;
        CloseHandle(g_ready); g_ready = NULL;
        CloseHandle(g_evt); g_evt = NULL;
        DeleteCriticalSection(&g_cs);
        return FALSE;
    }
    HANDLE initHandles[2] = {g_ready, g_thread};
    DWORD readyResult = WaitForMultipleObjects(2, initHandles, FALSE, INFINITE);
    CloseHandle(g_ready); g_ready = NULL;
    if (readyResult != WAIT_OBJECT_0) {
        CloseHandle(g_settingsEvt); g_settingsEvt=NULL;
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread); g_thread = NULL;
        CloseHandle(g_evt); g_evt = NULL;
        DeleteCriticalSection(&g_cs);
        return FALSE;
    }
    Wh_Log(L"[search-pane] ready");
    return TRUE;
}
void Pane_Uninit() {
    if (g_thread) {
        PostThreadMessageW(g_tid, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = NULL;
    }
    if (g_evt) { CloseHandle(g_evt); g_evt = NULL; }
    if (g_settingsEvt) { CloseHandle(g_settingsEvt); g_settingsEvt=NULL; }
    DeleteCriticalSection(&g_cs);
}

}
namespace Bar {
static const int MENU_W = 130, ITEM_H = 40, ITEM_COUNT = 4;
static const int CLK_W = 475, CLK_H = 140, CLK_RIGHT = 66, CLK_GAP = 8;
static const int ANIM_MS = 160;//fade
static const COLORREF BG = RGB(20, 20, 20);
static const COLORREF HOVER = RGB(64, 64, 64);

enum CharmId { CH_SETTINGS = 0, CH_DEVICES, CH_SHARE, CH_SEARCH, CH_START };
struct Item { const wchar_t* label; const wchar_t* glyph; WORD vk; int id; };
static const Item g_items[ITEM_COUNT] = {
    { L"Settings", L"\xE713", 'I', CH_SETTINGS },
    { L"Devices",  L"\xE772", 'K', CH_DEVICES },
    { L"Share",    L"\xE72D", 'H', CH_SHARE },
    { L"Search",   L"\xE721", 'S', CH_SEARCH },
};

static HWND g_menu = NULL, g_clock = NULL, g_start = NULL;
static volatile bool g_useCustomStart = true;   // setting: startButton
static volatile bool g_debug = false;           // setting: debugLog
static volatile int  g_hostMode = 0;            // setting: hostWindow (0 chain, 1 foreground, 2 desktop)
static volatile int  g_cornerSize = 2;          // setting: cornerSize (1..60)
static volatile int  g_showDelay = 150;         // setting: showDelay (ms)
static volatile int  g_hideDelay = 300;         // setting: hideDelay (ms)
static HWND g_realStart = NULL;                 // the taskbar's own Start button (hidden while ours is shown)
static bool g_realHidden = false;
static HINSTANCE g_inst = NULL;
static const wchar_t* kClassName = L"Win8CharmsMod8102";
static HANDLE g_thread = NULL;
static DWORD g_tid = 0;
static bool g_shown = false;
static float g_cur = 0.0f;           // 0 = hidden, 1 = fully shown
static DWORD g_last = 0, g_hotSince = 0, g_leaveSince = 0;
static int g_hover = -1, g_tickN = 0;
static RECT g_wa = {0};
static int g_scrH = 0;

static HFONT MakeFont(int px, const wchar_t* face) {
    return CreateFontW(-px, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                       CLEARTYPE_QUALITY, 0, face);
}

//some more icons 
struct SpriteIcon { const char* b64; int w, h; HBITMAP bmp; };

static SpriteIcon g_icoSettings = {
    "AAAAAAAAAAAAAAAAAQEBAQEBAQEvLy8vn5+foIiIiIkAAAAABwcHBwQEBAQHBwcHsrKysoGBgYEbGxsbAAAAAAEBAQEAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAMDAwMAAAAARkZGRvr6+vr/////9fX19RISEhIAAAAAAAAAAElJSUn//////////+Pj4+UTExMTAAAAAAEBAQEAAAAAAAAAAAAAAAAB"
    "AQEBAgICAgAAAAAhISEi8fHx8fv7+/v/////pKSkpXFxcXFubm5uysrKyvz8/Pz8/Pz8ycnJyQYGBgYCAgICAQEBAQEBAQEAAAAAAAAAAAAAAA"
    "ACAgICBwcHBwAAAACjo6Ok//////f39/f/////////////////////+Pj4+P////9dXV1dAAAAAAgICAgAAAAAAAAAAAEBAQEAAAAAFBQUFAAA"
    "AAAAAAAAQkJCQufn5+f+/v7+//////v7+/vh4eHh5eXl5f///////////Pz8/MrKyswfHx8fAAAAAAAAAAASEhISAAAAAEtLS0zt7e3tpKSkpG"
    "dnZ2fz8/Pz//////r6+vqHh4eHLS0tLQwMDAwSEhISQEBAQKysrKz//////////9HR0dFmZmZmxsbGxuTk5OQXFxcXxcXFx///////////////"
    "///////09PT0SUlJSQAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAHd3d3j//////////////////////////4SEhITo6Ojo///////////5+fn5//"
    "///25ubm4AAAAAAwMDAwEBAQEwMDAwJSUlJQAAAAAEBAQEAAAAAK2tra7+/v7++Pj4+P//////////sbGxshQUFBRoaGho4uLi4v/////l5eXl"
    "CgoKCgICAgINDQ0OuLi4uP/////6+vr6gICAgQEBAQECAgICOjo6Ov39/f39/f39x8fHx05OTk4LCwsLAAAAAAAAAACnp6en/////7Ozs7MAAA"
    "AAAAAAAGZmZmb/////+vr6+v//////////JSUlJQAAAAAPDw8Q5eXl5f////9cXFxcAAAAAAICAgIHBwcHAAAAAKampqb/////ra2trQEBAQEA"
    "AAAAd3d3d//////19fX1+vr6+v////8wMDAwAAAAAA0NDQ3h4eHh/////1paWloAAAAABwcHBwAAAAAvLy8vzs7Ozv/////U1NTUAwMDAwEBAQ"
    "EkJCQk6urq6v//////////uLi4uQYGBgYCAgICKSkpKfj4+Pj+/v7+oaGhoRwcHBwAAAAAurq6uvz8/Pz/////+fn5+f////9KSkpKAAAAAAAA"
    "AAAiIiIidXV1dWVlZWUKCgoKBAQEBAAAAACIiIiI//////f39/f/////7+/v74qKiorm5ubm/v7+/v///////////f39/d3d3d0aGhoaAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAASEhISPf39/f///////////7+/v7/////pqampmhoaGn/////2dnZ2aioqKj//////////9vb29tNTU1NBgYG"
    "BgAAAAAAAAAAEREREXBwcHD39/f3/////+3t7e2mpqam8PDw8P////8pKSkpCwsLC0hISEgMDAwMAAAAAHt7e3v6+vr6///////////U1NTUrq"
    "6urrW1tbXl5eXl///////////t7e3tQUFBQQAAAAAhISEhRkZGRgAAAAAAAAAAAAAAAAAAAAAFBQUFAAAAAKenp6f+/v7++vr6+v//////////"
    "///////////5+fn5/v7+/mVlZWUAAAAABgYGBgAAAAAAAAAAAQEBAQEBAQEDAwMDAgICAgEBAQEQEBAQ2dnZ2f39/f3+/v7+zc3Nz7KysrKurq"
    "6u4uLi5Pz8/Pz9/f39pKSkpAICAgIDAwMDAgICAgMDAwMAAAAAAAAAAAAAAAADAwMDAAAAAElJSUn///////////n5+fsnJycnAAAAAAAAAABk"
    "ZGRl///////////5+fn5ExMTFAAAAAABAQEBAAAAAAAAAAAAAAAAAAAAAAEBAQEBAQEBDQ0NDWtra2vf39/furq6ugAAAAAFBQUFAwMDAxMTEx"
    "Po6OjowMDAwk9PT08FBQUFAQEBAQAAAAAAAAAAAAAAAA==",
    20, 20, NULL };
static SpriteIcon g_icoDevices = {
    "AAAAAAAAAAAAAAAAAwMDAwAAAAAFBQUFXV1dXcLCwsL6+vr8////////////////1tbW1np6enoWFhYWAAAAAAEBAQEBAQEBAAAAAAAAAAAAAA"
    "AAAAAAAAMDAwMAAAAARkZGRtvb29v/////0NDQ0I6Ojo5qampqaGhoaIKCgoK+vr6+//////X19fVtbW1tAAAAAAAAAAABAQEBAAAAAAAAAAAE"
    "BAQEAAAAAHV1dXX/////xcXFxTg4ODgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAhISEhnZ2dnv////+pqampBwcHBwICAgIBAQEBAwMDAwAAAA"
    "Bqampq/////4mJiYoAAAAAAAAAAAEBAQEEBAQEBAQEBAUFBQUEBAQEAwMDAwAAAAAAAAAAVFRUVP////+pqampAAAAAAMDAwMBAQEBKysrK///"
    "//+UlJSVAAAAAAMDAwMDAwMDAAAAAAAAAAAAAAAAAAAAAAICAgIAAAAAAgICAgUFBQUAAAAAVVVVVf////9nZ2doAAAAAAAAAAC/v7+/39/f4Q"
    "MDAwMDAwMDAgICAgAAAAAAAAAAAAAAAAEBAQEXFxcXAAAAAAICAgIAAAAAAAAAAAYGBgYAAAAAo6OjpPPz8/MSEhISLS0tLf////9bW1tbAAAA"
    "AAQEBAQBAQEBAgICAgMDAwMEBAQEAwMDA7Ozs7NNTU1NAAAAAAQEBAQAAAAAAwMDAwICAgIcHBwc/v7+/nR0dHWFhYWF9fX19QsLCwsDAwMDBA"
    "QEBAAAAAAAAAAAAAAAAAAAAAAAAAAAvr6+vvn5+fk7Ozs7AAAAAAQEBAQAAAAAAwMDAwAAAADCwsLC1dXV1cHBwcPIyMjIAQEBAQAAAAAAAAAA"
    "Dg4ODiwsLC02NjY2ODg4ODY2NjbGxsbG/////+/v7+87Ozs7AAAAAAICAgIEBAQEAQEBAX9/f3/+/v7+3Nzc3KysrKwAAAAAR0dHR6mpqanj4+"
    "Pj+/v7+//////////////////////9/f39/////+/v7+9EREREAQEBAQYGBgYAAAAAZGRkZP/////c3Nzcqqqqqnl5eXn/////////////////"
    "//////////////////////////7+/v77+/v7/////2pqamoAAAAABwcHBwAAAABkZGRk/////7a2trb19fX3///////////Pz8/PnJycnIiIiI"
    "h9fX19d3d3d3d3d3fZ2dnZ/Pz8/P////9ubm5uAAAAAAICAgIEBAQEAQEBAX9/f3/+/v7+f39/gP/////8/Pz8eHh4eQEBAQEAAAAAAAAAAAAA"
    "AAAAAAAAAAAAALW1tbX/////bm5ubgAAAAAEBAQEAAAAAAICAgIAAAAAwsLCwtXV1dUvLy8v/v7+/urq6uoGBgYGAAAAAAQEBAQEBAQEBAQEBA"
    "cHBwcEBAQEycnJyYODg4MAAAAABAQEBAAAAAACAgICAgICAhwcHBz+/v7+dHR0dQAAAAC5ubm5+vr6+hMTExMCAgICAgICAgAAAAAAAAAAAAAA"
    "AAICAgI9PT09AAAAAAICAgIAAAAAAAAAAAYGBgYAAAAAo6Ojo/Pz8/MSEhISAQEBASwsLCz/////lJSUlQAAAAACAgICAwMDAwAAAAAAAAAAAA"
    "AAAAAAAAABAQEBAAAAAAICAgIFBQUFAAAAAFVVVVX/////Z2dnaAAAAAADAwMDAAAAAGxsbGz/////iYmJigAAAAAAAAAAAQEBAQQEBAQEBAQE"
    "BgYGBgQEBAQDAwMDAAAAAAAAAABUVFRU/////6ioqKgAAAAAAwMDAwAAAAAEBAQEAAAAAHR0dHT/////xcXFxTg4ODkAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAiIiIinZ2dnv////+pqampBgYGBgICAgIBAQEBAAAAAAAAAAADAwMDAAAAAEZGRkbb29vb/////9HR0dGOjo6OampqamhoaGiC"
    "goKCvr6+vv/////19fX1bW1tbQAAAAAAAAAAAQEBAQAAAAAAAAAAAAAAAAAAAAADAwMDAAAAAAUFBQVdXV1dwcHBwfv7+/v///////////////"
    "/W1tbWenp6ehYWFhYAAAAAAQEBAQEBAQEAAAAAAAAAAA==",
    20, 20, NULL };
static SpriteIcon g_icoShare = {
    "AAAAAAAAAAAAAAAAAgICAgAAAAAMDAwMX19fX7GxsbHg4ODg+Pj4+PDw8PDLy8vLd3d3dw4ODg4AAAAAAgICAgAAAAAAAAAAAAAAAAAAAAAEBA"
    "QEBAQEBAUFBQUAAAAAVFRUVNXV1df/////////////////////////////////////2NjY2D8/P0AAAAAAAgICAgAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAHZ2dnb///////////7+/v7///////////j4+Pj9/f39////////////////9vb29jExMTEAAAAAAgICAgAAAAAAAAAAYWFhYWBgYG"
    "B2dnZ3//////z8/Pz/////+vr6+pWVlZVCQkJCISEhIS0tLS1zc3Nz6+vr6///////////UVFRUQAAAAAEBAQEAAAAAAAAAAD/////////////"
    "///7+/v7/Pz8/OPj4+M5OTk5AAAAAAAAAAAAAAAAAAAAAAAAAAApKSkpr6+vsIaGhoYEBAQEAQEBAQAAAAAAAAAAAAAAAP////////////////"
    "//////////Q0NDQwAAAAAAAAAAHR0dHWhoaGhpaWlpHh4eHgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA6enp6enp6eno6Ojo6Ojo"
    "6I+Pj48AAAAAAgICAjMzMzPp6enp///////////p6enpNTU1NQQEBAQGBgYGAAAAAAAAAAAAAAAAAAAAAAAAAAALCwsLCwsLCwsLCwsKCgoKAA"
    "AAAAICAgIAAAAAu7u7u//////4+Pj4+Pj4+P////+7u7u7AAAAAAICAgIAAAAAAQEBAQEBAQEBAQEBAQEBAQAAAAAAAAAAAAAAAAAAAAACAgIC"
    "AAAAAAAAAADf39/f/Pz8/P39/f39/f39/Pz8/N/f398AAAAAAAAAAAICAgIAAAAAAAAAAAAAAAAAAAAAAQEBAQEBAQEBAQEBAQEBAQAAAAACAg"
    "ICAAAAALu7u7v/////+Pj4+Pj4+Pj/////u7u7uwAAAAADAwMDAAAAAAoKCgoLCwsLCwsLCwsLCwsAAAAAAAAAAAAAAAAAAAAAAAAAAAYGBgYD"
    "AwMDNTU1Nenp6en//////////+np6ekzMzMzAgICAgAAAACGhoaG5ubm5ufn5+fp6enp6enp6QAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAHh4eHmlpaWloaGhoHR0dHQAAAAAAAAAAPDw8PP//////////////////////////AAAAAAAAAAAAAAAAAQEBAQQEBASFhYWFsLCwsCsr"
    "KysAAAAAAAAAAAAAAAAAAAAAAAAAADQ0NDXh4eHh/Pz8/Pv7+/v///////////////8AAAAAAAAAAAQEBAQAAAAATk5OTv//////////7u7u7n"
    "h4eHgwMDAwISEhIUBAQEGTk5OU+Pj4+P/////8/Pz8/////3l5eXlgYGBgYWFhYQAAAAAAAAAAAgICAgAAAAAsLCws8/Pz8///////////////"
    "//7+/v74+Pj4///////////+/v7+//////////+AgICBAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQEBAQAAAAA6Ojo609PT1f////////////"
    "/////////////////////////Z2dnZWVlZWgAAAAAFBQUFBAQEBAQEBAQAAAAAAAAAAAAAAAAAAAAAAgICAgAAAAAMDAwMdHR0dMnJycnw8PDw"
    "+Pj4+OHh4eGzs7OzYGBgYQ0NDQ0AAAAAAgICAgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",
    20, 18, NULL };
static SpriteIcon g_icoSearch = {
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIDAwMFAAAAAAAAAAAAAAACBAQEBAAAAAAAAAAAAAAAAAMDAwMAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAABAQEBAQEBBAAAAAA5OTlElJSUn9DQ0NXg4ODgysrK0YmJiZUwMDA4AAAAAAEBAQEAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAQEBAQICAgICAgIGkZGRnv////////////////Ly8vj///////////////99fX2LAAAAAAMDAwMAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAACAgICAAAAAJiYmKb/////5ubm7WdnZ3IfHx8oDQ0NFiMjIyxzc3N+8vLy+P////98fHyJAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAwMDAwAAAABKSkpW/////9/f3+UnJycvAAAAAAAAAAAAAAAAAAAAAAAAAAA5OTlE7Ozs8fz8/P82NjZCAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAACAgICAAAAAbu7u8P/////TU1NWgAAAAAHBwcHAQEBAgEBAQECAgICBwcHBwAAAABpaWl2/////6amprMAAAAAAAAAAAAAAAAAAAAAAQEB"
    "AgAAAAAREREX8vLy+OPj4+oEBAQJAgICAgEBAQEAAAAAAAAAAAAAAAACAgICAgICAhERERvx8fH26+vr8wAAAAAAAAAAAAAAAAAAAAACAgICAA"
    "AAACUlJSf/////v7+/ygAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEBAQEAAAAAAAAACdfX1+H/////AAAAAAAAAAAAAAAAAAAAAAICAgIAAAAA"
    "HBwcIPv7+/7Pz8/ZAAAAAgEBAQEAAAAAAAAAAAAAAAAAAAAAAQEBAQEBAQEGBgYP5eXl7Pn5+f0AAAAAAAAAAAAAAAAAAAAAAAAAAQAAAAACAg"
    "IH1tbW3/v7+/0gICArAAAAAAQEBAUAAAAAAAAAAAAAAAAFBQUFAAAAADk5OUT+/v7/x8fH0wAAAAAAAAAAAAAAAAAAAAAAAAAAAwMDAwICAgJ4"
    "eHiE/////6qqqrUAAAAAAAAAAAMDAwMDAwMDAwMDAwAAAAAFBQUKwMDAyv////9mZmZzAAAAAAAAAAAAAAAAAAAAAAAAAAAEBAQEAAAAABAQEB"
    "rs7Ozz/////5ycnKkWFhYeAAAAAAAAAAAAAAAAHx8fJ7Gxsbz/////wsLCzQYGBgsAAAAAAAAAAAAAAAAAAAAAAwMDAwAAAABGRkZRurq6v///"
    "/////////////+/v7/Snp6eyj4+Pmq2trbf19fX6/////9DQ0NkbGxsjAAAAAAAAAAAAAAAAAAAAAAQEBAQAAAAAXl5ea///////////7+/v8k"
    "hISFOOjo6Z8PDw9////////////////+jo6O+Li4uWDg4OFQAAAAACAgICAAAAAAAAAAAEBAQEAAAAAFxcXGn/////9/f39/////+Pj4+ZAAAA"
    "AAAAAAASEhIcQEBAR05OTk88PDxFDQ0NFgAAAAAAAAAAAgICAgAAAAAAAAAABAQEBAAAAABaWlpn//////j4+Pj/////tra2wgsLCxEFBQUFBA"
    "QEBAAAAAAAAAAAAAAAAAAAAAAAAAAAAwMDAwEBAQEAAAAAAAAAAAAAAAAAAAAAVlZWY//////4+Pj4/////7i4uMQHBwcOAAAAAAEBAQEAAAAA"
    "AQEBAgMDAwMEBAQEAwMDAwEBAQEAAAAAAAAAAAAAAAAAAAAAAAAAAE9PT1v8/Pz/+fn5+f////+8vLzGBwcHDwAAAAACAgIDAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAy8vL0f//////////uLi4xAkJCQ8AAAAAAgICAwAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABzc3OA+Pj4/bi4uMQLCwsSAAAAAAICAgMAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA==",
    20, 20, NULL };
static SpriteIcon g_icoStart = {
    "AAAAAAAAAAAAAAAAAAAAAAAAAQEAAAAAAAADAwYEJigMCVBXEQ1wehMPf4oSDnV/DAlPVgQDGBoAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAQEAAAAACQc7QBgSoK4eGM7gIRrk+CMc7/8kHe//JB3v/yEa5Pkd"
    "FsLSEAxrdQMCExUAAAEBAAEBAgABAQEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEBAQAAAAAAAAAAAAAAAAAAAAAAAAAAAQEEBBkUpb"
    "UmHv//JB3v/yMc7f8jHOr+Ixzq/iMc6v4jHO3/JB3x/yQd9/8RDXJ7AAAAAAAAAAAAAAAAAQIBAgECAQIAAQECAAEBAgECAQIBAgEDAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAICAAAAAAUEISQfGNHlJBzu/SMc6fwjHOr+Ixzs/yMc7P8jHOz/Ixzq/iMc6fwkHvD/CwRUWAsoFCoeX0Z+BhQOGQ"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAHFxAeAAAAAAAAAAAAAAAAAAACAgAAAAAMCVNaIxzs/iMc6/4jHOv/Ixzs/yMc7P8jHOz/Ixzs"
    "/yMc6v4kHPD/IBrX6QIAGBgdXz51Qc6V/zKhdNMdXUN6DzEiPwkcFCUJHRUlDy8iPBhMNmIpg16qLZRrwQAAAAAAAAAAAAAAAAAAAQEAAAAAFR"
    "CKliQd9f8jHOn9Ixzs/yMc7P8jHOz/Ixzs/yMc7P8jHOn8JR72/xkTpbMBBAMFLYxktkHKkf4/yY//QMuR/zu/h/g4r37lOLF+5ju+iPc/yI//"
    "QtKX/yd9WaQAAAAAAAAAAAAAAQEAAAAAAgISFBwXv84kHfP/Ixzp/SMc7P8jHOz/Ixzs/yMc7P8jHOz/Ixzp/SUe9v8PB2txCBwMHDizgOo/yI"
    "//PcOK/D7DjP0+xo7/P8mQ/z/JkP8+xo7/PsOM/TzCi/sVQi9WAAAAAAAAAAAAAAICAAAAAAkHPEEhG+H0Ixzr/SMc6PwjHOn8Ixzp/CMc6f0j"
    "HOr+Ixzq/iMc7v8iHOX5BQAvLxZILFU/yJH/PsOL/j7Fjf8+xY3/PsOM/j7Di/4+w4v+PsKM/T/JkP82q3zgCBgRHwAAAAAAAAAAAAABAQAAAA"
    "AQDW12JB3z/yQd8P8mHvX/Jh73/yYe9/8lHfX/JB3w/yMc6PwkHfH+HRbB0gEACAgleVSaQc2U/z3CjP0+xY3/PsWN/z7Fjf8+xY3/PsWN/z3D"
    "jP1BzZP/KodfrwABAQIAAAAAAAABAQAAAAACAQgJGxawwSUd7f8dFcHRFBCdqBEOj5cSDpCYGBOisSAZ0OUlHvD/Jh/9/xQOh5MDCgIKM6N11k"
    "DKkf8+w4z9PsWN/z7Fjf8+xY3/PsWN/z7Fjf8+w4v+P8qR/xtWPXAAAAAAAAAAAAAAAQEAAAAAAgIXGAcGbW0AADw8AwIRExEMABEODgAOCgoA"
    "CgAAAQEAABgYDgtwdSAc0eQJAkdJDS8XMju+ivg+xo3/PsOM/j7Fjf8+xY3/PsWN/z7Fjf8+w4v+PsWN/jq5hfINKx83AAAAAAAAAAAAAAAAAA"
    "AAAAcFAQk4KAA4eFcAeKt9ALTCjgDRyZEC2MONAtSleQCxYEUAYQcHAAcAASEhAQAKCiBoSIVC0Zb/PMKL+z3CjP0+w4z9PsOL/j7DjP09woz9"
    "PMKL+0DLkv8wnnDOBAsIDwAAAAAAAAAAAQEAAQAAAAF+XACH7awB+ve0Av/4tQH/9bIA//WyAP/1sgD/+LQB//SyAv/CjgLRPS0APgAAAAAWQS"
    "1UN7B/40DNk/9BzZP/QMqQ/z/IkP9AypH/Qc6U/0HOlf8/yJD+IGVIggAAAAAAAQEBAAAAAAAAAAARDAATx5AA1vazAP/pqQD766sA/OusAP3r"
    "rAD966wA/eurAPzqqwD8/LgB/2tNAnMABwsLBw0UFAUQBRQdWz91LpRpwDasfOA5s4LpNah53C6RZrwgZUOCEDIgQAMIBwsAAAAAAAAAAQAAAA"
    "AAAAAAPCwAQeWnAPburAD+7KsA/u6tAP/urQD/7q0A/+6tAP/sqwD+8K4A/+GlA/QnGgAnED1ZWTiX1NkXP11dAwgNDQECAAIEDwYTBhUKGgUR"
    "ChUFDhEUDSM1NRc/XFwECxAQAAAAAAABAQEAAAAAAAAAAHRUAH32swD/66wA/e6tAP/urQD/7q0A/+6tAP/urQD/66wA/fazAP+8iQHLBgQABi"
    "dtnaBGvP//QLH8/zWT0dgpb5+iIFiAgSBZgoIobJ6fMorEyUCv9/otfLG1AQQGBgAAAAAAAQEBAAAAAAQDAASqewC497MA/+usAP3urQD/7q0A"
    "/+6tAP/urQD/7q0A/+urAP34tQH/g10AigAKDw85ltffQLP9/T+t+P1Cs///Q7f//0K2//9Dtv//Q7j//0K0//9CtP//HExtbwAAAAAAAQEBAA"
    "AAAAAAAAAnHAAp15wA6PGwAP/rqwD97KsA/uyrAP7srAD+7q0A/+ysAP7urQD/7K0C/kYvAEYIKj4+Qq/4/kCv/P9Arfn+P674/T+t+P0/rvj9"
    "P674/T+s9/s/sPv9O6Lo7g4mNjcAAAAAAAECAgAAAAAAAAAAXEMAY+2tAPzrrAD9764A//GvAP/xrwD/764A/+usAP3qqwD88rAA/8+YAuIUDg"
    "AUHFd/f0S4//8/rfj9QK/7/0Cv+/9Ar/v/QK/7/0Cv+/8/rvj9QrX//zGGwMUECQ0NAAAAAAABAQEAAAAAAAAAAKR3ALH/ugD/8rEA/+anAPfc"
    "nwDs3KEA7emqAPz3tAD/8a8A//WzAf2ccQCnAQQGBjGGvsNDtv//P634/UCv+/9Ar/v/QK/7/0Cv+/9Ar/v/P634/UO2//8kYYuOAAAAAAABAQ"
    "EAAAAAAAAAAAAAAADAjADPnnMAql5FAGU4KQA8LCAALywgADA/LgBEelgAg8yUANv5tgL/YUMAYwEWICA+pOnyQbH+/0Ct+f5Ar/v/QK/7/0Cv"
    "+/9Ar/v/QK/6/0Cw/P8+r/j8FDdOTwAAAAABAQICAAAAAAAAAAAAAAAAHxcAIQAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAgFwAid1cCgS"
    "IXACIURWRkQ7P9/z+t+PxArvn+QK/7/0Cv+/9Ar/v/QK75/j6t9/xAsv39N5fY3QcTHBwAAAAAAAECAgAAAAAAAAAAAAAAAAAAAAAAAAAAAgIA"
    "AgICAAICAQACAgEAAgICAAICAQACAAAAAAAAAAAAAAAAI2CJjES5//9Bsv//QK/8/0Ct+f5Arfn+QK35/kCw/P9Bsf7/Rb3//yp0p6oAAQEBAA"
    "EBAQAAAAAAAAAAAAAAAAAAAAABAQABAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEBAAEBAQECAAAAAQcTGxsgWYCCNpXV2T6t9vxBsv//"
    "QbL//0Gy/v8+q/P6OJrd4St3q64PKTo7AAAAAAABAQEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAkXISIYQV1fIVqChCNfiYwgV31/Fj5YWgodKioBAgMDAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA==",
    28, 25, NULL };

static SpriteIcon* g_menuIcons[ITEM_COUNT] = { &g_icoSettings, &g_icoDevices, &g_icoShare, &g_icoSearch };

static HBITMAP MakeBitmap(const char* b64, int w, int h) {
    DWORD n = 0;
    CryptStringToBinaryA(b64, 0, CRYPT_STRING_BASE64, NULL, &n, NULL, NULL);
    BYTE* buf = (BYTE*)LocalAlloc(LPTR, n);
    if (!buf) return NULL;
    CryptStringToBinaryA(b64, 0, CRYPT_STRING_BASE64, buf, &n, NULL, NULL);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = NULL;
    HBITMAP bmp = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (bmp && bits && n >= (DWORD)(w * h * 4)) memcpy(bits, buf, w * h * 4);
    LocalFree(buf);
    return bmp;
}

static void LoadIcons() {
    SpriteIcon* all[] = { &g_icoSettings, &g_icoDevices, &g_icoShare, &g_icoSearch, &g_icoStart };
    for (SpriteIcon* ic : all) ic->bmp = MakeBitmap(ic->b64, ic->w, ic->h);
}

static void FreeIcons() {
    SpriteIcon* all[] = { &g_icoSettings, &g_icoDevices, &g_icoShare, &g_icoSearch, &g_icoStart };
    for (SpriteIcon* ic : all) { if (ic->bmp) DeleteObject(ic->bmp); ic->bmp = NULL; }
}

static void DrawIcon32(HDC dst, const SpriteIcon& ic, int x, int y) {
    if (!ic.bmp) return;
    HDC s = CreateCompatibleDC(dst);
    HGDIOBJ o = SelectObject(s, ic.bmp);
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    AlphaBlend(dst, x, y, ic.w, ic.h, s, 0, 0, ic.w, ic.h, bf);
    SelectObject(s, o);
    DeleteDC(s);
}

static void PaintWnd(HWND h, bool menu) {
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(h, &ps);
    RECT rc; GetClientRect(h, &rc);
    HDC m = CreateCompatibleDC(dc);
    HBITMAP bm = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
    HGDIOBJ ob = SelectObject(m, bm);

    HBRUSH br = CreateSolidBrush(BG);
    FillRect(m, &rc, br);
    DeleteObject(br);
    SetBkMode(m, TRANSPARENT);
    SetTextColor(m, RGB(255, 255, 255));

    if (h == g_start) {
        if (g_hover == ITEM_COUNT) {
            HBRUSH hb = CreateSolidBrush(HOVER);
            FillRect(m, &rc, hb);
            DeleteObject(hb);
        }
        DrawIcon32(m, g_icoStart, 13, (rc.bottom - g_icoStart.h + 1) / 2);

        HFONT fText = MakeFont(15, L"Segoe UI");
        SelectObject(m, fText);
        RECT lr = { 52, 0, MENU_W, rc.bottom };
        DrawTextW(m, L"Start", -1, &lr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(fText);
    } else if (menu) {
        HFONT fIcon = MakeFont(18, L"Segoe MDL2 Assets");
        HFONT fText = MakeFont(15, L"Segoe UI");
        for (int i = 0; i < ITEM_COUNT; i++) {
            RECT r = { 0, i * ITEM_H, MENU_W, (i + 1) * ITEM_H };
            if (i == g_hover) {
                HBRUSH hb = CreateSolidBrush(HOVER);
                FillRect(m, &r, hb);
                DeleteObject(hb);
            }
            const SpriteIcon& ic = *g_menuIcons[i];
            DrawIcon32(m, ic, 17 + (20 - ic.w) / 2, r.top + (ITEM_H - ic.h) / 2);
            RECT lr = { 52, r.top, MENU_W, r.bottom };
            SelectObject(m, fText);
            DrawTextW(m, g_items[i].label, -1, &lr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        }
        DeleteObject(fIcon);
        DeleteObject(fText);
    } else {
        SYSTEMTIME st; GetLocalTime(&st);
        int h12 = st.wHour % 12; if (h12 == 0) h12 = 12;
        wchar_t tbuf[16], d1[64], d2[64];
        wsprintfW(tbuf, L"%d:%02d", h12, st.wMinute);
        GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"dddd", d1, 64);
        GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"MMMM dd", d2, 64);

        HFONT fBig = MakeFont(96, L"Segoe UI Light");
        HFONT fDate = MakeFont(34, L"Segoe UI Light");
        HFONT fIcon = MakeFont(18, L"Segoe MDL2 Assets");

        SelectObject(m, fIcon);
        RECT nr = { 28, 28, 60, 60 };
        DrawTextW(m, L"\xE839", -1, &nr, DT_LEFT | DT_TOP | DT_SINGLELINE);

        SelectObject(m, fBig);
        RECT tr = { 70, 0, 270, CLK_H };
        DrawTextW(m, tbuf, -1, &tr, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

        SelectObject(m, fDate);
        RECT r1 = { 275, 30, CLK_W, 72 };
        RECT r2 = { 275, 72, CLK_W, 114 };
        DrawTextW(m, d1, -1, &r1, DT_LEFT | DT_SINGLELINE);
        DrawTextW(m, d2, -1, &r2, DT_LEFT | DT_SINGLELINE);

        DeleteObject(fBig);
        DeleteObject(fDate);
        DeleteObject(fIcon);
    }

    BitBlt(dc, 0, 0, rc.right, rc.bottom, m, 0, 0, SRCCOPY);
    SelectObject(m, ob);
    DeleteObject(bm);
    DeleteDC(m);
    EndPaint(h, &ps);
}

static bool g_placed = false;
static int  g_lastAlpha = -1;
static int  g_raiseCount = 0;
static DWORD g_raiseSince = 0;
static bool g_gaveUp = false;
static bool g_settledDumped = false;

static void SetAlphaAll(BYTE alpha) {
    SetLayeredWindowAttributes(g_menu,  0, alpha, LWA_ALPHA);
    SetLayeredWindowAttributes(g_clock, 0, alpha, LWA_ALPHA);
    if (g_start) SetLayeredWindowAttributes(g_start, 0, alpha, LWA_ALPHA);
}

typedef HWND (WINAPI *CreateWindowInBand_t)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int,
                                            HWND, HMENU, HINSTANCE, LPVOID, DWORD);
static CreateWindowInBand_t g_createInBand = NULL;
static int g_band = -1;
static const DWORD kBandUIAccess = 2;
static const DWORD kBandSystemTools = 16;

static HWND CreateOverlay(int w, int h) {
    const DWORD ex = WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED;
    HWND hw = NULL;
    if (g_createInBand && g_band != 0) {
        const DWORD bands[2] = { kBandUIAccess, kBandSystemTools };
        for (DWORD b : bands) {
            if (g_band > 0 && (DWORD)g_band != b) continue;
            hw = g_createInBand(ex, kClassName, L"", WS_POPUP, 0, 0, w, h, NULL, NULL, g_inst, NULL, b);
            if (hw) {
                if (g_band != (int)b) Wh_Log(L"Overlay windows created in z-band %u (above taskbar, Start menu, fullscreen apps)", (unsigned)b);
                g_band = (int)b;
                break;
            }
            Wh_Log(L"CreateWindowInBand(%u) failed, error %u", (unsigned)b, (unsigned)GetLastError());
        }
        if (!hw && g_band < 0) {
            g_band = 0;
            Wh_Log(L"No higher z-band available, using ordinary topmost windows");
        }
    }
    if (!hw) hw = CreateWindowExW(ex, kClassName, L"", WS_POPUP, 0, 0, w, h, NULL, NULL, g_inst, NULL);
    return hw;
}

static void HideRealStart() {
    if (g_realHidden) return;
    HWND tray = FindWindowW(L"Shell_TrayWnd", NULL);
    if (!tray) return;
    HWND real = FindWindowExW(tray, NULL, L"Start", NULL);
    if (!real || !IsWindowVisible(real)) return;
    g_realStart = real;
    g_realHidden = true;
    ShowWindowAsync(real, SW_HIDE);
}

static void RestoreRealStart() {
    if (!g_realHidden) return;
    g_realHidden = false;
    if (g_realStart && IsWindow(g_realStart)) ShowWindowAsync(g_realStart, SW_SHOWNA);
    g_realStart = NULL;
}

static void DumpWnd(HWND w, int depth) {
    wchar_t cls[96] = L"";
    GetClassNameW(w, cls, 96);
    RECT r = {0};
    GetWindowRect(w, &r);
    Wh_Log(L"[dump] depth=%d hwnd=%p class=%s visible=%d rect=%d,%d,%d,%d style=%08X ex=%08X",
           depth, w, cls, (int)IsWindowVisible(w), (int)r.left, (int)r.top, (int)r.right, (int)r.bottom,
           (unsigned)GetWindowLongW(w, GWL_STYLE), (unsigned)GetWindowLongW(w, GWL_EXSTYLE));
    if (depth < 4)
        for (HWND c = GetWindow(w, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT)) DumpWnd(c, depth + 1);
}

struct EnumCtx { RECT r; int idx; };

static BOOL CALLBACK EnumTop(HWND w, LPARAM lp) {
    EnumCtx* c = (EnumCtx*)lp;
    c->idx++;
    if (!IsWindowVisible(w)) return TRUE;
    RECT wr, x;
    GetWindowRect(w, &wr);
    if (!IntersectRect(&x, &wr, &c->r)) return TRUE;
    wchar_t cls[96] = L"";
    GetClassNameW(w, cls, 96);
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    Wh_Log(L"[dump] z=%d hwnd=%p class=%s pid=%u ex=%08X rect=%d,%d,%d,%d%s", c->idx, w, cls, (unsigned)pid,
           (unsigned)GetWindowLongW(w, GWL_EXSTYLE), (int)wr.left, (int)wr.top, (int)wr.right, (int)wr.bottom,
           (w == g_start) ? L"  <== OUR START OVERLAY" : L"");
    return TRUE;
}

static void DebugDump(const wchar_t* tag, bool full) {
    if (!g_debug) return;
    HWND tray = FindWindowW(L"Shell_TrayWnd", NULL);
    DWORD pid = 0;
    if (tray) GetWindowThreadProcessId(tray, &pid);
    Wh_Log(L"[dump] ---- %s ---- tray=%p trayPid=%u myPid=%u start=%p alpha=%d realStartHidden=%d",
           tag, tray, (unsigned)pid, (unsigned)GetCurrentProcessId(), g_start, g_lastAlpha, (int)g_realHidden);
    if (full && tray) DumpWnd(tray, 0);
    POINT pt = { g_wa.left + MENU_W / 2, g_wa.bottom + 20 };
    HWND top = WindowFromPoint(pt);
    wchar_t cls[96] = L"(none)";
    if (top) GetClassNameW(top, cls, 96);
    Wh_Log(L"[dump] window at start button (%d,%d): %p class=%s (ours=%d)", (int)pt.x, (int)pt.y, top, cls, (int)(top == g_start));
    EnumCtx c;
    SetRect(&c.r, g_wa.left, g_wa.bottom, g_wa.left + MENU_W, g_scrH);
    c.idx = 0;
    Wh_Log(L"[dump] top-level windows covering the Start button, from the top of the z-order:");
    EnumWindows(EnumTop, (LPARAM)&c);
}

static bool EnsureStart() {
    if (g_start) return true;
    g_start = CreateOverlay(MENU_W, 40);
    if (!g_start) Wh_Log(L"Could not create the Start overlay window, error %u", (unsigned)GetLastError());
    return g_start != NULL;
}

static void PlaceStart() {
    if (!EnsureStart()) { g_gaveUp = true; return; }
    int tbH = g_scrH - g_wa.bottom;
    if (tbH < 20) tbH = 40;
    SetLayeredWindowAttributes(g_start, 0, (BYTE)(g_lastAlpha < 0 ? 0 : g_lastAlpha), LWA_ALPHA);
    SetWindowPos(g_start, HWND_TOPMOST, g_wa.left, g_wa.bottom, MENU_W, tbH,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    HideRealStart();
    DebugDump(L"after PlaceStart (alpha is still 0 here, so hit-testing skips our window)", true);
}

static void Place() {
    SetAlphaAll(0);
    g_lastAlpha = 0;
    g_raiseCount = 0;
    g_raiseSince = 0;
    g_gaveUp = false;
    g_settledDumped = false;

    int menuTop = g_wa.bottom - ITEM_COUNT * ITEM_H;
    SetWindowPos(g_menu, HWND_TOPMOST, g_wa.left, menuTop, MENU_W, ITEM_COUNT * ITEM_H,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);

    int cx = g_wa.right - CLK_RIGHT - CLK_W;
    int cy = g_wa.bottom - CLK_GAP - CLK_H;
    SetWindowPos(g_clock, HWND_TOPMOST, cx, cy, CLK_W, CLK_H,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);

    if (g_useCustomStart) PlaceStart();
    g_placed = true;
}

static void KeepStartOnTop() {
    if (g_gaveUp || !g_start) return;
    if (g_lastAlpha < 24) return;
    RECT r;
    GetWindowRect(g_start, &r);
    POINT pt = { (r.left + r.right) / 2, (r.top + r.bottom) / 2 };
    if (WindowFromPoint(pt) == g_start) return;

    DWORD now = GetTickCount();
    if (now - g_raiseSince > 1000) { g_raiseSince = now; g_raiseCount = 0; }
    if (++g_raiseCount > 5) {
        g_gaveUp = true;
        Wh_Log(L"Start overlay keeps getting covered, using the real Start button this time");
        DebugDump(L"gave up", false);
        ShowWindow(g_start, SW_HIDE);
        RestoreRealStart();
        return;
    }
    SetWindowPos(g_start, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

static void Apply() {
    if (!g_placed) Place();

    float s = g_cur * g_cur * (3.0f - 2.0f * g_cur);
    int alpha = (int)(255.0f * s + 0.5f);
    if (alpha != g_lastAlpha) {
        SetAlphaAll((BYTE)alpha);
        g_lastAlpha = alpha;
    }

    if (g_debug && !g_settledDumped && g_cur >= 1.0f) {
        g_settledDumped = true;
        DebugDump(L"fully shown", false);
    }
    if (!g_shown || !g_useCustomStart) RestoreRealStart();

    if (g_useCustomStart) {
        if (g_shown && !g_gaveUp && !IsWindowVisible(g_start)) PlaceStart();
        if (!g_gaveUp) KeepStartOnTop();
    } else if (IsWindowVisible(g_start)) {
        ShowWindow(g_start, SW_HIDE);
    }
}

static void SendWinTap() {
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD; in[0].ki.wVk = VK_LWIN;
    in[1].type = INPUT_KEYBOARD; in[1].ki.wVk = VK_LWIN; in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

static void SendWinKey(WORD vk) {
    INPUT in[4] = {};
    in[0].type = INPUT_KEYBOARD; in[0].ki.wVk = VK_LWIN;
    in[1].type = INPUT_KEYBOARD; in[1].ki.wVk = vk;
    in[2].type = INPUT_KEYBOARD; in[2].ki.wVk = vk;      in[2].ki.dwFlags = KEYEVENTF_KEYUP;
    in[3].type = INPUT_KEYBOARD; in[3].ki.wVk = VK_LWIN; in[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(4, in, sizeof(INPUT));
}
//this is fallback that opens original charms insted of remaked ones
#define MKGUID(n,a,b,c,d0,d1,d2,d3,d4,d5,d6,d7) static const GUID n = {a,b,c,{d0,d1,d2,d3,d4,d5,d6,d7}}
MKGUID(G_ImmersiveShell,   0xC2F03A33,0x21F5,0x47FA,0xB4,0xBB,0x15,0x63,0x62,0xA2,0xF2,0x39); //CLSID
MKGUID(G_ServiceProvider,  0x6D5140C1,0x7436,0x11CE,0x80,0x34,0x00,0xAA,0x00,0x60,0x09,0xFA); //IServiceProvider
MKGUID(G_MonitorSvc,       0x47094E3A,0x0CF2,0x430F,0x80,0x6F,0xCF,0x9E,0x4F,0x0F,0x12,0xDD); //monitor service
MKGUID(G_MonitorSvcIid,    0x4D4C1E64,0xE410,0x4FAA,0xBA,0xFA,0x59,0xCA,0x06,0x9B,0xFE,0xC2);
MKGUID(G_HostSvc,          0xBF63999F,0x7411,0x40DA,0x86,0x1C,0xDF,0x72,0xC0,0xFF,0xEE,0x84); //svc id
MKGUID(G_HostInner,        0xC6636EC2,0xEBA1,0x4E6D,0xA9,0x95,0x8F,0xA1,0x4B,0x8B,0x28,0x91);
MKGUID(G_CommonIid,        0x00D0F427,0xEBB3,0x4304,0xB6,0xF8,0xAE,0x4F,0xA0,0xFA,0x7C,0x20); //riid used by Start/Search/Settings
MKGUID(G_DevicesSvc,       0x62B07E68,0x89E3,0x4073,0xAC,0xC4,0x06,0xF9,0x6F,0x0D,0xDA,0x86);
MKGUID(G_DevicesIid,       0xCE05D854,0xA9D8,0x481B,0x98,0x07,0x4E,0x67,0x53,0x4B,0x33,0xCD);
MKGUID(G_StartSvc,         0x768BDC50,0xD256,0x4CE5,0x8D,0x32,0x69,0x9E,0xC0,0xC9,0xDC,0x3F);
MKGUID(G_SearchSvc,        0x705F0106,0x9F11,0x4960,0xAB,0xD0,0x13,0x78,0x4F,0xC1,0xF5,0x05);
MKGUID(G_SettingsProvSvc,  0x60ED3061,0x4E71,0x4282,0x94,0x94,0x81,0x1D,0x88,0x65,0x64,0x92); //returns an IServiceProvider
MKGUID(G_SettingsSvc,      0x3B228825,0x95E7,0x4AD9,0x86,0x16,0x5F,0x94,0xBF,0x6E,0xA1,0xFD);

static inline void** VT(void* o) { return *(void***)o; }
static void RelObj(void* o) { if (o) ((ULONG (STDMETHODCALLTYPE*)(void*))VT(o)[2])(o); }
static HRESULT QSvc(void* sp, const GUID& svc, const GUID& riid, void** out) {
    *out = NULL;
    if (!sp) return E_POINTER;
    return ((HRESULT (STDMETHODCALLTYPE*)(void*, const GUID*, const GUID*, void**))VT(sp)[3])(sp, &svc, &riid, out);
}

static void* GetCursorMonitorObj(void* sp) {
    void* ms = NULL;
    QSvc(sp, G_MonitorSvc, G_MonitorSvcIid, &ms);
    if (!ms) return NULL;
    POINT pt = {0, 0};
    GetCursorPos(&pt);
    HMONITOR hm = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    void* mon = NULL;
    ((HRESULT (STDMETHODCALLTYPE*)(void*, HMONITOR, void**))VT(ms)[6])(ms, hm, &mon);
    RelObj(ms);
    return mon;
}

static void LogHwnd(const wchar_t* tag, HWND h) {
    wchar_t cls[128] = L"", title[128] = L"";
    DWORD pid = 0;
    if (h && IsWindow(h)) {
        GetClassNameW(h, cls, 127);
        GetWindowTextW(h, title, 127);
        GetWindowThreadProcessId(h, &pid);
    }
    Wh_Log(L"hostWindow %s: hwnd=%p class=\"%s\" title=\"%s\" pid=%u", tag, (void*)h, cls, title, (unsigned)pid);
}

static HWND GetHostHwnd(void* sp) {
    HWND fg = GetForegroundWindow();
    HWND fgRoot = fg ? GetAncestor(fg, GA_ROOT) : NULL;
    HWND chain = GetDesktopWindow();
    bool chainOk = false;
    void *a = NULL, *b = NULL, *c = NULL;
    QSvc(sp, G_HostSvc, G_HostSvc, &a);
    if (a) {
        ((HRESULT (STDMETHODCALLTYPE*)(void*, void**))VT(a)[4])(a, &b);
        if (b) {
            ((HRESULT (STDMETHODCALLTYPE*)(void*, const GUID*, const GUID*, void**))VT(b)[3])(b, NULL, &G_HostInner, &c);
            if (c) {
                HWND tmp = chain;
                ((HRESULT (STDMETHODCALLTYPE*)(void*, HWND*))VT(c)[4])(c, &tmp);
                chain = tmp;
                chainOk = true;
                RelObj(c);
            }
            RelObj(b);
        }
        RelObj(a);
    }
    HWND result = chain;
    if (g_hostMode == 1 && fgRoot) result = fgRoot;
    else if (g_hostMode == 2) result = GetDesktopWindow();
    if (g_debug) {
        Wh_Log(L"hostWindow chain %s", chainOk ? L"ok" : L"incomplete (fell back to desktop)");
        LogHwnd(L"chain     ", chain);
        LogHwnd(L"foreground", fgRoot);
        LogHwnd(L"USED      ", result);
    }
    return result;
}

static bool CallCharm(void* svc, void* sp, bool withHwnd) {
    if (!svc) return false;
    void* mon = GetCursorMonitorObj(sp);
    if (!mon) return false;
    void* arg = withHwnd ? (void*)GetHostHwnd(sp) : NULL;
    HRESULT hr = ((HRESULT (STDMETHODCALLTYPE*)(void*, void*, void*, void*))VT(svc)[3])(svc, mon, arg, NULL);
    if (g_debug) Wh_Log(L"charm call returned 0x%08X", (unsigned)hr);
    RelObj(mon);
    return true;
}

enum ActiveAppKind { ACTIVE_DESKTOP, ACTIVE_UWP, ACTIVE_UNKNOWN };
static int AppContainerForWindow(HWND w) {
    DWORD pid=0; GetWindowThreadProcessId(w,&pid);
    if(!pid) return -1;
    HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);
    if(!process) return -1;
    HANDLE token=NULL; DWORD isContainer=0, len=0; int result=-1;
    if(OpenProcessToken(process,TOKEN_QUERY,&token)) {
        if(GetTokenInformation(token,TokenIsAppContainer,&isContainer,sizeof(isContainer),&len)) result=isContainer ? 1 : 0;
        CloseHandle(token);
    }
    CloseHandle(process); return result;
}
struct CoreSearch { bool found; bool uncertain; };
static BOOL CALLBACK FindUwpCore(HWND w, LPARAM arg) {
    CoreSearch* data=(CoreSearch*)arg;
    if(!IsWindowVisible(w)) return TRUE;
    wchar_t cls[128]={}; GetClassNameW(w,cls,128);
    if(wcscmp(cls,L"Windows.UI.Core.CoreWindow")!=0) return TRUE;
    int state=AppContainerForWindow(w);
    if(state==1) {data->found=true;return FALSE;}
    if(state<0) data->uncertain=true;
    return TRUE;
}
static ActiveAppKind ForegroundAppKind() {
    HWND fg=Pane::ExternalForeground(GetForegroundWindow()); if(!fg || !IsWindow(fg)) return ACTIVE_UNKNOWN;
    HWND root=GetAncestor(fg,GA_ROOT); if(!root) root=fg;
    wchar_t cls[128]={}; GetClassNameW(root,cls,128);
    if(_wcsicmp(cls,L"ApplicationFrameWindow")==0) {
        CoreSearch data={}; EnumChildWindows(root,FindUwpCore,(LPARAM)&data);
        if(data.found) return ACTIVE_UWP;
        return ACTIVE_UNKNOWN;
    }
    int container=AppContainerForWindow(root);
    if(container==1) return ACTIVE_UWP;
    if(container<0) return ACTIVE_UNKNOWN;
    return ACTIVE_DESKTOP;
}
static bool TryOwnDesktopSettings() {
    ActiveAppKind kind=ForegroundAppKind();
    if(g_debug) Wh_Log(L"Settings routing: foreground kind=%d (0 desktop, 1 UWP, 2 unknown)",(int)kind);
    if(kind!=ACTIVE_DESKTOP) return false;
    HANDLE ev=OpenEventW(EVENT_MODIFY_STATE,FALSE,L"Win8UnifiedSettingsPane_Toggle");
    if(!ev) return false;
    BOOL ok=SetEvent(ev); CloseHandle(ev);
    if(g_debug) Wh_Log(L"Settings routing: custom pane signal=%d",(int)ok);
    return ok!=FALSE;
}

static bool InvokeCharm(int id) {
    if(id==CH_DEVICES) {
        ActiveAppKind kind=ForegroundAppKind();
        HWND fg=Pane::ExternalForeground(GetForegroundWindow());
        wchar_t cls[128]={}; if(fg) GetClassNameW(fg,cls,128);
        BOOL paneReady=Pane::p_wnd && IsWindow(Pane::p_wnd);
        Wh_Log(L"[devices] charm route kind=%d (desktop=0, store=1, unknown=2) foregroundClass=%s paneReady=%d",(int)kind,cls,paneReady);
        if(kind!=ACTIVE_UWP && paneReady) {
            BOOL ok=PostMessageW(Pane::p_wnd,Pane::kDevicesOpenMessage,0,0);
            if(ok) {Wh_Log(L"[devices] charm routed to custom desktop pane");return true;}
            Wh_Log(L"[devices] post failed error=%lu; using native fallback",GetLastError());
        } else Wh_Log(L"[devices] using native fallback");
    }
    if (id == CH_SETTINGS && TryOwnDesktopSettings()) return true;
    if (id == CH_SETTINGS && ForegroundAppKind()!=ACTIVE_DESKTOP) {
        HWND prior=Pane::ExternalForeground(GetForegroundWindow());
        if(Pane::p_wnd && IsWindow(Pane::p_wnd)) {
            DWORD_PTR ignored=0; SendMessageTimeoutW(Pane::p_wnd,Pane::kNativeDismissMessage,0,0,SMTO_ABORTIFHUNG,1000,&ignored);
        }
        if(prior && IsWindow(prior)) SetForegroundWindow(prior);
    }
    if (id == CH_SEARCH) {
        HANDLE ev = OpenEventW(EVENT_MODIFY_STATE, FALSE, L"Win8UnifiedSearchPane_Toggle");
        if (ev) {
            SetEvent(ev);
            CloseHandle(ev);
            return true;
        }
    }
    if (id == CH_START) {
        HWND shell = GetShellWindow();
        if (!shell) return false;
        DWORD_PTR res = 0;
        SendMessageTimeoutW(shell, WM_SYSCOMMAND, 0xF130, 0, SMTO_ABORTIFHUNG, 1000, &res);
        return true;
    }
    void* sp = NULL;
    HRESULT hr = CoCreateInstance(G_ImmersiveShell, NULL, CLSCTX_LOCAL_SERVER, G_ServiceProvider, (void**)&sp);
    if (FAILED(hr) || !sp) {
        if (g_debug) Wh_Log(L"CoCreateInstance(ImmersiveShell) failed 0x%08X", (unsigned)hr);
        return false;
    }
    bool ok = false;
    void* svc = NULL;
    switch (id) {
    case CH_SETTINGS:       //shows Settings
        QSvc(sp, G_DevicesSvc, G_DevicesIid, &svc);
        ok = CallCharm(svc, sp, false);
        break;
    case CH_DEVICES:        //shows Devices
        QSvc(sp, G_StartSvc, G_CommonIid, &svc);
        ok = CallCharm(svc, sp, true);
        break;
    case CH_SHARE:          //shows Share
        QSvc(sp, G_SearchSvc, G_CommonIid, &svc);
        ok = CallCharm(svc, sp, true);
        break;
    case CH_SEARCH: {       //shows Search
        void* sp2 = NULL;
        QSvc(sp, G_SettingsProvSvc, G_ServiceProvider, &sp2);
        if (sp2) {
            QSvc(sp2, G_SettingsSvc, G_CommonIid, &svc);
            ok = CallCharm(svc, sp, true);
            RelObj(sp2);
        }
        break;
    }
    }
    RelObj(svc);
    RelObj(sp);
    if (!ok && g_debug) Wh_Log(L"charm %d: COM path unavailable, using key fallback", id);
    return ok;
}

static void Tick() {
    DWORD now = GetTickCount();
    DWORD dt = g_last ? (now - g_last) : 16;
    g_last = now;

    POINT p; GetCursorPos(&p);
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &g_wa, 0);
    g_scrH = GetSystemMetrics(SM_CYSCREEN);
    int menuTop = g_wa.bottom - ITEM_COUNT * ITEM_H;

    int cs = g_cornerSize;
    bool corner = (p.x >= 0 && p.x < cs && p.y >= g_scrH - cs && p.y < g_scrH);
    bool inside = (p.x >= 0 && p.x < MENU_W + 8 && p.y >= menuTop - 8 && p.y < g_scrH);

    if (!g_shown) {
        if (corner) {
            if (!g_hotSince) g_hotSince = now;
            else if (now - g_hotSince >= (DWORD)g_showDelay) {
                g_shown = true; g_hotSince = 0; g_leaveSince = 0;
                InvalidateRect(g_clock, NULL, FALSE);
            }
        } else {
            g_hotSince = 0;
        }
    } else {
        if (inside) g_leaveSince = 0;
        else if (!g_leaveSince) g_leaveSince = now;
        else if (now - g_leaveSince >= (DWORD)g_hideDelay) g_shown = false;
    }

    //hover
    int hv = -1;
    if (g_shown && p.x >= 0 && p.x < MENU_W && p.y >= menuTop && p.y < g_scrH) {
        hv = (p.y - menuTop) / ITEM_H;
        if (hv > ITEM_COUNT) hv = ITEM_COUNT;
    }
    if (hv != g_hover) {
        g_hover = hv;
        InvalidateRect(g_menu, NULL, FALSE);
        if (g_start) InvalidateRect(g_start, NULL, FALSE);
    }

    //animation
    float step = (float)dt / (float)ANIM_MS;
    if (g_shown) { g_cur += step; if (g_cur > 1.0f) g_cur = 1.0f; }
    else         { g_cur -= step; if (g_cur < 0.0f) g_cur = 0.0f; }

    if (g_cur > 0.0f) {
        Apply();
        if (++g_tickN % 30 == 0) InvalidateRect(g_clock, NULL, FALSE);
    } else if (IsWindowVisible(g_menu)) {
        ShowWindow(g_menu, SW_HIDE);
        ShowWindow(g_clock, SW_HIDE);
        ShowWindow(g_start, SW_HIDE);
        RestoreRealStart();
        g_placed = false;
        g_lastAlpha = -1;
        g_gaveUp = false;
    }
}

static LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_PAINT:
        PaintWnd(h, h == g_menu);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_TIMER:
        if (h == g_menu) Tick();
        return 0;
    case WM_LBUTTONUP:
        if (h == g_start) {
            g_shown = false;
            if (!InvokeCharm(CH_START)) SendWinTap();
            return 0;
        }
        if (h == g_menu) {
            int y = (short)HIWORD(lp);
            int idx = y / ITEM_H;
            if (idx >= 0 && idx < ITEM_COUNT) {
                g_shown = false;
                if (!InvokeCharm(g_items[idx].id)) SendWinKey(g_items[idx].vk);
            }
        }
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static DWORD WINAPI UiThread(LPVOID) {
    HANDLE mtx = CreateMutexW(NULL, FALSE, L"Local\\Win8CharmsMod8102");
    if (GetLastError() == ERROR_ALREADY_EXISTS) { CloseHandle(mtx); return 0; }

    HRESULT coHr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    bool coInited = SUCCEEDED(coHr);

    HINSTANCE inst = GetModuleHandleW(NULL);
    g_inst = inst;
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(32512));
    wc.lpszClassName = kClassName;
    RegisterClassW(&wc);
    LoadIcons();

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    g_createInBand = (CreateWindowInBand_t)(void*)GetProcAddress(user32, "CreateWindowInBand");
    if (!g_createInBand) Wh_Log(L"CreateWindowInBand is not available on this system");

    g_menu  = CreateOverlay(MENU_W, ITEM_H * ITEM_COUNT);
    g_clock = CreateOverlay(CLK_W, CLK_H);
    SetTimer(g_menu, 1, 16, NULL);

    MSG m;
    while (GetMessageW(&m, NULL, 0, 0)) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }

    KillTimer(g_menu, 1);
    RestoreRealStart();
    DestroyWindow(g_menu);
    DestroyWindow(g_clock);
    if (g_start) DestroyWindow(g_start);
    g_start = NULL;
    UnregisterClassW(wc.lpszClassName, inst);
    FreeIcons();
    if (coInited) CoUninitialize();
    CloseHandle(mtx);
    return 0;
}

static void LoadSettings() {
    PCWSTR s = Wh_GetStringSetting(L"startButton");
    g_useCustomStart = !(s && wcscmp(s, L"windows") == 0);
    Wh_FreeStringSetting(s);
    g_debug = Wh_GetIntSetting(L"debugLog") != 0;
    {
        PCWSTR hw = Wh_GetStringSetting(L"hostWindow");
        g_hostMode = (hw && wcscmp(hw, L"foreground") == 0) ? 1 : (hw && wcscmp(hw, L"desktop") == 0) ? 2 : 0;
        Wh_FreeStringSetting(hw);
    }
    int cs = Wh_GetIntSetting(L"cornerSize");
    if (cs < 1)  cs = 1;
    if (cs > 60) cs = 60;
    g_cornerSize = cs;
    int sd = Wh_GetIntSetting(L"showDelay");
    int hd = Wh_GetIntSetting(L"hideDelay");
    if (sd < 0) sd = 0;
    if (sd > 5000) sd = 5000;
    if (hd < 0) hd = 0;
    if (hd > 5000) hd = 5000;
    g_showDelay = sd;
    g_hideDelay = hd;
}

void Bar_SettingsChanged() {
    LoadSettings();
    g_gaveUp = false;
}

BOOL Bar_Init() {
    LoadSettings();
    g_thread = CreateThread(NULL, 0, UiThread, NULL, 0, &g_tid);
    return g_thread != NULL;
}

void Bar_Uninit() {
    if (g_thread) {
        PostThreadMessageW(g_tid, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 3000);
        CloseHandle(g_thread);
        g_thread = NULL;
    }
}
} //namespace Bar

namespace Pane {
static void RequestSettingsViaBar() { if(!Bar::InvokeCharm(0)) Bar::SendWinKey('I'); }
}
//i think this mod is a little human slopied
//i have to change it in final dll

// =====================================================================================
// Entry point unici. Una sola mod, un solo Wh_ModInit: ogni parte si inizializza nella
// sua funzione e un fallimento di una non lascia l'altra a meta'.
// =====================================================================================
BOOL Wh_ModInit() {
    if (!Bar::Bar_Init()) {
        Wh_Log(L"[shell] the Charms bar failed to start");
        return FALSE;
    }
    if (!Pane::Pane_Init()) {
        Wh_Log(L"[shell] the search pane failed to start; stopping the Charms bar");
        Bar::Bar_Uninit();
        return FALSE;
    }
    if (!StartMenu_Init()) {
        Wh_Log(L"[shell] the Start menu failed to start; stopping the rest");
        Pane::Pane_Uninit();
        Bar::Bar_Uninit();
        return FALSE;
    }
    Wh_Log(L"[shell] Start menu, Charms bar and search pane are running");
    return TRUE;
}

void Wh_ModSettingsChanged() {
    Bar::Bar_SettingsChanged();
    Pane::Pane_SettingsChanged();
    StartMenu_SettingsChanged();
}

void Wh_ModUninit() {
    StartMenu_Uninit();
    Pane::Pane_Uninit();
    Bar::Bar_Uninit();
}
