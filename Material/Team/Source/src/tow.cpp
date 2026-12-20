#include "game.h"
#include "grade.h"
#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>

namespace sf::tow {
namespace {
using T=TileKind;
using city::Words;
constexpr unsigned salt=0x95fff0,brass=0xffc15c;
int col(int u){return u*Tile+8;}
int row(int v){return v*Tile;}
std::string say(const Game& g,Words s){return s.get(g.language);}
std::string tr(const Game& g,const char* zh,const char* en){return city::tr(g,zh,en);}
bool clearAt(const Game& g,Point q,bool shade){
    Rect b={q.x-6.f,q.y-22.f,12,22};
    for(int u=int(b.x)/16;u<=(q.x+5)/16;u++)for(int v=int(b.y)/16;v<=(q.y-1)/16;v++)
        if(g.tileSolid(g.room().at(u,v),shade)&&hitsMatter(g.room(),b,u,v))return false;
    return true;
}
bool reachable(const Game& g,Point q){
    const auto& p=g.player;
    float x=q.x-p.x,y=q.y-p.y;
    int steps=std::max(1,int(std::ceil(std::hypot(x,y)/6.f)));
    for(int j=1;j<=steps;j++){
        float w=float(j)/steps;
        if(g.blocked({p.x+x*w-6,p.y+y*w-22,12,22}))return false;
    }
    return true;
}
float fromLine(Point u,Point v,float x,float y){
    float dx=float(v.x-u.x),dy=float(v.y-u.y);
    float d=std::max(1.f,dx*dx+dy*dy);
    float t=std::clamp(((x-u.x)*dx+(y-u.y)*dy)/d,0.f,1.f);
    return std::hypot(x-u.x-t*dx,y-u.y-t*dy);
}
void pluck(Game&,int,int);
}
bool active(const Game& g){return g.roomId==room&&g.save.bell.towpath.inside>=0;}
int id(const Game& g){return std::clamp(g.save.bell.towpath.inside,0,count-1);}
bool done(const Game& g,int k){return k>=0&&k<count&&(g.save.bell.home.keepsakes&flag(k));}
int finished(const Game& g){
    int n=0;for(int k=0;k<count;k++)n+=done(g,k);return n;
}
bool fixed(const Game& g,int index){
    if(index<0||index>=int(g.room().spans.size()))return false;
    int k=g.room().spans[index].latch;
    return k>=0&&active(g)&&(g.save.bell.towpath.lights[id(g)]&flag(k));
}
int select(const Game& g,int dx,int dy){
    const auto& p=g.player;auto& c=g.line.cast;
    float best=1e6f;int target=-1;
    float dist=finished(g)>=4?248.f:224.f;
    for(int i=0;i<int(g.room().spans.size());i++){
        if(i==c.hooked)continue;
        const auto& pair=g.room().spans[i];
        Point end=pair.end(g.spirit);
        float x=end.x-p.x,y=end.y-p.y,d2=x*x+y*y;
        if(d2>dist*dist)continue;
        float d=std::sqrt(d2),rating=d;
        if(dx||dy){
            float dot=(dx*x+dy*y)/(std::max(d,1.f)*(dx&&dy?1.41421356f:1.f));
            rating-=dot*134.f;
        }else if(x*p.facing>18)rating-=15.f;
        if(i==c.trail&&c.after>0&&d<21)rating+=74;
        if(rating>=best||!reachable(g,end))continue;
        target=i;best=rating;
    }
    return target;
}
void release(Game& g){
    auto& c=g.line.cast;
    if(c.hooked>=0){
        c.hooked=-1;c.reach=0;c.arrived=false;c.crossed=false;
        g.player.vy=0;g.player.vx=0;g.player.grounded=false;
    }
}
void cast(Game& g,const Input& in){
    auto& c=g.line.cast;auto& p=g.player;
    c.after=std::max(0.f,c.after-g.dt);c.ring=std::max(0.f,c.ring-g.dt);
    c.wait=std::max(0.f,c.wait-g.dt);c.swing+=g.dt;
    if(g.room().spans.empty()){c.target=-1;return;}
    const int dx=int(in.right)-int(in.left),dy=int(in.down)-int(in.up);
    c.target=select(g,dx,dy);
    if(c.hooked>=0&&(in.jumpPressed||in.dashPressed||in.interactPressed)){
        release(g);
        if(in.jumpPressed){g.coyote=.11f;p.jumps=0;}
        return;
    }
    if(in.linePressed){
        if(c.hooked>=0){release(g);g.sound(31,.36f);return;}
        if(c.target<0){
            g.notify(tr(g,"没有够得着的鱼环。靠近发亮的铜鱼。","No fish ring in reach. Move closer to a lit one."),2);
            return;
        }
        c.hooked=c.target;c.originX=p.x;c.originY=p.y;c.reach=0;c.arrived=c.crossed=false;
        c.swing=0;g.stairway={};p.dashTime=0;g.sound(18,.42f);
    }
    if(c.hooked<0)return;
    const Point q=g.room().spans[c.hooked].end(g.spirit);
    p.vx=p.vy=0;p.grounded=false;g.jumpBuffer=g.coyote=0;
    if(c.arrived)return;
    const float distance=std::hypot(q.x-c.originX,q.y-c.originY);
    c.reach=std::min(1.f,c.reach+g.dt/std::clamp(distance/780.f,.09f,.32f));
    float f=c.reach*(2-c.reach);
    float px=p.x,py=p.y;
    p.x=c.originX+(q.x-c.originX)*f;p.y=c.originY+(q.y-c.originY)*f;
    if(g.blocked(p.rect())){
        p.x=px;p.y=py;release(g);return;
    }
    if(c.reach>=1){
        p.x=float(q.x);p.y=float(q.y);p.jumps=0;
        c.arrived=true;g.burst(p.x,p.y-18,g.spirit?salt:brass,6);g.sound(21,.31f);
    }
}
bool shift(Game& g){
    auto& c=g.line.cast;auto& player=g.player;
    if(c.hooked<0)return false;
    // A Q during the short cast is buffered once, not lost or repeated.
    if(!c.arrived){c.crossed=true;return true;}
    int index=c.hooked;
    Span pair=g.room().spans[index];
    Point u=pair.end(g.spirit),v=pair.end(!g.spirit);
    if(!clearAt(g,v,!g.spirit)){
        c.crossed=false;g.notify(tr(g,"另一头被挡住了。按空格离开引船索。","The far ring is blocked. Jump to release."),3);
        return true;
    }
    g.burst(player.x,player.y-14,brass,16);
    relay::shift(g);release(g);g.spirit=!g.spirit;
    player.x=float(v.x);player.y=float(v.y);
    player.vx=std::clamp((v.x-u.x)*.66f,-133.f,133.f);
    player.vy=0;player.jumps=0;player.invuln=std::max(player.invuln,.34f);
    player.flight=0;g.coyote=.19f;player.dropTime=0;
    g.worldCooldown=.34f;c.trail=index;c.after=.62f;c.reverse=g.spirit;
    g.sound(4,.54f);g.sound(25,.38f);g.burst(player.x,player.y-15,g.spirit?salt:brass,24);
    g.veilCrossed();
    if(finished(g)>=8)player.energy=std::min(player.maxEnergy,player.energy+8);
    if(active(g)&&pair.latch>=0)pluck(g,index,pair.latch);
    // Sever incoming shots crossing the real path of the filament. A
    // separate recovery stops short hops on the same ring from farming damage.
    u.y-=12;v.y-=12;
    for(auto& p:g.projectiles)if(p.hostile&&p.life>0&&fromLine(u,v,p.x,p.y)<17){
        g.burst(p.x,p.y,salt,5);p.life=0;
    }
    if(c.wait<=0){
        c.wait=1.85f;
        for(auto& e:g.enemies)if(!e.dead&&fromLine(u,v,e.x,e.y-(e.kind>=10?21.f:11.f))<(e.kind>=10?34:26)){
            g.damageEnemy(e,27.f+std::min(10,finished(g))*2.f,2);
            if(g.mode!=Mode::Playing)break;
        }
    }
    return true;
}
#include "tow_routes.inc"
#include "tow_works.inc"
}
