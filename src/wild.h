#pragma once
#include "chronicle.h"
#include <array>
#include <cstdint>

namespace sf::wild {
constexpr int species=16, ordinary=9+species, rulers=3+city::districtCount+8+1;
constexpr int entries=ordinary+rulers;
enum Breed {Leech, Shell, Bloom, Owl, Banner, Salamander, Ray, Sexton, Hart, Fox, Usurer, Puppet, Railjaw, Rivet, Kite, Shroud};
struct FieldNotes {
    city::Words name,lore,tactic;
    int drop=-1;
};
struct Twins {
    Breed living,echo;
    city::Words name,record;
};
constexpr int pairs=8;
int thread(int breed);
const Twins& pairAt(int id);
void shift(Game&,bool inCombat);
float unravel(Game&,Enemy&,float damage);
struct FieldLog {
    bool open=false,threadPage=false;
    int selected=0;
    float announce=0;
    int newest=-1;
};
struct Rite {
    float delay=2.6f,elapsed=0;
    float ox=0,oy=0,x=0,y=0,seal=0;
    int dir=1,form=0;
    bool active=false,spirit=false;
};
struct Strike {
    float x,y,x2,y2,radius,start,duration;
    int kind;
    bool live(float t)const{return t>=start&&t<start+duration;}
    bool visible(float t)const{return t>=start-1.2f&&t<start+duration;}
};
struct Volley {
    std::array<Strike,16> attacks{};
    int size=0;
    float end=0;
    void add(float x,float y,float u,float v,float w,float at,float duration,int kind);
    bool touches(int i,float x,float y,float radius)const;
};
int index(const Enemy&);
const FieldNotes& notes(int k);
city::Words signature(int index);
void assign(Game&,Enemy&);
void sight(Game&,const Enemy&);
void trophy(Game&,const Enemy&);
void behave(Game&,Enemy&,float slow);
float affinity(const Game&,const Enemy&,float dmg,int element);

void ritual(Game&,Enemy&,const Input&);
Volley pattern(const Enemy&);
bool menu(Game&,const Input&);
}
