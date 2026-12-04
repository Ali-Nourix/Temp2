#include "windows/WindowDiscovery.h"
#include <algorithm>
namespace wwm {
bool apply_layout(const Window& w,const Entry& e) { HWND h=reinterpret_cast<HWND>(w.handle); if(!IsWindow(h))return false; DWORD pid=0; GetWindowThreadProcessId(h,&pid); if(pid!=w.pid || process_image(pid)!=w.identity.executable)return false;
 wchar_t cls[256]{}; if(!GetClassNameW(h,cls,256) || utf8(cls)!=w.identity.windowClass) return false;
 int len=GetWindowTextLengthW(h); if(len<=0 || len>32767)return false; std::wstring title(static_cast<std::size_t>(len)+1,L'\0'); int n=GetWindowTextW(h,title.data(),len+1); if(n<=0)return false; title.resize(n); if(utf8(title)!=w.identity.title)return false;
 if(e.bounds.width<=0 || e.bounds.height<=0 || e.bounds.width>100000 || e.bounds.height>100000 || e.bounds.x < -100000 || e.bounds.x > 100000 || e.bounds.y < -100000 || e.bounds.y > 100000)return false;
 RECT target{e.bounds.x,e.bounds.y,e.bounds.x+e.bounds.width,e.bounds.y+e.bounds.height}; HMONITOR mon=MonitorFromRect(&target,MONITOR_DEFAULTTONEAREST); MONITORINFO mi{sizeof(mi)}; if(!GetMonitorInfoW(mon,&mi))return false; auto area=mi.rcWork; int width=std::min(e.bounds.width,static_cast<int>(area.right-area.left)); int height=std::min(e.bounds.height,static_cast<int>(area.bottom-area.top)); int x=std::clamp(e.bounds.x,static_cast<int>(area.left),static_cast<int>(area.right)-width); int y=std::clamp(e.bounds.y,static_cast<int>(area.top),static_cast<int>(area.bottom)-height); ShowWindowAsync(h,SW_RESTORE); if(!SetWindowPos(h,nullptr,x,y,width,height,SWP_NOZORDER|SWP_NOACTIVATE|SWP_ASYNCWINDOWPOS))return false; SetForegroundWindow(h); return true; }
}
