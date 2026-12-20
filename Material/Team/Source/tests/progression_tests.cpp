#include "test_saves.h"
#include "game.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// These are simulation and persistence checks. The progression scenario below
// deliberately uses authored fixtures; it is NOT an end-to-end human playthrough.
namespace {
using namespace sf;
namespace fs=std::filesystem;
constexpr float Step=1.f/60.f;
fs::path activeDir;
void check(bool condition,const std::string& message){if(!condition)throw std::runtime_error(message);}
bool close(float a,float b,float epsilon=.08f){return std::abs(a-b)<=epsilon;}
Game fresh(){Game g;g.newGame();check(fs::is_regular_file(activeDir/"soulforge.sav"),"Save was not written to isolated test directory");return g;}
void tick(Game&g,const Input&in={},int frames=1){for(int i=0;i<frames;i++)g.update(Step,in);}
// Explicit fixed physics fixture: these unit checks do not depend on authored map art.
void unitArena(Game&g,int roomId=0,float x=500,float y=352){
    auto&r=g.rooms[0];r.w=80;r.h=44;r.districts.clear();r.tiles.assign(r.w*r.h,TileKind::Air);
    auto fill=[&](int x,int y,int w,int h,TileKind k){for(int yy=y;yy<y+h;yy++)for(int xx=x;xx<x+w;xx++)r.tiles[yy*r.w+xx]=k;};
    fill(0,22,r.w,r.h-22,TileKind::Stone);fill(0,0,1,r.h,TileKind::Stone);fill(r.w-1,0,1,r.h,TileKind::Stone);
    if(roomId==0){fill(8,18,5,1,TileKind::Platform);fill(14,15,5,1,TileKind::Material);fill(26,9,4,1,TileKind::Spirit);fill(48,11,7,1,TileKind::Material);fill(27,16,7,1,TileKind::Stone);fill(26,11,1,5,TileKind::Material);fill(34,11,1,5,TileKind::Material);fill(26,11,9,1,TileKind::Material);}
    if(roomId==4)fill(53,17,1,5,TileKind::Material);
    if(roomId==2){fill(18,19,26,6,TileKind::Water);fill(18,23,2,2,TileKind::Stone);fill(42,23,2,2,TileKind::Stone);}
    g.enterRoom(0,x,y);g.enemies.clear();g.mode=Mode::Playing;g.player.invuln=0;g.worldCooldown=0;tick(g,{},4);
}
void authoredRoom(Game&g,int roomId,float x,float y){g.enterRoom(roomId,x,y);g.enemies.clear();g.mode=Mode::Playing;g.player.invuln=0;g.worldCooldown=0;tick(g,{},4);}
void use(Game&g,ObjectKind kind,int id=-1,int target=-1){
    const auto& objects=g.room().objects;
    for(size_t i=0;i<objects.size();i++)if(objects[i].kind==kind&&(id<0||objects[i].id==id)&&(target<0||objects[i].targetRoom==target)){
        g.nearObject=int(i);g.interact();return;
    }
    throw std::runtime_error("Missing authored interaction fixture in room "+std::to_string(g.roomId));
}
void useDoor(Game&g,int targetRoom,int requirement){
    const auto& objects=g.room().objects;
    for(size_t i=0;i<objects.size();i++)if(objects[i].kind==ObjectKind::Door&&objects[i].targetRoom==targetRoom&&objects[i].requirement==requirement){g.nearObject=int(i);g.interact();return;}
    throw std::runtime_error("Missing door fixture in room "+std::to_string(g.roomId));
}
QuestView quest(const Game&g,int id){for(const auto&q:questEntries(g))if(q.id==id)return q;throw std::runtime_error("Missing quest");}
void talk(Game&g,int npc,int choice=1){g.npcId=npc;g.dialogueNode=0;g.mode=Mode::Dialogue;chooseDialogue(g,choice);}
void skipReel(Game& g){
    if(g.investigation.page!=bell::Page::Opening)return;
    Input in;in.escPressed=true;tick(g,in);
    if(g.investigation.film.skip){in={};in.enterPressed=true;tick(g,in);}
    check(g.investigation.page==bell::Page::None,"Chapter kept input focus after skip");
}
void chooseReward(Game&g){check(g.mode==Mode::Choice,"Expected inherited trait choice");Input in;in.numberPressed[0]=true;tick(g,in);skipReel(g);check(g.mode==Mode::Playing,"Trait selection did not resume play");}
void killFixture(Game&g,int kind){for(auto&e:g.enemies)if(e.kind==kind&&!e.dead){g.damageEnemy(e,100000);return;}throw std::runtime_error("Missing boss fixture");}
Enemy target(float x=526,float y=352){Enemy e;e.x=x;e.y=y;e.hp=e.maxHp=1000;e.kind=0;e.id=999;e.attackCd=100;return e;}

void worldIntegrity(){
    auto rooms=makeWorld();check(rooms.size()==13,"Expected thirteen source regions including migration templates");
    check(rooms[0].w==560&&rooms[0].h==116&&rooms[0].districts.size()==7,"Mainland must be one 8960 by 1856 map with seven districts");
    const std::array<int,7> order{0,1,2,3,9,5,12};
    for(size_t i=0;i<order.size();i++){const auto&d=rooms[0].districts[i];check(d.sourceRoom==order[i]&&d.x==int(i)*1280&&d.width==1280&&mainOffset(order[i])==d.x,"Mainland district coordinates disagree with save migration");}
    check(mainOffset(7)==0&&mainOffset(10)==2560&&mainOffset(4)==-1,"Merged legacy regions resolve incorrectly");
    std::set<int> memories,relics,npcs,spawnIds,forges;int doors=0,bosses=0,playable=0;
    for(size_t i=0;i<rooms.size();i++){
        const auto&r=rooms[i];check(r.id==int(i),"Room IDs must match vector indices");check(r.tiles.size()==size_t(r.w*r.h),"Invalid tile grid size");if(!r.playable)continue;playable++;
        for(const auto&o:r.objects){
            check(o.x>=16&&o.x<r.w*Tile-16&&o.y>=(o.kind==ObjectKind::WindPost&&loft::enabled(r)?loft::top*Tile:0)&&o.y<=r.h*Tile,"Object lies outside playable room");
            if(o.kind==ObjectKind::Door){doors++;check(o.targetRoom>=0&&o.targetRoom<int(rooms.size())&&rooms[o.targetRoom].playable,"Door points into a migration template");check(o.targetX>=22&&o.targetX<=rooms[o.targetRoom].w*Tile-22,"Door landing outside destination");check(o.targetRoom==0||r.id==0,"Exploration rooms must connect directly to the one mainland");}
            if(o.kind==ObjectKind::Memory)check(memories.insert(o.id).second,"Duplicate playable memory ID");
            if(o.kind==ObjectKind::Reliquary)check(relics.insert(o.id).second,"Duplicate playable relic ID");
            if(o.kind==ObjectKind::Npc)npcs.insert(o.id);
            if(o.kind==ObjectKind::Forge)check(forges.insert(o.id).second,"Checkpoint IDs must be unique");
        }
        for(const auto&spawn:r.spawns){check(spawn.id>=0&&spawn.id<256&&spawnIds.insert(spawn.id).second,"Enemy persistence IDs must be unique and in range");if(spawn.kind>=10)bosses++;}
    }
    check(playable==5&&doors==16,"Expected one mainland, four exploration rooms and sixteen directed bypass links");
    check(memories.size()==29&&memories.count(55)&&relics.size()==20&&npcs.size()==8&&bosses==3&&forges.size()==11,"Playable content census differs from design");
    auto shrine=std::find_if(rooms[0].objects.begin(),rooms[0].objects.end(),[](const Object&o){return o.kind==ObjectKind::BodyShrine;});check(shrine!=rooms[0].objects.end()&&shrine->id==int(Body::Eel)&&shrine->x>2560&&shrine->x<3840,"Archive shrine must unlock Eel on mainland");
    for(int tx:{158,318,442,478}){check(rooms[0].at(tx,0)>=TileKind::WardenGate,"Seal does not reach sky boundary");check(rooms[0].at(tx,28)==TileKind::Stone&&rooms[0].at(tx,42)==TileKind::Stone,"Opening a seal removes safe bedrock");}

}

void jumpPhysics(){
    auto g=fresh();unitArena(g,0,176,352);float start=g.player.y,low=start;
    Input held;held.jump=true;held.jumpPressed=true;tick(g,held);held.jumpPressed=false;
    for(int i=0;i<65;i++){tick(g,held);low=std::min(low,g.player.y);}
    check(start-low>=64,"Held standard jump cannot clear a 64-pixel authored step");
    check(close(g.player.y,288)&&g.player.grounded,"Held jump failed to land on the first tutorial shelf");
    unitArena(g,0,700,352);Input tap;tap.jump=true;tap.jumpPressed=true;tick(g,tap);float shortLow=g.player.y;
    for(int i=0;i<70;i++){tick(g);shortLow=std::min(shortLow,g.player.y);}
    check(352-shortLow<60&&352-shortLow>30,"Variable jump height no longer distinguishes tap from hold");
    unitArena(g,0,700,352);g.player.body=Body::Moth;held.jumpPressed=true;tick(g,held);held.jumpPressed=false;
    tick(g,held,18);held.jumpPressed=true;tick(g,held);held.jumpPressed=false;float mothLow=g.player.y;
    for(int i=0;i<60;i++){tick(g,held);mothLow=std::min(mothLow,g.player.y);}
    check(mothLow<235,"Ashwing second jump does not reach upper exploration paths");
}

void collisionAndRealm(){
    auto g=fresh();unitArena(g,0,24,352);Input left;left.left=true;tick(g,left,90);
    check(g.player.x>=22&&!g.blocked(g.player.rect()),"Player crossed left world boundary");
    unitArena(g,0,1256,352);Input right;right.right=true;tick(g,right,90);
    check(g.player.x<=1258&&!g.blocked(g.player.rect()),"Player crossed right world boundary");
    g.player.x=800;g.player.y=188;g.spirit=true;check(!g.blocked(g.player.rect()),"Material platform unexpectedly exists in spirit realm");
    check(!g.canShift(),"Realm shift permits materializing inside solid stone");
    g.player.x=448;g.player.y=156;g.spirit=false;check(!g.blocked(g.player.rect())&&!g.canShift(),"Spirit stone realm safety check is incorrect");
    unitArena(g,4,820,352);tick(g,right,45);check(g.player.x<=842.1f,"Vessel walked through amber phasing wall");
    unitArena(g,4,820,352);g.player.body=Body::Revenant;right.dashPressed=true;tick(g,right);right.dashPressed=false;tick(g,right,20);
    check(g.player.x>870&&!g.blocked(g.player.rect()),"Revenant dash failed to cross wall and resolve safely");
}

void waterLocomotion(){
    auto g=fresh();unitArena(g,2,448,400);g.player.body=Body::Vessel;Input right;right.right=true;
    tick(g,right,60);float vesselDistance=g.player.x-448;check(g.player.inWater,"Water volume not detected");
    unitArena(g,2,448,400);g.player.body=Body::Eel;tick(g,right,60);float eelDistance=g.player.x-448;
    check(eelDistance>vesselDistance*1.8f,"Abyssal body has no substantial underwater movement advantage");
    unitArena(g,2,448,400);g.player.body=Body::Eel;Input swim;swim.up=true;float minY=400;
    for(int i=0;i<100;i++){tick(g,swim);minY=std::min(minY,g.player.y);}
    check(minY<340,"Abyssal cannot swim upward out of the sunken archive");
    // A normal body can still recover from the pool via the authored 32-pixel stair.
    unitArena(g,2,650,400);g.player.body=Body::Vessel;Input jump;jump.right=true;jump.jump=true;jump.jumpPressed=true;tick(g,jump);jump.jumpPressed=false;
    tick(g,jump,110);check(g.player.x>704&&g.player.y<=352.1f,"Archive exit stair traps a non-aquatic body");
}

void authoredProgressionFixture(){
    // Boss damage here is a setup fixture; traversal gates below use real input.
    auto g=fresh();check(g.roomId==0&&g.regionId()==0,"New journey does not begin on the mainland");
    for(TileKind gate:{TileKind::WardenGate,TileKind::ChoirGate,TileKind::CrownGate})for(bool spirit:{false,true})check(g.tileSolid(gate,spirit,true),"A closed guardian seal can be phased");
    authoredRoom(g,0,2480,448);g.player.invuln=999;Input right;right.right=true;tick(g,right,80);check(g.player.x<2528,"Warden seal opens before its guardian falls");
    g.enterRoom(1,800,448);g.mode=Mode::Playing;check(g.roomId==0&&g.regionId()==1,"Legacy Cloister entry was not mapped into mainland");killFixture(g,10);chooseReward(g);check(g.save.bodies[1]&&!g.tileSolid(TileKind::WardenGate,false),"Warden inheritance or seal opening failed");
    authoredRoom(g,0,2480,448);g.player.invuln=999;tick(g,right,100);check(g.player.x>2560&&g.regionId()==2,"Opened Warden seal does not permit continuous walking into Archive");
    use(g,ObjectKind::BodyShrine,3);use(g,ObjectKind::SoulShrine,1);check(g.player.body==Body::Eel&&g.player.soul==Soul::Storm,"Archive inheritance incomplete");
    g.enterRoom(3,800,448);g.mode=Mode::Playing;killFixture(g,11);chooseReward(g);check(g.save.bodies[2]&&g.save.souls[2]&&!g.tileSolid(TileKind::ChoirGate,true),"Choir inheritance or both Choir seals failed");
    authoredRoom(g,0,5040,448);g.player.invuln=999;tick(g,right,100);check(g.player.x>5120&&g.regionId()==9,"Opened Choir seal fails physical passage");
    g.enterRoom(5,800,448);g.mode=Mode::Playing;killFixture(g,12);check(g.bossCount()==3&&g.mode==Mode::Ending&&!g.tileSolid(TileKind::CrownGate,false),"Final boss did not open the ending road");
    skipReel(g);
    authoredRoom(g,0,7600,448);g.player.invuln=999;tick(g,right,100);check(g.player.x>7680&&g.regionId()==12,"Dawn requires a portal instead of continuous walking");

}

void physicalRegionCorridors(){
    // These authored-terrain runs disable enemies; they prove movement routes,
    // not combat victories. No teleport is used after each valid starting point.
    auto g=fresh();g.save.bosses.fill(true);
    for(int region:{0,4,6,8,11}){
        g.player=Player{};g.spirit=false;authoredRoom(g,region,96,448);g.player.invuln=999;
        if(region==6||region==8)g.player.body=Body::Moth;
        const float goal=region==0?8880.f:1200.f;bool reached=false;
        for(int frame=0;frame<(region==0?7500:1400);frame++){
            Input in;in.right=true;in.jump=true;in.jumpPressed=frame%53==0||(g.player.body==Body::Moth&&frame%53==20);tick(g,in);
            if(g.player.x>=goal){reached=true;break;}
        }
        check(reached,"Physical traversal blocked in map "+std::to_string(region)+" at x="+std::to_string(g.player.x)+", y="+std::to_string(g.player.y));check(!g.blocked(g.player.rect()),"Traversal ended embedded in authored terrain");
        if(region==0)for(const auto&d:g.room().districts)check(g.save.visited[d.sourceRoom],"Walking across a district did not record discovery");
    }

}

void projectileBossKill(){
    auto g=fresh();g.enterRoom(1,660,352);g.mode=Mode::Playing;g.enemies.erase(std::remove_if(g.enemies.begin(),g.enemies.end(),[](const Enemy&e){return e.kind!=10;}),g.enemies.end());
    check(g.enemies.size()==1,"Boss fixture missing");g.enemies[0].hp=1;float bx=g.enemies[0].x,by=g.enemies[0].y;
    g.projectiles.push_back({bx-20,by-20,270,0,2,0,28,false,5});
    for(int i=0;i<16;i++)g.projectiles.push_back({100.f+i*3,200,15,0,4,1,8,true,3});
    g.dt=Step;g.updateProjectiles();
    check(g.enemies[0].dead&&g.save.bosses[0],"Actual projectile collision did not kill and credit boss");
    check(g.projectiles.empty(),"Boss defeat did not safely expire remaining projectiles");
    check(g.mode==Mode::Choice&&g.save.pendingReward,"Boss reward was not scheduled durably");
}

void inheritedTraits(){
    auto g=fresh();unitArena(g);g.save.traits={1,2};g.applyTraits();check(close(g.player.maxHp,130)&&close(g.player.maxEnergy,130),"Vitality/energy inheritance bonuses incorrect");
    g.save.traits={0};g.enemies={target()};g.player.facing=1;Input attack;attack.attackPressed=true;g.dt=Step;g.updatePlayer(attack);check(close(1000-g.enemies[0].hp,21.6f),"Predator memory weapon damage mismatch");
    g.save.traits={3};g.player.energy=100;g.player.castCd=0;Input cast;cast.castPressed=true;g.updatePlayer(cast);check(close(g.player.energy,84.25f+Step*11,.1f),"Frugal Flame cost differs from 25-percent discount");
    g.save.traits={4};g.player.hp=50;auto e=target();g.damageEnemy(e,10,-1);check(close(g.player.hp,52),"Blood Covenant melee healing mismatch");
    g.save.traits={5};g.enemies={target()};g.player.dashCd=0;g.player.energy=100;Input dash;dash.dashPressed=true;g.updatePlayer(dash);check(close(1000-g.enemies[0].hp,12),"Thunderstep pulse damage mismatch");
    g.save.traits={6};e=target();e.status=3;g.damageEnemy(e,10,-1);check(close(1000-e.hp,14),"Rime Hunter damage mismatch");
    g.save.traits={7};g.player.grounded=false;e=target();g.damageEnemy(e,10,-1);check(close(1000-e.hp,13),"Skyborn damage mismatch");
    g.save.traits={8};g.player.hp=50;e=target();e.hp=1;g.damageEnemy(e,10,-1);check(close(g.player.hp,58),"Last Kindness kill heal mismatch");
    g.save.traits={9};g.player.energy=0;g.player.dashTime=0;g.updatePlayer({});check(close(g.player.energy,Step*15.4f,.005f),"Soul Spring regen mismatch");
    g.save.traits={10};g.enemies={target(g.player.x+20,g.player.y)};g.player.hp=100;g.player.invuln=0;g.player.dashTime=0;g.damagePlayer(10,g.player.x+20);check(close(1000-g.enemies[0].hp,10),"Grieving Thorns retaliation mismatch");
    unitArena(g);g.save.traits={11};Input run;run.right=true;float start=g.player.x;tick(g,run,60);check(g.player.x-start>125,"Restless Feet speed bonus absent");
}

void deathCheckpoint(){
    auto g=fresh();g.save.bodies[1]=true;g.player.body=Body::Moth;g.save.traits={1,7};g.save.shards=50;g.applyTraits();
    use(g,ObjectKind::Forge);g.mode=Mode::Playing;g.player.hp=1;g.player.invuln=0;g.damagePlayer(20,g.player.x+20);
    check(g.mode==Mode::Dead&&g.save.deaths==1&&g.save.shards==40,"Death penalty or dead state incorrect");
    g.respawn();check(g.mode==Mode::Playing&&g.roomId==0&&close(g.player.x,g.save.checkpointX)&&close(g.player.y,g.save.checkpointY),"Checkpoint respawn misplaced");
    check(g.player.body==Body::Moth&&g.save.traits==std::vector<int>({1,7})&&close(g.player.hp,130),"Death lost persistent inheritance");
}

void saveRoundTrip(){
    auto g=fresh();g.save.checkpointRoom=8;g.save.checkpointX=144;g.save.checkpointY=448;g.save.shards=97;g.save.upgrades=2;
    g.save.bodies.fill(true);g.save.souls.fill(true);g.save.weapons.fill(true);g.save.storyFlags[3]=true;g.save.storyFlags[11]=true;
    g.player.body=Body::Revenant;g.player.soul=Soul::Frost;g.player.weapon=Weapon::ThreadSickle;g.save.traits={1,4,9};g.save.collected[29]=true;g.save.visited[9]=true;g.save.defeated[100]=true;g.save.checkpoints[8]=true;g.save.trackedQuest=7;g.writeSave();
    Game restored;check(restored.hasSave,"Saved game rejected");restored.continueGame();
    check(restored.roomId==8&&close(restored.player.x,144)&&close(restored.player.y,448),"Persisted checkpoint not restored");
    check(restored.player.body==Body::Revenant&&restored.player.soul==Soul::Frost&&restored.player.weapon==Weapon::ThreadSickle,"Persisted body/soul/weapon mismatch");
    check(restored.save.traits==std::vector<int>({1,4,9})&&restored.save.shards==97&&restored.save.storyFlags[11]&&restored.save.collected[29]&&restored.save.visited[9],"Save dropped story or build progress");
    check(restored.save.defeated[100]&&restored.save.checkpoints[8]&&restored.save.trackedQuest==7,"Version-five world persistence fields lost");
    check(close(restored.player.maxHp,150),"Saved upgrades and traits not applied on continue");
}

void pendingRewardPersistence(){
    auto g=fresh();g.rng=123456;g.offerTraits();auto expected=g.choices;
    Game restored;restored.continueGame();check(restored.mode==Mode::Choice&&restored.choices==expected&&restored.save.pendingReward,"Unselected reward lost on save/continue");
    Input choose;choose.numberPressed[1]=true;tick(restored,choose);check(!restored.save.pendingReward,"Claimed reward remains pending");
    Game again;again.continueGame();check(again.mode==Mode::Playing&&!again.save.pendingReward&&again.hasTrait(expected[1]),"Claimed reward repeats or disappears after reload");
}

void legacyVersionTwoMigration(){
    for(int version:{2,3}){
        auto g=fresh();std::ostringstream payload;
        payload<<"0 2 144 352 137 2 0 3 42 1 1\n";
        for(int i=0;i<4;i++)payload<<"1 ";
        for(int i=0;i<3;i++)payload<<"1 ";
        for(int i=0;i<3;i++)payload<<"0 ";
        for(int i=0;i<12;i++)payload<<(i==2)<<' ';
        for(int i=0;i<64;i++)payload<<(i==12)<<' ';
        payload<<"\n3 0 1 9 ";
        if(version==3){payload<<"\n2 1 1 1 ";for(int i=0;i<16;i++)payload<<(i==10)<<' ';payload<<"0 0 0 0 ";}
        auto data=payload.str();uint32_t hash=2166136261u;for(unsigned char c:data){hash^=c;hash*=16777619u;}
        auto path=activeDir/"soulforge.sav";{std::ofstream out(path,std::ios::binary|std::ios::trunc);out<<"SOULFORGE "<<version<<' '<<hash<<'\n'<<data;}
        Game migrated;check(migrated.hasSave,"Historical save rejected");migrated.continueGame();
        check(migrated.roomId==0&&close(migrated.player.x,2732.8f)&&close(migrated.player.y,448),"Legacy checkpoint coordinate migration incorrect");
        check(migrated.player.body==Body::Moth&&migrated.player.soul==Soul::Storm&&migrated.save.traits==std::vector<int>({0,1,9}),"Legacy character build lost");
        check(migrated.save.shards==137&&migrated.save.deaths==2&&migrated.save.upgrades==3&&migrated.save.collected[12]&&migrated.save.visited[2],"Legacy progression lost");
        check(migrated.player.weapon==(version==2?Weapon::Shardblade:Weapon::ThreadSickle),"Legacy weapon migration incorrect");
        check(migrated.save.storyFlags[10]==(version==3)&&!migrated.save.storyFlags[23]&&!migrated.save.visited[15],"Expanded save arrays inherited incorrect values");
        check(migrated.rooms.size()==13,"New regions unavailable after migration");migrated.writeSave();
        std::ifstream in(path);std::string header;std::getline(in,header);check(header.find("SOULFORGE 7 ")==0,"Legacy save did not upgrade to version seven");
        Game restored;check(restored.hasSave&&restored.save.shards==137&&restored.save.traits==std::vector<int>({0,1,9}),"Migrated save failed reload");
    }
}

std::string bytes(const fs::path& path){
    std::ifstream in(path,std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(in)),{});
}
void seededReviewStarts(){
    auto snapshot=[](uint32_t seed){
        Game game;game.newGame(seed);
        Game disk;check(disk.save.seed==seed,"Initial save missed the review seed");
        return bytes(activeDir/"soulforge.sav");
    };
    auto state=snapshot(3468);
    check(snapshot(3468)==state,"Same review seed changed the opening save");
    check(snapshot(87421)!=state,"A different seed failed to start a different journey");
}
void nestedSaveIsolation(){
    auto outer=fresh();
    auto snapshot=bytes(activeDir/"soulforge.sav");
    fs::path probe;
    {
        sf::checks::SaveSandbox nested;
        probe=nested.path();
        check(probe!=activeDir,"Nested probe reused the caller's directory");
        Game game;game.newGame();
        check(fs::is_regular_file(probe/"soulforge.sav"),"Test save escaped its directory");
        std::ofstream(probe/"unrelated.txt")<<"leave me";
    }
    check(!fs::exists(probe/"soulforge.sav")&&fs::exists(probe/"unrelated.txt"),
          "Cleanup must remove only known save files");
    fs::remove(probe/"unrelated.txt");
    fs::remove(probe);
    check(bytes(activeDir/"soulforge.sav")==snapshot,"Nested test altered outer save");
    outer.save.shards+=1;outer.writeSave();
    check(bytes(activeDir/"soulforge.sav")!=snapshot,"Save override was not restored");
}

