// Exercise the shipping renderer at native resolution. Keep the world clock
// fixed while changing one performance track, so water, fire and camera
// movement cannot accidentally make a missing gesture pass.
#include "test_saves.h"
#include "render.h"
#include "street.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>

namespace {
using namespace sf;
using Pixels=std::vector<uint32_t>;
constexpr float tick=1.f/60.f;
void require(bool ok,const std::string& what){
    if(!ok)throw std::runtime_error(what);
}
Pixels clip(const Renderer& r,int x,int y,int w,int h){
    Pixels out;
    require(x>=0&&y>=0&&x+w<=r.width&&y+h<=r.height,"invalid review window");
    for(int v=0;v<h;v++){
        auto start=r.pixels.begin()+(y+v)*r.width+x;
        out.insert(out.end(),start,start+w);
    }
    return out;
}
std::size_t palette(const Pixels& p){
    return std::set<uint32_t>(p.begin(),p.end()).size();
}
void weapons(Game& g){
    Renderer stage(256,110);
    int samples=0;
    for(bool spirit:{false,true})for(bool quiet:{false,true})for(int dir:{-1,1}){
        g.spirit=spirit;g.reducedMotion=quiet;
        std::set<Pixels> idle;
        for(int i=0;i<pack::weaponCount;i++){
            g.kit={};g.actorMotion={};g.enemies.clear();g.projectiles.clear();g.attackBuffer=0;
            auto& p=g.player;
            p=Player{};p.x=128;p.y=448;p.facing=dir;p.grounded=true;p.weapon=Weapon(i);
            auto draw=[&](){
                stage.clear(0x112733);
                stage.playerSprite(128,89,p.body,p.facing,1.3f,false,spirit,&g);
                return stage.pixels;
            };
            auto before=draw();idle.insert(before);
            Input key{};key.attack=key.attackPressed=true;key.up=i%2==0;
            g.updatePlayer(key);
            auto& m=g.actorMotion;
            auto context=" weapon "+std::to_string(i)+" facing "+std::to_string(dir);
            require(p.attackAnim>0&&m.weapon==p.weapon&&m.swing==p.attackAnim,"missed strike"+context);
            require(m.aim==(key.up?-1:0),"wrong aim"+context);
            const float delay=p.attackCd;
            const int combo=m.combo;
            auto impact=draw();
            require(impact!=before,"no contact pose"+context);
            require(p.attackCd==delay&&m.combo==combo&&p.attackAnim==m.swing,"drawing changed combat"+context);
            require(impact==draw(),"same frame redraw changed pose"+context);
            require(palette(clip(stage,112,42,32,24))>=12,"face lost its detail"+context);
            p.attackAnim=m.swing*.34f;
            auto recover=draw();
            require(recover!=impact&&recover!=before,"missing follow-through"+context);
            p.weapon=Weapon((i+1)%pack::weaponCount);
            require(recover==draw(),"active strike switched tools"+context);
            ++samples;
        }
        require(idle.size()==pack::weaponCount,"two weapons have indistinguishable idle poses");
    }
    g.enterRoom(0,128,448);
    require(g.actorMotion.swing==0&&g.actorMotion.hit==0&&g.actorMotion.cast==0,"pose carried between rooms");
    std::cout<<samples<<" strike sequences, both realms, both facings, motion settings and equipment swap\n";
}
void movement(Game& g){
    g.enterRoom(0,128,448);g.spirit=false;g.reducedMotion=false;
    g.player.grounded=true;g.dt=tick;
    auto& m=g.actorMotion;auto& p=g.player;
    float distance=0;
    for(int i=0;i<25;i++){
        float old=p.x;
        Input step{};step.right=true;g.updatePlayer(step);
        if(p.grounded&&!p.inWater)distance+=std::abs(p.x-old);
    }
    require(distance>20&&std::abs(std::fmod(distance,44.f)-m.stride)<.01f,"steps detached from travel");
    Input jump{};jump.jumpPressed=jump.jump=true;g.updatePlayer(jump);
    require(!p.grounded,"jump did not begin");
    for(int i=0;i<110&&!p.grounded;i++)g.updatePlayer({});
    require(p.grounded&&m.land>0,"no landing pose");
    Input soul{};soul.castPressed=soul.up=true;p.energy=p.maxEnergy;
    g.updatePlayer(soul);
    require(m.cast>0&&m.channel==-1,"upward cast missing");
    p.invuln=0;g.damagePlayer(4,p.x-20);
    require(m.hit>0,"no hit reaction");
    for(int i=0;i<36;i++)g.updatePlayer({});
    require(m.hit==0&&m.land==0&&m.cast==0,"pose timer did not settle");
    std::cout<<"Distance, jump, landing, spell, injury and recovery\n";
}
void camera(Game& g,Renderer& r){
    g.enterRoom(0,128,448);g.mode=Mode::Playing;g.investigation={};g.crossing={};
    g.flash=0;g.time=2;g.frameCount=1;
    auto frame=[&](bool shake,float impulse){
        g.screenShake=shake;g.shake=impulse;
        r.render(g);return clip(r,90,110,670,306);
    };
    for(bool quiet:{false,true}){
        g.reducedMotion=quiet;
        auto still=frame(true,0);
        require(still==frame(false,9),"shake leaked into a still frame");
        require(still!=frame(true,9),"camera choice was overridden by animation detail");
    }
    g.shake=0;g.reducedMotion=false;
    std::cout<<"Independent camera and animation settings at native resolution\n";
}
void interviews(Game& g,Renderer& r){
    g.enterRoom(0,128,448);g.mode=Mode::Dialogue;g.investigation={};g.crossing={};
    g.time=2.f;g.dialogueNode=0;g.selected=0;g.flash=0;g.roomBanner=0;
    int conversations=0;
    for(int id=0;id<8;id++)for(bool shadow:{false,true}){
        g.spirit=shadow;g.npcId=id+8*(shadow!=veil::shade(id));
        std::string who=" portrait "+std::to_string(g.npcId);
        auto at=[&](float age){
            g.dialogueAge=age;r.render(g);
            return clip(r,83,203,124,155);
        };
        g.reducedMotion=false;
        auto still=at(.02f);
        require(palette(still)>20,"blank"+who);
        bool relic=g.npcId>=8&&(id==3||id==6||id==7);
        if(!relic){
            require(still!=at(.81f),"no response in"+who);
            ++conversations;
        }
        require(at(81)==at(87),"reply failed to end in"+who);
        g.reducedMotion=true;
        require(at(.02f)==at(1.22f),"motion setting ignored in"+who);
    }
    std::cout<<conversations<<" responding characters, three objects, quiet poses and end of line\n";
}
void kitchen(Game& g,Renderer& r){
    g.mode=Mode::Playing;g.reducedMotion=false;g.spirit=false;
    auto& home=g.save.bell.home;
    home.cut=harbor::length(harbor::Launch)-1;
    std::set<Pixels> rooms;
    std::set<std::string> zh,en;
    for(int i=0;i<3;i++){
        home.corner=i;
        harbor::play(g,harbor::Launch,false);
        require(harbor::current(g).lens==harbor::Lens::Place,"expected evening at home");
        g.language=Language::Chinese;zh.insert(harbor::line(g));
        g.language=Language::English;en.insert(harbor::line(g));
        auto at=[&](float age){
            g.investigation.age=age;r.render(g);
            return clip(r,135,112,369,213);
        };
        rooms.insert(at(2.04f));
        require(at(1.13f)!=at(4.53f),"frozen supper");
        at(5.02f);auto cup=clip(r,527,182,85,74);
        at(6.91f);require(cup!=clip(r,527,182,85,74),"cup never picked up");
    }
    require(rooms.size()==3&&zh.size()==3&&en.size()==3,"lost a kitchen callback");
    // Both burns must occur at the same spot. A separate clock controls
    // the small steam highlights, so compare only the bead and fingertip.
    home.cut=harbor::kitchen-2;
    harbor::play(g,harbor::Pier,false);
    auto finger=[&](float age){
        g.investigation.age=age;r.render(g);return clip(r,326,187,59,67);
    };
    require(finger(1.33f)==finger(4.70f),"the repeated drop moved");
    require(finger(1.33f)!=finger(1.6f),"hand did not flinch");
    std::cout<<"All three supper callbacks in both languages and the two tea drops\n";
}
void pier(Game& g,Renderer& r){
    g.mode=Mode::Playing;g.spirit=false;g.save.bell.home.cut=2;
    harbor::play(g,harbor::Pier,false);
    require(g.investigation.scene==2,"wrong reunion frame");
    auto faces=[&](float age){
        g.investigation.age=age;r.render(g);
        return std::make_pair(clip(r,247,91,162,167),clip(r,542,79,158,168));
    };
    g.reducedMotion=false;
    auto early=faces(.05f),late=faces(2.1f);
    for(auto* face:{&early.first,&early.second,&late.first,&late.second})
        require(palette(*face)>28,"actor missing from reunion");
    require(early.first!=late.first&&early.second!=late.second,"no dialogue performance");
    g.screenShake=false;
    require(early==faces(.05f)&&late==faces(2.1f),"disabling shake changed the actors' faces");
    g.reducedMotion=true;
    require(faces(.05f)==faces(2.1f),"reduced motion still animates the reunion");
    g.screenShake=true;
    std::cout<<"Reunion close-ups, camera independence, poses and reduced motion\n";
}
}
int main(){
    try{
        sf::checks::SaveSandbox saves;
        Game game;game.newGame();game.dt=tick;
        weapons(game);movement(game);
        Renderer screen;
        camera(game,screen);interviews(game,screen);pier(game,screen);kitchen(game,screen);
    }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
    return 0;
}
