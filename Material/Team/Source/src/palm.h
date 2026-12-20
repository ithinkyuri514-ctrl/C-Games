#pragma once
#include "chronicle.h"
#include <string>

namespace sf {
struct Game;
struct Save;
struct Object;
struct Input;
namespace palm {
constexpr int scenes=5,paths=2*scenes;
struct Trace {
    float ink[2]{}; // Length already traced on each side, in drawing space.
    float rise=0;
    bool guided=false;
};
struct Mark {int x,y;};
struct Stroke {
    const Mark* path;
    int count;
    float length;
    Mark point(float distance)const;
};
const Stroke& glyph(int scene,bool shade);
struct Message {
    city::Words gesture,sign,answer,after;
};
struct Moment {
    city::Words title,calling;
    Message matter,spirit;
    const Message& reply(bool shade)const{return shade?spirit:matter;}
};
const Moment& entry(int scene);
int chapter(const Game&,int place);
int choice(const Save&,int chapter);
std::string caption(const Game&,int stage,int page,bool shade);
std::string label(const Game&,int place);
city::Words bedsideWords(const Game&);
std::string bedside(const Game&);
bool hidden(const Game&,int place);
bool valid(const Save&);
void begin(Game&,const Object&);
void input(Game&,const Input&);
constexpr int originX=-312,originY=-90,scale=5;
constexpr int onScreenX(int a){return originX+scale*a;}
constexpr int onScreenY(int a){return originY+scale*a;}
}
}
