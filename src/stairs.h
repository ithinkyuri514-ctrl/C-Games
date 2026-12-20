#pragma once
#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf::stairs {
// The royal drain is an inclined dry shaft. Calculate every rung from
// the same centre line that the player grips, including the end sockets.
inline int drain(float x){return std::clamp(int(x/(160*Tile)),0,2);}
inline float drainX(float y,int i){return float((150+160*i)*Tile+8)-(y-28*Tile)*6.f/7.f;}
inline bool grate(const Game& g,int x,int y){
    if(g.roomId||y!=28||x<148||x>=472)return false;
    int i=(x-148)/160;
    return !g.save.bosses[i]&&x<wake::doorstep(i)+4;
}
inline bool onDrain(const Game& g){
    auto& p=g.player;
    return !g.roomId&&g.room().w==560&&p.y>28*Tile&&p.y<=42*Tile+3&&
        std::abs(p.x-drainX(p.y,drain(p.x)))<31;
}
inline bool climbDrain(Game& g,int dir){
    auto& p=g.player;
    float y=std::clamp(p.y-dir*116*g.dt,28.f*Tile,42.f*Tile);
    float x=p.x+std::clamp(drainX(y,drain(p.x))-p.x,-g.dt*174,g.dt*174);
    Rect box=p.rect();box.y+=y-p.y;box.x+=x-p.x;
    if(g.blocked(box))return false;
    if(int(y/16)!=int(p.y/16))g.sound(0,.13f);
    g.stairway.active=false;
    g.coyote=.11f;p.vx=p.vy=0;p.grounded=true;p.jumps=0;
    p.x=x;p.y=y;p.facing=dir;return true;
}
// Shared switchback for both the drawn steps and grounded W climbing. A
// 48-pixel half-flight ends on the same landing as an ordinary jump.
inline int foot(int width){return std::min(111,width-17);}
inline int turn(int width){return std::min(50,width/2);}
inline int position(int left,int width,bool right,float height){
    float q=std::abs(height-48.f)/48.f;
    int offset=int(std::lround(turn(width)+(foot(width)-turn(width))*q));
    return left+(right?width-offset:offset);
}
inline bool enabled(const Building& b){
    return !b.buried&&b.width>=6&&b.style!=Structure::Aqueduct;
}
inline bool climb(Game&g,const Input& in){
    auto& p=g.player;auto& step=g.stairway;
    if(!in.up)step.released=true;
    // Walking off, initiating a jump and every combat input cancel the
    // stair hold. Free flight, shafts and the ordinary drop keep priority.
    if(in.left||in.right||in.jump||in.jumpPressed||in.dashPressed||p.dashTime>0||
       in.attack||in.attackPressed||in.cast||in.castPressed||in.harvest||in.buildPressed||
       in.mouseHeld||in.interactPressed||p.inWater||p.dropTime>0){
        step.active=false;return false;
    }
    int direction=int(in.up)-int(in.down);
    if(direction&&onDrain(g))return climbDrain(g,direction);
    if(!step.active){
        if(direction<=0||!step.released||!p.grounded)return false;
        int distance=49;
        for(auto& b:g.room().buildings){
            if(!enabled(b)||p.x<b.x*Tile-3||p.x>(b.x+b.width)*Tile+3)continue;
            for(int k=0;k<b.levels;k++){
                int floor=(b.floor-k*6)*Tile;
                float height=floor-p.y;
                if(std::abs(height)<=2)height=0;
                else if(std::abs(height-48)<=2)height=48;
                else continue;
                int a=position(b.x*Tile,b.width*Tile,k%2!=0,height);
                int gap=int(std::abs(a-p.x));
                if(gap<distance){
                    step.left=b.x*Tile;step.width=b.width*Tile;step.bottom=floor;
                    step.height=height;step.right=k%2!=0;distance=gap;step.active=true;
                }
            }
        }
    }
    if(!step.active)return false;
    int a=position(step.left,step.width,step.right,step.height);
    if(std::abs(p.y-(step.bottom-step.height))>4||std::abs(a-p.x)>51){
        step.active=false;return false;
    }
    float h=step.height;
    float speed=g.dt*145;
    float x=float(a);
    if(std::abs(a-p.x)>speed)x=p.x+std::copysign(speed,a-p.x);
    else{
        h=std::clamp(step.height+direction*g.dt*105,0.f,96.f);
        x=float(position(step.left,step.width,step.right,h));
    }
    float y=step.bottom-h;
    Rect target=p.rect();target.x+=x-p.x;target.y+=y-p.y;
    if(g.blocked(target)){step.active=false;return false;}
    if(std::abs(p.x-x)>.1f)p.facing=x<p.x?-1:1;
    p.vx=(x-p.x)/std::max(.0001f,g.dt);p.vy=0;
    p.x=x;p.y=y;p.grounded=true;p.jumps=0;p.flight=0;g.coyote=.11f;
    if(int(h/12)!=int(step.height/12))g.sound(0,.13f);
    step.height=h;
    if(h==96||(!h&&direction<0)){
        step.active=false;step.released=false;p.vx=0;
    }
    return true;
}
}
