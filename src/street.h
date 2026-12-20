#pragma once
#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf::street {
// Used for both the drawing and the actual attack. No secondary hit box
// behind a raised shield, and no glowing tips extending through a wall.
constexpr float prepare(int k){
    constexpr float wait[]={.48f,.68f,.61f,.76f,.86f,.80f,.62f,.83f,.9f};
    return k>=0&&k<=8?wait[k]:.56f;
}
constexpr bool blade(int k){return k==0||k==3||k==4;}
constexpr bool light(int k){return k==1||k==7;}
constexpr bool airborne(int k){return k==2||k==7;}
constexpr int reach(int k){return k==3?66:k==4?47:43;}
constexpr int height(int k){return k==3?24:k==4?30:23;}
constexpr int muzzle(int k){return k==1?24:k==7?15:18;}
inline int edge(const Game& g,const Enemy& e){
    int target=reach(e.kind);
    int dy=height(e.kind)/2;
    for(int i=5;i<=target;i+=3)
        if(g.blocked({e.x+i*e.facing-1,e.y-dy-1,2,2}))return i-3;
    return target;
}
inline float lift(int k){return k==6?229.f:151.f;}
inline float speed(int k){return k==6?154.f:238.f;}
inline float hop(int k){return lift(k)/350.f;}
inline float span(int k){return speed(k)*hop(k);}
inline float dive(){return 254.f;}
}
