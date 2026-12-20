#include "game.h"
#include "liquids.h"
#include <algorithm>
#include <cmath>

namespace sf::relay {
namespace {
constexpr Tread plates[count][2]={
    {{66,base,false},{76,base-3,true}},
    {{65,base-3,true},{73,base+3,false}},
    {{66,base-3,false},{77,base,true}}
};
constexpr Basin well{first(1)+68,first(1)+78,base,base+3};
constexpr float interval=1.f/30;
using city::tr;
int ceiling(int route,int col){
    const int distances[]={72,68,75};
    return std::clamp(base-10+std::abs(col-distances[route])/6+
        int(1.8f*std::sin(col*.56f+route)),base-10,base-8);
}
void gate(Room& m,int route,bool open){
    for(int j=wall;j<wall+2;j++)for(int y=ceiling(route,j);y<base;y++)
        m.tiles[y*m.w+first(route)+j]=open?TileKind::Air:TileKind::Stone;
}
void stamp(Track& s,const Player& p){
    s.trace[s.head]={p.x,p.y,p.facing};
    s.head=(s.head+1)%frames;s.size=std::min(s.size+1,frames);
}
void lift(Game&g,int id){
    auto& b=g.save.bell;
    if(unlocked(g,id))return;
    b.passages|=1<<id;
    gate(g.rooms[0],id,true);
    if(id==1)fillBasin(g.rooms[0],well,well.bed);
    g.save.shards+=25;
    g.player.energy=g.player.maxEnergy;
    g.echoTrack.held=-1;g.echoTrack.n=0;g.echoTrack.opening=1;
    auto rng=g.rng;g.burst(float(center(id,wall)),base*Tile-24,0x89e9c9,22);g.rng=rng;
    g.announceQuest(title(g,id)+tr(g,"   东门已开    +25","   East gate open    +25"));
    g.notify(id==0?tr(g,"「谁来替你踩？」师傅指了指发条。「你自己。晚一步的你。」","‘Who takes the other tread?’ The master points to the spring. ‘You. One step later.’"):
             id==1?tr(g,"水位降下去，铜管上的磨痕露了出来。有人在这里转接过唱堂的线路。","The waterline falls. Tool marks on a buried pipe. Someone patched in the choir here."):
             tr(g,"你学会了让代行偶松手。在对手蓄力模仿你时换界，它会短暂停住。","Now you can release the arm. Shift while a foe prepares to copy you to make it hesitate."),6);
    g.sound(22,.68f);g.progressDirty=true;
}
}
Tread pad(int i,int k){return plates[std::clamp(i,0,count-1)][std::clamp(k,0,1)];}
bool unlocked(const Game&g,int i){return i>=0&&i<count&&(g.save.bell.passages&(1<<i));}
bool fixture(int tx,int ty){
    if(tx<0||tx>=first(count)||ty<base-10||ty>base+3)return false;
    int i=tx/160,col=tx-first(i);
    if(i==1&&col>=68&&col<=78&&ty>=base)return true;
    return col>=58&&col<=88&&ty>=ceiling(i,col)&&ty<=base;
}
void build(Room& m){
    for(int i=0;i<count;i++){
        int start=first(i);
        auto tile=[&](int col,int row)->TileKind&{return m.tiles[row*m.w+start+col];};
        // Join neighbouring workshops only on the three stretches which
        // have no guardian gate. The upper surface and each fall lane stay put.
        for(int u=58;u<=88;u++){
            for(int y=ceiling(i,u);y<base;y++)tile(u,y)=TileKind::Air;
            if(u>=59&&u<=85)tile(u,base)=TileKind::Stone;
            else if(tile(u,base)==TileKind::Air)tile(u,base)=TileKind::Platform;
        }
        // Join both landing shelves without filling the central fall lanes.
        for(int u:{56,57,89,90,91}){
            for(int y=base-3;y<base;y++)if(tile(u,y)==TileKind::Stone)tile(u,y)=TileKind::Air;
            tile(u,base)=TileKind::Platform;
        }
        for(auto a:plates[i])if(a.row<base)
            for(int j=-1;j<=1;j++)tile(a.col+j,a.row)=a.shade?TileKind::Spirit:TileKind::Material;
        gate(m,i,false);
        for(int x:{mark,87}){
            Object o;o.kind=ObjectKind::Relay;o.id=i;o.x=float(center(i,x));o.y=base*Tile;
            m.objects.push_back(o);
        }
    }
    for(int j=well.left;j<=well.right;j++)for(int y=well.surface;y<=well.bed;y++)
        m.tiles[y*m.w+j]=(j==well.left||j==well.right||y==well.bed)?TileKind::Stone:TileKind::Air;
    fillBasin(m,well,well.surface);
}
void restore(Game& g){
    if(g.rooms.empty())return;
    for(int i=0;i<count;i++)gate(g.rooms[0],i,unlocked(g,i));
    fillBasin(g.rooms[0],well,unlocked(g,1)?well.bed:well.surface);
}
void clear(Game& g){
    auto& s=g.echoTrack;
    if(s.id==-1)return;
    if(s.dry&&!unlocked(g,1))fillBasin(g.rooms[0],well,well.surface);
    s={};
}
int vicinity(float x,float y){
    if(y<(base-9)*Tile+2||y>(base+4)*Tile)return -1;
    for(int i=0;i<count;i++)
        if(x>=center(i,57)-8&&x<center(i,89)+8)return i;
    return -1;
}
int onPad(const Game&g,int route){
    if(route<0||route>=count||!g.player.grounded||g.roomId)return -1;
    for(int k=0;k<2;k++){
        auto a=plates[route][k];
        if(g.spirit==a.shade&&std::abs(g.player.x-center(route,a.col))<22&&
            std::abs(g.player.y-a.row*Tile)<2.1f)return k;
    }
    return -1;
}
bool landed(const Track& s){return s.held>=0&&s.n>0&&s.age>=(s.n-1)*interval;}
Frame position(const Track& s){
    if(!s.n)return {};
    int j=std::clamp(int(s.age/interval),0,s.n-1),k=std::min(s.n-1,j+1);
    float t=std::clamp(s.age/interval-j,0.f,1.f);
    auto a=s.play[j],b=s.play[k];
    return {a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t,a.dir};
}
// Called only for an accepted physical shift. Viewing blueprints, being
// blocked by a wall or pressing Q in a catalogue cannot record movement.
void shift(Game&g){
    if(g.roomId)return;
    auto& s=g.echoTrack;
    int id=vicinity(g.player.x,g.player.y);
    if(id<0||unlocked(g,id))return;
    if(id!=s.id){clear(g);s.id=id;}
    int k=onPad(g,id);
    if(s.loaded&&id==2&&k<0&&g.player.grounded&&
        std::abs(g.player.x-center(2,72))<27&&std::abs(g.player.y-base*Tile)<3){
        lift(g,2);return;
    }
    s.held=k;s.age=0;s.n=0;
    if(k>=0){
        stamp(s,g.player);
        for(int j=0;j<s.size;j++)s.play[j]=s.trace[(s.head+frames-s.size+j)%frames];
        s.n=s.size;g.sound(17,.34f);
    }
    s.tick=0;s.head=s.size=0;
}
void advance(Game&g){
    if(g.roomId)return;
    int id=vicinity(g.player.x,g.player.y);
    auto& s=g.echoTrack;
    if(s.id!=id){clear(g);s.id=id;}
    if(id<0)return;
    s.opening=std::max(0.f,s.opening-g.dt);
    if(unlocked(g,id))return;
    bool waiting=s.held>=0&&!landed(s);
    s.tick+=g.dt;s.age=std::min(s.age+g.dt,2.f);
    while(s.tick>=interval){s.tick-=interval;stamp(s,g.player);}
    if(waiting&&landed(s))g.sound(18,.48f);
    if(id==1){
        bool drain=landed(s)&&s.held==0;
        if(drain!=s.dry){
            s.dry=drain;fillBasin(g.rooms[0],well,drain?well.bed:well.surface);g.sound(6,.45f);
        }
        if(!s.dry)return;
    }
    int k=onPad(g,id);
    if(!landed(s)||k<0||k==s.held||s.loaded)return;
    if(id!=2){lift(g,id);return;}
    s.loaded=true;
    g.sound(21,.53f);
    g.notify(tr(g,"两臂都已上弦。站上中间的白瓷，换界让它们一起松开。","Both arms wound. Shift on the white tile between them to release both."),6);
}

std::string title(const Game&g,int id){
    if(id==0)return tr(g,"双人闸 · 传动室","Twin lock / Drive");
    if(id==1)return tr(g,"双人闸 · 退水井","Twin lock / Sump");
    return tr(g,"双人闸 · 止动轮","Twin lock / Stop wheel");
}
std::string cue(const Game&g){
    const auto& s=g.echoTrack;
    int i=s.id;
    if(g.roomId||i<0||unlocked(g,i)||g.player.y<(base-7)*Tile)return {};
    if(g.player.x>center(i,wall))
        return tr(g,"门栓在西面，顺着地面回到上一片工坊。","West latch. Reach the previous workshop from the surface.");
    int k=onPad(g,i);
    if(s.loaded){
        if(std::abs(g.player.x-center(2,72))<27&&g.player.grounded&&std::abs(g.player.y-base*Tile)<3)
            return tr(g,"[Q]  松开两臂","[Q]  Release both arms");
        return tr(g,"两臂已上弦   /   到白瓷上换界","Arms wound   /   Shift on the white porcelain");
    }
    if(s.held>=0){
        if(!landed(s))return tr(g,"代行偶正在重走你的脚步","The clockwork is retracing your steps");
        if(i==1&&!s.dry)return tr(g,"先在灵界的高处压住退水阀","Hold the upper valve in Spirit first");
        if(i==1)return tr(g,"退水阀已压住   /   到井底踩铜板","Valve held   /   Step on the brass tread below");
        if(s.held==1)return tr(g,"东臂已压住   /   踩下西边的踏板","East arm held   /   Step on the west tread");
        return tr(g,"西臂已压住   /   踩下东边的踏板","West arm held   /   Step on the east tread");
    }
    if(k>=0&&(i!=1||!k))return tr(g,"[Q]  换界，留下代行偶","[Q]  Shift to leave the clockwork behind");
    if(i==1)return tr(g,"退水阀在灵界高处   /   踩住它再换界","Spirit valve above   /   Step on it, then shift");
    return tr(g,"一界一块踏板   /   踩住一块再换界","One tread in each world   /   Stand on one, then shift");
}
void read(Game&g,int i){
    auto note=unlocked(g,i)
        ?(i==0?tr(g,"检修簿上有两种笔迹。学徒写「今天我一个人修好了闸」。师傅补了一句「明天还是叫上我」。",
                   "Two hands in the log. ‘Fixed the lock alone today.’ Below, the master adds, ‘Ask me along tomorrow anyway.’")
          :i==1?tr(g,"通到唱堂的管子刚够窄，塞得进一根传声线。线头裹着铸魂师惯用的蜡布。",
                    "The tube to the choir fits one voice wire. Waxed cloth on its tip. A soulwright’s knot.")
          :tr(g,"轮缘刻着一行小字。「别让它一直拽着。教它怎么停，才许装进塔里。」",
              "Cut into the rim. ‘It mustn’t keep pulling. Teach it to stop before it goes in the tower.’"))
        :(g.player.x>center(i,wall)?cue(g):
          i==0?tr(g,"代行偶只记得你刚才的几步。踩住踏板再换界，它会走到那里替你等。你去踩另一块。",
                   "It remembers your last few steps. Shift on one tread. The clockwork will wait there while you reach the other.")
          :i==1?tr(g,"井底的铜板锈死了，得退干净水。先在灵界跳上左边的阀，再换界把代行偶留在上面。",
                   "The lower tread jams under water. Jump to the west valve in Spirit and shift to leave the clockwork on it.")
          :tr(g,"西臂接铜，东臂接魂。先让两臂同时压下去。最后，站到白瓷上换界，让它学会松手。",
              "Brass to the west. Spirit to the east. Wind both arms together, then shift on porcelain to teach it to let go."));
    g.notify(note,7);g.sound(17,.5f);
}
}
