#include "core/SwitcherFilter.h"
#include <algorithm>
#include <cctype>
namespace wwm {
static std::string fold(std::string s) { for(auto& c:s) if(static_cast<unsigned char>(c)<128)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));return s; }
static bool contains(const std::string& s,const std::string& needle) { return fold(s).find(fold(needle))!=std::string::npos; }
static bool any_term(const std::string& value,const std::string& terms) { std::size_t start=0; while(start<=terms.size()) { auto end=terms.find(';',start); auto part=terms.substr(start,end==std::string::npos?std::string::npos:end-start); auto first=part.find_first_not_of(" \t"); auto last=part.find_last_not_of(" \t"); if(first!=std::string::npos && contains(value,part.substr(first,last-first+1)))return true; if(end==std::string::npos)break;start=end+1;}return false; }
std::vector<std::size_t> filter_switcher(const std::vector<Window>& windows,const Workspace* workspace,const SwitcherSettings& settings,const std::string& search) {
 std::vector<std::size_t> result; for(std::size_t i=0;i<windows.size();++i) { const auto& id=windows[i].identity;
  if(!settings.hideExecutable.empty()&&any_term(id.executable,settings.hideExecutable))continue;
  if(!settings.hideTitle.empty()&&any_term(id.title,settings.hideTitle))continue;
  if(!search.empty()&&!contains(id.title,search)&&!contains(id.executable,search))continue;
  if(settings.workspaceOnly) { if(!workspace)continue; bool found=false; for(const auto& entry:workspace->windows) if(same_identity(entry.identity,id) && unique_match(entry.identity,windows)==static_cast<int>(i)) {found=true;break;} if(!found)continue; }
  result.push_back(i);
 } return result;
}
}
