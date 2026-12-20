#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf::duet {
namespace {
using city::Words;
using city::tr;
constexpr House stops[]={
    {34,{29,42},{39,40},78}, {36,{32,42},{42,39},79},
    {41,{27,42},{44,42},81}, {33,{28,39},{38,42},79},
    {32,{22,40},{37,39},79}, {34,{23,39},{39,42},80},
    {38,{24,40},{41,42},80}
};
static_assert(std::size(stops)==districts);
bool here(const Game& g){return g.roomId==0&&g.room().w==560&&g.room().h>=84;}
int sounding(const Game& g,float x,float y,bool shade){
    if(!here(g)||y<530||y>741)return -1;
    int d=std::clamp(int(x/1280),0,districts-1);
    auto n=stops[d].bell(shade);
    return std::abs(n.x(d)-x)<=49&&std::abs(n.y()-y)<=34?d:-1;
}
void answer(Game& g,int d){
    auto& a=g.refrain;
    if(d<0||opened(g,d))return;
    g.save.bell.choirs|=1<<d;
    g.save.shards+=24;g.progressDirty=true;
    a.bloom=2.6f;a.sounded=d;a.hall=-1;a.answer=0;
    g.player.energy=g.player.maxEnergy;
    for(bool shade:{false,true}){
        auto n=stops[d].bell(shade);
        g.burst(float(n.x(d)),float(n.y()-21),shade?0xa0ffe7:0xffc568,22);
    }
    g.announceQuest(name(g,d)+tr(g,"    /    风井已开    +24","    /    DRAUGHT RESTORED    +24"));
    g.notify(letter(g,d),8);
    if(d==3){g.sound(32,.75f);a.hymn=6.6f;a.heard=true;}
    else g.sound(30,.64f);
}
void repeat(Game& g){
    auto& a=g.refrain;auto& s=a.play;
    a.waiting=false;a.remaining=.33f;
    if(s.district>=0&&!opened(g,s.district)){
        a.hall=s.district;a.answer=interval;a.ring=.6f;
        // Quick players can have struck the second bell during the windup.
        if(a.last.district==s.district&&a.last.shade!=s.shade&&a.stored>0)answer(g,s.district);
        else g.sound(s.shade?25:24,.58f);
    }
    if(a.rest>0)return;
    a.rest=2.8f;
    float distant=0.f;
    const bool ranged=projectile(s.weapon),round=sweep(s.weapon);
    int forward=extent(g,s,s.dir),back=round?extent(g,s,-s.dir):3;
    for(auto& enemy:g.enemies){
        if(enemy.dead)continue;
        auto body=enemy.rect();
        float dx=(enemy.x-s.x)*s.dir;
        if(dx< -back-body.w*.5f||dx>forward+body.w*.5f||
           s.y<body.y-4||s.y-36>enemy.y)continue;
        float damage=(s.weapon==3?22.f:ranged?13.f:round?11.f:14.f);
        g.damageEnemy(enemy,damage,2);
        distant=std::max(distant,std::abs(dx));
        if(g.mode!=Mode::Playing)return;
    }
    g.burst(s.x+18*s.dir,s.y-13,s.shade?0x9cf9eb:0xffb76a,distant?13:4);
    if(s.district<0)g.sound(1,distant?.55f:.29f);
}
}
// The art and the hit test share the weapon's range and the original
// realm's occluders. A passing echo is never a shot through solid masonry.
int extent(const Game& g,const Strike& note,int face){
    int range=reach(note.weapon);
    for(int j=1;j<=range;j++)
        if(g.tileSolid(g.room().at(int(note.x+j*face)/Tile,int(note.y-14)/Tile),note.shade))return j-1;
    return range;
}
const House& house(int d){return stops[std::clamp(d,0,districts-1)];}
bool opened(const Game& g,int d){return d>=0&&d<districts&&((g.save.bell.choirs>>d)&1);}
int district(const Game& g){
    if(!here(g))return -1;
    int d=std::clamp(int(g.player.x/1280),0,districts-1);
    float y=g.player.y;
    auto& h=house(d);
    if(lip(d)<42&&y>=lip(d)*Tile-2&&y<36*Tile&&std::abs(g.player.x-h.center(d))<34)return d;
    if(y>=36*16&&y<=46*16&&std::abs(g.player.x-h.center(d))<=245)return d;
    if(y>=40*16&&y<=h.bed*16+43&&std::abs(g.player.x-h.center(d))<45)return d;
    return -1;
}
void strike(Game& g){
    auto& p=g.player;auto& a=g.refrain;
    int d=sounding(g,p.x,p.y,g.spirit);
    a.last={p.x,p.y,p.facing,int(p.body),int(p.weapon),d,g.spirit};a.stored=memory;
    if(d<0)return;
    bool same=a.hall==d&&a.answer>0&&a.play.shade!=g.spirit;
    if(same&&!opened(g,d)){answer(g,d);return;}
    a.ring=.48f;
    auto pos=house(d).bell(g.spirit);
    g.burst(float(pos.x(d)),float(pos.y()-21),g.spirit?0xa6ecff:0xffec91,9);
    if(opened(g,d))g.notify(letter(g,d),7);
    if(d==3&&opened(g,d)&&a.hymn<=0){g.sound(32,.64f);a.hymn=6.6f;}
    g.sound(g.spirit?21:22,.44f);
}
void cross(Game& g){
    auto& a=g.refrain;
    a.answer=0;a.hall=-1;
    if(a.play.shade==g.spirit){a.waiting=false;a.remaining=0;}
    if(a.stored<=0||a.last.shade==g.spirit)return;
    if(a.last.district<0&&a.rest>0)return;
    a.play=a.last;a.stored=0;a.remaining=delay;a.waiting=true;
}
void tick(Game& g){
    auto& a=g.refrain;
    for(auto v:{&a.hymn,&a.stored,&a.answer,&a.remaining,&a.ring,&a.rest,&a.bloom,&a.rising})
        *v=std::max(0.f,*v-g.dt);
    if(g.spirit&&district(g)==3&&!a.heard&&a.hymn<=0&&g.player.y<44*Tile&&g.player.x<1280*3+30*Tile){
        g.sound(32,.48f);a.hymn=6.6f;a.heard=true;
    }
    if(a.waiting&&a.remaining<=0)repeat(g);
    if(a.answer<=0)a.hall=-1;
}
void lift(Game& g,const Input& in){
    int d=district(g);if(d<0||!opened(g,d)||!in.up||in.harvest||in.jumpPressed)return;
    auto& h=house(d);
    auto& p=g.player;
    if(std::abs(p.x-h.center(d))>17||p.y<=lip(d)*Tile-1)return;
    p.vy=-243;p.grounded=false;p.jumps=0;
    if(!in.right&&!in.left)p.vx=std::clamp((h.center(d)-p.x)*5,-64.f,64.f);
    if(g.refrain.rising<=0)g.sound(18,.3f);
    g.refrain.rising=.26f;
    if(g.frameCount%4==0)g.burst(p.x,p.y+3,g.spirit?0x74d8ef:0xf6c879,2);
}
#include "duet_letters.inc"
#include "duet_landscape.inc"
}
