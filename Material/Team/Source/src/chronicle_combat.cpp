#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf::city {
namespace {
constexpr float pi=3.14159265358979f;
// Each custodian has a distinct five-beat phrase. Half health introduces
// a sixth counter that punishes staying at the same range for every attack.
enum Move {Cut, Rising, Stomp, Volley, Spiral, Funnel, Snipe, Reap, Leap, Sweep, VolleyHigh,
    Mines, Feint, Rush, Cross, Halo, Hunt, Furnace, Imitate};
constexpr int score[districtCount][6]={
    {Cut, Feint, Cross, Reap, Leap, Snipe},       // thread crossing a mouth
    {Stomp, Rising, Rush, Funnel, Volley, Halo},  // two tides
    {Leap, Mines, Snipe, VolleyHigh, Cut, Rising},
    {Volley, Reap, Feint, Cross, Spiral, Snipe},
    {Rush, Sweep, Rush, Stomp, Cut, Hunt},
    {Furnace, Rising, Stomp, Rush, Halo, Mines},
    {VolleyHigh, Spiral, Leap, Cross, Snipe, Reap},
    {Mines, Cut, Feint, Reap, Stomp, Sweep},
    {Hunt, Rush, Leap, Sweep, Volley, Feint},
    {Cross, Snipe, Spiral, Reap, VolleyHigh, Funnel},
    {Feint, Volley, Mines, Snipe, Rising, Rush},
    {Imitate, Cross, Hunt, Imitate, Spiral, Halo}
};
int bitCount(int a){int n=0;while(a){a&=a-1;n++;}return n;}
}
#include "ward_arms.inc"
bool marked(const Game& g,int id){
    if(!isActive(g)||id<firstEnemy||id>=firstEnemy+siteCount*foesPerSite)return false;
    int a=id-firstEnemy;
    return g.route.sites[a/foesPerSite].targetFoes&(1<<(a%foesPerSite));
}
void empower(Game&g,Enemy&e){
    if(!isActive(g))return;
    int ch=g.save.city.current/casesPerDistrict;
    if(e.kind>=13){
        e.hp=e.maxHp=580.f+ch*63;
        e.attackCd=.8f;e.attackPattern=-1;
    }else{
        e.hp=e.maxHp=e.hp*(marked(g,e.id)?1.38f:1.f)*(1.f+.047f*ch);
        if(marked(g,e.id))e.hp=e.maxHp=std::max(e.hp,72.f+ch*7);
    }
}
void onKill(Game& g,Enemy&e){
    auto& j=g.save.city;
    if(hasCrest(g,0))g.player.hp=std::min(g.player.maxHp,g.player.hp+6);
    if(hasCrest(g,3)){g.save.shards+=4;g.player.energy=std::min(g.player.maxEnergy,g.player.energy+8);}
    if(!isActive(g)||e.id<firstEnemy||e.id>=firstEnemy+siteCount*foesPerSite)return;
    int a=e.id-firstEnemy,index=a/foesPerSite,slot=a%foesPerSite;
    auto& stamp=j.page().sites[index];
    bool wasDone=complete(g,index);
    stamp.dead|=uint8_t(1<<slot);
    if(marked(g,e.id)){
        if(hasCrest(g,14))g.player.flasks=3;
        g.player.hp=std::min(g.player.maxHp,g.player.hp+11);
        int left=bitCount(g.route.sites[index].targetFoes&~stamp.dead);
        if(e.kind==24&&brake::fitted(g)){
            g.notify(g.save.bell.teeth==3?
                tr(g,"制动已经卡紧，去手轮旁取下蜡片。","The brake holds. Collect the wax at the handwheel."):
                tr(g,"手轮空出来了，去压紧余下的齿。","The wheel is clear. Lock the remaining teeth."),4);
        }else if(e.kind>=13)g.notify(tr(g,"守印人已倒下，去庭心解开封印。","Custodian fallen. Break the seal at the dais."),4);
        else if(left)g.notify(tr(g,"还剩红印守军 × ","Marked guards remaining × ")+std::to_string(left),2);
    }
    if(!wasDone&&complete(g,index)){
        g.announceQuest(std::to_string(doneCount(g))+" / "+std::to_string(siteCount)+"    "+
            siteName(g.route.sites[index].trial).get(g.language)+tr(g," · 事情办妥"," · Resolved"));
        g.player.hp=std::min(g.player.maxHp,g.player.hp+21);
        g.save.shards+=5;
        if(g.route.focus==index)g.route.focus=-1;
    }
}
float weaponEffect(Game&g,Enemy&e,float d,int element){
    if(marked(g,e.id)){
        int index=(e.id-firstEnemy)/foesPerSite;
        const auto& s=g.route.sites[index];
        if(s.trial==Trial::Hunt){
            for(int k=0;k<int(s.tasks.size());k++)
                if(s.tasks[k].realm==(element<0?1:2)&&achieved(g,index,k)){d*=1.30f;break;}
        }
    }
    if(!g.save.city.owned)return d;
    if(element<0&&e.status==1&&hasCrest(g,1))d*=1.45f;
    if(g.route.boost>0&&hasCrest(g,6))d*=1.4f;
    if((e.kind==4||e.kind>=10)&&hasCrest(g,10))d*=1.4f;
    if(!g.player.grounded&&hasCrest(g,12))d+=9;
    if(g.spirit&&element>=0&&hasCrest(g,13))d*=1.4f;
    if(e.hp<.30f*e.maxHp&&hasCrest(g,15))d*=2;
    if(e.kind>=10&&hasCrest(g,17))g.player.hp=std::min(g.player.maxHp,g.player.hp+2);
    return d;
}
bool guard(Game&g,float& d){
    if(!g.save.city.owned)return false;
    if(g.route.ward<=0&&hasCrest(g,11)){
        g.route.ward=16;g.player.invuln=.6f;g.sound(4);g.burst(g.player.x,g.player.y-12,0xa5dedd,16);return true;
    }
    if(g.player.inWater&&hasCrest(g,2))d*=.5f;
    if(g.player.hp<g.player.maxHp*.5f&&hasCrest(g,9))d*=.65f;
    return false;
}

