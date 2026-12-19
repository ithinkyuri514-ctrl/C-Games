#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>
#include "i18n.h"

namespace sf {
constexpr int ScreenW=960, ScreenH=540, UiW=640, UiH=360, Tile=16;
struct Vec { float x=0,y=0; };
struct Rect { float x=0,y=0,w=0,h=0; };
inline bool overlaps(Rect a,Rect b){return a.x<b.x+b.w&&a.x+a.w>b.x&&a.y<b.y+b.h&&a.y+a.h>b.y;}
enum class Body { Vessel, Moth, Revenant, Eel };
enum class Soul { Ember, Storm, Frost };
enum class Weapon { Shardblade, Bellglaive, ThreadSickle };
enum class Mode { Title, Playing, Forge, Map, Codex, Pause, Choice, Ending, Dead, Dialogue, Settings, Quests };
enum class TileKind : uint8_t { Air, Stone, Platform, Material, Spirit, Water, Thorns, Oil, Breakable, WardenGate, ChoirGate, CrownGate };
enum class ObjectKind { Door, Forge, Memory, Reliquary, BodyShrine, Seal, Sign, SoulShrine, Npc, Resonator };
struct Input {
 bool left=false,right=false,up=false,down=false,jump=false,attack=false,cast=false,dash=false,shift=false,interact=false,heal=false;
 bool jumpPressed=false,attackPressed=false,castPressed=false,dashPressed=false,shiftPressed=false,interactPressed=false,healPressed=false;
 bool mapPressed=false,codexPressed=false,questPressed=false,escPressed=false,enterPressed=false,upPressed=false,downPressed=false,leftPressed=false,rightPressed=false;
 std::array<bool,4> numberPressed{}; bool mutePressed=false; int mouseX=0,mouseY=0; bool mousePressed=false,mouseMoved=false,rightMousePressed=false;
};
struct Object {ObjectKind kind=ObjectKind::Sign;float x=0,y=0;int id=0,targetRoom=-1;float targetX=0,targetY=0;int requirement=0;std::string label;std::string text;};
struct Spawn {float x=0,y=0;int kind=0,id=0;};
struct District {int sourceRoom=0,x=0,width=1280,biome=0;std::string name,subtitle;};
struct Room {int id=0,w=64,h=26,biome=0;bool playable=true;std::string name,subtitle;std::vector<District> districts;std::vector<TileKind> tiles;std::vector<Object> objects;std::vector<Spawn> spawns;int mapX=0,mapY=0;TileKind at(int x,int y)const;};
struct Enemy {float x=0,y=0,vx=0,vy=0,hp=30,maxHp=30,timer=0,attackCd=0,hitFlash=0,statusTime=0;int kind=0,id=0,facing=-1,phase=0,status=0;bool dead=false,grounded=false,enraged=false;Rect rect()const;};
struct Projectile {float x=0,y=0,vx=0,vy=0,life=0;int element=0;float damage=0;bool hostile=false;float radius=4;};
struct Particle {float x=0,y=0,vx=0,vy=0,life=0,maxLife=0;uint32_t color=0;int size=1;};
struct FloatText {float x=0,y=0,life=0;std::string text;uint32_t color=0xffffff;};
struct Player {float x=0,y=0,vx=0,vy=0,hp=100,maxHp=100,energy=100,maxEnergy=100,invuln=0,attackCd=0,castCd=0,dashTime=0,dashCd=0,attackAnim=0,flight=0;int facing=1,jumps=0,flasks=3;bool grounded=false,inWater=false;Body body=Body::Vessel;Soul soul=Soul::Ember;Weapon weapon=Weapon::Shardblade;Rect rect()const{return{x-6,y-22,12,22};}};
struct Trait {std::string name,description;int type=0;float value=0;};
struct Save {int room=0,checkpointRoom=0;float checkpointX=128,checkpointY=448;int shards=0,deaths=0,cycle=0,upgrades=0;uint32_t seed=87421;std::array<bool,4> bodies{true,false,false,false};std::array<bool,3> souls{true,false,false};std::array<bool,3> bosses{};std::array<bool,16> visited{};std::array<bool,64> collected{};std::vector<int> traits;Body body=Body::Vessel;Soul soul=Soul::Ember;Weapon weapon=Weapon::Shardblade;std::array<bool,3> weapons{true,false,false};std::array<bool,24> storyFlags{};bool pendingReward=false;std::array<int,3> pendingChoices{};int endingOutcome=0;std::array<bool,4> endingsSeen{};std::array<bool,256> defeated{};std::array<bool,16> checkpoints{};int trackedQuest=-1;};
enum class QuestState { Available, Active, Ready, Completed };
struct QuestView {int id=-1;std::string title,objective,reward;QuestState state=QuestState::Available;int targetRoom=-1;float targetX=0,targetY=0;bool main=false;};
struct DialogueView {std::string speaker,title,text;std::vector<std::string> options;};
struct LoreEntry {std::string title,text;};
struct SoundEvent {int id;float volume;};
struct Game {
 Language language=Language::Chinese;Mode settingsReturn=Mode::Title;bool reducedMotion=false,fullscreen=false,toggleFullscreenRequested=false;
 Mode mode=Mode::Title;Player player;Save save;std::vector<Room> rooms;std::vector<Enemy> enemies;std::vector<Projectile> projectiles;std::vector<Particle> particles;std::vector<FloatText> floatTexts;std::vector<SoundEvent> sounds;
 float time=0,dt=0,cameraX=0,cameraY=0,shake=0,flash=0,roomBanner=0,messageTime=0,attackBuffer=0,jumpBuffer=0,coyote=0,worldCooldown=0,toastTime=0;bool spirit=false,quit=false,muted=false,hasSave=false,debug=false;int selected=0,forgeTab=0,nearObject=-1,roomId=0,endingSelection=0,npcId=0,dialogueNode=0,lorePage=0;std::string message,toast;std::array<int,3> choices{};uint32_t rng=87421;int frameCount=0;
 std::string questNotice;float questNoticeTime=0;int questScroll=0,lastRegion=-1;bool progressDirty=false;
 int regionId()const;int biome()const;std::string regionName()const;std::string regionSubtitle()const;int regionAt(float x)const;bool tileSolid(TileKind t,bool inSpirit,bool phasing=false)const;bool spawnDefeated(const Spawn&)const;bool cleared(int id)const;void resolveLocation(int& id,float& x,float& y)const;void updateQuestProgress(const std::vector<QuestView>& previous);void announceQuest(const std::string& text);
 Game();void update(float delta,const Input& in);void newGame();void continueGame();void enterRoom(int id,float x,float y);void load();void writeSave();void loadSettings();void writeSettings();void notify(const std::string& s,float seconds=3);void sound(int id,float volume=1);void burst(float x,float y,uint32_t color,int n=12);void damagePlayer(float dmg,float fromX);void damageEnemy(Enemy& e,float dmg,int element=-1);void interact();void bossDefeated(Enemy& e);void offerTraits();void applyTraits();void respawn();void updatePlayer(const Input& in);void updateEnemies();void updateProjectiles();bool solidAt(float x,float y,bool drop=false)const;bool blocked(Rect r)const;bool canShift()const;void movePlayer(float dx,float dy);void moveEnemy(Enemy& e,float dx,float dy);float random();int bossCount()const;bool hasTrait(int id)const;const Room& room()const{return rooms[roomId];}
};
std::vector<Room> makeWorld();const std::vector<Trait>& traitCatalog();const char* bodyName(Body);const char* soulName(Soul);const char* weaponName(Weapon);
DialogueView dialogueView(const Game&);void chooseDialogue(Game&,int);std::vector<LoreEntry> journalEntries(const Game&);int memoryCount(const Save&);
int mainOffset(int oldRoom);std::vector<QuestView> questEntries(const Game&);QuestView trackedQuest(const Game&);
}
