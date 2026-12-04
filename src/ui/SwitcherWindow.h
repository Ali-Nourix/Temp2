#pragma once
#include "core/Workspace.h"
#include <windows.h>
#include <filesystem>
namespace wwm {
void open_switcher(HWND owner, State* state, const Workspace* selectedWorkspace, const std::filesystem::path& path, bool persistenceReady);
bool switcher_pretranslate(MSG* message);
}
