#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf::city {
namespace {
constexpr Deposition statements[]={
#include "depositions.inc"
};
static_assert(std::size(statements)==districtCount);
constexpr PrivateCase stories[]={
#include "private_cases.inc"
};
static_assert(std::size(stories)==districtCount);
constexpr uint32_t amber=0xf5c27e,blue=0x86eddd;
int districtOf(const Game&g){return g.save.city.current/casesPerDistrict;}
int traceWorld(int k){return k==0?1:2;}
int loop(int value,int size){return (value+size*2)%size;}
void returnToStreet(Game&g){
    g.route.panel=Panel::None;g.route.note.clear();g.route.hover=-1;
    g.attackBuffer=g.jumpBuffer=0;
}
bool atWitness(const Game&g){
    if(g.spirit||!isActive(g))return false;
    for(auto& o:g.room().objects)if(o.kind==ObjectKind::Witness&&
        std::hypot(o.x-g.player.x,o.y-g.player.y)<60)return true;
    return false;
}
void boardWin(Game&g){
    auto& u=g.route;auto& j=g.save.city;
    int flag=1<<(j.current%casesPerDistrict);
    u.firstWin=!(j.local().wins&flag);
    if(u.firstWin){
        j.local().wins|=uint16_t(flag);
        g.save.shards+=16;
        pack::give(g,pack::Jade,1,false);
        g.writeSave();
    }
    g.sound(8,.65f);open(g,Panel::Victory);
}
void sit(Game&g){
    auto& board=g.route.board;auto& j=g.save.city;
    if(board.owner!=j.current)board.make(j.current,g.save.seed);
    else if(board.goal(board.now))board.reset();
    g.route.note.clear();
    open(g,Panel::Table);
}
void solveCase(Game&g,int response){
    auto& u=g.route;auto& j=g.save.city;auto& f=j.local();
    if(!atWitness(g)||f.resolved||f.found!=7)return;
    int id=districtOf(g);
    auto& story=personal(id);
    u.answerFailed=response!=story.answer;
    if(u.answerFailed){g.sound(6,.45f);return;}
    f.resolved=true;
    j.familiar=id;u.track=-1;u.seenPet=false;
    pack::give(g,pack::Cinder,2,false);g.save.shards+=55;
    g.announceQuest(tr(g,"同行 · ","Companion · ")+story.token.get(g.language));
    g.burst(g.player.x,g.player.y-15,amber,26);g.sound(8,.7f);
    g.writeSave();
    meet(g,id);
}
}
const Deposition& testimony(int chapter){return statements[std::clamp(chapter,0,districtCount-1)];}
const PrivateCase& personal(int id){return stories[std::clamp(id,0,districtCount-1)];}
int missing(const Game&g){
    for(int k=0;k<3;k++)if(!(g.save.city.local().found&(1<<k)))return k;
    return -1;
}
std::string traceHint(const Game&g,int id){
    if(id<0||id>=3)return tr(g,"找委托人对证 · 第 1、5 或 10 站","Meet the witness at station 1, 5 or 10.");
    auto& e=g.route.evidence[id];
    auto n=std::to_string(e.site+1);
    std::string text=tr(g,"第 ","Stop ")+n+tr(g," 站 · "," · ");
    text+=e.spot==Discovery::Hearth?tr(g,"街边","Street"):
        e.spot==Discovery::Attic?tr(g,"楼顶","Roof"):
        e.spot==Discovery::Canal?tr(g,"池底","Canal bed"):tr(g,"井下","Down shaft");
    text+=traceWorld(id)==2?tr(g," · 灵界"," · Spirit"):tr(g," · 物质"," · Matter");
    return text;
}
std::string talkLine(const Game&g,int option){
    auto& j=g.save.city;auto& f=j.local();
    switch(option){
    case 0:return f.resolved?tr(g,"再讲讲那天的事","Read the evidence again"):
        f.found==7?tr(g,"我想明白了","I have the answer"):
        f.accepted?tr(g,"一起查查物证","Review the clues"):
        tr(g,"我来找线索","I will look into it");
    case 1:return f.wins&(1<<(j.current%10))?
        tr(g,"再下一盘双灯棋","Play Twin Lights again"):tr(g,"陪你下一盘双灯棋","Play Twin Lights for jade and shards");
    case 2:return tr(g,"炉边故人 · 更换同行者","Friends by the fire · Change companion");
    default:return tr(g,"我先走了","See you soon");
    }
}
std::string gameReply(const Game&g,int chapter){
    static constexpr Words comments[]={
        {"狗不识字，倒比你先到了炉边。明天给它留个位子。","The dog cannot read and still got home before you. I will save him a seat."},
        {"又见面了。上回我把棋子冲到下游，有孩子一路追着给我送了回来。","Last time the pieces went downstream. A boy ran all the way back with them."},
        {"轮到我了？麻烦把棋盘搬个地方，我在这儿都扎根了。","My turn? Move the board. I have put down roots."},
        {"一局棋下完，手上终于没有墨了。你别碰棋子。","My fingers are finally clean. Do not touch the pieces."},
        {"摆兵的时候我总让一步。没谁真想守一辈子城墙。","I always leave a gap in the line. Who wants to guard a wall forever?"},
        {"爹教我下棋，故意把灯留在两头，非得两个人一起点。","Dad would leave the lamps at opposite ends so it took two of us to light them."},
        {"南青教过我这一步。看懂了吧？绳子得留一点松，路才转得过弯。","Nan taught me that move. Leave a little slack or you cannot make the turn."},
        {"嘘，隔墙的孩子睡了。等她长大，我教她下这盘棋。","Shh. The baby next door is asleep. One day I'll teach her to play."},
        {"你赢了。刚才替狗走那一步的时候，你也在摇尾巴。","You won. You wagged your tail when you made that last move for the hound."},
        {"从镜里看，你我刚好换了个位置。我想再从那边下一次。","In the mirror we traded places. I'd like another game from that side."},
        {"好久没坐下来玩过一整盘了。上一回，我娘还在楼下喊我开门。","It's been years since I sat a whole match. Last time Mum was downstairs calling me to get the door."},
        {"哥哥以前总让我。你刚才那一步，想了好久。我喜欢跟你下。","My brother used to let me win. You thought hard about that last move. I liked that."},
    };
    return comments[std::clamp(chapter,0,districtCount-1)].get(g.language);
}
void meet(Game&g,int id){
    g.route.reader=std::clamp(id,0,districtCount-1);
    g.route.note.clear();g.route.answerFailed=false;
    open(g,Panel::Talk);
}
void investigate(Game&g){
    auto& u=g.route;
    u.answerFailed=false;
    open(g,Panel::Investigation,missing(g)<0?3:missing(g));
}
void readTrace(Game&g,int id){
    if(!isActive(g)||id<0||id>2)return;
    auto& u=g.route;auto& f=g.save.city.local();
    if(!(f.found&(1<<id))){
        auto& clue=u.evidence[id];
        if(std::hypot(clue.x-g.player.x,clue.y-g.player.y)>54)return;
        if(traceWorld(id)!=1+int(g.spirit)){
            g.notify(tr(g,"物证藏在另一界，按 Q 查看。","Shift with Q to inspect the trace."),3);
            return;
        }
        f.found|=uint8_t(1<<id);f.accepted=true;u.track=missing(g);
        g.burst(float(clue.x),float(clue.y-12),blue,18);
        g.sound(7);g.writeSave();
    }
    u.inspect=id;open(g,Panel::Evidence);
}
bool personalMenu(Game&g,const Input&in){
    auto& u=g.route;auto& j=g.save.city;
    auto& f=j.local();int ch=districtOf(g);
    auto hit=[&](int x,int y,int w,int h){
        return in.mouseX>=x&&in.mouseY>=y&&in.mouseX<x+w&&in.mouseY<y+h;
    };
    const bool click=in.mousePressed;
    if(u.panel==Panel::Ledger){
        if(in.harvestPressed||(click&&hit(363,240,108,26))){
            if(!isActive(g)||u.tab!=ch){
                int page=u.tab*casesPerDistrict+u.selection;
                enter(g,page,page==j.current?j.rest:0);
                if(!j.page().accepted)return true;
            }
            investigate(g);return true;
        }
        if(in.buildPressed||(click&&hit(475,240,105,26))){
            open(g,Panel::Reunion,j.familiar>=0?j.familiar:ch);return true;
        }
    }
    if(u.panel<Panel::Talk||u.panel==Panel::Fireside||u.panel==Panel::Post)return false;
    bool cancel=in.escPressed||in.rightMousePressed||(click&&hit(578,34,22,22));
    int& sel=u.selection;
    int h=int(in.rightPressed)-int(in.leftPressed),v=int(in.downPressed)-int(in.upPressed);
    bool confirm=in.enterPressed||in.interactPressed;
    auto button=[&](int id,int x,int y,int w,int height){
        if((click||in.mouseMoved)&&hit(x,y,w,height)){
            sel=id;confirm|=click;
        }
    };
    if(cancel){
        if(u.panel==Panel::Answer||u.panel==Panel::Evidence)investigate(g);
        else if(u.panel==Panel::Table||u.panel==Panel::Victory)meet(g,ch);
        else if(u.panel==Panel::Reunion&&!isActive(g))open(g,Panel::Harbour);
        else returnToStreet(g);
        return true;
    }
    auto& record=g.save.funerals;
    int flag=1<<ch;
    if((u.panel==Panel::Echo||u.panel==Panel::Verify||u.panel==Panel::Signed||u.panel==Panel::Talk)&&
       (in.shiftPressed||(click&&hit(57,74,100,142)))&&isActive(g)){
        for(const auto& o:g.room().objects)if(o.kind==ObjectKind::Witness&&
            std::hypot(o.x-g.player.x,o.y-g.player.y)<60){
            if(veil::listenAcross(g))interact(g,o);
            break;
        }
        return true;
    }
    if(u.panel==Panel::Echo){
        button(0,177,262,395,38);
        if(confirm){
            bool first=!(record.witnessed&flag);
            if(first&&g.spirit&&isActive(g)){
                record.witnessed|=flag;
                g.announceQuest(tr(g,"证词已记下    Q 回物质界，找","Testimony saved    Q to Matter    ")+district(ch).witness.get(g.language));
                g.sound(8,.5f);g.writeSave();
            }
            returnToStreet(g);
        }
    }else if(u.panel==Panel::Verify){
        sel=loop(sel+v+h,4);
        for(int i=0;i<4;i++)button(i,171,180+i*31,402,27);
        if(confirm){
            if(sel==3)meet(g,ch);
            else if(sel!=testimony(ch).answer){u.answerFailed=true;g.sound(5,.3f);}
            else if(atWitness(g)&&(record.witnessed&flag)&&!(record.verified&flag)){
                record.verified|=flag;
                pack::give(g,pack::Cinder,1,false);
                g.burst(g.player.x,g.player.y-12,blue,19);g.sound(8,.7f);
                g.writeSave();open(g,Panel::Signed);
            }
        }
    }else if(u.panel==Panel::Signed){
        button(0,177,262,395,38);
        if(confirm)meet(g,ch);
    }else if(u.panel==Panel::Talk){
        sel=loop(sel+h+v,4);
        for(int i=0;i<4;i++)button(i,171,180+i*31,402,27);
        if(confirm){
            if(sel==0){
                if(f.found==7&&!f.resolved){u.answerFailed=false;open(g,Panel::Answer);}
                else{
                    if(!f.accepted){
                        f.accepted=true;u.track=missing(g);
                        g.announceQuest(tr(g,"受托 · ","Accepted · ")+personal(ch).name.get(g.language));g.writeSave();
                    }
                    investigate(g);
                }
            }else if(sel==1)sit(g);
            else if(sel==2)open(g,Panel::Reunion,j.familiar>=0?j.familiar:ch);
            else returnToStreet(g);
        }
    }else if(u.panel==Panel::Investigation){
        sel=loop(sel+h+v,4);
        for(int i=0;i<3;i++)button(i,59,145+i*36,518,32);
        button(3,59,266,518,32);
        if(confirm){
            if(sel<3){
                if(f.found&(1<<sel))readTrace(g,sel);
                else{
                    if(!f.accepted){f.accepted=true;g.writeSave();}
                    u.track=sel;
                    g.announceQuest(traceHint(g,sel));
                    returnToStreet(g);
                }
            }else if(f.resolved)open(g,Panel::Reunion,ch);
            else if(f.found!=7){
                if(!f.accepted){f.accepted=true;g.writeSave();}
                u.track=missing(g);returnToStreet(g);
            }else if(atWitness(g))open(g,Panel::Answer);
            else{u.track=3;g.announceQuest(traceHint(g,-1));returnToStreet(g);}
        }
    }else if(u.panel==Panel::Evidence){
        sel=loop(sel+h+v,2);
        for(int i=0;i<2;i++)button(i,64+260*i,269,247,29);
        if(confirm){
            if(sel==1)investigate(g);
            else{returnToStreet(g);u.track=f.resolved?-1:missing(g)<0?3:missing(g);}
        }
    }else if(u.panel==Panel::Answer){
        sel=loop(sel+h+v,4);
        for(int i=0;i<4;i++)button(i,72,193+28*i,492,25);
        if(confirm){
            if(sel==3)investigate(g);
            else solveCase(g,sel);
        }
    }else if(u.panel==Panel::Reunion){
        sel=loop(sel+h+4*v,districtCount);
        for(int i=0;i<districtCount;i++)button(i,54+i%4*69,77+i/4*63,64,57);
        if(click&&hit(344,262,229,32))confirm=true;
        if(confirm&&j.friends[sel].resolved){
            j.familiar=j.familiar==sel?-1:sel;
            u.seenPet=false;g.sound(8);g.writeSave();
        }
    }else if(u.panel==Panel::Victory){
        sel=loop(sel+h+v,2);
        for(int i=0;i<2;i++)button(i,64+260*i,269,247,29);
        if(confirm){if(sel==0)meet(g,ch);else sit(g);}
    }else if(u.panel==Panel::Table){
        auto& b=u.board;
        int action=in.upPressed?0:in.rightPressed?1:in.downPressed?2:in.leftPressed?3:in.shiftPressed?4:-1;
        if(click){
            if(hit(426,182,42,28))action=0;
            if(hit(471,213,42,28))action=1;
            if(hit(426,244,42,28))action=2;
            if(hit(381,213,42,28))action=3;
            if(hit(426,213,42,28))action=4;
            for(int k=0;k<4;k++){
                int col=b.now.girl%7+(k==1)-(k==3),row=b.now.girl/7+(k==2)-(k==0);
                if(col>=0&&col<7&&row>=0&&row<7&&hit(64+34*col,67+34*row,34,34))action=k;
            }
        }
        auto choose=[&](int k){return in.numberPressed[k]||(click&&hit(320+k*87,281,83,24));};
        if(choose(0)){
            u.note.clear();
            if(b.solution(&b.helper)<0)u.note=tr(g,"走入死路，按 2 撤销。","Dead end. Undo with 2.");
        }else if(choose(1)){b.undo();u.note.clear();}
        else if(choose(2)){b.reset();u.note.clear();}
        else if(action>=0){
            if(b.apply(action)){
                u.note.clear();g.sound(action==4?4:11,.45f);
                if(b.goal(b.now))boardWin(g);
            }else u.note=action==4?tr(g,"先走出有色格。","Leave the coloured floor."):tr(g,"两边都被挡住了。","Both paths are blocked.");
        }
    }
    return true;
}
void follow(Game&g){
    auto& u=g.route;int id=g.save.city.familiar;
    auto& p=g.player;
    if(u.assistCd>0)u.assistCd=std::max(0.f,u.assistCd-g.dt);
    if(id<0){u.seenPet=false;return;}
    auto& x=u.followerX;auto& y=u.followerY;
    float fx=p.x-p.facing*26,fy=p.y-6;
    if(id==0){
        auto it=std::lower_bound(g.kit.flora.begin(),g.kit.flora.end(),p.x-146.f,
            [](const pack::Node& node,float x){return node.x<x;});
        float near=145;
        for(;it!=g.kit.flora.end()&&it->x<p.x+146;++it){
            if(it->gone||pack::available(g,*it))continue;
            float d=std::hypot(p.x-it->x,p.y-it->y);
            if(d>=near||std::abs(p.y-it->y)>64)continue;
            near=d;fx=float(it->x);fy=float(it->y-8);
        }
    }else if(id==4||id==8){fy-=3;}
    else {fy-=22+4*std::sin(g.time*2.6f+id);fx+=5*std::cos(g.time*1.7f);}
    if(!u.seenPet||std::hypot(p.x-x,p.y-y)>242){x=fx;y=fy;}
    u.seenPet=true;
    x+=(fx-x)*std::min(1.f,5.9f*g.dt);y+=(fy-y)*std::min(1.f,8.1f*g.dt);
    if(u.assistCd>0)return;
    if(id==8){
        Enemy* foe=nullptr;float nearest=129;
        for(auto& e:g.enemies)if(!e.dead&&e.kind<10&&e.bound<=0){
            float ds=std::hypot(p.x-e.x,p.y-e.y);
            if(ds<nearest){nearest=ds;foe=&e;}
        }
        if(foe){
            foe->bound=1.95f;g.burst(foe->x,foe->y-8,0xbbffa2,11);
            u.assistCd=6;
        }
    }
    if(id==9)for(auto& q:g.projectiles){
        if(!q.hostile||!q.activeIn(g.spirit)||q.life<=0||std::hypot(q.x-p.x,q.y-p.y+12)>55)continue;
        q.hostile=false;q.plane=0;q.vx=-q.vx;q.vy=-q.vy;q.gravity=0;
        q.damage=std::max(q.damage*1.25f,26.f);q.life=1.5f;q.element=4;q.special=0;
        g.burst(q.x,q.y,blue,11);g.sound(7,.38f);u.assistCd=8;break;
    }
}
void echoStar(Game&g){
    if(g.save.city.familiar!=11||g.route.assistCd>0)return;
    auto& p=g.player;
    g.projectiles.push_back({p.x+6*p.facing,p.y-12,125.f*p.facing,-22,3,4,29,false,4});
    g.burst(p.x,p.y-18,amber,6);g.route.assistCd=5;
}
} // namespace sf::city
