#include "game.h"
#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>

namespace sf::bell {
namespace {
#include "bell_records.inc"
int clampId(int id){return std::clamp(id,0,count-1);}
int district(int chapter){return std::clamp(chapter,0,city::districtCount-1);}
void leave(Game& g){
    g.investigation={};
    g.attackBuffer=g.jumpBuffer=0;
}
void reveal(Game& g){
    auto& s=g.investigation;
    auto& b=g.save.bell;
    int id=s.item;
    if(!b.fixed(id)){
        int before=readyCount(g.save);
        b.solved|=bit(id);g.save.shards+=16;
        if(id==Drain){g.save.city.archiveDrained=true;city::refreshArchive(g);}
        consequence(g,id,true);
        if(readyCount(g.save)>before)
            g.announceQuest(city::tr(g,"案卷新证据   C   /   现场复原","C   /   New reconstruction"));
        g.writeSave();
        // A solved device should not reroll the player's next inheritance.
        auto rng=g.rng;g.burst(g.player.x,g.player.y-18,0x89e6d7,23);g.rng=rng;
        g.sound(12,.85f);
    }
    s.pulse=1.f;s.mark=0;
}
void turn(Game& g){
    auto& s=g.investigation;
    s.shade=!s.shade;s.examined=true;s.mark=0;
    g.sound(4,.43f);
}
bool isPoint(const Input& in,int x,int y,int w,int h){
    return in.mouseX>=x&&in.mouseY>=y&&in.mouseX<x+w&&in.mouseY<y+h;
}
}
const Works& works(int id){return devices[clampId(id)];}
const Question& question(int chapter){return questions[district(chapter)];}
const Frame& frame(int i){return opening[std::clamp(i,0,cuts-1)];}
int level(const Game& g,int ch){
    int last=district(ch)*city::casesPerDistrict;
    int n=0;
    for(int i=0;i<city::casesPerDistrict;i++)if(g.save.city.book[last+i].complete)++n;
    return n;
}
int latest(const Game& g){return district(g.save.city.current/city::casesPerDistrict);}
bool available(const Game& g,int ch){return ch>=0&&ch<city::districtCount&&level(g,ch)>=5;}
bool examined(const Game& g,int ch){return ch>=0&&ch<city::districtCount&&(g.save.bell.reasoned&bit(ch));}
int progress(const Record& r){
    int n=0;for(int i=0;i<count;i++)n+=r.fixed(i);
    return n;
}
void place(Room& room){
    west::place(room);
    cage::place(room);
    for(int i=0;i<count;i++)if(devices[i].room==room.id){
        Object a;a.kind=ObjectKind::Instrument;a.x=float(devices[i].x);a.y=float(devices[i].y);
        a.id=i;a.label=devices[i].name.en;room.objects.push_back(a);
    }
}
void write(std::ostream& out,const Record& b){
    out<<"BELL "<<b.solved<<' '<<b.inspected<<' '<<b.reasoned<<' '<<b.district<<' '<<b.tales<<' '<<b.parries<<' '<<b.hearing<<' '<<b.paired<<' '<<b.passages<<' '<<b.sortie<<' '<<b.cart<<" BRAKE "<<b.teeth<<'\n';
    harbor::write(out,b.home);
    tow::write(out,b.towpath);
    out<<"DUET "<<b.choirs<<" MAIL "<<b.mail<<" TOUCH "<<b.touches<<'\n';
    ferry::write(out,b.river);
}
bool read(std::istream& in,Record& b,bool* hasBell){
    if(hasBell)*hasBell=false;
    b={};
    if(in.eof())return true;
    in>>std::ws;
    if(in.eof())return true; // Old, complete v7 ending at STALL
    std::string tag;
    if(!(in>>tag>>b.solved>>b.inspected>>b.reasoned>>b.district>>b.tales>>b.parries)||tag!="BELL")return false;
    if(!(in>>b.hearing>>b.paired)||b.paired<0||b.paired>=bit(scenes)||b.hearing<0||b.hearing>15||((b.hearing&8)&&b.hearing!=15))return false;
    if(!(in>>b.passages)||b.passages<0||b.passages>=bit(relay::count))return false;
    if(!(in>>b.sortie>>b.cart)||!cage::valid(b.sortie,b.cart))return false;
    if(!in.eof())in>>std::ws;
    if(!in.eof()){
        if(!(in>>tag>>b.teeth)||tag!="BRAKE"||b.teeth<0||b.teeth>3)return false;
        if(!harbor::read(in,b.home)||!tow::read(in,b.towpath))return false;
        if(!in.eof())in>>std::ws;
        if(!in.eof()){
            if(!(in>>tag>>b.choirs)||tag!="DUET"||b.choirs<0||b.choirs>=bit(duet::districts))return false;
            if(!in.eof())in>>std::ws;
            if(!in.eof()){
                if(!(in>>tag>>b.mail)||tag!="MAIL"||b.mail<0||b.mail>255)return false;
                if((b.mail&128)&&(!b.home.launched||b.mail!=255))return false;
                if(!in.eof())in>>std::ws;
                if(!in.eof()){
                    if(!(in>>tag>>b.touches)||tag!="TOUCH"||b.touches<0||b.touches>=(1<<(palm::scenes*2)))return false;
                    for(int j=0;j<palm::scenes;j++)if(((b.touches>>(2*j))&3)==3)return false;
                    if(!ferry::read(in,b.river))return false;
                }
            }
        }
    }
    if(hasBell)*hasBell=true;
    return b.solved>=0&&b.inspected>=0&&b.inspected<bit(count)&&!(b.solved&~b.inspected)&&
        b.reasoned>=0&&b.reasoned<bit(city::districtCount)&&b.district>=0&&b.district<bit(16)&&
        b.tales>=0&&b.tales<bit(16)&&b.parries>=0&&b.parries<=999999;
}
void begin(Game& g,bool replay){harbor::play(g,harbor::River,replay);}
void file(Game& g,int group){
    auto& s=g.investigation;s={};s.page=Page::File;s.group=group;
    s.selection=group==2?latest(g):0;
    if(group==3)for(int i=0;i<scenes;i++)if(ready(g.save,i)&&!paired(g.save,i)){s.selection=i;break;}
    if(group==1)for(int i=0;i<count;i++)if(works(i).room==g.roomId&&std::abs(g.player.x-works(i).x)<640)s.selection=i;
}
void quiz(Game& g,int chapterId){
    if(!available(g,chapterId))return;
    auto& s=g.investigation;s={};s.page=Page::Inquiry;s.item=chapterId;
    if(examined(g,chapterId))s.answer=s.cursor=question(chapterId).correct;
}
#include "bench_hints.inc"
void open(Game& g,int id,bool revisit){
    if(id<0||id>=count||(revisit&&!g.save.bell.fixed(id)))return;
    auto& s=g.investigation;s={};s.page=Page::Bench;s.item=id;
    s.shade=g.spirit;s.examined=g.spirit;s.returnFile=revisit;
    if(!(g.save.bell.inspected&bit(id))){
        g.save.bell.inspected|=bit(id);
        g.progressDirty=true;
    }
    g.sound(11,.6f);
    bool done=g.save.bell.fixed(id);
    switch(id){
    case Fork:s.cursor=done?1:0;break;
    case Winch:s.cursor=done?3:0;break;
    case Drain:case Mirror:{
        for(int i=0;i<6;i++){
            // Clockwise NW elbow is 3, NE 0, SE 1 and SW 2.
            int angle=orientation(id==Mirror,i);
            s.val[i]=done?angle:(angle+(i%3==1?0:1+(i&1)))%(id==Drain?4:2);
        }
        break;}
    case Choir:for(int i=0;i<3;i++)s.val[i]=done?target(i):0;break;
    case Boiler:s.val[0]=s.val[2]=done?2:1;s.val[1]=done?2:4;break;
    case Cam:s.sequence=done?4:0;break;
    case Roots:if(done)s.val[0]=s.val[2]=1;break;
    }
}
int shotLength(int fork,int t){
    if(t<0||t>=40)return 0;
    int d=t-8;
    if(fork==1&&t>=17)d=t-17;
    if(fork==2&&t>=29)d=t-29;
    if(d<0)return 0;
    return std::max(0,(t<17||fork!=1?22:13)-d*2)*((d%3)?2:3)/3;
}
int target(int track){constexpr int peak[]={2,4,1};return peak[std::clamp(track,0,2)];}
int groove(int track,int column){
    int d=std::abs(column-target(track)*8-7);
    return d<5?17-3*d:1+int((column*5+track*3+column/3)%5);
}
int pattern(int n){constexpr int seq[]={0,2,0,1};return seq[std::clamp(n,0,3)];}
int ports(int dir){return bit(dir&3)|bit((dir+1)&3);}
bool flows(const State& s){
    // Track the fluid through the actual ports, not a test for one password.
    // Coordinates start at the elbow immediately inside the inlet.
    bool mirror=s.item==Mirror;
    int x=0,y=mirror?1:0,heading=1;
    int dx[]={0,1,0,-1},dy[]={-1,0,1,0};
    for(int steps=0;steps<24;steps++){
        int n=s.val[x+y*3];
        if(mirror)heading^=n==0?1:3;  // / or backslash
        else{
            int incoming=bit(heading^2),holes=ports(n);
            if(!(incoming&holes))return false;
            for(int k=0;k<4;k++)if(bit(k)==(holes^incoming))heading=k;
        }
        x+=dx[heading];y+=dy[heading];
        if(x<0||y<0||x>2||y>1)return x==3&&y==(mirror?0:1);
    }
    return false;
}
int filter(const State& s){
    return 0b010010^(s.val[0]?0b001001:0)^(s.val[1]?0b110011:0)^(s.val[2]?0b100100:0);
}
#include "exposures.inc"
namespace {
void backToShelf(Game& g){
    auto s=g.investigation;
    if(s.returnFile||s.page==Page::Inquiry){
        file(g,s.page==Page::Opening?0:s.page==Page::Inquiry?2:1);
        g.investigation.selection=s.item;
    }else leave(g);
}
bool bench(Game& g,const Input& in){
    auto& s=g.investigation;
    const int id=s.item;
    bool click=in.mousePressed;
    auto hit=[&](int x,int y,int w,int h){return click&&isPoint(in,x,y,w,h);};
    bool enter=in.enterPressed||in.interactPressed||hit(447,286,148,27);
    if(in.escPressed||in.rightMousePressed||hit(578,39,26,25)||in.casePressed){
        backToShelf(g);return true;
    }
    if(g.save.bell.fixed(id)){
        if(enter)backToShelf(g);
        else if(in.shiftPressed||hit(44,286,119,27))turn(g);
        return true;
    }
    if(in.shiftPressed||hit(44,286,119,27)){turn(g);return true;}
    if(in.healPressed||hit(169,286,104,27)){
        s.help=!s.help;s.mark=0;g.sound(11,.48f);return true;
    }
    if(in.harvestPressed||hit(279,286,111,27)){open(g,id);return true;}
    int prev=s.cursor;
    int dir=int(in.rightPressed)-int(in.leftPressed);
    int rise=int(in.upPressed)-int(in.downPressed);
    int size=id==Winch?5:id==Cam?4:3;
    if(id==Drain||id==Mirror){
        if(dir)s.cursor=s.cursor/3*3+(s.cursor%3+dir+3)%3;
        if(rise)s.cursor=(s.cursor+3)%6;
        for(int i=0;i<6;i++)if(hit(105+i%3*61,111+(i/3)*60,56,55)){s.cursor=i;enter=true;}
    }else{
        s.cursor=(s.cursor+size+dir)%size;
        for(int i=0;i<size;i++){
            int span=260/size;
            if(hit(65+span*i,96,span,136)){
                s.cursor=i;
                if(id==Choir)rise=in.mouseY<160?1:-1;
                else if(id!=Winch)enter=true;
            }
        }
    }
    if(prev!=s.cursor||rise||dir){g.sound(11,.45f);s.mark=0;}
    if(id==Choir&&rise)s.val[s.cursor]=(s.val[s.cursor]-rise+5)%5;
    if(!enter)return true;
    int k=s.cursor;
    s.pulse=.64f;s.mark=0;
    ++s.attempts;
    bool solved=false;
    switch(id){
    case Fork:
        g.sound(k==1?18:k==0?21:22);s.sequence=k+1;
        solved=k==1&&s.examined;
        break;
    case Winch:
        solved=3*(k+1)==4*3;
        g.sound(19,.38f);break;
    case Drain:case Mirror:
        s.val[k]=(s.val[k]+1)%(id==Drain?4:2);
        g.sound(16,.4f);solved=flows(s);break;
    case Choir:
        solved=true;
        for(int i=0;i<3;i++)if(s.val[i]!=target(i))solved=false;
        g.sound(solved?20:21,.4f);break;
    case Boiler:
        if(s.val[k]>0&&s.val[(k+1)%3]<5){
            --s.val[k];++s.val[(k+1)%3];g.sound(19,.4f);
        }
        solved=s.val[0]==2&&s.val[1]==2&&s.val[2]==2;break;
    case Cam:
        if(!s.examined){s.mark=2.f;return true;}
        if(k==(s.sequence==3?3:pattern(s.sequence))){
            ++s.sequence;g.sound(16,.38f);
        }else{s.sequence=0;s.mark=1.8f;g.sound(6,.5f);}
        solved=s.sequence==4;break;
    case Roots:
        s.val[k]^=1;g.sound(0,.5f);solved=filter(s)==63;break;
    }
    if(solved)reveal(g);
    else if(id==Winch||id==Fork||id==Choir)s.mark=2.f;
    return true;
}
void entries(Game& g,const Input& in){
    auto& s=g.investigation;
    if(in.escPressed||in.casePressed||in.rightMousePressed||(in.mousePressed&&isPoint(in,582,25,28,28))){leave(g);return;}
    int prior=s.group;
    if(in.leftPressed||in.rightPressed)s.group=(s.group+(in.leftPressed?3:1))%4;
    for(int i=0;i<4;i++)if(in.mousePressed&&isPoint(in,44+i*137,61,133,23))s.group=i;
    if(prior!=s.group){file(g,s.group);g.sound(11,.45f);return;}
    const int n=s.group==3?scenes:s.group==2?city::districtCount:s.group==1?int(count):int(harbor::films);
    int old=s.selection,step=s.group==2?18:26;
    if(in.upPressed||in.downPressed)s.selection=(s.selection+(in.upPressed?n-1:1))%n;
    if(in.mousePressed)for(int k=0;k<n;k++)if(isPoint(in,44,94+step*k,202,step-1))s.selection=k;
    if(old!=s.selection)g.sound(11,.45f);
    bool act=in.enterPressed||in.interactPressed||(in.mousePressed&&isPoint(in,269,282,316,26));
    if(!act)return;
    int i=s.selection;
    if(!s.group){if(harbor::allowed(g,i))harbor::play(g,i,true);else s.mark=1.7f;}
    else if(s.group==2){if(available(g,i))quiz(g,i);else s.mark=1.4f;}
    else if(s.group==3){if(ready(g.save,i))revisit(g,i);else s.mark=1.7f;}
    else if(g.save.bell.fixed(i)){open(g,i,true);}
    else s.mark=1.7f;
}
void inquiry(Game& g,const Input& in){
    auto& s=g.investigation;
    int id=s.item;
    if(in.escPressed||in.casePressed||in.rightMousePressed||(in.mousePressed&&isPoint(in,578,39,26,25))){
        backToShelf(g);return;
    }
    bool enter=in.interactPressed||in.enterPressed;
    if(examined(g,id)){
        if(enter||in.mousePressed)backToShelf(g);
        return;
    }
    if(in.upPressed||in.leftPressed)s.cursor=(s.cursor+2)%3;
    if(in.downPressed||in.rightPressed)s.cursor=(s.cursor+1)%3;
    for(int k=0;k<3;k++)if(in.numberPressed[k]||(in.mousePressed&&isPoint(in,56,159+k*34,528,30))){
        s.cursor=k;enter=true;
    }
    if(!enter)return;
    s.answer=s.cursor;
    if(s.answer==question(id).correct){
        g.save.bell.reasoned|=bit(id);
        g.save.shards+=24;g.sound(12);g.writeSave();
    }else{++s.attempts;g.sound(6,.46f);s.mark=2.f;}
}
}
#include "hearing.inc"
#include "bell_combat.inc"
bool input(Game& g,const Input& in){
    auto& s=g.investigation;
    if(s.page==Page::None)return false;
    s.age+=g.dt;s.pulse=std::max(0.f,s.pulse-g.dt);s.mark=std::max(0.f,s.mark-g.dt);
    if(s.page==Page::Opening){harbor::input(g,in);return true;}
    if(s.page==Page::Ferry){ferry::input(g,in);return true;}
    if(s.page==Page::Palm){palm::input(g,in);return true;}
    if(s.page==Page::Letter){loft::input(g,in);return true;}
    if(s.page==Page::Keepsake){tow::page(g,in);return true;}
    if(s.page==Page::Rescue){cage::input(g,in);return true;}
    if(s.page==Page::Replay){rewindInput(g,in);return true;}
    if(s.page==Page::Hearing){hearingInput(g,in);return true;}
    if(s.page==Page::Testimony){west::answer(g,in);return true;}
    if(s.page==Page::Bench)return bench(g,in);
    if(s.page==Page::File)entries(g,in);
    else if(s.page==Page::Inquiry)inquiry(g,in);
    else if(in.escPressed||in.interactPressed||in.enterPressed||in.mousePressed)leave(g);
    return true;
}
void chapter(Game& g,int page){
    if(page==114)g.announceQuest(city::tr(g,"赫岚到了   下一段 · 现世第一处路炉以西","Harlan / Next case, west of the first fire in Matter"));
    else if(page%10==4&&!examined(g,page/10))g.announceQuest(city::tr(g,"已集齐线索   C  ·  下街推断","Evidence ready   C / Ward inquiry"));
}
void boss(Game& g,int id){
    const char* zh[]={"槌索从里面割断。是谁敲了第三声？","传声管上，是你惯用的结。","旧令已切断。初炉的余热暂时托住了闸。"};
    const char* en[]={"Cut from inside. Who rang the third bell?","Your own knot on the pipe.","Order cut. Stored heat holds the gate."};
    if(id>=0&&id<3)g.announceQuest(city::tr(g,zh[id],en[id])+city::tr(g,"   C  案卷","   C  Case file"));
}
void consequence(Game& g,int id,bool present){
    if(id==Drain&&present)g.save.trackedQuest=west::watch;
}
void restore(Game& g){relay::restore(g);west::restore(g);}
}
