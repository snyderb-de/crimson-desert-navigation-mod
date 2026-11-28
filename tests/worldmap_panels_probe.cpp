// Development-only, read-only check of the full-map location panel reader.
// Usage: worldmap_panels_probe <pid> <world root> <seconds>
#include "native_map_reader.hpp"
#include "worldmap_panels.hpp"
#include <iostream>
int wmain(int argc,wchar_t **argv){
    if(argc!=4)return 2;
    HANDLE process=OpenProcess(PROCESS_QUERY_INFORMATION|PROCESS_VM_READ,FALSE,std::stoul(argv[1]));
    if(!process)return 3;
    crimson_nav::ProcessMemory memory{process};
    const auto world=std::stoull(argv[2],nullptr,0);const auto seconds=std::stoul(argv[3]);
    const auto panels=crimson_nav::find_worldmap_panels(memory,world,crimson_nav::minimap_layout_2_04);
    std::cout<<"valid="<<panels.valid<<std::hex<<" body=0x"<<panels.body<<" content=0x"<<panels.content;
    for(auto p:panels.panels)std::cout<<" 0x"<<p;
    std::cout<<std::dec<<std::endl;
    int last=-2;const auto start=GetTickCount64();
    while(GetTickCount64()-start<seconds*1000ull){
        const auto open=crimson_nav::worldmap_panel_open(memory,panels,crimson_nav::minimap_layout_2_04);
        const int now=open?int(*open):-1;
        if(now!=last){std::cout<<(GetTickCount64()-start)/1000.<<"s open="<<now<<std::endl;last=now;}
        Sleep(30);
    }
    CloseHandle(process);return 0;
}
