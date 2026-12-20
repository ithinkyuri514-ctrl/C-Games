#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf::wake {
namespace {
using A=Action;
constexpr Flourish dances[]={
    {{"推炉铲","Shovel rush"},A::Charge,0,.81f,178,0},
    {{"炭雨","Coal rain"},A::Arc,0,.95f,222,5},
    {{"火门","Fire door"},A::Wave,0,.74f,175,2},
    {{"鹿角突","Goring run"},A::Charge,3,.68f,242,2},
    {{"翻越","Clear the hedge"},A::Leap,0,.78f,198,3},
    {{"捕网","Barbed net"},A::Volley,3,.63f,253,5},
    {{"起锚","Weigh anchor"},A::Lash,2,.91f,180,0},
    {{"断缆","Snapped cable"},A::Spear,2,.69f,243,3},
    {{"倒流","Backwash"},A::Wave,2,.87f,248,6},
    {{"校准","Alignment"},A::Blink,1,.69f,162,4},
    {{"镜面分光","Prism"},A::Volley,1,.78f,295,7},
    {{"坠星","Starfall"},A::Rain,1,.89f,178,5},
    {{"荆丛","Thorn crown"},A::Bloom,3,.9f,118,11},
    {{"刈枝","Reaping"},A::Leap,3,.82f,237,4},
    {{"播种","Scatter seed"},A::Arc,3,1.01f,263,6},
    {{"活塞","Piston"},A::Spear,0,.79f,185,4},
    {{"撞炉","Breach"},A::Charge,0,.67f,276,5},
    {{"钢雨","Hot rivets"},A::Rain,0,.94f,209,6},
    {{"换位","Silver step"},A::Blink,4,.8f,207,2},
    {{"回锋","Return stroke"},A::Volley,4,.84f,270,4},
    {{"剥离","Peel"},A::Lash,4,.76f,159,0},
    {{"落印","Press seal"},A::Leap,1,.93f,302,6},
    {{"七道敕令","Seven orders"},A::Bloom,0,.69f,168,14},
    {{"重署","Countersign"},A::Blink,4,.75f,232,7}
};
static_assert(std::size(dances)==3*count);
int id(const Enemy&e){return std::clamp(e.kind-firstBoss,0,count-1);}
bool stamped(const Enemy&e){return e.id==firstFoe+9||e.id==firstFoe+10;}
float sq(float a){return a*a;}
bool closeTo(const Enemy&e,const Player&p,float reach){
    return !e.dead&&sq(e.x-p.x)+sq(e.y-p.y)<reach*reach;
}
float terrainY(const Game&g,float x,float initial){
    if(!active(g))return initial;
    return 16.f*road(g.save.funerals.current,int(x/16));
}
void land(Game&g,Enemy&e,float speed,float dt){
    e.vy=std::min(435.f,e.vy+715*dt);
    g.moveEnemy(e,speed*dt,e.vy*dt);
}
}
const Flourish& move(const Enemy&e){
    return dances[id(e)*3+std::clamp(e.attackPattern,0,2)];
}
bool waiting(const Game&g){
    auto& m=g.save.funerals;
    return active(g)&&(m.fallen[m.current]&sentries)!=sentries;
}
bool engaged(const Game&g){
    // Only the eight sealed courts have an approach and stamped gate.
    // An executor used in an open room follows normal encounter distances.
    if(!active(g))return true;
    if(waiting(g))return false;
    auto& p=g.player;
    int i=g.save.funerals.current;
    return p.x>=west(i)*Tile&&p.x<=(east(i)+1)*Tile&&
        std::abs(p.y-ledge(i)*Tile)<280;
}
void arm(Game&g,Enemy&e){
    if(!active(g))return;
    auto& m=g.save.funerals;
    int n=m.current;
    if(e.kind<firstBoss){
        if(stamped(e))e.hp=e.maxHp=102+11.f*n;
        else e.hp=e.maxHp=std::max(27.f,e.hp)*(1+n*.061f);
        return;
    }
    constexpr float hp[]={575,780,880,947,1080,1230,1320,1580};
    e.hp=e.maxHp=hp[n]*(1+g.save.cycle*.15f);
    e.rite.delay=4.2f;e.attackCd=1.35f;
}
float guard(const Game&g,const Enemy&e,float dmg){
    auto& m=g.save.funerals;
    if(e.kind>=firstBoss&&active(g)){
        if(!engaged(g))return 0;
        if(!(m.solved&mark(m.current))&&e.phase!=3)dmg*=.68f;
    }
    // Recovered gestures help on the main road, without ever bypassing a seal.
    if(e.kind>=10&&e.kind<=12&&e.phase==3){
        constexpr int link[]={3,28,96};
        int lit=victories(m)&link[e.kind-10];
        for(;lit;lit&=lit-1)dmg*=1.08f;
    }
    return dmg;
}
void killed(Game&g,Enemy&e){
    if(!active(g)||e.id<firstFoe||e.id>=firstFoe+slots)return;
    auto& m=g.save.funerals;int i=m.current;
    m.fallen[i]|=mark(e.id-firstFoe);
    if(stamped(e)){
        if(!waiting(g)){
            g.announceQuest(city::tr(g,"两枚红印已碎。前往东侧迎战。","Both seals broken. Challenge the keeper to the east."));
            g.player.flasks=3;g.sound(8,.55f);
        }
        return;
    }
    if(e.kind<firstBoss)return;
    m.rest|=mark(i);
    m.equipped=i;g.vigil.recovery=0;
    g.player.hp=g.player.maxHp;g.player.energy=g.player.maxEnergy;
    g.player.flasks=3;g.player.invuln=2;g.save.shards+=48;
    for(auto& a:g.projectiles)if(a.hostile)a.life=0;
    g.sound(9,.8f);g.burst(e.x,e.y-32,path(i).color,35);
    g.announceQuest(city::tr(g,"继承战技    X   ","Art inherited    X   ")+tale(i).skill.get(g.language)+
        city::tr(g,"   ·   N 切换","   /   N to change"));
    g.progressDirty=true;
}
void fight(Game&g,Enemy&e,float slow){
    auto& p=g.player;
    int i=id(e);
    const float dt=g.dt;
    float dx=p.x-e.x,dy=p.y-e.y;
    int dir=dx>=0?1:-1;
    if(!engaged(g)||std::abs(dy)>282){
        e.rite.active=false;e.rite.delay=std::max(2.6f,e.rite.delay);
        e.phase=0;e.vx=0;e.attackCd=.52f;e.telegraph=0;
        float back=std::clamp((e.homeX-e.x)*3,-85.f,85.f);
        land(g,e,back,dt);return;
    }
    if(!e.enraged&&e.hp<.48f*e.maxHp){
        e.enraged=true;e.rite.delay=std::min(e.rite.delay,1.4f);
        g.sound(9,.5f);g.burst(e.x,e.y-29,path(i).color,23);
    }
    if(e.phase==3){
        e.timer-=dt;land(g,e,0,dt);
        if(e.timer<=0){e.phase=0;e.attackCd=.28f;}
        return;
    }
    if(e.phase==0){
        constexpr float closing[]={65,95,44,87,64,47,102,89};
        constexpr int range[]={66,42,124,159,82,102,133,80};
        float approach=std::clamp((std::abs(dx)-range[i])/30.f,-1.f,1.f);
        float drift=std::abs(dx-e.facing*range[i])<37?std::sin(g.time*2)*21:0;
        e.vx=std::clamp(dir*closing[i]*approach+drift,-135.f,135.f)*slow;
        if((e.x-e.homeX)*e.vx>0&&std::abs(e.x-e.homeX)>232)e.vx=0;
        land(g,e,e.vx,dt);
        if(e.attackCd>0||std::abs(dx)>375)return;
        // An enraged keeper reverses its opening combination. The warnings
        // stay long enough to read on the first encounter.
        e.patternIndex=(e.patternIndex+1)%6;
        constexpr int normal[]={0,1,2,1,0,2},angry[]={2,0,2,1,0,1};
        e.attackPattern=(e.enraged?angry:normal)[e.patternIndex];
        auto& plan=move(e);e.phase=1;e.facing=dir;
        e.telegraph=e.timer=plan.windup*(e.enraged?.87f:1.f);
        e.aimX=p.x;e.aimY=p.y;e.vx=0;e.actionTime=0;
        if(plan.action==A::Charge)e.aimX=e.x+dir*plan.reach;
        if(plan.action==A::Blink)e.aimX=p.x+dir*61;
        if(plan.action==A::Charge||plan.action==A::Leap||plan.action==A::Blink){
            e.aimX=std::clamp(e.aimX,e.x-plan.reach,e.x+plan.reach);
            e.aimX=std::clamp(e.aimX,e.homeX-296,e.homeX+215);
            e.aimY=terrainY(g,e.aimX,e.y);
        }
        g.sound(11,.32f);
        return;
    }
    const auto& a=move(e);
    int shots=a.shots;
    auto fire=[&](float x,float y,float vx,float vy,float gravity=0,int special=0){
        g.projectiles.push_back({x,y,vx,vy,special==5?2.15f:2.4f,a.element,e.enraged?14.f:11.f,true,4.5f,gravity,special});
    };
    auto bloom=[&](int number,float speed,float angle){
        for(int j=0;j<number;j++){
            float b=angle+j*6.283185f/number;
            fire(e.x,e.y-30,std::cos(b)*speed,std::sin(b)*speed);
        }
    };
    auto finish=[&](){
        e.phase=3;e.timer=e.enraged?.60f:.90f;e.attackCd=e.timer+.27f;e.telegraph=0;e.vx=0;
    };
    int f=e.facing;
    if(e.phase==1){
        land(g,e,0,dt);
        e.telegraph=e.timer=std::max(0.f,e.timer-dt);
        if(e.timer>0)return;
        e.phase=2;g.sound(2,.52f);
        g.burst(e.x,e.y-23,path(i).color,10);
        float angle=std::atan2(e.aimY-12-(e.y-31),e.aimX-e.x);
        switch(a.action){
        case A::Charge:
            e.timer=.43f;e.vx=(e.aimX-e.x)/e.timer;break;
        case A::Leap:
            e.timer=.79f;e.vx=(e.aimX-e.x)/e.timer;
            e.vy=(e.aimY-e.y)/e.timer-282;e.grounded=false;break;
        case A::Blink:{
            float x=e.aimX,y=e.aimY;
            if(!g.blocked({x-17,y-42,34,42})){e.x=x;e.y=y;}
            e.facing=e.x>p.x?-1:1;g.burst(e.x,e.y-25,path(i).color,17);
            bloom(shots,152.f,-.11f);finish();break;
        }
        case A::Wave:
            for(int n=0;n<shots;n++){
                int d=n%2?-1:1;
                fire(e.x,e.y-11-n/2*39,d*(166.f+17*n),0);
            }
            finish();break;
        case A::Volley:
            for(int j=0;j<shots;j++){
                float b=angle+(j-(shots-1)*.5f)*(i==3?.21f:.265f);
                fire(e.x,e.y-31,230*std::cos(b),230*std::sin(b),0,i==6?5:0);
            }
            finish();break;
        case A::Arc:
            for(int j=0;j<shots;j++){
                float x=std::clamp(e.aimX-e.x,-a.reach,a.reach)+(j-(shots-1)*.5f)*39;
                fire(e.x,e.y-38,x/.9f,-217,570,i==4?4:0);
            }
            finish();break;
        case A::Rain:
            for(int j=0;j<shots;j++){
                float x=e.aimX+(j-(shots-1)*.5f)*49;
                fire(x,e.aimY-155,0,165.f+j*14,170,i==5?4:0);
            }
            finish();break;
        case A::Lash:
            if(dx*f>-15&&dx*f<a.reach&&std::abs(dy)<42){
                g.damagePlayer(17,e.x);
                if(i==2&&g.mode==Mode::Playing)g.movePlayer(std::clamp(-dx,-67.f,67.f),0);
            }
            e.timer=.19f;break;
        case A::Spear:
            e.timer=.56f;break;
        case A::Bloom:
            bloom(shots,166.f,-.11f);finish();break;
        }
        return;
    }
    e.timer-=dt;e.actionTime+=dt;
    if(a.action==A::Leap||a.action==A::Charge){
        land(g,e,e.vx,dt);
        if(overlaps(p.rect(),e.rect()))g.damagePlayer(16,e.x);
        if((a.action==A::Leap&&e.actionTime>.24f&&e.grounded)||e.timer<=0){
            if(a.action==A::Leap&&closeTo(e,p,65)&&p.grounded)g.damagePlayer(19,e.x);
            if(shots)for(int j=0;j<shots;j++){
                float b=3.141593f+(j+.5f)*3.141593f/shots;
                fire(e.x,e.y-21,184*std::cos(b),184*std::sin(b),124);
            }
            g.shake=3;g.burst(e.x,e.y-5,path(i).color,17);finish();
        }
        return;
    }
    if(a.action==A::Spear){
        float prev=std::max(0.f,e.actionTime-dt);
        if(e.actionTime<=dt||int(prev*shots/.54f)!=int(e.actionTime*shots/.54f))
            if(e.actionTime<.54f)fire(e.x,e.y-19,315.f*f,(e.actionTime-.24f)*85);
    }
    if(e.timer<=0)finish();
}
void cast(Game&g){
    auto& p=g.player;auto& v=g.vigil;
    const int i=g.save.funerals.equipped;
    if(i<0||i>=count||v.recovery>0||g.mode!=Mode::Playing)return;
    if(p.energy<18){
        g.notify(city::tr(g,"这招需要 18 魂能。","This art needs 18 energy."),1.35f);return;
    }
    p.energy-=18;
    bool linked=together(g.save.funerals,i);v.reinforced=linked;
    constexpr float cooldown[]={6,6,10,8,11,7,9,7};
    v.cast=i;v.recovery=cooldown[i];v.back=p.x;v.start=v.end=p.x;v.floor=v.top=p.y;v.facing=p.facing;v.display=.53f;
    g.sound(4,.61f);auto glow=path(i).color;
    g.burst(p.x,p.y-14,glow,19);
    if(i==0||i==1){
        bool dash=i==1;
        if(dash)g.stairway=Stairway{};
        for(int k=0;k<(dash?40:62);k++){
            float x=v.end+4*p.facing;
            if(g.blocked({x-6,p.y-22,12,22}))break;
            v.end=x;
        }
        if(dash){p.x=v.end;p.invuln=std::max(p.invuln,linked?.98f:.49f);p.vy=0;p.dashTime=0;}
        for(auto& e:g.enemies)if(!e.dead&&std::abs(e.y-p.y)<40&&
            (e.x-v.start)*v.facing>=-17&&(e.x-v.end)*v.facing<=19)
            g.damageEnemy(e,dash?64:49,dash?-1:0);
        if(!dash&&linked){
            for(int k=0;k<43;k++){
                float x=v.back-4*p.facing;
                if(g.blocked({x-6,p.y-22,12,22}))break;
                v.back=x;
            }
            for(auto& e:g.enemies)if(!e.dead&&std::abs(e.y-p.y)<40&&
              (e.x-v.start)*v.facing< -17&&(e.x-v.back)*v.facing>=-19)g.damageEnemy(e,49,0);
        }
    }else if(i==2||i==5){
        bool ebb=i==2;int extra=0;
        for(auto& a:g.projectiles)if(a.hostile&&a.activeIn(g.spirit)&&a.life>0&&std::hypot(p.x-a.x,p.y-12-a.y)<(!ebb&&linked?234:164)){
            if(ebb){a.life=0;if(linked)extra+=4;}
            else{
                a.vx=-a.vx*1.52f;a.vy=-a.vy*1.52f;a.special=0;
                a.hostile=false;a.plane=0;a.gravity=0;a.life=2;a.damage=linked?std::max(47.f,a.damage*3):std::max(31.f,a.damage*2);
            }
            g.burst(a.x,a.y,glow,6);
        }
        for(auto& e:g.enemies)if(closeTo(e,p,ebb?133.f:104.f))
            g.damageEnemy(e,ebb?34:62,ebb?2:0);
        if(ebb)p.hp=std::min(p.maxHp,p.hp+12+extra);
    }else if(i==3){
        float dist=358;v.end=p.x+123*p.facing;
        for(auto& e:g.enemies)if(!e.dead&&(e.x-p.x)*p.facing>=-5&&std::abs(e.y-p.y)<158&&std::abs(e.x-p.x)<dist){
            v.end=e.x;v.top=e.y;dist=std::abs(e.x-p.x);
        }
        for(auto& e:g.enemies)if(!e.dead&&std::abs(e.y-v.top+38)<137){
            float x=std::abs(e.x-v.end);
            if(x<21||std::abs(x-54)<21||(linked&&std::abs(x-108)<21))g.damageEnemy(e,69,1);
        }
    }else if(i==4){
        bool hit=false;
        for(auto& e:g.enemies)if(closeTo(e,p,128)){
            hit=true;
            g.damageEnemy(e,33,4);e.bound=std::max(e.bound,e.kind>=10?.38f:1.95f);
        }
        if(linked&&hit)p.hp=std::min(p.maxHp,p.hp+10);
    }else if(i==6){v.shield=3.6f;v.blocks=linked?2:1;}
    else if(i==7){
        g.stairway=Stairway{};p.vy=-295;p.grounded=false;p.jumps=0;p.dashTime=0;
        if(linked){
            p.invuln=std::max(p.invuln,.43f);
            for(float vy:{-156.f,96.f})for(int d:{-1,1})
                g.projectiles.push_back({p.x,p.y-13,d*148.f,vy,1.75f,1,19,false,4});
        }
        for(float vy:{-109.f,-56.f,-9.f,49.f})for(int d:{-1,1})
            g.projectiles.push_back({p.x,p.y-13,d*179.f,vy,1.75f,1,19,false,4});
    }
}
bool deflect(Game&g,float src){
    auto& v=g.vigil;auto& p=g.player;
    if(v.shield<=0)return false;
    if(--v.blocks<=0)v.shield=0;
    v.display=.53f;v.cast=6;
    v.start=v.end=p.x;v.floor=v.top=p.y;
    p.invuln=.64f;g.sound(8,.47f);g.burst(p.x,p.y-14,path(6).color,20);
    Enemy* foe=nullptr;float best=1000;
    for(auto& e:g.enemies)if(closeTo(e,p,370)){
        float score=std::abs(e.x-src)+std::abs(e.y-p.y)*.4f;
        if(score<best){foe=&e;best=score;}
    }
    if(foe){v.end=foe->x;v.top=foe->y;g.damageEnemy(*foe,86,2);}
    return true;
}
} // namespace sf::wake
