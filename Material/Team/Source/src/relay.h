#pragma once
#include <string>
#include <array>

namespace sf {
struct Game;
struct Room;
namespace relay {
constexpr int count=3,base=51,wall=83,mark=61;
constexpr int first(int route){return 160*route;}
constexpr int center(int route,int col){return (first(route)+col)*16+8;}
struct Tread {int col,row;bool shade;};
Tread pad(int route,int index);
struct Frame {float x=0,y=0;int dir=1;};
constexpr int frames=45;
struct Track {
    std::array<Frame,frames> trace{},play{};
    int id=-1,head=0,size=0,n=0,held=-1;
    float tick=0,age=0,opening=0;
    bool loaded=false,dry=false;
};
bool fixture(int tx,int ty);
bool unlocked(const Game&,int id);
int onPad(const Game&,int route);
bool landed(const Track&);
Frame position(const Track&);
int vicinity(float x,float y);
void build(Room&);
void restore(Game&);
void clear(Game&);
void advance(Game&);
void shift(Game&);
std::string title(const Game&,int id);
std::string cue(const Game&);
void read(Game&,int);
}
}
