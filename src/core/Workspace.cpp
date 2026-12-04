#include "core/Workspace.h"
#include <algorithm>
#include <cctype>
namespace wwm {
static std::string lower(std::string s) { std::transform(s.begin(),s.end(),s.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));}); return s; }
bool same_identity(const Identity& a,const Identity& b) { return !a.executable.empty() && !a.windowClass.empty() && lower(a.executable)==lower(b.executable) && a.windowClass==b.windowClass && a.title==b.title; }
int unique_match(const Identity& id,const std::vector<Window>& windows) { int result=-1; for(std::size_t i=0;i<windows.size();++i) if(same_identity(id,windows[i].identity)) { if(result!=-1) return -1; result=static_cast<int>(i); } return result; }
bool create_workspace(State& state,const std::string& name,std::string& err) { if(name.empty() || name.size()>256) { err="Name must contain 1–256 UTF-8 bytes."; return false; } for(auto& w:state.workspaces) if(w.name==name) { err="A workspace already has that name."; return false; } state.workspaces.push_back({name,{}}); return true; }
bool add_window(State& state,std::size_t index,const Window& window,std::string& err) { if(index>=state.workspaces.size() || window.identity.executable.empty() || window.identity.windowClass.empty()) { err="Window identity is unavailable."; return false; } for(const auto& w:state.workspaces) for(const auto& e:w.windows) if(same_identity(e.identity,window.identity)) { err="This window identity is already assigned. Identical windows cannot be distinguished safely."; return false; } state.workspaces[index].windows.push_back({window.identity,window.bounds,window.monitor,window.desktop}); return true; }
}
