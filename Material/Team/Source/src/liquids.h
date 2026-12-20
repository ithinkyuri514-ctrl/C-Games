#pragma once
#include "game.h"
#include <algorithm>

namespace sf {
// Rectangles are limits for a reservoir, not painted volumes. A tile is wet only
// if the entire waterline from permanent bank to bank is sealed and supported.
// A ledge which can be phased through, broken or opened is never a bank.
struct Basin {
    int left, right, surface, bed; // both banks excluded, bed excluded
};
inline int fillBasin(Room& room,Basin b,int waterline) {
    if(b.left<0||b.right>=room.w||b.left+1>=b.right||b.surface<1||b.bed>=room.h||b.surface>=b.bed)return 0;
    const int top=std::clamp(waterline,b.surface,b.bed);
    for(int y=b.surface;y<b.bed;y++)for(int x=b.left+1;x<b.right;x++){
        auto& t=room.tiles[y*room.w+x];
        if(t==TileKind::Water)t=TileKind::Air;
    }
    int filled=0;
    for(int y=b.bed-1;y>=top;--y){
        if(room.at(b.left,y)!=TileKind::Stone||room.at(b.right,y)!=TileKind::Stone)break;
        bool sealed=true;
        for(int x=b.left+1;x<b.right;x++){
            const auto t=room.at(x,y);
            if(t==TileKind::Stone)continue;
            auto support=room.at(x,y+1);
            if(t!=TileKind::Air||(support!=TileKind::Water&&support!=TileKind::Stone)){sealed=false;break;}
        }
        if(!sealed)break;
        for(int x=b.left+1;x<b.right;x++)if(room.at(x,y)==TileKind::Air){
            room.tiles[y*room.w+x]=TileKind::Water; ++filled;
        }
    }
    return filled;
}
inline constexpr Basin ArchivePool{160+38,160+53,28,32};
}
