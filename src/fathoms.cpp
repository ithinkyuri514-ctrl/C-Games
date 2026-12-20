#include "game.h"
#include <cmath>
#include <algorithm>

namespace sf::fathoms {
namespace {
#include "fathom_routes.inc"
#include "fathom_people.inc"
static_assert(std::size(paths)==tide::bays&&std::size(reports)==tide::bays&&std::size(cuts)==tide::bays);
int index(int d){return std::clamp(d,0,tide::bays-1);}
using city::tr;
void arrive(Game& g,int d){
    auto& a=g.dive;
    a.done=true;
    if(!landed(g,d)){
        g.save.song.glass|=1u<<d;
        g.save.song.seen|=1u<<d;
        g.save.shards+=21;g.progressDirty=true;
        g.sound(30,.65f);
        g.announceQuest(tide::title(g,d)+tr(g,"  /  引路灯复明    +21","  /  Pilot light restored    +21"));
        g.notify(survivor(g,d),9);
        g.writeSave();
    }
}
}
const Route& route(int d){return paths[index(d)];}
const Rib& rib(int d,int j){return cuts[index(d)][std::clamp(j,0,3)];}
int from(int d){return d==5?8:23;}
bool crest(int col,int row,bool shade){
    if(col<0||col>=tide::bays*80||row<82||row>92)return false;
    int x=col%80;
    for(auto bar:cuts[col/80])if(bar.x&&bar.ghost==shade&&row<=bar.y){
        if(x>=bar.x&&x<bar.x+bar.w)return true;
        if(row<87&&(x==bar.x-1||x==bar.x+bar.w))return true;
    }
    return false;
}
float Line::x(int d,float time)const{return float((d*80+col)*Tile+8)+drift*std::sin(time*1.2f+row);}
float Line::y(float time)const{return float(row*Tile+8)+roll*std::sin(time*1.31f+col);}
bool landed(const Game& g,int d){return d>=0&&d<tide::bays&&(g.save.song.glass&(1u<<d))!=0;}
std::string survivor(const Game& g,int d){return reports[index(d)].get(g.language);}
int ready(const Game& g){
    int d=tide::local(g);
    if(d<0||std::abs(g.player.x-((d*80+from(d))*Tile+8))>37)return -1;
    if(g.player.y<95*Tile)return -1;
    for(auto& o:g.room().objects)if(o.kind==ObjectKind::BellShell&&o.id==8*d&&
        std::abs(o.y-g.player.y)<44)return d;
    return -1;
}
void curve(Room& m,int d){
    using T=TileKind;
    constexpr T stone=T::Stone,air=T::Air;
    int origin=d*80;
    // Widen the top of each excavated room, without perforating the hard
    // layer at rows 80..81 or lowering the footpath through the lamp row.
    int lo=d==5?5:19,hi=d==5?36:70;
    auto at=[&](int x,int y)->T&{return m.tiles[origin+x+y*m.w];};
    for(int x=lo;x<=hi;x++){
        int crest=0;
        switch(d){
        case 0:crest=int(1.6f+1.5f*std::cos(.67f*x));break;
        case 1:crest=(x+3)%9/3;break;
        case 2:crest=int(3*std::abs(std::sin((x-42)*.178f)));break;
        case 3:crest=std::abs((x+1)%12-6)/2;break;
        case 4:crest=x%11<3?2:std::abs(x%11-7)/4;break;
        case 5:crest=std::abs(x-20)/5;break;
        case 6:crest=int(1.34f+1.23f*std::sin(x*.28f)+.51f*std::sin(x*.97f));break;
        }
        if(std::min(x-lo,hi-x)<3)crest+=3-std::min(x-lo,hi-x);
        for(int j=0;j<paths[d].count;j++)
            if(std::abs(x-paths[d].lanterns[j].col)<=2)crest=std::min(crest,1);
        int top=82+std::max(0,crest);
        for(int y=top;y<=93;y++)if(at(x,y)==stone)at(x,y)=air;
        for(int y=82;y<top&&x>21;y++)if(at(x,y)==air)at(x,y)=stone;
    }
    // Narrow arches rooted in the vault. Alternating teeth require a
    // change of plane, or a longer route under the edge of the sluice.
    for(auto bar:cuts[d])if(bar.x){
        T type=bar.ghost?T::Spirit:T::Material;
        for(int x=bar.x;x<bar.x+bar.w;x++){
            for(int y=82;y<=bar.y;y++)
                if(at(x,y)==air)at(x,y)=type;
        }
        for(int q:{-1,1}){
            int x=bar.x+(q<0?-1:bar.w);
            for(int y=82;y<87;y++)if(at(x,y)==air)at(x,y)=type;
        }
    }
    for(auto& p:m.supports){
        int x=p.x-origin;
        if(x<lo||x>hi||p.foot<82)continue;
        // Older braces can now reach further down to the new expanded bed.
        while(p.foot<m.h-1&&at(x,p.foot)!=stone)++p.foot;
    }
}
bool board(Game& g,const Input& i){
    auto& a=g.dive;
    if(a.riding()&&tide::local(g)!=a.coast)a={};
    if(i.linePressed){
        if(a.riding()){
            a={};g.player.vy=std::clamp(g.player.vy,-22.f,38.f);g.sound(31,.36f);
            return true;
        }
        int d=ready(g);
        if(d<0)return false;
        a={};a.coast=d;a.swell=.6f;
        g.player.vx=g.player.vy=0;g.player.dashTime=0;g.player.dropTime=0;
        g.player.grounded=false;g.stairway={};g.messageTime=0;
        g.sound(24,.54f);g.burst(g.player.x,g.player.y-8,0x9fe5d3,19);
        return true;
    }
    if(a.riding()){
        g.jumpBuffer=g.coyote=0;
        if(i.interactPressed&&g.nearObject>=0)a={};
    }
    return a.riding();
}
void floatBell(Game& g,const Input& i){
    auto& a=g.dive;int d=a.coast;
    if(!a.riding())return;
    if(tide::local(g)!=d){a={};return;}
    auto& p=g.player;
    float dt=g.dt;
    a.time+=dt;a.swell=std::max(0.f,a.swell-dt);a.call=std::max(0.f,a.call-dt);
    bool high=g.spirit;
    float dx=float(i.right)-float(i.left);
    float target=dx*(i.dash?177.f:117.f);
    p.vx+=std::clamp(target-p.vx,-dt*1050,dt*1050);
    // The bell holds a small volume of trapped air. Change which face
    // carries the water, and the same hull sinks or rises. Space trims it.
    if(i.jump)p.vy=0;
    else p.vy=high?-97:87;
    p.dashTime=p.dropTime=0;
    p.flight=0;p.grounded=false;
    g.worldCooldown=std::min(g.worldCooldown,.19f);
    if(a.done)return;
    auto& line=route(d);
    const auto& q=line.lanterns[a.carried];
    if(high==q.shade&&std::hypot(q.x(d,a.time)-p.x,q.y(a.time)-p.y+11)<=26){
        a.carried++;a.swell=.54f;a.call=1.1f;
        g.sound(24+a.carried%3,.49f);
        g.burst(p.x,p.y-6,g.spirit?0x8ef9dd:0xffbd65,12);
        if(a.carried>=line.count)arrive(g,d);
    }
}
std::string caption(const Game& g){
    auto& a=g.dive;
    if(!a.riding()){
        int d=ready(g);
        if(d<0)return {};
        return tr(g,"Z   登上小瓷的潜水钟","Z   Board Ci's diving bell");
    }
    if(a.done)return tr(g,"Z  下潜水钟     /     证词已收入手记","Z  Leave bell     /     Account in journal");
    auto& row=route(a.coast);
    bool up=row.lanterns[a.carried].shade;
    std::string sky=up?tr(g,"青灯 · 灵界","Jade / Spirit"):tr(g,"金灯 · 现世","Gold / Matter");
    return sky+"   "+std::to_string(a.carried)+"/"+std::to_string(row.count)+
        (g.spirit?tr(g,"    Q 下沉","    Q sink"):tr(g,"    Q 上浮","    Q rise"))+
        tr(g,"   A D 驾驶    空格 悬停    Z 离开","   A D steer    Space hold    Z leave");
}
}