void corruptedSaveFallback(){
    auto g=fresh();g.save.shards=11;g.writeSave();g.save.shards=22;g.writeSave();
    check(fs::exists(activeDir/"soulforge.sav.bak"),"Backup file missing");
    {std::ofstream corrupt(activeDir/"soulforge.sav",std::ios::binary|std::ios::trunc);corrupt<<"SOULFORGE 3 0\ncorrupt data";}
    Game recovered;check(recovered.hasSave&&recovered.save.shards==11,"Corrupt save did not fall back to valid prior backup");
    {std::ofstream corrupt(activeDir/"soulforge.sav.bak",std::ios::binary|std::ios::trunc);corrupt<<"also corrupt";}
    Game rejected;check(!rejected.hasSave,"Two corrupt save files were accepted");
}

void narrativeQuestsAndChoice(){
    auto g=fresh();
    auto talk=[&](int npc,int option){g.npcId=npc;g.dialogueNode=0;g.mode=Mode::Dialogue;auto view=dialogueView(g);check(!view.speaker.empty()&&!view.text.empty()&&view.options.size()>=3,"NPC dialogue lacks content or choices");chooseDialogue(g,option);};
    talk(0,1);check(g.save.storyFlags[0]&&!g.save.weapons[1],"Lys quest prerequisite is not enforced");
    for(int id=10;id<=13;id++)g.save.collected[id]=true;
    talk(0,1);check(g.save.storyFlags[1]&&g.save.weapons[1]&&g.player.weapon==Weapon::Bellglaive,"Returning four names did not grant Bellglaive");
    talk(1,1);check(!g.save.storyFlags[8],"Iven rewards uncompleted guardian quest");g.save.bosses[0]=true;int shards=g.save.shards;talk(1,1);talk(1,1);check(g.save.shards==shards+18,"Iven reward absent or repeatable");
    talk(2,1);check(g.save.storyFlags[2]&&!g.save.storyFlags[3],"Ready quest must first be explicitly accepted");talk(2,1);check(g.save.storyFlags[3]&&g.save.weapons[2]&&g.player.weapon==Weapon::ThreadSickle,"Neris forbidden pages reward missing");
    talk(3,1);check(!g.save.storyFlags[5],"Vey accepts missing garden memories");g.save.collected[17]=g.save.collected[18]=true;shards=g.save.shards;talk(3,1);talk(3,1);check(g.save.storyFlags[5]&&g.save.shards==shards+25,"Vey reward absent or repeatable");
    talk(4,1);check(!g.save.storyFlags[7],"Orun accepts missing seed");g.save.collected[34]=true;int upgrades=g.save.upgrades;shards=g.save.shards;talk(4,1);talk(4,1);check(g.save.upgrades==upgrades+1&&g.save.shards==shards+15,"Rootbound Heart reward absent or repeatable");
    talk(5,1);check(g.save.storyFlags[10]&&!g.save.storyFlags[11],"Open gates promise not recorded");talk(5,2);check(!g.save.storyFlags[10]&&g.save.storyFlags[11],"Furnace promise is not mutually exclusive");
    auto lore=journalEntries(g);check(lore.size()>=18&&memoryCount(g.save)==6,"Journal did not append recovered memory entries");
    for(const auto&r:g.rooms)if(r.playable)for(const auto&o:r.objects)if(o.kind==ObjectKind::Memory&&g.save.collected[o.id])check(std::any_of(lore.begin(),lore.end(),[&](const LoreEntry&e){return e.title==o.label;}),"Collected memory missing from journal");
    Game restored;check(restored.save.storyFlags[11]&&restored.save.weapons[1]&&restored.save.weapons[2],"Dialogue rewards not persisted");
    g.mode=Mode::Playing;g.enterRoom(0,400,352);g.enemies.clear();use(g,ObjectKind::Npc,0);check(g.mode==Mode::Dialogue,"NPC interaction does not enter dialogue mode");
    float x=g.player.x;Input walking;walking.right=true;tick(g,walking,30);check(close(g.player.x,x),"Dialogue does not pause physical movement");
    Input leave;leave.escPressed=true;tick(g,leave);check(g.mode==Mode::Playing,"Escape does not leave NPC dialogue");
}

