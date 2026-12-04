#pragma once
#include "core/Workspace.h"
namespace wwm {
struct SwitcherItem {
 std::string groupName; // Empty means a standalone window, never a native Snap Group.
 std::vector<std::size_t> windowIndices;
};
std::vector<SwitcherItem> build_switcher_items(const std::vector<Window>& windows,const std::vector<Workspace>& workspaces,int selectedWorkspace,const SwitcherSettings& settings,const std::string& search);
}
