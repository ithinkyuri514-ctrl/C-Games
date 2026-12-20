#pragma once
#include "chronicle.h"
#include <array>
#include <iosfwd>

namespace sf {
struct Game;
struct Input;
struct Enemy;
struct Save;
struct QuestView;
namespace tow {
constexpr int watch=18, room=16, first=600, count=12, maxFoes=14;
struct Point {int x=0,y=0;};      // position of the rider's feet, not the fixture
struct Span {
    Point a,b;
    int latch=-1;
    Point end(bool shade)const{return shade?b:a;}
};
constexpr int flag(int k){return 1<<k;}
struct Record {
    int inside=-1,rest=0;
    int visited=0, gift=0;
    std::array<int,count> lights{},foes{};
};
struct Cast {
    int hooked=-1,target=-1,trail=-1;
    float originX=0,originY=0,reach=0,after=0,swing=0,wait=0,ring=0;
    bool arrived=false,crossed=false,reverse=false;
};
struct Motion {
    Cast cast;
    int last=-1,signal=0;
    float spark=0,clock=0,danger=0,drift=0,push=0,length=0;
};
enum class Sign { Entrance, Back, Exit, Mooring=4, Plaque, Summit };
enum class Puzzle { Beam, Ferry, Sluice, Prism, Bones, Reed, Sundial, Weight, Trim, Anneal, Canopy, Helm };
struct Route {
    Puzzle puzzle;
    int tx,ty,outX,outY;
    city::Words name,goal,tip,discovery;
    unsigned light;
};
const Route& place(int k);
int id(const Game&);
int stations(int k);
int width(int k);
int number(int k,int a);
bool buried(int k);
int floorAt(int k,int x);
bool aligned(int k,int latch,float time);
int direction(int k,int latch);
bool ready(const Game&);
bool unlocked(const Game&);
int next(const Game&);
bool active(const Game&);
int finished(const Game&);
bool done(const Game&,int k);
void entrances(Room&);
void write(std::ostream&,const Record&);
bool read(std::istream&,Record&);
bool valid(const Save&);
void restore(Game&);
void respawn(Game&);
void enter(Game&,int k,bool reload=false);
void leave(Game&,bool forward);
bool defeated(const Game&,int slot);
void arm(Game&,Enemy&);
void killed(Game&,const Enemy&);
void use(Game&,const Object&);
std::string marker(const Game&,const Object&);
void advance(Game&,const Input&);
void page(Game&,const Input&);
void cast(Game&,const Input&);
bool shift(Game&);
void release(Game&);
int select(const Game&,int dx,int dy);
bool fixed(const Game&,int span);
std::string hint(const Game&);
QuestView quest(const Game&);
}
}
