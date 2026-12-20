#include "game.h"
#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>

namespace sf::wake {
namespace {
constexpr Story stories[]={
#include "obituaries.inc"
};
static_assert(std::size(stories)==count);
using O=ObjectKind;
using P=Page;
std::string w(const Game&g,Words x){return x.get(g.language);}
std::string t(const Game&g,const char* a,const char* b){return city::tr(g,a,b);}
void open(Game&g,P screen,int id){
    auto& v=g.vigil;
    v.page=screen;v.line=0;v.cursor=id;v.selection=0;
    g.sound(11,.55f);g.attackBuffer=g.jumpBuffer=0;
}
void close(Game&g){
    g.vigil.page=P::None;g.sound(11,.5f);g.attackBuffer=g.jumpBuffer=0;
}
bool available(const Game&g,int id){
    auto& d=path(id);
    int area=d.from;
    if(!area)for(auto& district:g.rooms[0].districts)
        if(d.column*16>=district.x&&d.column*16<district.x+district.width)area=district.sourceRoom;
    return g.save.visited[area];
}
int next(const Game&g){
    if(active(g))return g.save.funerals.current;
    int done=victories(g.save.funerals);
    for(int i=0;i<count;i++)if(!(done&mark(i))&&available(g,i))return i;
    for(int i=0;i<count;i++)if(!(done&mark(i)))return i;
    return 7;
}
void arrival(Game&g){
    g.player.invuln=1.6f;g.worldCooldown=.16f;
    g.attackBuffer=g.jumpBuffer=g.coyote=g.shake=0;
    g.questNoticeTime=g.messageTime=0;
    g.vigil.shield=0;g.vigil.display=0;g.vigil.braced=false;g.vigil.contact=g.vigil.chime=0;
    g.sound(4,.65f);g.writeSave();
}
}
#include "concord.inc"
#include "supper.inc"
#include "thresholds.inc"
const Story& tale(int i){return stories[std::clamp(i,0,count-1)];}
int victories(const Memorial& m){
    int mask=0;
    for(int i=0;i<count;i++)if(m.fallen[i]&rulerBit)mask|=mark(i);
    return mask;
}
int wins(const Memorial&m){
    int n=0;for(int a=victories(m);a;a&=a-1)++n;
    return n;
}
bool dead(const Game&g,const Spawn&s){
    int index=s.id-firstFoe;
    auto& m=g.save.funerals;
    return index>=0&&index<slots&&(m.fallen[m.current]&mark(index));
}
void write(std::ostream& out,const Memorial& m){
    out<<"NAMES "<<m.inside<<' '<<m.current<<' '<<m.seen<<' '<<m.spoken<<' '
       <<m.found<<' '<<m.solved<<' '<<m.rest<<' '<<m.farewell<<' '<<m.equipped<<' '<<m.decision;
    for(auto k:m.fallen)out<<' '<<k;
    out<<'\n'<<"VEIL "<<m.heard<<' '<<m.relayed<<'\n'<<"OATHS "<<m.witnessed<<' '<<m.verified<<'\n'
       <<"PAIRS "<<m.paired<<'\n'
       <<"TABLE "<<m.voices<<' '<<m.answers<<' '<<m.cooked<<' '<<m.meal<<' '<<m.toasts<<' '<<m.dined<<'\n'
       <<"LOCKS "<<m.crossings[0]<<' '<<m.crossings[1]<<' '<<m.crossings[2]<<'\n'
       <<"STALL "<<m.stubs<<' '<<m.repaired<<' '<<m.returned<<'\n';
}
bool read(std::istream& in,Memorial&m){
    std::string tag;
    if(!(in>>tag>>m.inside>>m.current>>m.seen>>m.spoken>>m.found>>m.solved
        >>m.rest>>m.farewell>>m.equipped>>m.decision)||tag!="NAMES"||
        m.current<0||m.current>=count||m.equipped< -1||m.equipped>=count||
        m.seen<0||m.seen>=256||(m.inside&&!(m.seen&mark(m.current)))||
        m.decision<0||m.decision>2)return false;
    for(int i=0;i<count;i++){
        int& a=m.fallen[i];
        if(!(in>>a)||(a&~(rulerBit|4095))||(a&&!(m.seen&mark(i)))||
           ((a&rulerBit)&&(a&sentries)!=sentries))return false;
    }
    in>>std::ws;
    if(!in.eof()&&(!(in>>tag>>m.heard>>m.relayed)||tag!="VEIL"||
        m.heard<0||m.heard>=256||(m.relayed&~m.heard)))return false;
    if(!in.eof())in>>std::ws;
    if(!in.eof()&&(!(in>>tag>>m.witnessed>>m.verified)||tag!="OATHS"||
        m.witnessed<0||m.witnessed>=(1<<city::districtCount)||(m.verified&~m.witnessed)))return false;
    m.paired=0;
    if(!in.eof())in>>std::ws;
    if(!in.eof()&&(!(in>>tag>>m.paired)||tag!="PAIRS"||m.paired<0||m.paired>=65536))return false;
    for(int i=0;i<count;i++){
        if(finished(m,i)>job(i).steps||(finished(m,i)&&!(m.found&mark(i))))return false;
    }
    m.voices=m.answers=m.cooked=m.toasts=0;m.meal=-1;m.dined=false;
    if(!in.eof())in>>std::ws;
    if(!in.eof()&&(!(in>>tag>>m.voices>>m.answers>>m.cooked>>m.meal>>m.toasts>>m.dined)||tag!="TABLE"||
        (m.toasts&~m.answers)||(!m.dined&&(m.cooked||m.voices))||
        m.voices<0||m.voices>=(1<<seatCount)||(m.answers&~m.voices)||
        m.cooked<0||m.cooked>=(1<<seatCount)||m.meal< -1||m.meal>=seatCount||
        (m.meal>=0&&!(m.cooked&mark(m.meal)))))return false;
    m.crossings={};
    if(!in.eof())in>>std::ws;
    if(!in.eof()){
        if(!(in>>tag)||tag!="LOCKS")return false;
        for(int i=0;i<gateCount;i++){
            int& saved=m.crossings[i];if(!(in>>saved)||saved<0||saved>gateNodes*gateNodes)return false;
            if(saved&&(!usable(gallery(i),0,anchor(m,i,false))||!usable(gallery(i),1,anchor(m,i,true))))return false;
        }
    }
    m.stubs=m.repaired=m.returned=0;
    if(!in.eof())in>>std::ws;
    if(!in.eof()&&(!(in>>tag>>m.stubs>>m.repaired>>m.returned)||tag!="STALL"||
        m.stubs<0||m.stubs>market::full||(m.repaired&~m.stubs)||(m.returned&~m.repaired)))return false;
    int won=victories(m);
    if((m.spoken|m.found|m.solved|m.rest)&~m.seen)return false;
    return !(m.solved&~m.found)&&!(m.farewell&~won)&&
        (m.equipped<0||(won&mark(m.equipped)))&&(!m.decision||won==255);
}
void enter(Game&g,int id,bool restore){
    if(id<0||id>=count||city::isActive(g))return;
    auto& m=g.save.funerals;
    bool first=!m.seen;
    m.seen|=mark(id);m.current=id;m.inside=true;
    if(g.rooms.size()<=room){
        size_t old=g.rooms.size();
        g.rooms.resize(room+1);
        if(old<=city::roomIndex){
            g.rooms[city::roomIndex].id=city::roomIndex;
            g.rooms[city::roomIndex].playable=false;
        }
    }
    auto& r=g.rooms[room];prepare(r,id);
    r.name=w(g,tale(id).place);
    r.subtitle=t(g,"七人之名   /   下街封闸夜","Seven Names  /  Night of the Flood");
    g.spirit=false;g.mode=Mode::Playing;g.vigil.page=P::None;
    int x=restore&&(m.rest&mark(id))?rest(id)+1:8;
    g.enterRoom(room,float(x*16+8),float(road(id,x)*16));arrival(g);
    if(!restore){
        if(first)g.announceQuest(t(g,"新线索   七人之名   ·   N 查阅缝合簿","Seven Names   /   N opens the graft ledger"));
        g.save.trackedQuest=12;g.progressDirty=true;
    }
}
void revive(Game&g){
    auto& p=g.player;
    p=Player{};p.body=g.save.body;p.soul=g.save.soul;p.weapon=g.save.weapon;
    g.applyTraits();p.hp=p.maxHp;p.energy=p.maxEnergy;g.vigil=Visit{};
    enter(g,g.save.funerals.current,true);
}
void leave(Game&g,bool forward){
    auto& m=g.save.funerals;
    int i=m.current;auto& a=path(i);
    if(forward&&!(m.fallen[i]&rulerBit))return;
    m.inside=false;g.vigil.page=P::None;g.mode=Mode::Playing;g.spirit=false;
    int x=forward?a.exitColumn:a.column,y=forward?a.exitRow:a.row;
    g.enterRoom(a.from,x*16+8.f,y*16.f);arrival(g);
}
std::string prompt(const Game&g,const Object&o){
    const auto& m=g.save.funerals;int i=o.id;
    switch(Sign(o.targetRoom)){
    case Sign::Threshold:return w(g,gallery(i).name)+(unlocked(m,i)?t(g," · 再访"," / Revisit"):t(g," · 入门"," / Enter"));
    case Sign::Supper:return g.spirit?t(g,"旧席 · 听回声","Supper echoes"):t(g,"旅店饭厅","Inn dining room");
    case Sign::Entrance:return w(g,path(i).entrance)+((victories(m)&mark(i))?t(g," · 已收复"," / Cleared"):t(g," · 进入"," / Enter"));
    case Sign::Return:return t(g,"回到来路","Return to the entrance");
    case Sign::Witness:return g.spirit?w(g,tale(i).voice):t(g,"缝合旧物  ·  听灵界回声","Graft relic  /  Hear in Spirit");
    case Sign::Trace:
        if(g.spirit&&(m.found&mark(i)))return w(g,job(i).name)+t(g,"  /  回声","  /  Echo");
        return g.spirit?t(g,"遗物的轮廓  ·  回物界","An outline   /   Return to Matter"):w(g,tale(i).artifact);
    case Sign::Offering:return (m.solved&mark(i))?t(g,"护甲已破","Ward broken"):t(g,"解开机关 · 削弱守卫","Disarm the ward");
    case Sign::Hatch:return t(g,"沿竖井下行","Ride down the shaft");
    case Sign::Rope:return t(g,"乘吊索回到地面","Ride up to the road");
    case Sign::Refuge:return t(g,"点亮路炉 · 休整与复生","Light the waystation / Rest");
    case Sign::Egress:return t(g,"离开，前往东侧出口","Leave by eastern shortcut");
    case Sign::Survivor:return t(g,"触碰缝线 · 辨认名字","Read the seam");
    }
    return {};
}
std::string objective(const Game&g){
    const auto& m=g.save.funerals;
    int i=m.current;
    if(m.fallen[i]&rulerBit){
        if(victories(m)==255&&!m.decision)return t(g,"N  决定缝合簿的去向","N  Decide the ledger's fate");
        return (m.farewell&mark(i))?t(g,"穿过东侧出口","Take the east exit"):t(g,"去东边，触碰红线","Touch the red thread to the east");
    }
    int left=2-!!(m.fallen[i]&mark(9))-!!(m.fallen[i]&mark(10));
    if(left)return t(g,"击败红印护卫  ","Defeat stamped guards  ")+std::to_string(2-left)+" / 2";
    return t(g,"击败  ","Slay  ")+w(g,wild::notes(wild::ordinary+15+i).name);
}
QuestView quest(const Game&g){
    auto& m=g.save.funerals;
    int i=next(g);int n=wins(m);
    QuestView q;
    q.id=12;q.title=t(g,"七人之名","SEVEN NAMES");
    q.state=m.decision?QuestState::Completed:n==count?QuestState::Ready:QuestState::Active;
    q.reward=t(g,"取回生前的战技。N 选择，X 施放。","Inherit combat arts. N to equip, X to use.");
    if(m.decision){
        q.objective=m.decision==1?t(g,"双份底册已经交给家人。","A copy went to each family."):
                t(g,"姓名已磨去，缝合簿留在莉丝手中。","Lys kept the ledger with names rubbed out.");
        return q;
    }
    q.objective=t(g,"七名死者和最后一页   ","The seven and the blank page   ")+std::to_string(n)+" / 8\n";
    if(active(g)){
        q.objective+=objective(g);
        q.targetRoom=room;
        int x=west(i);
        if(m.fallen[i]&rulerBit)x=east(i)+((m.farewell&mark(i))?13:4);
        else{
            float dist=1.e9f;
            for(const auto& e:g.enemies){
                if(e.dead||(waiting(g)?(e.id!=firstFoe+9&&e.id!=firstFoe+10):e.kind<firstBoss))continue;
                float dx=std::abs(e.x-g.player.x);
                if(dx<dist){q.targetX=e.x;q.targetY=e.y;dist=dx;}
            }
            if(dist<1.e9f)return q;
        }
        q.targetX=float(x*16+8);q.targetY=float(road(i,x)*16);
    }else if(n==count)q.objective+=t(g,"按 N 决定缝合簿的去向。","Press N to decide who keeps the ledger.");
    else{
        q.objective+=w(g,tale(i).clue);
        q.targetRoom=path(i).from;q.targetX=float(path(i).column*16+8);q.targetY=float(path(i).row*16);
    }
    return q;
}
void interact(Game&g,const Object&o){
    auto& m=g.save.funerals;
    int i=o.id;
    if(i<0||i>=count)return;
    int bit=mark(i);
    auto type=Sign(o.targetRoom);
    if(type==Sign::Entrance){enter(g,i);return;}
    if(type==Sign::Threshold){
        if(i>=gateCount||!g.save.bosses[i])return;
        open(g,P::Threshold,i);
        auto& v=g.vigil;v.arrival=.27f;v.stride=v.repeat=0;v.gateKey=v.notice=v.gateHint=0;
        return;
    }
    if(type==Sign::Supper){
        if(!m.dined){m.dined=true;g.writeSave();}
        open(g,P::Supper,m.meal>=0?m.meal:0);
        g.vigil.notice=0;g.vigil.arrival=.26f;
        return;
    }
    if(!active(g)||i!=m.current)return;
    switch(type){
    case Sign::Return:leave(g,false);return;
    case Sign::Egress:
        if(m.fallen[i]&rulerBit)leave(g,true);
        else g.notify(objective(g),2);
        return;
    case Sign::Witness:
        if(!g.spirit){
            g.notify(t(g,"旧物连着你胸前的缝线。按 Q 进入灵界，听听它记住了谁。","A thread ties the relic to your chest. Q into Spirit to hear its owner."),3);
            return;
        }
        m.spoken|=bit;open(g,P::Conversation,i);break;
    case Sign::Trace:
        if(g.spirit&&(m.found&bit)){
            g.notify(w(g,together(m,i)?job(i).result:job(i).request),4);
            return;
        }
        if(g.spirit){
            g.notify(t(g,"手指从轮廓中穿过。按 Q 回到物质界检查它。","Your hand passes through it. Return to Matter with Q to inspect it."),2.7f);
            return;
        }
        if(!(m.found&bit)){
            m.found|=bit;g.save.shards+=13;
            pack::give(g,i%2?pack::Tea:pack::Ether,2,false);
            g.burst(o.x,o.y-13,path(i).color,19);
        }
        open(g,P::Relic,i);break;
    case Sign::Offering:
        if(m.solved&bit)open(g,P::Outcome,i);
        else if(m.found&bit)open(g,P::Riddle,i);
        else{
            g.notify(t(g,"缺一件物证。西边两口井都能下去，也可以直接向东迎战。","Evidence lies below either shaft to the west. You can also fight without it."),4);
            return;
        }
        break;
    case Sign::Refuge:
        m.rest|=bit;g.player.hp=g.player.maxHp;g.player.energy=g.player.maxEnergy;g.player.flasks=3;
        g.burst(o.x,o.y-20,path(i).color,22);g.sound(8);
        g.notify(t(g,"已在路炉落脚。阵亡后在这里醒来。","This waystation is now your local refuge."),3);
        break;
    case Sign::Survivor:
        if(!(m.fallen[i]&rulerBit)){g.notify(objective(g));return;}
        m.farewell|=bit;open(g,P::Goodbye,i);break;
    case Sign::Rope:case Sign::Hatch:{
        const bool down=type==Sign::Hatch;
        auto& p=g.player;int x=int(o.x/Tile);
        p.x=o.x;p.y=float((down?vault(i):road(i,x))*16);
        p.dashTime=p.dropTime=p.vx=p.vy=0;p.invuln=1;p.grounded=true;
        g.stairway=Stairway{};g.attackBuffer=g.jumpBuffer=0;g.nearObject=-1;
        g.sound(4);g.burst(p.x,p.y-10,path(i).color,14);
        g.cameraY=std::clamp(p.y-330,0.f,float(g.room().h*Tile-ScreenH));
        return;
    }
    default:return;
    }
    g.writeSave();
}
bool menu(Game&g,const Input&in){
    if(g.mode!=Mode::Playing||g.route.panel!=city::Panel::None||g.kit.open||
       g.logbook.open||g.tramRide.page!=tram::Page::Closed)return false;
    auto& v=g.vigil;auto& m=g.save.funerals;
    auto hit=[&](int x,int y,int w,int h){
        return in.mouseX>=x&&in.mouseY>=y&&in.mouseX<x+w&&in.mouseY<y+h;
    };
    if(v.page==P::None){
        if(!in.memorialPressed&&!(active(g)&&in.mapPressed)&&
            !(m.seen&&in.mousePressed&&hit(5,82,113,18)))return false;
        open(g,P::Index,active(g)?m.current:m.equipped>=0?m.equipped:next(g));
        return true;
    }
    if(v.page==P::Threshold){
        if(in.escPressed||in.rightMousePressed||in.memorialPressed||(in.mousePressed&&hit(583,12,36,27))){
            g.writeSave();close(g);return true;
        }
        v.arrival=std::max(0.f,v.arrival-g.dt);
        v.stride=std::max(0.f,v.stride-g.dt);
        thresholdInput(g,in);return true;
    }
    if(v.page==P::Supper){
        if(in.escPressed||in.rightMousePressed||in.memorialPressed||(in.mousePressed&&hit(583,17,30,31))){
            close(g);return true;
        }
        v.arrival=std::max(0.f,v.arrival-g.dt);
        tableInput(g,in);return true;
    }
    if(in.escPressed||in.rightMousePressed||in.memorialPressed||(active(g)&&in.mapPressed)||
       (in.mousePressed&&hit(574,28,32,33))){
        if(in.escPressed&&v.page==P::Vote)open(g,P::Index,v.cursor);
        else close(g);
        return true;
    }
    int dy=int(in.downPressed)-int(in.upPressed);
    int dx=int(in.rightPressed)-int(in.leftPressed);
    bool press=in.interactPressed||in.enterPressed;
    bool point=in.mouseMoved||in.mousePressed;
    int i=v.cursor;
    if(v.page==P::Index){
        v.cursor=(v.cursor+dy+count)%count;
        if(point)for(int row=0;row<count;row++)
            if(hit(51,77+row*27,179,25))v.cursor=row;
        if(v.cursor!=i){v.line=0;g.sound(11,.33f);}
        i=v.cursor;
        if(dx||in.shiftPressed||in.codexPressed||(in.mousePressed&&hit(246,248,330,27))){
            v.line=(v.line+3+(dx?dx:1))%3;g.sound(11,.4f);
        }
        if(victories(m)==255&&(in.buildPressed||(in.mousePressed&&hit(52,296,177,23)))){
            open(g,m.decision?P::Epilogue:P::Vote,i);return true;
        }
        if(press||(in.mousePressed&&hit(246,283,333,31))){
            if(m.fallen[i]&rulerBit){
                m.equipped=i;g.writeSave();g.sound(7,.51f);
                g.notify(t(g,"已装配战技    X   ","Equipped    X   ")+w(g,tale(i).skill),1.8f);
                close(g);
            }else{v.line=0;g.sound(11,.43f);}
        }
        return true;
    }
    if(v.page==P::Riddle||v.page==P::Vote){
        v.selection=(v.selection+dy+dx+3)%3;
        for(int k=0;k<3;k++)if(point&&hit(200,216+k*30,375,26)){
            v.selection=k;press|=in.mousePressed;
        }
        if(!press)return true;
        if(v.page==P::Riddle){
            if(v.selection!=tale(i).correct){
                g.sound(5,.25f);v.line=1;return true;
            }
            m.solved|=mark(i);
            pack::give(g,pack::Silver,2,false);g.writeSave();g.sound(8);
            open(g,P::Outcome,i);
        }else if(v.selection==0)close(g);
        else{
            m.decision=v.selection;g.writeSave();g.sound(8);
            open(g,P::Epilogue,i);
            g.announceQuest(t(g,"七人之名    缝合簿已有了归处","Seven Names   /   The ledger has a home"));
        }
        return true;
    }
    if(press||(in.mousePressed&&hit(200,267,375,39))){
        if(v.page==P::Conversation&&!v.line){v.line=1;g.sound(11);}
        else if(v.page==P::Goodbye&&victories(m)==255&&!m.decision)open(g,P::Vote,i);
        else close(g);
    }
    return true;
}
void advance(Game&g,const Input&in){
    auto& v=g.vigil;auto& m=g.save.funerals;
    v.recovery=std::max(0.f,v.recovery-g.dt);
    v.shield=std::max(0.f,v.shield-g.dt);
    v.display=std::max(0.f,v.display-g.dt);
    if(in.skillPressed&&m.equipped>=0&&v.recovery<=0)cast(g);
    if(active(g)){
        int i=m.current;
        workTogether(g);
        if(!(m.rest&mark(i))&&std::abs(g.player.x-(rest(i)+1)*16-8)<33&&
            std::abs(g.player.y-ledge(i)*16)<40){
            m.rest|=mark(i);g.sound(7,.6f);g.progressDirty=true;
            g.notify(t(g,"已点亮路炉。按 E 补给，阵亡后在此复生。","Refuge lit. E to rest. Return here on death."),3);
        }
        return;
    }
    if(city::isActive(g))return;
    for(int i=0;i<count;i++){
        auto& a=path(i);
        if(a.from==g.roomId&&!(m.seen&mark(i))&&std::abs(g.player.x-a.column*16-8)<65&&
           std::abs(g.player.y-a.row*16)<43){
            if(!m.seen)g.announceQuest(t(g,"缝线在发烫   ·   七人之名已记入 V 任务","A burning seam. Seven Names added to quests (V)"));
            m.seen|=mark(i);g.progressDirty=true;break;
        }
    }
}
} // namespace sf::wake
