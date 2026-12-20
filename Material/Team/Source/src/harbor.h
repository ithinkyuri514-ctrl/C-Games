#pragma once
#include "chronicle.h"
#include <iosfwd>
#include <string>

namespace sf {
struct Game;
struct Input;
struct Save;
namespace harbor {
using city::Words;

// The bell tower recording remains an optional, separately voiced account.
enum Film { River, Rope, Hull, Pier, Launch, Alarm, films };
enum class Lens {
    Bridge, Wrist, Yard, Drift, Pulse, Ceiling, Needle, Beacon,
    Catch, Haul, Fare, Passenger, Cylinder, Workers, Scraper, DryDock,
    Crown, FarBank, Crossing, Meet, Palm, Turn, Face, Pair,
    Grip, Letter, Pull, Breath, Wake, Cup, Slip, Sail, Course, WakeLine, Kitchen, Teacup, Corner, Later, Place
};
enum class Act { Read, Walk, Guess, Request, Breathe, Steer, Look };
// Stable resume points in the reunion. The kitchen is a visit inside the
// same scene. The room itself does not advance until we look back at home.
constexpr int kitchen=28,pledge=kitchen+5,heart=pledge+4;
struct Shot {
    Lens lens;
    Words voice,words;
    float duration;
    int sound;
    Act act=Act::Read;
};
struct Log {
    int pending=0;   // story chapter after the current gate reward
    int cut=0;       // resume at the last decision
    int guess=0,request=0;
    int returned=0, launched=0;
    int keepsakes=0,letters=0,corner=1;
};
struct Play {
    float x=102,fade=0,pace=0,step=0,seconds=0,warmth=0;
    float run=0,helm=0,turn=0,lean=-1;
    bool sailing=false;
    int watch=0;
    int chimes=0,corner=1;
    bool glimpsed=false;
    int facing=1,answer=0,wish=0,recalled=-1;
    bool autoWalk=false,fromMouse=false,skip=false;
};
bool allowed(const Game&,int film);
const Shot& shot(int film,int i);
const Shot& current(const Game&);
int length(int film);
Words title(int film);
Words speech(const Game&);
std::string line(const Game&);
std::string nook(const Game&,int i);
std::string option(const Game&,int i);
std::string synopsis(const Game&,int);
std::string objective(const Game&,int);
std::string memory(const Game&,int);
std::string murmur(const Game&,int);
int keepsake(const Game&);
float channel(float ahead);
void play(Game&,int film,bool replay=false);
void input(Game&,const Input&);
void cue(Game&,int id);
void resume(Game&);
void write(std::ostream&,const Log&);
bool read(std::istream&,Log&);
bool valid(const Save&);
}
}
