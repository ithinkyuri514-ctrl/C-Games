#pragma once
#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf {
// Exposed banks are carved in *solid* cells. This formula is shared by
// artwork, world queries, projectiles, phase checks and the physics solver.
// A pool always retains a whole cell of bank on either side.
struct Grade {
    int left=0,right=0;
    float at(float u) const {return left+(right-left)*std::clamp(u/float(Tile),0.f,1.f);}
    bool angled()const{return left!=right;}
};

inline Grade stoneGrade(const Room& r,int x,int y){
    // A root which disappears after Q is not a retaining wall. Grade its
    // permanent bed just like the adjacent bank in both realms.
    auto hollow=[](TileKind t){return t==TileKind::Air||t==TileKind::Material||t==TileKind::Spirit;};
    if(r.at(x,y)!=TileKind::Stone||!hollow(r.at(x,y-1))||r.at(x,y+1)!=TileKind::Stone)return {};
    auto lower=[&](int a){
        return hollow(r.at(a,y))&&r.at(a,y+1)==TileKind::Stone&&hollow(r.at(a,y-1));
    };
    bool l=lower(x-1),p=lower(x+1);
    if(l==p||r.at(x+(l?1:-1),y)!=TileKind::Stone)return {};
    return {l?Tile:0,p?Tile:0};
}

inline float groundY(const Room& r,int tx,int ty,float x){
    return ty*Tile+stoneGrade(r,tx,ty).at(x-tx*Tile);
}

inline float footHeight(const Room& r,Rect b,int tx,int ty){
    Grade s=stoneGrade(r,tx,ty);
    // Test the uphill boot. Both edges meet their neighbour at exactly 0 or 16.
    return ty*Tile+s.at(b.x+(s.left?b.w:0.f)-tx*Tile);
}
inline bool hitsMatter(const Room& r,Rect body,int tx,int ty){
    return body.y+body.h>footHeight(r,body,tx,ty)+.005f&&body.y<(ty+1)*Tile-.005f;
}
}
