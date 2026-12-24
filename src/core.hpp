#pragma once
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cstdio>
namespace core {
using std::wstring;
inline wstring dataDir(){ wchar_t b[MAX_PATH]; DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",b,MAX_PATH);
  wstring d=(n&&n<MAX_PATH?wstring(b):L".")+L"\\UltimatePCOptimizer"; CreateDirectoryW(d.c_str(),0); return d; }
inline void log(const wstring&m){ FILE*f=_wfopen((dataDir()+L"\\app.log").c_str(),L"a"); if(!f)return;
  SYSTEMTIME t; GetLocalTime(&t); fwprintf(f,L"%04d-%02d-%02d %02d:%02d:%02d %ls\n",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,m.c_str()); fclose(f); }
inline ULONGLONG u64(FILETIME f){ return ((ULONGLONG)f.dwHighDateTime<<32)|f.dwLowDateTime; }
// CPU % since the previous call; -1 on the first call or on failure
inline int cpu(){ static ULONGLONG li=0,lt=0; FILETIME i,k,u; if(!GetSystemTimes(&i,&k,&u))return -1;
  ULONGLONG id=u64(i),tot=u64(k)+u64(u); int r=(lt&&tot>lt)?(int)(100-(id-li)*100/(tot-lt)):-1; li=id; lt=tot; return r; }
inline std::vector<std::pair<SIZE_T,wstring>> topProcesses(size_t n){
  std::map<wstring,SIZE_T> m; HANDLE s=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
  PROCESSENTRY32W e{}; e.dwSize=sizeof e;
  if(s!=INVALID_HANDLE_VALUE){ for(BOOL ok=Process32FirstW(s,&e);ok;ok=Process32NextW(s,&e)){
      HANDLE p=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,e.th32ProcessID); if(!p)continue;
      PROCESS_MEMORY_COUNTERS c{}; if(GetProcessMemoryInfo(p,&c,sizeof c)) m[e.szExeFile]+=c.WorkingSetSize; CloseHandle(p);} CloseHandle(s);}
  std::vector<std::pair<SIZE_T,wstring>> v; for(auto&x:m)v.push_back({x.second,x.first});
  std::sort(v.rbegin(),v.rend()); if(v.size()>n)v.resize(n); return v; }
// Windows Game Mode, with a backup of the value that existed before the first change
struct GameMode{
  wstring key=L"Software\\Microsoft\\GameBar", backup=dataDir()+L"\\gamemode.bak";
  const wchar_t*name=L"AutoGameModeEnabled";
  int read(){ DWORD v,s=sizeof v; LONG r=RegGetValueW(HKEY_CURRENT_USER,key.c_str(),name,RRF_RT_REG_DWORD,0,&v,&s);
    return r==ERROR_SUCCESS?(int)v:r==ERROR_FILE_NOT_FOUND?-1:-2; } // -1 not set, -2 unreadable
  bool write(int v){ HKEY h; if(RegCreateKeyExW(HKEY_CURRENT_USER,key.c_str(),0,0,0,KEY_SET_VALUE,0,&h,0))return false;
    DWORD d=v; LONG r=v<0?RegDeleteValueW(h,name):RegSetValueExW(h,name,0,REG_DWORD,(BYTE*)&d,sizeof d); RegCloseKey(h);
    return r==ERROR_SUCCESS||(v<0&&r==ERROR_FILE_NOT_FOUND); }
  bool enable(){ int old=read(); if(old==-2)return false;
    if(GetFileAttributesW(backup.c_str())==INVALID_FILE_ATTRIBUTES){ FILE*f=_wfopen(backup.c_str(),L"w"); if(!f)return false;
      bool ok=fprintf(f,"%d",old)>0; if(fclose(f)||!ok)return false; }
    bool ok=write(1); log(ok?L"Game Mode enabled":L"Game Mode change failed"); return ok; }
  bool restore(){ FILE*f=_wfopen(backup.c_str(),L"r"); if(!f)return false; int old; bool ok=fscanf(f,"%d",&old)==1; fclose(f);
    ok=ok&&write(old); if(ok)DeleteFileW(backup.c_str()); log(ok?L"Game Mode restored":L"Restore failed"); return ok; }
};
}
