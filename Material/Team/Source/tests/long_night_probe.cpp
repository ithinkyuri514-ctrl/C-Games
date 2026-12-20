// End-to-end, headless gamepad pilot. No renderer, animation or wall-clock
// sleeps. Uses ordinary input edges and the real update at 60 Hz. It can read
// the environment, current objectives and puzzle hints. It cannot warp a body,
// edit a checkpoint, set a victory flag, supply an item or change combat stats.
#include "test_saves.h"
#include "game.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <string>
using namespace sf;
using namespace sf::city;
namespace {
struct Pilot {
    Game g;
    unsigned long long frames=0,walking=0,battle=0,machines=0,dialogue=0,climb=0,back=0;
    double route=0;
    int press=0,jumps=0,switches=0,moves=0,turns=0,town=0;
    int prevStamp=-1,lastEvent=0;
    int maxCases=caseCount;
    int pageStart=0,quiet=0;
    Input previous;
    float target=0,goalY=0;
    int active=-1,stairPhase=0,structure=-1;
    bool burstRun=false,investigate=false;
    int signatures=0,impressions=0;
    // Optional cross-realm playthrough. No status flags or positioning are
    // injected. Speak at the first chair of each ward, collect the testimony
    // and compare the visible marks from the case summary.
    bool readCase(Input& in,Panel panel){
        int page=g.save.city.current,ward=page/casesPerDistrict;
        switch(panel){
        case Panel::Talk:
            if(!(g.save.funerals.witnessed&(1<<ward)))in.shiftPressed=true;
            else in.escPressed=true;
            return true;
        case Panel::Verify:
            if(g.route.selection==testimony(ward).answer)in.enterPressed=true;
            else in.downPressed=true;
            return true;
        case Panel::Signed:in.escPressed=true;return true;
        case Panel::Memory:
            if(traced(g,page))return false;
            in.healPressed=true;return true;
        case Panel::Lightbox:{
            auto& b=g.route.plate;
            if(traced(g,page))in.healPressed=true;
            else if(!b.compared)in.shiftPressed=true;
            else if(glyph(g,page,b.focus,false)==glyph(g,page,b.focus,true))in.enterPressed=true;
            else in.rightPressed=true;
            return true;}
        default:return false;
        }
    }

    void steer(Input& in,float x){
        float d=x-g.player.x,v=g.player.vx;
        float decel=g.player.grounded?2000.f:1460.f;
        float stop=v*std::abs(v)/decel;
        in.right=d>std::max(2.f,stop);
        in.left=d<std::min(-2.f,stop);
    }
    bool closeTo(ObjectKind k,int id=-1)const{
        if(g.nearObject<0||g.nearObject>=int(g.room().objects.size()))return false;
        const auto& o=g.room().objects[g.nearObject];
        return o.kind==k&&(id<0||o.id==id);
    }
    void manual(Input &a){
        auto panel=g.route.panel;
        if(investigate&&readCase(a,panel))return;
        if(g.mode==Mode::Dead){a.enterPressed=true;return;}
        if(g.mode==Mode::Choice){a.numberPressed[0]=true;return;}
        if(g.mode==Mode::Forge){
            if(g.save.upgrades<5&&g.save.shards>=30+20*g.save.upgrades)a.healPressed=true;
            else a.escPressed=true;
            return;
        }
        if(panel==Panel::Device){
            auto& b=g.route.machine;
            if(b.help<0)a.numberPressed[0]=true;
            else a.enterPressed=true;
            return;
        }
        if(panel==Panel::Atlas){a.enterPressed=true;return;}
        if(panel==Panel::Choice||panel==Panel::Accord){
            int option=panel==Panel::Choice?(g.save.city.current/10)%2:
                (g.save.shards<16?1:(g.save.city.current%2));
            if(g.route.selection!=option){a.downPressed=true;return;}
        }
        a.enterPressed=true;
    }

