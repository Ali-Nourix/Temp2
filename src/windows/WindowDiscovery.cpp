#include "windows/WindowDiscovery.h"
#include <dwmapi.h>
#include <shobjidl.h>
#include <unordered_map>
namespace wwm {
struct Context { HWND exclude; IVirtualDesktopManager* desktop; std::vector<Window> windows; std::unordered_map<DWORD,std::string> commands; };
static BOOL CALLBACK visit(HWND h,LPARAM p) { auto& c=*reinterpret_cast<Context*>(p); if(h==c.exclude || !IsWindowVisible(h) || GetWindow(h,GW_OWNER))return TRUE; LONG_PTR ex=GetWindowLongPtrW(h,GWL_EXSTYLE); if((ex&WS_EX_TOOLWINDOW) && !(ex&WS_EX_APPWINDOW))return TRUE; DWORD cloaked=0; if(SUCCEEDED(DwmGetWindowAttribute(h,DWMWA_CLOAKED,&cloaked,sizeof(cloaked))) && cloaked) return TRUE; int n=GetWindowTextLengthW(h); if(n<=0 || n>32767)return TRUE; std::wstring title(n+1,L'\0'); int got=GetWindowTextW(h,title.data(),n+1); if(got<=0)return TRUE; title.resize(got); wchar_t cls[256]{}; if(!GetClassNameW(h,cls,256))return TRUE; DWORD pid=0; GetWindowThreadProcessId(h,&pid); if(!pid || pid==GetCurrentProcessId())return TRUE; auto exe=process_image(pid); if(exe.empty())return TRUE; Window w; w.handle=reinterpret_cast<std::uintptr_t>(h); w.pid=pid; w.identity={exe,utf8(cls),utf8(title),{}};
 WINDOWPLACEMENT placement{}; placement.length=sizeof(placement); RECT r{}; if(IsIconic(h) && GetWindowPlacement(h,&placement)) r=placement.rcNormalPosition; else if(!GetWindowRect(h,&r))return TRUE; w.bounds={static_cast<int>(r.left),static_cast<int>(r.top),static_cast<int>(r.right-r.left),static_cast<int>(r.bottom-r.top)}; MONITORINFOEXW mi{}; mi.cbSize=sizeof(mi); if(GetMonitorInfoW(MonitorFromWindow(h,MONITOR_DEFAULTTONEAREST),reinterpret_cast<MONITORINFO*>(&mi)))w.monitor=utf8(mi.szDevice);
 if(c.desktop) { GUID id{}; if(SUCCEEDED(c.desktop->GetWindowDesktopId(h,&id))) { wchar_t s[40]{}; StringFromGUID2(id,s,40); w.desktop=utf8(s); } }
 // Only query recognized browser processes. Command lines are ephemeral and never saved.
 auto hint=browser_hint(exe,{}); if(!hint.empty()){auto it=c.commands.find(pid); if(it==c.commands.end())it=c.commands.emplace(pid,process_command_line(pid)).first; w.commandLine=it->second;}
 c.windows.push_back(std::move(w)); return TRUE; }
std::vector<Window> discover_windows(HWND exclude) { Context c{exclude,nullptr,{},{}}; CoCreateInstance(CLSID_VirtualDesktopManager,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&c.desktop)); EnumWindows(visit,reinterpret_cast<LPARAM>(&c)); if(c.desktop)c.desktop->Release(); return c.windows; }
}
