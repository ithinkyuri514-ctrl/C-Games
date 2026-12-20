#include "game.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace sf::cage {
namespace {
using city::tr;
using city::Words;
struct Post{int col,row;};
constexpr Post post[posts]={{14,22},{145,28},{164,22},{305,28},{332,22},{405,28},{486,28}};
// The service house has three independent runs. Each cell is a real wheel or
// landing. +n and -n belong to opposite throws of one double-ended lever.
// No one-way arcs: it must be possible to bring a half-full cart back out.
constexpr Cut routes[trips]={
    {{3,13},{-1,-1,-1},
     {{7,8},{8,9},{9,2},{2,3},{9,10},{10,17},{17,18},{18,19},{19,12},{12,13}}},
    {{4,20},{17,5,-1},
     {{7,8},{8,15},{15,16},{16,17,-1},{17,10,1},{10,3},{3,4},{4,5},{5,6,-2},{6,13},
      {10,11,2},{11,12},{12,19},{19,20},{19,18}}},
    {{6,20},{8,17,1},
     {{7,8},{8,9,-1},{9,10},{10,3},{3,2},{2,1},{3,4,2},{4,5},{5,6},
      {8,15,1},{15,16},{16,17},{17,18,-2},{18,19},{19,20,3},
      {10,11,-3},{11,12},{12,13},{12,5,2},{12,19,-2}}}
};
constexpr int delta[]={-7,1,7,-1};
constexpr Step order[]={Use,Up,Right,Down,Left};
int notch(const Cut& m,int dest){
    for(int j=0;j<3;j++)if(m.levers[j]==dest)return j;
    return -1;
}
void leave(Game& g){
    g.investigation={};g.player.invuln=std::max(.75f,g.player.invuln);
    g.jumpBuffer=g.attackBuffer=0;
}
void home(Game& g){
    auto& s=g.investigation;
    auto& b=g.save.bell;
    if(b.sortie!=s.item+1||!ready(g))return;
    b.sortie++;b.cart=dock;
    g.applyTraits();g.player.hp=std::min(g.player.hp+22,g.player.maxHp);
    s.group=arrival;s.sequence=0;s.age=0;s.help=false;s.mark=0;
    g.sound(23,.72f);
    g.announceQuest(tr(g,"抵达旅店   ","At the inn   ")+std::to_string(delivered(g))+
        tr(g," / 6   生命上限 +4"," / 6   Max HP +4"));
    g.writeSave();
}
bool hit(const Input& i,int x,int y,int width,int height){
    return i.mousePressed&&i.mouseX>=x&&i.mouseX<x+width&&i.mouseY>=y&&i.mouseY<y+height;
}
}
const Cut& map(int id){return routes[std::clamp(id,0,trips-1)];}
int lever(int id,int pos){return notch(map(id),pos);}
int pickup(int id,Cart c){
    auto& m=map(id);
    for(int j=0;j<2;j++)if(!(c.onboard&(1<<j))&&m.crew[j]==c.pos)return j;
    return -1;
}
bool Cart::connected(Rail r)const{
    return !r.gate||bool(points&(1<<(std::abs(r.gate)-1)))==(r.gate>0);
}
bool move(int id,Cart& c,Step step){
    if(step==Stop||id<0||id>=trips)return false;
    if(step==Use){
        int p=pickup(id,c),l=lever(id,c.pos);
        if(p>=0)c.onboard|=1<<p;
        else if(l>=0)c.points^=1<<l;
        else return false;
        return true;
    }
    int next=c.pos+delta[step];
    for(Rail r:routes[id].links){
        if(r.a==r.b)break;
        if(c.connected(r)&&((r.a==c.pos&&r.b==next)||(r.b==c.pos&&r.a==next))){
            c.pos=next;return true;
        }
    }
    return false;
}
// Search only on a hint request or while validating a save. The cart can stop
// after any action, including on the far side of an already-thrown switch.
namespace {
struct Solution {
    std::array<bool,states> seen{};
    Step first=Stop;
    Solution(int id,Cart initial,bool findDock){
        std::array<int,states> q{};
        std::array<Step,states> start{};
        int head=0,end=1;
        q[0]=initial.code();seen[q[0]]=true;
        while(head<end){
            int k=q[head++];auto c=Cart::from(k);
            if(findDock&&c.pos==dock&&c.onboard==3){
                first=head==1?Use:start[k];return;
            }
            for(auto op:order){
                auto n=c;if(!move(id,n,op))continue;
                int j=n.code();if(seen[j])continue;
                q[end++]=j;seen[j]=true;start[j]=head==1?op:start[k];
            }
        }
    }
};
}
Step guide(int id,Cart c){return Solution(id,c,true).first;}
bool valid(int trip,int code){
    if(trip<0||trip>trips+1||code<0||code>=states)return false;
    if(trip==0||trip==trips+1)return code==dock;
    static const Solution possible[]={{0,{},false},{1,{},false},{2,{},false}};
    return possible[trip-1].seen[code];
}
int delivered(const Game& g){return 2*std::clamp(g.save.bell.sortie-1,0,trips);}
bool ready(const Game&g){
    int n=delivered(g)/2;
    return n<trips&&(n==0||g.save.bosses[n-1]);
}
void place(Room& m){
    if(m.id!=0)return;
    for(int k=0;k<posts;k++){
        Object o;o.kind=ObjectKind::Receiver;o.id=k;
        o.x=float(post[k].col*Tile+8);o.y=float(post[k].row*Tile);m.objects.push_back(o);
    }
}
QuestView quest(const Game&g){
    QuestView q;q.id=watch;q.targetRoom=0;q.realm=1;
    int n=delivered(g);
    q.title=tr(g,"六盏灯","Six lamps");
    q.state=n==6?QuestState::Completed:QuestState::Active;
    q.reward=tr(g,"每趟增加 4 点生命上限","Four max HP per trip");
    q.objective=std::to_string(n)+" / 6   ";
    int x=post[0].col*Tile+8,y=post[0].row*Tile;
    if(n==6)q.objective+=tr(g,"六名修闸工都上了岸。绿漆听筒里传来一阵笑声。","All six are back. Laughter comes through the green receiver.");
    else if(ready(g)){
        q.objective+=tr(g,"物质界的绿漆听筒接着二号闸。沿轨道把两人接上吊笼，再送回左侧白灯。","Use any green receiver in Matter. Board both workers, then return to the white lamp on the left.");
        for(auto p:post)if(!g.roomId&&std::abs(g.player.x-x)>std::abs(g.player.x-p.col*Tile-8)){
            x=p.col*Tile+8;y=p.row*Tile;
        }
    }else{
        q.objective+=n==2?tr(g,"在灰烬回廊击败烬甲守卫，松开第二段绞索。再接通绿漆听筒。","Defeat the Warden in Ashen Cloister to free the second cable, then use a green receiver."):
            tr(g,"在帷幕教堂击败合唱团，让穗听得见换轨铃。然后接通绿漆听筒。","Silence the Choir at Veil Cathedral so Sui can hear the points. Return to a green receiver.");
        for(auto& e:g.rooms[0].spawns)if(e.kind==9+n/2){x=int(e.x);y=int(e.y);break;}
        q.realm=0;
    }
    q.targetX=float(x);q.targetY=float(y);return q;
}
void use(Game& g,int id){
    if(g.roomId||id<0||id>=posts)return;
    if(g.spirit){
        g.notify(tr(g,"旧漆下面刻着「吊笼限乘两人」。管口没有气流。换回物质界，才能接通今夜的检修线。",
                      "Under the old paint, ‘Two riders only.’ No breath. Shift to Matter to reach tonight's service crew."),5);
        return;
    }
    auto& s=g.investigation;s={};s.page=bell::Page::Rescue;
    auto& book=g.save.bell;
    s.item=std::min(trips-1,delivered(g)/2);
    s.group=delivered(g)==6?complete:!ready(g)?blocked:book.cart==dock?briefing:control;
    s.scene=id;s.cursor=Cart::from(book.cart).pos;
    g.sound(book.sortie?18:23,.6f);
}
void input(Game&g,const Input&in){
    auto& s=g.investigation;auto& b=g.save.bell;
    if(g.spirit||in.escPressed||in.rightMousePressed||hit(in,593,6,38,29)){
        leave(g);return;
    }
    bool act=in.enterPressed||in.interactPressed;
    if(s.group!=control){
        if(!act&&!hit(in,424,310,191,37))return;
        if(s.group==blocked||s.group==complete){leave(g);return;}
        if(s.group==arrival){
            if(s.sequence==0){++s.sequence;s.age=0;g.sound(21,.4f);return;}
            if(ready(g)){use(g,s.scene);return;}
            leave(g);return;
        }
        if(!s.sequence){s.sequence=1;s.age=0;g.sound(21,.41f);return;}
        if(!b.sortie){
            b.sortie=1;b.cart=dock;
            g.announceQuest(tr(g,"已接取   六盏灯   /   V 任务","Accepted   Six lamps   /   V Quests"));
            g.writeSave();
        }
        s.group=control;s.cursor=Cart::from(b.cart).pos;s.sequence=0;s.age=0;
        g.sound(19,.52f);return;
    }
    if(!ready(g)||b.sortie!=s.item+1){leave(g);return;}
    auto c=Cart::from(b.cart);
    if(in.healPressed||hit(in,14,314,102,33)){
        s.help=!s.help;if(s.help)s.answer=int(guide(s.item,c));s.mark=0;g.sound(11,.5f);return;
    }
    Step op=Stop;
    if(in.leftPressed)op=Left;
    if(in.rightPressed)op=Right;
    if(in.upPressed)op=Up;
    if(in.downPressed)op=Down;
    for(int p=0;p<21;p++)if(hit(in,u(p)-27,v(p)-25,54,50)){
        for(int dir=0;dir<4;dir++)if(c.pos+delta[dir]==p)op=Step(dir);
        if(c.pos==p)act=true;
    }
    if(act||hit(in,437,314,190,33))op=Use;
    if(op==Stop)return;
    s.mark=0;
    if(op==Use&&c.pos==dock&&c.onboard==3){home(g);return;}
    int before=c.pos,passengers=c.onboard;
    if(!move(s.item,c,op)){
        s.mark=1.8f;s.attempts++;g.sound(6,.4f);return;
    }
    s.cursor=before;s.pulse=.18f;s.age=0;
    if(s.help)s.answer=int(guide(s.item,c));
    b.cart=c.code();
    if(c.onboard!=passengers){s.sequence=c.onboard;g.sound(18,.65f);}
    else {s.sequence=0;g.sound(op==Use?16:19,.39f);}
    g.writeSave();
}
#include "cage_lines.inc"
}
