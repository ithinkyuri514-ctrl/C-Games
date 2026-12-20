#include "test_saves.h"
#include "game.h"
#include "score.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <iostream>
#include <iomanip>
#include <stdexcept>

namespace {
using namespace sf;
using namespace sf::score;
#define CHECK(test) do{if(!(test))throw std::runtime_error(std::to_string(__LINE__)+"  " #test);}while(0)
void stateTest(){
    sf::checks::SaveSandbox saves;
    Game game;
    CHECK(scene(game).place==Hall);
    game.newGame();
    CHECK(scene(game).place==Hearth&&!scene(game).spirit);
    game.update(1.f/60,{});
    game.spirit=true;CHECK(scene(game).spirit&&!scene(game).combat);
    game.player.inWater=true;CHECK(scene(game).place==Shore);
    game.player.inWater=false;
    game.player.y=691;CHECK(scene(game).place==Below);
    game.player.y=448;
    game.mode=Mode::Dialogue;CHECK(scene(game).reading);
    game.mode=Mode::Playing;
    game.enterRoom(1,800,448);
    CHECK(scene(game).combat);
    for(auto& e:game.enemies)if(e.kind==10)e.hp=e.maxHp*.40f;
    CHECK(scene(game).rage);
    game.player.y=39*Tile;CHECK(!scene(game).combat&&!scene(game).rage);game.player.y=448;
    for(auto& e:game.enemies)if(e.kind==10)e.dead=true;
    CHECK(!scene(game).combat&&!scene(game).rage);
    for(int i=0;i<city::districtCount;i++){
        game.save.city.unlocked=city::caseCount-1;
        city::enter(game,i*city::casesPerDistrict);
        CHECK(scene(game).tone==unsigned(i));
    }
}
void musicTest(){
    double loudest=0,softest=1,peak=0,stereo=0;
    for(unsigned n=0;n<13;n++){
        auto material=std::make_unique<Ensemble>();
        auto spirit=std::make_unique<Ensemble>();
        auto mirror=std::make_unique<Ensemble>();
        for(int stage=0;stage<4;stage++){
            Cue c{n,Place(n%Last),bool(stage%2),stage>=2,stage==3,false,n+5};
            auto value=Cue::decode(c.code());
            CHECK(value.region==c.region&&value.place==c.place&&value.spirit==c.spirit&&
               value.combat==c.combat&&value.rage==c.rage&&value.tone==c.tone);
            material->conduct(value);mirror->conduct(c);
            c.spirit=!c.spirit;spirit->conduct(c);
            double change=0,energy=0,wide=0;
            constexpr int len=rate*7;
            for(int i=0;i<len;i++){
                auto a=material->sample(),b=spirit->sample(),v=mirror->sample();
                CHECK(std::isfinite(a.l)&&std::isfinite(a.r));
                CHECK(a.l==v.l&&a.r==v.r);
                energy+=a.l*a.l+a.r*a.r;
                wide+=std::abs(a.l-a.r);
                change+=std::abs(a.l-b.l)+std::abs(a.r-b.r);
                peak=std::max(peak,double(std::max(std::abs(a.l),std::abs(a.r))));
            }
            CHECK(energy>1&&change>1&&wide>1);
            CHECK(material->time()==static_cast<unsigned long long>(stage+1)*len);
            double rms=std::sqrt(energy/(2*len));
            loudest=std::max(loudest,rms);softest=std::min(softest,rms);
            stereo+=wide/len;
        }
    }
    CHECK(peak<.85&&softest>.001&&loudest<.25&&stereo>.04);
    std::cout<<"PASS 13 scores in matter, spirit, court and final phase. Stereo, seamless clock, deterministic replay. Peak "<<peak<<", RMS "<<softest<<".."<<loudest<<"\n";
}
// Same device-independent synthesis as the Windows mixer. No audio hardware
// or external sample library is used to export the short demonstration.
void exportWav(const std::filesystem::path& path){
    struct Passage {int seconds;Cue cue;};
    const Passage reel[]={
        {8,{0,Hearth}},{9,{0,Hearth,true}},
        {6,{2,Shore}},{6,{2,Shore,true}},
        {8,{3,Branch,true,true,false,false,2}},
        {6,{3,Branch,false,true,true,false,2}},
        {8,{12,Dawn}}};
    int length=0;
    for(auto& event:reel)length+=event.seconds*rate;
    std::ofstream file(path,std::ios::binary|std::ios::trunc);
    CHECK(file);
    auto word=[&](int x){file.put(char(x));file.put(char(x>>8));};
    auto dword=[&](int x){word(x);word(x>>16);};
    file.write("RIFF",4);dword(36+4*length);
    file.write("WAVEfmt ",8);dword(16);word(1);word(2);dword(rate);
    dword(rate*4);word(4);word(16);file.write("data",4);dword(length*4);
    Ensemble band;
    int remaining=length;
    for(auto& event:reel){
        band.conduct(event.cue);
        for(int n=0;n<event.seconds*rate;n++){
            auto s=band.sample();
            float gain=2.8f*std::min(1.f,float(--remaining)/(2*rate));
            for(float v:{s.l,s.r})word(int(std::clamp(v*gain,-.98f,.98f)*32767));
        }
    }
    CHECK(file&&remaining==0);
}
}
int main(int argc,char**argv){
    try{
        if(argc==3&&std::string(argv[1])=="--preview"){
            exportWav(argv[2]);return 0;
        }
        stateTest();musicTest();
    }catch(const std::exception& e){std::cerr<<"FAIL "<<e.what()<<'\n';return 1;}
    return 0;
}
