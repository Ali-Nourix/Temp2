#pragma once
#include "core/Workspace.h"
namespace wwm {
std::vector<std::size_t> filter_switcher(const std::vector<Window>& windows, const Workspace* workspace, const SwitcherSettings& settings, const std::string& search);
}