void pointerMenusAndActions(){
    auto g=fresh();
    auto click=[&](int x,int y){Input in;in.mouseX=x;in.mouseY=y;in.mousePressed=true;tick(g,in);};
    g.mode=Mode::Title;g.selected=3;click(300,180);
    check(g.mode==Mode::Title&&g.confirmRestart&&g.selected==0,"New journey bypassed the safe confirmation on a populated slot");
    click(380,250);check(g.mode==Mode::Playing&&g.roomId==0&&!g.confirmRestart,"Confirmed journey did not start");
    check(g.investigation.page==bell::Page::Opening,"New journey missed the alarm");
    click(566,341);check(g.mode==Mode::Playing&&g.investigation.page==bell::Page::None,"Skip did not close the alarm");
    use(g,ObjectKind::Forge);g.save.weapons[1]=true;click(460,94);check(g.forgeTab==3,"Arsenal tab click selected wrong forge section");
    click(130,151);check(g.player.weapon==Weapon::Bellglaive,"Clicking unlocked arsenal weapon did not equip it");
    click(568,63);check(g.mode==Mode::Playing,"Forge close pointer missed");
    use(g,ObjectKind::Npc,0);click(300,240);check(g.dialogueNode==2&&g.save.storyFlags[0],"Dialogue option click chose wrong branch");
    click(596,85);check(g.mode==Mode::Playing,"Dialogue close pointer missed");
    g.mode=Mode::Pause;g.selected=2;click(300,150);check(g.mode==Mode::Playing,"Pause resume click missed");
    g.mode=Mode::Map;click(580,58);check(g.mode==Mode::Playing,"Map close pointer missed");
    g.offerTraits();int wanted=g.choices[1];click(300,170);check(g.mode==Mode::Playing&&g.hasTrait(wanted)&&!g.save.pendingReward,"Trait card click did not claim indicated reward");
    g.mode=Mode::Codex;g.lorePage=0;click(520,316);check(g.lorePage==1,"Journal next page pointer missed");click(80,316);check(g.lorePage==0,"Journal previous page pointer missed");click(588,42);check(g.mode==Mode::Playing,"Journal close pointer missed");
    g.mode=Mode::Title;g.selected=2;Input keyboard;keyboard.downPressed=true;keyboard.mouseX=300;keyboard.mouseY=180;tick(g,keyboard);check(g.selected==3,"Stationary cursor overrides keyboard selection");
    unitArena(g);g.player.energy=100;Input cast;cast.rightMousePressed=true;tick(g,cast);check(!g.projectiles.empty()&&g.player.castCd>0,"Right mouse button did not cast a spell");
}

