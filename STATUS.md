# Implementation status

This repository contains a phased proof of concept, not the full requested application. See README for supported features, safety limitations, and remaining work. Do not describe this as a native Snap Group implementation.

- Phase 1: window discovery, conservative process-level browser hints, manual grouping, supported-API assessment implemented; profile attribution is not verified per HWND.
- Phase 2: basic JSON persistence and conservative layout restore implemented; no process relaunch.
- Phase 3: basic native Win32 controls only; no cards, icons, thumbnails, or drag-and-drop.
- Phase 4: virtual desktop GUID inspection only; automatic rules and browser launch absent.
- Phase 5: CMake, tests, Windows Actions build; packaging and installer absent. Functional testing on real Windows 11, multi-monitor/DPI, multiple browser profiles, and multiple desktops remains necessary.
