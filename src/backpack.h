#pragma once
#include <array>
#include <cstdint>
#include <iosfwd>
#include <map>
#include <string>
#include <vector>

namespace sf {
struct Game;
struct Enemy;
struct Input;
struct Renderer;
namespace pack {
constexpr int bodyCount=8,weaponCount=14,soulCount=10;
enum Item {
    Timber, Flint, Copper, Iron, Silver, Jade, Crystal, Dew, Reed, Morel, Lily, Flax, Fang, Cinder,
    Tea, Ether, Bread, Salve, Torch, Bomb, MirrorOil, Wind, Seed, Salt,
    Count
};
enum class Group {Goods,Workshop,Flesh,Spirit,Arms,Tickets};
constexpr int tabCount=6;
enum class Draw {Wood,Stone,Herb,Bud,Pool,Crystal};
enum class Target {None,Node,Dig,Reclaim,Protected};
enum class Edict {Removed=1,Planted,DugAndPlanted,Gathered};
struct Info {
    const char* zh;
    const char* en;
    const char* detail;
    const char* english;
    uint32_t color;
};
struct Cost {int id=0,amount=0;};
struct Recipe {
    Group group;
    int result;
    bool kiln;
    Cost costs[3];
    int count=1;
};
struct Inventory {
    std::array<int,Count> stock{};
    std::map<uint32_t,Edict> changed;
    std::array<int,4> hot{{Tea,Ether,Bomb,Wind}};
};
struct Node {
    int col,row,x,y,material,realm;
    Draw draw;
    uint32_t key;
    int richness=1;
    bool gone=false;
};
struct Spot {
    int tx=0,ty=0,index=-1;
    Target kind=Target::None;
    float x=0,y=0;
};
struct State {
    bool open=false;
    bool forge=false;
    Group tab=Group::Goods;
    int selection=0;
    std::vector<Node> flora;
    std::vector<uint8_t> seams;
    Spot aim,worked;
    int buildX=-1,buildY=-1;
    float effort=0,stroke=0,charge=0,spark=0;
    float notice=0,lamp=0,speed=0,venom=0,wings=0,armor=0,shell=0,retort=0,ward=0;
    float diskX=0,diskY=0;
    int diskDirection=1;
    std::vector<uint8_t> diskHits;
    bool needRelease=false,pickHeld=false;
    float sling=0,freeze=0,wallCd=0,stompCd=0;
    int combo=0,socket=0;
    std::string note;
    int hint=-1;
    // A session pin can follow an ingredient through ward changes.
    int pin=-1,pinX=-1,pinY=-1,pinSide=0;
    float compass=0;
};
const Info& item(int id);
const Info& gear(Group tab,int id);
const std::vector<Recipe>& book();
int slots(Group);
bool owns(const Game&,Group,int);
bool forgeNear(const Game&);
std::string name(const Game&,Group,int);
std::string detail(const Game&,Group,int);
void write(std::ostream&,const Inventory&);
bool read(std::istream&,Inventory&);
void prepare(Game&);
bool menu(Game&,const Input&);
void tick(Game&,Input&);
void locate(Game&);
int shortage(const Game&,int recipe);
int recipeFor(Group,int id);
std::string source(const Game&,Group,int id);
void selectEquipment(Game&,Group,int id);
void work(Game&,const Input&);
bool craft(Game&,int page);
bool use(Game&,int id);
void give(Game&,int id,int amount,bool show=true);
void loot(Game&,const Enemy&);
bool equip(Game&,Group,int);
int mineral(const Game&,int tx,int ty);
bool mayDig(const Game&,int tx,int ty);
bool build(Game&,int x,int y);
bool remove(Game&,int x,int y);
bool handhold(const Game&,int x,int y);
bool available(const Game&,const Node&);
void cast(Game&,const Input&,int);
void attack(Game&,const Input&,int);
bool parry(Game&,float&,float);
void mobile(Game&,const Input&);
void landed(Game&,bool wasGrounded,float falling);
void updateEffects(Game&);
}
}
