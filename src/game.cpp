#include "game.h"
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
std::filesystem::path savePath(){
 if(const char* p=std::getenv("SOULFORGE_SAVE_DIR"))return std::filesystem::path(p)/"soulforge.sav";
 if(const char* p=std::getenv("LOCALAPPDATA"))return std::filesystem::path(p)/"Soulforge"/"soulforge.sav";
 return "soulforge.sav";
}
uint32_t checksum(const std::string&s){uint32_t h=2166136261u;for(unsigned char c:s){h^=c;h*=16777619u;}return h;}
bool terrain(TileKind t,bool spirit,bool phasing=false){return t==TileKind::Stone||t==TileKind::Breakable||(t==TileKind::Material&&!spirit&&!phasing)||(t==TileKind::Spirit&&spirit);}
uint32_t elementColor(int e){return e==0?0xffb663:e==1?0x8fe5ed:e==2?0xb4c8ff:0xe69ec8;}
}

Game::Game(){rooms=makeWorld();loadSettings();load();rng=save.seed;selected=hasSave?1:0;}
void Game::loadSettings(){
 std::ifstream in(savePath().parent_path()/"settings.cfg");
 int version=0,lang=0,audio=0,motion=0,full=0;
 if(in>>version>>lang>>audio>>motion>>full&&version==1&&(lang==0||lang==1)){
  language=Language(lang);muted=audio!=0;reducedMotion=motion!=0;fullscreen=full!=0;toggleFullscreenRequested=fullscreen;
 }
}
void Game::writeSettings(){
 try{auto p=savePath().parent_path();if(!p.empty())std::filesystem::create_directories(p);std::ofstream out(p/"settings.cfg",std::ios::trunc);out<<1<<' '<<int(language)<<' '<<muted<<' '<<reducedMotion<<' '<<fullscreen<<'\n';if(!out){toast="SETTINGS COULD NOT BE SAVED";toastTime=3;}}catch(...){toast="SETTINGS COULD NOT BE SAVED";toastTime=3;}
}
float Game::random(){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;if(!rng)rng=87421;return (rng&0xffffff)/16777216.f;}
bool Game::hasTrait(int id)const{return std::find(save.traits.begin(),save.traits.end(),id)!=save.traits.end();}
int Game::bossCount()const{return int(save.bosses[0])+int(save.bosses[1])+int(save.bosses[2]);}
int Game::regionAt(float x)const{if(roomId==0)for(const auto&d:room().districts)if(x>=d.x&&x<d.x+d.width)return d.sourceRoom;return roomId;}
int Game::regionId()const{return regionAt(player.x);}
int Game::biome()const{if(roomId==0)for(const auto&d:room().districts)if(player.x>=d.x&&player.x<d.x+d.width)return d.biome;return room().biome;}
std::string Game::regionName()const{if(roomId==0)for(const auto&d:room().districts)if(player.x>=d.x&&player.x<d.x+d.width)return d.name;return room().name;}
std::string Game::regionSubtitle()const{if(roomId==0)for(const auto&d:room().districts)if(player.x>=d.x&&player.x<d.x+d.width)return d.subtitle;return room().subtitle;}
void Game::resolveLocation(int&id,float&x,float&)const{if(id!=0){int offset=mainOffset(id);if(offset>=0){x+=offset;id=0;}}}
bool Game::tileSolid(TileKind t,bool inSpirit,bool phasing)const{
 if(t==TileKind::WardenGate)return !save.bosses[0];
 if(t==TileKind::ChoirGate)return !save.bosses[1];
 if(t==TileKind::CrownGate)return !save.bosses[2];
 return terrain(t,inSpirit,phasing);
}
void Game::announceQuest(const std::string&text){questNotice=text;questNoticeTime=6;sound(7,.6f);}
bool Game::spawnDefeated(const Spawn&s)const{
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
void Game::applyTraits(){player.maxHp=100.f+save.upgrades*10+(hasTrait(1)?30:0);player.maxEnergy=100+(hasTrait(2)?30:0)+(save.storyFlags[17]?20:0);player.hp=std::min(player.hp,player.maxHp);player.energy=std::min(player.energy,player.maxEnergy);}
void Game::newGame(){
 save=Save{};save.seed=uint32_t(std::chrono::high_resolution_clock::now().time_since_epoch().count())|1u;rng=save.seed;rooms=makeWorld();player=Player{};spirit=false;applyTraits();enterRoom(0,128,448);mode=Mode::Playing;hasSave=true;questNotice.clear();questNoticeTime=0;writeSave();message.clear();messageTime=0;
}
void Game::continueGame(){load();if(!hasSave){newGame();return;}rng=save.seed;rooms=makeWorld();player=Player{};player.body=save.body;player.soul=save.soul;player.weapon=save.weapon;applyTraits();player.hp=player.maxHp;player.energy=player.maxEnergy;spirit=false;enterRoom(save.checkpointRoom,save.checkpointX,save.checkpointY);mode=Mode::Playing;if(save.pendingReward){choices=save.pendingChoices;selected=0;mode=Mode::Choice;}notify("Your memories endure. The forge remembers you.");}
void Game::enterRoom(int id,float x,float y){
 resolveLocation(id,x,y);
 if(id<0||id>=int(rooms.size()))return;
 roomId=id;save.room=id;save.visited[id]=true;player.x=x;player.y=y;player.vx=player.vy=0;player.dashTime=0;player.grounded=false;player.invuln=1;player.flight=0;enemies.clear();projectiles.clear();particles.clear();floatTexts.clear();nearObject=-1;
 // Old checkpoints may fall inside newly eroded terrain after a world upgrade.
 // A known, authored forge is a safe fallback; never spawn inside solid matter.
 if(blocked(player.rect())){const Object*nearest=nullptr;float distance=1e9f;for(const auto&o:room().objects)if(o.kind==ObjectKind::Forge&&std::abs(o.x-player.x)<distance){nearest=&o;distance=std::abs(o.x-player.x);}if(nearest){player.x=nearest->x;player.y=nearest->y;}}
 for(const auto&s:room().spawns){if(spawnDefeated(s))continue;Enemy e;e.x=s.x;e.y=s.y;e.kind=s.kind;e.id=s.id;e.hp=e.maxHp=(s.kind>=10?(s.kind==10?1100.f:s.kind==11?1600.f:2300.f):(s.kind==3?60.f:s.kind==2?24.f:34.f))*(1+.22f*save.cycle);e.attackCd=1+random();enemies.push_back(e);}
 lastRegion=regionId();save.visited[lastRegion]=true;
 cameraX=std::clamp(player.x-ScreenW*.42f,0.f,std::max(0.f,float(room().w*Tile-ScreenW)));cameraY=std::clamp(player.y-ScreenH*.65f,0.f,std::max(0.f,float(room().h*Tile-ScreenH+36)));roomBanner=3.5f;worldCooldown=.4f;shake=0;
}
void Game::writeSave(){
 save.body=player.body;save.soul=player.soul;save.weapon=player.weapon;std::ostringstream o;o<<save.room<<' '<<save.checkpointRoom<<' '<<save.checkpointX<<' '<<save.checkpointY<<' '<<save.shards<<' '<<save.deaths<<' '<<save.cycle<<' '<<save.upgrades<<' '<<save.seed<<' '<<int(save.body)<<' '<<int(save.soul)<<'\n';
 for(bool b:save.bodies)o<<b<<' ';
 for(bool b:save.souls)o<<b<<' ';
 for(bool b:save.bosses)o<<b<<' ';
 for(bool b:save.visited)o<<b<<' ';
 for(bool b:save.collected)o<<b<<' ';
 o<<'\n'<<save.traits.size()<<' ';for(int v:save.traits)o<<v<<' ';
 o<<'\n'<<int(save.weapon)<<' ';for(bool b:save.weapons)o<<b<<' ';for(bool b:save.storyFlags)o<<b<<' ';o<<save.pendingReward<<' ';for(int t:save.pendingChoices)o<<t<<' ';o<<save.endingOutcome<<' ';for(bool seen:save.endingsSeen)o<<seen<<' ';
 o<<'\n';for(bool dead:save.defeated)o<<dead<<' ';for(bool lit:save.checkpoints)o<<lit<<' ';o<<save.trackedQuest<<' ';std::string payload=o.str();
 try{auto p=savePath();if(!p.parent_path().empty())std::filesystem::create_directories(p.parent_path());auto temp=p;temp+=".tmp";{std::ofstream f(temp,std::ios::binary|std::ios::trunc);f<<"SOULFORGE 5 "<<checksum(payload)<<'\n'<<payload;f.flush();if(!f)throw std::runtime_error("save");}auto backup=p;backup+=".bak";std::error_code ec;if(std::filesystem::exists(p)){std::filesystem::copy_file(p,backup,std::filesystem::copy_options::overwrite_existing,ec);if(ec)throw std::runtime_error("backup");std::filesystem::remove(p);}std::filesystem::rename(temp,p);hasSave=true;progressDirty=false;toast="MEMORY INSCRIBED";toastTime=2;}catch(...){toast="SAVE FAILED - CHECK DISK ACCESS";toastTime=5;}
}
void Game::load(){
 hasSave=false;
 for(int attempt=0;attempt<2;attempt++){
  auto path=savePath();if(attempt)path+=".bak";
  std::ifstream file(path,std::ios::binary);
  std::string magic;int version=0;uint32_t hash=0;
  if(!(file>>magic>>version>>hash))continue;
  file.get();std::string payload((std::istreambuf_iterator<char>(file)),{});
  if(magic!="SOULFORGE"||version<2||version>5||checksum(payload)!=hash)continue;
  Save s;int body=0,soul=0;size_t count=0;std::istringstream in(payload);
  in>>s.room>>s.checkpointRoom>>s.checkpointX>>s.checkpointY>>s.shards>>s.deaths>>s.cycle>>s.upgrades>>s.seed>>body>>soul;
  for(auto&value:s.bodies)in>>value;
  for(auto&value:s.souls)in>>value;
  for(auto&value:s.bosses)in>>value;
  const size_t visitedCount=version>=4?s.visited.size():12;
  for(size_t i=0;i<visitedCount;i++)in>>s.visited[i];
  for(auto&value:s.collected)in>>value;
  in>>count;
  bool valid=count<=3&&body>=0&&body<4&&soul>=0&&soul<3&&s.checkpointRoom>=0&&s.checkpointRoom<int(rooms.size())&&s.room>=0&&s.room<int(rooms.size())&&std::isfinite(s.checkpointX)&&std::isfinite(s.checkpointY)&&s.shards>=0&&s.shards<=999999&&s.cycle>=0&&s.cycle<1000&&s.upgrades>=0&&s.upgrades<=5;
  if(!valid)continue;
  for(size_t i=0;i<count;i++){int trait=-1;in>>trait;if(trait<0||trait>=int(traitCatalog().size()))valid=false;s.traits.push_back(trait);}
  if(version>=3){
   int weapon=0;in>>weapon;
   for(auto&value:s.weapons)in>>value;
   const size_t flagCount=version>=4?s.storyFlags.size():16;
   for(size_t i=0;i<flagCount;i++)in>>s.storyFlags[i];
   in>>s.pendingReward;
   for(auto&choice:s.pendingChoices){in>>choice;if(choice<0||choice>=int(traitCatalog().size()))valid=false;}
   if(weapon<0||weapon>2)valid=false;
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
  if(version>=5){for(auto&dead:s.defeated)in>>dead;for(auto&lit:s.checkpoints)in>>lit;in>>s.trackedQuest;if(s.trackedQuest< -1||s.trackedQuest>8)valid=false;}
  else{
   // Earlier saves retained boss victories but had no individual enemy history.
   // Preserve cleared guardian districts rather than repopulating a won battle.
   for(int b=0;b<3;b++)if(s.bosses[b])for(const auto&spawn:rooms[b==0?1:b==1?3:5].spawns)if(spawn.id>=0&&spawn.id<256)s.defeated[spawn.id]=true;
   if(s.checkpointRoom>=0&&s.checkpointRoom<16)s.checkpoints[s.checkpointRoom]=true;
   resolveLocation(s.checkpointRoom,s.checkpointX,s.checkpointY);
   if(mainOffset(s.room)>=0)s.room=0;
  }
  const auto&checkpoint=rooms[s.checkpointRoom];
  valid=valid&&checkpoint.playable&&rooms[s.room].playable&&s.checkpointX>=16&&s.checkpointX<=checkpoint.w*Tile-16&&s.checkpointY>=0&&s.checkpointY<=checkpoint.h*Tile;
  if(in&&valid&&s.bodies[body]&&s.souls[soul]){s.body=Body(body);s.soul=Soul(soul);save=s;hasSave=true;return;}
 }
}
bool Game::solidAt(float x,float y,bool)const{return tileSolid(room().at(int(std::floor(x/Tile)),int(std::floor(y/Tile))),spirit,player.body==Body::Revenant&&player.dashTime>0);}
bool Game::blocked(Rect r)const{
 for(int y=int(std::floor(r.y/Tile));y<=int(std::floor((r.y+r.h-.1f)/Tile));y++)for(int x=int(std::floor(r.x/Tile));x<=int(std::floor((r.x+r.w-.1f)/Tile));x++)if(tileSolid(room().at(x,y),spirit))return true;
 return false;
}
bool Game::canShift()const{Rect r=player.rect();for(int y=int(std::floor(r.y/Tile));y<=int(std::floor((r.y+r.h-.1f)/Tile));y++)for(int x=int(std::floor(r.x/Tile));x<=int(std::floor((r.x+r.w-.1f)/Tile));x++)if(tileSolid(room().at(x,y),!spirit))return false;return true;}
void Game::movePlayer(float dx,float dy){
 int steps=std::max(1,int(std::ceil(std::max(std::abs(dx),std::abs(dy))/4)));float sx=dx/steps,sy=dy/steps;
 for(int i=0;i<steps;i++){
  player.x+=sx;Rect r=player.rect();for(int yy=int(std::floor(r.y/Tile));yy<=int(std::floor((r.y+r.h-.1f)/Tile));yy++)for(int xx=int(std::floor(r.x/Tile));xx<=int(std::floor((r.x+r.w-.1f)/Tile));xx++)if(solidAt(xx*Tile+1,yy*Tile+1)){if(sx>0)player.x=xx*Tile-6;else if(sx<0)player.x=(xx+1)*Tile+6;player.vx=0;}
  float prevY=player.y;player.y+=sy;r=player.rect();for(int yy=int(std::floor(r.y/Tile));yy<=int(std::floor((r.y+r.h-.01f)/Tile));yy++)for(int xx=int(std::floor(r.x/Tile));xx<=int(std::floor((r.x+r.w-.1f)/Tile));xx++){
   auto t=room().at(xx,yy);bool platform=t==TileKind::Platform&&sy>=0&&prevY<=yy*Tile+.5f;
   if(solidAt(xx*Tile+1,yy*Tile+1)||platform){if(sy>0){player.y=yy*Tile;player.grounded=true;player.jumps=0;player.flight=0;}else if(sy<0)player.y=(yy+1)*Tile+22;player.vy=0;}
  }
 }
 player.x=std::clamp(player.x,22.f,float(room().w*Tile-22));
}
void Game::moveEnemy(Enemy&e,float dx,float dy){
 Rect old=e.rect();e.x+=dx;Rect r=e.rect();bool collision=false;for(int yy=int(r.y/Tile);yy<=int((r.y+r.h-.1f)/Tile);yy++)for(int xx=int(r.x/Tile);xx<=int((r.x+r.w-.1f)/Tile);xx++)if(tileSolid(room().at(xx,yy),spirit))collision=true;if(collision){e.x-=dx;e.vx=0;}
 old=e.rect();e.y+=dy;r=e.rect();e.grounded=false;for(int yy=int(r.y/Tile);yy<=int((r.y+r.h-.01f)/Tile);yy++)for(int xx=int(r.x/Tile);xx<=int((r.x+r.w-.1f)/Tile);xx++)if(tileSolid(room().at(xx,yy),spirit)||(room().at(xx,yy)==TileKind::Platform&&dy>=0&&old.y+old.h<=yy*Tile+.5f)){if(dy>0){e.y=yy*Tile;e.grounded=true;}else if(dy<0)e.y=(yy+1)*Tile+r.h;e.vy=0;}
 e.x=std::clamp(e.x,28.f,float(room().w*Tile-28));if(e.y>room().h*Tile+50)e.dead=true;
}
void Game::damagePlayer(float dmg,float fromX){
 if(player.invuln>0||player.dashTime>0||mode!=Mode::Playing)return;
 player.hp-=dmg;player.invuln=.9f;player.vx=sign(player.x-fromX)*125;player.vy=-110;shake=4;flash=.15f;sound(5);burst(player.x,player.y-13,Red,14);floatTexts.push_back({player.x,player.y-30,1,"-"+std::to_string(int(dmg)),Red});
 if(hasTrait(10))for(auto&e:enemies)if(!e.dead&&std::abs(e.x-player.x)<55&&std::abs(e.y-player.y)<55)damageEnemy(e,10,1);
 if(player.hp<=0){player.hp=0;mode=Mode::Dead;selected=0;save.deaths++;save.shards=save.shards*4/5;writeSave();sound(10);}
}
void Game::damageEnemy(Enemy&e,float dmg,int element){
 if(e.dead)return;
 // Ritual armor opens while a guardian commits to an attack. Risk creates the
 // strongest counterattack window instead of making raw button speed decisive.
 if(e.kind>=10)dmg*=e.phase>0?1.25f:.72f;
 if(e.kind==11&&!spirit)dmg*=.7f;
 if(hasTrait(6)&&e.status==3)dmg*=1.4f;
 if(hasTrait(7)&&!player.grounded)dmg*=1.3f;
 bool wet=room().at(int(e.x/Tile),int((e.y-6)/Tile))==TileKind::Water;bool oil=room().at(int(e.x/Tile),int((e.y-3)/Tile))==TileKind::Oil||room().at(int(e.x/Tile),int((e.y+2)/Tile))==TileKind::Oil;
 if(element==1&&wet){dmg*=1.8f;floatTexts.push_back({e.x,e.y-42,1.2f,"CONDUCT",Teal});burst(e.x,e.y-12,Teal,15);}
 if(element==0&&(e.status==3||wet)){dmg*=1.4f;e.status=0;floatTexts.push_back({e.x,e.y-42,1,"STEAM",0xe1e8eb});}
 else if(element==0){e.status=1;e.statusTime=oil?5.f:3.f;if(oil){dmg*=1.6f;floatTexts.push_back({e.x,e.y-42,1,"IGNITE",Gold});}}
 else if(element==2){e.status=3;e.statusTime=wet?3.5f:2.f;}
 else if(element==1){e.status=2;e.statusTime=.6f;}
 e.hp-=dmg;e.hitFlash=.15f;if(e.kind<10)e.vx=sign(e.x-player.x)*100;shake=std::max(shake,e.kind>=10?1.8f:1.f);burst(e.x,e.y-12,elementColor(element),7);floatTexts.push_back({e.x,e.y-26,.8f,std::to_string(int(dmg)),element>=0?elementColor(element):0xffe5b2});
 if(hasTrait(4)&&element<0)player.hp=std::min(player.maxHp,player.hp+2);
 if(e.hp<=0){e.dead=true;if(e.id>=0&&e.id<int(save.defeated.size()))save.defeated[e.id]=true;progressDirty=true;sound(6);save.shards+=e.kind>=10?35:e.kind==3?8:4;player.energy=std::min(player.maxEnergy,player.energy+8);if(hasTrait(8))player.hp=std::min(player.maxHp,player.hp+8);burst(e.x,e.y-15,Gold,24);if(e.kind>=10)bossDefeated(e);
  if(roomId!=0&&cleared(roomId))announceQuest("AREA CLEARED - THE FORWARD SHORTCUT IS OPEN");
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
 sound(9);shake=7;flash=.4f;writeSave();if(id==2){mode=Mode::Ending;selected=0;notify("The crown is broken. Every stolen soul remembers its name.",8);}else offerTraits();
}
void Game::offerTraits(){
 std::vector<int> pool;for(int i=0;i<int(traitCatalog().size());i++)if(!hasTrait(i))pool.push_back(i);for(int i=0;i<3;i++){int n=int(random()*pool.size())%int(pool.size());choices[i]=pool[n];pool.erase(pool.begin()+n);}selected=0;mode=Mode::Choice;save.pendingReward=true;save.pendingChoices=choices;writeSave();
}
void Game::respawn(){player=Player{};player.body=save.body;player.soul=save.soul;player.weapon=save.weapon;applyTraits();player.hp=player.maxHp;player.energy=player.maxEnergy;spirit=false;enterRoom(save.checkpointRoom,save.checkpointX,save.checkpointY);mode=Mode::Playing;notify("Rekindled. Your inherited memories survive death.",4);}

void Game::interact(){
 if(nearObject<0||nearObject>=int(room().objects.size()))return;
 Object o=room().objects[nearObject];
 auto requirement=[&](){switch(o.requirement){case 1:return save.bodies[1];case 2:return save.bodies[3];case 3:return player.body==Body::Revenant;case 4:return bossCount()>=2;case 5:return spirit;case 6:return spirit&&player.body==Body::Revenant;case 7:return save.storyFlags[13]&&save.storyFlags[14];case 8:return !spirit;case 9:return spirit&&player.body==Body::Eel;case 10:return spirit&&memoryCount(save)>=8;case 11:return bossCount()>=3;case 12:return cleared(roomId==0?o.targetRoom:roomId);default:return true;}};
 if(!requirement()){notify(o.requirement==1?"The passage remembers wings. Defeat the Cinder Warden.":o.requirement==2?"A drowned memory bars the way. Seek the Eel shrine.":o.requirement==3?"Equip a Revenant body at the forge to cross this seal.":o.requirement==4?"Two wardens bind the crown. Unbind their souls first.":o.requirement==6?"Only a Revenant in the spirit realm can hear the First Kiln.":o.requirement==7?"The inheritance is sealed. Align Dawn in matter and Dusk in spirit.":o.requirement==8?"This mechanism remembers sunlight. Return to the material realm with Q.":o.requirement==9?"Only an Abyssal body in the spirit realm can follow this drowned current.":o.requirement==10?"Eight recovered memories can name this doorway. Return with them in the spirit realm.":o.requirement==11?"The horizon will not open while the Hollow Sovereign still holds the Crown.":o.requirement==12?"Clear the remaining enemies in this refuge to open its forward shortcut.":"An echo without a body. Press Q to enter the Veil.",5);sound(11,.4f);return;}
 switch(o.kind){
 case ObjectKind::Door:enterRoom(o.targetRoom,o.targetX,o.targetY);writeSave();sound(4);break;
 case ObjectKind::Forge:player.hp=player.maxHp;player.energy=player.maxEnergy;player.flasks=3;save.checkpointRoom=roomId;save.checkpointX=o.x;save.checkpointY=o.y;if(o.id>=0&&o.id<16)save.checkpoints[o.id]=true;mode=Mode::Forge;forgeTab=0;selected=int(player.body);sound(8);writeSave();announceQuest("RESPAWN POINT SET - CLEARED ENEMIES STAY CLEARED");break;
 case ObjectKind::Memory:if(o.id>=0&&o.id<64&&!save.collected[o.id]){save.collected[o.id]=true;save.shards+=12;notify(o.text,7);burst(o.x,o.y-16,Teal,24);sound(7);writeSave();}else notify(o.text,6);break;
 case ObjectKind::Reliquary:if(o.id>=0&&o.id<64&&!save.collected[o.id]){save.collected[o.id]=true;offerTraits();sound(7);}else notify("The reliquary is quiet. Its memory lives in you.");break;
 case ObjectKind::BodyShrine:if(o.id>=0&&o.id<4){save.bodies[o.id]=true;player.body=Body(o.id);save.body=player.body;player.energy=player.maxEnergy;burst(o.x,o.y-15,Teal,30);notify(o.text,7);sound(8);writeSave();}break;
 case ObjectKind::SoulShrine:if(o.id>=0&&o.id<3){save.souls[o.id]=true;player.soul=Soul(o.id);save.soul=player.soul;burst(o.x,o.y-15,Violet,30);notify(o.text,7);sound(8);writeSave();}break;
 case ObjectKind::Seal:if(bossCount()>=2)notify("The seals are broken. The Crown of Silence awaits.");else notify(o.text,5);break;
 case ObjectKind::Sign:notify(o.text,7);break;
 case ObjectKind::Npc:npcId=o.id;dialogueNode=0;selected=0;mode=Mode::Dialogue;sound(11);break;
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

void Game::updatePlayer(const Input&in){
 player.invuln=std::max(0.f,player.invuln-dt);player.attackCd=std::max(0.f,player.attackCd-dt);player.castCd=std::max(0.f,player.castCd-dt);player.attackAnim=std::max(0.f,player.attackAnim-dt);player.dashCd=std::max(0.f,player.dashCd-dt);worldCooldown=std::max(0.f,worldCooldown-dt);
 player.inWater=room().at(int(player.x/Tile),int((player.y-8)/Tile))==TileKind::Water;player.energy=std::min(player.maxEnergy,player.energy+dt*(hasTrait(9)?15.4f:11.f));
 coyote=player.grounded?.11f:std::max(0.f,coyote-dt);jumpBuffer=in.jumpPressed?.13f:std::max(0.f,jumpBuffer-dt);attackBuffer=in.attackPressed?.18f:std::max(0.f,attackBuffer-dt);
 if(in.shiftPressed&&worldCooldown<=0){if(canShift()){spirit=!spirit;worldCooldown=.55f;burst(player.x,player.y-12,spirit?Violet:Teal,30);flash=.15f;sound(4);}else notify("Solid matter occupies your echo. Step clear, then shift.",2);}
 if(in.healPressed&&player.flasks>0&&player.hp<player.maxHp){player.flasks--;player.hp=std::min(player.maxHp,player.hp+45);burst(player.x,player.y-15,Teal,22);sound(12);}
 float direction=float(in.right)-float(in.left);if(direction)player.facing=direction>0?1:-1;float speed=hasTrait(11)?138.f:120.f;if(player.inWater)speed*=player.body==Body::Eel?1.35f:.58f;
 if(in.dashPressed&&player.dashCd<=0&&player.energy>=12){player.dashTime=.18f;player.dashCd=.68f;player.energy-=12;player.vy=0;sound(3);if(hasTrait(5))for(auto&e:enemies)if(!e.dead&&std::abs(e.x-player.x)<90&&std::abs(e.y-player.y)<45)damageEnemy(e,12,1);}
 if(player.dashTime>0){player.dashTime=std::max(0.f,player.dashTime-dt);player.vx=player.facing*370;player.vy=0;if(frameCount%2==0)burst(player.x,player.y-12,spirit?Violet:Teal,1);}
 else{
  float target=direction*speed;float accel=player.grounded?1100.f:730.f;player.vx+=std::clamp(target-player.vx,-accel*dt,accel*dt);float gravity=player.inWater?260.f:720.f;
  if(jumpBuffer>0&&(coyote>0||(player.body==Body::Moth&&player.jumps<2)||(player.inWater&&player.body==Body::Eel))){player.vy=player.inWater&&player.body==Body::Eel?-180.f:-315.f;player.jumps++;player.grounded=false;coyote=0;jumpBuffer=0;sound(0,.65f);burst(player.x,player.y,Teal,6);}
  if(player.body==Body::Moth&&in.jump&&player.vy>20){gravity=50.f;player.vy=std::min(player.vy,55.f);}
  if(player.body==Body::Eel&&player.inWater){if(in.up||in.jump)player.vy-=600*dt;if(in.down)player.vy+=500*dt;player.vy*=std::pow(.2f,dt);gravity=70;}
  if(!in.jump&&player.vy<-145&&player.body!=Body::Eel)player.vy+=500*dt;
  player.vy=std::min(player.vy+gravity*dt,player.inWater?120.f:420.f);
 }
 player.grounded=false;movePlayer(player.vx*dt,player.vy*dt);
 // Ending a phase dash inside a veil wall resolves to nearby free space.
 if(player.dashTime<=0&&blocked(player.rect())){float orig=player.x;bool found=false;for(int i=1;i<=64;i++){for(int d:{-player.facing,player.facing}){player.x=orig+d*i;if(!blocked(player.rect())){found=true;break;}}if(found)break;}if(!found)player.x=orig;}
 if(attackBuffer>0&&player.attackCd<=0){attackBuffer=0;int weapon=int(player.weapon);float reach=weapon==1?68.f:44.f;player.attackCd=weapon==1?.48f:weapon==2?.23f:.31f;player.attackAnim=weapon==1?.25f:.18f;sound(1,.8f);Rect hit={player.x+(player.facing>0?2.f:-(reach+2)),player.y-30,reach,35};if(weapon==2)hit={player.x-29,player.y-30,58,35};float damage=(weapon==1?27.f:weapon==2?13.f:18.f)*(hasTrait(0)?1.2f:1.f);for(auto&e:enemies)if(!e.dead&&overlaps(hit,e.rect())){damageEnemy(e,damage);if(weapon==2)player.energy=std::min(player.maxEnergy,player.energy+2);}
  auto&rm=rooms[roomId];for(int y=int(hit.y/Tile);y<=int((hit.y+hit.h)/Tile);y++)for(int x=int(hit.x/Tile);x<=int((hit.x+hit.w)/Tile);x++)if(x>=0&&y>=0&&x<rm.w&&y<rm.h&&rm.at(x,y)==TileKind::Breakable){rm.tiles[y*rm.w+x]=TileKind::Air;burst(x*Tile+8,y*Tile+8,Gold,12);save.shards++;sound(7,.35f);}
 }
 float cost=hasTrait(3)?15.75f:21.f;
 if(in.castPressed&&player.castCd<=0){if(player.energy>=cost){player.energy-=cost;player.castCd=.43f;int element=int(player.soul);float vy=in.up?-240.f:in.down?180.f:0.f;float vx=in.up?player.facing*90.f:player.facing*270.f;projectiles.push_back({player.x+player.facing*13,player.y-13,vx,vy,2.3f,element,28.f,false,element==1?3.f:5.f});sound(2,.7f);}else{toast="SOUL ENERGY REKINDLING";toastTime=1.2f;}}
 auto under=room().at(int(player.x/Tile),int((player.y-1)/Tile));if(under==TileKind::Thorns)damagePlayer(12,player.x-player.facing);if(player.y>room().h*Tile+32){damagePlayer(25,player.x);if(mode==Mode::Playing){player.x=save.checkpointRoom==roomId?save.checkpointX:80;player.y=save.checkpointRoom==roomId?save.checkpointY:320;player.vy=0;}}
 nearObject=-1;float nearest=52;for(int i=0;i<int(room().objects.size());i++){const auto&o=room().objects[i];float d=std::hypot(player.x-o.x,player.y-o.y);if(d<nearest){nearObject=i;nearest=d;}}if(in.interactPressed&&mode==Mode::Playing)interact();
}

void Game::updateEnemies(){
 // Deferred additions keep references stable while bosses summon echoes.
 std::vector<Enemy> additions;
 for(auto&e:enemies){
  if(e.dead)continue;
  if(std::abs(e.x-player.x)>ScreenW+240||std::abs(e.y-player.y)>ScreenH+160)continue;
  e.hitFlash=std::max(0.f,e.hitFlash-dt);e.attackCd-=dt*(e.status==3?.65f:1.f);e.statusTime-=dt;if(e.statusTime<=0)e.status=0;
  if(e.status==1){e.hp-=4*dt;if(frameCount%10==0)burst(e.x,e.y-13,Gold,1);if(e.hp<=0){damageEnemy(e,.1f);continue;}}
  float dx=player.x-e.x,dy=player.y-e.y;float dist=std::abs(dx);e.facing=dx<0?-1:1;
  if(e.kind==2){if(dist<330){float speed=e.status==3?22.f:54.f;e.vx=sign(dx)*speed;e.vy=std::clamp(dy-22.f,-60.f,60.f)+std::sin(time*3+e.id)*12;}else{e.vx=0;e.vy=std::sin(time*2+e.id)*15;}e.x+=e.vx*dt;e.y+=e.vy*dt;if(overlaps(player.rect(),e.rect()))damagePlayer(9,e.x);continue;}
  if(e.kind>=10){
   if(!e.enraged&&e.hp<e.maxHp*.5f){e.enraged=true;burst(e.x,e.y-26,Red,26);floatTexts.push_back({e.x,e.y-55,2,"UNBOUND",Gold});sound(9,.35f);shake=3;}
   if(dist<430&&std::abs(dy)<180){
    if(e.phase==0&&e.attackCd<=0){e.phase=1+int(random()*3);e.timer=e.kind==12?.85f:.7f;e.vx=0;}
    if(e.phase){e.timer-=dt*(e.status==3?.8f:1.f);e.vx*=.85f;if(frameCount%8==0)burst(e.x,e.y-30,Red,1);if(e.timer<=0){
     int phase=e.phase;e.phase=0;e.attackCd=(e.kind==12?1.25f:1.65f)*(e.enraged?.78f:1.f);float angle=std::atan2(dy-10,dx);
     if(phase==1){int count=e.kind==12?5:3;for(int i=0;i<count;i++){float a=angle+(i-(count-1)*.5f)*.23f;projectiles.push_back({e.x,e.y-26,std::cos(a)*135,std::sin(a)*135,3.8f,e.kind==10?0:e.kind==11?2:1,11,true,4});}}
     else if(phase==2){e.vx=e.facing*(e.kind==10?225.f:180.f);e.vy=-245;sound(3,.6f);for(int d:{-1,1})projectiles.push_back({e.x,e.y-10,float(d)*125,0,3,0,12,true,6});}
     else{for(int i=0;i<7;i++){float a=3.5f+i*.42f;projectiles.push_back({e.x,e.y-26,std::cos(a)*110,std::sin(a)*110,3.5f,e.kind==11?2:1,10,true,4});}if(e.kind==12&&e.hp<e.maxHp*.55f){int live=0;for(auto&x:enemies)if(!x.dead&&x.kind<10)live++;if(live<3){Enemy a;a.x=e.x+e.facing*50;a.y=e.y-65;a.kind=2;a.hp=a.maxHp=18;a.id=90+live;additions.push_back(a);}}}
     sound(2,.5f);shake=2;
    }}else if(std::abs(e.vx)<120)e.vx=dist>70?e.facing*25.f:0;
   }else e.vx*=.9f;
   if(e.grounded)e.vx*=.92f;
   e.vy=std::min(e.vy+700*dt,360.f);moveEnemy(e,e.vx*dt,e.vy*dt);if(overlaps(player.rect(),e.rect()))damagePlayer(e.phase?8.f:14.f,e.x);continue;
  }
  float slow=e.status==3?.35f:e.status==2?.2f:1.f;
  if(dist<300&&std::abs(dy)<130){
   if(e.kind==1){e.vx=dist<110?-e.facing*25.f:dist>200?e.facing*25.f:0;if(e.attackCd<=0&&e.phase==0){e.phase=1;e.timer=.6f;}if(e.phase){e.timer-=dt;if(e.timer<=0){float a=std::atan2(dy-10,dx);projectiles.push_back({e.x,e.y-18,std::cos(a)*120,std::sin(a)*120,3,1,8,true,3});e.phase=0;e.attackCd=2.3f;}}}
   else {if(e.hitFlash<=0)e.vx=e.facing*(e.kind==3?30.f:45.f)*slow;if(dist<38&&std::abs(dy)<35&&e.attackCd<=0&&e.phase==0){e.phase=1;e.timer=e.kind==3?.65f:.42f;}if(e.phase){e.vx=0;e.timer-=dt;if(e.timer<=0){if(dist<48&&std::abs(dy)<35)damagePlayer(e.kind==3?16.f:9.f,e.x);e.phase=0;e.attackCd=1.25f;}}}
  }else{e.vx=std::sin(time*.7f+e.id)*12;e.phase=0;}
  // Ground enemies turn away from ledges instead of walking off platforms.
  if(e.grounded&&!tileSolid(room().at(int((e.x+sign(e.vx)*16)/Tile),int((e.y+5)/Tile)),spirit)&&room().at(int((e.x+sign(e.vx)*16)/Tile),int((e.y+5)/Tile))!=TileKind::Platform)e.vx=0;
  e.vy=std::min(e.vy+700*dt,350.f);moveEnemy(e,e.vx*dt,e.vy*dt);
 }
 for(auto&e:additions)enemies.push_back(e);
}
void Game::updateProjectiles(){
 for(auto&p:projectiles){if(p.life<=0)continue;p.life-=dt;int steps=std::max(1,int(std::ceil(std::max(std::abs(p.vx),std::abs(p.vy))*dt/5)));
  for(int i=0;i<steps&&p.life>0;i++){p.x+=p.vx*dt/steps;p.y+=p.vy*dt/steps;if(tileSolid(room().at(int(p.x/Tile),int(p.y/Tile)),spirit)){
   if(!p.hostile&&room().at(int(p.x/Tile),int(p.y/Tile))==TileKind::Breakable){rooms[roomId].tiles[int(p.y/Tile)*room().w+int(p.x/Tile)]=TileKind::Air;save.shards++;}burst(p.x,p.y,elementColor(p.element),5);p.life=0;break;
  }
  Rect hit={p.x-p.radius,p.y-p.radius,p.radius*2,p.radius*2};if(p.hostile){if(overlaps(hit,player.rect())){damagePlayer(p.damage,p.x);p.life=0;}}
  else for(auto&e:enemies)if(!e.dead&&overlaps(hit,e.rect())){damageEnemy(e,p.damage,p.element);p.life=0;if(p.element==1){Enemy* next=nullptr;float closest=105;for(auto&other:enemies)if(&other!=&e&&!other.dead){float d=std::hypot(other.x-e.x,other.y-e.y);if(d<closest){next=&other;closest=d;}}if(next){float x0=e.x,y0=e.y-13;damageEnemy(*next,p.damage*.55f,1);for(int k=0;k<12;k++)particles.push_back({x0+(next->x-x0)*k/12,(y0+(next->y-13-y0)*k/12),0,0,.2f,.2f,Teal,2});}}break;}
  }
  if(frameCount%3==0&&p.life>0&&particles.size()<400)particles.push_back({p.x,p.y,-p.vx*.08f,-p.vy*.08f,.25f,.25f,elementColor(p.element),2});
 }
 projectiles.erase(std::remove_if(projectiles.begin(),projectiles.end(),[](const Projectile&p){return p.life<=0;}),projectiles.end());
}

void Game::update(float delta,const Input&input){
 Input in=input;
 // Pointer actions share the exact rectangles drawn by the pixel UI. A stationary
 // cursor never overrides keyboard navigation.
 auto hit=[&](int x,int y,int w,int h){return in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;};
 auto button=[&](int index,int x,int y,int w,int h){if((in.mouseMoved||in.mousePressed)&&hit(x,y,w,h)){selected=index;if(in.mousePressed)in.enterPressed=true;}};
 switch(mode){
 case Mode::Title:for(int i=0;i<5;i++)button(i,196,173+i*23,248,21);break;
 case Mode::Pause:for(int i=0;i<4;i++)button(i,193,140+i*31,254,23);if(in.mousePressed&&hit(436,96,18,18))in.escPressed=true;break;
 case Mode::Settings:for(int i=0;i<5;i++)button(i,112,108+i*32,416,26);if(in.mousePressed&&hit(524,68,18,18))in.escPressed=true;break;
 case Mode::Ending:for(int i=0;i<2;i++)button(i,135,220+i*30,370,22);break;
 case Mode::Choice:for(int i=0;i<3;i++)button(i,27+i*198,105,190,174);break;
 case Mode::Forge:{
  if(in.mousePressed){for(int i=0;i<4;i++)if(hit(70+i*126,84,118,21)){forgeTab=i;selected=0;}if(hit(560,56,18,18))in.escPressed=true;if(hit(70,316,490,16))in.healPressed=true;}
  int count=forgeTab==0?4:forgeTab==2?int(save.traits.size()):3;
  for(int i=0;i<count;i++)button(i,70,(forgeTab==0?119+i*32:forgeTab==2?140+i*37:123+i*39),173,forgeTab==0?27:30);
  break;
 }
 case Mode::Dialogue:{int count=int(dialogueView(*this).options.size());for(int i=0;i<count;i++)button(i,166,216+i*22,425,19);if(in.mousePressed&&hit(589,78,18,18))in.escPressed=true;break;}
 case Mode::Codex:if(in.mousePressed){if(hit(50,308,90,18))in.leftPressed=true;if(hit(494,308,90,18))in.rightPressed=true;if(hit(580,35,18,18))in.escPressed=true;}break;
 case Mode::Quests:{
  const int count=int(questEntries(*this).size()),base=(selected/6)*6;
  for(int row=0;row<6&&base+row<count;row++)if((in.mouseMoved||in.mousePressed)&&hit(48,82+row*34,194,30))selected=base+row;
  if(in.mousePressed){if(hit(48,294,90,22))in.leftPressed=true;if(hit(152,294,90,22))in.rightPressed=true;if(hit(271,282,304,28))in.enterPressed=true;if(hit(580,35,18,18))in.escPressed=true;}
  break;
 }
 case Mode::Map:if(in.mousePressed&&hit(574,51,18,18))in.escPressed=true;break;
 case Mode::Dead:if(in.mousePressed)in.enterPressed=true;break;
 case Mode::Playing:if(in.mousePressed)in.attackPressed=true;if(in.rightMousePressed)in.castPressed=true;break;
 }
 dt=std::clamp(delta,0.f,.05f);time+=dt;frameCount++;sounds.clear();shake=std::max(0.f,shake-dt*13);flash=std::max(0.f,flash-dt);roomBanner=std::max(0.f,roomBanner-dt);messageTime=std::max(0.f,messageTime-dt);toastTime=std::max(0.f,toastTime-dt);questNoticeTime=std::max(0.f,questNoticeTime-dt);if(in.mutePressed){muted=!muted;writeSettings();}
 for(auto&p:particles){p.life-=dt;p.x+=p.vx*dt;p.y+=p.vy*dt;p.vy+=40*dt;}particles.erase(std::remove_if(particles.begin(),particles.end(),[](const Particle&p){return p.life<=0;}),particles.end());for(auto&t:floatTexts){t.life-=dt;t.y-=22*dt;}floatTexts.erase(std::remove_if(floatTexts.begin(),floatTexts.end(),[](const FloatText&t){return t.life<=0;}),floatTexts.end());
 auto navigate=[&](int count){int old=selected;if(in.upPressed||in.leftPressed)selected=(selected+count-1)%count;if(in.downPressed||in.rightPressed)selected=(selected+1)%count;if(old!=selected)sound(11,.35f);};
 switch(mode){
 case Mode::Title:navigate(5);if(in.enterPressed||in.interactPressed){sound(11);if(selected==0)newGame();else if(selected==1)continueGame();else if(selected==2){mode=Mode::Codex;lorePage=0;endingSelection=1;}else if(selected==3){settingsReturn=Mode::Title;mode=Mode::Settings;selected=0;}else quit=true;}return;
 case Mode::Pause:navigate(4);if(in.escPressed){mode=Mode::Playing;return;}if(in.enterPressed){if(selected==0)mode=Mode::Playing;else if(selected==1){mode=Mode::Codex;endingSelection=0;}else if(selected==2){settingsReturn=Mode::Pause;mode=Mode::Settings;selected=0;}else{writeSave();mode=Mode::Title;selected=1;}}return;
 case Mode::Settings:{
  if(in.escPressed||in.interactPressed){writeSettings();mode=settingsReturn;selected=mode==Mode::Title?3:2;return;}
  if(in.upPressed)selected=(selected+4)%5;
  if(in.downPressed)selected=(selected+1)%5;
  if(in.enterPressed||in.leftPressed||in.rightPressed){
   if(selected==0)language=language==Language::Chinese?Language::English:Language::Chinese;
   else if(selected==1)muted=!muted;
   else if(selected==2)reducedMotion=!reducedMotion;
   else if(selected==3){fullscreen=!fullscreen;toggleFullscreenRequested=true;}
   else{mode=settingsReturn;selected=mode==Mode::Title?3:2;}
   sound(11,.45f);writeSettings();
  }return;
 }
 case Mode::Dead:if(in.enterPressed||in.interactPressed)respawn();return;
 case Mode::Map:if(in.escPressed||in.mapPressed||in.interactPressed)mode=Mode::Playing;return;
 case Mode::Quests:{
  if(in.escPressed||in.questPressed||in.interactPressed){mode=Mode::Playing;return;}
  const auto quests=questEntries(*this);const int count=int(quests.size());if(!count){mode=Mode::Playing;return;}
  selected=std::clamp(selected,0,count-1);if(in.upPressed)selected=(selected+count-1)%count;if(in.downPressed)selected=(selected+1)%count;
  if(in.leftPressed)selected=std::max(0,(selected/6-1)*6);
  if(in.rightPressed)selected=std::min(count-1,(selected/6+1)*6);
  if(in.enterPressed){const auto&q=quests[selected];if(q.state!=QuestState::Completed){save.trackedQuest=q.id;announceQuest("TRACKING: "+q.title);writeSave();}}
  return;
 }
 case Mode::Codex:{int count=int(journalEntries(*this).size())+1;if(in.leftPressed)lorePage=(lorePage+count-1)%count;if(in.rightPressed)lorePage=(lorePage+1)%count;if(in.escPressed||in.codexPressed||in.interactPressed||in.enterPressed)mode=endingSelection?Mode::Title:Mode::Playing;return;}
 case Mode::Dialogue:if(in.escPressed||in.interactPressed){mode=Mode::Playing;return;}navigate(int(dialogueView(*this).options.size()));if(in.enterPressed)chooseDialogue(*this,selected);return;
 case Mode::Forge:{
  if(in.escPressed||in.interactPressed){writeSave();mode=Mode::Playing;return;}if(in.leftPressed){forgeTab=(forgeTab+3)%4;selected=0;}if(in.rightPressed){forgeTab=(forgeTab+1)%4;selected=0;}int count=forgeTab==0?4:forgeTab==2?std::max(1,int(save.traits.size())):3;if(in.upPressed)selected=(selected+count-1)%count;if(in.downPressed)selected=(selected+1)%count;for(int i=0;i<4;i++)if(in.numberPressed[i]&&i<count)selected=i;
  if(in.healPressed){int cost=30+save.upgrades*20;if(save.upgrades>=5)notify("The vessel is fully tempered.");else if(save.shards>=cost){save.shards-=cost;save.upgrades++;applyTraits();player.hp=player.maxHp;sound(8);writeSave();notify("VESSEL TEMPERED - maximum vitality increased.");}else notify("Gather "+std::to_string(cost)+" shards to temper your vessel.");}
  if(in.enterPressed){if(forgeTab==0){if(save.bodies[selected]){player.body=Body(selected);sound(8);burst(player.x,player.y-15,Teal,25);writeSave();}else notify(selected==1?"Defeat the Cinder Warden to inherit wings.":selected==2?"Defeat the Veiled Choir to inherit a Revenant.":"Seek the drowned body shrine in the Archive.");}else if(forgeTab==1){if(save.souls[selected]){player.soul=Soul(selected);sound(8);writeSave();}else notify(selected==1?"Seek the Storm shrine in the Drowned Archive.":"Defeat the Veiled Choir to inherit Frost.");}else if(forgeTab==3){if(save.weapons[selected]){player.weapon=Weapon(selected);sound(8);writeSave();}else notify(selected==1?"Recover four memories and return to Lys for the Bellglaive.":"Return the two forbidden Archive pages to Neris for the Threadsickle.",5);}}return;
 }
 case Mode::Choice:navigate(3);for(int i=0;i<3;i++)if(in.numberPressed[i])selected=i;if(in.enterPressed||in.numberPressed[0]||in.numberPressed[1]||in.numberPressed[2]){int t=choices[selected];if(save.traits.size()>=3)save.traits.erase(save.traits.begin());save.traits.push_back(t);save.pendingReward=false;applyTraits();player.hp=std::min(player.maxHp,player.hp+20);mode=Mode::Playing;notify("INHERITED: "+traitCatalog()[t].name,4);sound(8);writeSave();}return;
 case Mode::Ending:navigate(2);if(in.enterPressed){if(selected==0){mode=Mode::Playing;notify("The forge is yours. Uncover the memories still hidden below.",5);}else{auto traits=save.traits;auto bodies=save.bodies;auto souls=save.souls;auto weapons=save.weapons;auto seen=save.endingsSeen;int cycle=save.cycle+1;newGame();save.traits=traits;save.bodies=bodies;save.souls=souls;save.weapons=weapons;save.endingsSeen=seen;save.cycle=cycle;applyTraits();player.hp=player.maxHp;enterRoom(0,128,448);writeSave();notify("A NEW CYCLE - inherited forms, arms and memories endure. Enemies grow stronger.",7);}}return;
 case Mode::Playing:break;
 }
 if(in.escPressed){mode=Mode::Pause;selected=0;return;}if(in.mapPressed){mode=Mode::Map;return;}if(in.codexPressed){mode=Mode::Codex;endingSelection=0;return;}if(in.questPressed){mode=Mode::Quests;selected=0;const auto entries=questEntries(*this);for(int i=0;i<int(entries.size());i++)if(entries[i].id==save.trackedQuest)selected=i;return;}
 const auto previousQuests=questEntries(*this);
 auto finishProgress=[&](){if(regionId()!=lastRegion){lastRegion=regionId();save.visited[lastRegion]=true;roomBanner=3.0f;progressDirty=true;}updateQuestProgress(previousQuests);if(progressDirty)writeSave();};
 updatePlayer(in);if(mode!=Mode::Playing){finishProgress();return;}updateEnemies();if(mode!=Mode::Playing){finishProgress();return;}updateProjectiles();finishProgress();
 float tx=std::clamp(player.x-ScreenW*.46f+player.facing*25,0.f,std::max(0.f,float(room().w*Tile-ScreenW)));float ty=std::clamp(player.y-ScreenH*.66f,0.f,std::max(0.f,float(room().h*Tile-ScreenH+36)));cameraX+=(tx-cameraX)*std::min(1.f,dt*5);cameraY+=(ty-cameraY)*std::min(1.f,dt*5);
}
}
