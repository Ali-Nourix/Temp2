# Window Workspace Manager — proof of concept

**Status: early Phase 1/2 preview, not a complete product.** A small C++20 Win32 desktop application with an independent, filterable window switcher and basic workspace management. This is not a Windows Snap Group and does not add workspace cards to Task View. The preview does not enumerate real Windows Snap Group membership, hide native group members, or detect a native group dissolving. It does collapse explicitly assigned custom workspaces into group cards inside its own switcher. It is not ready for production use.

## Supported-API feasibility

Microsoft documents `IVirtualDesktopManager::GetWindowDesktopId`, `IsWindowOnCurrentVirtualDesktop`, and `MoveWindowToDesktop`, but not an API in that interface to enumerate/create/name/switch desktops. Microsoft's guidance describes virtual desktops as an end-user feature, and the move API is intended to keep an application's related windows together—not as general control over other applications. This preview reads a window's desktop ID where the call succeeds, but does not move or switch desktops. Cloaked windows, including windows on inactive desktops, are filtered out. A stored desktop GUID is informational; it may change and is not a permanent identity.

We found no documented public Windows API for enumerating native Snap Groups and their member HWNDs, creating arbitrary native Snap Groups, or injecting an independent workspace card into Win+Tab. The documented IsWindowArranged API reports an individual arranged-window state, not group membership; its availability must be checked at runtime. Geometry alone cannot reliably establish native group membership. Windows Snap remains user-managed. This preview does not patch or inject into Explorer or use undocumented desktop interfaces. Arrange windows with Windows Snap manually if desired; moving them with this app does **not** create a Snap Group.

