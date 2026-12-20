#pragma once
#include <string>

namespace sf {
struct Game;
struct Room;
struct Input;
namespace duet {
constexpr int districts=7;
constexpr float memory=2.35f,delay=.58f,interval=2.6f;
struct Note {
    int col,row;
    int x(int ward)const{return 16*(80*ward+col)+8;}
    int y()const{return 16*row;}
};
struct House {
    int pipe;
    Note light,dark;
    int bed;
    Note bell(bool ghost)const{return ghost?dark:light;}
    int center(int district)const{return 16*(80*district+pipe)+8;}
};
const House& house(int d);
// The quay, the foundry and the orangery connect all the way to the street.
constexpr int lip(int d){return d==0?25:(d==4||d==6)?28:42;}
constexpr bool flue(int d,int y){
    return lip(d)<=y&&y<42;
}
struct Strike {
    float x=0,y=0;
    int dir=1,body=0,weapon=0,district=-1;
    bool shade=false;
};
constexpr bool projectile(int w){return w==4||w==8||w==11||w==13;}
constexpr bool sweep(int w){return w==2||w==7||w==12;}
constexpr int reach(int w){return projectile(w)?154:w==5?95:w==1||w==9?70:sweep(w)?49:52;}
int extent(const Game& g,const Strike& note,int face);
struct Voice {
    Strike last,play;
    float hymn=0,stored=0,remaining=0,ring=0,answer=0,rest=0,bloom=0,rising=0;
    int hall=-1,sounded=-1;
    bool waiting=false,heard=false;
};
void landscape(Room&);
void strike(Game&);
void cross(Game&);
void tick(Game&);
void lift(Game&,const Input&);
bool opened(const Game&,int d);
int district(const Game&);
std::string name(const Game&,int);
std::string letter(const Game&,int);
std::string cue(const Game&);
}
}
