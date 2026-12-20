#pragma once
#include <algorithm>
#include <cmath>

namespace sf {
struct Game;
struct Room;
namespace arc {
// The centre of each foot follows the very same continuous profile used
// by the artist. Both ends meet a real landing, an arch or a pier on shore.
enum Material { Slip, Store, Falcon, Channel, Folio, Choir, Ladle, Mill, Crown, Grove, Strait, count };
struct Profile {
    int from,to,rise;
    float height(float q)const{return from+(to-from)*q-4*rise*q*(1-q);}
};
struct Span {
    int d,left,right;
    Profile a,b;
    int start()const{return d*1280+left;}
    int end()const{return d*1280+right;}
    const Profile& shape(bool soul)const{return soul?b:a;}
    float parameter(float x)const{return std::clamp((x-start())/float(right-left),0.f,1.f);}
    float at(float x,bool soul)const{return shape(soul).height(parameter(x));}
};
inline constexpr Span bridges[]={
    // Last ordinary landing at the inn, to the two bell galleries.
    {0,272,464,{256,208,-24},{256,112,6}},
    // The fish shop and the covered stalls, east of the shipyard.
    {0,592,736,{304,352,-10},{208,352,31}},
    // The falcons' half-collapsed practice bridge.
    {1,240,368,{256,160,10},{256,256,-19}},
    // Watercourses serving the scriptorium and the western reading room.
    {2,240,464,{160,112,44},{256,208,-16}},
    {2,608,864,{208,256,-22},{112,256,17}},
    // The pointed vault rides well above the rose window.
    {3,400,752,{112,160,82},{112,160,30}},
    // Casting lip and the loading crane, separated by the pouring floor.
    {4,240,368,{256,160,-8},{256,256,26}},
    {4,608,848,{160,160,-48},{160,256,-14}},
    // The causeway broken off the west rampart.
    {5,240,368,{160,64,6},{256,160,4}},
    // Old orchards and the morning boats.
    {6,208,464,{352,224,-28},{352,128,4}},
    {6,608,1032,{224,288,-21},{128,288,41}},
};
static_assert(sizeof(bridges)/sizeof(*bridges)==count);
constexpr int first[]={0,2,3,5,6,8,9,count};
inline int zone(float x){return std::clamp(int(x/1280.f),0,6);}
bool onBank(const Game&,float x,float y);
bool landing(const Game&,float fromX,float fromY,float x,float& dest);
}
}
