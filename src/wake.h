#pragma once
#include "chronicle.h"
namespace sf {
struct Save;
struct QuestView;
struct Renderer;
struct Spawn;
namespace wake {
constexpr int count=8, room=14, firstBoss=25, firstFoe=400, slots=16;
constexpr int sentries=(1<<9)|(1<<10), rulerBit=1<<15;
using Words=city::Words;
enum class Mouth {Cellar, Den, Drain, Lens, Tree, Grate, Coffin, Bloom};
enum class Sign {Entrance, Return, Witness, Trace, Offering, Refuge, Egress, Survivor, Rope, Hatch, Supper, Threshold};
struct Story {
    Words place,clue,voice,opening,reply,confession,artifact,truth,
        question,answers[3],unbound,parting,skill,effect;
    int correct;
};
struct Path {
    int from, column, row, exitColumn,exitRow,biome;
    uint32_t color;
    Words entrance;
};
struct Memorial {
    bool inside=false;
    int current=0,seen=0,spoken=0,found=0,solved=0,rest=0,farewell=0;
    int equipped=-1,decision=0,heard=0,relayed=0;
    int witnessed=0,verified=0,paired=0;
    int voices=0,answers=0,cooked=0,meal=-1,toasts=0;
    bool dined=false;
    int stubs=0,repaired=0,returned=0;
    std::array<int,3> crossings{};
    std::array<int,count> fallen{};
};
enum class Page {None, Index, Conversation, Relic, Riddle, Outcome, Goodbye, Vote, Epilogue, Supper, Threshold};
struct Visit {
    Page page=Page::None;
    int cursor=0,selection=0,line=0;
    float recovery=0,display=0,shield=0,recall=0;
    int cast=-1,notice=0;
    float arrival=0;
    int stepFrom=0,gateHint=0,gateKey=0;
    float stride=0,repeat=0;
    bool braced=false,reinforced=false;
    float contact=0,chime=0,back=0;
    int blocks=0;
    float start=0,floor=0,end=0,top=0;
    int facing=1;
};
constexpr int seatCount=7,wholeTable=(1<<seatCount)-1;
QuestView supperQuest(const Game&);
struct Setting {
    Words guest,lost,absent,now,then,reply,remembered,last,dish,effect;
    int ingredient;
};
const Setting& setting(int);
bool seated(const Game&,int,bool);
std::string tableName(const Game&,int);
std::string tableLine(const Game&,int,int);
// A two-sided lock. Each bar spans the horizontal edge [a, a+1].
struct Interlock { int realm,edge,plate; };
struct Gallery {
    int start[2],exit[2];
    int deck[2][3],ladder[2][2];
    Interlock bars[5];
    int count;
    Words name,guest[2],intro[2],after[2],gift;
};
constexpr int gateCount=3,gateNodes=27,changeSide=100;
constexpr int gateX(int n){return 52+67*(n%9);}
constexpr int gateY(int n){return 221-61*(n/9);}
const Gallery& gallery(int);
int anchor(const Memorial&,int,bool);
bool unlocked(const Memorial&,int);
bool usable(const Gallery&,int,int);
int latch(const Gallery&,int realm,int position,int delta);
bool walk(const Gallery&,int realm,int position,int other,int delta);
int pathHint(const Memorial&,int,bool);
std::string crossingLine(const Game&,int);
std::string inscription(const Game&,const Object&,bool title);
constexpr int doorstep(int i){return 148+i*160;}
constexpr int bridgeLevel(bool spirit){return spirit?25:28;}
inline bool rail(const Memorial&m,int x,int y,bool spirit){
    if(y!=bridgeLevel(spirit)||x<148||x>=472)return false;
    const int i=(x-148)/160;
    return x<doorstep(i)+4&&unlocked(m,i);
}
struct PairStep { int echo=0,brass=0; };
struct Partnership {
    PairStep link[3];
    int steps;
    Words name,request,result,gift;
};
const Partnership& job(int);
int finished(const Memorial&,int);
bool together(const Memorial&,int);
int middle(int);
int socket(int,int,bool);
int bed(const Game&,int);
bool atWork(const Game&);
bool atop(const Game&,int);
void handOver(Game&);
void workTogether(Game&);
const Story& tale(int i);
const Path& path(int i);
inline int mark(int i){return 1<<i;}
inline bool active(const Game&);
int victories(const Memorial&);
int wins(const Memorial&);
bool dead(const Game&,const Spawn&);
void place(Room&);
void enter(Game&,int,bool restore=false);
void leave(Game&,bool forward);
void revive(Game&);
void interact(Game&,const Object&);
bool menu(Game&,const Input&);
void advance(Game&,const Input&);
std::string prompt(const Game&,const Object&);
std::string objective(const Game&);
QuestView quest(const Game&);
void write(std::ostream&,const Memorial&);
bool read(std::istream&,Memorial&);
void arm(Game&,Enemy&);
void killed(Game&,Enemy&);
void fight(Game&,Enemy&,float);
float guard(const Game&,const Enemy&,float);
enum class Action { Wave, Charge, Arc, Leap, Volley, Rain, Lash, Bloom, Spear, Blink };
struct Flourish {
    Words title;
    Action action;
    int element;
    float windup,reach;
    int shots;
};
const Flourish& move(const Enemy&);
bool waiting(const Game&);
bool engaged(const Game&);
bool deflect(Game&,float fromX);

void cast(Game&);
void prepare(Room&,int);
int road(int i,int x);
int west(int i);
int east(int i);
int court(int i);
int ledge(int i);
int vault(int i);
int shaft(int i);
int mouth(int i);
int habit(int i,int foe);
int rest(int i);
}
}
