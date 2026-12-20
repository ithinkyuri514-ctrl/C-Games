#include "test_saves.h"
#include "game.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

// Optional synthetic balance probe, deliberately outside the required test suite.
// Initial room/save fixtures are permitted. After setup, all combat and locomotion
// occur through Game::update(Input); no damage calls, healing calls, teleports or
// invulnerability changes are made. The bot reads telegraphs and projectile state,
// so its performance must not be described as a human playthrough.
namespace {
using namespace sf;
namespace fs=std::filesystem;
constexpr float Step=1.f/60.f;
struct Result {int boss=0,seed=0,ticks=0,flasksUsed=0,hitsTaken=0,attacks=0,casts=0,dashes=0,jumps=0;float lowestHP=100,lastHP=100,bossRemaining=0;std::string outcome;};
Result run(int bossIndex,int seed,bool campaignBuild=false){
    sf::checks::SaveSandbox saves;
    Game g;g.newGame();
    if(!fs::is_regular_file(saves.path()/"soulforge.sav"))throw std::runtime_error("Save was not created in isolated probe folder");
    g.save=Save{};g.save.seed=uint32_t(seed);g.rng=uint32_t(seed);
    for(int prior=0;prior<bossIndex;prior++)g.save.bosses[prior]=true;
    g.player=Player{};g.player.body=bossIndex==0?Body::Vessel:bossIndex==1?Body::Moth:Body::Revenant;
    g.player.soul=Soul(bossIndex);g.save.bodies[int(g.player.body)]=true;g.save.souls[bossIndex]=true;
    if(campaignBuild){g.save.traits={0,1,2};g.save.upgrades=2;g.save.weapons[1]=true;g.player.weapon=Weapon::Bellglaive;g.applyTraits();g.player.hp=g.player.maxHp;g.player.energy=g.player.maxEnergy;}
    int roomId=bossIndex==0?1:bossIndex==1?3:5;// Use the dry road, which is now contoured rather than fixed at y=448.
    int column=(mainOffset(roomId)+696)/Tile,row=14;
    while(row<32&&g.rooms[0].at(column,row)!=TileKind::Stone)++row;
    if(row==32)throw std::runtime_error("No road under the arena approach");
    g.enterRoom(roomId,696,float(row*Tile));g.mode=Mode::Playing;
    if(g.roomId!=0||g.regionId()!=roomId||std::abs(g.player.x-(mainOffset(roomId)+696))>.1f||g.blocked(g.player.rect()))throw std::runtime_error("Mainland arena entry was blocked or redirected by a seal");
    g.enemies.erase(std::remove_if(g.enemies.begin(),g.enemies.end(),[](const Enemy&e){return e.kind<10;}),g.enemies.end());
    Result result;result.boss=bossIndex;result.seed=seed;result.lowestHP=g.player.hp;result.lastHP=g.player.hp;int jumpHold=0,lastAttack=-100,lastCast=-100,lastDash=-100,lastJump=-100,lastHeal=-100;
    for(int frame=0;frame<120*60;frame++){
        auto bossIt=std::find_if(g.enemies.begin(),g.enemies.end(),[&](const Enemy&e){return e.kind==10+bossIndex;});
        if(bossIt==g.enemies.end())throw std::runtime_error("Boss vanished from combat probe");
        const Enemy& boss=*bossIt;float dx=boss.x-g.player.x,dy=boss.y-g.player.y,dist=std::abs(dx);int direction=dx<0?-1:1;
        if(std::getenv("SOULFORGE_PROBE_TRACE")&&frame%60==0)
            std::cerr<<bossIndex<<" "<<seed<<" "<<frame/60<<" ("<<int(g.player.x)<<","<<int(g.player.y)<<") A"<<g.player.grounded
                     <<" V"<<int(g.player.vy)<<" vs ("<<int(boss.x)<<","<<int(boss.y)<<") HP"<<int(boss.hp)
                     <<" P"<<boss.phase<<" A"<<bell::inArena(g,boss)<<" T"<<int(100*boss.timer)<<"\n";
        Input in;
        // Close to a reliable blade range, leave enough room to avoid body contact.
        float wanted=std::abs(dy)>40?18.f:48.f;
        if(dist>wanted+4){in.left=direction<0;in.right=direction>0;}
        else if(dist<30){in.left=direction>0;in.right=direction<0;}
        else if(g.player.facing!=direction){in.left=direction<0;in.right=direction>0;}
        // Reflect the Choir's lore: remove its material-realm damage resistance.
        if(bossIndex==1&&!g.spirit&&g.worldCooldown<=0)in.shiftPressed=true;
        bool projectileThreat=false;
        for(const auto&p:g.projectiles)if(p.hostile&&p.life>0){
            float px=p.x+p.vx*.13f,py=p.y+p.vy*.13f;
            if(std::abs(px-g.player.x)<19&&std::abs(py-(g.player.y-13))<22){projectileThreat=true;break;}
        }
        bool telegraph=boss.phase!=0&&boss.timer<.17f&&dist<125;
        if((projectileThreat||telegraph)&&g.player.dashCd<=0&&g.player.energy>=12&&frame-lastDash>15){
            // Dash through an imminent attack if close; otherwise escape outward.
            int dodge=dist<120?direction:-direction;in.left=dodge<0;in.right=dodge>0;in.dashPressed=true;lastDash=frame;
        }else if((projectileThreat||(boss.phase==2&&boss.timer<.22f)||(dy<-28&&dist<110))&&g.player.grounded&&frame-lastJump>26){
            in.jumpPressed=true;jumpHold=18;lastJump=frame;
        }
        if(jumpHold>0){in.jump=true;jumpHold--;}
        bool facesTarget=(in.right&&!in.left&&direction>0)||(in.left&&!in.right&&direction<0)||(!in.left&&!in.right&&g.player.facing==direction);
        if(facesTarget&&dist<61&&std::abs(dy)<34&&g.player.attackCd<=.01f&&frame-lastAttack>1){in.attackPressed=true;lastAttack=frame;}
        bool aim=false;
        if(std::abs(dy)<25)aim=true;
        else if(dy>25&&dist>30&&std::abs(dy-dist*(180.f/270.f))<22){aim=true;in.down=true;}
        else if(dy<-25&&dist<85&&std::abs(-dy-dist*(240.f/90.f))<28){aim=true;in.up=true;}
        if(facesTarget&&dist<280&&aim&&g.player.castCd<=.01f&&g.player.energy>=25&&frame-lastCast>1){in.castPressed=true;lastCast=frame;}
        // A fighter stranded on the upper gallery can actively drop to
        // the boss instead of running back and forth above the target.
        if(dy>42&&g.player.grounded&&g.room().at(int(g.player.x/Tile),int((g.player.y+1)/Tile))==TileKind::Platform){
            in.down=true;in.jumpPressed=true;in.jump=false;in.up=false;jumpHold=0;
        }
        if(g.player.hp<=48&&g.player.flasks>0&&frame-lastHeal>5){in.healPressed=true;lastHeal=frame;}
        float beforeHP=g.player.hp;int beforeFlasks=g.player.flasks;float beforeAttack=g.player.attackCd,beforeCast=g.player.castCd,beforeDash=g.player.dashCd,beforeYVelocity=g.player.vy;
        g.update(Step,in);result.ticks=frame+1;
        if(g.player.hp<beforeHP)result.hitsTaken++;
        if(g.player.flasks<beforeFlasks)result.flasksUsed+=beforeFlasks-g.player.flasks;
        if(g.player.attackCd>beforeAttack)result.attacks++;
        if(g.player.castCd>beforeCast)result.casts++;
        if(g.player.dashCd>beforeDash)result.dashes++;
        if(in.jumpPressed&&g.player.vy<beforeYVelocity-100)result.jumps++;
        result.lowestHP=std::min(result.lowestHP,g.player.hp);result.lastHP=beforeHP;
        // Boss victory refreshes HP/flasks; record the pre-victory values above.
        bossIt=std::find_if(g.enemies.begin(),g.enemies.end(),[&](const Enemy&e){return e.kind==10+bossIndex;});
        if(bossIt==g.enemies.end()&&!g.save.bosses[bossIndex])throw std::runtime_error("Missing active boss");
        result.bossRemaining=bossIt==g.enemies.end()?0.f:std::max(0.f,bossIt->hp);
        if(g.save.bosses[bossIndex]){result.outcome="VICTORY";break;}
        if(g.mode==Mode::Dead){result.outcome="DEATH";result.lastHP=0;break;}
        if(g.mode!=Mode::Playing){result.outcome="UNEXPECTED_MODE";break;}
    }
    if(result.outcome.empty())result.outcome="TIMEOUT";
    return result;
}
}

