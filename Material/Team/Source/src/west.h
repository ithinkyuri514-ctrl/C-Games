#pragma once
#include "bell.h"

namespace sf {
struct Save;
struct QuestView;
struct Spawn;
namespace west {
constexpr int room=15, first=500, guardian=33, watch=16;
constexpr int deck=32, gap=71, farBank=91, shore=172, stop=178;
constexpr int hubX=3200, hubY=352, exitX=3904, exitY=448;
enum Point {
    Hatch, Back, Nurse, Bed, Wall, Upper, Spool, Relief, Catch, Lower, Stove,
    Siren, Ferry, Last, Count
};
enum Flag {
    Inside=1, Seen=2, Bedside=4, Mural=8, Witness=16, Released=32, Fitted=64,
    Camp=128, Cleared=256, Safe=512, Cut=1024, Farewell=2048
};
struct Visit {
    float wheels=0;
    bool driving=false;
};
struct Speech {
    city::Words actor,words,next;
    int image=0;
};
bool has(const Game&,int flag);
bool valid(const Save&);
void place(Room&);
void restore(Game&);
void respawn(Game&);
void enter(Game&,bool rejoin=false);
void killed(Game&,const Enemy&);
bool defeated(const Game&,const Spawn&);
void arm(Game&,Enemy&);
void fight(Game&,Enemy&,float slow);
bool alert(const Game&);
void tick(Game&);
bool hidden(const Game&,int id);
bool hiddenIn(const Game&,int id,bool shade);
std::string name(const Game&,int id);
void use(Game&,int id);
void answer(Game&,const Input&);
Speech speech(const Game&);
QuestView quest(const Game&);
int surface(int col);
int anchor(int col);
}
}
