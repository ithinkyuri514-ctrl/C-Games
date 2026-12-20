#pragma once
#include "chronicle.h"
#include <array>
#include <iosfwd>

namespace sf {
struct Projectile;
namespace ferry {
constexpr int runs=3, locks=7, reaches=runs*locks;
constexpr int sea=164, gate=412, cross=458;
constexpr int first(int run){return run*locks;}
constexpr int flag(int id){return 1<<id;}
constexpr int gateX(int run){return (run*160+(run==1?21:19))*16+8;}
constexpr int inletY=42*16;
constexpr int outX(int run){return (run*160+80+(run==0?27:run==1?20:27))*16+8;}
struct Record {
    std::array<int,runs> passed{};
    int found=0;
    std::array<int,3> quiet{}; // each of three mooring slots, over all 21 rooms
    int aboard=0; // one-based reach, 0 ashore
    int stars()const;
    bool seen(int id)const{return (found&flag(id))!=0;}
    bool done(int id)const{return passed[id/locks]>id%locks;}
};
struct Point {int x=0,y=0;};
enum class Key { Nest, Chord, Thread, Duel };
enum class Foe { None, Thorn, Leech, Heron, Lamp, Crab, Kite, Eel };
enum class Mode { Row, Chart, Fold, Debris, Land };
struct Reach {
    city::Words title,note;
    Key key;
    Point paper;
    int weight; // amber plate, opens the fish screen to its right
    int screen;
    std::array<Point,3> locks; // resting light, peal order, or eyes of a needle
    std::array<Point,3> ribs;  // x and signed tip (+ from vault, - from riverbed)
    std::array<int,2> reefs;
    std::array<Foe,3> foes;
    int current;
    int count()const{return locks[2].x?3:locks[1].x?2:1;}
};
struct Skiff {
    float x=36,y=sea,vx=0,vy=0;
    int face=1;
};
struct Beast {
    Foe kind{};
    float x=0,y=0,home=0,alt=0;
    int hp=0,limit=0;
    float clock=0,wind=0,hurt=0,action=0,turn=0;
    int attacks=0;
    float tx=0,ty=0;
    bool ghost=false;
    bool large()const{return kind>=Foe::Crab;}
    bool live()const{return hp>0;}
    int phase()const{return hp>0&&large()?3-(hp+(limit/3)-1)/(limit/3):0;}
};
struct Pulse {
    float x=0,y=0,vx=0,vy=0,life=0;
    int side=0; // 1 matter, 2 spirit, 3 both
    int kind=0; // 0 bolt, 1 surface wave, 2 hail, 3 returned, 4 harpoon
    int value=1;
};
struct Ripple {float x=0,y=0,time=0;int kind=0;};
struct Journey {
    int id=0,hp=6,cursor=0,queued=0,lit=0,streak=0,rebound=0;
    bool ghost=false,latched=false,port=false,browse=false,turned=false;
    float pageTime=0,litTime=0;
    Mode mode=Mode::Row;
    Skiff boat,fish{68,122};
    float time=0,cut=0,hurt=0,immune=0,recoil=0,ward=0,reset=0,flourish=0;
    float patience=0,seal=0,open=0,crossing=0,blink=0,douse=0,echo=0;
    std::array<Beast,3> enemies{};
    std::array<Pulse,54> bolts{};
    std::array<Ripple,18> rings{};
    int run()const{return id/locks;}
    int slot()const{return id%locks;}
    const Skiff& hand()const{return ghost?fish:boat;}
    bool boss()const{return slot()==locks-1;}
};
const Reach& reach(int id);
const char* water(const Game&,int run);
const char* adversary(const Game&,int run);
const char* account(const Game&,int run);
const char* gift(const Game&,int count);
std::string notice(const Game&);
std::string label(const Game&,int);
bool onScale(const Journey&);
bool touch(const Journey&,int eye);
bool open(const Journey&);
bool occupied(const Journey&,float,float);
void write(std::ostream&,const Record&);
bool read(std::istream&,Record&);
void place(Room&);
void begin(Game&,int);
void resume(Game&);
void input(Game&,const Input&);
void change(Game&);
}
}
