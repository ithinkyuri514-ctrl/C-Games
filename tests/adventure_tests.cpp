#include "test_saves.h"
#include "game.h"
#include "grade.h"
#include "liquids.h"
#include "roots.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>

namespace {
using namespace sf;
namespace kit=sf::pack;
using G=kit::Group;
using T=TileKind;
using K=ObjectKind;
constexpr float frame=1.f/60;
#define CHECK(cond) do{if(!(cond))throw std::runtime_error(std::to_string(__LINE__)+"  " #cond);}while(0)
void fresh(Game& g,unsigned seed=3468){
    g.newGame();g.save.seed=seed;g.rng=seed;
    g.enterRoom(0,128,448);g.writeSave();
}
void wait(Game& g,int n,Input in={}){
    while(n--)g.update(frame,in);
}
void click(Game& g,int x,int y){
    Input a;a.mousePressed=true;a.mouseX=x;a.mouseY=y;g.update(frame,a);
}
#include "journey_tests.inc"
#include "encounter_tests.inc"
#include "twin_tests.inc"
#include "window_tests.inc"
#include "rubbing_tests.inc"
#include "tram_tests.inc"
#include "tide_tests.inc"
#include "survey_tests.inc"
#include "wake_tests.inc"
#include "neighbour_tests.inc"
#include "market_tests.inc"
#include "post_tests.inc"
void checkInventory(){
    Game g;fresh(g);
    Input input;input.inventoryPressed=true;g.update(frame,input);
    CHECK(g.kit.open&&g.mode==Mode::Playing);
    wait(g,16);CHECK(g.kit.open&&g.player.attackCd==0);
    click(g,185,72);CHECK(g.kit.tab==G::Workshop);
    Input flip;flip.codexPressed=true;g.update(frame,flip);wait(g,12);
    CHECK(g.kit.tab==G::Flesh);
    click(g,589,41);CHECK(!g.kit.open);
    click(g,17,51);CHECK(g.kit.open&&g.kit.tab==G::Goods);
    auto& bag=g.save.bag;
    Input belt; belt.numberPressed[3]=true;
    g.kit.selection=kit::Tea;g.update(frame,belt);CHECK(bag.hot[3]==kit::Tea);
    g.update(frame,input);CHECK(!g.kit.open);
    kit::give(g,kit::Tea,2);
    g.update(frame,belt);CHECK(bag.stock[kit::Tea]==2);
    g.player.hp=35;g.update(frame,belt);CHECK(bag.stock[kit::Tea]==1&&g.player.hp>=75);
    CHECK(!kit::craft(g,-1));CHECK(!kit::craft(g,200));
    CHECK(!kit::craft(g,0));
    bag.stock.fill(500);
    g.player.x=870;CHECK(!kit::forgeNear(g));
    CHECK(!kit::craft(g,11));
    g.enterRoom(0,145,448);CHECK(kit::forgeNear(g));
    for(int i=0;i<int(kit::book().size());i++){
        const auto& entry=kit::book()[i];
        auto expected=bag.stock;
        for(auto c:entry.costs)expected[c.id]-=c.amount;
        if(entry.group==G::Goods)expected[entry.result]+=entry.count;
        CHECK(kit::craft(g,i));CHECK(kit::owns(g,entry.group,entry.result));
        CHECK(expected==bag.stock);
        if(entry.group!=G::Goods){
            CHECK(!kit::craft(g,i));CHECK(expected==bag.stock);
            CHECK(kit::equip(g,entry.group,entry.result));
        }
    }
    g.writeSave();Game copy;copy.continueGame();
    CHECK(copy.save.seed==3468&&copy.save.bag.hot==bag.hot&&copy.save.bag.stock==bag.stock);
    CHECK(copy.save.bodies==g.save.bodies&&copy.save.weapons==g.save.weapons&&copy.save.souls==g.save.souls);
    CHECK(int(copy.player.weapon)==13&&int(copy.player.body)==7&&int(copy.player.soul)==9);
    std::ostringstream out;kit::write(out,bag);
    std::string broken=out.str();broken.pop_back();broken.pop_back();
    std::istringstream cut(broken+"1\n999999999 4\n");
    kit::Inventory record;
    CHECK(!kit::read(cut,record));
    std::cout<<"PASS bag, click edges, belt, all "<<kit::book().size()<<" recipes, load and damaged inventory\n";
}
void checkDigging(){
    Game g;fresh(g);
    int sum=0;
    for(auto& node:g.kit.flora)if(node.col<=65&&node.row<34){
        if(node.material==kit::Timber)sum|=1;
        if(node.material==kit::Crystal)sum|=2;
        if(node.material==kit::Copper)sum|=4;
        if(node.material==kit::Dew)sum|=8;
        if(node.material==kit::Flax)sum|=16;
    }
    CHECK(sum==31);
    for(int col:{19,22,40,43,65}){
        auto it=std::find_if(g.kit.flora.begin(),g.kit.flora.end(),[&](auto& n){return n.col==col&&n.row<34;});
        CHECK(it!=g.kit.flora.end());
        auto n=*it;
        g.enterRoom(0,float(n.x),float(n.row*16-1));
        g.enemies.clear();
        g.spirit=n.realm==2;CHECK(kit::available(g,n));
        g.spirit=!g.spirit;CHECK(!kit::available(g,n));g.spirit=!g.spirit;
        int before=g.save.bag.stock[n.material];
        Input work;work.harvest=true;
        wait(g,62,work);
        if(g.save.bag.stock[n.material]!=before+n.richness)
            std::cerr<<"node "<<n.col<<" at "<<int(g.player.x)<<","<<int(g.player.y)<<" picked "<<int(g.kit.hint)<<"\n";
        CHECK(g.save.bag.stock[n.material]==before+n.richness);
        CHECK(g.save.bag.changed.count(n.key));
        wait(g,3);
    }
    g.writeSave();
    Game read;read.continueGame();
    CHECK(read.save.bag.changed==g.save.bag.changed);
    for(auto& node:read.kit.flora)
        if(read.save.bag.changed.count(node.key))CHECK(node.gone);
    CHECK(g.save.bag.changed.size()==5);
    CHECK(!kit::mayDig(g,8,28));
    CHECK(!kit::mayDig(g,ArchivePool.left,ArchivePool.bed));
    CHECK(!kit::mayDig(g,ArchivePool.right,ArchivePool.bed));
    // Use an ordinary seam at the surface. The test changes no collision cells.
    bool mined=false;
    for(int x=16;x<78&&!mined;x++)for(int y=13;y<35&&!mined;y++){
        if(!kit::mayDig(g,x,y)||g.room().at(x,y-1)!=T::Air||g.room().at(x,y-2)!=T::Air)continue;
        bool solid=true;
        for(int k=1;k<=7;k++)if(g.room().at(x,y+k)!=T::Stone)solid=false;
        if(!solid)continue;
        g.spirit=false;g.enterRoom(0,x*16.f+8,y*16.f);g.enemies.clear();
        if(g.player.x!=x*16.f+8)continue;
        wait(g,3);if(!g.player.grounded)continue;
        auto before=g.save.bag.changed.size();
        for(int j=0;j<7;j++){
            int row=y+j;
            for(int k=0;k<50&&g.room().at(x,row)==T::Stone;k++){
                Input work;work.harvest=true;
                work.mouseX=int(std::round((x*16+8-g.cameraX)/1.5f));
                work.mouseY=int(std::round((row*16+9-g.cameraY)/1.5f));
                g.update(frame,work);
            }
            wait(g,16);
        }
        if(g.save.bag.changed.size()<before+6)continue;
        CHECK(g.player.y>y*16+84);
        Input up;up.up=true;wait(g,85,up);CHECK(g.player.y<=y*16+3);
        int oldWood=g.save.bag.stock[kit::Timber];
        CHECK(kit::build(g,x,y));CHECK(kit::handhold(g,x,y));
        CHECK(g.room().at(x,y)==T::Platform&&g.save.bag.stock[kit::Timber]==oldWood-1);
        CHECK(!kit::build(g,x,y));
        g.writeSave();
        Game restored;restored.continueGame();
        CHECK(restored.room().at(x,y)==T::Platform&&restored.room().at(x,y+1)==T::Air);
        CHECK(kit::remove(g,x,y));CHECK(g.save.bag.stock[kit::Timber]==oldWood);
        CHECK(!kit::remove(g,x,y)&&g.room().at(x,y)==T::Air);
        g.enterRoom(0,128,448);CHECK(g.room().at(x,y)==T::Air);
        mined=true;
    }
    CHECK(mined);
    std::cout<<"PASS gathering, Q deposits, shaft excavation, handholds, planting, reclamation and permanent edits\n";
}

void checkMysteries(){
    using namespace city;
    Game g;fresh(g);
    g.save.city.unlocked=119;
    auto& j=g.save.city;
    auto press=[&](bool Input::*key){Input in;in.*key=true;g.update(frame,in);};
    auto stand=[&](K kind,int id,bool ghost){
        auto& items=g.room().objects;
        auto it=std::find_if(items.begin(),items.end(),[&](auto& item){return item.kind==kind&&item.id==id;});
        CHECK(it!=items.end());
        auto point=*it;g.enterRoom(roomIndex,point.x,point.y);
        g.spirit=ghost;wait(g,2);
        if(g.nearObject<0)std::cerr<<"no prompt "<<int(kind)<<" "<<id<<" at page "<<j.current<<"\n";
        CHECK(g.nearObject>=0&&g.room().objects[g.nearObject].id==id&&g.room().objects[g.nearObject].kind==kind);
        press(&Input::interactPressed);
    };
    int games=0;
    auto play=[&](){
        CHECK(g.route.panel==Panel::Table);
        auto& b=g.route.board;
        int budget=b.need;
        CHECK(budget>=5);
        while(!b.goal(b.now)){
            CHECK(budget>0);--budget;
            Input hint;hint.numberPressed[0]=true;g.update(frame,hint);
            CHECK(b.helper>=0&&b.helper<5);
            static constexpr int xx[]={426,471,426,381,426},yy[]={182,213,244,213,213};
            int k=b.helper;click(g,xx[k]+20,yy[k]+15);
        }
        CHECK(!budget&&g.route.panel==Panel::Victory);games++;
    };
    for(int chapter=0;chapter<districtCount;chapter++){
        enter(g,chapter*casesPerDistrict);
        auto& f=j.local();
        CHECK(g.route.panel==Panel::Letter);
        press(&Input::enterPressed);CHECK(g.route.panel==Panel::None);
        if(chapter==1)CHECK(g.route.evidence[2].spot==Discovery::Canal);
        if(chapter%2==0){
            stand(K::Witness,0,false);CHECK(g.route.panel==Panel::Talk);
            click(g,218,192);CHECK(g.route.panel==Panel::Investigation&&f.accepted);
            click(g,145,156);CHECK(g.route.panel==Panel::None&&g.route.track==0);
        }
        for(int k:{2,0,1}){
            int before=f.found;
            stand(K::Trace,k,k==0);
            CHECK(g.route.panel==Panel::None&&f.found==before);
            stand(K::Trace,k,k!=0);CHECK(g.route.panel==Panel::Evidence);
            CHECK(f.accepted&&f.found==(before|(1<<k)));
            press(&Input::enterPressed);CHECK(g.route.panel==Panel::None);
            Game restored;restored.continueGame();
            CHECK(restored.save.city.local().found==f.found&&restored.save.city.inside);
            CHECK(restored.route.track==(missing(g)<0?3:missing(g)));
        }
        CHECK(missing(g)==-1);
        int cash=g.save.shards;
        stand(K::Witness,4,false);
        press(&Input::enterPressed);CHECK(g.route.panel==Panel::Answer);
        int answer=personal(chapter).answer;
        click(g,157,201+28*((answer+1)%3));CHECK(g.route.answerFailed&&!f.resolved&&cash==g.save.shards);
        click(g,157,201+28*answer);CHECK(g.route.panel==Panel::Talk&&f.resolved&&j.familiar==chapter);
        CHECK(g.save.shards==cash+55);
        click(g,234,222);play();CHECK(g.route.firstWin&&g.save.shards==cash+71&&f.wins==1);
        click(g,370,282);play();CHECK(!g.route.firstWin&&g.save.shards==cash+71);
        click(g,216,282);CHECK(g.route.panel==Panel::Talk);
        click(g,203,254);CHECK(g.route.panel==Panel::Reunion);
        press(&Input::enterPressed);CHECK(j.familiar==-1);
        press(&Input::enterPressed);CHECK(j.familiar==chapter);
        press(&Input::escPressed);CHECK(g.route.panel==Panel::None);
        Game saved;saved.continueGame();auto& local=saved.save.city.local();
        CHECK(local.resolved&&local.wins==1&&saved.save.city.familiar==chapter);
        enter(g,chapter*10+1);CHECK(j.local().resolved&&j.local().found==7);
        for(auto& o:g.room().objects)if(o.kind==K::Trace)CHECK(invisible(g,o));
    }
    std::cout<<"PASS all "<<districtCount<<" mysteries, wrong realms and answers, object prompts, companions, "<<games<<" table games and one-time rewards\n";
}
void checkBoards(){
    using namespace city;
    int boards=0,par=0,max=0;
    for(int n=0;n<caseCount;n++){
        Lanterns b,copy;
        b.make(n,3468);copy.make(n,3468);
        CHECK(b.board==copy.board&&b.need==copy.need);
        int next=-1;
        CHECK(b.need==b.solution(&next)&&next>=0);
        CHECK(b.apply(next));b.undo();
        CHECK(b.history.empty()&&b.now.girl==b.start.girl&&b.now.dog==b.start.dog&&b.now.world==0);
        bool changed=false;
        for(int j=0;j<b.need;j++){
            CHECK(b.solution(&next)==b.need-j&&b.apply(next));
            if(next==4)changed=true;
        }
        CHECK(changed&&b.goal(b.now));b.reset();CHECK(!b.goal(b.now));
        par+=b.need;max=std::max(max,b.need);boards++;
    }
    int locks=0;
    for(int kind=0;kind<int(Machine::Count);kind++)for(unsigned seed=0;seed<160;seed++){
        MachineBoard b;b.build(Machine(kind),seed*93757,seed%12);
        CHECK(!b.solved());
        b.act(b.hint());b.undo();CHECK(b.board==b.initial);
        for(int k=0;k<6;k++)b.act((k+seed*7)%(b.n*b.n));
        while(!b.solved()&&b.moves<255){
            int p=b.hint();CHECK(p>=0);int n=b.moves;b.act(p);CHECK(n!=b.moves);
        }
        CHECK(b.solved());locks++;
    }
    std::cout<<"PASS "<<boards<<" Twin Lights boards in "<<par<<" moves total, longest "<<max<<", "<<locks<<" mechanism boards with mistakes, hints and undo\n";
}
void checkLevelGeometry(int count){
    using namespace city;
    Game g;fresh(g);
    int clues=0,witnesses=0,worksites=0,wet=0,channels=0,regular=0;
    std::array<int,4> spots{};
    std::array<int,int(Trial::Count)> trials{};
    std::array<int,kit::Tea> deposits{};
    for(int seed=0;seed<count;seed++){
        g.save.seed=3468+seed*9137u;g.save.city.unlocked=119;
        for(int page=0;page<caseCount;page++){
            auto& j=g.save.city;j.current=page;j.inside=true;
            buildDistrict(g);g.roomId=roomIndex;
            const auto& m=g.room();
            CHECK(m.tiles.size()<(1u<<19));
            int mask=0,people=0;
            for(auto& s:g.route.sites){
                if(s.chamber)worksites++;
                if(s.valveLeft>=0)channels++;
                trials[int(s.trial)]++;
            }
            for(auto& o:m.objects){
                if(o.kind==K::Trace){mask|=1<<o.id;clues++;}
                if(o.kind==K::Witness){witnesses++;people++;}
                for(bool spirit:{true,false}){
                    g.spirit=spirit;CHECK(!g.blocked({o.x-6,o.y-22,12,22}));
                }
                auto k=m.at(int(o.x)/16,int(o.y)/16);
                CHECK(k==T::Stone||k==T::Platform||k==T::Material||k==T::Spirit||k==T::Water);
                for(auto& other:m.objects)if(&other>&o)
                    CHECK(std::abs(other.x-o.x)>=30||std::abs(other.y-o.y)>=36);
            }
            CHECK(mask==7&&people==3);
            for(int i=0;i<3;i++){
                auto& p=g.route.evidence[i];
                CHECK(p.site>=0&&p.site<siteCount);
                spots[p.spot]++;
            }
            for(auto& e:m.spawns){CHECK(!g.blocked({e.x-6,e.y-18,12,18}));regular++;}
            for(int y=0;y<m.h;y++)for(int x=1;x<m.w-1;x++){
                if(m.at(x,y)!=T::Water)continue;
                ++wet;
                for(int d=-1;d<=1;d++){
                    auto w=m.at(x+d,y+(!d));CHECK(w==T::Water||w==T::Stone);
                }
            }
            if(seed==0){
                kit::prepare(g);
                std::set<uint32_t> ids;
                for(auto& obj:g.kit.flora){
                    CHECK(ids.insert(obj.key).second);
                    CHECK(obj.material<kit::Tea&&obj.material>=0);
                    deposits[obj.material]++;
                }
            }
        }
    }
    for(int n:trials)CHECK(n>0);
    for(int i=0;i<kit::Tea;i++)if(i!=kit::Fang&&i!=kit::Flint)CHECK(deposits[i]>0);
    std::cout<<"PASS geometry of "<<count*caseCount<<" cases, "<<worksites<<" galleries, "<<channels<<" sluices, "<<wet<<" contained water cells, "<<regular<<" spawns, "<<witnesses<<" witness positions, "<<clues<<" clues";
    for(int n:spots)std::cout<<" "<<n;
    std::cout<<"\n";
}

}
int main(int argc,char**argv){
    try{
        sf::checks::SaveSandbox saves;
        checkJourneys(saves.path());
        checkRites();
        checkCreatures();
        checkTwins();
        checkWindows();
        checkRubbings();
        checkLoadouts();
        checkWitnesses();
        checkNeighbourhoods();
        checkMarket();
        checkCirculation();
        checkPost();
        checkHunters();
        checkVoicesAndArts();
        checkSupper();
        checkJoined();
        checkInterlocks();
        checkSevenNames();
        checkTram();
        checkInventory();
        checkDigging();
        checkSevenShores();
        checkNavigation();
        checkMeetings();
        checkVeins();
        checkMysteries();
        checkBoards();
        checkLevelGeometry(argc>1?std::clamp(std::atoi(argv[1]),1,80):1);
    }catch(const std::exception& e){
        std::cerr<<"FAIL "<<e.what()<<'\n';return 1;
    }
    return 0;
}
