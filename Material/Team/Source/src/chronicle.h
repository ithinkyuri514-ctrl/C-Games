#pragma once
#include "i18n.h"
#include <array>
#include <cstdint>
#include <iosfwd>
#include <string>
#include <vector>

namespace sf {
struct Game;
struct Room;
struct Enemy;
struct Object;
struct Input;

// The entire current ward is one contiguous map. Only the 120 durable records
// are resident in a save. Regeneration consumes no combat random numbers.
namespace city {
constexpr int districtCount=12, casesPerDistrict=10, siteCount=10;
constexpr int caseCount=districtCount*casesPerDistrict;
constexpr int roomIndex=13, firstEnemy=256, foesPerSite=8;
constexpr int crestCount=18;
struct Words {
    const char* zh="";
    const char* en="";
    const char* get(Language l)const{return l==Language::Chinese?zh:en;}
};
struct DistrictText {
    Words name, custodian, witness, opening, question, mercy, oath, aftermathMercy, aftermathOath;
    int biome=0;
};
struct Episode {Words name, lead, discovery, clue{};};
// Rubbings are portable impressions. A preview never changes the world
// under the character, nor can it take a witness's place in a hearing.
enum class Print : uint8_t {
    Cylinder,Flag,Bell,Sheet,Bolt,Cuff,Tag,Sock,Mirror,Glove,Net,Brick,Palm,Pipe,
    Float,Book,Helm,Branch,Root,Flask,Bed,Band,Shears,Bloom,Block,Wax,Goggles,
    Slate,Arrow,Lamp,Wheel,Bellows,Kettle,Pedal,Chest,Kite,Cord,Hinge,Swallow,
    Key,Step,Whistle,Skiff,Abacus,Scales,Gear,Chair,Press,Count
};
struct Impression {Print form;Words echo;};
struct Lightbox {
    int page=0,focus=0,miss=-1;
    bool echo=false,compared=false,hint=false;
};
const Impression& impression(int page);
int sharedSign(const Game&,int page);
int glyph(const Game&,int page,int position,bool echo);
bool canInspect(const Game&,int);
bool traced(const Game&,int);
bool inspectPrint(Game&,const Input&);
struct Deposition {
    Words voice,story,question,options[3],consequence;
    int answer;
};
const Deposition& testimony(int chapter);
struct Petition {Words name,request,first,second,record;};
const Petition& meeting(const Game&,int site);
std::string resident(const Game&,int site,int task);
std::string bedside(const Game&,int site,int task);
std::string fireside(const Game&,int site);
std::string firesideName(const Game&,int site);
int costume(const Game&,int site,int task);
bool homeReady(const Game&,int site);
struct PrivateCase {
    Words name,request;
    Words trace[3],evidence[3];
    Words question,options[3];
    Words objection,truth,token,power;
    int answer;
};
struct Friend {
    uint8_t found=0;
    bool accepted=false,resolved=false;
    uint16_t wins=0;
};
struct Discovery {
    int site=-1,x=0,y=0;
    enum Spot{Hearth,Attic,Underground,Canal} spot=Hearth;
};
const PrivateCase& personal(int id);
const DistrictText& district(int chapter);
const Episode& episode(int n);
Episode episode(const Game&,int n);
std::string tr(const Game&,const char* zh,const char* en);

enum class Trial:uint8_t {
    Refuge, Bells, Cistern, Loom, Patrol, Spire, Relay, Ambush, Witness,
    Pylon, Mirror, Orchard, Crypt, Hunt, Shrine, Pact, Firebreak, Tithe, Tribunal,
    Count
};
enum class Task:uint8_t {
    Guest, Gong, Valve, Console, Survey, Beacon, Courier, Echo, Brazier,
    Shard, Lantern, Grave, Sigil, Heart, Hunter, Evidence, Captain, Seal, Bellkeeper
};
enum class Panel {None, Letter, Memory, Choice, Atlas, Ledger, Device, Crests, Conclusion, Harbour, Accord, Talk, Investigation, Evidence, Answer, Table, Victory, Reunion, Echo, Verify, Signed, Fireside, Post, Windows, Lightbox};
enum class Machine {Circuit, Dial, Runes, Tide, Lens, Loom, Count};

// The addresses used by named residents must not be rerolled on return.
constexpr int reliefCase=2,reliefStop=3,mailCase=4,mailStop=6;
constexpr int witnessCase(int ch){return ch?7:0;}
constexpr int witnessStop(int ch){return ch?5:9;}
struct Letter {
    Words sender,courier,rubbing,recipient,echo,today,reply;
};
const Letter& dispatch(int);
bool collectedMail(const Game&,int chapter);
bool deliveredMail(const Game&,int chapter);
int sealPosition(const Game&,int chapter);
int notch(int seal,int ring);
int stampOrigin(int chapter);
int stampCurve(int chapter,int ring);
int nudgeSeal(int chapter,int seal,int ring,int direction);
int sealHint(const Game&);
void postMenu(Game&,const Input&);
void callNeighbours(Game&);
std::string supportLine(const Game&,int ch,bool spirit);
std::string fieldLine(const Game&,int i,int task);
struct SiteLog {
    uint16_t flags=0;
    uint8_t dead=0, decisions=0;
};
struct Record {
    std::array<SiteLog,siteCount> sites{};
    uint16_t visited=0,found=0;
    bool accepted=false,complete=false;
    uint8_t rubbing=0; // 0 missing, 1 collected, 2 matched
};
struct Journal {
    std::array<Record,caseCount> book{};
    std::array<uint8_t,districtCount> verdict{};
    std::array<int,3> crests{{-1,-1,-1}};
    int current=0,unlocked=0,rest=0;
    int returnRoom=0;
    float returnX=128,returnY=448;
    bool inside=false,archiveDrained=false;
    uint8_t outcome=0;
    uint32_t owned=0;
    uint64_t ticks=0;   // actual active time, in milliseconds, in this save
    int solved=0,freed=0;
    // Keep opened streets in exactly their original layout on migration.
    int oldStreets=0;
    std::array<int,districtCount> stamps{{-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}};
    std::array<Friend,districtCount> friends{};
    int familiar=-1;
    Friend& local(){return friends[current/casesPerDistrict];}
    const Friend& local()const{return friends[current/casesPerDistrict];}
    Record& page(){return book[current];}
    const Record& page()const{return book[current];}
};
struct TaskPoint {
    Task kind=Task::Survey;
    float x=0,y=0;
    int realm=0;   // 0 either, 1 matter, 2 spirit
    int order=0;
    int payload=0;
};
struct Landing {int col,row,width;};  // Tile positions of a real catwalk
struct Site {
    Trial trial=Trial::Refuge;
    unsigned seed=0;
    int left=0,right=0;
    int campX=0,campY=0;
    int valveLeft=-1,valveRight=-1,water=0,bed=0;
    int targetFoes=0;
    std::vector<TaskPoint> tasks;
    int vaultX=0,vaultY=0;
    // Two independent mouths in a walkable lower gallery. Pixel coordinates.
    bool chamber=false;
    int west=0,east=0,upperWest=0,upperEast=0,deep=0,buriedTask=-1;
    int vaultChamber=0,theme=0;
    std::vector<Landing> walks;
    std::vector<int> road;
};
struct MachineBoard {
    Machine kind=Machine::Circuit;
    int n=4, cursor=0,moves=0,help=-1,first=-1,miss=-1;
    unsigned seed=0;
    std::array<int,36> board{},initial{},goal{};
    std::vector<int> inverse;
    std::vector<int> history;
    void build(Machine,unsigned seed,int difficulty);
    void act(int index,bool record=true);
    int hint()const;
    bool solved()const;
    uint64_t flow()const;
    bool illuminated(int index)const;
    int targetBeam=0;
    void reset();
    void undo();
    int period()const;
};
// A tabletop game played with the witnesses. The hound mirrors the
// horizontal axis in matter and the vertical axis in spirit.
struct Lanterns {
    static constexpr int dim=7,count=49;
    struct Position {int girl=0,dog=0,world=0,lit=0;};
    std::array<int,count> board{};
    std::array<int,3> wick{};
    int hearth=0,need=0,helper=-1,owner=-1;
    Position start,now;
    std::vector<Position> history;
    Position step(Position p,int command)const;
    bool apply(int command);
    bool goal(Position p)const;
    int solution(int* hint=nullptr)const;
    void make(int page,unsigned seed);
    void reset();
    void undo();
};
namespace brake {
constexpr float stroke=1.42f,clearance=111.f;
struct Motion {float travel=0,flash=0;};
bool fitted(const Game&);
bool safe(const Game&,const Enemy&);
void ratchet(Game&,Enemy&);
std::string cue(const Game&,const Enemy&);
}
struct State {
    brake::Motion brake;
    std::array<Site,siteCount> sites{};
    Panel panel=Panel::None,windowReturn=Panel::None;
    int windowPage=0;
    bool windowPast=false;
    Panel printReturn=Panel::None;
    Lightbox plate;
    MachineBoard machine;
    Lanterns board;
    std::array<Discovery,3> evidence{};
    int inspect=-1,track=-1,reader=0;
    bool answerFailed=false,firstWin=false,fromDesk=false;
    float followerX=0,followerY=0,assistCd=0;
    bool seenPet=false,fieldFound=false;
    float fieldTime=0;
    int selection=0,tab=0,station=0,index=0,focus=-1,hover=-1;
    int letterPage=0;
    float wave=0,boost=0,ward=0,spark=0,beaconTime=0,grace=0;
    bool resume=false;
    bool fromAtlas=false,aidUsed=false;
    int remembered=0,sealHelp=0;
    float aidLight=0;
    std::string note;
    uint64_t idleMs=0;
    double subMs=0;
};

int windowCount(const Game&);
int windowVersion(const Game&);
std::string windowLine(const Game&);
std::string windowVoice(const Game&);
void meet(Game&,int chapter);
bool personalMenu(Game&,const Input&);
void readTrace(Game&,int id);
int missing(const Game&);
std::string traceHint(const Game&,int id);
std::string gameReply(const Game&,int chapter);
void follow(Game&);
void echoStar(Game&);
void investigate(Game&);
std::string talkLine(const Game&,int option);
void saveJournal(std::ostream&,const Journal&);
bool loadJournal(std::istream&,Journal&);
void refreshArchive(Game&);
void buildDistrict(Game&);
void addCityEntrances(Room&);
void restore(Game&);
void enter(Game&,int page,int camp=0);
void leave(Game&);
void open(Game&,Panel,int selection=0);
bool menu(Game&,const Input&);
bool interact(Game&,const Object&);
bool invisible(const Game&,const Object&);
void advance(Game&,const Input&);
void respawn(Game&);
void visit(Game&,int index,bool heal);
bool isActive(const Game&);
int location(const Game&);
bool complete(const Game&,int site);
bool below(const Game&,int);
bool achieved(const Game&,int site,int task);
int doneCount(const Game&);
int outstanding(const Game&,int site);
int tracked(const Game&);
int suggested(const Game&,int site);
int nextPage(const Game&);
bool hasCrest(const Game&,int id);
bool marked(const Game&,int);
void onKill(Game&,Enemy&);
void equip(Game&,int id);
void empower(Game&,Enemy&);
float weaponEffect(Game&,Enemy&,float,int);
bool guard(Game&,float&);
// The object is outlined on its actual path before the first hit.
namespace arms {
constexpr int move=19;
constexpr float warning=1.14f,travel=1.18f,interval=1.05f,finish=travel+interval;
struct Head {
    float x,y,radius;
    int facing;
    bool shade;
};
Words name(int chapter);
Head sample(const Enemy&,int wave,float progress);
bool running(const Enemy&);
void prime(Game&,Enemy&);
void update(Game&,Enemy&);
}
void ai(Game&,Enemy&,float dx,float dy,float slow);
Words siteName(Trial);
Words taskName(Task,int realm=0);
Words instruction(Trial);
Words machineName(Machine);
Words machineRule(Machine);
Words crestName(int);
Words crestEffect(int);
std::string goal(const Game&,int site);
std::string outcome(const Game&);
int verdictEnding(const Game&);
std::string playTime(uint64_t);
std::string markerName(const Game&,const Object&);
bool needsShift(const Game&,const Object&);
std::string caseTitle(const Game&,int c);
}
}
