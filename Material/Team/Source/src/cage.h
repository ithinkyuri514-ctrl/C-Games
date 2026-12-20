#pragma once
#include <string>

namespace sf {
struct Game;
struct QuestView;
struct Room;
struct Input;
namespace cage {
constexpr int watch=17, trips=3, dock=7, states=21*32, posts=7;
constexpr int u(int i){return 62+86*(i%7);}
constexpr int v(int i){return 86+65*(i/7);}
enum Phase {briefing,control,arrival,blocked,complete};
enum Step {Up,Right,Down,Left,Use,Stop};
struct Rail {int a,b,gate=0;};
struct Cut {
    int crew[2],levers[3];
    Rail links[23];
};
struct Cart {
    int pos=dock,onboard=0,points=0;
    int code()const{return pos+21*(onboard+points*4);}
    static Cart from(int k){return {k%21,(k/21)%4,k/84};}
    bool connected(Rail rail)const;
};
const Cut& map(int id);
bool valid(int trip,int code);
bool move(int id,Cart&,Step);
Step guide(int id,Cart car);
int lever(int id,int pos);
int pickup(int id,Cart car);
int delivered(const Game&);
bool ready(const Game&);
void place(Room&);
void use(Game&,int);
void input(Game&,const Input&);
QuestView quest(const Game&);
std::string marker(const Game&,int post);
std::string header(const Game&,int trip);
std::string caption(const Game&);
std::string action(const Game&);
std::string hint(const Game&);
std::string callout(const Game&);
}
}
