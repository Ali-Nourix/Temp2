#include "windows/WindowDiscovery.h"
#include <wbemidl.h>
#include <oleauto.h>
#include <shellapi.h>
#include <algorithm>
#include <cwctype>
namespace wwm {
std::string utf8(const std::wstring& s) { if(s.empty()) return {}; int n=WideCharToMultiByte(CP_UTF8,0,s.data(),static_cast<int>(s.size()),nullptr,0,nullptr,nullptr); if(n<=0)return {}; std::string r(n,'\0'); WideCharToMultiByte(CP_UTF8,0,s.data(),static_cast<int>(s.size()),r.data(),n,nullptr,nullptr); return r; }
std::wstring wide(const std::string& s) { if(s.empty())return {}; int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s.data(),static_cast<int>(s.size()),nullptr,0); if(n<=0)return {}; std::wstring r(n,L'\0'); MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s.data(),static_cast<int>(s.size()),r.data(),n); return r; }
std::string process_image(DWORD pid) { HANDLE p=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid); if(!p)return {}; wchar_t buffer[32768]; DWORD n=static_cast<DWORD>(std::size(buffer)); bool ok=QueryFullProcessImageNameW(p,0,buffer,&n)!=0; CloseHandle(p); return ok?utf8(std::wstring(buffer,n)):std::string{}; }
std::string process_command_line(DWORD pid) { IWbemLocator* loc=nullptr; IWbemServices* svc=nullptr; IWbemClassObject* obj=nullptr; std::string result;
 if(FAILED(CoCreateInstance(CLSID_WbemLocator,nullptr,CLSCTX_INPROC_SERVER,IID_IWbemLocator,reinterpret_cast<void**>(&loc))))return {};
 BSTR ns=SysAllocString(L"ROOT\\CIMV2"); HRESULT hr=loc->ConnectServer(ns,nullptr,nullptr,nullptr,0,nullptr,nullptr,&svc); SysFreeString(ns);
 if(SUCCEEDED(hr)) hr=CoSetProxyBlanket(svc,RPC_C_AUTHN_WINNT,RPC_C_AUTHZ_NONE,nullptr,RPC_C_AUTHN_LEVEL_CALL,RPC_C_IMP_LEVEL_IMPERSONATE,nullptr,EOAC_NONE);
 if(SUCCEEDED(hr)) { auto path=L"Win32_Process.Handle=\""+std::to_wstring(pid)+L"\""; BSTR b=SysAllocString(path.c_str()); hr=svc->GetObject(b,0,nullptr,&obj,nullptr); SysFreeString(b); }
 if(SUCCEEDED(hr)&&obj) { VARIANT v; VariantInit(&v); if(SUCCEEDED(obj->Get(L"CommandLine",0,&v,nullptr,nullptr)) && v.vt==VT_BSTR && v.bstrVal) result=utf8(std::wstring(v.bstrVal,SysStringLen(v.bstrVal))); VariantClear(&v); }
 if(obj)obj->Release(); if(svc)svc->Release(); loc->Release(); return result; }
std::string browser_hint(const std::string& executable,const std::string& cmd) { std::wstring path=wide(executable); std::transform(path.begin(),path.end(),path.begin(),[](wchar_t c){return static_cast<wchar_t>(towlower(c));}); if(path.find(L"chrome.exe")==std::wstring::npos && path.find(L"comet.exe")==std::wstring::npos && path.find(L"firefox.exe")==std::wstring::npos && path.find(L"msedge.exe")==std::wstring::npos) return {}; if(cmd.empty())return "Browser; profile unknown"; int argc=0; auto command=wide(cmd); LPWSTR* argv=CommandLineToArgvW(command.c_str(),&argc); std::wstring profile; if(argv){for(int i=1;i<argc;i++){std::wstring arg=argv[i]; const std::wstring p=L"--profile-directory="; if(arg.rfind(p,0)==0) profile=arg.substr(p.size()); if((arg==L"-P"||arg==L"--profile") && i+1<argc) profile=argv[++i];} LocalFree(argv);} return profile.empty()?"Browser; profile unknown":"Process profile hint (not per-window verified): "+utf8(profile); }
}
