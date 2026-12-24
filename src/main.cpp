#include "core.hpp"
static HWND box;
static void refresh(){
  int c=core::cpu(); MEMORYSTATUSEX m{}; m.dwLength=sizeof m; GlobalMemoryStatusEx(&m);
  int g=core::GameMode().read(); wchar_t l[400];
  swprintf(l,400,L"CPU: %ls\r\nRAM: %lu%% used (%.1f of %.1f GB)\r\nWindows Game Mode: %ls\r\n\r\nApps using the most memory (read only)\r\n",
    c<0?L"measuring...":(std::to_wstring(c)+L"%").c_str(), m.dwMemoryLoad,(m.ullTotalPhys-m.ullAvailPhys)/1073741824.0,m.ullTotalPhys/1073741824.0,
    g==1?L"on":g==0?L"off":g==-1?L"not set (Windows default)":L"could not be read");
  std::wstring s=l; for(auto&p:core::topProcesses(10)) s+=std::to_wstring(p.first/1048576)+L" MB    "+p.second+L"\r\n";
  SetWindowTextW(box,s.c_str()); }
static LRESULT CALLBACK proc(HWND w,UINT msg,WPARAM wp,LPARAM lp){
  if(msg==WM_CREATE){ const wchar_t*t[]={L"Turn on Game Mode",L"Restore previous setting"};
    for(int i=0;i<2;i++) CreateWindowW(L"BUTTON",t[i],WS_CHILD|WS_VISIBLE|WS_TABSTOP,12+i*212,12,200,32,w,(HMENU)(INT_PTR)(i+1),0,0);
    box=CreateWindowW(L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_VSCROLL|ES_MULTILINE|ES_READONLY,12,56,560,360,w,0,0,0);
    refresh(); SetTimer(w,1,2000,0); return 0; }
  if(msg==WM_TIMER){ refresh(); return 0; }
  if(msg==WM_SIZE){ MoveWindow(box,12,56,LOWORD(lp)-24,HIWORD(lp)-68,TRUE); return 0; }
  if(msg==WM_COMMAND && (LOWORD(wp)==1||LOWORD(wp)==2)){ core::GameMode g; bool on=LOWORD(wp)==1;
    if(MessageBoxW(w,on?L"Turn on Windows Game Mode for your user? The current value is saved first.":L"Restore the saved Game Mode value?",L"Confirm",MB_YESNO|MB_ICONQUESTION)==IDYES){
      if(!(on?g.enable():g.restore())) MessageBoxW(w,on?L"The setting could not be changed.":L"Nothing restored: no backup found, or the write failed.",L"Game Mode",MB_ICONWARNING);
      refresh(); } return 0; }
  if(msg==WM_DESTROY){ PostQuitMessage(0); return 0; }
  return DefWindowProcW(w,msg,wp,lp); }
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int show){
  WNDCLASSW c{}; c.lpfnWndProc=proc; c.hInstance=h; c.lpszClassName=L"UPO"; c.hCursor=LoadCursor(0,IDC_ARROW); c.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1); RegisterClassW(&c);
  HWND w=CreateWindowW(L"UPO",L"Ultimate PC Optimizer",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,600,470,0,0,h,0); ShowWindow(w,show);
  MSG m; while(GetMessageW(&m,0,0,0)>0){ if(!IsDialogMessageW(w,&m)){ TranslateMessage(&m); DispatchMessageW(&m);} } return 0; }
