#include "game.h"
#include <algorithm>

namespace sf {

TileKind Room::at(int x,int y) const {
    if (x<0 || x>=w || y<0 || y>=h) return TileKind::Stone;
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
        default: return "VESSEL";
    }
}

const char* soulName(Soul s) {
    switch(s) {
        case Soul::Storm:return "STORM";
        case Soul::Frost:return "FROST";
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
    // Shallow pockets belong to the caves, with rock beneath every pool.
    if(r.id==2||r.id==10){
        for(int x=22;x<=52;x++)for(int y=25;y<32;y++)if(r.at(x,y)==TileKind::Air)r.tiles[y*r.w+x]=TileKind::Water;
        block(r,31,40,7,2,TileKind::Water);block(r,49,39,6,3,TileKind::Water);
    }else if(r.id==4||r.id==6||r.id==12){block(r,31,41,5,1,TileKind::Water);}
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
}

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
    object(sanctum,ObjectKind::Memory,360,192,10,"A FORGOTTEN NAME","The furnace did not make you. It found enough pieces to ask a question.");
    object(sanctum,ObjectKind::Reliquary,552,112,30,"THE UNBORN INHERITANCE","No life is wasted when another remembers it.",1);
    object(sanctum,ObjectKind::Reliquary,488,256,43,"THE INHERITANCE BETWEEN","The amber walls bind flesh, never spirit. Pass through the missing wall, then remember the body that taught you to stand.");
    object(sanctum,ObjectKind::Npc,400,352,0,"LYS, THE NAMEKEEPER");
    object(sanctum,ObjectKind::Memory,736,224,19,"THE NAMING LEDGER","The Crown counted lives as fuel. Lys kept a second ledger: not a number, but a name for every flame.");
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
    object(cloister,ObjectKind::Memory,312,240,11,"VOW OF THE FIRST GUARD","We sealed the king below the bell. Then we rang it until we forgot why.");
    object(cloister,ObjectKind::Reliquary,120,192,31,"CRACKED OSSUARY","Break the brittle stones. Borrow the courage left inside.");
    object(cloister,ObjectKind::Npc,208,352,1,"IVEN, THE LAST BELLWARD");
    object(cloister,ObjectKind::Memory,568,240,20,"THE BELLWARD COVENANT","We swore to guard the sleepers, not the throne. The king changed one word in the oath. No one noticed until the bells began to scream.",5);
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
    object(archive,ObjectKind::Memory,368,192,12,"THE ARCHIVIST'S LAST WORD","Flesh is an instrument. Soul is the player. Memory is the song that refuses to end.");
    object(archive,ObjectKind::Reliquary,608,400,32,"THE DROWNED INDEX","What the sea takes, the lineage keeps.",2);
    object(archive,ObjectKind::Memory,480,144,13,"A PAGE THAT NEVER GOT WET","The king feared death until he learned to keep only the empty crown.",5);
    object(archive,ObjectKind::Npc,780,352,2,"NERIS, TIDE SCRIBE");
    object(archive,ObjectKind::Memory,656,400,21,"THE TIDE SCRIBES' REFUSAL","Ordered to erase the dead, the scribes drowned their library instead. Ink dissolved. Memory learned to swim.",2);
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
    object(cathedral,ObjectKind::Memory,248,112,14,"THE SECOND VOICE","She sang to her reflection until one voice began to answer late.");
    object(cathedral,ObjectKind::Reliquary,568,288,33,"THE UNSUNG VERSE","A moment of silence can belong to the dead.");
    object(cathedral,ObjectKind::Npc,208,352,3,"VEY, THE SPLIT CANTOR");
    object(cathedral,ObjectKind::Memory,840,272,22,"THE MIRROR DECREE","A face was declared a possession of the Crown. Vey broke every mirror in the choir. Only the reflection behind her eyes remained.");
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
    object(hollow,ObjectKind::Memory,440,192,15,"THE GARDENER'S BARGAIN","I gave the roots my grief. They flowered with the faces of the people I had buried.");
    object(hollow,ObjectKind::Reliquary,824,144,34,"SEED OF THE NEXT LIFE","A body is a season. The seed is the inheritance.",1);
    object(hollow,ObjectKind::Reliquary,616,272,35,"HEARTWOOD RELIQUARY","The forest has no use for a memory it cannot share.");
    // The thin amber root is an actual phasing wall. Revenant dash or the Veil
    // crosses it in either direction; the ground beyond it remains continuous.
    block(hollow,53,17,1,5,TileKind::Material);shelf(hollow,55,18,3);
    object(hollow,ObjectKind::Npc,208,352,4,"ORUN, ROOT-KIN GARDENER");
    object(hollow,ObjectKind::Memory,568,144,23,"THE ROOT KIN'S FIRST SEED","The Root Kin planted bones with their names still attached. Where the Crown saw waste, a forest learned a thousand ways to be alive.",5);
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
    object(crown,ObjectKind::Memory,352,192,16,"A CROWN WITHOUT A KING","Immortality was not enough. He asked the furnace to burn away the need to live.");
    object(crown,ObjectKind::Memory,840,224,24,"THE LAST ROYAL ORDER","Let no one mourn me. Let no one name me. Let no one remember the child who was afraid of the dark.",5);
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
    object(garden,ObjectKind::Memory,248,288,17,"THE FIRST SOULSMITH","I did not build the furnace to make kings. I built it so something of us could be kind again.");
    object(garden,ObjectKind::Memory,512,192,18,"YOUR OWN HANDWRITING","If I return without my name, show me the garden. I will know what to do.");
    object(garden,ObjectKind::Reliquary,520,112,36,"A MEMORY OF TOMORROW","An inheritance can come from a life you have not lived yet.",1);
    object(garden,ObjectKind::Reliquary,824,288,37,"THE LAST SEED","Carry this into whatever world you make next.");
    object(garden,ObjectKind::Memory,656,240,25,"A MAP WITHOUT BORDERS","Bellward, Tide Scribe, Root Kin: three names for those who refused. Their roads converge beneath the first furnace.",5);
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
    object(exchange,ObjectKind::Memory,408,192,26,"THE MARKET OF LOST THINGS","The first trader offered an empty bowl and the memory of soup. By winter, the Exchange had fed forty people and taught a king what he could not own.");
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
    object(observatory,ObjectKind::Memory,552,144,27,"THE NIGHT THE STARS FELL","The Crown called it an omen. The astronomers called it a theft: every falling star was a name pulled from the furnace, searching for its owner.");
    object(observatory,ObjectKind::Reliquary,760,96,40,"A CONSTELLATION OF ONE","A thousand possible lives, folded into a single point of light.",1);
    object(observatory,ObjectKind::Reliquary,432,96,42,"THE STAR THAT WAITED","It waited through three kingdoms for someone who would look up.",5);
    object(observatory,ObjectKind::Memory,680,96,50,"TWO HALVES OF A DAWN","The astronomers split the star road between flesh and spirit so no king could claim it alone. Warmth must wake the brass sun. Memory must answer from the silent moon. Neither realm is the original; each keeps what the other cannot.");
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
    object(kiln,ObjectKind::Memory,456,192,28,"THE FIRST LIGHT","There was no king when the furnace was lit. There were only frightened people, taking turns keeping one another warm.");
    object(kiln,ObjectKind::Memory,824,240,29,"THE NAME YOU LEFT BEHIND","The handwriting is yours. I chose to forget so the Crown could not take the others with me. If you are reading this, we found our way back.");
    object(kiln,ObjectKind::Memory,336,240,51,"THE ROAD WE LEFT OPEN","Iven's order rang one final note. The Tide Scribes carried it through drowned ink. The Root Kin kept its rhythm in the roots. The star road was never an escape for one soulsmith; it was a promise that every stolen name could find a way home.");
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
    object(warrens,ObjectKind::Memory,448,400,52,"THE FERRY WITHOUT A FARE","Mal ferried names before he ferried bodies. His last passenger carried a blank page and asked to be taken somewhere the king had never imagined.");
    object(warrens,ObjectKind::Memory,512,672,53,"SALT IN THE MARGINS","The drowned scribes hid their refusal between the lines. Read it with a body that belongs to the water and a soul that belongs to neither shore.",9);
    object(warrens,ObjectKind::Reliquary,736,512,44,"THE LANTERN'S LAST WARMTH","A light can guide another soul without deciding where it must go.");
    enemy(warrens,672,512,3,180);enemy(warrens,864,448,0,181);enemy(warrens,560,608,2,182);enemy(warrens,768,672,1,183);
    rooms.push_back(std::move(warrens));

    Room chapel=room(11,"PALIMPSEST CHAPEL","Beneath every erased prayer, another voice waits.",11,3,-1);naturalTerrain(chapel,false);
    door(chapel,80,448,6,848,672,"UNREMEMBERED GARDEN");
    door(chapel,1104,448,8,592,672,"STARFALL OBSERVATORY");
    door(chapel,768,672,10,800,672,"DROWNED WARRENS");
    object(chapel,ObjectKind::Forge,160,448,0,"THE UNWRITTEN HEARTH","A fire whose next use has not yet been decided.");
    object(chapel,ObjectKind::Npc,512,304,7,"SERA, THE UNWRITTEN");
    object(chapel,ObjectKind::Memory,672,400,54,"THE FOURTH ANSWER","Neither crown nor empty throne. The city might learn to keep its fire together. Sera wrote the question where no royal ledger could reach it.");
    object(chapel,ObjectKind::Reliquary,512,672,45,"A PAGE FOR THE LIVING","What was erased can become a place to begin.");
    enemy(chapel,720,448,2,190);enemy(chapel,864,448,3,191);enemy(chapel,624,672,1,192);
    rooms.push_back(std::move(chapel));

    Room dawn=room(12,"BEYOND THE DAWN","The world is no longer waiting for permission.",12,5,0);naturalTerrain(dawn,false);
    door(dawn,80,448,9,1008,448,"THE FIRST KILN");
    object(dawn,ObjectKind::Forge,160,448,0,"A COMMON MORNING","The fire has crossed the threshold. Its meaning is still yours to choose.");
    object(dawn,ObjectKind::Memory,512,304,55,"THE DAY AFTER THE LAST PAGE","No chronicle records this morning. Someone opens a door. Someone plants a seed. Someone waits for a friend who chose to return. The world does not end where the story stops.");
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
    // Seals span sky to bedrock and remain impassable in both worlds. Permanent
    // ground below each seal prevents an unlocked barrier becoming a bottomless pit.
    for(auto seal:std::array<std::pair<int,TileKind>,4>{{{158,TileKind::WardenGate},{318,TileKind::ChoirGate},{442,TileKind::ChoirGate},{478,TileKind::CrownGate}}}){
        block(main,seal.first,0,2,28,seal.second);
        block(main,seal.first,28,2,16,TileKind::Stone);
    }
    object(main,ObjectKind::Sign,2448,448,0,"THE WARDEN'S SEAL","The bell still holds its keeper's oath.");
    object(main,ObjectKind::Sign,5008,448,0,"THE CHOIR'S SEAL","The choir's last note binds this road.");
    object(main,ObjectKind::Sign,7008,400,0,"THE CHOIR'S SEAL","The choir's last note binds this road.");
    object(main,ObjectKind::Sign,7568,448,0,"THE CROWN'S SEAL","Beyond the Crown, a morning waits without a name.");
    main.playable=true;rooms[0]=std::move(main);
    return rooms;
}
}
