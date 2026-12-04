#pragma once
#include "core/Workspace.h"
#include <string>
#include <vector>
#include <windows.h>
namespace wwm {
std::string utf8(const std::wstring&);
std::wstring wide(const std::string&);
std::string process_image(DWORD pid);
std::string process_command_line(DWORD pid);
std::string browser_hint(const std::string& executable,const std::string& command);
std::vector<Window> discover_windows(HWND exclude=nullptr);
bool apply_layout(const Window&,const Entry&);
}
