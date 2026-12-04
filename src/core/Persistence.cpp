#include "core/Persistence.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <system_error>
#ifdef _WIN32
#include <windows.h>
#endif
using nlohmann::json;
namespace wwm {
bool save_state(const std::filesystem::path& path,const State& state,std::string& error) { try {
 json root={{"version",1},{"workspaces",json::array()}};
 root["switcher"]={{"hideExecutable",state.switcher.hideExecutable},{"hideTitle",state.switcher.hideTitle},{"workspaceOnly",state.switcher.workspaceOnly},{"showPreview",state.switcher.showPreview}};
 for(const auto& w:state.workspaces) { json jw={{"name",w.name},{"windows",json::array()}}; for(const auto& e:w.windows) jw["windows"].push_back({{"executable",e.identity.executable},{"class",e.identity.windowClass},{"title",e.identity.title},{"profileLabel",e.identity.profileLabel},{"bounds",{{"x",e.bounds.x},{"y",e.bounds.y},{"width",e.bounds.width},{"height",e.bounds.height}}},{"monitor",e.monitor},{"desktop",e.desktop}}); root["workspaces"].push_back(jw); }
 std::filesystem::create_directories(path.parent_path()); auto tmp=path; tmp += ".tmp"; { std::ofstream f(tmp,std::ios::binary|std::ios::trunc); if(!f) throw std::runtime_error("Cannot open temporary file"); f<<root.dump(2)<<'\n'; f.flush(); if(!f) throw std::runtime_error("Cannot write temporary file"); }
#ifdef _WIN32
 if(!MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) throw std::runtime_error("Cannot replace settings file");
#else
 std::filesystem::rename(tmp,path);
#endif
 return true; } catch(const std::exception& e) {error=e.what(); return false;} }
bool load_state(const std::filesystem::path& path,State& state,std::string& error) { try {
 if(!std::filesystem::exists(path)) { state={}; return true; } if(std::filesystem::file_size(path)>10*1024*1024) throw std::runtime_error("Settings file exceeds 10 MiB"); std::ifstream f(path,std::ios::binary); if(!f) throw std::runtime_error("Cannot open settings file"); auto root=json::parse(f); if(root.at("version").get<int>()!=1) throw std::runtime_error("Unsupported settings version"); State loaded; if(root.contains("switcher")) { const auto& settings=root.at("switcher"); loaded.switcher.hideExecutable=settings.value("hideExecutable",std::string{}); loaded.switcher.hideTitle=settings.value("hideTitle",std::string{}); loaded.switcher.workspaceOnly=settings.value("workspaceOnly",false); loaded.switcher.showPreview=settings.value("showPreview",true); } auto& list=root.at("workspaces"); if(!list.is_array() || list.size()>1000) throw std::runtime_error("Invalid workspace list"); for(const auto& w:list) { Workspace workspace; workspace.name=w.at("name").get<std::string>(); if(workspace.name.empty()) throw std::runtime_error("Empty workspace name"); auto& entries=w.at("windows"); if(!entries.is_array() || entries.size()>10000) throw std::runtime_error("Invalid window list"); for(const auto& e:entries) { Entry entry; entry.identity={e.at("executable").get<std::string>(),e.at("class").get<std::string>(),e.at("title").get<std::string>(),e.value("profileLabel",std::string{})}; auto& b=e.at("bounds"); entry.bounds={b.at("x").get<int>(),b.at("y").get<int>(),b.at("width").get<int>(),b.at("height").get<int>()}; entry.monitor=e.value("monitor",std::string{}); entry.desktop=e.value("desktop",std::string{}); workspace.windows.push_back(entry); } loaded.workspaces.push_back(workspace); } state=std::move(loaded); return true; } catch(const std::exception& e){error=e.what(); return false;} }
}
