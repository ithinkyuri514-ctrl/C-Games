#include "grade.h"
#include "game.h"
#include "street.h"
#include "stairs.h"
#include "roots.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <chrono>

namespace sf {
namespace {
constexpr uint32_t Gold=0xf2c879,Teal=0x7de6d6,Red=0xf47b78,Violet=0xb8a0ec;
float sign(float x){return x<0?-1.f:1.f;}
std::filesystem::path savePath(int slot=0){
 const char* name=slot==1?"soulforge-2.sav":slot==2?"soulforge-3.sav":"soulforge.sav";
 if(const char* p=std::getenv("SOULFORGE_SAVE_DIR"))return std::filesystem::path(p)/name;
 if(const char* p=std::getenv("LOCALAPPDATA"))return std::filesystem::path(p)/"Soulforge"/name;
 return name;
}
uint32_t checksum(const std::string&s){uint32_t h=2166136261u;for(unsigned char c:s){h^=c;h*=16777619u;}return h;}
bool terrain(TileKind t,bool spirit,bool phasing=false){return t==TileKind::Stone||t==TileKind::Breakable||(t==TileKind::Material&&!spirit&&!phasing)||(t==TileKind::Spirit&&spirit);}
uint32_t elementColor(int e){return e==0?0xffb663:e==1?0x8fe5ed:e==2?0xb4c8ff:e==3?0xa8cd73:e==4?0xd7c8a6:e==5?0xb38de8:0xe69ec8;}
}

Game::Game(){rooms=makeWorld();loadSettings();load();rng=save.seed;selected=hasSave?1:0;}
void Game::loadSettings(){
 std::ifstream in(savePath().parent_path()/"settings.cfg");
 int version=0,lang=0,audio=0,noShake=0,full=0;
 if(in>>version>>lang>>audio>>noShake>>full&&version==1&&(lang==0||lang==1)){
  language=Language(lang);muted=audio!=0;screenShake=noShake==0;fullscreen=full!=0;toggleFullscreenRequested=fullscreen;
  int slot=0;if(in>>slot&&slot>=0&&slot<3)saveSlot=slot;
  // The original switch was labelled Screen Shake. Old files have no
  // animation preference. Keep their camera choice and play facial acting.
  int quiet=0;if(in>>quiet)reducedMotion=quiet==1;
 }
}
void Game::writeSettings(){
 try{auto p=savePath().parent_path();if(!p.empty())std::filesystem::create_directories(p);std::ofstream out(p/"settings.cfg",std::ios::trunc);out<<1<<' '<<int(language)<<' '<<muted<<' '<<!screenShake<<' '<<fullscreen<<' '<<saveSlot<<' '<<reducedMotion<<'\n';if(!out){toast="SETTINGS COULD NOT BE SAVED";toastTime=3;}}catch(...){toast="SETTINGS COULD NOT BE SAVED";toastTime=3;}
}
float Game::random(){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;if(!rng)rng=87421;return (rng&0xffffff)/16777216.f;}
bool Game::hasTrait(int id)const{return std::find(save.traits.begin(),save.traits.end(),id)!=save.traits.end();}
int Game::bossCount()const{return int(save.bosses[0])+int(save.bosses[1])+int(save.bosses[2]);}
int Game::regionAt(float x)const{if(tow::active(*this))return 0;if(roomId==0)for(const auto&d:room().districts)if(x>=d.x&&x<d.x+d.width)return d.sourceRoom;return roomId;}
int Game::regionId()const{return regionAt(player.x);}
int Game::biome()const{if(roomId==0)for(const auto&d:room().districts)if(player.x>=d.x&&player.x<d.x+d.width)return d.biome;return room().biome;}
std::string Game::regionName()const{if(tow::active(*this))return tow::place(tow::id(*this)).name.get(language);if(wake::active(*this))return wake::tale(save.funerals.current).place.get(language);if(roomId==0)for(const auto&d:room().districts)if(player.x>=d.x&&player.x<d.x+d.width)return d.name;return room().name;}
std::string Game::regionSubtitle()const{if(tow::active(*this))return tow::place(tow::id(*this)).goal.get(language);if(roomId==0)for(const auto&d:room().districts)if(player.x>=d.x&&player.x<d.x+d.width)return d.subtitle;return room().subtitle;}
void Game::resolveLocation(int&id,float&x,float&)const{if(id!=0){int offset=mainOffset(id);if(offset>=0){x+=offset;id=0;}}}
bool Game::tileSolid(TileKind t,bool inSpirit,bool phasing)const{
 if(t==TileKind::WardenGate)return !save.bosses[0];
 if(t==TileKind::ChoirGate)return !save.bosses[1];
 if(t==TileKind::CrownGate)return !save.bosses[2];
 return terrain(t,inSpirit,phasing);
}
void Game::announceQuest(const std::string&text){questNotice=text;questNoticeTime=6;sound(7,.6f);}
bool Game::spawnDefeated(const Spawn&s)const{
 if(tow::active(*this)&&s.id>=tow::first)return tow::defeated(*this,s.id);
 if(s.id>=west::first)return west::defeated(*this,s);
 if(wake::active(*this)&&s.id>=wake::firstFoe)return wake::dead(*this,s);
 if(s.id>=city::firstEnemy&&s.id<city::firstEnemy+city::siteCount*city::foesPerSite){
    int a=s.id-city::firstEnemy;
    return (save.city.page().sites[a/city::foesPerSite].dead&(1u<<(a%city::foesPerSite)))!=0;
 }
 if(s.id>=0&&s.id<int(save.defeated.size())&&save.defeated[s.id])return true;
 if(s.kind>=10&&s.kind<=12)return save.bosses[s.kind-10];
 return s.kind<10&&(save.endingOutcome==4||(save.endingOutcome==2&&s.id%2==0));
}
bool Game::cleared(int id)const{return id>=0&&id<int(rooms.size())&&!rooms[id].spawns.empty()&&std::all_of(rooms[id].spawns.begin(),rooms[id].spawns.end(),[&](const Spawn&s){return spawnDefeated(s);});}
void Game::updateQuestProgress(const std::vector<QuestView>&previous){
 const auto now=questEntries(*this);
 for(const auto&q:now)for(const auto&old:previous)if(q.id==old.id){
  if(q.state==QuestState::Ready&&old.state==QuestState::Active){announceQuest("READY TO TURN IN: "+q.title);save.trackedQuest=q.id;progressDirty=true;return;}
 }
 for(const auto&q:now)for(const auto&old:previous)if(q.id==old.id&&q.main&&q.objective!=old.objective){announceQuest("MAIN OBJECTIVE UPDATED: "+q.objective);return;}
}
void Game::notify(const std::string&s,float seconds){message=s;messageTime=seconds;}
void Game::sound(int id,float volume){sounds.push_back({id,volume});}
void Game::burst(float x,float y,uint32_t c,int n){for(int i=0;i<n&&particles.size()<400;i++){float a=random()*6.283185f,sp=15+random()*70;float life=.3f+random()*.6f;particles.push_back({x,y,std::cos(a)*sp,std::sin(a)*sp,life,life,c,1+int(random()*2)});}}
void Game::applyTraits(){player.maxHp=100.f+2*cage::delivered(*this)+(west::has(*this,west::Farewell)?10:0)+(save.funerals.toasts==wake::wholeTable?8:0)+(save.funerals.meal==0?12:0)+save.upgrades*10+(hasTrait(1)?30:0);player.maxEnergy=100+(save.funerals.meal==6?18:0)+(hasTrait(2)?30:0)+(save.storyFlags[17]?20:0);player.hp=std::min(player.hp,player.maxHp);player.energy=std::min(player.energy,player.maxEnergy);}
const std::vector<ShopItem>& shopCatalog(){static const std::vector<ShopItem> items={
 {"Ashhammer","A slow crushing arc. Staggers foes and breaks shielded stances.",55,0,3,0},
 {"Gravebow","Loose a fast bone arrow without spending soul energy.",65,0,4,0},
 {"Chainwhip","A long sweep strikes several enemies. Keep foes at a distance.",85,0,5,1},
 {"Venom soul","Three venom needles poison targets over time.",60,1,3,0},
 {"Grave soul","A seeking bone spirit restores vitality when it strikes.",80,1,4,1},
 {"Void soul","A slow implosion bursts across nearby enemies.",100,1,5,2},
 {"Flask refill","Restore all three healing flasks. Resting at a forge is free.",12,2,0,0}};return items;}
bool Game::shopOwned(int index)const{if(index<0||index>=int(shopCatalog().size()))return false;const auto&i=shopCatalog()[index];return i.category==0?save.weapons[i.item]:i.category==1?save.souls[i.item]:player.flasks>=3;}
bool Game::purchase(int index){
 if(spirit||index<0||index>=int(shopCatalog().size()))return false;
 const auto&i=shopCatalog()[index];
 if(shopOwned(index)){notify(i.category==2?"Your flasks are already full.":"You already own this inheritance.");return false;}
 if(bossCount()<i.requiredBosses){notify("Defeat more guardians to unlock this trade.");return false;}
 const int cost=market::price(*this,index);
 if(save.shards<cost){notify("Not enough shards for this trade.");return false;}
 save.shards-=cost;if(i.category==0){save.weapons[i.item]=true;player.weapon=Weapon(i.item);}else if(i.category==1){save.souls[i.item]=true;player.soul=Soul(i.item);}else player.flasks=3;
 sound(8);writeSave();notify(i.category==2?"FLASKS REFILLED":"PURCHASED AND EQUIPPED",3);return true;
}
#include "market.inc"
#include "journeys.inc"
void Game::newGame(uint32_t worldSeed){
 confirmRestart=false;journeyActive=true;
 fishRest=fishFlight=0;investigation={};lastMove={};clinic={};echoTrack={};mapPortrait=false;destination={};route=city::State{};kit=pack::State{};logbook=wild::FieldLog{};tramRide=tram::Visit{};vigil=wake::Visit{};save=Save{};
 // A review seed must be in place before the first region, its resource
 // nodes and the initial autosave are created. Normal journeys pass zero.
 save.seed=worldSeed?worldSeed:(uint32_t(std::chrono::high_resolution_clock::now().time_since_epoch().count())|1u);
 rng=save.seed;rooms=makeWorld();player=Player{};spirit=false;applyTraits();enterRoom(0,128,448);mode=Mode::Playing;hasSave=true;questNotice.clear();questNoticeTime=0;writeSave();message.clear();messageTime=0;
}
void Game::continueGame(){fishRest=fishFlight=0;investigation={};lastMove={};clinic={};echoTrack={};mapPortrait=false;destination={};route=city::State{};kit=pack::State{};logbook=wild::FieldLog{};tramRide=tram::Visit{};vigil=wake::Visit{};load();if(!hasSave){if(!slotOccupied)newGame();return;}confirmRestart=false;journeyActive=true;rng=save.seed;rooms=makeWorld();player=Player{};player.body=save.body;player.soul=save.soul;player.weapon=save.weapon;applyTraits();player.hp=player.maxHp;player.energy=player.maxEnergy;spirit=false;enterRoom(save.checkpointRoom,save.checkpointX,save.checkpointY);mode=Mode::Playing;city::restore(*this);bell::restore(*this);tow::restore(*this);if(save.funerals.inside)wake::enter(*this,save.funerals.current,true);if(save.pendingReward){choices=save.pendingChoices;selected=0;mode=Mode::Choice;}notify("Your memories endure. The forge remembers you.");harbor::resume(*this);ferry::resume(*this);}
namespace {
// Look far enough down a shaft to read the next landing before stepping off.
// Aim from the feet so that camera movement never changes the jump arc.
float framing(const Game& g,bool lookingDown=false){
    auto& p=g.player;
    float descent=std::clamp((p.y-460.f)/240.f,0.f,1.f);
    if(city::isActive(g))for(auto& s:g.route.sites){
        if(!s.chamber||p.y>s.deep+48)continue;
        float dx=std::min(std::abs(p.x-s.west),std::abs(p.x-s.east));
        float lip=std::abs(p.x-s.west)<std::abs(p.x-s.east)?s.upperWest:s.upperEast;
        if(p.y>lip-96&&dx<224)
            descent=std::max(descent,(1-std::clamp((dx-72)/152,0.f,1.f))*std::clamp((p.y-lip+96)/92.f,0.f,1.f));
    }
    if(g.roomId==0&&loft::enabled(g.room())&&p.y<245){
        float a=std::clamp((245-p.y)/215.f,0.f,1.f);
        float center=(lookingDown||p.vy>200.f)?201.f:304.f;
        return std::max(loft::top*16.f,(p.y-center)*a);
    }
    float bias=lookingDown?.14f:std::clamp((p.vy-40.f)/2200.f,0.f,.10f);
    return std::clamp(p.y-ScreenH*(.76f-descent*.172f-bias),0.f,std::max(0.f,float(g.room().h*Tile-ScreenH+36)));
}
}
void Game::enterRoom(int id,float x,float y){
 resolveLocation(id,x,y);
 if(id<0||id>=int(rooms.size()))return;
 stairway=Stairway{};actorMotion={};relay::clear(*this);
 line={};refrain={};kite={};dive={};roomId=id;save.room=id==tow::room?0:id;if(id<int(save.visited.size()))save.visited[id]=true;player.x=x;player.y=y;player.vx=player.vy=0;player.dashTime=0;player.dropTime=0;player.grounded=false;player.invuln=1;player.flight=0;enemies.clear();projectiles.clear();particles.clear();floatTexts.clear();nearObject=-1;
 pack::prepare(*this);
 // Old checkpoints may fall inside newly eroded terrain after a world upgrade.
 // A known, authored forge is a safe fallback; never spawn inside solid matter.
 if(blocked(player.rect())){const Object*nearest=nullptr;float distance=1e9f;for(const auto&o:room().objects)if(o.kind==ObjectKind::Forge&&std::abs(o.x-player.x)<distance){nearest=&o;distance=std::abs(o.x-player.x);}if(nearest){player.x=nearest->x;player.y=nearest->y;}}
 for(const auto&s:room().spawns){if(spawnDefeated(s))continue;Enemy e;e.x=e.homeX=s.x;e.y=e.homeY=s.y;e.kind=s.kind;e.id=s.id;e.hp=e.maxHp=(s.kind>=10?(s.kind==10?1100.f:s.kind==11?1600.f:2300.f):(s.kind==4?85.f:s.kind==8?65.f:s.kind==3?60.f:s.kind==5?42.f:s.kind==6?48.f:s.kind==7?30.f:s.kind==2?24.f:34.f))*(1+.22f*save.cycle);e.attackCd=1+random();city::empower(*this,e);wild::assign(*this,e);wake::arm(*this,e);west::arm(*this,e);tow::arm(*this,e);enemies.push_back(e);}
 lastRegion=regionId();save.visited[lastRegion]=true;
 cameraX=std::clamp(player.x-ScreenW*.42f,0.f,std::max(0.f,float(room().w*Tile-ScreenW)));cameraY=framing(*this);roomBanner=3.5f;worldCooldown=.4f;shake=0;
}
void Game::writeSave(){
 save.body=player.body;save.soul=player.soul;save.weapon=player.weapon;std::ostringstream o;o<<(west::has(*this,west::Inside)?0:save.city.inside?save.city.returnRoom:save.funerals.inside?wake::path(save.funerals.current).from:save.room)<<' '<<save.checkpointRoom<<' '<<save.checkpointX<<' '<<save.checkpointY<<' '<<save.shards<<' '<<save.deaths<<' '<<save.cycle<<' '<<save.upgrades<<' '<<save.seed<<' '<<int(save.body)<<' '<<int(save.soul)<<'\n';
 for(bool b:save.bodies)o<<b<<' ';
 for(bool b:save.souls)o<<b<<' ';
 for(bool b:save.bosses)o<<b<<' ';
 for(bool b:save.visited)o<<b<<' ';
 for(bool b:save.collected)o<<b<<' ';
 o<<'\n'<<save.traits.size()<<' ';for(int v:save.traits)o<<v<<' ';
 o<<'\n'<<int(save.weapon)<<' ';for(bool b:save.weapons)o<<b<<' ';for(bool b:save.storyFlags)o<<b<<' ';o<<save.pendingReward<<' ';for(int t:save.pendingChoices)o<<t<<' ';o<<save.endingOutcome<<' ';for(bool seen:save.endingsSeen)o<<seen<<' ';
 o<<'\n';for(bool dead:save.defeated)o<<dead<<' ';for(bool lit:save.checkpoints)o<<lit<<' ';o<<save.trackedQuest<<' ';city::saveJournal(o,save.city);pack::write(o,save.bag);
 o<<"FIELD "<<save.sighted<<' '<<save.vanquished<<' '<<save.intercepted<<'\n';tide::write(o,save.song);tram::write(o,save.album);wake::write(o,save.funerals);bell::write(o,save.bell);
 std::string payload=o.str();
 try{auto p=savePath(saveSlot);if(!p.parent_path().empty())std::filesystem::create_directories(p.parent_path());auto temp=p;temp+=".tmp";{std::ofstream f(temp,std::ios::binary|std::ios::trunc);f<<"SOULFORGE 7 "<<checksum(payload)<<'\n'<<payload;f.flush();if(!f)throw std::runtime_error("save");}auto backup=p;backup+=".bak";std::error_code ec;if(!readBackup&&std::filesystem::exists(p)){std::filesystem::copy_file(p,backup,std::filesystem::copy_options::overwrite_existing,ec);if(ec)throw std::runtime_error("backup");}
  std::filesystem::rename(temp,p);
  readBackup=false;slotOccupied=hasSave=true;progressDirty=false;toast="MEMORY INSCRIBED";toastTime=2;}catch(...){toast="SAVE FAILED - CHECK DISK ACCESS";toastTime=5;}
}
void Game::load(){
 hasSave=slotOccupied=readBackup=false;
 for(int attempt=0;attempt<2;attempt++){
  auto path=savePath(saveSlot);if(attempt)path+=".bak";
  std::error_code ec;
  if(std::filesystem::exists(path,ec)||ec)slotOccupied=true;
  std::ifstream file(path,std::ios::binary);
  std::string magic;int version=0;uint32_t hash=0;
  if(!(file>>magic>>version>>hash))continue;
  file.get();std::string payload((std::istreambuf_iterator<char>(file)),{});
  if(magic!="SOULFORGE"||version<2||version>7||checksum(payload)!=hash)continue;
  Save s;int body=0,soul=0;size_t count=0;std::istringstream in(payload);
  in>>s.room>>s.checkpointRoom>>s.checkpointX>>s.checkpointY>>s.shards>>s.deaths>>s.cycle>>s.upgrades>>s.seed>>body>>soul;
  int bodiesRead=version>=7?pack::bodyCount:4;
  int soulsRead=version>=7?pack::soulCount:version>=6?6:3;
  int weaponsRead=version>=7?pack::weaponCount:version>=6?6:3;
  for(int i=0;i<bodiesRead;i++)in>>s.bodies[i];
  for(int i=0;i<soulsRead;i++)in>>s.souls[i];
  for(auto&value:s.bosses)in>>value;
  const size_t visitedCount=version>=4?s.visited.size():12;
  for(size_t i=0;i<visitedCount;i++)in>>s.visited[i];
  for(auto&value:s.collected)in>>value;
  in>>count;
  bool valid=count<=3&&body>=0&&body<bodiesRead&&soul>=0&&soul<soulsRead&&s.checkpointRoom>=0&&s.checkpointRoom<city::roomIndex&&s.room>=0&&s.room<city::roomIndex&&std::isfinite(s.checkpointX)&&std::isfinite(s.checkpointY)&&s.shards>=0&&s.shards<=999999&&s.cycle>=0&&s.cycle<1000&&s.upgrades>=0&&s.upgrades<=5;
  if(!valid)continue;
  for(size_t i=0;i<count;i++){int trait=-1;in>>trait;if(trait<0||trait>=int(traitCatalog().size()))valid=false;s.traits.push_back(trait);}
  if(version>=3){
   int weapon=0;in>>weapon;
   for(int i=0;i<weaponsRead;i++)in>>s.weapons[i];
   const size_t flagCount=version>=4?s.storyFlags.size():16;
   for(size_t i=0;i<flagCount;i++)in>>s.storyFlags[i];
   in>>s.pendingReward;
   for(auto&choice:s.pendingChoices){in>>choice;if(choice<0||choice>=int(traitCatalog().size()))valid=false;}
   if(weapon<0||weapon>=weaponsRead)valid=false;
   else{s.weapon=Weapon(weapon);valid=valid&&s.weapons[weapon];}
  }
  if(version>=4){in>>s.endingOutcome;for(auto&seen:s.endingsSeen)in>>seen;if(s.endingOutcome<0||s.endingOutcome>4)valid=false;}
  else{
   // Versions 2/3 used the smaller 60x26 maps. Their identifiers and progress
   // remain stable; only authored checkpoint coordinates need migration.
   if(s.checkpointX<16||s.checkpointX>944||s.checkpointY<0||s.checkpointY>416)valid=false;
   s.checkpointX*=1.2f;s.checkpointY+=96;
   if(s.bosses[2]){s.endingOutcome=s.storyFlags[10]?2:s.storyFlags[11]?3:1;s.endingsSeen[s.endingOutcome-1]=true;}
  }
  if(version>=5){for(auto&dead:s.defeated)in>>dead;for(auto&lit:s.checkpoints)in>>lit;in>>s.trackedQuest;if(s.trackedQuest< -1||s.trackedQuest>tow::watch)valid=false;}
  else{
   // Earlier saves retained boss victories but had no individual enemy history.
   // Preserve cleared guardian districts rather than repopulating a won battle.
   for(int b=0;b<3;b++)if(s.bosses[b])for(const auto&spawn:rooms[b==0?1:b==1?3:5].spawns)if(spawn.id>=0&&spawn.id<256)s.defeated[spawn.id]=true;
   if(s.checkpointRoom>=0&&s.checkpointRoom<16)s.checkpoints[s.checkpointRoom]=true;
   resolveLocation(s.checkpointRoom,s.checkpointX,s.checkpointY);
   if(mainOffset(s.room)>=0)s.room=0;
  }
  if(version>=7&&(!city::loadJournal(in,s.city)||!pack::read(in,s.bag)))valid=false;
  if(version>=7&&valid){
   in>>std::ws;
   if(!in.eof()){
    std::string tag;
    if(!(in>>tag>>s.sighted>>s.vanquished>>s.intercepted)||tag!="FIELD"||
       (s.sighted>>wild::entries)||(s.vanquished&~s.sighted)||s.intercepted<0)valid=false;
    if(valid){
        bool hasBell=false;
        in>>std::ws;
        if(!in.eof()&&!tide::read(in,s.song))valid=false;
        if(valid&&!in.eof()){
            in>>std::ws;
            if(!in.eof()&&!tram::read(in,s.album))valid=false;
            if(valid&&!in.eof()){
                in>>std::ws;
                if(!in.eof()&&!wake::read(in,s.funerals))valid=false;
                if(valid&&(!bell::read(in,s.bell,&hasBell)||!harbor::valid(s)||!palm::valid(s)||!tow::valid(s)||!west::valid(s)||!bell::admissible(s)||(s.bell.hearing&&s.city.unlocked<115)))valid=false;
                for(int ch=0;ch<city::districtCount;ch++)if(s.bell.reasoned&bell::bit(ch)){
                    int pages=0;for(int k=0;k<10;k++)if(s.city.book[ch*10+k].complete)++pages;
                    if(pages<5)valid=false;
                }
                for(int k=0;k<wake::gateCount;k++)if(s.funerals.crossings[k]&&!s.bosses[k])valid=false;
                if(s.funerals.inside&&(s.city.inside||s.room!=wake::path(s.funerals.current).from))valid=false;
            }
        }
        // The pre-Bell bestiary ended its 21 common entries with Puppet.
        // Insert four new species without changing a single old boss record.
        if(valid&&!hasBell){
            auto migrate=[](uint64_t bits){
                constexpr uint64_t oldOrdinary=(uint64_t(1)<<21)-1;
                return (bits&oldOrdinary)|((bits&~oldOrdinary)<<4);
            };
            if((s.sighted>>44)!=0)valid=false;
            s.sighted=migrate(s.sighted);s.vanquished=migrate(s.vanquished);
        }
    }
   }
  }
  if(!valid)continue;
  const auto&checkpoint=rooms[s.checkpointRoom];
  valid=valid&&checkpoint.playable&&rooms[s.room].playable&&s.checkpointX>=16&&s.checkpointX<=checkpoint.w*Tile-16&&s.checkpointY>=0&&s.checkpointY<=checkpoint.h*Tile;
  if(in&&valid&&s.bodies[body]&&s.souls[soul]){s.body=Body(body);s.soul=Soul(soul);save=s;hasSave=true;readBackup=attempt!=0;return;}
 }
}
bool Game::solidAt(float x,float y,bool)const{
 int tx=int(std::floor(x/Tile)),ty=int(std::floor(y/Tile));
 return tileSolid(room().at(tx,ty),spirit,player.body==Body::Revenant&&player.dashTime>0)
    && y>=groundY(room(),tx,ty,x);
}
bool Game::blocked(Rect b)const{
 for(int y=int(std::floor(b.y/Tile));y<=int(std::floor((b.y+b.h-.01f)/Tile));y++)
  for(int x=int(std::floor(b.x/Tile));x<=int(std::floor((b.x+b.w-.01f)/Tile));x++)
   if(!(y<0&&loft::enabled(room())&&(room().at(x,y)==TileKind::Spirit||room().at(x,y)==TileKind::Material))&&
      tileSolid(room().at(x,y),spirit)&&hitsMatter(room(),b,x,y))return true;
 return false;
}
bool Game::canShift()const{
 Rect b=player.rect();
 for(int y=int(std::floor(b.y/Tile));y<=int(std::floor((b.y+b.h-.01f)/Tile));y++)
  for(int x=int(std::floor(b.x/Tile));x<=int(std::floor((b.x+b.w-.01f)/Tile));x++)
   if(!(y<0&&loft::enabled(room())&&(room().at(x,y)==TileKind::Spirit||room().at(x,y)==TileKind::Material))&&
      tileSolid(room().at(x,y),!spirit)&&hitsMatter(room(),b,x,y))return false;
 return true;
}
#include "movement.inc"

void Game::damagePlayer(float dmg,float fromX){
 if(player.invuln>0||player.dashTime>0||mode!=Mode::Playing)return;
 if(pack::parry(*this,dmg,fromX)||city::guard(*this,dmg))return;
 if(wake::deflect(*this,fromX))return;
 actorMotion.hit=.24f;
 tow::release(*this);player.hp-=dmg;player.invuln=save.funerals.meal==1?1.1f:.9f;player.vx=sign(player.x-fromX)*125;player.vy=-110;shake=4;flash=.15f;sound(5);burst(player.x,player.y-13,Red,14);floatTexts.push_back({player.x,player.y-30,1,"-"+std::to_string(int(dmg)),Red});
 if(city::hasCrest(*this,4))for(auto&e:enemies)if(!e.dead&&std::hypot(e.x-player.x,e.y-player.y)<90)damageEnemy(e,22,3);
 if(hasTrait(10))for(auto&e:enemies)if(!e.dead&&std::abs(e.x-player.x)<55&&std::abs(e.y-player.y)<55)damageEnemy(e,10,1);
 if(player.hp<=0&&save.city.familiar==7&&route.assistCd<=0){
  player.hp=1;player.invuln=2;route.assistCd=90;burst(player.x,player.y-13,Teal,24);
  notify(city::tr(*this,"守灯蛾替你挡住了一击。","Vigil moth took the fatal blow."),3);sound(8);
 }
 if(player.hp<=0){player.hp=0;mode=Mode::Dead;selected=0;save.deaths++;save.shards=save.shards*4/5;writeSave();sound(10);}
}
void Game::damageEnemy(Enemy&e,float dmg,int element){
 if(e.dead||(e.kind==west::guardian&&!west::alert(*this))||(e.kind>=wake::firstBoss&&!wake::engaged(*this)))return;
 if(kit.venom>0&&element<0){
    if(e.status==4)player.energy=std::min(player.maxEnergy,player.energy+3);
    e.status=4;e.statusTime=4;
 }
 dmg=wild::affinity(*this,e,city::weaponEffect(*this,e,dmg,element),element);
 if(e.seam>0&&dmg>=1)dmg=wild::unravel(*this,e,dmg);
 // Ritual armor opens while a guardian commits to an attack. Risk creates the
 // strongest counterattack window instead of making raw button speed decisive.
 if(e.kind>=10)dmg=wake::guard(*this,e,dmg);
 if(e.kind>=10)dmg*=e.phase==3?1.35f:e.phase==1?1.05f:.82f;
 if(e.kind==4&&e.breed<0&&e.phase!=3&&element<0&&(player.x-e.x)*e.facing>0)dmg*=.35f;
 if(e.kind==11&&!spirit)dmg*=.7f;
 if(hasTrait(6)&&e.status==3)dmg*=1.4f;
 if(hasTrait(7)&&!player.grounded)dmg*=1.3f;
 bool wet=room().at(int(e.x/Tile),int((e.y-6)/Tile))==TileKind::Water;bool oil=room().at(int(e.x/Tile),int((e.y-3)/Tile))==TileKind::Oil||room().at(int(e.x/Tile),int((e.y+2)/Tile))==TileKind::Oil;
 if(save.funerals.meal==2&&wet)dmg*=1.2f;
 if(save.funerals.meal==5&&e.kind>=10&&e.phase==3)dmg*=1.15f;
 if(element==1&&wet){dmg*=1.8f;floatTexts.push_back({e.x,e.y-42,1.2f,"CONDUCT",Teal});burst(e.x,e.y-12,Teal,15);}
 if(element==0&&(e.status==3||wet)){dmg*=1.4f;e.status=0;floatTexts.push_back({e.x,e.y-42,1,"STEAM",0xe1e8eb});}
 else if(element==0){e.status=1;e.statusTime=oil?5.f:3.f;if(oil){dmg*=1.6f;floatTexts.push_back({e.x,e.y-42,1,"IGNITE",Gold});}}
 else if(element==2){e.status=3;e.statusTime=wet?3.5f:2.f;}
 else if(element==1){e.status=2;e.statusTime=.6f;}
 else if(element==3){e.status=4;e.statusTime=4.f;}
 else if(element==4){player.hp=std::min(player.maxHp,player.hp+3.f);}
 else if(element==5){e.status=2;e.statusTime=1.2f;}
 e.hp-=dmg;e.hitFlash=.15f;if(e.kind<10)e.vx=sign(e.x-player.x)*100;shake=std::max(shake,e.kind>=10?1.8f:1.f);burst(e.x,e.y-12,elementColor(element),7);floatTexts.push_back({e.x,e.y-26,.8f,std::to_string(int(dmg)),element>=0?elementColor(element):0xffe5b2});
 if(hasTrait(4)&&element<0)player.hp=std::min(player.maxHp,player.hp+2);
 if(e.hp<=0){e.dead=true;if(e.id>=0&&e.id<int(save.defeated.size()))save.defeated[e.id]=true;progressDirty=true;sound(6);if(e.id>=0&&save.city.familiar==10)save.shards+=2;if(e.id>=0)save.shards+=e.kind>=10?35:e.kind>=3?8:4;player.energy=std::min(player.maxEnergy,player.energy+8);if(hasTrait(8))player.hp=std::min(player.maxHp,player.hp+8);burst(e.x,e.y-15,Gold,24);city::onKill(*this,e);wild::trophy(*this,e);pack::loot(*this,e);wake::killed(*this,e);west::killed(*this,e);tow::killed(*this,e);if(e.kind>=10&&e.kind<=12)bossDefeated(e);
  if(roomId!=0&&!tow::active(*this)&&roomId!=west::room&&!city::isActive(*this)&&!wake::active(*this)&&cleared(roomId))announceQuest("AREA CLEARED - THE FORWARD SHORTCUT IS OPEN");
 }
}
void Game::bossDefeated(Enemy&e){
 int id=e.kind-10;if(id<0||id>2)return;save.bosses[id]=true;
 // Do not erase while a projectile hit is being processed.
 for(auto&p:projectiles)p.life=0;
 player.hp=player.maxHp;player.energy=player.maxEnergy;player.flasks=3;save.checkpointRoom=roomId;save.checkpointX=player.x;save.checkpointY=player.y;
 const Object*refuge=nullptr;float nearest=1e9f;for(const auto&o:room().objects)if(o.kind==ObjectKind::Forge&&regionAt(o.x)==regionId()&&std::abs(o.x-player.x)<nearest){refuge=&o;nearest=std::abs(o.x-player.x);}if(refuge){save.checkpointX=refuge->x;save.checkpointY=refuge->y;if(refuge->id>=0&&refuge->id<16)save.checkpoints[refuge->id]=true;}
 if(id==0){save.bodies[1]=true;notify("CINDER WARDEN UNBOUND - Moth body inherited. Equip it at a forge.",8);}
 if(id==1){save.bodies[2]=true;save.souls[2]=true;notify("THE CHOIR FALLS SILENT - Revenant body and Frost soul inherited.",8);}
 if(id==2){save.endingOutcome=save.storyFlags[19]?4:save.storyFlags[10]?2:save.storyFlags[11]?3:1;save.endingsSeen[save.endingOutcome-1]=true;for(auto&other:enemies)if(other.kind<10&&(save.endingOutcome==4||(save.endingOutcome==2&&other.id%2==0)))other.dead=true;}
 bell::boss(*this,id);harbor::cue(*this,id);sound(9);shake=7;flash=.4f;writeSave();if(id==2){mode=Mode::Ending;selected=0;notify(city::tr(*this,"传令管安静了。闸轮正在减速。","Silence in the pipes. The gate slows."),8);}else offerTraits();
}
void Game::offerTraits(){
 std::vector<int> pool;for(int i=0;i<int(traitCatalog().size());i++)if(!hasTrait(i))pool.push_back(i);for(int i=0;i<3;i++){int n=int(random()*pool.size())%int(pool.size());choices[i]=pool[n];pool.erase(pool.begin()+n);}selected=0;mode=Mode::Choice;save.pendingReward=true;save.pendingChoices=choices;writeSave();
}
void Game::respawn(){if(tow::active(*this)){tow::respawn(*this);return;}if(roomId==west::room){west::respawn(*this);return;}if(wake::active(*this)){wake::revive(*this);return;}if(city::isActive(*this)){city::respawn(*this);return;}player=Player{};player.body=save.body;player.soul=save.soul;player.weapon=save.weapon;applyTraits();player.hp=player.maxHp;player.energy=player.maxEnergy;spirit=false;enterRoom(save.checkpointRoom,save.checkpointX,save.checkpointY);mode=Mode::Playing;notify("Rekindled. Your inherited memories survive death.",4);}

void Game::interact(int ferryDirection){
 if(nearObject<0||nearObject>=int(room().objects.size()))return;
 Object o=room().objects[nearObject];
 if(city::invisible(*this,o))return;
 if(destination.id>=0&&roomId==destination.room&&spirit==destination.spirit&&
    o.x==destination.x&&o.y==destination.y&&(o.kind==ObjectKind::Npc||o.kind==ObjectKind::Merchant||o.kind==ObjectKind::OldMarket))destination={};
 auto requirement=[&](){switch(o.requirement){case 1:return save.bodies[1];case 2:return save.bodies[3];case 3:return player.body==Body::Revenant;case 4:return bossCount()>=2;case 5:return spirit;case 6:return spirit&&player.body==Body::Revenant;case 7:return save.storyFlags[13]&&save.storyFlags[14];case 8:return !spirit;case 9:return spirit&&player.body==Body::Eel;case 10:return spirit&&memoryCount(save)>=8;case 11:return bossCount()>=3;case 12:return cleared(roomId==0?o.targetRoom:roomId);default:return true;}};
 if(!requirement()){notify(o.requirement==1?"The passage remembers wings. Defeat the Cinder Warden.":o.requirement==2?"A drowned memory bars the way. Seek the Eel shrine.":o.requirement==3?"Equip a Revenant body at the forge to cross this seal.":o.requirement==4?"Two wardens bind the crown. Unbind their souls first.":o.requirement==6?"Only a Revenant in the spirit realm can hear the First Kiln.":o.requirement==7?"The inheritance is sealed. Align Dawn in matter and Dusk in spirit.":o.requirement==8?"This mechanism remembers sunlight. Return to the material realm with Q.":o.requirement==9?"Only an Abyssal body in the spirit realm can follow this drowned current.":o.requirement==10?"Eight recovered memories can name this doorway. Return with them in the spirit realm.":o.requirement==11?"The horizon will not open while the Hollow Sovereign still holds the Crown.":o.requirement==12?"Clear the remaining enemies in this refuge to open its forward shortcut.":"An echo without a body. Press Q to enter the Veil.",5);sound(11,.4f);return;}
 switch(o.kind){
 case ObjectKind::Ferry:ferry::begin(*this,o.id);break;
 case ObjectKind::Bedside:palm::begin(*this,o);break;
 case ObjectKind::WindPost:loft::use(*this,o);break;
 case ObjectKind::Towpath:tow::use(*this,o);break;
 case ObjectKind::Slipway:
    if(!save.bosses[2])break;
    if(spirit)notify(city::tr(*this,"两只手的凿痕。杏在现世等你。","Two sets of tool marks. Apricot waits in Matter."),4);
    else if(loft::reply(*this))loft::postscript(*this);
    else if(save.bell.home.launched)notify(city::tr(*this,"船底擦了一条白痕。明天再把它补好。","A new scrape on her keel. I'll mend it tomorrow."),5);
    else harbor::play(*this,harbor::Launch);
    break;
 case ObjectKind::Receiver:cage::use(*this,o.id);break;
 case ObjectKind::Relay:relay::read(*this,o.id);break;
 case ObjectKind::Marshal:bell::questionMarshal(*this);break;
 case ObjectKind::Sluice:west::use(*this,o.id);break;
 case ObjectKind::Instrument:bell::open(*this,o.id);break;
 case ObjectKind::Vigil:wake::interact(*this,o);break;
 case ObjectKind::Tram:tram::open(*this,o.id);break;
 case ObjectKind::BellShell:case ObjectKind::TideReader:case ObjectKind::Upwelling:
  tide::interact(*this,o,ferryDirection);break;
 case ObjectKind::CityDoor:case ObjectKind::Waterwheel:case ObjectKind::Waystone:
 case ObjectKind::CaseTask:case ObjectKind::CaseVault:case ObjectKind::CaseExit:case ObjectKind::Witness:case ObjectKind::Trace:case ObjectKind::Neighbours:
  city::interact(*this,o);break;
 case ObjectKind::Merchant:case ObjectKind::OldMarket:market::greet(*this);break;
 case ObjectKind::Door:enterRoom(o.targetRoom,o.targetX,o.targetY);writeSave();sound(4);break;
 case ObjectKind::Forge:player.hp=player.maxHp;player.energy=player.maxEnergy;player.flasks=3;save.checkpointRoom=roomId;save.checkpointX=o.x;save.checkpointY=o.y;if(o.id>=0&&o.id<16)save.checkpoints[o.id]=true;mode=Mode::Forge;forgeTab=0;selected=int(player.body);sound(8);writeSave();announceQuest("RESPAWN POINT SET - CLEARED ENEMIES STAY CLEARED");break;
 case ObjectKind::Memory:if(o.id>=0&&o.id<64&&!save.collected[o.id]){save.collected[o.id]=true;save.shards+=12;notify(o.text,7);burst(o.x,o.y-16,Teal,24);sound(7);writeSave();}else notify(o.text,6);break;
 case ObjectKind::Reliquary:if(o.id>=0&&o.id<64&&!save.collected[o.id]){save.collected[o.id]=true;offerTraits();sound(7);}else notify("The reliquary is quiet. Its memory lives in you.");break;
 case ObjectKind::BodyShrine:if(o.id>=0&&o.id<4){save.bodies[o.id]=true;player.body=Body(o.id);save.body=player.body;player.energy=player.maxEnergy;burst(o.x,o.y-15,Teal,30);notify(o.text,7);sound(8);writeSave();}break;
 case ObjectKind::SoulShrine:if(o.id>=0&&o.id<6){save.souls[o.id]=true;player.soul=Soul(o.id);save.soul=player.soul;burst(o.x,o.y-15,Violet,30);notify(o.text,7);sound(8);writeSave();}break;
 case ObjectKind::Seal:if(bossCount()>=2)notify("The seals are broken. The Crown of Silence awaits.");else notify(o.text,5);break;
 case ObjectKind::Sign:notify(wake::inscription(*this,o,false),7);break;
 case ObjectKind::Npc:npcId=o.id+(veil::absent(*this,o.id)?8:0);dialogueNode=0;selected=0;mode=Mode::Dialogue;sound(11);break;
 case ObjectKind::Resonator:
  if(o.id>=0&&o.id<2){
   int flag=13+o.id;
   if(save.storyFlags[flag]){notify("The resonator holds its note across both worlds.");break;}
   save.storyFlags[flag]=true;burst(o.x,o.y-20,o.id==0?Gold:Teal,32);sound(8);
   if(save.storyFlags[13]&&save.storyFlags[14]){if(!save.storyFlags[15]){save.shards+=30;save.storyFlags[15]=true;}notify("RESONANCE COMPLETE - 30 shards. The sealed observatory inheritance is awake.",7);}
   else notify(o.id==0?"DAWN ALIGNED - its counterpart waits on the blue stair in the spirit realm.":"DUSK ALIGNED - its counterpart waits on the amber stair in the material realm.",6);
   writeSave();
  }break;
 }
}

// Arrival effects belong to the traveller. A crossing on the pilot's
// line should honour the same soul, equipment and neighbourhood as a free Q.
void Game::veilCrossed(){
 ferry::change(*this);duet::cross(*this);wild::shift(*this,true);city::callNeighbours(*this);wake::handOver(*this);tram::shift(*this);
 int restored=(save.funerals.meal==3?6:0)+(save.funerals.relayed==255?4:0)+(save.city.familiar==3?8:0);
 if(save.bell.fixed(bell::Roots)){
     restored+=6;
     for(auto& p:projectiles)if(p.hostile&&p.activeIn(spirit)&&p.element==3&&std::hypot(p.x-player.x,p.y-player.y+10)<82)p.life=0;
 }
 player.energy=std::min(player.maxEnergy,player.energy+restored);
 route.boost=2;
 if(city::hasCrest(*this,16))player.invuln=std::max(player.invuln,.32f);
}
void Game::updatePlayer(const Input&in){
 actorMotion.tick(dt);
 player.invuln=std::max(0.f,player.invuln-dt);player.attackCd=std::max(0.f,player.attackCd-dt);player.castCd=std::max(0.f,player.castCd-dt);player.attackAnim=std::max(0.f,player.attackAnim-dt);player.dashCd=std::max(0.f,player.dashCd-dt);worldCooldown=std::max(0.f,worldCooldown-dt);
 player.inWater=room().at(int(player.x/Tile),int((player.y-8)/Tile))==TileKind::Water;player.energy=std::min(player.maxEnergy,player.energy+dt*(hasTrait(9)?15.4f:11.f));
 coyote=player.grounded?.11f:std::max(0.f,coyote-dt);jumpBuffer=in.jumpPressed?.13f:std::max(0.f,jumpBuffer-dt);attackBuffer=in.attackPressed?.18f:std::max(0.f,attackBuffer-dt);
 player.dropTime=(in.down&&player.dropTime>0)?.14f:std::max(0.f,player.dropTime-dt);
 int px=int(player.x/Tile),py=int(std::floor((player.y+1)/Tile));
 if(in.down&&in.jumpPressed&&player.grounded&&(arc::onBank(*this,player.x,player.y)||room().at(px,py)==TileKind::Platform||
    (roomId==0&&py<0&&loft::enabled(room())&&room().at(px,py)==(spirit?TileKind::Spirit:TileKind::Material))||
    (roomId==0&&wake::rail(save.funerals,px,py,spirit))||stairs::grate(*this,px,py))){
  player.dropTime=.14f;jumpBuffer=coyote=0;player.vy=66;player.grounded=false;
 }
 if(!fathoms::board(*this,in))tow::cast(*this,in);
 if(in.shiftPressed&&line.cast.hooked>=0)line.cast.crossed=true;
 if((in.shiftPressed||line.cast.crossed)&&worldCooldown<=0&&!tow::shift(*this)){
     if(canShift()){
         relay::shift(*this);spirit=!spirit;
         veilCrossed();
         worldCooldown=save.bell.fixed(bell::Mirror)?.32f:.55f;
         burst(player.x,player.y-12,spirit?Violet:Teal,30);sound(4);
     }else notify("Solid matter occupies your echo. Step clear, then shift.",2);
 }
 if(mode!=Mode::Playing)return;
 if(in.healPressed&&player.flasks>0&&player.hp<player.maxHp){player.flasks--;if(save.funerals.returned==market::full)player.energy=std::min(player.maxEnergy,player.energy+16);player.hp=std::min(player.maxHp,player.hp+(city::hasCrest(*this,5)?70:45)+(save.funerals.meal==4?15:0));burst(player.x,player.y-15,Teal,22);sound(12);}
 float direction=float(in.right)-float(in.left);if(direction)player.facing=direction>0?1:-1;float speed=hasTrait(11)?138.f:120.f;if(player.body==Body::Lynx)speed*=1.22f;else if(player.body==Body::Basalt)speed*=.90f;if(kit.speed>0)speed*=1.26f;if(player.inWater)speed*=player.body==Body::Eel?1.35f:(city::hasCrest(*this,2)?1.10f:.58f);
 float dashCost=city::hasCrest(*this,8)?7.f:player.body==Body::Vessel?10.f:12.f;
 if(!dive.riding()&&in.dashPressed&&player.dashCd<=0&&player.energy>=dashCost){bell::remember(*this,2,0);soaring=spirit&&in.up&&tide::complete(save.song)>=3;player.dashTime=.18f;player.dashCd=(city::hasCrest(*this,8)?.49f:.68f)*(save.city.familiar==4?.85f:1.f);player.energy-=dashCost;player.vy=0;tram::dash(*this);sound(3);if(hasTrait(5))for(auto&e:enemies)if(!e.dead&&std::abs(e.x-player.x)<90&&std::abs(e.y-player.y)<45)damageEnemy(e,12,1);}
 if(mode!=Mode::Playing)return;
 bool onStairs=!dive.riding()&&(line.cast.hooked>=0||stairs::climb(*this,in));
 if(!onStairs){
 if(player.dashTime>0){player.dashTime=std::max(0.f,player.dashTime-dt);player.vx=soaring?0:player.facing*370;player.vy=soaring?-385:0;if(frameCount%2==0)burst(player.x,player.y-12,spirit?Violet:Teal,1);}
 else{
  float target=direction*speed;float accel=player.grounded?1100.f:730.f;player.vx+=std::clamp(target-player.vx,-accel*dt,accel*dt);float gravity=player.inWater?260.f:720.f;
  if(jumpBuffer>0&&(coyote>0||tramRide.airJump||((player.body==Body::Moth||save.bell.home.keepsakes==4095)&&player.jumps<2)||(player.inWater&&player.body==Body::Eel))){player.vy=player.inWater&&player.body==Body::Eel?-180.f:kit.speed>0?-352.f:-315.f;player.jumps++;tramRide.airJump=false;player.grounded=false;coyote=0;jumpBuffer=0;sound(0,.65f);burst(player.x,player.y,Teal,6);}
  if(player.body==Body::Moth&&in.jump&&player.vy>20){gravity=50.f;player.vy=std::min(player.vy,55.f);}
  if(player.body==Body::Eel&&player.inWater){if(in.up||in.jump)player.vy-=600*dt;if(in.down)player.vy+=500*dt;player.vy*=std::pow(.2f,dt);gravity=70;}
  if(!in.jump&&player.vy<-145&&player.body!=Body::Eel)player.vy+=500*dt;
  player.vy=std::min(player.vy+gravity*dt,player.inWater?120.f:420.f);
 }
 pack::mobile(*this,in);
 tide::follow(*this,in);
 if(in.up&&!in.harvest&&player.dashTime<=0){
    int lip=roots::rim(*this);
    if(lip){
        player.vy=-181;player.grounded=false;
        if(!in.left&&!in.right)player.vx=player.y<=lip+11?player.facing*185.f:0.f;
    }
 }
 duet::lift(*this,in);loft::sail(*this,in);fathoms::floatBell(*this,in);
 bool wasGrounded=player.grounded;float falling=player.vy;
 // A separate horizontal move clears the contact flag before jumps.
  float flow=player.inWater?line.drift:(!wasGrounded&&player.dashTime<=0?line.push:0.f);
  float footX=player.x;
  player.grounded=false;movePlayer((player.vx+flow)*dt,player.vy*dt);
  if(!wasGrounded&&player.grounded&&falling>88)actorMotion.land=std::clamp(falling*.00072f,.10f,.19f);
  if(player.grounded&&player.dashTime<=0)
      actorMotion.stride=std::fmod(actorMotion.stride+std::abs(player.x-footX),44.f);
 pack::landed(*this,wasGrounded,falling);
 // Ending a phase dash inside a veil wall resolves to nearby free space.
 if(player.dashTime<=0&&blocked(player.rect())){float orig=player.x;bool found=false;for(int i=1;i<=64;i++){for(int d:{-player.facing,player.facing}){player.x=orig+d*i;if(!blocked(player.rect())){found=true;break;}}if(found)break;}if(!found)player.x=orig;}
 }
 if(attackBuffer>0&&player.attackCd<=0){
  attackBuffer=0;duet::strike(*this);tram::swing(*this);int weapon=int(player.weapon);
  bell::remember(*this,weapon==4||weapon==8||weapon==11||weapon==13?3:0,weapon);
  if(weapon>=6)pack::attack(*this,in,weapon);
  else{
  const float reach[]={44,68,44,52,36,105};const float cooldown[]={.31f,.48f,.23f,.82f,.50f,.56f};const float power[]={18,27,13,52,22,24};
  player.attackCd=cooldown[weapon];player.attackAnim=weapon==3?.38f:weapon==1?.25f:.18f;sound(1,.8f);
  Rect hit={player.x+(player.facing>0?2.f:-(reach[weapon]+2)),player.y-34,reach[weapon],40};if(weapon==2)hit={player.x-29,player.y-30,58,35};
  float damage=power[weapon]*(hasTrait(0)?1.2f:1.f);
  if(weapon==4)projectiles.push_back({player.x+player.facing*13,player.y-13,player.facing*420.f,in.up?-180.f:in.down?140.f:0.f,1.6f,-1,damage,false,2});
  else for(auto&e:enemies)if(!e.dead&&overlaps(hit,e.rect())){
   // The hammer knocks shields open before damage, rewarding its slow recovery.
   if(weapon==3&&e.kind<10){e.phase=3;e.timer=.7f;e.status=2;e.statusTime=.7f;}
   damageEnemy(e,damage);if(weapon==2)player.energy=std::min(player.maxEnergy,player.energy+2);
  }
  if(weapon!=4){auto&rm=rooms[roomId];for(int y=int(hit.y/Tile);y<=int((hit.y+hit.h)/Tile);y++)for(int x=int(hit.x/Tile);x<=int((hit.x+hit.w)/Tile);x++)if(x>=0&&y>=0&&x<rm.w&&y<rm.h&&rm.at(x,y)==TileKind::Breakable){rm.tiles[y*rm.w+x]=TileKind::Air;burst(x*Tile+8,y*Tile+8,Gold,12);save.shards++;sound(7,.35f);}}
 }
  actorMotion.swing=player.attackAnim;
  actorMotion.weapon=player.weapon;actorMotion.aim=int(in.down)-int(in.up);
  actorMotion.combo=(actorMotion.combo+1)%2;
 }
 int element=int(player.soul);const float soulCosts[]={21,21,21,25,29,34,36,34,39,35};float cost=soulCosts[element]*(hasTrait(3)?.75f:1.f)*(city::hasCrest(*this,7)?.7f:1.f);
 if(tramRide.freeCast>0)cost=0;
 if(in.castPressed&&player.castCd<=0){if(player.energy>=cost){
  bell::remember(*this,1,element);tramRide.freeCast=0;
  actorMotion.cast=.32f;actorMotion.channel=int(in.down)-int(in.up);
  player.energy-=cost;city::echoStar(*this);player.castCd=element>=3?.62f:.43f;float vy=in.up?-240.f:in.down?180.f:0.f;float vx=in.up?player.facing*90.f:player.facing*270.f;
  if(element>=6)pack::cast(*this,in,element);
  else if(element==3){float angle=std::atan2(vy,vx);for(int i=-1;i<=1;i++)projectiles.push_back({player.x+player.facing*13,player.y-13,std::cos(angle+i*.2f)*230,std::sin(angle+i*.2f)*230,1.6f,3,12,false,3});}
  else if(element==4)projectiles.push_back({player.x+player.facing*13,player.y-13,vx*.65f,vy*.65f,3.f,4,32,false,5});
  else if(element==5)projectiles.push_back({player.x+player.facing*13,player.y-13,vx*.48f,vy*.48f,2.5f,5,38,false,7});
  else {projectiles.push_back({player.x+player.facing*13,player.y-13,vx,vy,2.3f,element,28.f,false,element==1?3.f:5.f});}
  sound(2,.7f);
 }else{toast="SOUL ENERGY REKINDLING";toastTime=1.2f;}}
 auto under=room().at(int(player.x/Tile),int((player.y-1)/Tile));if(under==TileKind::Thorns&&player.body!=Body::Rowan)damagePlayer(12,player.x-player.facing);if(player.y>room().h*Tile+32){damagePlayer(25,player.x);if(mode==Mode::Playing){player.x=save.checkpointRoom==roomId?save.checkpointX:80;player.y=save.checkpointRoom==roomId?save.checkpointY:320;player.vy=0;}}
 nearObject=-1;float nearest=52;for(int i=0;i<int(room().objects.size());i++){const auto&o=room().objects[i];if(std::abs(o.x-player.x)>52||city::invisible(*this,o))continue;float d=std::hypot(player.x-o.x,player.y-o.y);if(d<nearest){nearObject=i;nearest=d;}}if(in.interactPressed&&mode==Mode::Playing)interact(int(in.up)-int(in.down));
}

#include "street_combat.inc"
void Game::updateEnemies(){
 std::vector<Enemy> additions;
 auto shot=[&](float x,float y,float vx,float vy,float life,int element,float damage,float radius=4.f){projectiles.push_back({x,y,vx,vy,life,element,damage,true,radius});};
 for(auto&e:enemies){
  if(e.dead)continue;
  if(std::abs(e.x-player.x)>ScreenW+240||std::abs(e.y-player.y)>ScreenH+160)continue;
  wild::sight(*this,e);
  if(e.seam>0)e.seam=std::max(0.f,e.seam-dt);
  e.hitFlash=std::max(0.f,e.hitFlash-dt);e.attackCd-=dt*(e.status==3?.65f:1.f);e.statusTime-=dt;if(e.statusTime<=0)e.status=0;
  if(e.status==1||e.status==4){e.hp-=(e.status==4?6.f:4.f)*dt;if(frameCount%10==0)burst(e.x,e.y-13,e.status==4?0xa8cd73:Gold,1);if(e.hp<=0){damageEnemy(e,.1f);continue;}}
  if(e.bound>0){e.bound=std::max(0.f,e.bound-dt);e.vx=0;continue;}
  float dx=player.x-e.x,dy=player.y-e.y,dist=std::abs(dx);float slow=e.status==3?.35f:e.status==2?.2f:1.f;
  if(e.phase!=1&&e.phase!=2)e.facing=dx<0?-1:1;
  if(e.breed>=0){wild::behave(*this,e,slow);continue;}
  if(e.rite.active){
   e.vx=0;e.vy=std::min(360.f,e.vy+700*dt);moveEnemy(e,0,e.vy*dt);continue;
  }
  if(e.kind==west::guardian){west::fight(*this,e,slow);continue;}
  if(e.kind>=wake::firstBoss){wake::fight(*this,e,slow);continue;}
  if(e.kind>=13){city::ai(*this,e,dx,dy,slow);continue;}
  if(e.kind>=10){
   if(!bell::inArena(*this,e)){
    e.attackCd=std::max(.43f,e.attackCd);e.phase=0;e.telegraph=0;e.actionTime=0;
    e.vx=std::clamp((e.homeX-e.x)*2.f,-28.f,28.f);
    if(std::abs(e.vx)>=1)e.facing=e.vx>=0?1:-1;
    e.vy=std::min(e.vy+700*dt,360.f);
    moveEnemy(e,e.vx*dt,e.vy*dt);
    continue;
   }
   if(!e.enraged&&e.hp<e.maxHp*.5f){e.enraged=true;burst(e.x,e.y-26,Red,26);floatTexts.push_back({e.x,e.y-55,2,"UNBOUND",Gold});sound(9,.35f);shake=3;}
   if(e.phase==0&&dist<440&&std::abs(dy)<230&&e.attackCd<=0){
    e.attackPattern=bell::nextStrike(*this,e);bell::lockOn(*this,e);e.phase=1;e.timer=(e.kind==10?(save.bell.fixed(bell::Fork)?1.06f:.78f):e.kind==11?.95f:.85f);
    if(e.attackPattern>=4)e.timer+=.26f;
    e.telegraph=e.timer;e.facing=dx<0?-1:1;e.vx=0;
   }
   if(e.attackPattern>=4&&(e.phase==1||e.phase==2))bell::alternate(*this,e,slow);
   else if(e.phase==1){
    e.timer-=dt;e.telegraph=std::max(0.f,e.timer);e.vx=0;
    if(frameCount%8==0)burst(e.x,e.y-30,e.kind==11?Violet:Red,1);
    if(e.timer<=0){
     e.phase=2;e.actionTime=0;e.timer=e.attackPattern==1?1.15f:.65f;float angle=std::atan2(e.aimY-e.y-10,e.aimX-e.x);
     if(e.kind==10){
      // Warden: committed charge, leaping hammer, low bell waves, arcing embers.
      if(e.attackPattern==0){e.vx=e.facing*(e.enraged?290.f:240.f);e.timer=.62f;}
      else if(e.attackPattern==1){e.vx=std::clamp((e.aimX-e.x)*1.5f,-190.f,190.f);e.vy=-320;e.timer=1.3f;}
      else if(e.attackPattern==2){for(int side:{-1,1})for(int i=0;i<(e.enraged?3:2);i++)shot(e.x+side*(14+i*18),e.y-7,side*(100.f+i*35),0,2.8f,0,12,5);}
      else {for(int i=-2;i<=2;i++){shot(e.x,e.y-34,e.facing*(65.f+(i+2)*28),-190.f+std::abs(i)*25,2.6f,0,11);projectiles.back().gravity=200;}}
     }else if(e.kind==11){
      // Choir: aimed fan, rising sweep, delayed vertical notes, ring with a gap.
      if(e.attackPattern==0){for(int i=-2;i<=2;i++)shot(e.x,e.y-28,std::cos(angle+i*.23f)*130,std::sin(angle+i*.23f)*130,3.3f,2,10);}
      else if(e.attackPattern==1){e.vx=-e.facing*110.f;e.vy=-210;e.timer=1.15f;}
      else if(e.attackPattern==2){for(int i=-2;i<=2;i++)shot(e.aimX+i*44,e.aimY-150-std::abs(i)*12,0,125,2.f,2,11,5);}
      else{for(int i=0;i<12;i++){float a=i*6.283185f/12;if(std::abs(std::atan2(std::sin(a-angle),std::cos(a-angle)))<.65f)continue;shot(e.x,e.y-30,std::cos(a)*105,std::sin(a)*105,3.f,2,10);}e.vx=-e.facing*70.f;}
     }else{
      // Sovereign: crossing lunge, marked spear rain, rotating stars, summoned echoes.
      if(e.attackPattern==0){e.vx=e.facing*310.f;e.vy=-80;e.timer=.58f;}
      else if(e.attackPattern==1){for(int i=-2;i<=2;i++)shot(e.aimX+i*48,e.aimY-185-std::abs(i)*20,i*8.f,150,2.4f,1,13,4);e.vx=-e.facing*80;e.vy=-180;}
      else if(e.attackPattern==2){for(int i=0;i<10;i++){float a=angle+.32f+i*.6283185f;shot(e.x,e.y-25,std::cos(a)*115,std::sin(a)*115,3.4f,5,11);}e.timer=.8f;}
      else{int live=0;for(const auto&n:enemies)if(!n.dead&&n.id<0)live++;for(int i=0;i<(e.enraged?2:1)&&live+i<3;i++){Enemy n;n.x=n.homeX=e.x+(i? -60.f:60.f);n.y=n.homeY=e.y-75;n.kind=7;n.hp=n.maxHp=22;n.id=-1;n.attackCd=1.5f;additions.push_back(n);}shot(e.x,e.y-25,std::cos(angle)*100,std::sin(angle)*100,3.f,5,10,6);}
     }
     sound(2,.5f);shake=2;
    }
   }else if(e.phase==2){
    float previous=e.actionTime;e.actionTime+=dt;e.timer-=dt;
    if(e.kind==10&&e.attackPattern==1&&e.grounded&&e.actionTime>.3f){for(int side:{-1,1})shot(e.x,e.y-8,side*150.f,0,2.2f,0,14,6);shake=5;e.timer=0;}
    if(e.kind==11&&e.attackPattern==1&&(!save.bell.fixed(bell::Choir)||e.actionTime<.88f)&&int(previous/.22f)!=int(e.actionTime/.22f))for(int side:{-1,1})shot(e.x,e.y-22,side*110.f,50,2.8f,2,10);
    if(e.kind==12&&!save.bell.fixed(bell::Boiler)&&e.enraged&&e.attackPattern==2&&previous<.4f&&e.actionTime>=.4f){for(int i=0;i<8;i++){float a=i*.785398f;shot(e.x,e.y-28,std::cos(a)*140,std::sin(a)*140,2.5f,5,10);}}
    if(e.timer<=0){e.phase=3;e.timer=e.enraged?.65f:.95f;e.telegraph=0;e.vx*=.2f;
     if((e.kind==10&&save.bell.fixed(bell::Winch))||(e.kind==12&&e.attackPattern==0&&save.bell.fixed(bell::Cam))){
        e.timer+=.47f;e.seam=std::max(e.seam,e.timer);sound(16,.52f);burst(e.x,e.y-15,Teal,8);
     }
    }
   }else if(e.phase==3){e.timer-=dt;e.vx*=.85f;if(e.timer<=0){e.phase=0;e.attackCd=e.enraged?.45f:.75f;}}
   else e.vx=dist>95&&dist<420?e.facing*(e.kind==12?45.f:25.f):0;
   e.vy=std::min(e.vy+700*dt,360.f);moveEnemy(e,e.vx*dt,e.vy*dt);
   if(e.phase!=3&&overlaps(player.rect(),e.rect()))damagePlayer(e.phase==2?16.f:8.f,e.x);
   continue;
  }
  street::act(*this,e,dx,dy,slow);
 }
 for(auto&e:additions)enemies.push_back(e);
}
void Game::updateProjectiles(){
 for(auto&p:projectiles){if(p.life<=0)continue;p.life-=dt;p.vy+=p.gravity*dt;
  if(p.hostile&&p.special==3&&p.life<1.82f){p.vx*=.64f;p.vy*=.64f;p.radius=6;p.special=0;}
  if(p.hostile&&p.special==5&&p.life<1.49f){p.vx=-p.vx*1.12f;p.vy=-p.vy*1.12f;p.special=0;if(p.activeIn(spirit))burst(p.x,p.y,Gold,5);}
  if(p.hostile&&p.special==6){
    if(p.life>.49f){if(p.activeIn(spirit)&&frameCount%12==0)burst(p.x,p.y,0xd6bd61,2);continue;}
    p.special=0;p.vy=-137;p.radius=6;
  }
  if(p.hostile&&p.activeIn(spirit)&&kit.ward>0&&std::hypot(p.x-player.x,p.y-player.y+12)<35){
    p.hostile=false;p.plane=0;p.special=0;p.life=std::max(p.life,1.1f);p.damage=std::max(p.damage*1.6f,24.f);
    p.vx=-p.vx*1.28f;p.vy=-p.vy*1.28f;p.gravity=0;p.element=2;
    burst(p.x,p.y,Teal,11);sound(4,.55f);
  }
  if(!p.hostile&&p.element==4){Enemy* nearest=nullptr;float distance=220;for(auto&e:enemies)if(!e.dead){float d=std::hypot(e.x-p.x,e.y-15-p.y);if(d<distance){nearest=&e;distance=d;}}if(nearest&&distance>1){float blend=std::min(1.f,dt*4);p.vx+=(170*(nearest->x-p.x)/distance-p.vx)*blend;p.vy+=(170*(nearest->y-15-p.y)/distance-p.vy)*blend;}}
  int steps=std::max(1,int(std::ceil(std::max(std::abs(p.vx),std::abs(p.vy))*dt/5)));
  for(int i=0;i<steps&&p.life>0;i++){p.x+=p.vx*dt/steps;p.y+=p.vy*dt/steps;if(tileSolid(room().at(int(std::floor(p.x/Tile)),int(std::floor(p.y/Tile))),p.plane?p.plane==2:spirit)&&p.y>=groundY(room(),int(std::floor(p.x/Tile)),int(std::floor(p.y/Tile)),p.x)){
   if(p.hostile&&p.special==4&&p.vy>0){
    p.life=1.04f;p.gravity=p.vx=p.vy=0;p.y-=7;p.special=6;p.radius=3;break;
   }
   if(!p.hostile&&room().at(int(p.x/Tile),int(p.y/Tile))==TileKind::Breakable){rooms[roomId].tiles[int(p.y/Tile)*room().w+int(p.x/Tile)]=TileKind::Air;save.shards++;}if(p.activeIn(spirit))burst(p.x,p.y,elementColor(p.element),5);p.life=0;break;
  }
  Rect hit={p.x-p.radius,p.y-p.radius,p.radius*2,p.radius*2};if(p.hostile){if(p.activeIn(spirit)&&overlaps(hit,player.rect())){damagePlayer(p.damage,p.x);p.life=0;}}
  else for(auto&e:enemies)if(!e.dead&&overlaps(hit,e.rect())){if(p.element!=5&&p.special!=1)damageEnemy(e,p.damage,p.element);
    if(p.special==2&&e.kind<10&&!e.dead){
        float pull=std::clamp(player.x-e.x,-73.f,73.f);
        moveEnemy(e,pull,0);e.vx=sign(pull)*145;
    }
    p.life=0;if(p.element==1){Enemy* next=nullptr;float closest=105;for(auto&other:enemies)if(&other!=&e&&!other.dead){float d=std::hypot(other.x-e.x,other.y-e.y);if(d<closest){next=&other;closest=d;}}if(next){float x0=e.x,y0=e.y-13;damageEnemy(*next,p.damage*.55f,1);for(int k=0;k<12;k++)particles.push_back({x0+(next->x-x0)*k/12,(y0+(next->y-13-y0)*k/12),0,0,.2f,.2f,Teal,2});}}break;}
  }
  if(p.special==1&&p.life<=0){
    burst(p.x,p.y,0xff9144,27);sound(5,.8f);shake=std::max(shake,3.f);
    for(auto& e:enemies)if(!e.dead&&std::hypot(e.x-p.x,e.y-15-p.y)<87)damageEnemy(e,p.damage,0);
  }
  if(!p.hostile&&p.element==5&&p.life<=0){burst(p.x,p.y,Violet,28);for(auto&e:enemies)if(!e.dead&&std::hypot(e.x-p.x,e.y-15-p.y)<72)damageEnemy(e,p.damage,5);}
  if(p.activeIn(spirit)&&frameCount%3==0&&p.life>0&&particles.size()<400)particles.push_back({p.x,p.y,-p.vx*.08f,-p.vy*.08f,.25f,.25f,elementColor(p.element),2});
 }
 projectiles.erase(std::remove_if(projectiles.begin(),projectiles.end(),[](const Projectile&p){return p.life<=0;}),projectiles.end());
}

// Observe the actual change of place, including a shortcut, tram, page turn
// or resurrection. Rejected interactions and blocked shifts never start a wipe.
// This observer runs after all early returns and never consumes game time.
struct PassageObserver {
 Game& g;
 const Mode mode;
 const int room,page;
 const bool veil,wet;
 const float x,y;
 explicit PassageObserver(Game& a,float delta):g(a),mode(a.mode),room(a.roomId),
  page(a.save.city.current),veil(a.spirit),wet(a.player.inWater),x(a.player.x),y(a.player.y){
   auto& t=g.crossing;
   if(t.age<t.duration)t.age+=std::clamp(delta,0.f,.05f);
   if(mode==Mode::Title||g.reducedMotion)t.age=1.f;
 }
 ~PassageObserver(){
  // Dialogue shifts exchange bodies too, but cannot parry or earn energy.
  if(veil!=g.spirit)wild::shift(g,false);
  if(g.mode!=Mode::Playing||mode==Mode::Title||g.reducedMotion)return;
  const float dx=g.player.x-x,dy=g.player.y-y;
  bool roomChange=room!=g.roomId||page!=g.save.city.current;
  bool travel=std::abs(dx)>640||std::abs(dy)>(room==wake::room?150:400);
  if(!roomChange&&!travel&&veil==g.spirit)return;
  auto& t=g.crossing;
  ++t.serial;t.age=0.f;
  t.x=std::clamp(int(g.player.x-g.cameraX),20,ScreenW-20);
  t.y=std::clamp(int(g.player.y-g.cameraY)-17,24,ScreenH-24);
  t.direction=dx>=0?1:-1;
  if(!travel&&!roomChange)t.kind=Passage::Veil;
  else if(wet||g.player.inWater||y>1260||g.player.y>1260)t.kind=Passage::Undertow;
  else if((!roomChange&&room==wake::room)||(roomChange&&(room==4||room==6||g.roomId==4||g.roomId==6||y>510||g.player.y>510)))t.kind=Passage::Tunnel;
  else t.kind=roomChange?Passage::Threshold:Passage::Traverse;
  t.duration=t.kind==Passage::Veil?.215f:t.kind==Passage::Traverse?.39f:.46f;
 }
};
void Game::update(float delta,const Input&input){
 PassageObserver crossingWatch(*this,delta);
 Input in=input;
 // Pointer actions share the exact rectangles drawn by the pixel UI. A stationary
 // cursor never overrides keyboard navigation.
 auto hit=[&](int x,int y,int w,int h){return in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;};
 auto button=[&](int index,int x,int y,int w,int h){if((in.mouseMoved||in.mousePressed)&&hit(x,y,w,h)){selected=index;if(in.mousePressed)in.enterPressed=true;}};
 // A modal scene owns pointer input, even when a menu is still
 // underneath. Its object hotspots overlap the two ending buttons.
 if(investigation.page==bell::Page::None&&!kit.open&&!logbook.open&&tramRide.page==tram::Page::Closed&&vigil.page==wake::Page::None)switch(mode){
 case Mode::Title:
  if(confirmRestart){
   button(0,210,239,103,24);button(1,327,239,103,24);
  }else for(int i=0;i<5;i++)button(i,196,173+i*23,248,21);
  break;
 case Mode::Pause:for(int i=0;i<4;i++)button(i,193,140+i*31,254,23);if(in.mousePressed&&hit(436,96,18,18))in.escPressed=true;break;
 case Mode::Settings:
  for(int i=0;i<SettingsMenu::Count;i++)button(i,SettingsMenu::left,SettingsMenu::y(i),SettingsMenu::width,SettingsMenu::height);
  if(in.mousePressed&&hit(524,68,18,18))in.escPressed=true;
  break;
 case Mode::Ending:for(int i=0;i<2;i++)button(i,135,277+i*30,370,22);break;
 case Mode::Choice:for(int i=0;i<3;i++)button(i,27+i*198,105,190,174);break;
 case Mode::Forge:{
  if(in.mousePressed){for(int i=0;i<4;i++)if(hit(70+i*126,84,118,21)){forgeTab=i;selected=0;}if(hit(560,56,18,18))in.escPressed=true;if(hit(355,245,214,26))in.enterPressed=true;if(hit(70,330,490,24))in.healPressed=true;}
  int count=forgeTab==0?pack::bodyCount:forgeTab==2?int(save.traits.size()):forgeTab==1?pack::soulCount:pack::weaponCount;
  for(int i=0;i<count;i++){
    if(forgeTab==2)button(i,70,140+i*37,173,30);
    else button(i,70+135*(i/7),116+i%7*23,132,22);
  }
  break;
 }
 case Mode::Shop:break;
 case Mode::Dialogue:{if(in.mousePressed&&hit(42,104,109,216))in.shiftPressed=true;int count=int(dialogueView(*this).options.size());for(int i=0;i<count;i++)button(i,166,216+i*(count>5?18:22),425,count>5?17:19);if(in.mousePressed&&hit(589,78,18,18))in.escPressed=true;break;}
 case Mode::Codex:break;
 case Mode::Quests:{
  const int count=int(questEntries(*this).size()),base=(selected/6)*6;
  for(int row=0;row<6&&base+row<count;row++)if((in.mouseMoved||in.mousePressed)&&hit(48,82+row*34,194,30))selected=base+row;
  if(in.mousePressed){if(hit(48,294,90,22))in.leftPressed=true;if(hit(152,294,90,22))in.rightPressed=true;if(hit(271,282,304,28))in.enterPressed=true;if(hit(580,35,18,18))in.escPressed=true;}
  break;
 }
 case Mode::Map:if(!mapPortrait&&in.mousePressed&&hit(574,51,18,18))in.escPressed=true;break;
 case Mode::Dead:if(in.mousePressed)in.enterPressed=true;break;
 case Mode::Playing:if(in.mousePressed)in.attackPressed=true;if(in.rightMousePressed)in.castPressed=true;break;
 }
 dt=std::clamp(delta,0.f,.05f);time+=dt;frameCount++;sounds.clear();shake=std::max(0.f,shake-dt*13);flash=std::max(0.f,flash-dt);roomBanner=std::max(0.f,roomBanner-dt);messageTime=std::max(0.f,messageTime-dt);toastTime=std::max(0.f,toastTime-dt);questNoticeTime=std::max(0.f,questNoticeTime-dt);if(in.mutePressed){muted=!muted;writeSettings();}
 for(auto&p:particles){p.life-=dt;p.x+=p.vx*dt;p.y+=p.vy*dt;p.vy+=40*dt;}particles.erase(std::remove_if(particles.begin(),particles.end(),[](const Particle&p){return p.life<=0;}),particles.end());for(auto&t:floatTexts){t.life-=dt;t.y-=22*dt;}floatTexts.erase(std::remove_if(floatTexts.begin(),floatTexts.end(),[](const FloatText&t){return t.life<=0;}),floatTexts.end());
 dialogueAge=mode==Mode::Dialogue?dialogueAge+dt:0.f;
 if(bell::input(*this,in))return;
 // Reading a conversation at a threshold ought not to swallow the next Q.
 // Combat timers remain paused until control returns to the player.
 if(mode==Mode::Dialogue||mode==Mode::Shop||vigil.page==wake::Page::Threshold||vigil.page==wake::Page::Supper||vigil.page==wake::Page::Conversation||vigil.page==wake::Page::Relic||
    route.panel==city::Panel::Echo||route.panel==city::Panel::Verify||route.panel==city::Panel::Signed||route.panel==city::Panel::Talk||route.panel==city::Panel::Windows||route.panel==city::Panel::Post||route.panel==city::Panel::Fireside)
     worldCooldown=std::max(0.f,worldCooldown-dt);
 if(wake::menu(*this,in))return;
 if(tram::input(*this,in))return;
 if(wild::menu(*this,in))return;
 if(pack::menu(*this,in))return;
 if(city::menu(*this,in))return;
 auto navigate=[&](int count){int old=selected;if(in.upPressed||in.leftPressed)selected=(selected+count-1)%count;if(in.downPressed||in.rightPressed)selected=(selected+1)%count;if(old!=selected)sound(11,.35f);};
 switch(mode){
 case Mode::Title:titleInput(in);return;
 case Mode::Pause:navigate(4);if(in.escPressed){mode=Mode::Playing;return;}if(in.enterPressed){if(selected==0)mode=Mode::Playing;else if(selected==1){mode=Mode::Codex;loreIndex=false;endingSelection=0;}else if(selected==2){settingsReturn=Mode::Pause;mode=Mode::Settings;selected=0;}else{writeSave();journeyActive=false;mode=Mode::Title;selected=1;}}return;
 case Mode::Settings:{
  if(in.escPressed||in.interactPressed){writeSettings();mode=settingsReturn;selected=mode==Mode::Title?3:2;return;}
  using Menu=SettingsMenu;
  if(in.upPressed)selected=(selected+Menu::Count-1)%Menu::Count;
  if(in.downPressed)selected=(selected+1)%Menu::Count;
  if(in.enterPressed||in.leftPressed||in.rightPressed){
   if(selected==Menu::LanguageChoice)language=language==Language::Chinese?Language::English:Language::Chinese;
   else if(selected==Menu::Audio)muted=!muted;
   else if(selected==Menu::Shake)screenShake=!screenShake;
   else if(selected==Menu::FullScreen){fullscreen=!fullscreen;toggleFullscreenRequested=true;}
   else if(selected==Menu::Motion)reducedMotion=!reducedMotion;
   else if(in.enterPressed){mode=settingsReturn;selected=mode==Mode::Title?3:2;}
   else return;
   sound(11,.45f);writeSettings();
  }return;
 }
 case Mode::Dead:if(in.enterPressed||in.interactPressed)respawn();return;
 case Mode::Map:{
  if(mapPortrait){veil::readPortrait(*this,in);return;}
  if(in.escPressed||in.mapPressed||in.interactPressed||in.rightMousePressed){mode=Mode::Playing;return;}
  if(in.shiftPressed||(in.mousePressed&&hit(395,49,137,23))){atlasSpirit=!atlasSpirit;sound(11,.4f);return;}
  if((roomId==west::room||tow::active(*this))&&zoom<0){
    if(in.codexPressed||(in.mousePressed&&hit(205,50,160,21)))zoom=tow::active(*this)?tow::place(tow::id(*this)).tx/80:2;
    return;
  }
  if(roomId==0&&loft::enabled(room())){
    if((in.upPressed&&!(showMeetings&&zoom>=0))||(in.mousePressed&&hit(535,49,36,23))){zoom=zoom==-2?-1:-2;showMeetings=false;sound(11,.37f);return;}
    if(zoom==-2){
        if(in.codexPressed||in.downPressed||(in.mousePressed&&hit(205,50,160,21)))zoom=-1;
        return;
    }
  }
  veil::readMap(*this,in);
  return;
 }
 case Mode::Quests:{
  if(in.escPressed||in.questPressed||in.interactPressed){mode=Mode::Playing;return;}
  const auto quests=questEntries(*this);const int count=int(quests.size());if(!count){mode=Mode::Playing;return;}
  selected=std::clamp(selected,0,count-1);if(in.upPressed)selected=(selected+count-1)%count;if(in.downPressed)selected=(selected+1)%count;
  if(in.leftPressed)selected=std::max(0,(selected/6-1)*6);
  if(in.rightPressed)selected=std::min(count-1,(selected/6+1)*6);
  if(in.enterPressed){const auto&q=quests[selected];if(q.state!=QuestState::Completed){destination={};save.trackedQuest=q.id;announceQuest("TRACKING: "+q.title);writeSave();}}
  return;
 }
 case Mode::Codex:turnJournal(*this,in);return;
 case Mode::Shop:market::input(*this,in);return;
 case Mode::Dialogue:
  if(in.escPressed||in.rightMousePressed||in.interactPressed){mode=Mode::Playing;return;}
  if(in.shiftPressed){if(veil::listenAcross(*this))dialogueAge=0;return;}
  navigate(int(dialogueView(*this).options.size()));if(in.enterPressed){chooseDialogue(*this,selected);dialogueAge=0;}return;
 case Mode::Forge:{
  if(in.escPressed||in.interactPressed){writeSave();mode=Mode::Playing;return;}if(in.leftPressed){forgeTab=(forgeTab+3)%4;selected=0;}if(in.rightPressed){forgeTab=(forgeTab+1)%4;selected=0;}int count=forgeTab==0?pack::bodyCount:forgeTab==2?std::max(1,int(save.traits.size())):forgeTab==1?pack::soulCount:pack::weaponCount;if(in.upPressed)selected=(selected+count-1)%count;if(in.downPressed)selected=(selected+1)%count;for(int i=0;i<4;i++)if(in.numberPressed[i]&&i<count)selected=i;
  if(in.healPressed){int cost=30+save.upgrades*20;if(save.upgrades>=5)notify("The vessel is fully tempered.");else if(save.shards>=cost){save.shards-=cost;save.upgrades++;applyTraits();player.hp=player.maxHp;sound(8);writeSave();notify("VESSEL TEMPERED - maximum vitality increased.");}else notify("Gather "+std::to_string(cost)+" shards to temper your vessel.");}
  if(in.enterPressed&&forgeTab!=2){
    auto tab=forgeTab==0?pack::Group::Flesh:forgeTab==1?pack::Group::Spirit:pack::Group::Arms;
    pack::selectEquipment(*this,tab,selected);
  }
  return;
 }
 case Mode::Choice:navigate(3);for(int i=0;i<3;i++)if(in.numberPressed[i])selected=i;if(in.enterPressed||in.numberPressed[0]||in.numberPressed[1]||in.numberPressed[2]){int t=choices[selected];if(save.traits.size()>=3)save.traits.erase(save.traits.begin());save.traits.push_back(t);save.pendingReward=false;applyTraits();player.hp=std::min(player.maxHp,player.hp+20);mode=Mode::Playing;notify("INHERITED: "+traitCatalog()[t].name,4);sound(8);writeSave();harbor::resume(*this);ferry::resume(*this);}return;
 case Mode::Ending:navigate(2);if(in.enterPressed||in.interactPressed){if(selected==0){mode=Mode::Playing;save.trackedQuest=0;writeSave();notify(city::tr(*this,"杏去东边了。向东穿过王冠，在黎明彼岸找下水坡。","Apricot has gone east. Find the slipway at Dawn, beyond the Crown."),6);}else{auto traits=save.traits;auto bodies=save.bodies;auto souls=save.souls;auto weapons=save.weapons;auto seen=save.endingsSeen;int cycle=save.cycle+1;newGame();save.traits=traits;save.bodies=bodies;save.souls=souls;save.weapons=weapons;save.endingsSeen=seen;save.cycle=cycle;applyTraits();player.hp=player.maxHp;enterRoom(0,128,448);writeSave();notify("A NEW CYCLE - inherited forms, arms and memories endure. Enemies grow stronger.",7);}}return;
 case Mode::Playing:break;
 }
 if(in.escPressed){mode=Mode::Pause;selected=0;return;}if(in.mapPressed){mode=Mode::Map;zoom=loft::airborne(*this)?-2:-1;showMeetings=mapPortrait=false;mapRow=0;atlasSpirit=spirit;return;}if(in.codexPressed){mode=Mode::Codex;loreIndex=false;endingSelection=0;return;}if(in.questPressed){mode=Mode::Quests;selected=0;const auto entries=questEntries(*this);for(int i=0;i<int(entries.size());i++)if(entries[i].id==save.trackedQuest)selected=i;return;}
 if(in.casePressed){bell::file(*this,city::isActive(*this)?2:0);return;}
 const bool cityMap=city::isActive(*this);
 const auto previousQuests=cityMap?std::vector<QuestView>{}:questEntries(*this);
 pack::tick(*this,in);
 city::advance(*this,in);
 auto finishProgress=[&](){if(regionId()!=lastRegion){lastRegion=regionId();save.visited[lastRegion]=true;roomBanner=3.0f;progressDirty=true;}if(!cityMap)updateQuestProgress(previousQuests);if(progressDirty)writeSave();};
 tram::tick(*this);wake::advance(*this,in);west::tick(*this);tow::advance(*this,in);
 fishRest=std::max(0.f,fishRest-dt);fishFlight=std::max(0.f,fishFlight-dt);
 updatePlayer(in);if(investigation.page!=bell::Page::None||mode!=Mode::Playing||vigil.page!=wake::Page::None||route.panel!=city::Panel::None||tramRide.page!=tram::Page::Closed){finishProgress();return;}
 duet::tick(*this);if(mode!=Mode::Playing||investigation.page!=bell::Page::None){finishProgress();return;}
 relay::advance(*this);pack::work(*this,in);pack::updateEffects(*this);city::follow(*this);
 for(auto& foe:enemies)if(foe.kind>=10&&!foe.dead&&(foe.kind!=west::guardian||west::alert(*this))&&(foe.kind<wake::firstBoss||wake::engaged(*this)))wild::ritual(*this,foe,in);
 if(mode!=Mode::Playing){finishProgress();return;}
 updateEnemies();if(mode!=Mode::Playing){finishProgress();return;}updateProjectiles();finishProgress();
 float tx=std::clamp(player.x-ScreenW*.46f+player.facing*25,0.f,std::max(0.f,float(room().w*Tile-ScreenW)));float ty=framing(*this,in.down);cameraX+=(tx-cameraX)*std::min(1.f,dt*5);cameraY+=(ty-cameraY)*std::min(1.f,dt*5);
}
}
