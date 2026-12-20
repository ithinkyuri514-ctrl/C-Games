#include "game.h"
#include "grade.h"
#include "stairs.h"
#include "roots.h"
#include "liquids.h"
#include <algorithm>
#include <cmath>

namespace sf {

TileKind Room::at(int x,int y) const {
    if (x<0 || x>=w || y>=h) return TileKind::Stone;
    if(y<0){
        if(y<loft::top||!loft::enabled(*this))return TileKind::Stone;
        return sky[size_t((y-loft::top)*w+x)];
    }
    return tiles[static_cast<size_t>(y*w+x)];
}

Rect Enemy::rect() const {
    if (kind>=10) return {x-17,y-42,34,42};
    if (kind==3) return {x-11,y-30,22,30};
    if (kind==2) return {x-9,y-17,18,17};
    return {x-7,y-22,14,22};
}

const char* bodyName(Body b) {
    switch(b) {
        case Body::Moth: return "ASHWING";
        case Body::Revenant: return "REVENANT";
        case Body::Eel: return "ABYSSAL";
        case Body::Lynx:return "DUSK LYNX";
        case Body::Basalt:return "BASALT";
        case Body::Rowan:return "ROWAN";
        case Body::Drake:return "CINDER DRAKE";
        default: return "VESSEL";
    }
}

const char* soulName(Soul s) {
    switch(s) {
        case Soul::Storm:return "STORM";
        case Soul::Frost:return "FROST";
        case Soul::Venom:return "VENOM";
        case Soul::Grave:return "GRAVE";
        case Soul::Void:return "VOID";
        case Soul::Radiance:return "VIGIL";
        case Soul::Briar:return "BRIAR";
        case Soul::Comet:return "COMET";
        case Soul::Echo:return "ECHO";
        default:return "EMBER";
    }
}

int mainOffset(int oldRoom) {
    switch(oldRoom){
        case 0:case 7:return 0;
        case 1:return 1280;
        case 2:case 10:return 2560;
        case 3:return 3840;
        case 9:return 5120;
        case 5:return 6400;
        case 12:return 7680;
        default:return -1;
    }
}

const std::vector<Trait>& traitCatalog() {
    // The index is a stable save-file identifier. Append new traits; do not reorder.
    static const std::vector<Trait> traits {
        {"Predator's Memory", "+20% weapon damage. The hand remembers.",0,0.20f},
        {"Iron Marrow", "+30 maximum health. Bone outlasts belief.",1,30.0f},
        {"Hollow Vessel", "+30 maximum soul energy.",2,30.0f},
        {"Frugal Flame", "Spells consume 25% less soul energy.",3,0.25f},
        {"Blood Covenant", "Melee strikes restore a little health.",4,2.0f},
        {"Thunderstep", "Dashing releases a damaging shock pulse.",5,12.0f},
        {"Rime Hunter", "Deal +40% damage to chilled enemies.",6,0.40f},
        {"Skyborn", "Deal +30% damage while airborne.",7,0.30f},
        {"Last Kindness", "Defeating an enemy restores 8 health.",8,8.0f},
        {"Soul Spring", "Recover soul energy 40% faster.",9,0.40f},
        {"Grieving Thorns", "Enemies that hurt you take 10 damage.",10,10.0f},
        {"Restless Feet", "+15% movement speed.",11,0.15f}
    };
    return traits;
}

namespace {
Room room(int id,const char* name,const char* subtitle,int biome,int mx,int my) {
    Room r;r.id=id;r.w=60;r.h=26;r.biome=biome;r.name=name;r.subtitle=subtitle;r.mapX=mx;r.mapY=my;
    r.tiles.resize(r.w*r.h,TileKind::Air);
    for(int y=0;y<r.h;++y) for(int x=0;x<r.w;++x) {
        if(x==0 || x==r.w-1 || y==0 || y>=22) r.tiles[y*r.w+x]=TileKind::Stone;
    }
    return r;
}
void block(Room&r,int x,int y,int w,int h,TileKind kind=TileKind::Stone) {
    for(int j=std::max(0,y);j<std::min(r.h,y+h);++j)
        for(int i=std::max(0,x);i<std::min(r.w,x+w);++i) r.tiles[j*r.w+i]=kind;
}
void shelf(Room&r,int x,int y,int w,TileKind k=TileKind::Platform) {block(r,x,y,w,1,k);}
void object(Room&r,ObjectKind kind,float x,float y,int id,const char* label,const char* text="",int requirement=0) {
    Object o;o.kind=kind;o.x=x;o.y=y;o.id=id;o.label=label;o.text=text;o.requirement=requirement;r.objects.push_back(o);
}
void door(Room&r,float x,float y,int target,float tx,float ty,const char* label,int requirement=0,const char* hint="") {
    Object o;o.kind=ObjectKind::Door;o.x=x;o.y=y;o.targetRoom=target;o.targetX=tx;o.targetY=ty;
    o.id=target;o.label=label;o.requirement=requirement;o.text=hint;r.objects.push_back(o);
}
void enemy(Room&r,float x,float y,int kind,int id) {r.spawns.push_back({x,y,kind,id});}

// Rebuild the old floating-platform layouts as continuous geological volumes.
// Existing collectible identifiers survive; authored coordinates migrate once.
void naturalTerrain(Room& r,bool migrate=true) {
    if(migrate){
        for(auto&o:r.objects){o.x*=1.2f;o.y+=96;if(o.kind==ObjectKind::Door){o.targetX*=1.2f;o.targetY+=96;}}
        for(auto&s:r.spawns){s.x*=1.2f;s.y+=96;}
    }
    r.w=80;r.h=44;r.tiles.assign(r.w*r.h,TileKind::Air);
    std::array<int,80> surface{};
    for(int x=0;x<r.w;x++){
        int floor=28;
        if(x>=18&&x<23)floor=25;
        else if(x>=23&&x<28)floor=22;
        else if(x>=28&&x<33)floor=19;
        else if(x>=33&&x<38)floor=22;
        else if(x>=38&&x<43)floor=25;
        if(r.id==2||r.id==10){
            floor=28;
            if(x>=22&&x<=52)floor=32;
            if(x>=24&&x<=28)floor=25;
            if(x>=29&&x<=33)floor=22;
            if(x>=34&&x<=38)floor=19;
            if(x==22||x==23||x==51||x==52)floor=30;
        }
        surface[x]=floor;
        block(r,x,floor,1,r.h-floor,TileKind::Stone);
    }
    // The lower chamber is a carved void within the mountain, with a scalloped
    // roof, wide walking floor and solid overburden. Both ends lead to real stairs.
    for(int x=8;x<=61;x++){
        int roof=34+((x/5+r.id)%3);
        block(r,x,roof,1,42-roof,TileKind::Air);
        if(x%13==3)block(r,x,roof,1,2,TileKind::Stone);
    }
    // A diagonally carved stair tunnel descends leftward from the surface lip
    // at x1184. Every rise and tread is 32px; no acquired form is needed to exit.
    // The far end of each cavern connects to other regions through authored doors.
    for(int i=0;i<8;i++){
        int x=72-i*2,floor=28+i*2;
        block(r,x,floor-5,2,5,TileKind::Air);
        block(r,x,floor,2,r.h-floor,TileKind::Stone);
    }
    // Liquid is settled only after the galleries, shafts and seals are cut.
    auto ground=[&](float x){int tx=std::clamp(int(x/Tile),1,78),y=surface[tx];while(y<43&&r.at(tx,y)!=TileKind::Stone)y++;return float(y*Tile);};
    if(migrate){
        for(auto&o:r.objects){
            bool cave=(o.kind==ObjectKind::Memory&&(o.id&1)&&o.id!=13)||(o.kind==ObjectKind::Reliquary&&(o.id&1)&&o.id!=43);
            o.y=cave?672.f:ground(o.x);
            if(cave){o.x=std::clamp(o.x,400.f,920.f);}
        }
        for(auto&s:r.spawns){if(s.kind==2)s.y=ground(s.x)-70;else s.y=ground(s.x);}
    }
    // Eroded ceiling pockets make the old interiors feel excavated, rather than
    // a repeated grid of suspended ledges. The sky remains open over the route.
    if(r.id==4||r.id==6||r.id==10||r.id==12){
        for(int x=2;x<78;x++){int roof=3+((x/7+r.id)%3);block(r,x,1,1,roof,TileKind::Stone);}
    }
    if(r.id==0){
        // Matter and spirit are equally exclusive; neutral bedrock persists.
        shelf(r,23,21,5,TileKind::Material);shelf(r,34,17,6,TileKind::Spirit);
        // A sealed hollow within the central rock mass, not a floating cage.
        block(r,30,20,6,5,TileKind::Air);block(r,29,19,1,6,TileKind::Material);
        block(r,36,19,1,6,TileKind::Material);shelf(r,29,19,8,TileKind::Material);
        block(r,30,25,6,1,TileKind::Stone);
        for(auto&o:r.objects)if(o.kind==ObjectKind::Reliquary&&o.id==43){o.x=528;o.y=400;}
        for(auto&o:r.objects)if(o.kind==ObjectKind::Door&&o.targetRoom==4){o.x=896;o.y=672;}
    }
    if(r.id==2){
        for(auto&o:r.objects){
            if(o.kind==ObjectKind::BodyShrine){o.x=736;o.y=512;}
            if(o.kind==ObjectKind::SoulShrine){o.x=800;o.y=512;}
            if(o.kind==ObjectKind::Reliquary&&o.id==32){o.x=656;o.y=512;}
            if(o.kind==ObjectKind::Memory&&o.id==12){o.x=448;o.y=400;}
            if(o.kind==ObjectKind::Memory&&o.id==13){o.x=576;o.y=304;}
        }
    }
    if(r.id==4||r.id==9){block(r,54,36,1,6,TileKind::Material);}
    if(r.id==4){for(auto&o:r.objects)if(o.kind==ObjectKind::Reliquary&&o.id==34){o.x=512;o.y=304;}}
    if(r.id==8){
        // A rock buttress and observatory ruin support the two resonators.
        // Only the connecting blue bridge is suspended, intentionally magical.
        block(r,22,21,5,7,TileKind::Stone);shelf(r,22,20,5,TileKind::Material);
        block(r,44,20,7,8,TileKind::Stone);block(r,46,18,5,2,TileKind::Stone);
        block(r,44,25,6,3,TileKind::Air);shelf(r,38,20,6,TileKind::Spirit);
        shelf(r,46,17,5,TileKind::Spirit);
        for(auto&o:r.objects)if(o.kind==ObjectKind::Resonator){o.x=o.id==0?384:776;o.y=o.id==0?320:272;}
    }
    // Solid world perimeter; the visible cavern floor is y672, not the void.
    block(r,0,0,1,r.h,TileKind::Stone);block(r,r.w-1,0,1,r.h,TileKind::Stone);
    block(r,0,r.h-1,r.w,1,TileKind::Stone);

}

// The mainland is an inhabited landscape built over successive buried cities.
// Keep saved surface coordinates, then cut new strata below the old catacombs.
// The two descent/return shafts in each stratum form short local loops rather
// than another set of competing campaign branches. Every shaft is traversable
// by a Vessel. The natural growths have a common rise and a clear fall lane.
void layeredMainland(Room& r) {
    r.h=84;r.tiles.resize(size_t(r.w*r.h),TileKind::Stone);
    auto shaft=[&](const roots::Run& a){
        int x=a.left;
        block(r,x,a.lip-4,8,a.bed-a.lip+4,TileKind::Air);
        for(int n=0;n<a.count();n++){
            int y=a.lip+n*3;
            int growth=n?(int((n*11u+x*7u+a.genus*n*2u)%4)-1):0;
            // The east ladder meets the old stair. Do not narrow its first
            // pair of pads: they catch a running jump from the lip.
            if(a.lip==42&&x%80==48&&n<=2)growth=0;
            int first=n%2?x+5:x-growth;
            int w=3+growth;
            for(int u=first;u<first+w;u++)
                if(r.at(u,y)==TileKind::Air)shelf(r,u,y,1);
        }
        shelf(r,x+5,a.lip,3);
    };
    const std::array<int,7> source{0,1,2,3,9,5,12};
    for(int district=0;district<7;district++){
        const int origin=district*80;
        // Subsided workshops: roofs and floors vary independently, so the
        // player encounters vaults, lowered passages and raised stone islands.
        for(int x=7;x<=69;x++){
            int roof=47+(x/9+district)%3;
            int floor=59+(x/11+district)%3;
            if(district==2){roof=46+(x/12)%2;floor=61;}
            if(district==3){roof=46+(x%18<4?3:0);floor=60;}
            if(district==4){roof=48+(x/8)%2;floor=60+(x>40?1:0);}
            block(r,origin+x,roof,1,floor-roof,TileKind::Air);
            if(x%17==5)block(r,origin+x,roof,2,2,TileKind::Stone);
        }
        // An independent deeper chamber is not just another flat corridor:
        // cathedral crypts have ribbed roofs, the archive has a drowned basin,
        // and the kiln leaves ash islands above a reservoir of spent fuel.
        for(int x=16;x<=70;x++){
            int roof=66+(x/8+district)%3;
            int floor=79+(x/13+district)%2;
            if(district==2){roof=65+(x/9)%3;floor=81;}
            if(district==3){roof=65+(x%14<3?4:0);floor=79;}
            block(r,origin+x,roof,1,floor-roof,TileKind::Air);
        }
        if(district==4)block(r,origin+38,75,3,5,TileKind::Stone);
        // Ceiling buttresses leave an unobstructed lower walking passage.
        block(r,origin+33,48,2,7,TileKind::Stone);
        block(r,origin+45,67,2,7,TileKind::Stone);
        shelf(r,origin+23,54,6,TileKind::Material);
        shelf(r,origin+36,52,5,TileKind::Spirit);
        shelf(r,origin+49,54,6,TileKind::Material);
        shelf(r,origin+34,74,5,TileKind::Spirit);
        shelf(r,origin+49,73,5,TileKind::Material);
        for(int j=0;j<4;++j)shaft(roots::get(district,j));
        // Permanent landings at each shaft mouth allow a deliberate choice of
        // depth, and every downward passage has a visible climbable return.
        shelf(r,origin+8,42,2);shelf(r,origin+56,42,3);
        // Repair the middle/deep floor at shaft ends: never a fall into bedrock.
        block(r,origin+9,62,8,1,TileKind::Stone);
        block(r,origin+48,62,8,1,TileKind::Stone);
        block(r,origin+21,81,8,1,TileKind::Stone);
        block(r,origin+61,81,8,1,TileKind::Stone);
        // Deep inhabitants are authored encounters, not respawning filler.
        if(district!=6){
            enemy(r,float((origin+38)*Tile+8),float((59+(38/11+district)%3)*Tile),4+district%3,200+district*3);
            enemy(r,float((origin+56)*Tile+8),float((district==2?72:74)*Tile),7,201+district*3);
            enemy(r,float((origin+54)*Tile+8),float((district==2?81:79+(54/13+district)%2)*Tile),district%2?8:5,202+district*3);
        }
        // Each deep gallery has a distinctive record or inheritance to find.
        const float rewardX=float((origin+57)*Tile+8);
        const int rewardFloor=district==2?81:79+(57/13+district)%2;
        block(r,origin+55,rewardFloor-3,5,3,TileKind::Air);
        block(r,origin+55,rewardFloor,5,1,TileKind::Stone);
        if(source[district]==0)object(r,ObjectKind::Memory,rewardX,float(rewardFloor*Tile),56,"THE WORKERS LEDGER","Seven rows. Twenty-seven night workers and an infant waiting for the last boat. Antea pricked the paper beside each name.");
        if(source[district]==2)object(r,ObjectKind::Memory,rewardX,float(rewardFloor*Tile),57,"THE FLOOD ORDER","Through the pinholes, a label reading ALREADY ABOARD pasted over STILL TO BOARD.");
        if(source[district]==9)object(r,ObjectKind::Memory,rewardX,float(rewardFloor*Tile),58,"THE UNLIT FURNACE","Twenty-eight sheltered in the cold firebox. Antea signed the back of a list hidden in the bricks. The youngest was Apricot.");
        if(district==1||district==3||district==5)object(r,ObjectKind::Reliquary,rewardX,float(rewardFloor*Tile),47+district/2,"INHERITANCE OF THE BURIED","A tool worn smooth by a hundred hands. The city beneath the city was built by people who expected to see tomorrow.");
    }
    // The archive's dry side of the reservoir is always passable without an
    // aquatic lineage; the submerged route is an optional faster crossing.
    shelf(r,2*80+30,75,5);shelf(r,2*80+39,74,5);shelf(r,2*80+48,75,5);
    object(r,ObjectKind::Sign,137,672,0,"THE SEALED WORKSHOPS","Beneath the old burial road, the city's workshops still hold their records. The left-hand shaft descends. Across the vault, another stair returns to daylight.");
    object(r,ObjectKind::Sign,2560+137,672,0,"THE LOWER SLUICES","The dry ledges mark the workers' escape route. The water below remembers the order that closed it.");
    object(r,ObjectKind::Sign,5120+137,672,0,"A FIRE NEVER LIT","The Crown counted every furnace. Here, under its oldest kiln, someone hid a hearth from the census.");
    // The two shops share an address, never an occupant. An old
    // interaction index must not turn into a purchase after shifting.
    object(r,ObjectKind::OldMarket,104,448,0,"OLD STALL");
    object(r,ObjectKind::OldMarket,5120+224,448,1,"OLD STALL");
    object(r,ObjectKind::Merchant,104,448,0,"MARA, THE ASH PEDDLER","Steel, bottled souls, and one rule: no names for sale.");
    object(r,ObjectKind::Merchant,5120+224,448,1,"MARA'S PILGRIM CACHE","A caravan can go where a king's road cannot.");
    block(r,0,0,1,r.h,TileKind::Stone);block(r,r.w-1,0,1,r.h,TileKind::Stone);
    block(r,0,r.h-1,r.w,1,TileKind::Stone);
}
}

#include "streets.inc"
#include "erosion.inc"
#include "city_world.inc"


std::vector<Room> makeWorld() {
    std::vector<Room> rooms;rooms.reserve(13);

    // 0. A safe hub teaches movement by making its first secret visible from the forge.
    //    The upper balcony is a return shortcut, so traversal unlocks change the hub too.
    Room sanctum=room(0,"CINDER SANCTUM","A borrowed body. An unfinished soul.",0,0,1);
    // The first neutral ledge is safe in both realms. The amber second stair
    // vanishes in spirit; the blue fourth stair vanishes in flesh. Neutral landings
    // allow deliberate changes, and the ground-level main route stays open.
    shelf(sanctum,8,18,5);shelf(sanctum,14,15,5,TileKind::Material);shelf(sanctum,20,12,5);
    shelf(sanctum,26,9,4,TileKind::Spirit);shelf(sanctum,32,7,6,TileKind::Material);
    shelf(sanctum,35,20,3);shelf(sanctum,38,17,4);shelf(sanctum,43,14,5);shelf(sanctum,48,11,7,TileKind::Material);
    // A complete amber cage makes disappearance useful, not merely decorative.
    // Its permanent stone floor remains safe while its walls and roof phase out.
    block(sanctum,27,16,7,1,TileKind::Stone);
    block(sanctum,26,11,1,5,TileKind::Material);block(sanctum,34,11,1,5,TileKind::Material);
    shelf(sanctum,26,11,9,TileKind::Material);
    // The old lintel and suspended ribs create a silhouette without obstructing the floor.
    block(sanctum,18,1,2,4);block(sanctum,37,1,2,5);block(sanctum,51,1,2,4);
    object(sanctum,ObjectKind::Forge,288,352,0,"SOULFORGE","Rest, reshape your body and bind a soul. Your lineage survives death.");
    object(sanctum,ObjectKind::Sign,192,352,0,"THE FIRST INSCRIPTION","A/D move. SPACE jump. J strike. K cast. SHIFT evade. E interact.");
    object(sanctum,ObjectKind::Sign,624,352,0,"A WORLD BENEATH","Amber stairs and seals exist in flesh, then vanish in spirit. Blue stairs do the reverse. Jump clear before changing realms with Q. The amber chamber above hides an inheritance.");
    object(sanctum,ObjectKind::Memory,360,192,10,"THE LEFT THUMB","Your thumb searches the pillow. Lys offers a file. The hollow in its grip fits an old callus.");
    object(sanctum,ObjectKind::Reliquary,552,112,30,"THE UNBORN INHERITANCE","No life is wasted when another remembers it.",1);
    object(sanctum,ObjectKind::Reliquary,488,256,43,"THE INHERITANCE BETWEEN","The amber walls bind flesh, never spirit. Pass through the missing wall, then remember the body that taught you to stand.");
    object(sanctum,ObjectKind::Npc,400,352,0,"LYS, THE NAMEKEEPER");
    object(sanctum,ObjectKind::Memory,736,224,19,"SURGERY LOG","Seven grafts. Eyes came last. Shut them and you see a small girl holding three fingers to a lamp.");
    door(sanctum,64,352,7,832,352,"OSSUARY EXCHANGE");
    door(sanctum,880,352,1,96,352,"ASHEN CLOISTER");
    door(sanctum,840,176,4,112,352,"ROOTBOUND HOLLOW",3,"The revenant remembers this sealed passage.");
    rooms.push_back(std::move(sanctum));

    // 1. The Warden guards the first new body. Short stair chains surround a broad arena.
    Room cloister=room(1,"ASHEN CLOISTER","The dead still keep their vows.",1,1,1);
    shelf(cloister,10,18,5);shelf(cloister,17,15,5,TileKind::Material);shelf(cloister,25,12,6);
    shelf(cloister,32,15,5,TileKind::Spirit);shelf(cloister,36,18,4);
    shelf(cloister,42,17,4);shelf(cloister,49,17,5);
    block(cloister,22,20,2,2); // A small obstacle, not a body gate.
    block(cloister,27,21,4,1,TileKind::Oil);
    block(cloister,7,1,2,5);block(cloister,25,1,2,3);block(cloister,43,1,2,5);
    // A cracked ossuary wall is a combat discovery. Its reward remains optional.
    shelf(cloister,5,12,6);block(cloister,10,10,1,2,TileKind::Breakable);
    door(cloister,64,352,0,816,352,"CINDER SANCTUM");
    door(cloister,888,352,2,96,352,"DROWNED ARCHIVE",1,"Defeat the Bell Warden and inherit its Ashwing body.");
    door(cloister,456,192,4,112,352,"ROOTBOUND HOLLOW",1,"The Ashwing lineage opens this pilgrim passage.");
    object(cloister,ObjectKind::Forge,144,352,0,"PILGRIM'S BRAZIER","A small flame remembers the greater forge.");
    object(cloister,ObjectKind::Sign,272,352,0,"THE BELL'S WARNING","The Warden raises its blade before striking. Evade through the swing, then answer.");
    object(cloister,ObjectKind::Memory,312,240,11,"THE WATCH SLIP","One, hold the bridge. Two, lead them out. Three, release. If a distress light remains, unship the low hammer.");
    object(cloister,ObjectKind::Reliquary,120,192,31,"CRACKED OSSUARY","Break the brittle stones. Borrow the courage left inside.");
    object(cloister,ObjectKind::Npc,208,352,1,"IVEN, THE LAST BELLWARD");
    object(cloister,ObjectKind::Memory,568,240,20,"THE BELLWARD COVENANT","One winter to each watch. The same tag punched year after year. Its edge has split.",5);
    enemy(cloister,352,352,0,100);enemy(cloister,472,352,0,101);
    enemy(cloister,320,240,1,102);enemy(cloister,544,208,2,103);
    enemy(cloister,720,352,10,10);
    rooms.push_back(std::move(cloister));

    // 2. Water is a combat reagent and an alternate route, rather than a timer puzzle.
    //    The dry stepping route and the flooded route both reach the far exit.
    Room archive=room(2,"DROWNED ARCHIVE","Every drowned word still has a voice.",2,2,1);
    block(archive,18,19,26,6,TileKind::Water); // Pool floor remains at row 25, y400.
    shelf(archive,17,19,4);shelf(archive,24,17,5,TileKind::Material);
    shelf(archive,31,18,5,TileKind::Spirit);shelf(archive,37,19,5);
    shelf(archive,13,15,4,TileKind::Material);shelf(archive,19,12,5);shelf(archive,27,9,5,TileKind::Spirit);
    shelf(archive,35,12,5);shelf(archive,43,15,5);shelf(archive,48,18,5);
    block(archive,9,1,2,5);block(archive,31,1,2,4);block(archive,49,1,2,5);
    // Sunken end steps keep a Vessel able to return before equipping its new body.
    block(archive,18,23,2,2,TileKind::Stone);block(archive,42,23,2,2,TileKind::Stone);
    door(archive,64,352,1,832,352,"ASHEN CLOISTER");
    door(archive,888,352,3,96,352,"VEIL CATHEDRAL",2,"Find the Abyssal body in the flooded archive.");
    object(archive,ObjectKind::Forge,144,352,0,"DROWNED BRAZIER","A flame fed by names rather than air.");
    object(archive,ObjectKind::Sign,240,352,0,"THE SUNKEN CATALOGUE","An Abyssal body sleeps below. Water carries storm magic between enemies.");
    object(archive,ObjectKind::BodyShrine,448,400,3,"ABYSSAL REMAINS","The depths are a road to those born without lungs.");
    object(archive,ObjectKind::SoulShrine,576,400,1,"STORM IN A BOTTLE","A drowned thunderstorm asks for a new voice.");
    object(archive,ObjectKind::Memory,368,192,12,"THE ARCHIVIST'S LAST WORD","Upper plan. Neris pierced the paper with her nib. A porcelain line leads from the First Kiln into the mountain. Turn both couplings together.");
    object(archive,ObjectKind::Reliquary,608,400,32,"THE DROWNED INDEX","What the sea takes, the lineage keeps.",2);
    object(archive,ObjectKind::Memory,480,144,13,"A PAGE THAT NEVER GOT WET","Lower plan, dry in a spirit wall. The outflow turns a wheel attached to the pump shaft. Replace filter every seven days.",5);
    object(archive,ObjectKind::Npc,780,352,2,"NERIS, TIDE SCRIBE");
    object(archive,ObjectKind::Memory,656,400,21,"TWO GAUGES AT ONCE","When the low bell stopped the upper pool fell and Downbell rose. This was no spill. Someone lifted the gate.",2);
    door(archive,720,240,8,96,352,"STARFALL OBSERVATORY",1,"Follow the Ashwing pilgrims above the flooded stacks.");
    enemy(archive,352,400,0,110);enemy(archive,656,400,3,111);
    enemy(archive,432,272,1,112);enemy(archive,600,230,2,113);enemy(archive,800,352,0,114);
    rooms.push_back(std::move(archive));

    // 3. Realm-specific twin balconies reward switching before the second guardian.
    Room cathedral=room(3,"VEIL CATHEDRAL","A prayer reflected becomes a command.",3,3,1);
    shelf(cathedral,10,18,5);shelf(cathedral,16,15,5,TileKind::Material);
    shelf(cathedral,23,12,7,TileKind::Spirit);shelf(cathedral,31,15,5,TileKind::Material);
    shelf(cathedral,36,18,4);shelf(cathedral,42,17,4);shelf(cathedral,50,17,4);
    block(cathedral,19,1,2,5);block(cathedral,38,1,2,6);block(cathedral,53,1,2,5);
    shelf(cathedral,7,10,6,TileKind::Spirit);shelf(cathedral,13,7,5);
    block(cathedral,25,21,3,1,TileKind::Thorns);
    door(cathedral,64,352,2,832,352,"DROWNED ARCHIVE");
    door(cathedral,888,352,5,96,352,"CROWN OF SILENCE",4,"Two guardian souls must fall before the crown will listen.");
    door(cathedral,432,192,6,96,352,"THE UNREMEMBERED GARDEN",5,"This doorway exists on the other side of death.");
    object(cathedral,ObjectKind::Forge,144,352,0,"MIRROR BRAZIER","No reflection is needed to remember a shape.");
    object(cathedral,ObjectKind::Sign,272,352,0,"MIRROR LITURGY","Shift with Q to reveal blue paths. Watch the cantor before its circle of knives.");
    object(cathedral,ObjectKind::Memory,248,112,14,"THE EXTRA VOICE","‘Wait. Hold it.’ The cantor stops to drink. Her voice continues in the pipe.");
    object(cathedral,ObjectKind::Reliquary,568,288,33,"THE UNSUNG VERSE","A moment of silence can belong to the dead.");
    object(cathedral,ObjectKind::Npc,208,352,3,"VEY, THE SPLIT CANTOR");
    object(cathedral,ObjectKind::Memory,840,272,22,"SUBSTITUTE RINGING","‘If the tower fails, the choir may ring. Await street confirmation first.’ The latter line is scraped. Ink survives in the cuts.");
    enemy(cathedral,352,352,0,120);enemy(cathedral,464,352,3,121);
    enemy(cathedral,320,240,1,122);enemy(cathedral,560,208,2,123);
    enemy(cathedral,720,352,11,11);
    rooms.push_back(std::move(cathedral));

    // 4. Optional vertical exploration: fire, broken roots and one-way-looking shortcuts.
    Room hollow=room(4,"ROOTBOUND HOLLOW","The forest grows through yesterday.",4,1,2);
    shelf(hollow,10,18,5);shelf(hollow,17,15,5);shelf(hollow,24,12,5);
    shelf(hollow,31,9,5,TileKind::Spirit);shelf(hollow,39,12,5);shelf(hollow,47,9,7);
    shelf(hollow,35,17,6);shelf(hollow,45,16,5);shelf(hollow,52,19,5);
    block(hollow,19,21,3,1,TileKind::Thorns);block(hollow,27,21,4,1,TileKind::Oil);
    block(hollow,40,21,3,1,TileKind::Thorns);block(hollow,47,10,1,3,TileKind::Breakable);
    block(hollow,8,1,2,5);block(hollow,28,1,2,4);block(hollow,43,1,2,6);
    door(hollow,64,352,1,408,192,"ASHEN CLOISTER");
    door(hollow,888,352,0,776,176,"CINDER SANCTUM",3,"A revenant can follow the roots through the sealed sanctuary wall.");
    object(hollow,ObjectKind::Forge,144,352,0,"ROOTFIRE","Even the roots remember the warmth of hands.");
    object(hollow,ObjectKind::Sign,256,352,0,"A HUNGRY FOREST","Ember ignites oil. Storm spreads through water. Frost makes a fast enemy hesitate.");
    object(hollow,ObjectKind::Memory,440,192,15,"A POT OF RUST","A row of dead plants. The one survivor grows in rust. Its roots line the pot.");
    object(hollow,ObjectKind::Reliquary,824,144,34,"SEED OF THE NEXT LIFE","A body is a season. The seed is the inheritance.",1);
    object(hollow,ObjectKind::Reliquary,616,272,35,"HEARTWOOD RELIQUARY","The forest has no use for a memory it cannot share.");
    // The thin amber root is an actual phasing wall. Revenant dash or the Veil
    // crosses it in either direction; the ground beyond it remains continuous.
    block(hollow,53,17,1,5,TileKind::Material);shelf(hollow,55,18,3);
    object(hollow,ObjectKind::Npc,208,352,4,"ORUN, ROOT-KIN GARDENER");
    object(hollow,ObjectKind::Memory,568,144,23,"THE LIVING SCREEN","Day fourteen. White roots ate the rotted screen. This morning we opened the box and found a fresh one grown inside.",5);
    object(hollow,ObjectKind::Reliquary,904,288,38,"THE AMBER HEART","A revenant slips through amber roots. Every prison has a memory of being a door.",3);
    enemy(hollow,336,352,3,130);enemy(hollow,544,352,0,131);
    enemy(hollow,768,352,3,132);enemy(hollow,432,192,1,133);
    enemy(hollow,664,208,2,134);enemy(hollow,832,144,1,135);
    rooms.push_back(std::move(hollow));

    // 5. A deliberately spacious final arena supports every body and elemental build.
    Room crown=room(5,"CROWN OF SILENCE","What remains when nothing is remembered?",5,4,1);
    shelf(crown,14,18,5);shelf(crown,23,17,5);shelf(crown,33,17,5);shelf(crown,44,17,5);
    shelf(crown,19,12,5,TileKind::Material);shelf(crown,29,10,5,TileKind::Spirit);
    shelf(crown,39,12,5,TileKind::Material);shelf(crown,50,14,5,TileKind::Spirit);
    block(crown,11,1,2,6);block(crown,28,1,2,3);block(crown,47,1,2,6);
    block(crown,31,21,2,1,TileKind::Oil);
    door(crown,64,352,3,832,352,"VEIL CATHEDRAL");
    object(crown,ObjectKind::Forge,144,352,0,"THE LAST EMBER","Make your last shape. Remember why it matters.");
    object(crown,ObjectKind::Sign,272,352,0,"THE EMPTY THRONE","The king is strongest when you stand still. Read the raised hand; keep a path to the air.");
    object(crown,ObjectKind::Memory,352,192,16,"UNDER THE CROWN","A toothed wax plate where the cushion should be. As your finger reads a groove your right hand starts to turn.");
    object(crown,ObjectKind::Memory,840,224,24,"THE STANDING ORDER","‘Repeat the last confirmed release until revoked.’ The office in charge of revocation was abolished forty years ago.",5);
    enemy(crown,448,352,0,140);enemy(crown,544,230,2,141);
    enemy(crown,720,352,12,12);
    rooms.push_back(std::move(crown));

    // 6. The hidden garden ties memory inheritance to the fiction, with a generous reward.
    Room garden=room(6,"THE UNREMEMBERED GARDEN","Some things survive by being forgotten.",6,3,0);
    shelf(garden,11,18,6);shelf(garden,20,15,5,TileKind::Spirit);
    shelf(garden,28,12,6);shelf(garden,37,15,6,TileKind::Spirit);
    shelf(garden,46,18,7);shelf(garden,28,7,7,TileKind::Spirit);
    block(garden,17,20,3,2,TileKind::Water);block(garden,39,20,4,2,TileKind::Water);
    block(garden,6,1,2,4);block(garden,52,1,2,4);
    door(garden,64,352,3,400,192,"VEIL CATHEDRAL");
    object(garden,ObjectKind::Forge,176,352,0,"GENTLE FIRE","No one has to earn the right to begin again.");
    object(garden,ObjectKind::Memory,248,288,17,"THE FIRST SOULSMITH","‘Copper can repeat me. Across the Veil someone can disagree with me. If my child asks, let him hear both.’ A foundation inscription.");
    object(garden,ObjectKind::Memory,512,192,18,"YOUR OWN HANDWRITING","‘Vey, cut it after the song. Our relay is for rescue. Send anyone asking for a gate note to me.’ Ink blurred by your own fingers.");
    object(garden,ObjectKind::Reliquary,520,112,36,"A MEMORY OF TOMORROW","An inheritance can come from a life you have not lived yet.",1);
    object(garden,ObjectKind::Reliquary,824,288,37,"THE LAST SEED","Carry this into whatever world you make next.");
    object(garden,ObjectKind::Memory,656,240,25,"THREE ACCESS HATCHES","Cut sound at the choir. Reroute at the kiln. Brake below the gate. Three hands say to leave the tools for the next shift.",5);
    door(garden,888,352,9,96,352,"THE FIRST KILN",6,"Wear a Revenant body and enter the Veil to follow the oldest flame.");
    enemy(garden,448,252,2,150);enemy(garden,680,240,2,151);
    rooms.push_back(std::move(garden));

    // 7. A living settlement among the bones: trade is conducted in remembered
    //    names, and both factions can be found away from their ruined homelands.
    Room exchange=room(7,"OSSUARY EXCHANGE","Nothing here is sold without a story.",7,0,2);
    shelf(exchange,8,18,5);shelf(exchange,15,15,5);shelf(exchange,22,12,6);
    shelf(exchange,30,15,6);shelf(exchange,38,18,5);shelf(exchange,45,15,6);
    shelf(exchange,23,7,5,TileKind::Spirit);shelf(exchange,36,9,6,TileKind::Material);
    block(exchange,11,1,2,4);block(exchange,29,1,2,5);block(exchange,47,1,2,4);
    door(exchange,888,352,0,112,352,"CINDER SANCTUM");
    object(exchange,ObjectKind::Forge,160,352,0,"THE COMMON HEARTH","A forge that belongs to everyone who remembers its fire.");
    object(exchange,ObjectKind::Npc,296,352,0,"LYS, THE NAMEKEEPER");
    object(exchange,ObjectKind::Npc,704,352,4,"ORUN, ROOT-KIN GARDENER");
    object(exchange,ObjectKind::Sign,480,352,0,"THE EXCHANGE'S ONE LAW","No names may be bought, sold or burned here. Share a story. Leave with another.");
    object(exchange,ObjectKind::Memory,408,192,26,"THE FIRST LOST ITEM","A mirror case with three green scratches. The trader carried it across seven landings for a girl who never came back.");
    object(exchange,ObjectKind::Reliquary,408,112,39,"AN UNCLAIMED HEIRLOOM","The label says: for whoever needs a second beginning.",1);
    rooms.push_back(std::move(exchange));

    // 8. Observatory ascent alternates short, reachable steps with optional
    //    Ashwing shortcuts. Its rare relic requires both realm awareness and air control.
    Room observatory=room(8,"STARFALL OBSERVATORY","The stars remember a sky we have never seen.",8,2,0);
    shelf(observatory,10,18,5);shelf(observatory,17,15,5,TileKind::Material);shelf(observatory,24,12,5,TileKind::Spirit);
    shelf(observatory,31,9,6);shelf(observatory,39,12,5,TileKind::Spirit);
    shelf(observatory,46,15,6);shelf(observatory,51,18,5);
    shelf(observatory,24,6,5,TileKind::Spirit);shelf(observatory,41,6,7);
    block(observatory,6,1,2,4);block(observatory,31,1,2,3);block(observatory,52,1,2,4);
    block(observatory,23,21,3,1,TileKind::Thorns);block(observatory,40,21,3,1,TileKind::Oil);
    door(observatory,64,352,2,704,240,"DROWNED ARCHIVE");
    door(observatory,888,352,9,112,352,"THE FORGOTTEN STAR ROAD",7,"Wake the Dawn resonator in flesh and the Dusk resonator in spirit. Together they remember a road to the First Kiln.");
    object(observatory,ObjectKind::Forge,144,352,0,"STARFIRE BRAZIER","The smallest flame is still a fallen star.");
    object(observatory,ObjectKind::Sign,272,352,0,"THE BROKEN ASTROLABE","DAWN answers only flesh on the low amber balcony. DUSK answers only spirit across the higher blue stair. Activate both with E; the eastern star road will reopen. Neutral ledges remain safe in either realm.");
    object(observatory,ObjectKind::Resonator,320,240,0,"DAWN RESONATOR","A brass sun accepts the warmth of living flesh. Its note waits for an answer across the Veil.",8);
    object(observatory,ObjectKind::Resonator,656,192,1,"DUSK RESONATOR","A silent moon accepts the touch of a wandering soul. Its echo carries the star road toward the First Kiln.",5);
    object(observatory,ObjectKind::Memory,552,144,27,"THREE DAYS EARLY","The ice wall closed three days early. The watchers kept the alarm burning half the night. No answer from court.");
    object(observatory,ObjectKind::Reliquary,760,96,40,"A CONSTELLATION OF ONE","A thousand possible lives, folded into a single point of light.",1);
    object(observatory,ObjectKind::Reliquary,432,96,42,"THE STAR THAT WAITED","It waited through three kingdoms for someone who would look up.",5);
    object(observatory,ObjectKind::Memory,680,96,50,"TWIN WATCH LIGHTS","The two watch lamps stand in different worlds. If one freezes over the other retains its last reading.");
    enemy(observatory,352,352,0,160);enemy(observatory,464,252,2,161);
    enemy(observatory,712,192,1,162);enemy(observatory,800,268,2,163);
    enemy(observatory,544,352,3,164);
    rooms.push_back(std::move(observatory));

    // 9. The first furnace is not a fourth boss: it is the hidden explanation for
    //    the entire world, reached by bringing both a body and its remembered echo.
    Room kiln=room(9,"THE FIRST KILN","Before the Crown, someone chose to share the fire.",9,4,0);
    shelf(kiln,10,18,5);shelf(kiln,17,15,6);shelf(kiln,25,12,6,TileKind::Spirit);
    shelf(kiln,33,15,5);shelf(kiln,42,18,5);shelf(kiln,49,15,6);
    block(kiln,37,16,1,6,TileKind::Material);shelf(kiln,36,9,7,TileKind::Spirit);
    block(kiln,8,1,2,5);block(kiln,27,1,2,5);block(kiln,49,1,2,5);
    block(kiln,22,21,3,1,TileKind::Oil);
    door(kiln,64,352,6,832,352,"UNREMEMBERED GARDEN");
    object(kiln,ObjectKind::Forge,176,352,0,"THE FIRST SOULFORGE","The fire was meant to carry memory, never to consume it.");
    object(kiln,ObjectKind::Npc,500,352,5,"THE WITNESS");
    object(kiln,ObjectKind::Memory,456,192,28,"THE FIRST PUMP","A gauge half your height. More small footprints at every lower reading. The last says HOME AGAIN.");
    object(kiln,ObjectKind::Memory,824,240,29,"A HAND ON THE JOINT","You returned once. As steam burst from the joint a hand in an old cuff pushed you towards the door.");
    object(kiln,ObjectKind::Memory,336,240,51,"THE FITTER","Steam has bleached your signature on the wiring plan. The acceptance stamp beside it reads HARLAN.");
    object(kiln,ObjectKind::Reliquary,664,144,41,"THE SHARED FLAME","The oldest inheritance is the decision to give the next person a chance.",5);
    enemy(kiln,336,352,3,170);enemy(kiln,688,352,3,171);
    enemy(kiln,768,256,2,172);enemy(kiln,448,264,2,173);
    rooms.push_back(std::move(kiln));

    for(auto&r:rooms)naturalTerrain(r);
    // The exchange bypasses the first guardian: bodies and bosses can now be
    // discovered in either order, while the Crown still requires both seals.
    door(rooms[7],1056,448,2,112,448,"TIDE SCRIBES' ROAD");
    door(rooms[2],160,448,7,1008,448,"OSSUARY EXCHANGE");
    door(rooms[4],560,672,10,112,448,"DROWNED WARRENS");
    door(rooms[2],704,672,10,1056,448,"DROWNED WARRENS");
    door(rooms[6],848,672,11,112,448,"PALIMPSEST CHAPEL",10,"Eight recovered memories and a spirit's touch reveal the unwritten chapel.");
    door(rooms[8],592,672,11,1056,448,"PALIMPSEST CHAPEL",10,"Eight remembered lives unlock the chapel across the Veil.");
    door(rooms[9],1056,448,12,112,448,"BEYOND THE DAWN",11,"The world beyond the kiln opens only after all three guardians fall.");

    Room warrens=room(10,"DROWNED WARRENS","The sea forgot the way out. The roots did not.",10,2,3);naturalTerrain(warrens,false);
    door(warrens,80,448,4,560,672,"ROOTBOUND HOLLOW");
    door(warrens,1104,448,2,704,672,"DROWNED ARCHIVE");
    door(warrens,832,672,11,768,672,"THE SUBMERGED SCRIPT",9,"An Abyssal body in spirit can follow the drowned writing.");
    object(warrens,ObjectKind::Forge,160,448,0,"FERRYMAN'S COAL","A small lamp kept alight for those still choosing their shore.");
    object(warrens,ObjectKind::Npc,256,448,6,"MAL, LANTERN FERRYMAN");
    object(warrens,ObjectKind::Memory,448,400,52,"ONE EMPTY SEAT","Mal leaves the stern free. Under the bridge he calls out ‘Jump!’ Overhead a chain snaps taut.");
    object(warrens,ObjectKind::Memory,512,672,53,"READ FROM BELOW","Depths written under the bridge. Only someone stooping to lift a child could see the safest way.",9);
    object(warrens,ObjectKind::Reliquary,736,512,44,"THE LANTERN'S LAST WARMTH","A light can guide another soul without deciding where it must go.");
    enemy(warrens,672,512,3,180);enemy(warrens,864,448,0,181);enemy(warrens,560,608,2,182);enemy(warrens,768,672,1,183);
    rooms.push_back(std::move(warrens));

    Room chapel=room(11,"PALIMPSEST CHAPEL","Beneath every erased prayer, another voice waits.",11,3,-1);naturalTerrain(chapel,false);
    door(chapel,80,448,6,848,672,"UNREMEMBERED GARDEN");
    door(chapel,1104,448,8,592,672,"STARFALL OBSERVATORY");
    door(chapel,768,672,10,800,672,"DROWNED WARRENS");
    object(chapel,ObjectKind::Forge,160,448,0,"THE UNWRITTEN HEARTH","A fire whose next use has not yet been decided.");
    object(chapel,ObjectKind::Npc,512,304,7,"SERA, THE UNWRITTEN");
    object(chapel,ObjectKind::Memory,672,400,54,"THE FOURTH DRAWING","Two plans torn out. An old rule remains on the binding. When the waterwheel turns, release the watch.");
    object(chapel,ObjectKind::Reliquary,512,672,45,"A PAGE FOR THE LIVING","What was erased can become a place to begin.");
    enemy(chapel,720,448,2,190);enemy(chapel,864,448,3,191);enemy(chapel,624,672,1,192);
    rooms.push_back(std::move(chapel));

    Room dawn=room(12,"BEYOND THE DAWN","The world is no longer waiting for permission.",12,5,0);naturalTerrain(dawn,false);
    door(dawn,80,448,9,1008,448,"THE FIRST KILN");
    object(dawn,ObjectKind::Forge,160,448,0,"A COMMON MORNING","The fire has crossed the threshold. Its meaning is still yours to choose.");
    object(dawn,ObjectKind::Memory,512,304,55,"THE WASHING LINE","They wring out quilts and hang them by the bank. A gap in the middle marks the landing for the last boat.");
    object(dawn,ObjectKind::Reliquary,784,672,46,"AN UNFINISHED FUTURE","Keep one possibility unspent. The next life may need it.");
    rooms.push_back(std::move(dawn));

    // 0.5: the campaign is one continuous landscape. Old source rooms remain
    // available only as migration templates; no main-road transition uses E.
    constexpr std::array<int,7> order{0,1,2,3,9,5,12};
    Room main;main.id=0;main.w=80*int(order.size());main.h=44;main.biome=0;
    main.name="THE LONG ROAD";main.subtitle="Follow the road east. Every flame remembers your return.";
    main.tiles.assign(main.w*main.h,TileKind::Air);
    for(size_t segment=0;segment<order.size();segment++){
        int sourceId=order[segment],offset=int(segment)*1280,tileOffset=int(segment)*80;
        const Room& source=rooms[sourceId];
        main.districts.push_back({sourceId,offset,1280,source.biome,source.name,source.subtitle});
        for(int y=0;y<44;y++)for(int x=0;x<80;x++)main.tiles[y*main.w+tileOffset+x]=source.at(x,y);
        for(auto o:source.objects){
            if(o.kind==ObjectKind::Door)continue;
            if(sourceId==0&&o.kind==ObjectKind::Sign)continue;
            if(o.kind==ObjectKind::Forge){o.id=sourceId;o.x=160;o.y=448;}
            if(sourceId==0&&o.kind==ObjectKind::Npc&&o.id==0){o.x=240;o.y=448;}
            if(sourceId==0&&o.kind==ObjectKind::Memory&&o.id==10)o.y=336;
            if(sourceId==0&&o.kind==ObjectKind::Sign&&o.label=="THE FIRST INSCRIPTION"){o.x=96;o.y=448;}
            o.x+=offset;main.objects.push_back(std::move(o));
        }
        for(auto s:source.spawns){s.x+=offset;main.spawns.push_back(s);}
        // A clear low pass joins neighbouring landmasses. Shared bedrock beneath
        // the pass is retained, so opening a seal never turns the floor into a pit.
        if(segment>0)block(main,tileOffset-1,1,2,27,TileKind::Air);
        if(segment+1<order.size())block(main,tileOffset+79,1,1,27,TileKind::Air);
        if(sourceId!=0&&sourceId!=12){
            // The low amber arch can be jumped or phased through. A blue upper
            // ledge appears in the opposite realm; neither blocks the clear route.
            block(main,tileOffset+16,24,1,4,TileKind::Material);
            shelf(main,tileOffset+18,22,5,TileKind::Spirit);
            shelf(main,tileOffset+23,19,4,TileKind::Material);
        }
    }
    // Preserve the market and ferryman stories without separate parallel maps.
    for(auto o:rooms[7].objects){
        if(o.kind==ObjectKind::Memory&&o.id==26){o.x=304;o.y=400;main.objects.push_back(o);}
        if(o.kind==ObjectKind::Reliquary&&o.id==39){o.x=720;o.y=672;main.objects.push_back(o);}
    }
    for(auto o:rooms[10].objects){
        if(o.kind==ObjectKind::Npc&&o.id==6){o.x=2560+240;o.y=448;main.objects.push_back(o);}
        if(o.kind==ObjectKind::Memory&&o.id==52){o.x=2560+832;o.y=480;main.objects.push_back(o);}
        if(o.kind==ObjectKind::Memory&&o.id==53){o.x=2560+592;o.y=672;main.objects.push_back(o);}
        if(o.kind==ObjectKind::Reliquary&&o.id==44){o.x=2560+896;o.y=672;main.objects.push_back(o);}
    }
    for(auto s:rooms[10].spawns)if(s.id==182||s.id==183){s.x+=2560;main.spawns.push_back(s);}
    for(auto&r:rooms){
        r.playable=r.id==4||r.id==6||r.id==8||r.id==11;
        if(!r.playable)continue;
        r.objects.erase(std::remove_if(r.objects.begin(),r.objects.end(),[](const Object&o){return o.kind==ObjectKind::Door;}),r.objects.end());
        for(auto&o:r.objects)if(o.kind==ObjectKind::Forge){o.id=r.id;o.x=160;o.y=448;}
    }
    // Each excursion is a simple bypass: a free return at the entrance and a
    // forward exit earned by clearing its native enemies. The far main-road
    // portal stays usable in reverse, so skipped guardians never strand a save.
    auto branch=[&](int side,float x,float y,float onwardX,float onwardY,const char*label,int requirement){
        door(main,x,y,side,112,448,label,requirement);
        door(rooms[side],80,448,0,x,y,"RETURN TO THE MAIN ROAD");
        door(rooms[side],1200,448,0,onwardX,onwardY,"FORWARD SHORTCUT",12);
        door(main,onwardX,onwardY,side,1200,448,label,12);
    };
    branch(4,1280+224,448,1280+800,448,"ROOTBOUND HOLLOW",0);
    branch(8,2560+320,448,3840+112,448,"STARFALL OBSERVATORY",1);
    branch(6,3840+656,400,5120+900,448,"THE UNREMEMBERED GARDEN",5);
    branch(11,5120+704,448,6400+180,448,"PALIMPSEST CHAPEL",10);
    // Resonance unlocks the observatory inheritance independently of clearing
    // enemies; the onward trail uses the same clear-room rule as every bypass.
    for(auto&o:rooms[8].objects){
        if(o.kind==ObjectKind::Reliquary&&o.id==40)o.requirement=7;
        if(o.kind==ObjectKind::Sign&&o.label=="THE BROKEN ASTROLABE")o.text="Dawn keeps the warmth of flesh. Dusk keeps its echo. Two notes awaken one forgotten inheritance.";
        if(o.kind==ObjectKind::Resonator&&o.id==1)o.text="A silent moon accepts the touch of a wandering soul. Its echo waits for the brass sun.";
    }
    layeredMainland(main);
    buildStreets(main,rooms);
    carveNewCaverns(main,rooms);
    tide::shape(main);
    // The Crown's eastern storm drain used to swallow a fighter on a
    // backward dash. A walkable grate spans it, with staggered maintenance
    // steps inside the bore. Down + Jump still opens the entire route.
    // The grates belong to the three guardians, not the ground. On
    // defeat they fold away, leaving room for the rebuilt two-level spans.
    for(int i=0;i<3;i++){
        for(int y=29;y<42;y++){
            int mid=int(stairs::drainX((y+1)*16.f,i))/16;
            block(main,mid-2,y,5,1,TileKind::Air);
        }
        for(auto lip:std::array<std::pair<int,int>,4>{{{146,31},{143,34},{141,37},{139,40}}}){
            for(int x=lip.first+160*i;x<lip.first+160*i+3;x++)
                if(main.at(x,lip.second)==TileKind::Air)
                    main.tiles[lip.second*main.w+x]=TileKind::Platform;
        }
    }
    // Seals span sky to bedrock and remain impassable in both worlds. Permanent
    // ground below each seal prevents an unlocked barrier becoming a bottomless pit.
    for(auto seal:std::array<std::pair<int,TileKind>,4>{{{158,TileKind::WardenGate},{318,TileKind::ChoirGate},{442,TileKind::ChoirGate},{478,TileKind::CrownGate}}}){
        block(main,seal.first,0,2,28,seal.second);
        block(main,seal.first,28,2,main.h-28,TileKind::Stone);
    }
    object(main,ObjectKind::Sign,2448,448,0,"THE WARDEN'S SEAL","The bell still holds its keeper's oath.");
    object(main,ObjectKind::Sign,5008,448,0,"THE CHOIR'S SEAL","The choir's last note binds this road.");
    object(main,ObjectKind::Sign,7008,400,0,"THE CHOIR'S SEAL","The choir's last note binds this road.");
    object(main,ObjectKind::Sign,7568,448,0,"THE CROWN'S SEAL","Beyond the Crown, a morning waits without a name.");
    // Recessed spring basins. Leave the shaft lanes dry and the shrine ledges intact.
    auto pool=[](Room& r,Basin b){
        block(r,b.left,b.surface,1,b.bed-b.surface+1);
        block(r,b.right,b.surface,1,b.bed-b.surface+1);
        block(r,b.left,b.bed,b.right-b.left+1,1);
        fillBasin(r,b,b.surface);
    };
    for(int id:{4,6})pool(rooms[id],{30,36,41,42});
    pool(main,{6*80+30,6*80+36,41,42});
    for(int d:{0,6}){
        int x=d*80;block(main,x+36,78,11,2,TileKind::Air);
        pool(main,{x+36,x+46,78,80});
    }
    // The lower cistern has an island-studded floor and dry masonry lips.
    block(main,160+31,76,19,5,TileKind::Air);
    for(int x:{32,39,46})block(main,160+x,79,2,2);
    pool(main,{160+30,160+50,76,81});
    pool(main,ArchivePool);
    pool(main,{160+21,160+24,28,30});
    pool(main,{160+30,160+38,40,42});
    // Oil occupies a shallow trough set into the bedrock.
    for(int a:{33,42}){
        int x=4*80+a;
        block(main,x-1,79,7,2);block(main,x,79,5,1,TileKind::Oil);
    }
    // Co-located tokens used to hide the second prompt behind the first one.
    for(auto& o:main.objects)if(o.kind==ObjectKind::Reliquary&&o.id==31)o.x=1280+480;
    for(auto& o:main.objects){
        if(o.kind==ObjectKind::Forge&&o.id==5)o.x=6400+136;
        if(o.kind==ObjectKind::Memory&&o.id==26)o.x=326;
    }
    for(auto& o:rooms[4].objects)if(o.kind==ObjectKind::Sign){o.x=333;o.y=400;}
    for(auto& o:rooms[8].objects)if(o.kind==ObjectKind::Memory&&o.id==50)o.x=852;
    // Natural ramp into a closed tidal pocket. Preserve the dry tunnel
    // under the bed and both shafts on its east and west sides.
    pool(main,{530,543,28,30});
    object(main,ObjectKind::Slipway,8400,416,0,"TOMORROW");
    tow::entrances(main);
    loft::build(main);
    ferry::place(main);
    object(main,ObjectKind::Bedside,53,448,0,"BEDSIDE");
    // Each of the first two gates has a stationary pilot line at its
    // eastern end, earthed to the same wall as the bell at the inn.
    object(main,ObjectKind::Bedside,2504,448,1,"PILOT LINE");
    object(main,ObjectKind::Bedside,5064,448,2,"PILOT LINE");
    city::addCityEntrances(main);
    relay::build(main);
    tram::place(main);
    wake::place(main);
    for(int id:{4,6,8,11})wake::place(rooms[id]);
    main.playable=true;rooms[0]=std::move(main);
    for(auto& r:rooms)if(r.playable)bell::place(r);
    return rooms;
}
}