void distinctWeaponMechanics(){
    auto g=fresh();unitArena(g);g.dt=Step;Input strike;strike.attackPressed=true;
    g.player.weapon=Weapon::Shardblade;g.enemies={target(560)};g.updatePlayer(strike);check(close(g.enemies[0].hp,1000),"Shardblade incorrectly reaches the long-distance target");
    g.player.weapon=Weapon::Bellglaive;g.player.attackCd=0;g.updatePlayer(strike);check(close(g.enemies[0].hp,973)&&close(g.player.attackCd,.48f),"Bellglaive reach, damage or windup differs from design");
    g.player.weapon=Weapon::ThreadSickle;g.player.attackCd=0;g.player.energy=50;g.enemies={target(475),target(526)};g.updatePlayer(strike);
    check(close(g.enemies[0].hp,987)&&close(g.enemies[1].hp,987),"Threadsickle does not strike both sides");
    check(close(g.player.energy,54+Step*11)&&close(g.player.attackCd,.23f),"Threadsickle energy return or attack timing incorrect");
}

void symmetricRealmTerrain(){
    auto g=fresh();unitArena(g,0,240,240);check(!g.spirit&&g.player.grounded,"Material stair fixture is not supported in flesh");
    Input shift;shift.shiftPressed=true;tick(g,shift);tick(g,{},20);
    check(g.spirit&&g.player.y>260,"Amber stair did not disappear physically when entering spirit");
    g.player=Player{};g.spirit=true;unitArena(g,0,448,144);check(g.player.grounded,"Blue stair fixture is not supported in spirit");
    tick(g,shift);tick(g,{},20);check(!g.spirit&&g.player.y>160,"Blue stair did not disappear physically when entering flesh");
    // The complete amber chamber remains an actual obstacle in flesh and an
    // open secret in spirit; its stone floor safely supports either realm.
    g.player=Player{};g.player.x=400;g.player.y=240;g.spirit=false;
    g.movePlayer(100,0);check(g.player.x<=410.1f,"Amber chamber wall is not solid in flesh");
    g.spirit=true;g.movePlayer(100,0);check(g.player.x>480&&!g.blocked(g.player.rect()),"Amber chamber wall does not vanish in spirit");
    g.movePlayer(0,24);check(close(g.player.y,256)&&g.player.grounded,"Secret chamber lost its stable floor in spirit");
    check(g.canShift(),"Empty chamber interior wrongly prevents returning to flesh");g.spirit=false;check(!g.blocked(g.player.rect()),"Returning inside the chamber embeds the player");
    use(g,ObjectKind::Reliquary,43);check(g.mode==Mode::Choice&&g.save.collected[43],"Hidden chamber reward is inaccessible");
}

