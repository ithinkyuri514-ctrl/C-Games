#include "game.h"
#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>

namespace sf::ferry {
namespace {
using K=Key;
using F=Foe;
using city::Words;
using city::tr;
#include "ferry_courses.inc"
constexpr Words channels[]={
    {"窗下的河","Below the Windows"},
    {"一支断桨","Half an Oar"},
    {"长夜守灯人","The Night Watch"}
};
constexpr Words beasts[]={
    {"负楼蟹","The House Carrier"},
    {"帆骨鹫","The Sail Eater"},
    {"熄灯鳗","The Light Eater"}
};
constexpr Words readings[]={
    {"白帆借你一程。回到街上，换界时，铜鱼会替你接住一发飞矢。","The white sail is yours. On land, shift close to an incoming shot. The fish will catch it."},
    {"她在舵上刻了两个并排的小人。她那天也把我画进了船里。","Two little figures cut into the tiller. She'd put me in the boat with her that afternoon."},
    {"在水门合上的一刻，我听见床边擦亮了一根火柴。莉丝还在。","As the lock closes I hear the scratch of a match by the bed. Lys is still here."}
};
constexpr Words gifts[]={
    {"铜鱼护航   /   Q 接近身飞矢","Brass escort   /   Q catches one nearby shot"},
    {"铜鱼护航   /   接住飞矢，再打回去","Brass escort   /   Return the shot to a foe"},
    {"铜鱼护航   /   每次成功回击，恢复 5 点生命","Brass escort   /   Each return heals 5 HP"}
};
int select(int run){return std::clamp(run,0,runs-1);}
float dist(float x,float y,float tx,float ty){return std::hypot(x-tx,y-ty);}
bool here(const Game& g){return g.roomId==0&&g.room().w==560&&g.room().h>=84;}
#include "ferry_run.inc"
#include "ferry_combat.inc"
#include "ferry_controls.inc"
}
const Reach& reach(int id){return courses[std::clamp(id,0,reaches-1)];}
const char* water(const Game& g,int run){return channels[select(run)].get(g.language);}
const char* account(const Game& g,int run){return readings[select(run)].get(g.language);}
const char* adversary(const Game& g,int run){return beasts[select(run)].get(g.language);}
const char* gift(const Game& g,int count){return gifts[select(count-1)].get(g.language);}
int Record::stars()const{
    return int(std::count(passed.begin(),passed.end(),locks));
}
void write(std::ostream& out,const Record& a){
    out<<"UNDERWAY "<<a.aboard<<" "<<a.found;
    for(int n:a.passed)out<<' '<<n;
    for(int n:a.quiet)out<<' '<<n;
    out<<'\n';
}
bool read(std::istream& in,Record& a){
    a={};
    std::string tag;
    if(in.eof())return true;
    in>>std::ws;
    if(in.eof())return true;
    if(!(in>>tag>>a.aboard>>a.found)||tag!="UNDERWAY"||a.aboard<0||a.aboard>reaches)return false;
    int valid=0;
    for(int k=0;k<runs;k++){
        int& n=a.passed[k];
        if(!(in>>n)||n<0||n>locks)return false;
        valid|=(flag(std::min(n+1,locks))-1)<<first(k);
    }
    if((a.found&~valid)||(a.aboard&&!(valid&flag(a.aboard-1))))return false;
    for(int s=0;s<3;s++){
        int& n=a.quiet[s];
        if(!(in>>n)||(n&~valid))return false;
        for(int k=0;k<reaches;k++){
            bool dead=(n&flag(k))!=0;
            if(dead&&reach(k).foes[s]==F::None)return false;
            if(!dead&&s==0&&k%locks==locks-1&&a.done(k))return false;
        }
    }
    if(!in.eof())in>>std::ws;
    return in.eof();
}
void place(Room& m){
    for(int k=0;k<runs;k++){
        Object o;
        o.kind=ObjectKind::Ferry;o.id=k;o.x=float(gateX(k));o.y=inletY;o.label="THE UNDERCURRENT";
        m.objects.push_back(o);
    }
}
std::string label(const Game& g,int run){
    return tr(g,"暗河 · ","Ferry / ")+water(g,run)+"  "+std::to_string(g.save.bell.river.passed[select(run)])+"/7";
}
void begin(Game& g,int n){
    if(g.spirit||!here(g)||n<0||n>=runs||g.investigation.page!=bell::Page::None)return;
    g.investigation={};g.investigation.page=bell::Page::Ferry;
    int count=g.save.bell.river.passed[n];
    embark(g,first(n)+std::min(count,locks-1));
    if(count>0)chart(g);
}
void resume(Game& g){
    auto& a=g.save.bell.river;
    if(!a.aboard)return;
    if(g.mode!=sf::Mode::Playing||g.investigation.page!=bell::Page::None||
       g.save.city.inside||g.save.funerals.inside||g.save.bell.home.pending){
        a.aboard=0;return;
    }
    int id=a.aboard-1;
    g.spirit=false;g.enterRoom(0,float(gateX(id/locks)),inletY);
    g.investigation={};g.investigation.page=bell::Page::Ferry;
    embark(g,id,false);
    if(id%locks==locks-1&&a.done(id))chart(g);
}
void input(Game& g,const Input& in){
    auto& a=g.investigation.trip;
    if(a.mode==Mode::Row)play(g,in);
    else menu(g,in);
}
void change(Game& g){
    // Only an already approaching missile on the bank we are leaving counts.
    // A reflected bolt belongs to the bank we enter. It cannot hit a hidden foe.
    int n=g.save.bell.river.stars();
    if(!n||g.fishRest>0)return;
    Projectile* found=nullptr;
    float range=61;
    for(auto& p:g.projectiles){
        if(!p.hostile||!p.activeIn(!g.spirit)||p.life<=0||p.special==6)continue;
        float dx=p.x-g.player.x,dy=p.y-g.player.y+13;
        float len=std::hypot(dx,dy);
        if(len<range&&dx*p.vx+dy*p.vy<0){range=len;found=&p;}
    }
    if(!found)return;
    auto& p=*found;
    g.fishRest=8.f-.7f*n;g.fishFlight=.64f;
    g.fishX=p.x;g.fishY=p.y;
    g.burst(p.x,p.y,0xffd182,12);g.sound(25,.46f);
    if(n==1){p.life=0;p.hostile=false;p.special=0;p.damage=0;return;}
    p.hostile=false;p.special=0;p.plane=1+int(g.spirit);p.life=1.35f;
    p.damage=std::max(p.damage*1.7f,27.f);p.vx*=-1.15f;p.vy*=-1.15f;
    p.gravity=0;p.element=4;
    if(n==3)g.player.hp=std::min(g.player.maxHp,g.player.hp+5);
}
#include "ferry_locks.inc"
}
