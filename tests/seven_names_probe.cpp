// Run each route from the inside of its entrance using only ordinary input
// edges and Game::update. No pickups, summoned enemies or granted stats.
// Tests both the investigation path and the armoured shortcut.
#include "test_saves.h"
#include "game.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

using namespace sf;
namespace {
using namespace wake;
struct Walker {
    Game g;
    int step=0,id,guards=0,hits=0,shifts=0,damage=0,leaps=0,log=0;
    bool explore,paired;
    Input prev;
    Walker(int i,int route,int debug):id(i),log(debug),explore(route!=0),paired(route==2){
        g.newGame();
        wake::enter(g,id);
    }
    void steer(Input& a,float x){
        auto& p=g.player;
        float d=x-p.x,coast=p.vx*std::abs(p.vx)/(p.grounded?2000.f:1460.f);
        a.right=d>std::max(1.6f,coast);
        a.left=d<std::min(-1.6f,coast);
    }
    const Enemy* priority()const{
        const Enemy* target=nullptr;
        for(auto& e:g.enemies){
            if(e.dead||e.id<firstFoe+9||e.id==firstFoe+11)continue;
            if(!target||std::abs(e.x-g.player.x)<std::abs(target->x-g.player.x))target=&e;
        }
        return target;
    }
    bool use(Input& a,Sign s,bool right=false){
        for(auto& o:g.room().objects)if(o.kind==ObjectKind::Vigil&&o.targetRoom==int(s)){
            if(right&&o.x<16*mouth(id))continue;
            auto& p=g.player;
            if(g.nearObject>=0&& &g.room().objects[g.nearObject]==&o&&std::abs(o.x-p.x)<21){
                a.interactPressed=true;
                return true;
            }
            steer(a,o.x);
            if(std::abs(p.x-o.x)<18&&p.y<o.y-32&&p.grounded){
                a.down=true;a.jumpPressed=true;
            }
            return false;
        }
        return false;
    }
    void go(Input&a){
        auto& p=g.player;
        auto& m=g.save.funerals;
        if(g.mode==Mode::Dead){
            a.enterPressed=true;
            if(m.rest&mark(id))step=5;
            else if(!(m.found&mark(id)))step=0;
            else step=4;
            return;
        }
        if(g.vigil.page!=Page::None){
            if(g.vigil.page==Page::Riddle&&g.vigil.selection!=tale(id).correct)a.downPressed=true;
            else a.enterPressed=true;
            return;
        }
        bool hunt=false;
        if(!explore&&step<5)step=5;
        bool below=p.y>=vault(id)*16-69;
        if(step==0){
            if(m.spoken&mark(id))step=1;
            else if(!g.spirit){a.shiftPressed=g.worldCooldown<=0;return;}
            else use(a,Sign::Witness);
        }else if(step==1){
            if(below)step=2;
            else if(g.spirit){a.shiftPressed=g.worldCooldown<=0;return;}
            else use(a,Sign::Hatch);
        }else if(step==2){
            if(m.found&mark(id))step=3;
            else use(a,Sign::Trace);
        }else if(step==3&&paired&&!together(m,id)){
            if(!g.spirit&&!g.vigil.braced)a.shiftPressed=g.worldCooldown<=0;
            else{
                int col=wake::socket(id,finished(m,id),g.spirit);
                steer(a,col*16+8);
                if(g.spirit&&g.worldCooldown<=0&&atop(g,col))a.shiftPressed=true;
            }
        }else if(step==3){
            if(!below&&std::abs(p.x-(mouth(id)*16+8))<20&&p.y<=road(id,mouth(id))*16+8)step=4;
            else use(a,Sign::Rope,true);
        }else if(step==4){
            if(m.solved&mark(id))step=5;
            else use(a,Sign::Offering);
        }else if(step==5){
            if(!waiting(g)){
                if(use(a,Sign::Refuge))step=6;
            }else hunt=true;
        }else if(step==6){
            if(m.fallen[id]&rulerBit)step=7;
            else hunt=true;
        }else if(step==7){
            if(m.farewell&mark(id))step=8;
            else use(a,Sign::Survivor);
        }else use(a,Sign::Egress);
        if(a.interactPressed)return;
        auto markFoe=priority();
        if(hunt&&markFoe){
            float gap=markFoe->x-p.x;
            if(std::abs(gap)>28||gap*p.facing<0)steer(a,markFoe->x);
            if(std::abs(gap)<3&&gap*p.facing<0){a.left=gap<0;a.right=gap>0;}
            if(std::abs(gap)<40&&p.y-markFoe->y>=25&&p.grounded)a.jumpPressed=a.jump=true;
            if(std::abs(gap)<43&&p.y<markFoe->y-44&&p.grounded){
                if(g.room().at(int(p.x/16),int((p.y+1)/16))==TileKind::Platform){
                    a.jumpPressed=a.down=true;
                }else if(g.worldCooldown<=0)a.shiftPressed=true;
            }
        }
        if((a.left||a.right)&&std::abs(p.vx)<.05f&&p.grounded&&
            ((a.left&&prev.left)||(a.right&&prev.right)))a.jumpPressed=a.jump=true;
        if(p.vy<0&&prev.jump)a.jump=true;
        a.healPressed=p.hp<56&&p.flasks>0;
        const Enemy* danger=nullptr;
        for(auto& e:g.enemies)if(!e.dead&&std::abs(e.x-p.x)<190&&std::abs(e.y-p.y)<59&&
            (!danger||std::abs(e.x-p.x)<std::abs(danger->x-p.x)))danger=&e;
        if(danger){
            float d=danger->x-p.x;
            a.attackPressed=std::abs(d)<51&&p.attackCd<.07f;
            a.castPressed=p.energy>=21&&p.castCd<=0&&d*p.facing>=-6&&std::abs(danger->y-p.y)<26;
            if(danger->kind>=firstBoss){
                if(p.grounded&&danger->phase==1&&danger->telegraph>0&&danger->telegraph<.20f&&std::abs(d)<125)a.jumpPressed=a.jump=true;
                if(danger->rite.active&&danger->rite.elapsed<1.18f&&std::abs(p.x-danger->rite.seal)<62){
                    if(danger->rite.spirit!=g.spirit)a.shiftPressed=g.worldCooldown<=0;
                    else a.attackPressed=true;
                }
            }
        }
    }
    bool run(){
        for(int i=0;i<18000&&g.save.deaths<4;i++){
            Input a;
            go(a);
            auto pulse=[](bool& k,bool before){k=k&&!before;};
            pulse(a.enterPressed,prev.enterPressed);pulse(a.attackPressed,prev.attackPressed);
            pulse(a.castPressed,prev.castPressed);pulse(a.shiftPressed,prev.shiftPressed);
            pulse(a.healPressed,prev.healPressed);pulse(a.jumpPressed,prev.jumpPressed);
            pulse(a.interactPressed,prev.interactPressed);pulse(a.downPressed,prev.downPressed);
            ++hits;shifts+=a.shiftPressed;leaps+=a.jumpPressed;
            float hp=g.player.hp;
            g.update(1.f/60,a);prev=a;
            if(g.player.hp<hp)damage+=int(hp-g.player.hp);
            if(log&&i%log==0)status("TRACE");
            if(!wake::active(g)){
                const auto& m=g.save.funerals;
                const auto& path=wake::path(id);
                if(g.roomId!=path.from||std::abs(g.player.x-path.exitColumn*16-8)>31||
                   (m.fallen[id]&(sentries|rulerBit))!=(sentries|rulerBit)||
                   !(m.farewell&mark(id))||m.equipped!=id||
                   (explore&&!(m.spoken&m.found&m.solved&mark(id)))||
                   together(m,id)!=paired||
                   (!explore&&(m.solved&mark(id)))||g.blocked(g.player.rect()))break;
                status("PASS");
                return true;
            }
        }
        status("FAIL");return false;
    }
    void status(const char* tag){
        auto& p=g.player;
        std::cout<<tag<<" room "<<id<<(paired?" paired":explore?" clues":" rush")<<" stage "<<step<<" "<<hits<<" ticks, "<<shifts
                 <<" Q, "<<leaps<<" jumps, "<<damage<<" damage, "<<g.save.deaths<<" deaths";
        if(wake::active(g)){
            std::cout<<" at "<<int(p.x)<<","<<int(p.y)<<" hp "<<int(p.hp)<<" mode "<<int(g.mode)<<" near "<<g.nearObject;
            if(step==3)std::cout<<" pairs "<<finished(g.save.funerals,id)<<" braced "<<g.vigil.braced<<" spirit "<<g.spirit;
            auto e=priority();if(e)std::cout<<" foe "<<e->id<<":"<<int(e->hp)<<" at "<<int(e->x)<<","<<int(e->y);
        }
        std::cout<<std::endl;
    }
};
}
int main(int argc,char**argv){
    sf::checks::SaveSandbox saves;
    int failed=0;
    for(int i=0;i<wake::count;i++)for(int k:{2,1,0}){
        if(argc>1&&std::atoi(argv[1])!=i)continue;
        if(argc>2&&std::atoi(argv[2])!=k)continue;
        if(!Walker(i,k,argc>3?std::atoi(argv[3]):0).run())++failed;
    }
    return failed?1:0;
}
