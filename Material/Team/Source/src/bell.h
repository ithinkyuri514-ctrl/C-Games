#pragma once
#include "chronicle.h"
#include "harbor.h"
#include "tow.h"
#include "palm.h"
#include "ferry.h"
#include <array>
#include <iosfwd>

namespace sf {
struct Game;
struct Input;
struct Save;
struct Object;
struct Enemy;
struct Room;
namespace bell {
using city::Words;
enum Device { Fork, Winch, Drain, Choir, Boiler, Cam, Roots, Mirror, count };
struct Works {
    int room,x,y;
    Words name, place, prompt, rubbing, conclusion, effect;
};
const Works& works(int id);
constexpr int bit(int id){return 1<<id;}
struct Record {
    harbor::Log home;
    tow::Record towpath;
    ferry::Record river;
    int solved=0;       // Permanently changed machinery, sorted by Device
    int reasoned=0;     // Evidence deductions, one per ward
    int inspected=0;    // Previously visited stations
    int district=0;     // Events in the western spillway
    int tales=0;        // Spillway encounters, one bit per spawn
    int parries=0,hearing=0,paired=0,passages=0;
    int choirs=0;
    int touches=0; // first answer felt at the inn in each chapter
    int mail=0; // seven unsent letters and the postscript on the boat
    int teeth=0;               // Teeth held by Sui before defeating the proxy
    int sortie=0,cart=7;  // 1..3 rescue in progress, 4 all six at the inn
    bool fixed(int id)const{return (solved&bit(id))!=0;}
};
enum class Page {None, Opening, File, Bench, Inquiry, Testimony, Hearing, Replay, Rescue, Keepsake, Letter, Palm, Ferry};
struct Imprint {int move=0,flavor=0;};
void remember(Game&,int move,int flavor);
void lockOn(Game&,Enemy&);
bool inArena(const Game&,const Enemy&);
int nextStrike(Game&,Enemy&);
bool isCopy(const Enemy&);
float copyWindow(const Game&,const Enemy&);
bool copyBreak(Game&,Enemy&);
void copyFire(Game&,Enemy&);
void alternate(Game&,Enemy&,float slow);
struct State {
    harbor::Play film;
    palm::Trace trace;
    ferry::Journey trip;
    Page page=Page::None;
    int scene=0,group=0,selection=0,item=0,cursor=0,answer=-1,attempts=0,sequence=0;
    std::array<int,9> val{};
    float age=0,pulse=0,mark=0;
    bool shade=false,examined=false,help=false,returnFile=false,paused=false;
};
constexpr int scenes=6, stills=7;
struct Exposure {
    Words name,sources[2],labels[3],search,tip,proof;
    int moment,object;
};
const Exposure& plate(int i);
bool ready(const Save&,int id);
bool paired(const Save&,int id);
bool admissible(const Save&);
void revisit(Game&,int id);
int readyCount(const Save&);
std::string needed(const Game&,int id);
struct Question {
    Words issue;
    Words choices[3];
    Words finding;
    int correct;
};
constexpr int cuts=5;
struct Frame {Words voice,speech;float seconds;int sound;};
const Frame& frame(int i);
const Question& question(int chapter);
int level(const Game&,int chapter);
int latest(const Game&);
bool available(const Game&,int chapter);
bool examined(const Game&,int chapter);
int progress(const Record&);
void place(Room&);
bool deposed(const Game&);
std::string hearingLine(const Game&,int,int);
void questionMarshal(Game&);
void begin(Game&,bool replay=false);
void open(Game&,int id,bool revisit=false);
void file(Game&,int group=0);
void quiz(Game&,int chapter);
bool input(Game&,const Input&);
struct Hint { int index,change; };
int pathPiece(bool mirror,int order);
Hint suggest(const State&);
std::string hintText(const Game&);
int groove(int track,int column);
int ports(int direction);
bool flows(const State&);
int filter(const State&);
int shotLength(int fork,int t);
int pattern(int n);
int target(int track);
void write(std::ostream&,const Record&);
bool read(std::istream&,Record&,bool* hasBell=nullptr);
void restore(Game&);
void consequence(Game&,int id,bool present);
void boss(Game&,int id);
void chapter(Game&,int page);
}
}
