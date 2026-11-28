// Development-only, read-only destination lifecycle recorder. Samples the same
// reader used by the add-on every 50 ms and writes one JSON line whenever an
// observed field changes, plus a heartbeat every 5 s. No hooks or writes to
// the game. Usage: lifecycle_recorder <pid> <minimap root> <world root> <seconds> <workspace output>
#include "native_map_reader.hpp"
#include "reader_core.hpp"
#include "worldmap_roads.hpp"
#include <Psapi.h>
#include <iostream>
#include <iomanip>
#include <sstream>
int wmain(int argc,wchar_t **argv){
    if(argc!=6)return 2;
    const auto output=std::filesystem::weakly_canonical(argv[5]);
    const auto relative=output.lexically_relative(std::filesystem::current_path());
    if(relative.empty()||relative.is_absolute()||*relative.begin()==L"..")return 6;
    HANDLE process=OpenProcess(PROCESS_QUERY_INFORMATION|PROCESS_VM_READ,FALSE,std::stoul(argv[1]));
    if(!process)return 3;
    struct Close {HANDLE h;~Close(){CloseHandle(h);}} close{process};
    std::array<HMODULE,2048> modules{};DWORD needed{};std::uintptr_t base{};std::filesystem::path exe;
    if(EnumProcessModulesEx(process,modules.data(),sizeof(modules),&needed,LIST_MODULES_64BIT)&&needed<=sizeof(modules))
        for(unsigned i=0;i<needed/sizeof(HMODULE);++i){wchar_t path[32768]{};
            if(GetModuleFileNameExW(process,modules[i],path,32768)&&std::filesystem::path(path).filename()==L"CrimsonDesert.exe"){
                base=reinterpret_cast<std::uintptr_t>(modules[i]);exe=path;break;}}
    std::atomic<bool> stop{false};const auto build=base?crimson_nav::identify_game_build(exe,stop):std::nullopt;
    if(!build)return 4;
    try{
        const auto mini=std::stoull(argv[2],nullptr,0),world=std::stoull(argv[3],nullptr,0);
        const auto seconds=std::stoul(argv[4]);
        crimson_nav::ProcessMemory memory{process};
        const auto roads=crimson_nav::load_worldmap_roads(exe.parent_path().parent_path());
        crimson_nav::ReaderCore core(*build);core.accept_scan({mini,0,1,true,world,1});
        std::ofstream out(output);if(!out)return 7;
        const auto start=GetTickCount64();std::string last;std::uint64_t last_beat=0;
        while(GetTickCount64()-start<seconds*1000ull){
            const auto now=GetTickCount64();
            auto view=core.sample(memory,base,roads,now);
            std::ostringstream key;key<<std::fixed<<std::setprecision(1)
                <<"\"valid\":"<<view.valid<<",\"target_status\":"<<int(view.target.status)
                <<",\"target\":["<<view.target.xyz[0]<<","<<view.target.xyz[1]<<","<<view.target.xyz[2]<<"]"
                <<",\"ui_valid\":"<<view.state.destination_ui_valid<<",\"ui_active\":"<<view.state.destination_candidate
                <<",\"distance\":"<<view.state.distance<<",\"distance_valid\":"<<view.state.distance_valid
                <<",\"mini_hidden\":"<<view.state.map_hidden_candidate<<",\"mini_proj\":"<<view.mini_projection.valid
                <<",\"full_proj\":"<<view.world_projection.valid
                <<",\"nav_active\":"<<view.navigation.active<<",\"retained\":"<<view.navigation.retained
                <<",\"clear_pending\":"<<view.navigation.clear_pending<<",\"route\":"<<bool(view.route&&view.route->valid)
                <<",\"status\":\""<<view.status<<"\"";
            const auto k=key.str();
            if(k!=last||now-last_beat>=5000){
                out<<std::fixed<<std::setprecision(1)<<"{\"t\":"<<(now-start)/1000.<<",\"player\":["<<view.state.xyz[0]<<","
                    <<view.state.xyz[1]<<","<<view.state.xyz[2]<<"],"<<k<<"}\n";
                out.flush();last=k;last_beat=now;
            }
            Sleep(50);
        }
        return 0;
    }catch(const std::exception &e){std::cerr<<e.what()<<'\n';return 8;}
}
