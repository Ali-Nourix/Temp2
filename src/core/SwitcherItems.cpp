#include "core/SwitcherItems.h"
#include "core/SwitcherFilter.h"
#include <algorithm>
#include <cctype>
namespace wwm {
namespace {
std::string fold(std::string s) { for(auto& c:s) if(static_cast<unsigned char>(c)<128)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; }
bool matches(const std::string& value,const std::string& q){return fold(value).find(fold(q))!=std::string::npos;}
}
std::vector<SwitcherItem> build_switcher_items(const std::vector<Window>& windows,const std::vector<Workspace>& workspaces,int selected,const SwitcherSettings& settings,const std::string& search){
 SwitcherSettings hideOnly=settings;hideOnly.workspaceOnly=false;
 auto visible=filter_switcher(windows,nullptr,hideOnly,"");std::vector<bool> eligible(windows.size(),false),claimed(windows.size(),false);for(auto i:visible)eligible[i]=true;
 std::vector<SwitcherItem> result;
 for(std::size_t w=0;w<workspaces.size();++w){if(settings.workspaceOnly && static_cast<int>(w)!=selected)continue;std::vector<std::size_t> members;
  for(const auto& entry:workspaces[w].windows){int match=unique_match(entry.identity,windows);if(match>=0){auto i=static_cast<std::size_t>(match);if(eligible[i]&&!claimed[i]&&std::find(members.begin(),members.end(),i)==members.end())members.push_back(i);}}
  if(members.size()<2)continue;
  for(auto i:members)claimed[i]=true;
  bool hit=search.empty()||matches(workspaces[w].name,search);for(auto i:members)hit=hit||matches(windows[i].identity.title,search)||matches(windows[i].identity.executable,search);
  if(hit)result.push_back({workspaces[w].name,std::move(members)});
 }
 for(auto i:visible){if(claimed[i])continue;if(settings.workspaceOnly){if(selected<0||static_cast<std::size_t>(selected)>=workspaces.size())continue;bool belongs=false;for(const auto& e:workspaces[selected].windows)if(unique_match(e.identity,windows)==static_cast<int>(i)){belongs=true;break;}if(!belongs)continue;}
  const auto& id=windows[i].identity;if(!search.empty()&&!matches(id.title,search)&&!matches(id.executable,search))continue;result.push_back({{}, {i}});
 }
 return result;
}
}
