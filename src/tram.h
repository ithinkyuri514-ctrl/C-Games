#pragma once
#include "backpack.h"
#include "chronicle.h"
#include <array>
#include <iosfwd>

namespace sf {
struct QuestView;
namespace tram {
constexpr int stops=7, columns=7, rows=3, cells=columns*rows;
enum class Page {Closed,Photo,Repair,Timetable,Depart,Home};
struct Album {
    unsigned seen=0,lit=0;
    std::array<unsigned,stops> found{};
    int worn=-1,ending=0;
};
struct Visit {
    Page page=Page::Closed;
    int stop=0,cursor=10,last=-1,hint=-1,target=0;
    float note=0,cooldown=0,freeCast=0;
    int rhythm=0;
    bool ghost=false,review=false,airJump=false;
};
struct Lost {
    int square;
    city::Words item;
};
struct Station {
    int col,row;
    city::Words name,place,lead,memory;
    Lost lost[3];
    pack::Cost cost[2];
    pack::Info ticket;
};
const Station& at(int id);
bool lit(const Album&,int);
int restored(const Album&);
int missing(const Game&,int);
int subject(int stop,int cell);
std::string prompt(const Game&,int);
QuestView quest(const Game&);
void place(Room&);
void open(Game&,int);
bool input(Game&,const Input&);
void changeTicket(Game&,int);
void shift(Game&);
void dash(Game&);
void swing(Game&);
void tick(Game&);
void write(std::ostream&,const Album&);
bool read(std::istream&,Album&);
}
}
