#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace wwm {
struct Rect { int x=0, y=0, width=0, height=0; };
struct Identity { std::string executable, windowClass, title, profileLabel; };
struct Window { Identity identity; Rect bounds; std::string monitor, desktop; std::uintptr_t handle=0; std::uint32_t pid=0; std::string commandLine; };
struct Entry { Identity identity; Rect bounds; std::string monitor, desktop; };
struct Workspace { std::string name; std::vector<Entry> windows; };
struct SwitcherSettings { std::string hideExecutable, hideTitle; bool workspaceOnly=false, showPreview=true; };
struct State { std::vector<Workspace> workspaces; SwitcherSettings switcher; };
// Exact matching is intentional: ambiguity must never move a different window.
bool same_identity(const Identity&, const Identity&);
int unique_match(const Identity&, const std::vector<Window>&);
bool add_window(State&, std::size_t workspace, const Window&, std::string& error);
bool create_workspace(State&, const std::string&, std::string& error);
}