void twoRealmResonatorPuzzle(){
    auto g=fresh();authoredRoom(g,8,304,400);g.player.body=Body::Moth;g.save.bodies[1]=true;g.save.body=g.player.body;
    auto jumpTo=[&](float x,float y,bool changeRealm=false){
        for(int i=0;i<210;i++){
            Input in;in.left=g.player.x>x+2;in.right=g.player.x<x-2;in.jump=i<60;in.jumpPressed=i==0||i==20;in.shiftPressed=changeRealm&&i==10;tick(g,in);
            if(i>25&&std::abs(g.player.x-x)<4&&close(g.player.y,y,.2f)&&g.player.grounded)return;
        }
        throw std::runtime_error("Natural relay route blocked at "+std::to_string(g.player.x)+","+std::to_string(g.player.y)+" seeking "+std::to_string(x)+","+std::to_string(y));
    };
    jumpTo(384,320);Input interact;interact.interactPressed=true;tick(g,interact);
    check(g.save.storyFlags[13]&&!g.save.storyFlags[14],"Physical Dawn interaction failed");int shards=g.save.shards;
    jumpTo(512,304);jumpTo(656,320,true);jumpTo(776,272);tick(g,interact);
    check(g.save.storyFlags[13]&&g.save.storyFlags[14]&&g.save.storyFlags[15]&&g.save.shards==shards+30,"Natural two-realm route did not complete resonators");
    use(g,ObjectKind::Resonator,1);check(g.save.shards==shards+30,"Relay reward duplicates");
    Game restored;restored.continueGame();check(restored.save.storyFlags[13]&&restored.save.storyFlags[14],"Relay progress lost on restart");
    restored.enterRoom(8,1056,448);restored.mode=Mode::Playing;use(restored,ObjectKind::Memory,50);use(restored,ObjectKind::Reliquary,40);check(restored.mode==Mode::Choice&&restored.save.collected[40],"Both resonators did not awaken sealed inheritance");chooseReward(restored);check(memoryCount(restored.save)==1,"Relay lore not counted");
    auto locked=fresh();locked.enterRoom(8,144,448);locked.mode=Mode::Playing;locked.spirit=true;use(locked,ObjectKind::Resonator,0);check(!locked.save.storyFlags[13],"Dawn accepts wrong realm");
    locked.spirit=false;use(locked,ObjectKind::Resonator,1);check(!locked.save.storyFlags[14],"Dusk accepts wrong realm");use(locked,ObjectKind::Resonator,0);use(locked,ObjectKind::Reliquary,40);check(!locked.save.collected[40]&&locked.mode==Mode::Playing,"One relay opens the sealed inheritance");
    Game partial;check(partial.save.storyFlags[13]&&!partial.save.storyFlags[14],"Partial relay progress not persisted");
}

void bilingualSettingsPersistence(){
    auto g=fresh();check(g.language==Language::Chinese,"A fresh installation must default to Chinese");g.save.shards=73;g.writeSave();
    auto progressBefore=bytes(activeDir/"soulforge.sav");
    auto click=[&](Game&state,int x,int y){Input in;in.mouseX=x;in.mouseY=y;in.mousePressed=true;tick(state,in);};
    g.mode=Mode::Title;click(g,300,250);check(g.mode==Mode::Settings&&g.settingsReturn==Mode::Title,"Title settings action missing");
    click(g,200,120);check(g.language==Language::English,"Language setting did not switch Chinese to English");
    click(g,200,152);click(g,200,184);click(g,200,216);
    check(g.muted&&!g.screenShake&&!g.reducedMotion&&g.fullscreen&&g.toggleFullscreenRequested,"Shake disabled character movement");
    click(g,200,248);
    check(g.mode==Mode::Settings&&g.reducedMotion&&!g.screenShake,"Animation control lost camera preference");
    click(g,200,280);check(g.mode==Mode::Title,"Settings return did not restore title");
    check(fs::is_regular_file(activeDir/"settings.cfg")&&bytes(activeDir/"soulforge.sav")==progressBefore,"Preferences overwrote game progress or escaped isolated directory");
    Game restored;check(restored.language==Language::English&&restored.muted&&!restored.screenShake&&restored.reducedMotion&&restored.fullscreen&&restored.save.shards==73,"Preferences or progress lost after restart");
    restored.mode=Mode::Pause;restored.selected=2;Input enter;enter.enterPressed=true;tick(restored,enter);check(restored.mode==Mode::Settings&&restored.settingsReturn==Mode::Pause,"Pause settings action missing");
    click(restored,200,120);check(restored.language==Language::Chinese,"Language setting did not switch English to Chinese");Input escape;escape.escPressed=true;tick(restored,escape);check(restored.mode==Mode::Pause,"Settings Escape did not return to pause");
    Game chinese;check(chinese.language==Language::Chinese&&chinese.save.shards==73,"Chinese preference did not persist independently from progress");
    // Old settings record only a camera preference. New animated faces
    // must play even if a player disabled camera shake in a previous build.
    {std::ofstream cfg(activeDir/"settings.cfg");cfg<<"1 1 0 1 0 0\n";}
    Game legacy;
    check(!legacy.screenShake&&!legacy.reducedMotion&&legacy.save.shards==73,"Legacy shake-off suppressed the new facial animation");
    legacy.writeSettings();Game again;
    check(!again.screenShake&&!again.reducedMotion&&again.language==Language::English,"Migrated options were not independent");
    again.mode=Mode::Settings;again.selected=SettingsMenu::Motion;
    Input right;right.rightPressed=true;tick(again,right);
    check(!again.screenShake&&again.reducedMotion,"Reduced detail changed the camera");
    click(again,200,184);
    Game reread;check(reread.screenShake&&reread.reducedMotion,"Full shake lost the reduced motion preference");
    check(bytes(activeDir/"soulforge.sav")==progressBefore,"Option changes altered the original save");
}

