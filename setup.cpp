#include <windows.h>
#include <shlobj.h>
#include <filesystem>
#include <fstream>
#include <string>
namespace fs=std::filesystem;
const char* files[]={
#include "files.inc"
};
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,LPWSTR args,int){
 bool test=std::wstring(args)==L"--verify";
 try{
 wchar_t local[MAX_PATH],desk[MAX_PATH];
 if(FAILED(SHGetFolderPathW(nullptr,CSIDL_LOCAL_APPDATA,nullptr,0,local)))return 1;
 fs::path dir=test?fs::current_path()/"install-test":fs::path(local)/"Programs"/"FlyBird";
 if(!test&&MessageBoxW(nullptr,(L"安装 FlyBird 并创建桌面快捷方式？\n"+dir.wstring()).c_str(),L"FlyBird 1.0",MB_OKCANCEL|MB_ICONQUESTION)!=IDOK)return 0;
 if(fs::exists(dir))throw std::runtime_error("exists");
 int id=101;
 for(auto name:files){
 auto path=dir/name;
 fs::create_directories(path.parent_path());
 auto res=FindResourceW(instance,MAKEINTRESOURCEW(id++),MAKEINTRESOURCEW(10));
 if(!res)throw std::runtime_error("missing");
 auto ptr=LockResource(LoadResource(instance,res));
 std::ofstream file(path,std::ios::binary);file.write((const char*)ptr,SizeofResource(instance,res));file.close();
 if(!file)throw std::runtime_error("write");
 }
 if(test)return 0;
 bool link=false;
 CoInitialize(nullptr);IShellLinkW* s=nullptr;
 if(SUCCEEDED(SHGetFolderPathW(nullptr,CSIDL_DESKTOPDIRECTORY,nullptr,0,desk))&&SUCCEEDED(CoCreateInstance(CLSID_ShellLink,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&s)))){
 s->SetPath((dir/"FlyBird.exe").c_str());s->SetWorkingDirectory(dir.c_str());
 IPersistFile* p=nullptr;auto l=fs::path(desk)/"FlyBird Qt.lnk";
 if(!fs::exists(l)&&SUCCEEDED(s->QueryInterface(IID_PPV_ARGS(&p)))){link=SUCCEEDED(p->Save(l.c_str(),TRUE));p->Release();}
 s->Release();}
 CoUninitialize();
 MessageBoxW(nullptr,((link?L"安装成功，双击桌面 FlyBird Qt。\n":L"安装成功，未创建快捷方式，请打开：\n")+(dir/"FlyBird.exe").wstring()).c_str(),L"FlyBird",MB_OK);return 0;
 }catch(...){if(!test)MessageBoxW(nullptr,L"安装目录已存在或无法写入，请检查目录和磁盘空间。",L"FlyBird",MB_ICONERROR);return 1;}
}
