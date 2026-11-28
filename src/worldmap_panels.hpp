#pragma once
#include "minimap_layout.hpp"
#include <array>
#include <cstdint>
#include <cstring>
#include <optional>
namespace crimson_nav {
// Full-map location information panels. Hovering or selecting a map location
// shows FactionNodeInfo or KnowledgeInfo (measured on executable 1.0.0.3840);
// the quest and NPC tips share the same parent. The route is hidden while any
// of them is shown so it does not cover the location details.
//
// Measured UI element layout since patch 2.04: name reference at +0x60, parent
// at +0x38, child array pointer at +0x40 with u32 count at +0x48 and u32
// capacity at +0x4c, and the visibility byte at layout.ui_flags (+0xb8), where
// bit 0x20 set means hidden for these panels.
inline constexpr const char *worldmap_panel_path[]={"WorldMapPageWrap","WorldmapBgWrap","WorldmapBg",
    "WorldmapMenuWrap","WorldmapMenu","UIScaleWorldmapMenuContentWrap"};
inline constexpr const char *worldmap_panel_names[]={"FactionNodeInfo","KnowledgeInfo","WorldMapQuestInfoTip","WorldMapNpcInfoTip"};
inline constexpr std::uint8_t worldmap_panel_hidden_bit=0x20;
struct WorldmapPanels {
    std::uintptr_t body{},content{};
    std::array<std::uintptr_t,4> panels{}; // Same order as worldmap_panel_names; zero when absent.
    bool valid=false;
};
template<class Memory> bool ui_element_named(Memory &m,std::uintptr_t element,const char *expected){
    std::uintptr_t ref{},text{};std::uint32_t length{};char name[64]{};
    const auto size=std::strlen(expected);
    return element>=0x10000&&element<0x7fffffff0000ull&&m.read(element+0x60,&ref,8)&&ref>=0x10000&&ref<0x7fffffff0000ull&&
        m.read(ref,&text,8)&&m.read(ref+8,&length,4)&&length==size&&length<sizeof(name)&&
        text>=0x10000&&text<0x7fffffff0000ull-length&&m.read(text,name,length)&&std::memcmp(name,expected,length)==0;
}
// Calls visit(child) for each child whose parent link points back to element.
template<class Memory,class Visit> bool ui_children(Memory &m,std::uintptr_t element,Visit visit){
    std::uintptr_t rows{};std::uint32_t count{},capacity{};
    if(!m.read(element+0x40,&rows,8)||!m.read(element+0x48,&count,4)||!m.read(element+0x4c,&capacity,4)||
       count>capacity||capacity>4096||(count&&(rows<0x10000||rows>=0x7fffffff0000ull-8ull*count)))return false;
    for(std::uint32_t i=0;i<count;++i){
        std::uintptr_t child{},parent{};
        if(!m.read(rows+8ull*i,&child,8))return false;
        if(child<0x10000||child>=0x7fffffff0000ull||!m.read(child+0x38,&parent,8)||parent!=element)continue;
        visit(child);
    }
    return true;
}
// Resolves the panels below a full-map root. Each path step must match exactly
// one named child; FactionNodeInfo and KnowledgeInfo are required.
template<class Memory> WorldmapPanels find_worldmap_panels(Memory &m,std::uintptr_t world_root,const MinimapLayout &layout){
    if(layout.ui_flags!=0xb8||!world_root)return {};
    WorldmapPanels found;
    if(!m.read(world_root+8,&found.body,8)||!ui_element_named(m,found.body,"WorldMapBody"))return {};
    std::uintptr_t at=found.body;
    for(const char *step:worldmap_panel_path){
        std::uintptr_t next{};unsigned matches=0;
        if(!ui_children(m,at,[&](std::uintptr_t c){if(ui_element_named(m,c,step)){next=c;++matches;}})||matches!=1)return {};
        at=next;
    }
    found.content=at;
    bool duplicate=false;
    if(!ui_children(m,at,[&](std::uintptr_t c){
        for(std::size_t i=0;i<found.panels.size();++i)if(ui_element_named(m,c,worldmap_panel_names[i])){
            if(found.panels[i])duplicate=true;
            found.panels[i]=c;
        }
    })||duplicate||!found.panels[0]||!found.panels[1])return {};
    found.valid=true;
    return found;
}
// True when a location panel is shown, false when all are hidden, and empty
// when the cached elements no longer validate.
template<class Memory> std::optional<bool> worldmap_panel_open(Memory &m,const WorldmapPanels &panels,const MinimapLayout &layout){
    if(!panels.valid)return std::nullopt;
    bool open=false;
    for(std::size_t i=0;i<panels.panels.size();++i){
        const auto panel=panels.panels[i];if(!panel)continue;
        std::uintptr_t parent{};std::uint8_t flags{},again{};
        if(!m.read(panel+0x38,&parent,8)||parent!=panels.content||!ui_element_named(m,panel,worldmap_panel_names[i])||
           !m.read(panel+layout.ui_flags,&flags,1)||!m.read(panel+layout.ui_flags,&again,1)||again!=flags)return std::nullopt;
        if(!(flags&worldmap_panel_hidden_bit))open=true;
    }
    return open;
}
}
