# Implementation status

This repository contains a phased proof of concept, not the full requested application. See README for supported features, safety limitations, and remaining work. Do not describe this as a native Snap Group implementation.

- Phase 1: window discovery, conservative process-level browser hints, manual grouping, supported-API assessment implemented; profile attribution is not verified per HWND.
- Phase 2: basic JSON persistence and conservative layout restore implemented; no process relaunch.
- Phase 3: separate dark native switcher with searchable window cards, app icons, optional DWM previews, configurable hide filters, and custom workspace cards that suppress duplicate members and fall back to individual windows when fewer than two members are eligible. This does not discover or track real Windows Snap Groups. Workspace management remains basic; no drag-and-drop, light theme, or DPI-adaptive layout. The switcher uses Ctrl+Alt+Space and does not intercept Windows Alt+Tab.
- Phase 4: virtual desktop GUID inspection only; automatic rules and browser launch absent.
- Phase 5: CMake, tests, Windows Actions build; packaging and installer absent. Functional testing on real Windows 11, multi-monitor/DPI, multiple browser profiles, and multiple desktops remains necessary.
