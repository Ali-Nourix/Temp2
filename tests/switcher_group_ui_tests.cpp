#include "ui/SwitcherWindow.h"
#include "windows/WindowDiscovery.h"
#include <commctrl.h>
#include <objbase.h>
#include <windows.h>
#include <filesystem>
#include <iostream>
#include <string>
using namespace wwm;
namespace {
void pump(){MSG msg{};while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){if(!switcher_pretranslate(&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}}}
PROCESS_INFORMATION launch(const std::wstring& exe,const wchar_t* name){std::wstring cmd=L"\""+exe+L"\" "+name;STARTUPINFOW si{};si.cb=sizeof(si);PROCESS_INFORMATION pi{};CreateProcessW(exe.c_str(),cmd.data(),nullptr,nullptr,FALSE,0,nullptr,nullptr,&si,&pi);return pi;}
void close_process(PROCESS_INFORMATION& p){if(p.hProcess){if(WaitForSingleObject(p.hProcess,0)==WAIT_TIMEOUT)TerminateProcess(p.hProcess,0);WaitForSingleObject(p.hProcess,2000);CloseHandle(p.hProcess);}if(p.hThread)CloseHandle(p.hThread);p={};}
}
int wmain(int argc,wchar_t** argv){
 if(argc>1){auto title=std::wstring(L"WWM group fixture ")+argv[1];HWND h=CreateWindowExW(0,L"STATIC",title.c_str(),WS_OVERLAPPEDWINDOW|WS_VISIBLE,30,30,300,200,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);if(!h)return 1;MSG m{};while(GetMessageW(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}return 0;}
 INITCOMMONCONTROLSEX common{sizeof(common),ICC_STANDARD_CLASSES};InitCommonControlsEx(&common);HRESULT co=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);wchar_t path[MAX_PATH]{};GetModuleFileNameW(nullptr,path,MAX_PATH);auto p1=launch(path,L"one"),p2=launch(path,L"two");HWND owner=CreateWindowExW(0,L"STATIC",L"WWM group test host",WS_OVERLAPPEDWINDOW|WS_VISIBLE,10,10,200,150,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);int result=1;
 State state;std::string error;create_workspace(state,"Focus group",error);std::vector<Window> discovered;
 for(int attempt=0;attempt<100;++attempt){pump();discovered=discover_windows(owner);int found=0;for(const auto& w:discovered)if(w.identity.title.rfind("WWM group fixture ",0)==0)++found;if(found>=2)break;Sleep(50);}
 for(const auto& w:discovered)if(w.identity.title=="WWM group fixture one"||w.identity.title=="WWM group fixture two")add_window(state,0,w,error);
 if(state.workspaces[0].windows.size()==2){open_switcher(owner,&state,&state.workspaces[0],std::filesystem::temp_directory_path()/"wwm-test-unused.json",false);HWND pop=FindWindowW(L"WWMCustomSwitcher",nullptr);if(pop){HWND search=GetDlgItem(pop,1001),list=GetDlgItem(pop,1002);SetWindowTextW(search,L"WWM group fixture");auto before=SendMessageW(list,LB_GETCOUNT,0,0);wchar_t first[200]{};if(before>0)SendMessageW(list,LB_GETTEXT,0,reinterpret_cast<LPARAM>(first));close_process(p2);LRESULT after=0;wchar_t remaining[200]{};for(int attempt=0;attempt<60;++attempt){pump();after=SendMessageW(list,LB_GETCOUNT,0,0);remaining[0]=0;if(after>0)SendMessageW(list,LB_GETTEXT,0,reinterpret_cast<LPARAM>(remaining));if(after==1&&std::wstring(remaining)==L"WWM group fixture one")break;Sleep(50);}if(before==1&&std::wstring(first)==L"Focus group"&&after==1&&std::wstring(remaining)==L"WWM group fixture one"){result=0;std::cout<<"Group suppression and standalone fallback passed\n";}else std::cerr<<"Unexpected grouped or fallback item\n";DestroyWindow(pop);}}
 close_process(p1);close_process(p2);if(owner)DestroyWindow(owner);if(SUCCEEDED(co))CoUninitialize();return result;
}
