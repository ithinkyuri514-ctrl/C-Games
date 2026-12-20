#include "game.h"
#include "liquids.h"
#include <algorithm>
#include <array>
#include <cmath>

// The dry gallery of the western spillway. A damaged drawbridge, not an
// arbitrary quest gate, is what stops a loaded stretcher from reaching the pier.
namespace sf::west {
using city::tr;
namespace {
using T=TileKind;
constexpr int w=224,h=69;
constexpr int pos(int col){return col*Tile+8;}
constexpr int row(int y){return y*Tile;}
struct Fixture {int id,x,y;city::Words name;};
constexpr Fixture fixtures[]={
    {Hatch,0,0,{"西渠检修门","Service hatch"}},
    {Back,6,32,{"回档案所","Archive ladder"}},
    {Nurse,16,32,{"护士长 · 柳","Willow, head nurse"}},
    {Bed,24,32,{"十七床 · 林的残影","Bed 17 / Lin"}},
    {Wall,34,32,{"墙上的北山","The painted pass"}},
    {Upper,54,23,{"桥顶 · 撤栏绞盘","Winch over the bridge"}},
    {Spool,49,14,{"旧吊带的锁扣","Old sling buckle"}},
    {Relief,67,32,{"桥头的检修图","Bridge diagram"}},
    {Catch,61,48,{"西桥脚 · 铁棘爪","West pier / Pawl"}},
    {Lower,98,48,{"东桥脚 · 最后一次试抬","East pier / The trial lift"}},
    {Stove,119,32,{"值夜炉 · 休息","Night stove / Rest"}},
    {Siren,168,32,{"出船信号","Call a boat"}},
    {Ferry,184,32,{"乘船去大教堂","Boat to the cathedral"}},
    {Last,192,32,{"接船员 · 燕青","Yen, ferryman"}}
};
static_assert(std::size(fixtures)==Count);
constexpr int foes=11;
void put(Room& m,int x,int y,T tile){m.tiles[y*m.w+x]=tile;}
void path(Room& m,int a,int b,int y,T tile=T::Platform){
    for(int x=a;x<=b;x++)put(m,x,y,tile);
}
void bridge(Room& m){
    // One-way timbers leave both maintenance ladders usable after repair.
    for(int x=gap;x<farBank;x++)put(m,x,deck,T::Platform);
}
void signal(Game& g,int flag){
    g.save.bell.district|=flag;
    g.progressDirty=true;
}
void save(Game& g,int flag){
    signal(g,flag);g.writeSave();
}
void setCamp(Game& g){
    g.player.hp=g.player.maxHp;g.player.energy=g.player.maxEnergy;g.player.flasks=3;
    g.player.invuln=1;
}
void leave(Game& g,bool boat){
    g.save.bell.district&=~Inside;
    g.investigation={};g.spirit=false;g.clinic={};
    g.enterRoom(0,boat?exitX:hubX,boat?exitY:hubY);
    g.writeSave();g.sound(4);
    if(boat)g.notify(tr(g,"趁换班船离岸。大教堂的铜管正在发烫。","You land by the cathedral. The speaking pipe is hot."),4);
}
void layout(Game& g){
    auto& rooms=g.rooms;
    int n=int(rooms.size());
    if(n<=room)rooms.resize(room+1);
    for(int i=n;i<room;i++){rooms[i].id=i;rooms[i].playable=false;}
    auto& m=rooms[room];m=Room{};m.id=room;m.w=w;m.h=h;m.biome=2;
    m.name="THE WEST INFIRMARY";m.subtitle="The dry gallery of Gate One";
    m.tiles.assign(w*h,T::Air);
    for(int x=0;x<w;x++){
        int floor=surface(x);
        for(int y=floor;y<h;y++)put(m,x,y,T::Stone);
        // Soot-black arches stop short of both daylight wells.
        int ceiling=2+(x*37%13)/5+int(2*std::cos(x*.20));
        if(x<38||x>=118)ceiling+=6+int(3*std::sin(x*.18));
        if(x>=134&&x<173)ceiling=7+int(3*std::cos((x-134)*.32));
        if(x>=173)ceiling=std::max(0,12-(x-173)*2);
        if(x<2||x>=w-2)ceiling=h;
        for(int y=0;y<ceiling;y++)put(m,x,y,T::Stone);
        if(x>=43&&x<=119){
            int top=39+int(2*std::sin(.27*x))+std::max({0,48-x,x-113});
            int bottom=anchor(x);
            if(x>=gap&&x<farBank)top=deck;
            for(int y=top;y<bottom;y++)put(m,x,y,T::Air);
        }
    }
    // The physical hoist rises in three flights. In the earlier gallery,
    // two more gantries carry the empty sling into the rafters.
    path(m,38,44,29);path(m,44,50,26);path(m,48,59,23);
    path(m,59,64,26);path(m,64,67,29);
    path(m,46,51,20,T::Spirit);path(m,42,46,17,T::Spirit);path(m,46,53,14,T::Spirit);
    path(m,52,58,10,T::Material);
    path(m,106,112,29);path(m,100,106,26);path(m,94,101,23,T::Material);
    path(m,104,110,23,T::Spirit);path(m,108,114,20,T::Spirit);
    path(m,96,104,17,T::Spirit);
    // The bridge exists only in the old route until both railings fold.
    if(has(g,Fitted))bridge(m);
    else{
        path(m,71,74,32,T::Spirit);path(m,78,82,30,T::Spirit);path(m,87,90,32,T::Spirit);
    }
    for(int step=0;step<5;step++){
        int l=71+(step%2)*3,r=90-(step%2)*3;
        path(m,l,l+3,35+step*3);path(m,r-3,r,35+step*3);
    }
    // The undercroft has a spring, with dry service wings on either side.
    for(int y=50;y<=56;y++)for(int x=76;x<=85;x++){
        bool border=x==76||x==85||y==56||y-50>=std::min(6,2+std::min(x-76,85-x));
        put(m,x,y,border?T::Stone:T::Air);
    }
    fillBasin(m,{76,85,50,56},50);
    for(int y=41;y<48;y++)put(m,55,y,T::Material);
    for(int y=39;y<47;y++)put(m,108,y,T::Spirit);
    path(m,45,51,42);path(m,111,116,43);
    for(int x:{46,47,52,69,70,92,93,107,111,112}){
        int y=anchor(x)-1;
        if(m.at(x,y)==T::Air&&m.at(x,y+1)==T::Stone)put(m,x,y,T::Thorns);
    }
    // A pair of short iron balconies give alternatives to dashing through
    // the crane. They don't obstruct bodies moving underneath.
    path(m,134,141,28);path(m,158,165,28);
    path(m,142,146,25,T::Material);path(m,153,157,25,T::Spirit);
    fillBasin(m,{194,220,32,43},32);
    for(int i=1;i<Count;i++){
        auto& f=fixtures[i];Object o;o.kind=ObjectKind::Sluice;o.id=f.id;o.x=float(pos(f.x));o.y=float(row(f.y));
        o.label=f.name.en;m.objects.push_back(o);
    }
    auto add=[&](int x,int y,int kind){
        m.spawns.push_back({float(pos(x)),float(row(y)),kind,first+int(m.spawns.size())});
    };
    add(45,26,4);add(61,23,2);add(52,47,3);add(71,44,7);add(87,49,4);
    add(104,48,1);add(98,29,2);add(110,32,4);add(125,31,1);add(101,22,7);
    add(151,32,guardian);
}
}
int surface(int x){
    if(x>=195&&x<=219)return 34+std::min({x-195,219-x,8});
    if(x<5)return 32-(5-x)/2;
    if(x>=gap&&x<farBank)return 50;
    if(x>=38&&x<=55)return deck-std::min({1,(x-38)/3,(55-x)/3});
    if(x>=95&&x<117)return deck+std::min({2,(x-95)/3,(116-x)/3});
    if(x>123&&x<=132)return deck-std::min(1,std::min(x-123,132-x)/2);
    return deck;
}
int anchor(int x){
    if(x>=71&&x<91)return 50;
    if(x==70||x==91)return 49;
    if(x>=47&&x<56)return 48-(55-x)/3;
    if(x>=109&&x<=117)return 48-(x-109)/3;
    return 48;
}
bool has(const Game& g,int flag){return (g.save.bell.district&flag)==flag;}
bool valid(const Save& s){
    int a=s.bell.district,k=s.bell.tales;
    if(a>=bell::bit(12)||k>=bell::bit(foes))return false;
    if((a||k)&&!s.bell.fixed(bell::Drain))return false;
    if((a&Inside)&&(s.room||s.city.inside||s.funerals.inside))return false;
    if(bool(a&Cleared)!=bool(k&bell::bit(foes-1)))return false;
    if((a&Fitted)&&((a&(Witness|Released))!=(Witness|Released)))return false;
    if((a&Safe)&&((a&(Fitted|Cleared))!=(Fitted|Cleared)))return false;
    if((a&Farewell)&&!(a&Safe))return false;
    return true;
}
void place(Room& m){
    if(m.id)return;
    Object o;o.kind=ObjectKind::Sluice;o.id=Hatch;o.x=hubX;o.y=hubY;
    o.label=fixtures[Hatch].name.en;m.objects.push_back(o);
}
void enter(Game& g,bool rejoin){
    if(!g.save.bell.fixed(bell::Drain))return;
    layout(g);g.clinic={};g.investigation={};g.spirit=false;
    bool camp=rejoin&&has(g,Camp);
    g.enterRoom(room,float(pos(camp?119:8)),row(deck));
    g.mode=Mode::Playing;g.save.bell.district|=Inside;g.save.visited[room]=true;
    if(!rejoin){
        if(!has(g,Safe))g.save.trackedQuest=watch;
        g.sound(4);g.writeSave();
    }
}
void restore(Game& g){if(has(g,Inside))enter(g,true);}
void respawn(Game& g){
    g.player=Player{};g.player.body=g.save.body;g.player.soul=g.save.soul;g.player.weapon=g.save.weapon;
    g.applyTraits();enter(g,true);setCamp(g);
    g.notify(tr(g,"灯芯又亮了。放下的桥和挪开的病床都还在。","The wick catches. Every repair holds."),4);
}
bool defeated(const Game& g,const Spawn& s){
    return s.id>=first&&s.id<first+foes&&(g.save.bell.tales&bell::bit(s.id-first));
}
bool alert(const Game& g){
    return g.roomId!=room||(g.player.x>pos(130)&&g.player.x<pos(174)&&g.player.y>row(17));
}
void killed(Game& g,const Enemy& e){
    if(g.roomId!=room||e.id<first||e.id>=first+foes)return;
    g.save.bell.tales|=bell::bit(e.id-first);
    if(e.kind==guardian){
        signal(g,Cleared);g.sound(9);g.shake=5;
        for(auto& p:g.projectiles)if(p.hostile)p.life=0;
        g.announceQuest(tr(g,"吊钩垂下来了。东头的信号台可以用了。","The hook drops. The pier signals are clear."));
    }
}
#include "west_story.inc"
#include "west_crane.inc"
}
