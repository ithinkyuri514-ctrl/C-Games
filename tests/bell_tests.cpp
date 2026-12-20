#include "test_saves.h"
#include "game.h"
#include "street.h"
#include "stairs.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <stdexcept>
#include <sstream>

using namespace sf;
namespace {
void survey(){
    auto rooms=makeWorld();
    for(auto& r:rooms)if(r.playable){
        std::cout<<"ROOM "<<r.id<<" "<<r.w<<" "<<r.h<<"\n";
        for(auto& o:r.objects)
            std::cout<<"o "<<int(o.kind)<<" "<<o.id<<" "<<o.x<<" "<<o.y<<" "<<o.label<<"\n";
        for(auto& e:r.spawns)
            std::cout<<"e "<<e.kind<<" "<<e.id<<" "<<e.x<<" "<<e.y<<"\n";
        for(auto& b:r.buildings)
            std::cout<<"b "<<int(b.style)<<" "<<b.x<<" "<<b.floor<<" "<<b.width<<" "<<b.levels<<"\n";
        for(int y=0;y<r.h;y++){
            std::cout<<"t ";
            for(int x=0;x<r.w;x++)std::cout<<".#=MS~^oBGCW"[int(r.at(x,y))];
            std::cout<<"\n";
        }
    }
}
}
namespace {
constexpr float tick=1.f/60;
#define CHECK(condition) do{if(!(condition))throw std::runtime_error(#condition " at line "+std::to_string(__LINE__));}while(false)
void edge(Game& g,bool Input::*a){
    Input i;i.*a=true;g.update(tick,i);
}
void enter(Game& g){edge(g,&Input::interactPressed);}
void move(Game& g,int n=1){while(n-->0)edge(g,&Input::rightPressed);}
void click(Game& g,int x,int y){
    Input i;i.mousePressed=true;i.mouseX=x;i.mouseY=y;g.update(tick,i);
}
void intro(){
    Game g;g.mode=Mode::Title;g.selected=0;
    enter(g);auto& s=g.investigation;
    CHECK(s.page==bell::Page::Opening&&s.scene==0);
    float x=g.player.x;
    edge(g,&Input::jumpPressed);
    Input held;held.jump=held.right=held.interact=held.mouseHeld=true;
    for(int k=0;k<400;k++)g.update(tick,held);
    CHECK(s.scene==0&&s.paused&&g.player.x==x);
    enter(g);CHECK(s.scene==1);
    click(g,571,340);CHECK(s.page==bell::Page::None&&x==g.player.x);
    edge(g,&Input::casePressed);enter(g);CHECK(s.page==bell::Page::Opening&&s.returnFile);
    for(int i=0;i<3200;i++)g.update(tick,{});
    CHECK(s.page==bell::Page::File);
    edge(g,&Input::casePressed);CHECK(s.page==bell::Page::None);
}
void mechanism(Game& g,int id){
    using namespace bell;
    auto& w=works(id);
    int n=0;auto& room=g.rooms[w.room];
    for(auto& a:room.objects)if(a.kind==ObjectKind::Instrument&&a.id==id)n++;
    CHECK(n==1);
    g.mode=Mode::Playing;g.spirit=false;
    g.enterRoom(w.room,float(w.x),float(w.y));
    g.update(tick,{});
    if(g.nearObject<0||room.objects[g.nearObject].kind!=ObjectKind::Instrument){
        std::cerr<<"Blocked instrument "<<id<<" at "<<g.player.x<<"/"<<g.player.y<<"\n";
    }
    CHECK(g.nearObject>=0&&room.objects[g.nearObject].kind==ObjectKind::Instrument);
    auto& s=g.investigation;
    auto old=g.rng;
    int shards=g.save.shards;
    enter(g);CHECK(s.page==Page::Bench&&s.item==id);
    CHECK(g.save.bell.inspected&bit(id));
    CHECK(!g.save.bell.fixed(id));
    edge(g,&Input::shiftPressed);CHECK(s.shade&&s.examined&&!g.spirit);
    if(id==Fork){
        enter(g);CHECK(!g.save.bell.fixed(id)&&s.mark>0);move(g);enter(g);
    }else if(id==Winch){
        move(g,3);enter(g);
    }else if(id==Drain||id==Mirror){
        CHECK(!flows(s));
        for(int i=0;i<6;i++)if(i%3!=1){
            int times=id==Mirror?1:3-(i%2);
            for(int j=0;j<times&&!g.save.bell.fixed(id);j++)click(g,127+i%3*61,124+(i/3)*60);
        }
        CHECK(flows(s));
    }else if(id==Choir){
        for(int i=0;i<3;i++){
            for(int j=0;j<target(i);j++)edge(g,&Input::downPressed);
            move(g);
        }
        enter(g);
    }else if(id==Boiler){move(g);enter(g);enter(g);move(g);enter(g);}
    else if(id==Cam){
        move(g);enter(g);CHECK(s.sequence==0);
        for(int k:{0,2,0,3})click(g,82+k*65,120);
    }else if(id==Roots){enter(g);move(g,2);enter(g);CHECK(filter(s)==63);}
    CHECK(g.save.bell.fixed(id)&&g.save.shards==shards+16);
    CHECK(g.rng==old);
    enter(g);CHECK(s.page==Page::None);
    open(g,id);enter(g);CHECK(g.save.shards==shards+16&&s.page==Page::None);
    std::cout<<"PASS physical interaction and solution "<<w.name.en<<"\n";
}
void deduce(Game& g){
    for(int i=0;i<city::districtCount;i++){
        auto& b=g.save.city;b.current=i*10;
        CHECK(!bell::available(g,i));
        for(int j=0;j<5;j++)b.book[i*10+j].accepted=b.book[i*10+j].complete=true;
        auto& q=bell::question(i);
        CHECK(*q.issue.zh&&*q.finding.en&&q.correct>=0&&q.correct<3);
        int old=g.save.shards;
        bell::file(g,2);enter(g);
        CHECK(g.investigation.page==bell::Page::Inquiry);
        click(g,80,166+34*((q.correct+1)%3));CHECK(!bell::examined(g,i));
        click(g,80,166+34*q.correct);CHECK(bell::examined(g,i)&&g.save.shards==old+24);
        enter(g);CHECK(g.investigation.page==bell::Page::File);
        enter(g);enter(g);CHECK(g.save.shards==old+24);
        edge(g,&Input::escPressed);
    }
}
#include "bench_hint_tests.inc"
#include "exposure_tests.inc"
#include "west_tests.inc"
#include "gallery_walk.inc"
#include "relay_tests.inc"
#include "cage_tests.inc"
#include "harbor_tests.inc"
#include "roof_tests.inc"
#include "palm_tests.inc"
#include "ferry_tests.inc"
#include "fathoms_tests.inc"
#include "grate_tests.inc"
#include "arcade_tests.inc"
#include "duet_tests.inc"
#include "tow_tests.inc"
#include "bell_combat_tests.inc"
#include "ward_arms_tests.inc"
#include "street_tests.inc"
#include "brake_tests.inc"
void campaign(){
    using namespace bell;
    Game g;g.newGame();
    for(int k=0;k<count;k++)mechanism(g,k);
    g.writeSave();
    Game back;back.continueGame();
    CHECK(back.hasSave&&progress(back.save.bell)==count);
    CHECK(back.save.city.archiveDrained);
    CHECK(back.rooms[0].at(160+44,29)!=TileKind::Water);
    CHECK(back.investigation.page==Page::None);
    deduce(back);
    std::stringstream ss;
    write(ss,back.save.bell);Record r;CHECK(read(ss,r)&&r.reasoned==4095&&progress(r)==count);
    std::stringstream old("   ");CHECK(read(old,r)&&!r.reasoned&&!r.solved);
    for(auto line:{"BELL 0 0 0 0 0 0 0 0 8","BELL 0 0 0 0 0 0 0 0 1 extra","BELL 0 0 0 0 0 0 0 0 trailing","BELL 0 0 0 0 0 0 8 0","BELL 0 0 0 0 0 0 0 64","BELL 3 1 0 0 0 0","BELL 0 0 4096 0 0 0","BELL 0 0 3","BELL 0 0 0 -1 0 1","BELL 256 256 0 0 0 0"}){
        std::stringstream broken(line);CHECK(!read(broken,r));
    }
}
}
int main(int argc,char**argv){
    if(argc==2&&std::string(argv[1])=="--survey"){survey();return 0;}
    try{
        sf::checks::SaveSandbox saves;
        if(argc==1){
        intro();legacyGuide();planes();patrols();testimony();copies();streetBrake();wardWeapons();walkLandings();hintChecks();studyRecords();campaign();spillway();walkGallery();walkCuts();sixLamps();settleHarbor();
        std::cout<<"PASS alarm playback, 12 inquiries, legacy and current bell data\n";
        }
        if(argc==1||std::string(argv[1])=="--ferry")underWay();
        if(argc==1||std::string(argv[1])=="--dive")diveTrials();
        if(argc==1||std::string(argv[1])=="--arc"){walkArcades();crownGrate();}
        if(argc==1||std::string(argv[1])=="--palm")handsAcross();
        if(argc==1||std::string(argv[1])=="--roof")flyTheMail();
        if(argc==1||std::string(argv[1])=="--duet"){duetJourney();duetFight();duetCeiling();flueJourney();}
        if(argc==1||std::string(argv[1])=="--tow"){towSurvey(argc>1);towPilgrim();}
    }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
    return 0;
}