    // Ascend the physical half landings on the left and right of the tower.
    // The controller cannot set even a single player position.
    bool ascend(Input &a,float x,float y){
        auto& p=g.player;
        if(p.y-y<35)return false;
        int u=int(x)/16;
        for(auto& b:g.room().buildings){
            if(u<b.x||u>=b.x+b.width||y>=(b.floor-2)*16||y<(b.floor-b.levels*6)*16)continue;
            if(p.grounded||structure!=b.x){
                stairPhase=std::clamp(int(std::floor((b.floor*16-p.y+3)/48)),0,b.levels*2-1);
                structure=b.x;
            }
            int stage=stairPhase;
            int mid=(stage/2)%2?b.x+b.width-3:b.x+3;
            if(stage%2==1)mid=(stage/2)%2?b.x+b.width-4:b.x+4;
            float aim=mid*16.f;
            if(std::abs(p.x-x)>250||p.x<b.x*16-14||p.x>(b.x+b.width)*16+14)return false;
            steer(a,aim);
            a.jump=true;
            if(p.grounded&&std::abs(aim-p.x)<40)a.jumpPressed=true;
            return true;
        }
        return false;
    }

    void plan(Input& a){
        auto& p=g.player;
        auto& j=g.save.city;
        if(!isActive(g)){
            if(closeTo(ObjectKind::CityDoor))a.interactPressed=true;
            else steer(a,201);
            return;
        }
        if(investigate&&!(g.save.funerals.verified&(1<<(j.current/casesPerDistrict)))){
            if(closeTo(ObjectKind::Witness,0)){
                // The Echo sends us back to the street. Reopen at exactly
                // the same location in Matter after the shift cooldown.
                if(g.spirit&&(g.save.funerals.witnessed&(1<<(j.current/casesPerDistrict))))a.shiftPressed=g.worldCooldown<=0;
                else a.interactPressed=true;
                return;
            }
            for(auto& chair:g.room().objects)if(chair.kind==ObjectKind::Witness&&chair.id==0){
                target=chair.x;goalY=chair.y;steer(a,target);return;
            }
        }
        int stamp=j.current*1000+doneCount(g)*32;
        active=-1;
        for(int i=0;i<siteCount;i++)if(!complete(g,i)){active=i;break;}
        int q=suggested(g,active);
        const auto& site=g.route.sites[std::max(0,active)];
        if(active>=0)stamp+=outstanding(g,active);
        if(stamp!=prevStamp){prevStamp=stamp;lastEvent=int(frames);}
        ObjectKind what=ObjectKind::CaseTask;
        int id=active*16+q;
        int realm=0;
        if(active<0){
            const auto& e=g.room().objects.back();
            what=ObjectKind::CaseExit;target=e.x;goalY=e.y;id=-1;
        }else if(q>=0){
            const auto& t=site.tasks[q];
            target=t.x;goalY=t.y;realm=t.realm;
        }else{target=1e9f;goalY=0;}
        bool hunt=false;
        const Enemy* mark=nullptr;
        for(const auto& e:g.enemies){
            if(e.dead||!marked(g,e.id)||(e.id-firstEnemy)/foesPerSite!=active)continue;
            if(!mark||std::abs(e.x-p.x)<std::abs(mark->x-p.x))mark=&e;
        }
        // An upper patrol can pace directly over a cellar task. Select a
        // floor first or every step across that x makes us reverse in the
        // shaft. Finish an errand on our current floor before changing floors.
        bool takeMark=mark&&(q<0||mark->x<target);
        if(mark&&site.chamber&&q>=0){
            bool belowStreet=mark->x>site.west-40&&mark->x<site.east+40&&std::abs(mark->y-site.deep)<116;
            if(belowStreet!=(q==site.buriedTask))
                takeMark=belowStreet==(active==location(g)&&below(g,active));
        }
        if(takeMark){
            target=mark->x;goalY=mark->y;hunt=true;realm=0;
        }
        if(p.hp<p.maxHp*.64f&&p.flasks>0)a.healPressed=true;
        bool upgrade=g.save.upgrades<5&&g.save.shards>=30+20*g.save.upgrades;
        if(upgrade&&closeTo(ObjectKind::Waystone)){a.interactPressed=true;return;}
        float dist=std::abs(p.x-target);
        int loc=location(g);
        auto& here=g.route.sites[loc];
        bool cave=below(g,loc);
        bool inside=active==loc&&!hunt&&q>=0&&q==here.buriedTask;
        if(!inside&&here.chamber&&active==loc&&mark&&mark->x>here.west-40&&mark->x<here.east+40&&std::abs(mark->y-here.deep)<116&&hunt)inside=true;
        if(inside&&!cave){
            target=float((p.x>(here.west+here.east)*.5f)?here.east:here.west);
            steer(a,target);
            if(std::abs(p.x-target)>40&&p.grounded&&std::abs(p.vx)<.05f){
                a.jumpPressed=a.jump=true;
                if(g.worldCooldown<=0&&g.frameCount%23==0)a.shiftPressed=true;
            }
            if(previous.jump&&p.vy<0)a.jump=true;
            if(std::abs(p.x-target)<14&&p.grounded&&std::abs(p.vx)<48){
                a.down=true;a.jumpPressed=true;
            }
            return;
        }
        if(cave&&(inside||p.dropTime>0)&&p.y<here.deep-54&&std::min(std::abs(p.x-here.west),std::abs(p.x-here.east))<78){
            int x=std::abs(p.x-here.west)<std::abs(p.x-here.east)?here.west:here.east;
            steer(a,float(x));a.down=true;
            if(p.grounded)a.jumpPressed=true;
            return;
        }
        if(cave&&!inside){
            int exit=here.east,lip=here.upperEast;
            bool up=std::abs(p.x-exit)<73;
            if(up){
                if(p.grounded||structure!=-exit){
                    structure=-exit;
                    stairPhase=(int(p.y)-lip-1)/48;
                }
                int side=(stairPhase-1+here.theme+1)%2?1:-1;
                target=float(exit+(stairPhase>0?side*31:0));goalY=float(lip+stairPhase*48);
                steer(a,target);
                a.jump=true;
                a.jumpPressed=p.grounded&&std::abs(p.x-target)<80;
                ++climb;
                if(p.attackCd<=0)a.attackPressed=true;
                return;
            }
            target=float(exit);goalY=float(here.deep);dist=std::abs(p.x-target);hunt=false;realm=0;
        }
        if(!hunt&&closeTo(what,id)&&dist<33){
            if(realm&&realm!=1+int(g.spirit))a.shiftPressed=g.worldCooldown<=0;
            else a.interactPressed=true;
            return;
        }
        if(realm!=0&&realm!=1+int(g.spirit)&&dist<160&&g.worldCooldown<=0)a.shiftPressed=true;
        if(active>=0&&site.trial==Trial::Crypt&&q==2&&p.x<(site.left+(site.right-site.left)/2+6)*16)a.shiftPressed=false;
        if(hunt&&dist<28&&std::abs(goalY-p.y)<18){
            // Stand just inside sword reach, then face the target.
            float gap=target-p.x;
            if(gap*p.facing<0&&std::abs(gap)>2)steer(a,target);
        }else steer(a,target);
        bool stairs=!hunt&&!cave&&ascend(a,target,goalY);
        if(stairs){++climb;}
        if(!stairs&&dist<20&&p.y<goalY-44&&p.grounded){
            if(g.room().at(int(p.x)/16,int(p.y+1)/16)==TileKind::Platform){a.down=true;a.jumpPressed=true;}
        }
        if(!stairs&&!a.down&&(a.left||a.right)&&p.grounded&&std::abs(p.vx)<.05f&&dist>4&&
            ((a.left&&previous.left)||(a.right&&previous.right))){
            a.jumpPressed=true;a.jump=true;
            if(g.worldCooldown<=0&&g.frameCount%43==0)a.shiftPressed=true;
        }
        if(p.inWater&&(a.left||a.right)&&p.grounded){a.jump=true;a.jumpPressed=true;}
        if(p.vy<0&&previous.jump)a.jump=true;
        const Enemy* near=nullptr;
        for(const auto& e:g.enemies)if(!e.dead&&std::abs(e.x-p.x)<239&&std::abs(e.y-p.y)<69){
            if(!near||std::abs(e.x-p.x)<std::abs(near->x-p.x))near=&e;
        }
        if(near){
            battle++;
            float d=near->x-p.x;
            if(!stairs&&hunt&&mark==near&&dist<34&&d*p.facing<0){a.left=d<0;a.right=d>=0;}
            if(std::abs(d)<55&&p.attackCd<=.065f)a.attackPressed=true;
            if(p.castCd<=0&&p.energy>=21&&(d*p.facing>0||std::abs(d)<14)&&std::abs(near->y-p.y)<29)a.castPressed=true;
            if(!stairs&&hunt&&std::abs(d)<40&&near->y<p.y-28&&p.grounded){a.jump=true;a.jumpPressed=true;}
            if(!stairs&&near->kind>=13&&near->telegraph>0&&near->telegraph<.22f&&p.grounded&&!a.jumpPressed){
                a.jump=true;a.jumpPressed=true;
            }
        }else if(burstRun&&!stairs&&dist>187&&p.dashCd<=0&&p.grounded&&p.energy>27){a.dashPressed=true;}
        if(a.left)++back;
    }
    void tick(){
        Input in;
        bool modal=g.route.panel!=Panel::None||g.mode!=Mode::Playing;
        if(modal){
            manual(in);
            if(g.route.panel==Panel::Device)machines++;else dialogue++;
        }else plan(in);
        auto edge=[&](bool& v,bool last){v=v&&!last;};
        edge(in.enterPressed,previous.enterPressed);edge(in.interactPressed,previous.interactPressed);
        edge(in.healPressed,previous.healPressed);edge(in.jumpPressed,previous.jumpPressed);
        edge(in.castPressed,previous.castPressed);edge(in.attackPressed,previous.attackPressed);
        edge(in.shiftPressed,previous.shiftPressed);
        if(investigate){
            edge(in.escPressed,previous.escPressed);
            edge(in.rightPressed,previous.rightPressed);
            edge(in.downPressed,previous.downPressed);
        }
        for(int i=0;i<4;i++)edge(in.numberPressed[i],previous.numberPressed[i]);
        if(in.left||in.right)walking++;
        if(in.interactPressed)press++;
        if(in.jumpPressed)jumps++;
        if(in.shiftPressed)switches++;
        if(in.attackPressed||in.castPressed)moves++;
        float before=g.player.x;
        g.update(1.f/60.f,in);
        if(!modal&&std::abs(before-g.player.x)<10)route+=std::abs(before-g.player.x);
        previous=in;
        ++frames;
    }
    void describe(){
        auto& p=g.player;
        auto& j=g.save.city;
        std::cout<<"case="<<j.current<<" site="<<active<<" trial="<<(active<0?-1:int(g.route.sites[active].trial))<<" target="<<target<<","<<goalY<<" at="<<p.x<<","<<p.y<<" velocity="<<p.vx<<","<<p.vy<<" realm="<<g.spirit<<" hp="<<p.hp<<" deaths="<<g.save.deaths<<" mode="<<int(g.mode)<<" panel="<<int(g.route.panel)<<" progress="<<doneCount(g)<<" frames="<<frames<<std::endl;
        if(isActive(g)){auto& here=g.route.sites[location(g)];std::cout<<"well "<<here.west<<" / "<<here.upperWest<<" -> "<<here.east<<" / "<<here.upperEast<<" deep "<<here.deep<<" below "<<below(g,location(g))<<" goal "<<here.buriedTask<<"\n";}
        if(g.nearObject>=0)std::cout<<"near "<<g.room().objects[g.nearObject].label<<" "<<g.room().objects[g.nearObject].id<<std::endl;
        for(const auto& e:g.enemies)if(!e.dead&&std::abs(e.x-p.x)<230)std::cout<<"enemy "<<e.id<<" at "<<e.x<<" "<<e.y<<" health "<<e.hp<<" marked "<<marked(g,e.id)<<"\n";
        int x=int(p.x/16),y=int(p.y/16);
        for(int v=y-11;v<=y+4;v++){
            std::cout<<std::setw(3)<<v<<" ";
            for(int u=x-17;u<=x+17;u++)std::cout<<(u==x&&v==y-1?'@':" #=MS~^O?WKC"[int(g.room().at(u,v))]);
            std::cout<<"\n";
        }
        std::cout<<std::flush;
    }
    int run(unsigned seed){
        // The new-game clock normally seeds both the layout and the combat
        // stream. Reuse the requested seed for both before the first input.
        g.newGame();g.save.seed=seed;g.rng=seed;
        g.language=Language::English;
        int previousCase=-1,previousSite=-1;
        for(;;){
            tick();
            if(g.save.city.current!=previousCase){
                previousCase=g.save.city.current;pageStart=int(frames);
            }
            if(active!=previousSite&&quiet==0){
                std::cout<<"  page "<<previousCase<<" site "<<active<<" tick "<<frames<<" travel "<<int(route)<<" hp "<<g.player.hp<<" deaths "<<g.save.deaths<<std::endl;
                previousSite=active;
            }
            if(int(frames)-lastEvent>7700||int(frames)-pageStart>75000){
                std::cout<<"STOP ";
                describe();
                return 1;
            }
            if(g.route.panel==Panel::Conclusion&&g.save.city.page().complete){
                if(turns!=previousCase+1){
                    turns=previousCase+1;
                    if(investigate){
                        int ward=previousCase/casesPerDistrict;
                        int expected=(2<<ward)-1;
                        if(!traced(g,previousCase)||g.save.funerals.witnessed!=expected||g.save.funerals.verified!=expected){
                            std::cout<<"STOP missing witness or print at page "<<turns<<std::endl;return 1;
                        }
                    }
                    std::cout<<"PASS page="<<turns<<" frames="<<frames<<" elapsed="<<std::fixed<<std::setprecision(2)<<double(frames)/3600<<"min deaths="<<g.save.deaths<<" book="<<g.save.city.solved<<" people="<<g.save.city.freed<<std::endl;
                }
                if(turns>=maxCases)break;
            }
        }
        if(investigate){
            Game loaded;
            loaded.continueGame();
            if(!loaded.journeyActive)return 1;
            for(int i=0;i<turns;i++)impressions+=int(traced(loaded,i));
            for(int i=0;i<districtCount;i++)signatures+=(loaded.save.funerals.verified>>i)&1;
            if(impressions!=turns||signatures!=(turns-1)/casesPerDistrict+1||
               (turns==caseCount&&loaded.save.city.outcome!=4))return 1;
            std::cout<<"RELOADED prints="<<impressions<<" signed="<<signatures<<" outcome="<<int(loaded.save.city.outcome)<<std::endl;
        }
        std::cout<<"COMPLETE cases="<<turns<<" seed="<<seed<<" ticks="<<frames<<" seconds="<<double(frames)/60
            <<" h="<<double(frames)/216000<<" travel_px="<<long(route)<<" direction_held_ticks="<<walking<<" backwards="<<back<<" fighting_nearby_ticks="<<battle<<" climbing_ticks="<<climb
            <<" mechanism_ticks="<<machines<<" menu_ticks="<<dialogue<<" interactions="<<press
            <<" jumps="<<jumps<<" shifts="<<switches<<" attacks="<<moves<<" ending="<<int(g.save.city.outcome)<<std::endl;
        return 0;
    }
};
}
int main(int argc,char**argv){
    unsigned seed=argc>1?unsigned(std::stoul(argv[1])):3468;
    sf::checks::SaveSandbox saves;
    Pilot pilot;
    if(argc>2)pilot.maxCases=std::clamp(std::atoi(argv[2]),1,caseCount);
    if(argc>3)pilot.quiet=std::atoi(argv[3]);
    if(argc>4)pilot.burstRun=std::atoi(argv[4])!=0;
    if(argc>5)pilot.investigate=std::atoi(argv[5])!=0;
    const int result=pilot.run(seed);
    if(result!=0){
        saves.keepForDiagnosis();
        std::cerr<<"Failed route checkpoint: "<<saves.path()<<"\n";
    }
    return result;
}