void nonlinearBossOrder(){
    // Four authored exploration routes skip road segments, then permit a safe
    // return through the cleared room. Damage is a clear-state fixture here.
    struct Route{int room,entryReq;float startX,startY,endX;};
    for(const auto&route:std::array<Route,4>{{{4,0,1504,448,2080},{8,1,2880,448,3952},{6,5,4496,400,6020},{11,10,5824,448,6580}}}){
        auto g=fresh();g.save.bodies[1]=true;g.spirit=true;for(int i=10;i<18;i++)g.save.collected[i]=true;
        g.enterRoom(0,route.startX,route.startY);g.mode=Mode::Playing;useDoor(g,route.room,route.entryReq);check(g.roomId==route.room,"Exploration entrance rejected valid prerequisites");
        useDoor(g,0,12);check(g.roomId==route.room,"Forward shortcut opens before clearing native enemies");
        check(g.enemies.size()>=2,"Exploration room has too few native enemies");
        for(size_t i=0;i+1<g.enemies.size();i++){g.damageEnemy(g.enemies[i],100000);}tick(g);useDoor(g,0,12);check(g.roomId==route.room,"Shortcut ignores last living native enemy");
        g.damageEnemy(g.enemies.back(),100000);tick(g);check(g.cleared(route.room),"Native clear history not recorded");useDoor(g,0,12);check(g.roomId==0&&close(g.player.x,route.endX)&&!g.blocked(g.player.rect()),"Forward shortcut has an unsafe or wrong mainland destination");
        useDoor(g,route.room,12);check(g.roomId==route.room&&close(g.player.x,1200)&&g.enemies.empty(),"Far endpoint cannot return through cleared room");useDoor(g,0,0);check(g.roomId==0&&close(g.player.x,route.startX)&&close(g.player.y,route.startY),"Bypass cannot return to original entrance");
        Game restored;check(restored.cleared(route.room),"Cleared shortcut relocks on restart");
    }
    auto g=fresh();g.save.bosses[0]=true;authoredRoom(g,0,7020,400);g.player.invuln=999;Input right;right.right=true;right.jump=true;right.jumpPressed=true;tick(g,right);right.jumpPressed=false;tick(g,right,100);check(g.player.x<7072,"Chapel bypass can reach final boss before Choir is defeated");
    g.save.bosses[1]=true;tick(g,right,120);check(g.player.x>7104,"Final arena seal remains shut after Choir victory");

}

void naturalCavernExits(){
    auto g=fresh();g.save.bosses.fill(true);
    for(int region:{1,2,6,9,11,12}){
        const float offset=mainOffset(region)>=0?float(mainOffset(region)):0;g.player=Player{};g.spirit=false;authoredRoom(g,region,832,672);g.player.invuln=999;bool exited=false;
        for(int frame=0;frame<900;frame++){Input in;in.right=true;in.jump=true;in.jumpPressed=frame%39==0;in.shiftPressed=region==9&&frame==0;tick(g,in);if(g.player.x>offset+1184&&g.player.y<=448.1f){exited=true;break;}}
        check(exited,"Unmodified cavern cannot be exited with a Vessel in region "+std::to_string(region)+" at "+std::to_string(g.player.x)+","+std::to_string(g.player.y));check(!g.blocked(g.player.rect()),"Cave exit embedded player in bedrock");
    }
    g.player=Player{};authoredRoom(g,2,800,512);g.player.body=Body::Vessel;Input in;in.right=true;in.jump=true;in.jumpPressed=true;tick(g,in);in.jumpPressed=false;tick(g,in,100);check(g.player.x>2560+848&&g.player.y<=448.1f,"Natural archive water bank traps a Vessel");

}

void hiddenRegionGates(){
    auto g=fresh();g.enterRoom(0,5824,448);g.mode=Mode::Playing;g.spirit=true;
    for(int i=10;i<17;i++)g.save.collected[i]=true;
    useDoor(g,11,10);check(g.roomId==0,"Chapel accepts fewer than eight memories");g.save.collected[17]=true;g.spirit=false;useDoor(g,11,10);check(g.roomId==0,"Chapel accepts wrong realm");g.spirit=true;useDoor(g,11,10);check(g.roomId==11,"Chapel refuses eight memories in spirit");g.spirit=false;useDoor(g,0,0);check(g.roomId==0&&!g.blocked(g.player.rect()),"Hidden chapel return is gated");
    g.player.body=Body::Vessel;g.spirit=true;use(g,ObjectKind::Memory,53);check(!g.save.collected[53],"Submerged secret accepts wrong body");g.player.body=Body::Eel;g.spirit=false;use(g,ObjectKind::Memory,53);check(!g.save.collected[53],"Submerged secret accepts wrong realm");g.spirit=true;use(g,ObjectKind::Memory,53);check(g.save.collected[53],"Abyssal spirit cannot recover deep-current lore");
    check(g.tileSolid(TileKind::CrownGate,false)&&g.tileSolid(TileKind::CrownGate,true),"Dawn is not sealed before the final battle");g.save.bosses[2]=true;check(!g.tileSolid(TileKind::CrownGate,false),"Dawn remains sealed after ending");

}

void newCharactersAndHiddenEnding(){
    auto g=fresh();auto talk=[&](int npc,int choice){g.npcId=npc;g.dialogueNode=0;g.mode=Mode::Dialogue;check(!dialogueView(g).text.empty(),"New character has no dialogue");chooseDialogue(g,choice);};
    talk(6,1);check(!g.save.storyFlags[17],"Ferryman granted reward without memories");for(int i=10;i<18;i++)g.save.collected[i]=true;int shards=g.save.shards;talk(6,1);talk(6,1);check(g.save.storyFlags[17]&&close(g.player.maxEnergy,120)&&g.save.shards==shards+20,"Ferryman reward missing or repeatable");
    talk(7,1);check(!g.save.storyFlags[19],"Hidden ending ignores the two faction quests");g.save.storyFlags[3]=g.save.storyFlags[7]=true;talk(7,1);check(g.save.storyFlags[19]&&!g.save.storyFlags[10]&&!g.save.storyFlags[11],"Unwritten ending promise not selected");
    g.save.bosses[0]=g.save.bosses[1]=true;g.enterRoom(5,800,448);g.mode=Mode::Playing;killFixture(g,12);check(g.save.endingOutcome==4&&g.save.endingsSeen[3],"Fourth ending outcome not persisted");
    g.enterRoom(4,112,448);check(g.enemies.empty(),"Fourth ending did not quiet the caves");g.writeSave();Game restored;check(restored.save.endingOutcome==4&&restored.save.endingsSeen[3]&&restored.save.storyFlags[17],"Hidden ending or ferryman inheritance lost on reload");
}

void heldInputsDoNotReactivateMenus(){
    auto g=fresh();const auto&objects=g.room().objects;auto forge=std::find_if(objects.begin(),objects.end(),[](const Object&o){return o.kind==ObjectKind::Forge;});check(forge!=objects.end(),"Hub forge missing");
    authoredRoom(g,0,forge->x,forge->y);Input edge;edge.interact=true;edge.interactPressed=true;tick(g,edge);check(g.mode==Mode::Forge,"Fresh E edge did not open forge");Input held;held.interact=true;tick(g,held,90);check(g.mode==Mode::Forge,"Held E immediately closed forge");tick(g);tick(g,edge);check(g.mode==Mode::Playing,"Released and pressed E did not close forge once");
    g.mode=Mode::Codex;g.lorePage=0;Input right;right.rightPressed=true;right.right=true;tick(g,right);right.rightPressed=false;tick(g,right,60);check(g.lorePage==1,"Held right turns multiple journal pages");
    g.mode=Mode::Dialogue;g.npcId=0;g.dialogueNode=0;g.selected=0;Input enter;enter.enterPressed=true;tick(g,enter);int node=g.dialogueNode;tick(g,{},60);check(node==1&&g.dialogueNode==node,"One Enter edge activates dialogue twice");
    g.mode=Mode::Title;Input click;click.mouseX=300;click.mouseY=250;click.mousePressed=true;tick(g,click);check(g.mode==Mode::Settings,"Settings pointer edge failed");click.mousePressed=false;tick(g,click,80);check(g.mode==Mode::Settings,"Stationary pointer reactivated settings row");
}

