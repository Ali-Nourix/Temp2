# Window Workspace Manager — proof of concept

**Status: early Phase 1/2 preview, not a complete product.** A small C++20 Win32 desktop application for manually associating live independent windows with custom workspaces, saving their positions, and trying to restore those positions. This is not a Windows Snap Group and does not add workspace cards to Task View. It is not ready for production use.

## Supported-API feasibility

Microsoft documents `IVirtualDesktopManager::GetWindowDesktopId`, `IsWindowOnCurrentVirtualDesktop`, and `MoveWindowToDesktop`, but not an API in that interface to enumerate/create/name/switch desktops. Microsoft's guidance describes virtual desktops as an end-user feature, and the move API is intended to keep an application's related windows together—not as general control over other applications. This preview reads a window's desktop ID where the call succeeds, but does not move or switch desktops. Cloaked windows, including windows on inactive desktops, are filtered out. A stored desktop GUID is informational; it may change and is not a permanent identity.

We found no documented public Windows API for creating arbitrary native Snap Groups or injecting an independent workspace card into Win+Tab. Windows Snap remains user-managed. This preview does not patch or inject into Explorer or use undocumented desktop interfaces. Arrange windows with Windows Snap manually if desired; moving them with this app does **not** create a Snap Group.

Sources: [Microsoft: IVirtualDesktopManager](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nn-shobjidl_core-ivirtualdesktopmanager), [Microsoft: GetWindowDesktopId](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-ivirtualdesktopmanager-getwindowdesktopid), [Microsoft: virtual desktops are end-user managed](https://devblogs.microsoft.com/oldnewthing/20201123-00/?p=104476), and [Microsoft: Snap layouts](https://www.microsoft.com/en-us/windows/learning-center/organize-desktop-snap-layouts).

## What this preview actually does

- Enumerates visible, unowned, non-tool, non-cloaked top-level windows with accessible process images. Captures title, class, PID, transient HWND, executable path, rectangle, nearest monitor device name, and desktop GUID if available. It skips its own process and inaccessible processes; this heuristic is not equivalent to Windows' Task View filtering.
- Optionally queries WMI for Chromium/Comet/Firefox/Edge process command lines. When a recognized profile argument appears, it displays a **process-level hint**, not verified per-window identity. Shared Chromium browser processes can own windows from several profiles, and command line arguments can be absent or misleading. Enter an optional manual profile label when adding a window. The command line is held only in memory and not saved; it may itself contain sensitive values. The app does not read browser passwords, cookies, tokens or authentication databases from browser storage. WMI may be unavailable or slow.
- Creates, renames and deletes workspaces; adds and removes windows through buttons; saves JSON in `%LOCALAPPDATA%\WindowWorkspaceManager\workspaces.json`; records labels and layout. Deleting a workspace does not close its applications.
- Re-matches by exact executable path, window class and title, **only when exactly one current window matches**. If a title changes, a process is inaccessible, or multiple windows have the same identity, the entry is skipped; profile labels are not treated as proof of identity. Handles and process IDs are never persisted. No launching or duplicate-process guessing is performed.
- Restores eligible windows' saved rectangle to the nearest available monitor's work area and requests foreground activation. Windows can deny foreground activation. Windows currently minimized are restored. Layout is clamped to a visible work area; monitor identifiers are recorded but not used for full topology restoration. Windows on inactive virtual desktops may not be discoverable.
- Automatically writes settings after changes using a temporary replacement file. If loading settings fails, saving is disabled rather than overwriting the unreadable file. Titles, executable paths, profile labels, and desktop IDs may be sensitive; delete the settings file to remove saved data.

## Known gaps / next phases

No app icon or thumbnail cards, drag-and-drop, workspace colors/icons, automatic rules, minimize-other-workspaces, profile-specific launch, launch-command saving, reliable browser-profile attribution, Firefox profile integration, complete multi-monitor topology/DPI handling, dark theme, settings page, installer, or native Task View integration. No foreign-window virtual desktop moves, desktop enumeration, or switches. A manual profile label is descriptive only and cannot distinguish identical windows. Title-based identity is intentionally conservative and often cannot restore after a restart. Race conditions remain possible if a handle is recycled between validation and a Win32 call; do not use on critical work without testing. WMI queries run on the UI thread in this preview. Per-monitor DPI awareness has not been implemented. This is a functional proof of concept, not the complete specification.

## Build and run

Windows 11 x64, Visual Studio 2022 with **Desktop development with C++**, Windows SDK, and CMake 3.20+:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\WindowWorkspaceManager.exe
```

Choose a workspace, select a discovered window, optionally type a manual profile label, and click **Add selected window**. **Save layout** records current positions; **Activate** attempts to restore uniquely matched windows. **Refresh** resamples the current desktop. Windows may prevent focus stealing. The window discovery integration test starts a controlled native window in a child process and requires an interactive desktop; a headless or restricted CI environment can prevent that test from succeeding.

## Design and dependencies

The preview uses direct Win32 controls for low footprint, no runtime UI framework dependency, and a minimal native proof of concept. Its visuals are deliberately basic—not the requested final Windows 11 design. A later UI can use WinUI 3/C++/WinRT while retaining the engine, but requires additional Windows App SDK packaging and testing. JSON was chosen for human-readable small workspace configurations, with schema versioning and no runtime database service. Atomic replacement is best effort, not a crash-proof database transaction. Vendor dependency: nlohmann/json 3.11.3, MIT license (`third_party/nlohmann/LICENSE.MIT`). Project license: Apache-2.0 (`LICENSE`).

`src/core` holds portable workspace and persistence logic; `src/windows` contains Win32 discovery, process inspection and layout; `src/ui` holds the preview shell; `tests` contains engine and Windows discovery tests; `.github/workflows/windows.yml` builds and tests on Windows and uploads the executable.