int main(int argc,char**argv){
    try{
        const bool campaignBuild=argc==2&&std::string(argv[1])=="--campaign-build";
        if(argc>1&&!campaignBuild)throw std::runtime_error("Usage: SoulforgeCombatProbe [--campaign-build]");
        fs::create_directories("artifacts");std::ostringstream report;
        report<<(campaignBuild?"SOULFORGE 0.8 - CAMPAIGN-BUILD FINAL-BOSS PROBE\n":"SOULFORGE 0.8 - OPTIONAL SYNTHETIC COMBAT PROBE\n")
              <<"Input-only combat after initial fixtures; not a human playthrough.\n";
        if(campaignBuild)report<<"Attainable campaign fixture: Bellglaive, two vessel temperings, traits 0/1/2\n"
                              <<"(Predator's Memory, Iron Marrow, Hollow Vessel): 150 HP, 130 energy, 3 flasks.\n"
                              <<"These rewards are assigned at setup; acquisition is not simulated by this probe.\n";
        else report<<"No traits, upgrades or extra equipment: 100 HP, 100 energy, 3 flasks, Shardblade.\n";
        report<<"Mainland arena starts at road height on local x696. Previous guardian flags unlock required physical seals.\n"
              <<"Initial nonboss foes removed; subsequent summons retained.\n"
              <<"Bot reads boss phase/timer and hostile projectile state, seeks 48px melee range,\n"
              <<"casts when aligned, evades incoming attacks and heals at <=48 HP.\n"
              <<(campaignBuild?"Sovereign only: Revenant/Frost. No invincibility or additional healing.\n":"Warden: Vessel/Ember. Choir: Ashwing/Storm plus spirit realm. Sovereign: Revenant/Frost.\n")
              <<"Each run capped at 120 seconds of simulation; deterministic seeds 17, 42, 101.\n"
              <<"One isolated test save per arena and seed.\n\n";
        int victories=0,deaths=0,timeouts=0;
        for(int boss=campaignBuild?2:0;boss<3;boss++)for(int seed:{17,42,101}){
            Result r=run(boss,seed,campaignBuild);
            victories+=r.outcome=="VICTORY";deaths+=r.outcome=="DEATH";timeouts+=r.outcome=="TIMEOUT";
            report<<"Boss "<<boss+1<<", seed "<<seed<<": "<<r.outcome<<" | "<<r.ticks<<" ticks / "<<std::fixed<<std::setprecision(2)<<r.ticks*Step<<"s"
                  <<" | minHP "<<r.lowestHP<<" | HP before finish "<<r.lastHP<<" | bossHP left "<<r.bossRemaining
                  <<" | flasks "<<r.flasksUsed<<" | hits "<<r.hitsTaken<<" | attacks "<<r.attacks<<" casts "<<r.casts<<" dashes "<<r.dashes<<" jumps "<<r.jumps<<'\n';
        }
        report<<"\nResults: "<<victories<<" victories, "<<deaths<<" deaths, "<<timeouts<<" timeouts in "<<(campaignBuild?3:9)<<" synthetic runs.\n"
              <<"This assesses isolated arena feasibility under a state-reading policy, not human difficulty or full-campaign balance.\n";
        std::ofstream file(campaignBuild?"artifacts/combat-probe-campaign-0.8.txt":"artifacts/combat-probe-0.8.txt",std::ios::trunc);file<<report.str();if(!file)throw std::runtime_error("Unable to write report");std::cout<<report.str();return timeouts||victories+deaths!=(campaignBuild?3:9)?1:0;
    }catch(const std::exception&e){std::cerr<<"Combat probe failed: "<<e.what()<<'\n';return 1;}
}