#include "street_brake.inc"
void ai(Game&g,Enemy&e,float dx,float dy,float slow){
    auto& p=g.player;
    int ch=std::clamp(e.kind-13,0,districtCount-1);
    int element=(ch*5+1)%6;
    float d=std::abs(dx),dt=g.dt;
    auto fire=[&](float x,float y,float vx,float vy,float damage,float life=2.8f,float radius=4,float gravity=0){
        g.projectiles.push_back({x,y,vx,vy,life,element,damage,true,radius,gravity});
    };
    auto radial=[&](float start,int n,float speed,float damage){
        for(int j=0;j<n;j++){
            float angle=start+j*2*pi/n;
            fire(e.x,e.y-24,std::cos(angle)*speed,std::sin(angle)*speed,damage);
        }
    };
    auto aimed=[&](int n,float spread,float speed,int power){
        float a=std::atan2(e.aimY-e.y+10,e.aimX-e.x);
        for(int j=0;j<n;j++){
            float angle=a+(j-(n-1)*.5f)*spread;
            fire(e.x,e.y-22,std::cos(angle)*speed,std::sin(angle)*speed,float(power));
        }
    };
    if(e.hp<e.maxHp*.50f&&!e.enraged){
        e.enraged=true;g.burst(e.x,e.y-33,0xd65068,21);g.sound(9,.5f);
    }
    float pace=e.enraged?1.16f:1.f;
    int teeth=0;
    if(e.kind==24&&brake::fitted(g)){
        brake::ratchet(g,e);
        teeth=g.save.bell.teeth;
        pace*=1-.055f*teeth;
    }
    if(arms::running(e)){arms::update(g,e);return;}
    if(e.phase==0){
        e.facing=dx<0?-1:1;
        e.vx=0;
        if(d<520&&std::abs(dy)<260){
            if(d>88)e.vx=e.facing*(ch==8?83.f:47.f)*slow*pace;
            if(e.attackCd<=0){
                // A live relic at two health thresholds, never interrupt a
                // charge. Each use leaves the regular sequence intact.
                if(e.summons<2&&e.hp<=e.maxHp*(e.summons?.25f:.72f)){
                    arms::prime(g,e);return;
                }
                e.patternIndex=(e.patternIndex+1)%(e.enraged?6:5);
                e.attackPattern=score[ch][e.patternIndex];
                e.phase=1;bell::lockOn(g,e);e.vx=0;
                e.timer=(e.attackPattern==Imitate?1.2f:e.attackPattern==Cut?.57f:e.attackPattern==Hunt?.55f:
                    e.attackPattern==Mines||e.attackPattern==Furnace?1.24f:.85f)/pace;
                e.telegraph=e.timer;
                g.sound(9,.25f);
            }
        }
    }else if(e.phase==1){
        e.vx=0;
        e.timer-=dt;e.telegraph=std::max(0.f,e.timer);
        if(e.timer<=0){
            int f=e.facing;
            if(e.attackPattern==Imitate&&teeth==3){
                e.phase=3;e.actionTime=0;e.vx=0;e.timer=e.seam=1.32f;
                g.burst(e.x,e.y-19,0x6ef0d1,8);g.sound(17,.46f);return;
            }
            if(e.attackPattern==Imitate&&bell::copyBreak(g,e))return;
            e.phase=2;e.actionTime=e.timer=.39f;
            switch(e.attackPattern){
            case Imitate:bell::copyFire(g,e);break;
            case Cut:
                if(d<87&&std::abs(dy)<48&&dx*f>-12)g.damagePlayer(18,e.x);
                fire(e.x,e.y-19,f*150.f,0,8,.64f,5);break;
            case Rising:
                e.vy=-258;for(int j=-2;j<=2;j++)fire(e.x,e.y-26,j*82.f,-184.f,10,2,4,202);
                e.timer=.76f;break;
            case Stomp:e.vy=-259;e.timer=.97f;break;
            case Volley:aimed(e.enraged?7:5,.23f,166,11);break;
            case Spiral:radial(g.time*.37f,11,121.f,11);e.timer=1.15f;break;
            case Funnel:
                for(int j=-3;j<=3;j++)if(j!=0)fire(e.aimX+j*49,e.aimY-140,-j*25.f,120,12,1.7f);
                break;
            case Snipe:aimed(1,0,396,18);break;
            case Reap:e.vx=-f*124.f;aimed(3,.31f,98,10);e.timer=.62f;break;
            case Leap:e.vx=std::clamp((e.aimX-e.x)*1.32f,-258.f,258.f);e.vy=-258;e.timer=.92f;break;
            case Sweep:e.vx=f*128.f;e.timer=.73f;
                for(int j=1;j<=3;j++){fire(e.x,e.y-j*9,f*(80.f+30*j),0,10,1.85f);}break;
            case VolleyHigh:
                for(int j=-3;j<=3;j++)fire(e.x,e.y-32,std::clamp((e.aimX-e.x)*.69f+j*46,-250.f,250.f),-209,9,2.2f,4,273);
                break;
            case Mines:
                for(int j=-2;j<=2;j++)fire(e.aimX+69*j,e.aimY-12,0,-4,11,2.7f,8);
                break;
            case Feint:e.vx=-f*186.f;e.vy=-127;e.timer=.78f;break;
            case Rush:e.vx=330.f*f;e.timer=.65f;break;
            case Cross:
                for(int q:{-1,1})for(int h:{12,61})
                    fire(e.aimX+218*q,e.aimY-h,-q*152.f,0,11,2.4f);
                break;
            case Halo:radial(.1f,14,131,10);e.timer=.83f;break;
            case Hunt:e.vx=f*236.f;e.vy=-165;e.timer=1.2f;break;
            case Furnace:
                for(int i=0;i<7;i++)fire(e.x+i*42*f,e.y-9,0,-110,12,1.23f,7);
                break;
            }
            e.actionTime=e.timer;
        }
    }else if(e.phase==2){
        float old=e.timer;e.timer-=dt;
        auto past=[&](float t){return old>t&&e.timer<=t;};
        switch(e.attackPattern){
        case Stomp: case Leap:
            if(e.grounded&&e.timer<.56f){
                g.shake=5;
                for(int i:{-1,1})fire(e.x,e.y-7,i*221.f,0,13,1.9f,6);
                e.timer=0;
            }break;
        case Feint:if(past(.44f))e.vx=e.facing*319.f;break;
        case Hunt:if(past(.64f)){e.facing=p.x<e.x?-1:1;e.vx=e.facing*254.f;e.vy=-159.f;}break;
        case Spiral:if(past(.75f)||past(.35f))radial(e.timer*3.f,9,118,8);break;
        case Halo:if(past(.32f))radial(.37f,12,156,10);break;
        case Reap:if(past(.37f)){e.vx=0;aimed(3,.17f,187,9);}break;
        default:break;
        }
        if(e.timer<=0){e.phase=3;e.timer=.63f+float(ch%3)*.075f+(bell::examined(g,ch)?.34f:0);e.vx=0;}
    }else{
        e.vx=0;e.timer-=dt;
        if(e.timer<=0){e.phase=0;e.attackCd=.45f/pace;}
    }
    e.vy=std::min(370.f,e.vy+dt*710);
    g.moveEnemy(e,e.vx*dt,e.vy*dt);
    if(e.x<e.homeX-437||e.x>e.homeX+437){
        e.x=std::clamp(e.x,e.homeX-437,e.homeX+437);e.vx=0;
    }
    if(overlaps(p.rect(),e.rect())&&e.phase!=3)g.damagePlayer(e.phase==2?14.f:7.f,e.x);
}
} // namespace sf::city