void fourOutcomesAndCyclePersistence(){
    for(int outcome=1;outcome<=4;outcome++){
        auto g=fresh();g.save.storyFlags.fill(false);g.save.bosses[0]=g.save.bosses[1]=true;
        g.save.storyFlags[10]=outcome==2;g.save.storyFlags[11]=outcome==3;g.save.storyFlags[19]=outcome==4;
        g.enterRoom(5,800,448);g.mode=Mode::Playing;killFixture(g,12);
        check(g.save.endingOutcome==outcome&&g.save.endingsSeen[outcome-1],"Final choice did not produce its distinct outcome");
        g.npcId=5;g.dialogueNode=0;g.mode=Mode::Dialogue;chooseDialogue(g,1);
        check(g.save.endingOutcome==outcome,"Post-ending witness rewrote the completed world");
        g.enterRoom(1,112,448);size_t expected=0;
        for(const auto&s:g.room().spawns)if(!g.spawnDefeated(s))expected++;
        check(g.enemies.size()==expected,"Completed world has the wrong surviving enemies");
        g.writeSave();Game restored;restored.continueGame();
        check(restored.save.endingOutcome==outcome&&restored.save.endingsSeen[outcome-1],"Outcome changed after reloading");
        check(restored.investigation.page==bell::Page::Opening&&restored.investigation.item==harbor::Pier,"Lost final meeting on reload");
        skipReel(restored);check(restored.mode==Mode::Ending&&!restored.spirit&&restored.save.bell.home.returned,"Meeting did not wake in Matter");restored.selected=1;Input enter;enter.enterPressed=true;tick(restored,enter);
        check(restored.save.cycle==1&&restored.save.endingOutcome==0&&restored.save.endingsSeen[outcome-1]&&!restored.save.bosses[2],"New cycle failed to reset world and preserve ending history");
        Game next;check(next.save.cycle==1&&next.save.endingsSeen[outcome-1],"Ending history did not survive a new-cycle save");
    }
}

void versionFourMigration(){
    auto g=fresh();std::ostringstream payload;
    payload<<"3 3 160 448 87 4 1 2 751 2 2\n";
    for(int i=0;i<4;i++){payload<<"1 ";}for(int i=0;i<3;i++){payload<<"1 ";}for(int i=0;i<3;i++){payload<<(i==0)<<' ';}
    for(int i=0;i<16;i++){payload<<(i==3)<<' ';}for(int i=0;i<64;i++){payload<<(i==54)<<' ';}
    payload<<"\n2 1 9 \n2 1 1 1 ";for(int i=0;i<24;i++)payload<<(i==3||i==7)<<' ';payload<<"0 0 0 0 \n0 0 1 0 0 ";
    const auto data=payload.str();uint32_t hash=2166136261u;for(unsigned char c:data){hash^=c;hash*=16777619u;}
    {std::ofstream out(activeDir/"soulforge.sav",std::ios::binary|std::ios::trunc);out<<"SOULFORGE 4 "<<hash<<'\n'<<data;}
    Game migrated;check(migrated.hasSave,"Valid version-four save rejected");migrated.continueGame();
    check(migrated.roomId==0&&close(migrated.player.x,4000)&&close(migrated.player.y,448),"Version-four checkpoint not merged into matching mainland district");
    check(migrated.save.checkpoints[3]&&migrated.save.shards==87&&migrated.player.body==Body::Revenant&&migrated.player.soul==Soul::Frost&&migrated.player.weapon==Weapon::ThreadSickle,"Version-four character/checkpoint progress changed");
    check(migrated.save.storyFlags[3]&&migrated.save.storyFlags[7]&&migrated.save.collected[54]&&migrated.save.endingsSeen[1],"Version-four lore, promises or ending history lost");
    for(const auto&spawn:migrated.rooms[1].spawns)check(migrated.save.defeated[spawn.id],"Won legacy guardian district was repopulated");
    check(!migrated.save.defeated[120]&&migrated.save.trackedQuest==-1,"Migration invented unrelated world progress");
    migrated.writeSave();Game restored;check(restored.hasSave&&restored.save.checkpointRoom==0&&close(restored.save.checkpointX,4000)&&restored.save.defeated[10],"Migrated version-five save failed reload");
}

void persistentEnemyHistory(){
    auto g=fresh();const auto victim=std::find_if(g.enemies.begin(),g.enemies.end(),[](const Enemy&e){return e.kind<10;});check(victim!=g.enemies.end(),"Persistent enemy fixture missing");const int id=victim->id;g.damageEnemy(*victim,100000);tick(g);
    auto absent=[&](const Game&state){return std::none_of(state.enemies.begin(),state.enemies.end(),[&](const Enemy&e){return e.id==id&&!e.dead;});};
    check(g.save.defeated[id]&&!g.progressDirty,"Actual kill was not committed at end of update");g.enterRoom(4,112,448);g.enterRoom(0,128,448);check(absent(g),"Leaving and returning respawns defeated enemy");
    use(g,ObjectKind::Forge,0);check(g.save.checkpoints[0]&&absent(g),"Resting resets enemy history");g.mode=Mode::Playing;g.player.hp=1;g.player.invuln=0;g.damagePlayer(100,g.player.x+10);check(g.mode==Mode::Dead,"Death fixture did not enter dead state");g.respawn();check(absent(g)&&g.save.defeated[id],"Death/respawn resets cleared enemies");
    Game restored;restored.continueGame();check(absent(restored)&&restored.save.defeated[id],"Restart resets cleared enemies");
    restored.mode=Mode::Ending;restored.selected=1;Input enter;enter.enterPressed=true;tick(restored,enter);check(restored.save.cycle==1&&!restored.save.defeated[id]&&!absent(restored),"New cycle fails to refresh enemy population");
    const auto warden=std::find_if(restored.enemies.begin(),restored.enemies.end(),[](const Enemy&e){return e.kind==10;});
    const auto normal=std::find_if(restored.enemies.begin(),restored.enemies.end(),[](const Enemy&e){return e.kind==0;});
    check(warden!=restored.enemies.end()&&close(warden->maxHp,1100.f*1.22f)&&close(warden->hp,warden->maxHp),"New-cycle Warden must spawn immediately with scaled maximum and current health");
    check(normal!=restored.enemies.end()&&close(normal->maxHp,34.f*1.22f)&&close(normal->hp,normal->maxHp),"New-cycle ordinary enemy must spawn immediately with scaled maximum and current health");
}

void endingLiberationOpensShortcuts(){
    auto g=fresh();for(int outcome:{2,4}){
        g.save.endingOutcome=outcome;g.save.defeated.fill(false);g.enterRoom(4,112,448);g.mode=Mode::Playing;
        for(auto&e:g.enemies){g.damageEnemy(e,100000);}tick(g);check(g.cleared(4),"Released enemies prevent a cleared ending shortcut");useDoor(g,0,12);check(g.roomId==0&&close(g.player.x,2080),"Ending-released room cannot use forward exit");useDoor(g,4,12);check(g.roomId==4,"Ending-released shortcut cannot be used in reverse");
    }
}

void explicitQuestsAndTracking(){
    auto g=fresh();auto entries=questEntries(g);check(entries.size()==10&&quest(g,0).main&&quest(g,0).targetRoom==0&&quest(g,0).targetX>1280,"Quest list lacks main objective or absolute target");
    for(const auto&q:entries)check(q.targetRoom>=0&&g.rooms[q.targetRoom].playable&&q.targetX>=16&&q.targetX<g.rooms[q.targetRoom].w*Tile,"Quest target points into a removed source map");
    talk(g,0);check(quest(g,1).state==QuestState::Active&&g.save.trackedQuest==1&&g.questNotice.find("QUEST ACCEPTED")!=std::string::npos,"Accept does not activate and track a quest");
    for(int id:{11,12,13}){g.save.collected[id]=true;}const auto memory=std::find_if(g.rooms[0].objects.begin(),g.rooms[0].objects.end(),[](const Object&o){return o.kind==ObjectKind::Memory&&o.id==10;});check(memory!=g.rooms[0].objects.end(),"Quest memory missing");authoredRoom(g,0,memory->x,memory->y);Input interact;interact.interactPressed=true;tick(g,interact);
    check(g.save.collected[10]&&quest(g,1).state==QuestState::Ready&&!g.save.weapons[1]&&g.questNotice.find("READY TO TURN IN")!=std::string::npos,"Collecting final item did not visibly prepare turn-in");
    talk(g,0);check(quest(g,1).state==QuestState::Completed&&g.save.weapons[1]&&g.questNotice.find("QUEST COMPLETED")!=std::string::npos,"Turn-in did not complete quest and award weapon");
    talk(g,2);check(quest(g,2).state==QuestState::Ready&&!g.save.weapons[2],"Already owned items bypass explicit quest acceptance");talk(g,2);check(quest(g,2).state==QuestState::Completed&&g.save.weapons[2],"Second conversation does not turn in an accepted ready quest");
    g.mode=Mode::Playing;Input open;open.questPressed=true;tick(g,open);check(g.mode==Mode::Quests,"V does not open quest list");g.selected=4;Input enter;enter.enterPressed=true;tick(g,enter);check(g.save.trackedQuest==4&&trackedQuest(g).id==4,"Quest list selection does not set tracked objective");tick(g,{},90);check(g.selected==4&&g.save.trackedQuest==4&&g.mode==Mode::Quests,"Held or neutral input repeats quest navigation");
    Game restored;check(restored.save.trackedQuest==4,"Tracked objective does not persist");
    Input next;next.rightPressed=true;tick(g,next);check(g.selected==6,"Quest list next-page button does not reach lower tasks");Input click;click.mouseX=90;click.mouseY=125;click.mousePressed=true;tick(g,click);check(g.selected==7,"Quest list visible row click maps incorrectly");click.mouseX=400;click.mouseY=295;tick(g,click);check(g.save.trackedQuest==7,"Quest track pointer button misses visible target");
    g.save.bosses[0]=true;g.save.visited[5]=true;check(quest(g,0).title=="WHERE THE LINE BROKE"&&quest(g,0).targetX>3840&&quest(g,0).targetX<5120,"A bypassed Choir is omitted from the main objective");
}