Sources: [Microsoft: IVirtualDesktopManager](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nn-shobjidl_core-ivirtualdesktopmanager), [Microsoft: GetWindowDesktopId](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-ivirtualdesktopmanager-getwindowdesktopid), [Microsoft: virtual desktops are end-user managed](https://devblogs.microsoft.com/oldnewthing/20201123-00/?p=104476), and [Microsoft: Snap layouts](https://www.microsoft.com/en-us/windows/learning-center/organize-desktop-snap-layouts).

## Custom window switcher

While the application is running, open the separate switcher with **Ctrl+Alt+Space** or the **Switcher** button. If the shortcut is already taken, the app warns you and the button remains available. The Windows Alt+Tab UI and shortcut are unchanged; no Explorer injection or keyboard hook is used.

Create a workspace in the main window and manually add two or more uniquely identifiable windows. The switcher presents its currently matched, visible members as **one CUSTOM GROUP card**, not duplicate window cards. Selecting it requests foreground activation for its visible members without changing their geometry. If fewer than two eligible members remain—for example, one closes or is excluded by a filter—the remaining window appears individually. A timer detects closed handles while the switcher is open; use Refresh to discover other changes. The saved workspace remains, and the group may reappear when its members match again. This behavior is based only on the app's workspace membership, not Windows Snap membership. If a native Snap Group dissolves while its windows remain open, this app cannot detect that event; edit or remove the custom workspace manually.

Search by window title, executable or custom group name. Open **Customize** to hide apps or titles by entering case-insensitive ASCII substrings (separate multiple terms with `;`), optionally show only uniquely matched windows in the currently selected workspace, and toggle live DWM thumbnails (up to four per custom group). Hidden windows are excluded from a group and are not activated from that group. Click **Save filters** to persist these options; the search query itself is not saved. Double-click a result or select it and press Enter; Escape closes the switcher. Windows can deny foreground activation and protected/minimized windows may not produce thumbnails. The switcher refreshes when opened or when **Refresh windows** is clicked, and its order follows window enumeration rather than a guaranteed Alt+Tab MRU order.

The switcher uses a dark native Win32 popup with window and custom-group cards, app icons, and live previews; the workspace-management screen remains a basic preview. The switcher is fixed-size, not yet DPI-adaptive or light-themed, and requires further usability and visual testing on real Windows 11 displays. It is not a complete configurable replacement for Windows Alt+Tab. It does not expose browser tabs or reliably distinguish two windows with identical identity.

## What this preview actually does

- Enumerates visible, unowned, non-tool, non-cloaked top-level windows with accessible process images. Captures title, class, PID, transient HWND, executable path, rectangle, nearest monitor device name, and desktop GUID if available. It skips its own process and inaccessible processes; this heuristic is not equivalent to Windows' Task View filtering.
- Optionally queries WMI for Chromium/Comet/Firefox/Edge process command lines. When a recognized profile argument appears, it displays a **process-level hint**, not verified per-window identity. Shared Chromium browser processes can own windows from several profiles, and command line arguments can be absent or misleading. Enter an optional manual profile label when adding a window. The command line is held only in memory and not saved; it may itself contain sensitive values. The app does not read browser passwords, cookies, tokens or authentication databases from browser storage. WMI may be unavailable or slow.
- Creates, renames and deletes workspaces; adds and removes windows through buttons; saves JSON in `%LOCALAPPDATA%\WindowWorkspaceManager\workspaces.json`; records labels and layout. Deleting a workspace does not close its applications.
- Re-matches by exact executable path, window class and title, **only when exactly one current window matches**. If a title changes, a process is inaccessible, or multiple windows have the same identity, the entry is skipped; profile labels are not treated as proof of identity. Handles and process IDs are never persisted. No launching or duplicate-process guessing is performed.
- Restores eligible windows' saved rectangle to the nearest available monitor's work area and requests foreground activation. Windows can deny foreground activation. Windows currently minimized are restored. Layout is clamped to a visible work area; monitor identifiers are recorded but not used for full topology restoration. Windows on inactive virtual desktops may not be discoverable.
- Automatically writes settings after changes using a temporary replacement file. If loading settings fails, saving is disabled rather than overwriting the unreadable file. Titles, executable paths, profile labels, and desktop IDs may be sensitive; delete the settings file to remove saved data.

## Known gaps / next phases

No workspace card thumbnails, drag-and-drop, workspace colors/icons, automatic grouping rules, minimize-other-workspaces, profile-specific launch, launch-command saving, reliable browser-profile attribution, Firefox profile integration, complete multi-monitor topology/DPI handling, light theme or DPI-adaptive layout, separate settings page, installer, or native Task View integration. No foreign-window virtual desktop moves, desktop enumeration, or switches. A manual profile label is descriptive only and cannot distinguish identical windows. Title-based identity is intentionally conservative and often cannot restore after a restart. Race conditions remain possible if a handle is recycled between validation and a Win32 call; do not use on critical work without testing. WMI queries run on the UI thread in this preview. Per-monitor DPI awareness has not been implemented. This is a functional proof of concept, not the complete specification.

## Build and run

Windows 11 x64, Visual Studio 2022 with **Desktop development with C++**, Windows SDK, and CMake 3.20+:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\WindowWorkspaceManager.exe
```

To try the switcher, press Ctrl+Alt+Space while the app is running. To manage workspaces, choose a workspace, select a discovered window, optionally type a manual profile label, and click **Add selected window**. **Save layout** records current positions; **Activate** attempts to restore uniquely matched windows. **Refresh** resamples the current desktop. Windows may prevent focus stealing. The window discovery, switcher UI, and custom-group UI integration tests create controlled native windows and require an interactive desktop; a headless or restricted CI environment can prevent that test from succeeding.

## Design and dependencies

The preview uses direct Win32 controls and GDI for low footprint and no runtime UI framework dependency. Its dark switcher is an early design, not a finished adaptive Windows 11 experience. A later UI can use WinUI 3/C++/WinRT while retaining the engine, but requires additional Windows App SDK packaging and testing. JSON was chosen for human-readable small workspace configurations, with schema versioning and no runtime database service. Atomic replacement is best effort, not a crash-proof database transaction. Vendor dependency: nlohmann/json 3.11.3, MIT license (`third_party/nlohmann/LICENSE.MIT`). Project license: Apache-2.0 (`LICENSE`).

`src/core` holds portable workspace and persistence logic; `src/windows` contains Win32 discovery, process inspection and layout; `src/ui` holds the preview shell; `tests` contains engine and Windows discovery tests; `.github/workflows/windows.yml` builds and tests on Windows and uploads the executable.

The GitHub Actions MSVC executable requires the Microsoft Visual C++ 2015–2022 x64 Redistributable if its runtime is not already installed.

The currently requested behavior—one real Windows Snap Group in the native Alt+Tab list without duplicate member windows, followed by automatic ungrouping—is not implemented and has not been established as possible with documented APIs.
