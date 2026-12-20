#include "game.h"
#include <algorithm>
#include <cmath>
namespace sf::wild {
namespace {
constexpr FieldNotes catalogue[]={
#include "field_notes.inc"
};
static_assert(std::size(catalogue)==entries);
uint32_t mixSeed(uint32_t x){
    x^=x>>17;x*=0x47c24519;x^=x>>14;x*=0x8fe61e29;return x^(x>>16);
}
uint64_t bit(int n){return uint64_t(1)<<n;}
bool airy(int type){return type==Owl||type==Ray||type==Kite||type==Shroud;}
}
#include "tether.inc"
int index(const Enemy&e){
    return e.kind>=10?ordinary+e.kind-10:e.breed>=0?9+e.breed:e.kind;
}
const FieldNotes& notes(int k){return catalogue[std::clamp(k,0,entries-1)];}
void assign(Game&g,Enemy&e){
    if(e.kind>=10||e.id<0)return;
    if(wake::active(g)&&e.id>=wake::firstFoe&&e.id<wake::firstFoe+12){
        e.breed=wake::habit(g.save.funerals.current,e.id-wake::firstFoe);return;
    }
    bool city=city::isActive(g);
    int ch=city?g.save.city.current/city::casesPerDistrict:0;
    unsigned a=mixSeed(g.save.seed+e.id*1061u+(city?g.save.city.current*421u:g.roomId*223u));
    // Keep the old id for encounter persistence. Winged forms only take the
    // place of winged spawns. A required target cannot retreat into the sky.
    bool wing=e.kind==2||e.kind==7;
    bool native=city&&((e.id-city::firstEnemy)%8==1||(e.id-city::firstEnemy)%8==7);
    if(!native&&a%9>=4)return;
    if(wing)e.breed=(a>>6)%3==0?(g.spirit?Shroud:Kite):ch==3?Owl:ch==6?Ray:(a>>9)%2?Owl:Ray;
    else{
        static constexpr int habits[]={Leech,Shell,Bloom,Puppet,Banner,Salamander,Leech,Sexton,Hart,Fox,Usurer,Puppet};
        static constexpr int mainland[]={Leech,Banner,Shell,Sexton,Bloom,Puppet,Hart,Usurer,Fox,Salamander,Bloom,Sexton,Shell};
        int local=city?habits[ch]:mainland[std::clamp(g.regionAt(e.x),0,12)];
        if((city?(ch==1||ch==5||ch==10):(g.regionAt(e.x)==1||g.regionAt(e.x)==2))&&(a&2))local=Railjaw;
        int wanderer=int((a>>11)%species);
        e.breed=native||a%3||airy(wanderer)?local:wanderer;
    }
    // Distinct combat roles share the physical spawn envelope and use their
    // own damage modifiers, even when replacing a former shield bearer.
    e.attackCd=.68f+float((a>>7)%83)*.009f;
    // Named quarry and gatekeepers never disappear behind a different skin.
    if(((a>>22)%4!=0||e.breed>=Railjaw)&&!city::marked(g,e.id)){
        e.tethered=true;
        const auto& knot=pairAt(thread(e.breed));
        e.breed=g.spirit?knot.echo:knot.living;
    }
}
void sight(Game&g,const Enemy&e){
    if(e.id<0||e.dead||std::abs(e.x-g.player.x)>386||std::abs(e.y-g.player.y)>188)return;
    int n=index(e);
    if(n<0||n>=entries||(g.save.sighted&bit(n)))return;
    g.save.sighted|=bit(n);g.progressDirty=true;
    g.logbook.newest=n;g.logbook.announce=3.2f;
}
void trophy(Game&g,const Enemy&e){
    if(e.id<0)return;
    int n=index(e);if(n<0||n>=entries)return;
    bool first=!(g.save.vanquished&bit(n));
    g.save.sighted|=bit(n);g.save.vanquished|=bit(n);
    auto seed=mixSeed(unsigned(e.id)*7717u+g.save.seed+unsigned(g.save.city.current)*131u);
    // One guaranteed sample when the player first identifies a species.
    if(e.kind<10&&(first||seed%4==0)){
        pack::give(g,notes(n).drop,1,false);
        g.floatTexts.push_back({e.x,e.y-49,1.15f,pack::name(g,pack::Group::Goods,notes(n).drop)+" +1",0xf4c788});
    }
}
bool menu(Game&g,const Input&in){
    auto& b=g.logbook;
    if(b.announce>0)b.announce=std::max(0.f,b.announce-g.dt);
    if(g.mode!=Mode::Playing||g.route.panel!=city::Panel::None||g.kit.open)return false;
    auto hit=[&](int x,int y,int w,int h){return in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;};
    auto catalog=[&](){
        int k=b.newest;
        float distance=430;
        for(auto& e:g.enemies)if(!e.dead&&e.id>=0&&(g.save.sighted&bit(index(e)))){
            float d=std::hypot(e.x-g.player.x,e.y-g.player.y);
            if(d<distance){distance=d;k=index(e);}
        }
        return std::clamp(k,0,entries-1);
    };
    if(!b.open){
        if(!in.fieldPressed&&!(in.mousePressed&&hit(5,62,b.announce>0?197:56,18)))return false;
        b.open=true;b.threadPage=false;b.selected=catalog();b.announce=0;
        g.attackBuffer=g.jumpBuffer=0;g.sound(11,.55f);return true;
    }
    if(in.fieldPressed||in.escPressed||in.rightMousePressed||(in.mousePressed&&hit(577,31,24,26))){
        b.open=false;g.sound(11,.55f);return true;
    }
    const int previous=b.selected;
    if((in.harvestPressed||(in.mousePressed&&hit(322,286,257,27)))&&
        previous>=9&&previous<ordinary&&(g.save.sighted&bit(previous))){
        b.threadPage=!b.threadPage;g.sound(11,.44f);return true;
    }
    int dx=int(in.rightPressed)-int(in.leftPressed),dy=int(in.downPressed)-int(in.upPressed);
    int turn=(in.codexPressed||in.shiftPressed)?12:0;
    b.selected=(b.selected+entries+dx+8*dy+turn)%entries;
    if(in.mouseMoved||in.mousePressed){
        for(int i=0;i<entries;i++)if(hit(54+i%8*32,74+i/8*31,30,29))b.selected=i;
    }
    if(in.mousePressed&&hit(55,297,119,20))b.selected=(b.selected+entries-1)%entries;
    if(in.mousePressed&&hit(183,297,119,20))b.selected=(b.selected+1)%entries;
    if(previous!=b.selected)b.threadPage=false;
    return true;
}
float affinity(const Game&g,const Enemy&e,float dmg,int element){
    if(e.breed==Leech&&!g.spirit)dmg*=1.3f;
    if(e.breed==Shell&&element<0)dmg*=e.phase==3?1.65f:e.phase==1||e.phase==2?.5f:1;
    if(e.breed==Banner&&!g.spirit&&element<0&&e.phase!=3&&(g.player.x-e.x)*e.facing>0)dmg*=.6f;
    if(e.breed==Salamander&&element==2)dmg*=1.8f;
    if(e.breed==Railjaw&&element==2)dmg*=1.6f;
    if(e.breed==Rivet&&element==1)dmg*=1.5f;
    if((e.breed==Shroud||e.breed==Kite)&&element==0)dmg*=1.32f;
    if(e.breed==Bloom&&element==0)dmg*=1.85f;
    if(e.breed==Fox&&g.spirit)dmg*=1.5f;
    if(e.breed==Usurer&&element==1)dmg*=1.5f;
    if(e.breed==Puppet&&g.spirit!=e.rite.spirit&&e.phase)dmg*=1.35f;
    return dmg;
}
void behave(Game& g,Enemy& e,float slow){
    auto& p=g.player;
    const int kind=e.breed,f=e.facing;
    const float dt=g.dt,dx=p.x-e.x,dy=p.y-e.y,dist=std::abs(dx);
    const bool fly=airy(kind);
    constexpr int reach[species]={290,159,263,333,114,155,297,239,198,185,257,241,178,248,313,278};
    constexpr float ready[]={.69f,.61f,.90f,.71f,.68f,.71f,.72f,.91f,.80f,.74f,.72f,.98f,.74f,.93f,.79f,1.07f};
    static_assert(std::size(ready)==species);
    const bool active=dist<353&&std::abs(dy)<(fly?208:133);
    auto spark=[&](float x,float y,float vx,float vy,int element,int power,float life=2,float radius=4,float gravity=0,int special=0){
        g.projectiles.push_back({x,y,vx,vy,life,element,float(power),true,radius,gravity,special});
    };
    auto spit=[&](float angle,float speed,int element,int power,int special=0){
        float t=std::atan2(e.aimY-e.y+4,e.aimX-e.x)+angle;
        spark(e.x,e.y-16,std::cos(t)*speed,std::sin(t)*speed,element,power,2.34f,3.5f,0,special);
    };
    auto finish=[&](){
        e.phase=3;e.timer=kind==Shell?1.24f:kind==Banner?.86f:.56f;
        e.attackCd=1.55f+float(e.id%6)*.09f;e.telegraph=0;e.vx=0;
    };
    if(e.phase==0){
        if(active&&e.attackCd<=0&&dist<reach[kind]){
            e.phase=1;e.telegraph=e.timer=ready[kind];e.vx=e.vy=0;
            e.aimX=p.x;e.aimY=p.y;e.rite.spirit=g.spirit;
            e.patternIndex=(e.patternIndex+1)%3;
        }else if(active){
            bool shooter=kind==Leech||kind==Sexton||kind==Usurer||kind==Puppet||kind==Rivet||kind==Shroud;
            float speed=kind==Fox||kind==Hart||kind==Railjaw?73:kind==Bloom?0:kind==Banner?48:38;
            e.vx=f*speed*slow*(shooter&&dist<89?-.72f:shooter&&dist<148?0.f:1.f);
            if(fly)e.vy=std::clamp((dy-52.f)*1.1f+std::sin(g.time*3+e.id)*23.f,-80.f,80.f);
        }else{
            e.vx=(std::abs(e.x-e.homeX)>58?(e.homeX>e.x?17.f:-17.f):std::sin(g.time+e.id)*13.f);
            if(fly)e.vy=std::clamp(e.homeY-e.y,-40.f,40.f)+std::sin(g.time+e.id)*13.f;
        }
    }else if(e.phase==1){
        e.timer-=dt;e.telegraph=std::max(0.f,e.timer);
        e.vx=kind==Banner?-f*27.f*slow:0;
        if(fly)e.vy=kind==Ray?-34.f:0;
        if(e.timer<=0){
            e.phase=2;e.timer=.68f;
            switch(kind){
            case Railjaw:
                e.vx=f*246.f*slow;e.timer=.87f;break;
            case Rivet:
                spark(e.aimX-f*22,e.aimY-6,0,-205,1,10,1.45f,5,318);
                g.projectiles.back().plane=1+int(g.spirit);e.timer=.95f;break;
            case Kite:
                spit(.17f,168,1,9);spit(-.17f,168,1,9);
                e.vx=f*138.f;e.vy=std::clamp((e.aimY-e.y)*1.46f,-89.f,125.f);
                e.timer=1.08f;break;
            case Shroud:
                for(int v:{-28,6})for(int d:{-1,1}){
                    spark(e.aimX+118*d,e.aimY+v,-d*144.f,0,2,9,1.64f,4);
                    g.projectiles.back().plane=1+int(g.spirit);
                }
                e.vy=-69;e.vx=-57.f*f;e.timer=1.07f;break;
            case Leech:
                spit(0,170,5,8,3);spit(.26f,138,5,8,3);break;
            case Shell:
                e.vx=f*207.f*slow;e.timer=.83f;
                for(int j:{-1,1})spark(e.x+j*9,e.y-6,j*72.f,-58,2,7,1.4f,4,126);
                break;
            case Bloom:
                for(int j=-1;j<=1;j++)
                    spark(e.x,e.y-23,std::clamp((e.aimX-e.x)*.93f+j*45,-219.f,219.f),-147,3,7,2.1f,4,296,4);
                e.timer=.7f;break;
            case Owl:
                spit(-.07f,220,1,8);e.vx=-f*81;e.vy=33;e.timer=.82f;break;
            case Banner:
                e.vx=f*232.f*slow;e.timer=.48f;break;
            case Salamander:
                e.vy=-206;e.vx=std::clamp((e.aimX-e.x)*1.66f,-196.f,196.f);e.timer=.90f;break;
            case Ray:{
                float angle=std::atan2(e.aimY-e.y-7,e.aimX-e.x);
                e.vx=std::cos(angle)*252*slow;e.vy=std::sin(angle)*252*slow;e.timer=1.13f;break;}
            case Sexton:{
                Enemy* ally=nullptr;
                for(auto& other:g.enemies)if(&other!=&e&&!other.dead&&other.kind<10&&other.hp<other.maxHp*.85f&&
                    std::hypot(other.x-e.x,other.y-e.y)<174){ally=&other;break;}
                if(ally){
                    ally->hp=std::min(ally->maxHp,ally->hp+17);
                    for(int i=0;i<11;i++)g.burst(e.x+(ally->x-e.x)*i/11,e.y-13+(ally->y-e.y)*i/11,0x7cf7bd,1);
                }else{
                    for(int j:{-1,1})spark(e.aimX+72*j,e.aimY-77,-45.f*j,46.f,4,8,2,5,37);
                }
                break;}
            case Hart:e.vx=f*244.f*slow;e.timer=1.31f;break;
            case Fox:{
                float goal=e.aimX+f*38.f;
                if(!g.spirit&&std::abs(goal-e.homeX)<274){
                    Rect d=e.rect();d.x=goal-d.w/2;d.y=e.aimY-d.h;
                    if(!g.blocked(d)&&g.solidAt(goal,e.aimY+5)){
                        g.burst(e.x,e.y-7,0xaea6ed,9);e.x=goal;e.y=e.aimY;
                        g.burst(e.x,e.y-7,0xaea6ed,9);e.facing=-f;
                    }
                    e.vx=e.facing*115;
                }else{e.vx=0;e.timer=.23f;}
                break;}
            case Usurer:
                for(int n=-1;n<=1;n++)spit(n*.29f,180,1,7,5);
                break;
            case Puppet:{
                bool crossed=g.spirit!=e.rite.spirit;
                for(int d:{-1,1}){
                    float u=e.aimX+d*99,v=e.aimY-(crossed?68.f:14.f);
                    spark(u,v,-d*108.f,0,5,9,1.81f,5);
                }
                break;}
            }
            e.actionTime=e.timer;
        }
    }else if(e.phase==2){
        float old=e.timer;e.timer-=dt;
        auto trigger=[&](float a){return old>a&&e.timer<=a;};
        if(kind==Hart){
            if(trigger(.82f))e.vx=0;
            if(trigger(.51f)){e.facing=dx<0?-1:1;e.vx=e.facing*209.f*slow;e.vy=-96;}
        }
        if(kind==Railjaw&&trigger(.35f)){
            e.vx=-f*48.f;spark(e.x,e.y-9,-f*118.f,-109,0,9,1.8f,4,238);
            g.burst(e.x,e.y-7,0xfdae67,6);
        }
        if(kind==Rivet&&trigger(.55f)){
            spark(e.aimX+f*22,e.aimY-6,0,-205,1,10,1.45f,5,318);
            g.projectiles.back().plane=1+int(g.spirit);
        }
        if(kind==Kite&&trigger(.43f)){e.vy=-138;e.vx*=.35f;}
        if(kind==Shroud&&trigger(.62f))e.vy=81;
        if(kind==Ray&&trigger(.59f)){e.vx*=.47f;e.vy=-148.f;spit(.07f,107,2,8);}
        if(kind==Owl&&trigger(.48f))spit(.07f,216,1,8);
        if(kind==Leech&&trigger(.38f))spit(-.19f,137,5,8,3);
        if(kind==Salamander&&e.grounded&&e.timer<.60f){
            for(int d=-1;d<=1;d++)spark(e.x+23*d,e.y-7,0,-11,0,8,1.08f,6);
            e.timer=0;
        }
        if(kind==Banner&&trigger(.24f)&&dist<62&&dx*f>=-8&&std::abs(dy)<32)g.damagePlayer(13,e.x);
        if(e.timer<=0)finish();
    }else{
        e.timer-=dt;e.vx*=.68f;
        if(fly)e.vy*=.84f;
        if(e.timer<=0)e.phase=0;
    }
    if((e.x-e.homeX)*e.vx>0&&std::abs(e.x-e.homeX)>271)e.vx=0;
    if(fly){
        auto b=e.rect();b.x+=e.vx*dt;
        if(!g.blocked(b))e.x+=e.vx*dt;
        b=e.rect();b.y+=e.vy*dt;
        if(!g.blocked(b))e.y+=e.vy*dt;
    }else{
        if(e.grounded&&std::abs(e.vx)>1){
            int x=int((e.x+(e.vx>0?12:-12))/16);
            bool ground=false;
            for(int ty=int(e.y/16);ty<=int((e.y+20)/16);++ty){
                auto k=g.room().at(x,ty);
                if(g.tileSolid(k,g.spirit)||k==TileKind::Platform||k==TileKind::Water)ground=true;
            }
            if(!ground)e.vx=0;
        }
        e.vy=std::min(e.vy+700*dt,330.f);g.moveEnemy(e,e.vx*dt,e.vy*dt);
    }
    if(e.phase==2&&(kind==Shell||kind==Hart||kind==Banner||kind==Ray||kind==Salamander||kind==Fox)&&
        overlaps(e.rect(),p.rect()))g.damagePlayer(kind==Ray?9:11,e.x);
}
} // namespace sf::wild
