#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf::loft {
namespace {
// Read the roof from the nearest street. Each updraught has a real mouth
// and a plume whose lateral position depends on altitude, not frame rate.
// The fifth plume is a second way in from the far end of the same street.
constexpr Reach ways[]={
    {{{{10,16,-4,Common},{23,4,-16,Moon,3},{38,-6,-26,Sun},{51,-17,-32,Moon,2},{66,10,-19,Sun,-3}}},
     {65,-29,6}, {{{20,-1,4},{34,-13,4,Moon},{47,-22,4,Sun}}}},
    {{{{8,16,-2,Common,3},{22,7,-14,Sun,-3},{32,-6,-27,Moon,-5},{17,-18,-37,Sun,3},{42,6,-21,Moon,-2}}},
     {9,-34,5}, {{{16,-1,3},{37,-8,5,Sun},{27,-22,4,Moon}}}},
    {{{{9,10,-6,Common},{24,4,-19,Moon,4},{39,-8,-15,Sun,4},{53,-6,-36,Sun,-5},{61,15,-14,Moon}}},
     {36,-32,6}, {{{19,-3,4},{34,-12,4,Moon},{48,-9,4,Sun}}}},
    {{{{7,22,0,Common,3},{19,9,-19,Moon},{32,-9,-33,Sun,6},{48,-22,-39,Moon},{63,11,-26,Sun,-6}}},
     {61,-35,7}, {{{18,-1,3},{27,-12,5,Sun},{42,-27,4,Moon}}}},
    {{{{9,16,-5,Common},{22,6,-22,Sun,-4},{31,-13,-31,Sun,2},{45,-21,-38,Moon,-6},{55,8,-19,Moon,-2}}},
     {26,-34,6}, {{{16,-1,4},{32,-16,4,Moon},{48,-26,5,Sun}}}},
    {{{{8,10,-6,Common},{18,4,-19,Moon,4},{34,-10,-28,Sun,-2},{20,-17,-37,Moon,1},{34,9,-16,Sun}}},
     {9,-33,5}, {{{16,-1,3},{26,-14,4,Sun},{30,-24,4,Moon}}}},
    {{{{8,22,-6,Common,6},{25,3,-18,Sun,5},{43,-6,-29,Moon,3},{57,-18,-40,Sun},{70,17,-22,Moon,-5}}},
     {68,-37,7}, {{{20,-1,4},{36,-13,4,Sun},{50,-23,4,Moon}}}}
};
static_assert(std::size(ways)==count);
using city::tr;
bool here(const Game& g){return g.roomId==0&&enabled(g.room());}
int inStream(const Game& g,bool realOnly){
    if(!here(g)||g.player.y>379)return -1;
    int d=district(g.player.x);
    auto& zone=place(d);auto& p=g.player;
    int best=-1;float error=999;
    for(int i=0;i<5;i++){
        auto& a=zone.air[i];
        if(!a.in(g.spirit)&&realOnly)continue;
        if(p.y<a.high*Tile-6||p.y>a.low*Tile+16)continue;
        float dx=std::abs(a.x(d,int(p.y))-p.x);
        if(dx>a.radius())continue;
        if(dx<error){error=dx;best=i;}
    }
    return best;
}
void openPage(Game& g,int d){
    auto& s=g.investigation;s={};s.page=bell::Page::Letter;s.item=d;
    g.attackBuffer=g.jumpBuffer=0;
    auto& b=g.save.bell;
    if(!received(g,d)){
        b.mail|=1<<d;
        if(d<7){g.save.shards+=20;g.player.energy=g.player.maxEnergy;}
        g.sound(d==7?30:25,.6f);
        g.progressDirty=true;g.writeSave();
    }else g.sound(21,.49f);
}
}
const Reach& place(int d){return ways[std::clamp(d,0,count-1)];}
bool received(const Game& g,int d){return d>=0&&d<8&&(g.save.bell.mail&(1<<d));}
int total(const Game& g){int found=0;for(int i=0;i<count;i++)found+=received(g,i);return found;}
bool reply(const Game& g){return g.save.bell.home.launched&&(g.save.bell.mail&127)==127;}
int district(float px){return std::clamp(int(px/1280.f),0,count-1);}
bool enabled(const Room& m){return m.id==0&&m.w==560&&m.sky.size()==size_t(-top*m.w);}
bool airborne(const Game& g){
    if(!here(g))return false;
    if(g.player.y<0||g.kite.unfolded)return true;
    int d=district(g.player.x);
    auto& up=place(d).air[0];
    return std::abs(g.player.x-x(d,up.col))<62&&std::abs(g.player.y-up.low*16)<55;
}
int Thermal::x(int d,int py)const{
    float y=std::clamp((low-py/16.f)/float(low-high),0.f,1.f);
    return loft::x(d,col)+int(std::lround(twist*16*y));
}
void build(Room& m){
    using T=TileKind;
    m.sky.assign(-top*m.w,T::Air);
    for(int u=0;u<m.w;u++){
        T type=m.at(u,0);
        if(type==T::Stone||type>=T::WardenGate)
            for(int v=top;v<0;v++)m.sky[(v-top)*m.w+u]=type;
    }
    for(int i=0;i<count;i++){
        auto& zone=place(i);
        auto shelf=[&](const Shelf& deck){
            // In the upper air a seam ledge is a ship's rail. Walk through
            // from below and land on the rim. Shared roofs are always solid
            // from above, and both kinds admit a controlled S + jump drop.
            if(deck.row>=0)return;
            for(int j=-deck.radius;j<=deck.radius;j++){
                auto& pixel=m.sky[(deck.row-top)*m.w+i*80+deck.col+j];
                if(pixel==T::Air)pixel=deck.wind==Common?T::Platform:deck.wind==Moon?T::Spirit:T::Material;
            }
        };
        for(auto& roof:zone.roofs)shelf(roof);
        shelf(zone.nest);
        auto post=[&](int col,int row,bool summit){
            Object o;o.id=i;o.targetRoom=summit?1:0;
            o.x=float(x(i,col));o.y=float(row*Tile);o.kind=ObjectKind::WindPost;
            m.objects.push_back(o);
        };
        post(zone.air[0].col,zone.air[0].low,false);
        post(zone.nest.col,zone.nest.row,true);
    }
}
void use(Game& g,const Object& o){
    if(!here(g))return;
    if(o.targetRoom==1){openPage(g,o.id);return;}
    auto& a=g.kite;
    a.unfolded=true;a.automatic=.91f;
    auto& p=g.player;
    p.vy=-197;p.grounded=false;p.dashTime=0;g.stairway={};
    g.burst(p.x,p.y,g.spirit?0x95ffee:0xffbd72,14);
    g.sound(33,.57f);
}
void input(Game& g,const Input& in){
    auto& s=g.investigation;
    auto hit=[&](int l,int t,int w,int h){
        return in.mousePressed&&in.mouseX>=l&&in.mouseX<l+w&&in.mouseY>=t&&in.mouseY<t+h;
    };
    bool close=in.escPressed||hit(575,12,57,33);
    if(in.shiftPressed||hit(112,301,186,42)){
        s.shade=!s.shade;s.pulse=.55f;g.sound(s.shade?22:21,.34f);return;
    }
    bool act=in.enterPressed||in.interactPressed||in.rightPressed||hit(322,301,220,42);
    if(s.scene&&in.leftPressed){s.scene=0;s.pulse=.28f;return;}
    if(!close&&!act)return;
    if(act&&!close&&s.shade){s.shade=false;s.pulse=.35f;g.sound(21,.34f);return;}
    if(act&&!close&&!s.scene){s.scene=1;s.pulse=.38f;g.sound(18,.3f);return;}
    s={};g.attackBuffer=g.jumpBuffer=0;g.player.invuln=1.2f;
    if(reply(g)&&!received(g,7)){
        g.notify(tr(g,"七封信都在了。在「明早」靠岸的地方，还有一只没打开的信封。","All seven letters. An unopened envelope waits where Tomorrow is moored."),6);
    }
}
void postscript(Game& g){
    if(reply(g))openPage(g,7);
}
#include "roof_wind.inc"
#include "roof_mail.inc"
}
