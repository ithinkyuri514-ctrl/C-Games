#pragma once
#include <array>
#include <iosfwd>
#include <string>

namespace sf {
struct Game;
struct Room;
struct Object;
struct Input;
struct QuestView;
namespace tide {
// The bit order is also the order along the seafloor, west to east.
constexpr int bays=7,mainlandDepth=116;
struct Song {
    unsigned seen=0,glass=0;
    // Only the last beacon gets the boatwright. Both conversations can
    // start the crossing. 1/2 carry a call, 3/4 an answer, 5 opens passage.
    int port=-1,reply=0;
    std::array<unsigned,2> marks{};
    std::array<unsigned,bays> touched{};
};
int lamps(int bay);
int complete(const Song&);
bool solved(const Song&,int bay);
int goal(int bay);
int lights(const Song&,int bay);
int chord(int bay,int index,bool spirit);
int next(const Song&,int bay);
int local(const Game&);
int plug(const Game&,int x,int y);
void shape(Room& map);
void knock(Game&,int bay);
void interact(Game&,const Object&,int direction=0);
bool changeBank(const Game&,int d);
std::string record(const Game&,int bay);
void follow(Game&,const Input&);
std::string prompt(const Game&,const Object&);
std::string title(const Game&,int bay);
std::string verse(const Game&,int bay);
std::string relic(const Game&,int count);
QuestView quest(const Game&);
void write(std::ostream&,const Song&);
bool read(std::istream&,Song&);
}
}
