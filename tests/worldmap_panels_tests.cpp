#include "worldmap_panels.hpp"
#include <iostream>
#include <map>
#include <string>
#include <vector>
namespace {
struct Memory {
    std::map<std::uintptr_t,unsigned char> bytes;
    template<class T> void put(std::uintptr_t a,const T &v){for(std::size_t i=0;i<sizeof(v);++i)bytes[a+i]=reinterpret_cast<const unsigned char*>(&v)[i];}
    bool read(std::uintptr_t a,void *out,std::size_t n){
        for(std::size_t i=0;i<n;++i){auto it=bytes.find(a+i);if(it==bytes.end())return false;static_cast<unsigned char*>(out)[i]=it->second;}
        return true;
    }
};
struct Tree {
    Memory m;std::uintptr_t next=0x10000000;
    std::uintptr_t element(const std::string &name,std::uintptr_t parent,std::uint8_t flags=0xe0){
        const auto e=next;next+=0x1000;
        const auto ref=e+0x400,text=e+0x500;
        for(std::size_t i=0;i<0x100;++i)m.bytes[e+i]=0;
        m.put(e+0x60,ref);m.put(ref,text);m.put(ref+8,std::uint32_t(name.size()));
        for(std::size_t i=0;i<name.size();++i)m.bytes[text+i]=static_cast<unsigned char>(name[i]);
        m.put(e+0x38,parent);m.put(e+0xb8,flags);
        if(parent)add_child(parent,e);
        return e;
    }
    std::map<std::uintptr_t,std::vector<std::uintptr_t>> kids;
    void add_child(std::uintptr_t parent,std::uintptr_t child){
        auto &list=kids[parent];list.push_back(child);
        const auto rows=parent+0x800;
        for(std::size_t i=0;i<list.size();++i)m.put(rows+8*i,list[i]);
        m.put(parent+0x40,rows);m.put(parent+0x48,std::uint32_t(list.size()));m.put(parent+0x4c,std::uint32_t(list.size()+2));
    }
    std::uintptr_t root{},content{};std::vector<std::uintptr_t> panels;
};
Tree fixture(bool with_knowledge=true){
    Tree t;t.root=t.next;t.next+=0x1000;
    const auto body=t.element("WorldMapBody",0);t.m.put(t.root+8,body);
    auto at=body;
    for(const char *step:crimson_nav::worldmap_panel_path){t.element("Decoy",at);at=t.element(step,at);}
    t.content=at;
    t.element("WorldMapKeyList",at,0xd0);
    for(const char *name:crimson_nav::worldmap_panel_names){
        if(!with_knowledge&&std::string(name)=="KnowledgeInfo")continue;
        t.panels.push_back(t.element(name,at));
    }
    return t;
}
}
int main(){
    int checks=0,failures=0;
    const auto check=[&](bool ok,const char *name){++checks;if(!ok){++failures;std::cerr<<"FAIL: "<<name<<'\n';}};
    using crimson_nav::find_worldmap_panels;using crimson_nav::worldmap_panel_open;
    const auto &layout=crimson_nav::minimap_layout_2_04;
    auto t=fixture();auto p=find_worldmap_panels(t.m,t.root,layout);
    check(p.valid&&p.content==t.content&&p.panels[0]==t.panels[0]&&p.panels[3]==t.panels[3],"panels resolved by named path");
    check(worldmap_panel_open(t.m,p,layout)==std::optional<bool>(false),"all hidden panels keep the route");
    t.m.put(t.panels[1]+0xb8,std::uint8_t(0xc0));
    check(worldmap_panel_open(t.m,p,layout)==std::optional<bool>(true),"shown KnowledgeInfo hides the route");
    t.m.put(t.panels[1]+0xb8,std::uint8_t(0xe0));t.m.put(t.panels[3]+0xb8,std::uint8_t(0xc0));
    check(worldmap_panel_open(t.m,p,layout)==std::optional<bool>(true),"shown NPC tip hides the route");
    t=fixture();p=find_worldmap_panels(t.m,t.root,layout);t.m.put(t.panels[0]+0x38,std::uintptr_t(0x1234000));
    check(!worldmap_panel_open(t.m,p,layout),"reparented panel is unreadable, not open");
    t=fixture();p=find_worldmap_panels(t.m,t.root,layout);t.m.put(t.panels[0]+0x60+0,std::uintptr_t(t.panels[1]+0x400));
    check(!worldmap_panel_open(t.m,p,layout),"renamed panel is unreadable");
    check(!worldmap_panel_open(t.m,crimson_nav::WorldmapPanels{},layout),"unresolved panels are unreadable");
    t=fixture(false);check(!find_worldmap_panels(t.m,t.root,layout).valid,"missing required panel rejected");
    {
        // A second child with the same path name makes the step ambiguous.
        auto u=fixture();
        std::uintptr_t page{};for(auto &[parent,list]:u.kids)for(auto c:list)if(crimson_nav::ui_element_named(u.m,c,"WorldMapPageWrap"))page=parent;
        u.element("WorldMapPageWrap",page);
        check(!find_worldmap_panels(u.m,u.root,layout).valid,"ambiguous path step rejected");
        auto v=fixture();v.element("FactionNodeInfo",v.content);
        check(!find_worldmap_panels(v.m,v.root,layout).valid,"duplicate panel rejected");
    }
    t=fixture();check(!find_worldmap_panels(t.m,t.root,crimson_nav::minimap_layout_legacy).valid,"legacy UI element layout not attempted");
    t=fixture();t.m.put(t.content+0x48,std::uint32_t(100));
    check(!find_worldmap_panels(t.m,t.root,layout).valid,"child count above capacity rejected");
    std::cout<<checks<<" world map panel checks, "<<failures<<" failures\n";
    return failures?1:0;
}
