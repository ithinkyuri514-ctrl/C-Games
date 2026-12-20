#pragma once
#include "backpack.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <vector>
#include "i18n.h"
#include "chronicle.h"
#include "wild.h"
#include "tide.h"
#include "fathoms.h"
#include "tram.h"
#include "wake.h"
#include "bell.h"
#include "duet.h"
#include "rooftops.h"
#include "arcades.h"
#include "relay.h"
#include "cage.h"
#include "west.h"

namespace sf {
constexpr int ScreenW=960, ScreenH=540, UiW=640, UiH=360, Tile=16;
struct Vec { float x=0,y=0; };
struct Rect { float x=0,y=0,w=0,h=0; };
inline bool overlaps(Rect a,Rect b){return a.x<b.x+b.w&&a.x+a.w>b.x&&a.y<b.y+b.h&&a.y+a.h>b.y;}
enum class Body { Vessel, Moth, Revenant, Eel, Lynx, Basalt, Rowan, Drake };
enum class Soul { Ember, Storm, Frost, Venom, Grave, Void, Radiance, Briar, Comet, Echo };
enum class Weapon { Shardblade, Bellglaive, ThreadSickle, AshHammer, GraveBow, ChainWhip, Talons, Sunwheel, Scattergun, Lance, BellShield, StormRod, Censer, Harpoon };
struct SettingsMenu {
    enum Row {LanguageChoice,Audio,Shake,FullScreen,Motion,Back,Count};
    static constexpr int left=112,width=416,height=26;
    static constexpr int y(int row) {return 108+32*row;}
};
enum class Mode { Title, Playing, Forge, Map, Codex, Pause, Choice, Ending, Dead, Dialogue, Settings, Quests, Shop };
enum class TileKind : uint8_t { Air, Stone, Platform, Material, Spirit, Water, Thorns, Oil, Breakable, WardenGate, ChoirGate, CrownGate };
enum class ObjectKind { Door, Forge, Memory, Reliquary, BodyShrine, Seal, Sign, SoulShrine, Npc, Resonator, Merchant, OldMarket, CityDoor, Waterwheel, Waystone, CaseTask, CaseVault, CaseExit, Witness, Trace, Neighbours, BellShell, TideReader, Upwelling, Tram, Vigil, Instrument, Sluice, Marshal, Relay, Receiver, Slipway, Towpath, WindPost, Bedside, Ferry };
struct Input {
 bool linePressed=false,casePressed=false,skillPressed=false,memorialPressed=false;
 bool fieldPressed=false,inventoryPressed=false,harvest=false,harvestPressed=false,buildPressed=false;
 bool left=false,right=false,up=false,down=false,jump=false,attack=false,cast=false,dash=false,shift=false,interact=false,heal=false;
 bool jumpPressed=false,attackPressed=false,castPressed=false,dashPressed=false,shiftPressed=false,interactPressed=false,healPressed=false;
 bool mapPressed=false,codexPressed=false,questPressed=false,escPressed=false,enterPressed=false,upPressed=false,downPressed=false,leftPressed=false,rightPressed=false;
 std::array<bool,4> numberPressed{}; bool mutePressed=false; int mouseX=0,mouseY=0; bool mousePressed=false,mouseHeld=false,mouseMoved=false,rightMousePressed=false;
};
struct Object {ObjectKind kind=ObjectKind::Sign;float x=0,y=0;int id=0,targetRoom=-1;float targetX=0,targetY=0;int requirement=0;std::string label;std::string text;};
struct Spawn {float x=0,y=0;int kind=0,id=0;};
struct District {int sourceRoom=0,x=0,width=1280,biome=0;std::string name,subtitle;};
// All dimensions in tiles. Each storey shares the same six-tile pitch as the stairs.
enum class Structure { Inn, Fortress, Library, Cathedral, Foundry, Conservatory, Belfry, Barracks, Observatory, Aqueduct, Crypt, Gallery, Cottage };
struct Building {
    Structure style;
    int x, floor, width, levels;
    unsigned seed;
    bool buried=false;
};
struct Support { int x,top,foot; };
struct Room {std::vector<TileKind> sky;std::vector<tow::Span> spans;std::vector<Support> supports;int id=0,w=64,h=26,biome=0;bool playable=true;std::string name,subtitle;std::vector<District> districts;std::vector<Building> buildings;std::vector<TileKind> tiles;std::vector<Object> objects;std::vector<Spawn> spawns;int mapX=0,mapY=0;TileKind at(int x,int y)const;};
struct Enemy {float x=0,y=0,vx=0,vy=0,hp=30,maxHp=30,timer=0,attackCd=0,hitFlash=0,statusTime=0;int kind=0,id=0,facing=-1,phase=0,status=0;bool dead=false,grounded=false,enraged=false;float bound=0,telegraph=0,actionTime=0,aimX=0,aimY=0,homeX=0,homeY=0;int attackPattern=-1,patternIndex=-1;
 int breed=-1;wild::Rite rite;
 bell::Imprint imprint;
 bool tethered=false,stampSpirit=false,reversePair=false;
 int summons=0;
 float baseX=0,baseY=0;
 float seam=0;
 Rect rect()const;};
struct Projectile {float x=0,y=0,vx=0,vy=0,life=0;int element=0;float damage=0;bool hostile=false;float radius=4;float gravity=0;int special=0,plane=0;bool activeIn(bool shade)const{return !plane||plane==1+int(shade);}};
struct Particle {float x=0,y=0,vx=0,vy=0,life=0,maxLife=0;uint32_t color=0;int size=1;};
struct FloatText {float x=0,y=0,life=0;std::string text;uint32_t color=0xffffff;};
// Transient drawing state. The simulation applies damage, movement and
// invulnerability at their original ticks, independently of these poses.
struct ActorMotion {
    float stride=0,land=0,hit=0,cast=0,swing=0;
    int aim=0,channel=0,combo=0;
    Weapon weapon=Weapon::Shardblade;
    void tick(float dt){
        land=std::max(0.f,land-dt);hit=std::max(0.f,hit-dt);cast=std::max(0.f,cast-dt);
    }
};
struct Player {float x=0,y=0,vx=0,vy=0,hp=100,maxHp=100,energy=100,maxEnergy=100,invuln=0,attackCd=0,castCd=0,dashTime=0,dashCd=0,attackAnim=0,flight=0,dropTime=0;int facing=1,jumps=0,flasks=3;bool grounded=false,inWater=false;Body body=Body::Vessel;Soul soul=Soul::Ember;Weapon weapon=Weapon::Shardblade;Rect rect()const{return{x-6,y-22,12,22};}};
struct Trait {std::string name,description;int type=0;float value=0;};
struct Save {bell::Record bell;wake::Memorial funerals;tram::Album album;tide::Song song;uint64_t sighted=0,vanquished=0;int intercepted=0;pack::Inventory bag;city::Journal city;int room=0,checkpointRoom=0;float checkpointX=128,checkpointY=448;int shards=0,deaths=0,cycle=0,upgrades=0;uint32_t seed=87421;std::array<bool,pack::bodyCount> bodies{true,false,false,false};std::array<bool,pack::soulCount> souls{true,false,false,false,false,false};std::array<bool,3> bosses{};std::array<bool,16> visited{};std::array<bool,64> collected{};std::vector<int> traits;Body body=Body::Vessel;Soul soul=Soul::Ember;Weapon weapon=Weapon::Shardblade;std::array<bool,pack::weaponCount> weapons{true,false,false,false,false,false};std::array<bool,24> storyFlags{};bool pendingReward=false;std::array<int,3> pendingChoices{};int endingOutcome=0;std::array<bool,4> endingsSeen{};std::array<bool,256> defeated{};std::array<bool,16> checkpoints{};int trackedQuest=-1;};
enum class QuestState { Available, Active, Ready, Completed };
struct QuestView {int id=-1;std::string title,objective,reward;QuestState state=QuestState::Available;int targetRoom=-1;float targetX=0,targetY=0;bool main=false;int realm=0;};
// A map card identifies a meeting point, not one permanently present NPC.
// Its occupant is resolved in the preview realm, separate from play.
namespace veil {
struct Meeting {
    int id=-1,room=0;
    float x=0,y=0,viaX=0,viaY=0;
    bool spirit=false;
    bool trader()const{return id>=8;}
    bool same(const Meeting& other)const{return id==other.id&&spirit==other.spirit;}
    std::string name(const Game&)const;
    std::string detail(const Game&)const;
};
std::vector<Meeting> meetings(const Game&,int region,bool spirit);
void readMap(Game&,const Input&);
void readPortrait(Game&,const Input&);
struct Portrait {
 std::string memory,title,action,progress;
};
Portrait describe(const Game&,const Meeting&);
struct Visit {int region,row;Meeting spot;};
std::vector<Visit> knownContacts(const Game&,bool spirit);
int contactIndex(const Game&,const std::vector<Visit>&);
std::string bearing(const Game&);
}
struct DialogueView {std::string speaker,title,text;std::vector<std::string> options;};
constexpr int loreSections=5,loreRows=8;
struct LoreEntry {
 std::string title,text;
 int section=0,picture=-1;
};
struct ShopItem {std::string name,description;int price=0,category=0,item=0,requiredBosses=0;};
const std::vector<ShopItem>& shopCatalog();
namespace market {
constexpr int count=6,full=(1<<count)-1;
struct Token {
    city::Words name,request,work,mended,answer;
    int material,quantity,reward,amount;
};
const Token& token(int);
enum class Stage {Lost,Known,Fixed,Home};
struct Visit {bool desk=false;int stock=0,current=0;};
int returned(const Game&);
Stage stage(const Game&,int);
int price(const Game&,int);
void greet(Game&);
void input(Game&,const Input&);
QuestView quest(const Game&);
}
struct SoundEvent {int id;float volume;};
struct Stairway {
 int left=0,width=0,bottom=0;
 float height=0;
 bool right=false,active=false,released=true;
};
enum class Passage { Threshold, Tunnel, Undertow, Traverse, Veil };
struct Crossing {
 uint32_t serial=0;
 float age=1.f,duration=0.f;
 int x=0,y=0,direction=1;
 Passage kind=Passage::Threshold;
};
struct Game {
 tow::Motion line;
 duet::Voice refrain;
 loft::Kite kite;
 fathoms::Diver dive;
 float fishRest=0,fishFlight=0,fishX=0,fishY=0;
 bell::State investigation;
 bell::Imprint lastMove;
 west::Visit clinic;
 relay::Track echoTrack;
 Crossing crossing;
 Stairway stairway;
 city::State route;
 market::Visit marketVisit;
 pack::State kit;
 wild::FieldLog logbook;
 tram::Visit tramRide;
 wake::Visit vigil;
 Language language=Language::Chinese;Mode settingsReturn=Mode::Title;bool screenShake=true,reducedMotion=false,fullscreen=false,toggleFullscreenRequested=false;
 Mode mode=Mode::Title;Player player;ActorMotion actorMotion;Save save;std::vector<Room> rooms;std::vector<Enemy> enemies;std::vector<Projectile> projectiles;std::vector<Particle> particles;std::vector<FloatText> floatTexts;std::vector<SoundEvent> sounds;
 // Local to the currently displayed reply. Never serialized or used in combat.
 float dialogueAge=0;
 float time=0,dt=0,cameraX=0,cameraY=0,shake=0,flash=0,roomBanner=0,messageTime=0,attackBuffer=0,jumpBuffer=0,coyote=0,worldCooldown=0,toastTime=0;bool spirit=false,quit=false,muted=false,hasSave=false,debug=false;bool loreIndex=false;int loreSection=0,loreCursor=0;int selected=0,forgeTab=0,nearObject=-1,roomId=0,endingSelection=0,npcId=0,dialogueNode=0,lorePage=0;std::string message,toast;std::array<int,3> choices{};uint32_t rng=87421;int frameCount=0;bool soaring=false;
 int saveSlot=0;
 bool confirmRestart=false,slotOccupied=false,readBackup=false,journeyActive=false;
 void titleInput(const Input&);
 bool atlasSpirit=false;int zoom=-1;
 bool showMeetings=false,mapPortrait=false;int mapRow=0;veil::Meeting destination{};
 std::string questNotice;float questNoticeTime=0;int questScroll=0,lastRegion=-1;bool progressDirty=false;
 int regionId()const;int biome()const;std::string regionName()const;std::string regionSubtitle()const;int regionAt(float x)const;bool tileSolid(TileKind t,bool inSpirit,bool phasing=false)const;bool spawnDefeated(const Spawn&)const;bool cleared(int id)const;void resolveLocation(int& id,float& x,float& y)const;void updateQuestProgress(const std::vector<QuestView>& previous);void announceQuest(const std::string& text);
 bool shopOwned(int index)const;bool purchase(int index);
 Game();void update(float delta,const Input& in);void newGame(uint32_t worldSeed=0);void continueGame();void enterRoom(int id,float x,float y);void load();void writeSave();void loadSettings();void writeSettings();void notify(const std::string& s,float seconds=3);void sound(int id,float volume=1);void burst(float x,float y,uint32_t color,int n=12);void damagePlayer(float dmg,float fromX);void damageEnemy(Enemy& e,float dmg,int element=-1);void interact(int ferryDirection=0);void bossDefeated(Enemy& e);void offerTraits();void applyTraits();void respawn();void veilCrossed();void updatePlayer(const Input& in);void updateEnemies();void updateProjectiles();bool solidAt(float x,float y,bool drop=false)const;bool blocked(Rect r)const;bool canShift()const;void movePlayer(float dx,float dy);void moveEnemy(Enemy& e,float dx,float dy);float random();int bossCount()const;bool hasTrait(int id)const;const Room& room()const{return rooms[roomId];}
};
inline bool wake::active(const Game& g){return g.roomId==wake::room&&g.save.funerals.inside;}
std::vector<Room> makeWorld();const std::vector<Trait>& traitCatalog();const char* bodyName(Body);const char* soulName(Soul);const char* weaponName(Weapon);
namespace veil {
inline bool shade(int id){return id==3||id==6||id==7;}
inline bool absent(const Game&g,int id){return g.spirit!=shade(id);}
inline bool person(city::Task k){
    using T=city::Task;
    return k==T::Guest||k==T::Hunter||k==T::Courier||k==T::Captain||k==T::Bellkeeper;
}
bool listenAcross(Game&);
std::string lastWord(const Game&,int);
std::string counterpart(const Game&,int);
std::string occupant(const Game&,int,bool spirit);
std::string label(const Game&,const Object&);
std::string chapter(const Game&,int);
}
DialogueView dialogueView(const Game&);void chooseDialogue(Game&,int);std::vector<LoreEntry> journalEntries(const Game&);
std::vector<int> lorePages(const std::vector<LoreEntry>&,int);
void turnJournal(Game&,const Input&);
int memoryCount(const Save&);
int mainOffset(int oldRoom);std::vector<QuestView> questEntries(const Game&);QuestView trackedQuest(const Game&);
}
