#include "game.h"
#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>

namespace sf::tram {
namespace {
#include "stations.inc"
std::string t(const Game&g,const char* zh,const char* en){return city::tr(g,zh,en);}
std::string w(const Game&g,city::Words phrase){return phrase.get(g.language);}
constexpr unsigned flag(int id){return 1u<<id;}
int nextLit(const Album& album,int start,int d){
    for(int k=1;k<=stops;k++){
        int other=(start+d*k+stops)%stops;
        if(lit(album,other))return other;
    }
    return start;
}
void shut(Game& g){
    g.tramRide.page=Page::Closed;g.attackBuffer=g.jumpBuffer=0;
    g.sound(11,.43f);g.player.invuln=std::max(g.player.invuln,.3f);
}
void pin(Game&g,int material){
    if(material<0)return;
    g.kit.pin=material;pack::locate(g);
    shut(g);
    auto text=t(g,"追踪  ","Tracking  ")+pack::name(g,pack::Group::Goods,material);
    g.notify(text,2.4f);
}
void table(Game&g){
    auto& a=g.tramRide;
    a.page=Page::Timetable;a.last=-1;a.target=nextLit(g.save.album,a.stop,1);
    a.note=0;
}
void travel(Game&g){
    auto& u=g.tramRide;
    if(u.target==u.stop||!lit(g.save.album,u.target))return;
    auto& station=at(u.target);
    float x=station.col*Tile+8,y=station.row*Tile;
    // Both stops must already be open, so this cannot skip a guardian.
    shut(g);g.spirit=false;g.enterRoom(0,x,y);g.player.grounded=true;
    g.burst(x,y-20,station.ticket.color,34);g.sound(4);g.flash=.24f;
    g.notify(t(g,"到站    ","Arrived    ")+w(g,station.name),3);
    g.writeSave();
}
void restore(Game&g){
    auto& u=g.tramRide;auto& album=g.save.album;
    if(lit(album,u.stop)){table(g);return;}
    if(album.found[u.stop]!=7)return;
    if(int id=missing(g,u.stop);id>=0){pin(g,id);return;}
    const auto& fix=at(u.stop);
    for(auto c:fix.cost)g.save.bag.stock[c.id]-=c.amount;
    album.lit|=flag(u.stop);
    if(album.worn<0)changeTicket(g,u.stop);
    g.sound(7,.8f);g.burst(g.player.x,g.player.y-12,fix.ticket.color,27);
    g.announceQuest(t(g,"末班车    修复车站  ","Last tram   Stations  ")+std::to_string(restored(album))+" / 7");
    if(restored(album)==stops&&!album.ending){u.page=Page::Depart;u.target=0;}
    else{table(g);u.note=5;}
    g.writeSave();
}
}
const Station& at(int id){return stations[std::clamp(id,0,stops-1)];}
bool lit(const Album& a,int id){return id>=0&&id<stops&&(a.lit&flag(id));}
int restored(const Album& a){
    int n=0;for(int i=0;i<stops;i++)n+=lit(a,i);return n;
}
int subject(int stop,int cell){
    for(int i=0;i<3;i++)if(at(stop).lost[i].square==cell)return i;
    return -1;
}
int missing(const Game&g,int id){
    for(auto c:at(id).cost)if(g.save.bag.stock[c.id]<c.amount)return c.id;
    return -1;
}
void place(Room& room){
    for(int i=0;i<stops;i++){
        const auto& s=at(i);
        Object o;
        o.x=s.col*Tile+8;o.y=s.row*Tile;o.kind=ObjectKind::Tram;o.id=i;o.label=s.name.en;
        room.objects.push_back(o);
    }
}
std::string prompt(const Game&g,int i){
    return (lit(g.save.album,i)?t(g,"乘车  ","Ride  "):t(g,"旧照片  ","Old photo  "))+w(g,at(i).name);
}
QuestView quest(const Game&g){
    QuestView q;q.id=11;
    auto& a=g.save.album;
    int done=restored(a);
    q.title=t(g,"末班车","THE LAST TRAM");
    q.reward=t(g,"七种车票能力和往来各区的夜车","Seven ticket powers and night travel");
    q.state=a.ending?QuestState::Completed:QuestState::Active;
    if(a.ending){
        q.objective=a.ending==1?t(g,"沿途的灯又亮了。末班车开始接活人回家。","The last tram now carries the living home."):
              t(g,"槐枝把车留给没能抵达的人。夜深时，空座位上有了脚印。","Hazel kept the tram for the missing. Footprints appear on the seats at night.");
        return q;
    }
    int k=0;
    float best=1e9f;
    for(int i=0;i<stops;i++){
        if(done<stops&&lit(a,i))continue;
        float distance=std::abs(g.player.x-(at(i).col*Tile+8));
        if(a.seen&flag(i))distance-=10000;
        if(distance<best){k=i;best=distance;}
    }
    q.targetRoom=0;q.targetX=at(k).col*Tile+8;q.targetY=at(k).row*Tile;
    q.objective=t(g,"修复  ","Restored  ")+std::to_string(done)+" / 7    "+w(g,at(k).place)+"\n";
    if(done==stops)q.objective+=t(g,"在任意一站打开时刻表，替槐枝决定终点。","Choose Hazel's last stop at any station.");
    else if(a.found[k]!=7)q.objective+=t(g,"查看楼上的旧照。用 Q 对照两界，找出变化的三件物品。","Inspect the photograph upstairs. Compare both worlds with Q. Find three changes.");
    else{
        q.objective+=t(g,"修站需要  ","Bring  ");
        for(auto c:at(k).cost)q.objective+=pack::name(g,pack::Group::Goods,c.id)+" x"+std::to_string(c.amount)+"  ";
    }
    return q;
}
void open(Game&g,int stop){
    if(stop<0||stop>=stops||g.roomId!=0)return;
    auto& a=g.save.album;auto& u=g.tramRide;
    if(!a.seen)g.announceQuest(t(g,"接下委托    末班车","New errand    The last tram"));
    bool isNew=!(a.seen&flag(stop));
    a.seen|=flag(stop);
    u.stop=stop;u.cursor=10;u.ghost=g.spirit;
    u.last=u.hint=-1;u.review=false;u.note=0;
    if(lit(a,stop))table(g);
    else u.page=a.found[stop]==7?Page::Repair:Page::Photo;
    g.jumpBuffer=g.attackBuffer=0;g.sound(11,.62f);
    if(isNew)g.writeSave();
}
bool input(Game&g,const Input&in){
    auto& u=g.tramRide;auto& a=g.save.album;
    if(u.page==Page::Closed)return false;
    u.note=std::max(0.f,u.note-g.dt);
    auto click=[&](int x,int y,int w,int h){
        return in.mousePressed&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;
    };
    auto hit=[&](int x,int y,int w,int h){
        return (in.mouseMoved||in.mousePressed)&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;
    };
    if(in.escPressed||in.rightMousePressed||click(577,31,24,26)){
        shut(g);return true;
    }
    int dx=int(in.rightPressed)-int(in.leftPressed),dy=int(in.downPressed)-int(in.upPressed);
    bool confirm=in.enterPressed||in.interactPressed;
    const auto& s=at(u.stop);
    switch(u.page){
    case Page::Photo:{
        if(in.shiftPressed||click(430,61,142,20)){
            u.ghost=!u.ghost;g.sound(4,.55f);return true;
        }
        if(in.numberPressed[0]||click(66,288,112,26)){
            u.hint=-1;
            for(int n=0;n<3;n++)if(!(a.found[u.stop]&flag(n))){u.hint=n;break;}
            u.note=2.8f;u.last=-1;g.sound(11,.5f);return true;
        }
        int cell=u.cursor;
        int c=(cell%columns+dx+columns)%columns,j=(cell/columns+dy+rows)%rows;
        u.cursor=c+columns*j;
        if(hit(68,86,504,156)){
            u.cursor=(in.mouseX-68)/72+columns*((in.mouseY-86)/52);
            confirm|=in.mousePressed;
        }
        if(a.found[u.stop]==7&&(confirm||click(439,288,133,26))){
            u.page=Page::Repair;g.sound(11,.5f);return true;
        }
        if(!confirm&&!click(439,288,133,26))return true;
        int piece=subject(u.stop,u.cursor);u.last=piece;u.note=1.65f;
        if(piece<0){u.last=-2;g.sound(2,.25f);return true;}
        if(a.found[u.stop]&flag(piece))return true;
        a.found[u.stop]|=flag(piece);u.hint=-1;g.sound(8,.55f);
        g.writeSave();return true;
    }
    case Page::Repair:
        if(in.shiftPressed||click(62,283,120,26)){
            u.page=Page::Photo;u.note=0;u.hint=-1;u.last=-1;return true;
        }
        if(!lit(a,u.stop)){
            for(int j=0;j<2;j++)if(click(337,217+23*j,233,21)){
                pin(g,s.cost[j].id);return true;
            }
            if(in.harvestPressed){pin(g,missing(g,u.stop));return true;}
        }
        if(confirm||click(355,283,215,26))restore(g);
        return true;
    case Page::Timetable:
        if(in.shiftPressed||click(64,286,120,26)){
            u.page=Page::Photo;u.last=-1;u.hint=-1;u.note=0;u.review=true;return true;
        }
        if(restored(a)==stops&&(in.questPressed||click(197,286,125,26))){
            u.page=a.ending?Page::Home:Page::Depart;u.target=0;return true;
        }
        if(dx||dy){u.target=nextLit(a,u.target,(dx?dx:dy)>0?1:-1);u.note=0;g.sound(11,.47f);}
        for(int j=0;j<stops;j++)if(click(68+72*j,176,65,62)){
            if(lit(a,j)){u.target=j;u.note=0;g.sound(11,.45f);}
            else{u.note=2;u.last=j;}
            return true;
        }
        if(confirm||click(364,286,206,26)){
            if(u.stop==u.target)shut(g);else travel(g);
        }
        return true;
    case Page::Depart:
        if(dx||dy)u.target^=1;
        for(int i=0;i<2;i++)if(hit(73+i*257,276,234,26)){
            u.target=i;if(in.mousePressed)confirm=true;
        }
        if(confirm){
            a.ending=1+u.target;u.page=Page::Home;g.sound(8);
            g.announceQuest(t(g,"末班车    七盏灯已亮","Last tram    All seven lamps are lit"));
            g.writeSave();
        }
        return true;
    case Page::Home:
        if(confirm||click(192,282,256,25))table(g);
        return true;
    default:return false;
    }
}
void tick(Game&g){
    auto& u=g.tramRide;
    u.cooldown=std::max(0.f,u.cooldown-g.dt);
    u.freeCast=std::max(0.f,u.freeCast-g.dt);
    if(g.player.grounded)u.airJump=false;
}
void changeTicket(Game&g,int n){
    if(!lit(g.save.album,n))return;
    g.save.album.worn=n;
    g.tramRide.rhythm=0;g.tramRide.airJump=false;g.tramRide.freeCast=0;
}
void shift(Game&g){
    auto& u=g.tramRide;
    switch(g.save.album.worn){
    case 2:
        if(u.cooldown<=0){g.kit.ward=std::max(1.f,g.kit.ward);u.cooldown=6;}
        break;
    case 5:
        if(u.cooldown<=0){u.freeCast=5;u.cooldown=9;g.burst(g.player.x,g.player.y-14,0xff88b0,12);}
        break;
    case 6:
        u.airJump=!g.player.grounded;
        g.kit.speed=std::max(3.f,g.kit.speed);break;
    }
}
void dash(Game&g){
    if(g.save.album.worn!=1)return;
    auto& p=g.player;
    g.burst(p.x,p.y-11,0xffb559,13);
    for(auto& e:g.enemies)if(!e.dead&&std::hypot(e.x-p.x,e.y-p.y)<76)g.damageEnemy(e,16,1);
}
void swing(Game&g){
    if(g.save.album.worn!=3)return;
    if(++g.tramRide.rhythm<3)return;
    g.tramRide.rhythm=0;
    auto& p=g.player;
    g.projectiles.push_back({p.x,p.y-24,p.facing*115.f,-67.f,2.8f,4,27,false,4});
    g.burst(p.x,p.y-22,0xc991f5,9);g.sound(4,.39f);
}
void write(std::ostream& o,const Album& a){
    o<<"TRAM "<<a.seen<<' '<<a.lit<<' '<<a.worn<<' '<<a.ending;
    for(unsigned k:a.found)o<<' '<<k;
    o<<'\n';
}
bool read(std::istream& in,Album& a){
    std::string tag;
    if(!(in>>tag>>a.seen>>a.lit>>a.worn>>a.ending)||tag!="TRAM"||a.seen>=flag(stops)||
        (a.lit&~a.seen)||a.worn< -1||a.worn>=stops||(a.worn>=0&&!lit(a,a.worn))||
        a.ending<0||a.ending>2||(a.ending&&restored(a)!=stops))return false;
    for(int k=0;k<stops;k++){
        unsigned& f=a.found[k];
        if(!(in>>f)||f>7||(f&&!(a.seen&flag(k)))||(f!=7&&lit(a,k)))return false;
    }
    return true;
}
} // namespace sf::tram
