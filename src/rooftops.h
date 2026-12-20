#pragma once
#include <array>
#include <string>

namespace sf {
struct Game;
struct Input;
struct Room;
struct Object;
namespace loft {
// Negative rows are a continuation of the very same mainland. Existing
// save coordinates, wells, circuits and all the gate stones keep their ids.
constexpr int top=-55,count=7;
enum Air {Common, Sun, Moon};
struct Thermal {
    int col,low,high;
    Air wind;
    int twist=0;
    int x(int d,int py)const;
    int radius()const{return wind==Common?63:50;}
    bool in(bool shade)const{return wind==Common||(wind==Moon)==shade;}
};
struct Shelf {int col,row,radius;Air wind=Common;};
struct Reach {
    std::array<Thermal,5> air;
    Shelf nest;
    std::array<Shelf,3> roofs;
};
const Reach& place(int d);
bool enabled(const Room& m);
bool airborne(const Game& g);
void build(Room&);
struct Kite {
    bool unfolded=false;
    float automatic=0,lift=0,whistle=0,roll=0;
    int vent=-1;
};
void postscript(Game&);
void sail(Game&,const Input&);
void use(Game&,const Object&);
void input(Game&,const Input&);
std::string label(const Game&,const Object&);
std::string title(const Game&,int d);
std::string mail(const Game&,int d,int side);
std::string placeName(const Game&,int d);
std::string skyCue(const Game&);
int district(float px);
bool received(const Game&,int d);
int total(const Game&);
bool reply(const Game&);
constexpr int x(int d,int col){return 1280*d+16*col+8;}
}
}
