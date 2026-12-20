#pragma once
#include <array>
#include <string>
namespace sf {
struct Game;
struct Room;
struct Input;
namespace fathoms {
struct Line {
    int col,row;
    bool shade;
    int roll=0;
    int drift=0;
    float x(int d,float time)const;
    float y(float time)const;
};
struct Route {
    int count;
    std::array<Line,7> lanterns;
};
struct Diver {
    int coast=-1,carried=0;
    float time=0,swell=0,call=0;
    bool done=false;
    bool riding()const{return coast>=0;}
};
struct Rib {
    int x,y;
    bool ghost=false;
    int w=1;
};
const Route& route(int d);
const Rib& rib(int d,int i);
int from(int d);
bool crest(int col,int row,bool shade);
bool landed(const Game&,int d);
int ready(const Game&);
void curve(Room&,int);
bool board(Game&,const Input&);
void floatBell(Game&,const Input&);
std::string caption(const Game&);
std::string survivor(const Game&,int);
}
}