void continuousBoundaryAndSafeLandings(){
    auto g=fresh();authoredRoom(g,0,1240,448);g.player.invuln=999;const size_t objects=g.room().objects.size();Input right;right.right=true;tick(g,right,70);check(g.roomId==0&&g.regionId()==1&&g.player.x>1280&&g.room().objects.size()==objects&&g.save.visited[1],"Mainland district transition requires a door or fails discovery");
    const auto rooms=makeWorld();for(const auto&r:rooms)if(r.playable)for(const auto&o:r.objects)if(o.kind==ObjectKind::Door){
        g.save.bosses.fill(true);g.player=Player{};g.spirit=false;g.enterRoom(o.targetRoom,o.targetX,o.targetY);g.enemies.clear();g.mode=Mode::Playing;const float enteredX=g.player.x,enteredY=g.player.y;
        check(close(enteredX,o.targetX)&&close(enteredY,o.targetY)&&!g.blocked(g.player.rect()),"Door landing required automatic fallback to another checkpoint");tick(g,{},5);check(close(g.player.y,o.targetY)&&g.player.grounded,"Door landing has no stable floor");
    }
}

#include "buried_story_tests.inc"
#include "combat_expansion_tests.inc"
#include "depth_tests.inc"

void deterministicStress(){
    auto g=fresh();g.rng=0x12345678u;g.save.bodies.fill(true);g.save.souls.fill(true);uint32_t r=0xC0FFEEu;
    auto random=[&](){r^=r<<13;r^=r>>17;r^=r<<5;return r;};
    for(int i=0;i<13000;i++){
        if(i%1000==0){int region=i/1000;g.enterRoom(region,128,448);g.mode=Mode::Playing;float enteredX=g.player.x,enteredY=g.player.y;g.player=Player{};g.player.x=enteredX;g.player.y=enteredY;g.player.body=Body(region%4);g.player.soul=Soul(region%3);g.save.body=g.player.body;g.save.soul=g.player.soul;}
        Input in;uint32_t bits=random();in.left=(bits&3)==0;in.right=(bits&3)!=0;in.jump=(bits&16)!=0;in.jumpPressed=(bits%37)==0;in.attackPressed=(bits%13)==0;in.castPressed=(bits%29)==0;in.dashPressed=(bits%89)==0;in.shiftPressed=(bits%173)==0;in.healPressed=(bits%211)==0;in.interactPressed=(bits%397)==0;in.up=(bits%11)==0;
        if(g.mode==Mode::Choice)in.numberPressed[bits%3]=true;
        else if(g.mode==Mode::Dead||g.mode==Mode::Ending||g.mode==Mode::Dialogue)in.enterPressed=true;
        else if(g.mode!=Mode::Playing)in.escPressed=true;
        tick(g,in);
        check(std::isfinite(g.player.x)&&std::isfinite(g.player.y)&&std::isfinite(g.player.hp)&&std::isfinite(g.player.energy),"Nonfinite player state in deterministic stress");
        check(g.player.x>=16&&g.player.x<=g.room().w*Tile-16&&g.player.y>=0&&g.player.y<=g.room().h*Tile+32,"Player escaped bounded world during stress");
        check(g.player.hp>=0&&g.player.hp<=g.player.maxHp+.1f&&g.player.energy>=0&&g.player.energy<=g.player.maxEnergy+.1f,"Vitals violated bounds during stress");
        check(g.projectiles.size()<1000&&g.particles.size()<5000&&g.enemies.size()<100,"Unbounded simulation collection growth");
    }
}
}

int main(){
    try{
        const std::vector<std::pair<std::string,std::function<void()>>> tests{
            {"world_content_integrity",worldIntegrity},{"held_jump_and_ashwing_physics",jumpPhysics},{"collision_realm_and_revenant",collisionAndRealm},{"water_and_exit_stair",waterLocomotion},
            {"authored_progression_fixture_not_manual_playthrough",authoredProgressionFixture},{"physical_continuous_mainland_and_four_excursions",physicalRegionCorridors},{"projectile_boss_kill_iterator_safety",projectileBossKill},{"twelve_inherited_trait_effects",inheritedTraits},
            {"death_and_checkpoint",deathCheckpoint},{"build_story_save_roundtrip",saveRoundTrip},{"pending_reward_survives_restart",pendingRewardPersistence},{"legacy_v2_and_v3_to_v5_migration",legacyVersionTwoMigration},{"seeded_review_starts",seededReviewStarts},{"nested_save_isolation",nestedSaveIsolation},{"corrupt_save_backup_recovery",corruptedSaveFallback},{"six_npcs_quests_choices_and_journal",narrativeQuestsAndChoice},{"pointer_menus_and_keyboard_coexistence",pointerMenusAndActions},{"three_distinct_weapon_mechanics",distinctWeaponMechanics},{"symmetric_material_and_spirit_terrain",symmetricRealmTerrain},{"physical_two_realm_resonator_puzzle",twoRealmResonatorPuzzle},{"bilingual_settings_independent_persistence",bilingualSettingsPersistence},{"four_cleared_bypasses_and_guardian_seal",nonlinearBossOrder},{"natural_cavern_and_water_exits",naturalCavernExits},{"hidden_chapel_and_postending_gates",hiddenRegionGates},{"new_characters_and_fourth_ending",newCharactersAndHiddenEnding},{"held_inputs_do_not_reactivate",heldInputsDoNotReactivateMenus},{"four_outcomes_and_cycle_persistence",fourOutcomesAndCyclePersistence},{"v4_to_v5_mainland_and_cleared_guardian_migration",versionFourMigration},{"defeated_enemies_persist_until_new_cycle",persistentEnemyHistory},{"released_ending_enemies_do_not_lock_shortcuts",endingLiberationOpensShortcuts},{"explicit_quest_accept_ready_turnin_tracking",explicitQuestsAndTracking},{"continuous_boundary_and_safe_door_landings",continuousBoundaryAndSafeLandings},{"buried_city_acceptance_testimony_and_save",buriedStoryChecks},{"boss_patterns_and_expanded_builds",combatExpansionChecks},{"shop_and_save_v6",shopPersistenceChecks},{"physical_depth_routes",depthRoutes},{"deterministic_13000_tick_stress",deterministicStress}
        };
        int failures=0;for(const auto&test:tests){try{
            sf::checks::SaveSandbox saves;
            activeDir=saves.path();
            test.second();std::cout<<"PASS "<<test.first<<'\n';}catch(const std::exception&e){failures++;std::cerr<<"FAIL "<<test.first<<": "<<e.what()<<'\n';}}
        std::cout<<(tests.size()-failures)<<'/'<<tests.size()<<" suites passed. Saves were isolated; no manual victory claim.\n";return failures?1:0;
    }catch(const std::exception&e){std::cerr<<"Test harness stopped: "<<e.what()<<'\n';return 2;}
}
