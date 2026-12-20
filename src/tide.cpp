#include "game.h"
#include "liquids.h"
#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>

namespace sf::tide {
namespace {
struct Shore {
    const char *name,*en;
    int n,lit;
    int order[7];
};
constexpr Shore shore[]={
    {"灰瓷码头","The China Pier",3,2,{0,1,2}},
    {"晒帆场","Sail Laundry",4,5,{3,2,1,0}},
    {"水下邮局","The Underpost",4,9,{1,0,2,3}},
    {"白肋礼堂","The Ivory Choir",5,10,{0,2,1,4,3}},
    {"热盐船坞","Brine Kiln",5,17,{4,2,3,1,0}},
    {"翻转王座","The Inverted Seat",6,10,{2,0,3,4,1,5}},
    {"天光滩","Daybreak Beach",7,11,{0,2,1,3,5,4,6}}
};
std::string t(const Game& g,const char* cn,const char* en){return g.language==Language::Chinese?cn:en;}
#include "shorevoices.inc"
int index(int d,int i){return 8*d+i;}
int current(const Game& g){return std::clamp(int(g.player.x/1280),0,bays-1);}
constexpr int entry=18;
constexpr int closing=80;
void ping(Game& g,int d,int i){
    const auto& s=shore[d];
    std::string words;
    if(i<0)words=t(g,"最后一声潮退了。","The last wave ebbs.");
    else words=(g.spirit?t(g,"小瓷摇动铜铃。「试试","Ci rings the bell. Try "):
                          t(g,"铃身上刻着一道接线图。","The bell bears a wiring plan. "))+
        (i>=s.n?t(g,"灵界","Spirit"):t(g,"物质界","Matter"))+
        t(g,"从左数第 "," lamp ")+std::to_string(i%s.n+1)+
        (g.spirit?t(g," 盏。」"," from the left."):t(g," 盏。"," from the left."));
    g.notify(words,5);
}
}
int lamps(int d){return shore[d].n;}
int goal(int d){return (1<<lamps(d))-1;}
int lights(const Song& s,int d){return shore[d].lit^int(s.touched[d]);}
bool solved(const Song& s,int d){return lights(s,d)==goal(d);}
int complete(const Song& s){
    int n=0;
    for(int d=0;d<bays;d++)if(solved(s,d))++n;
    return n;
}
int chord(int d,int i,bool echo){
    const auto& b=shore[d];
    if(i<0||i>=b.n)return 0;
    int k=0;
    while(b.order[k]!=i)++k;
    int j=k+((k+int(echo))%2?1:-1);
    return (1<<i)|(j>=0&&j<b.n?1<<b.order[j]:0);
}
// A visit to the little boat gives a single shortest-path move, without
// changing the puzzle. Two reflected chords make every state recoverable.
int next(const Song& s,int d){
    if(solved(s,d))return -1;
    int dir[128]{},q[128]{};
    int n=lamps(d),first=lights(s,d),tail=1;
    dir[first]=-1;q[0]=first;
    for(int k=0;k<tail;k++)for(int i=0;i<n*2;i++){
        int a=q[k]^chord(d,i%n,i>=n);
        if(dir[a])continue;
        dir[a]=k==0?i+1:dir[q[k]];
        if(a==goal(d))return dir[a]-1;
        q[tail++]=a;
    }
    return -1;
}
std::string title(const Game&g,int d){return t(g,shore[d].name,shore[d].en);}
std::string verse(const Game&g,int d){
    return (g.spirit?records[d].spirit:records[d].matter).get(g.language);
}
std::string record(const Game&g,int d){
    auto& s=g.save.song;
    bool a=s.marks[0]&(1u<<d),b=s.marks[1]&(1u<<d);
    std::string result=t(g,"物质界   /   ","Matter   /   ");
    result+=a?records[d].matter.get(g.language):t(g,"去灯下看一看。","Read at a lamp in Matter.");
    result+=t(g,"\n\n灵魂界   /   ","\n\nSpirit   /   ");
    result+=b?records[d].spirit.get(g.language):t(g,"到灵界的灯下听小瓷的声音。","Listen by a lamp in Spirit.");
    if(fathoms::landed(g,d))result+=t(g,"\n\n引路灯    /    ","\n\nPilot light    /    ")+fathoms::survivor(g,d);
    return result;
}
void recall(Game&g,int d){
    auto& s=g.save.song;auto& seen=s.marks[int(g.spirit)];
    if(!(seen&(1u<<d))){seen|=1u<<d;g.progressDirty=true;}
    g.notify(verse(g,d),9);
}
bool changeBank(const Game&g,int d){
    auto& s=g.save.song;
    return s.port==d&&expected(s)&&expected(s)!=1+int(g.spirit);
}
std::string relic(const Game&g,int n){
    if(n>=7)return t(g,"鲸歌 · 一镐收取两界矿脉","Whalesong - Mine both faces at once");
    if(n>=3)return t(g,"鲸跃 · 灵界 W + 冲刺向上","Breach - W + Dash upward in Spirit");
    return t(g,"听潮 · 水中按住 W 上浮","Tide ear - Hold W to rise in water");
}
int local(const Game& g){
    return g.roomId==0&&g.room().h==mainlandDepth&&g.player.y>83*Tile?current(g):-1;
}
int plug(const Game&g,int x,int y){
    if(g.roomId!=0||g.room().h!=mainlandDepth||x<0||x>=g.room().w)return -1;
    return y==closing&&std::abs(x%80-entry)<=1?x/80:-1;
}
#include "tide_floor.inc"
namespace {
void discover(Game& g,int d){
    if(g.save.song.seen&(1u<<d))return;
    bool first=!g.save.song.seen;
    g.save.song.seen|=1u<<d;
    g.progressDirty=true;
    if(first){
        g.announceQuest(t(g,"发现支线 · 鲸藏七岸   [V]","Discovered  /  Seven Shores   [V]"));
        if(g.save.trackedQuest<0)g.save.trackedQuest=10;
    }
}
}
void knock(Game& g,int d){
    auto& m=g.rooms[0];
    int x=d*80+entry;
    for(int u=x-1;u<=x+1;u++){
        if(m.at(u,closing)!=TileKind::Stone)continue;
        m.tiles[closing*m.w+u]=TileKind::Air;
        g.save.bag.changed[closing*m.w+u]=pack::Edict::Removed;
    }
    discover(g,d);
    g.burst(float(x*16+8),closing*16.f,0x88e6db,40);
    g.burst(float(x*16+8),closing*16.f,0xf8cc82,17);
    g.sound(13);
    g.sound(23,.58f);
    g.notify(t(g,"石壳裂了。深处有人摇铃，一慢，两快，像是在等回音。",
                "The shell gives way. Far below, a ship bell rings. One slow, two quick. Then silence."),5);
}
std::string prompt(const Game&g,const Object& a){
    if(a.kind==ObjectKind::Upwelling)return t(g,"乘潮返回本区地表","Ride the tide to the surface");
    int d=a.kind==ObjectKind::BellShell?a.id/8:a.id;
    auto& song=g.save.song;
    if(a.kind==ObjectKind::TideReader){
        if(song.reply==5){
            std::string label=song.port==d?(g.spirit?t(g,"小瓷","Ci"):t(g,"船匠","Boatwright")):t(g,"船记","Log");
            return label+t(g,"   W + E 东行   S + E 西行","   W + E east    S + E west");
        }
        if(song.port==d){
            if(changeBank(g,d))return g.spirit?t(g,"回物质界找船匠","Find the boatwright in Matter"):t(g,"到灵界找小瓷","Reach Ci in Spirit");
            return g.spirit?t(g,"小瓷 · 一慢两快","Ci / The safe signal"):t(g,"船匠 · 靠岸","Boatwright / Come ashore");
        }
        if(!g.spirit)return solved(song,d)?t(g,"铃身刻字 · Q 听回声","Read bell / Q for echo"):t(g,"看铜铃接线图 · 提示","Bell plan / Hint");
        if(song.port>=0)return t(g,"纸帆 · 听回声","Paper sail / Echo");
        return solved(song,d)?t(g,"小瓷 · 听旧事","Ci / Listen"):t(g,"小瓷 · 问下一步","Ci / Ask for a hint");
    }
    if(solved(song,d)){
        std::string text=g.spirit?t(g,"听小瓷的回声","Listen to Ci"):t(g,"查看灯下旧物","Inspect the lamp");
        if(!(song.marks[int(g.spirit)]&(1u<<d)))text+=t(g,"  ·  新线索","  /  New");
        else if(!(song.marks[int(!g.spirit)]&(1u<<d)))text+=t(g,"   Q 另一面","   Q other side");
        return text;
    }
    int i=a.id%8,v=chord(d,i,g.spirit)^(1<<i);
    std::string text=t(g,"灯 ","Lamp ")+std::to_string(i+1);
    if(!v)return text+t(g," · 独奏"," / Solo");
    int j=1;while((v&1)==0){v>>=1;++j;}
    return text+t(g," · 连动 "," + ")+std::to_string(j);
}
// Travel within the existing map keeps enemy history, lamps, mining
// changes, and the last lit forge. Only the address of the skiff changes.
void sail(Game& g,int d,int dir){
    int target=(d+bays+dir)%bays;
    for(const auto& dock:g.room().objects)if(dock.kind==ObjectKind::TideReader&&dock.id==target){
        if(g.blocked({dock.x-6,dock.y-22,12,22})){
            g.notify(t(g,"那边的泊位被挡住了。","The berth there is blocked."));return;
        }
        auto& p=g.player;
        p.x=dock.x;p.y=dock.y;p.vx=p.vy=p.dashTime=p.dropTime=0;p.grounded=true;
        p.invuln=1.6f;p.inWater=false;p.facing=dir;g.soaring=false;
        g.cameraX=std::clamp(p.x-ScreenW*.46f+dir*25,0.f,float(g.room().w*Tile-ScreenW));
        g.cameraY=std::clamp(p.y-374.f,0.f,float(g.room().h*Tile-ScreenH));
        g.nearObject=-1;g.roomBanner=0;g.attackBuffer=g.jumpBuffer=g.coyote=0;
        g.kit.effort=g.kit.sling=0;g.kit.aim={};g.kit.worked={};g.kit.needRelease=true;
        g.route.seenPet=false;g.sound(14,.6f);g.burst(p.x,p.y-12,0x9fdbe6,19);
        g.notify(title(g,target),2);return;
    }
}
void interact(Game&g,const Object& a,int direction){
    int d=a.kind==ObjectKind::BellShell?a.id/8:a.id;
    if(d<0||d>=bays)return;
    auto& s=g.save.song;
    discover(g,d);
    if(a.kind==ObjectKind::Upwelling){
        // Return to a known safe stretch of the same ward, never through a
        // gate or the player's hand-built ledges. Keep actors and checkpoint.
        int tx=d*80+6;
        g.player.x=tx*16.f+8;g.player.y=28*16.f;
        g.player.vx=g.player.vy=0;g.player.invuln=1.6f;g.player.dashTime=g.player.dropTime=0;
        g.cameraX=std::clamp(g.player.x-ScreenW*.42f,0.f,float(g.room().w*Tile-ScreenW));
        g.cameraY=0;g.nearObject=-1;g.roomBanner=2;
        g.attackBuffer=g.jumpBuffer=g.coyote=0;g.kit.effort=g.kit.sling=0;
        g.kit.aim={};g.kit.worked={};g.kit.needRelease=true;
        g.sound(8);g.burst(g.player.x,g.player.y-8,0x91dedd,33);
        if(!g.reducedMotion)g.flash=.14f;
        return;
    }
    if(solved(s,d)){
        if(a.kind==ObjectKind::TideReader){
            if(s.reply==5&&direction){sail(g,d,direction>0?1:-1);return;}
            if(s.port==d){answer(g,d);return;}
        }
        g.sound(13,.65f);recall(g,d);return;
    }
    if(a.kind==ObjectKind::TideReader){ping(g,d,next(s,d));g.sound(11);return;}
    int i=a.id%8;
    int key=chord(d,i,g.spirit);
    s.touched[d]^=unsigned(key);g.progressDirty=true;
    for(const auto& o:g.room().objects)if(o.kind==ObjectKind::BellShell&&o.id/8==d&&(key&(1<<(o.id%8))))
        g.burst(o.x,o.y-33,(lights(s,d)&(1<<(o.id%8)))?0xefcc74:0x65b8d9,15);
    g.sound((lights(s,d)&(1<<i))?7:11,.67f);
    g.messageTime=0;
    if(!solved(s,d))return;
    int n=complete(s);
    g.save.shards+=28+4*d;
    pack::give(g,pack::Wind,2,false);pack::give(g,pack::Silver,3,false);
    recall(g,d);
    std::string word=title(g,d)+"   "+std::to_string(n)+"/7   ";
    word+=(n==1||n==3||n==7)?relic(g,n):t(g,"钟银 +3  风哨 +2","Bell silver +3  Whistle +2");
    g.announceQuest(word);g.sound(8);
    if(!g.reducedMotion)g.flash=.2f;
    if(n==bays){
        s.port=d;g.save.trackedQuest=10;
        g.announceQuest(t(g,"七岸点亮   船匠在本岸的船头等你","Seven lit   The boatwright waits here by the skiff"));
        g.writeSave();
    }
}
void follow(Game&g,const Input& in){
    int d=local(g);
    if(d>=0&&!(g.save.song.seen&(1u<<d)))discover(g,d);
    if(g.player.inWater&&in.up&&g.player.body!=Body::Eel&&complete(g.save.song)>0)
        g.player.vy=std::max(-122.f,g.player.vy-670*g.dt);
    d=current(g);
    if(g.roomId==0&&g.room().h==mainlandDepth&&g.player.y>closing*16.f-1&&
       g.player.x>=0&&g.player.x<g.room().w*16&&g.player.x>=(80*d+entry-1)*16&&g.player.x<=(80*d+entry+2)*16&&
       g.player.y<112*16&&in.up&&g.player.dashTime<=0){
        // There is a reciprocal updraft under every broken shell. Let go to drop.
        float target=(80*d+entry)*16+8;
        g.player.vx=std::clamp((target-g.player.x)*4,-50.f,50.f);
        g.player.vy=-182.f;
    }
}
QuestView quest(const Game&g){
    QuestView v;auto& s=g.save.song;int count=complete(s);
    v.id=10;v.title=t(g,"鲸藏七岸","Seven Shores")+"  "+std::to_string(count)+"/7";
    v.state=count!=bays?QuestState::Active:s.reply==5?QuestState::Completed:QuestState::Ready;
    v.reward=relic(g,count<1?1:count<3?3:7);
    if(count==bays){
        v.reward=t(g,"鲸歌、七岸通航、42 魂屑和 7 份夜蛾丝。","Whalesong, open passage, 42 shards and 7 moth silk.");
        if(s.reply==5){
            v.objective=t(g,"船匠收到了回信。站在任意一岸的船头，按 W + E 去东岸，S + E 去西岸。","The answer got through. At any skiff, W + E sails east, S + E west.");
            return v;
        }
        int d=std::clamp(s.port,0,bays-1);
        v.targetRoom=0;v.realm=expected(s);
        for(auto& o:g.rooms[0].objects)if(o.kind==ObjectKind::TideReader&&o.id==d){v.targetX=o.x;v.targetY=o.y;break;}
        v.objective=title(g,d)+t(g," · 船头。"," / Skiff. ")+
            (!v.realm?t(g,"船匠跟着灯火来了。听听他和小瓷想说什么，Q 换界。","The boatwright followed the lights. Hear him and Ci. Q to shift."):
              v.realm==2?t(g,"到灵界，替船匠把话带给小瓷。","In Spirit give Ci her father's words."):
                         t(g,"回物质界，把小瓷的回音敲给船匠听。","In Matter tap Ci's signal to the boatwright."));
        return v;
    }
    int d=current(g);
    while(solved(s,d))d=(d+1)%bays;
    v.targetRoom=0;v.targetX=float((80*d+entry)*16+8);v.targetY=closing*16.f;
    v.objective=title(g,d)+t(g,"。从最深层西井往左走，凿开白贝。E 拨连灯，Q 换连线，两界共用灯火。点亮全部灯。小瓷能提示下一步。",
        ". Mine the white shell left of the deepest west shaft. E flips linked lamps. Q swaps links. Light all lamps. Ask Ci for a hint.");
    return v;
}
void write(std::ostream& o,const Song& s){
    o<<"SHORES3 "<<s.seen<<' '<<s.glass;
    for(auto k:s.touched)o<<' '<<k;
    o<<' '<<s.port<<' '<<s.reply<<' '<<s.marks[0]<<' '<<s.marks[1]<<'\n';
}
bool read(std::istream& in,Song& s){
    std::string tag;
    if(!(in>>tag>>s.seen)||(tag!="SHORES"&&tag!="SHORES2"&&tag!="SHORES3")||s.seen>127)return false;
    s.glass=0;
    if(tag=="SHORES3"&&(!(in>>s.glass)||(s.glass&~s.seen)))return false;
    for(int d=0;d<bays;d++)
        if(!(in>>s.touched[d])||s.touched[d]>unsigned(goal(d))||
            (s.touched[d]&&!(s.seen&(1u<<d))))return false;
    unsigned clear=0;
    for(int d=0;d<bays;d++)if(solved(s,d))clear|=1u<<d;
    if(tag=="SHORES"){
        s.port=clear==127?0:-1;s.reply=0;s.marks={clear,clear};
    }else{
        if(!(in>>s.port>>s.reply>>s.marks[0]>>s.marks[1])||
           s.reply<0||s.reply>5||(s.marks[0]|s.marks[1])&~clear)return false;
        if(clear==127){if(s.port<0||s.port>=bays)return false;}
        else if(s.port!=-1||s.reply!=0)return false;
    }
    return true;
}
}
