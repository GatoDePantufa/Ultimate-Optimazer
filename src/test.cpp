#include "core.hpp"
int fails=0;
#define CHECK(x) do{bool ok=(x); printf("%s %s\n",ok?"PASS":"FAIL",#x); fails+=!ok;}while(0)
int main(){
  core::GameMode g; g.key=L"Software\\UPOTest"; g.backup=core::dataDir()+L"\\test.bak"; DeleteFileW(g.backup.c_str()); g.write(-1);
  CHECK(g.read()==-1); CHECK(g.enable()); CHECK(g.read()==1); CHECK(g.restore()); CHECK(g.read()==-1); CHECK(!g.restore());
  g.write(0); CHECK(g.enable()); CHECK(g.enable()); CHECK(g.restore()); CHECK(g.read()==0);
  core::cpu(); Sleep(500); int c=core::cpu(); CHECK(c>=0&&c<=100); CHECK(!core::topProcesses(5).empty());
  RegDeleteKeyW(HKEY_CURRENT_USER,g.key.c_str()); return fails; }
