#include "game.h"
#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>

namespace sf::harbor {
namespace {
#include "home_films.inc"
// The last watch is told only if the player found the far paper boat.
// The intercut lives inside the question at the pier. Stable checkpoint and
// chapter numbers mean an old save never lands on somebody else's answer.
constexpr Shot watch[]={
    {L::Pair,me,{"「第三十八个晚上，风把灯吹灭了。我带了火柴，棠。可我没点。我就想睡一觉。」","“On the thirty-eighth night the wind blew out my lamp. I had matches, Tang. I didn't light it again. I just wanted to sleep.”"},7.4f,0},
    {L::Face,her,{"「要是那天夜里，我真能回到岸上……你猜我会先做什么？」","“Say I had made it back to shore that night. What do you think I'd have done first?”"},5.4f,24},
    {L::Pair,me,{"「把灯点上？」","“Lit the lamp?”"},3.8f,0},
    {L::Wrist,her,{"「把你的头挪到我腿上呀。你那么趴着，醒了脖子得多疼。」","“I'd have put your head in my lap. Sleeping like that, you'd have woken with such a crick in your neck.”"},6.5f,25},
    {L::Pair,me,{"我想起来了。天亮的时候，脖子下面垫着一件叠得方方正正的白大褂。","Now I remember. At daybreak there was a white infirmary coat, folded into a neat square under my cheek."},6.25f,0},
    {L::Face,her,{"「后来呢？也跟我说件高兴的吧。」","“What about the years after that? Tell me something good, too.”"},4.6f,25}
};
struct Roll {
    Words title;
    const Shot* list;
    int length;
};
constexpr Roll book[]={
    {{"掌心的鱼","A FISH IN MY HAND"},river,int(std::size(river))},
    {{"绳结的另一头","THE OTHER END"},rope,int(std::size(rope))},
    {{"空抽屉","THE EMPTY DRAWER"},hull,int(std::size(hull))},
    {{"再借我一会儿","ONE MORE MINUTE"},pier,int(std::size(pier))},
    {{"明早","TOMORROW"},launch,int(std::size(launch))},
    {{"旧案   /   第三声钟","CASE   /   THIRD BELL"},nullptr,bell::cuts}
};
static_assert(int(std::size(book))==films);
int index(int film){return std::clamp(film,0,int(films)-1);}
bool hit(const Input& in,int x,int y,int w,int h){
    return in.mousePressed&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;
}
void finish(Game& g){
    auto& s=g.investigation;
    const int k=s.item;
    bool replay=s.returnFile;
    s={};g.attackBuffer=g.jumpBuffer=0;
    if(replay){bell::file(g);g.investigation.selection=k;return;}
    auto& h=g.save.bell.home;
    h.pending=0;h.cut=0;
    g.player.invuln=1.4f;
    if(k==Pier){
        // Set a real, safe wake-up point. Reminiscences from the book never
        // move the player or change the pledge, the reply or the current world.
        h.returned=1;
        g.spirit=false;
        g.enterRoom(0,128,448);
        g.save.checkpointRoom=0;g.save.checkpointX=128;g.save.checkpointY=448;
        g.player.hp=g.player.maxHp;g.player.energy=g.player.maxEnergy;
        g.mode=Mode::Ending;g.selected=0;g.shake=g.flash=0;
    }else if(k==Launch){
        h.launched=1;
        if(loft::reply(g)){
            g.notify(city::tr(g,"擦去水迹，船头露出信封的一角。再按 E 拆信。","A corner of an envelope under the bow seat. Press E to open it."),8);
            g.writeSave();return;
        }
        g.notify(city::tr(g,"明早   /   航行日志已收进手记。","Tomorrow   /   Added the maiden voyage to your journal."),5);
    }else if(k==River){
        g.roomBanner=3;
        g.notify(city::tr(g,"沿着弯尾鱼向东，去灰烬回廊找棠。","Follow the brass fish east. Look for Tang at Ashen Cloister."),5);
    }else if(k==Rope||k==Hull){
        g.notify(city::tr(g,k==Rope?"往东，沿传声管找去大教堂的路。":"往东，去初炉找王冠机的闸线。",
            k==Rope?"Follow the speaking pipes east to the cathedral.":"Follow the Crown's circuit east to the First Kiln."),5);
    }
    if(k!=River)g.writeSave();
}
void seek(Game& g,int cut){
    auto& s=g.investigation;auto& a=s.film;
    if(cut>=length(s.item)){finish(g);return;}
    s.scene=std::max(0,cut);a.watch=0;s.age=s.pulse=0;s.selection=0;
    a.autoWalk=false;a.fromMouse=false;a.skip=false;a.warmth=0;
    if(s.item==Alarm){
        g.sound(bell::frame(s.scene).sound,.6f);return;
    }
    auto& f=shot(s.item,s.scene);
    if(f.act==Act::Look){
        s.selection=a.corner;s.shade=false;a.glimpsed=false;a.fade=0;
    }else if(s.item==Pier&&s.scene>kitchen){s.shade=false;a.fade=0;}
    if(f.act==Act::Walk){a.x=102;a.fade=0;a.facing=1;s.shade=false;}
    if(f.act==Act::Steer){
        a.run=a.helm=a.turn=0;a.lean=-1;a.sailing=false;a.chimes=0;s.shade=false;
    }
    if(f.act==Act::Guess)s.selection=a.answer;
    if(f.act==Act::Request)s.selection=a.wish;
    if(f.sound)g.sound(f.sound,.62f);
}
constexpr int nearHer=700;
void walk(Game& g,const Input& in,bool act){
    auto& s=g.investigation;auto& a=s.film;
    if(in.shiftPressed||hit(in,215,319,210,41)){
        s.shade=!s.shade;g.sound(s.shade?26:24,.52f);a.autoWalk=false;return;
    }
    if(act||hit(in,18,317,178,43)){
        if(s.shade){s.shade=false;g.sound(24,.55f);return;}
        if(a.x>=nearHer){seek(g,s.scene+1);return;}
        a.autoWalk=!a.autoWalk;
    }
    if(s.paused)return;
    a.fade=std::clamp(a.fade+(s.shade?1:-1)*g.dt*2.8f,0.f,1.f);
    int move=int(in.right)-int(in.left);
    if(in.mousePressed&&in.mouseY<313)a.fromMouse=true;
    if(!in.mouseHeld)a.fromMouse=false;
    if(a.fromMouse)move=in.mouseX<240?-1:1;
    if(move)a.autoWalk=false;
    if(a.autoWalk)move=1;
    float old=a.x;
    a.x=std::clamp(a.x+move*128.f*g.dt,60.f,746.f);
    a.pace=std::abs(a.x-old);
    if(a.pace>0){
        a.facing=move;
        float before=a.step;
        a.step+=a.pace/37.f;
        if(int(a.step)!=int(before))g.sound(31,.38f);
        if(a.x>=nearHer&&old<nearHer){g.sound(s.shade?26:25,.5f);a.autoWalk=false;}
    }
}
void choose(Game& g,const Input& in,bool act,bool wish){
    auto& s=g.investigation;
    int old=s.selection;
    if(in.upPressed||in.leftPressed)s.selection=(s.selection+2)%3;
    if(in.downPressed||in.rightPressed)s.selection=(s.selection+1)%3;
    for(int i=0;i<3;i++)if(in.numberPressed[i]||hit(in,29+i*196,279,189,32)){
        act=true;s.selection=i;
    }
    if(old!=s.selection)g.sound(11,.42f);
    if(!act)return;
    auto& h=g.save.bell.home;
    if(wish)s.film.wish=s.selection;
    else s.film.answer=s.selection;
    if(!s.returnFile){
        if(wish)h.request=s.selection;
        else h.guess=s.selection;
        h.cut=s.scene+1;g.writeSave();
    }
    g.sound(wish?24:25,.54f);seek(g,s.scene+1);
}
}
float channel(float f){
    return .83f*std::sin(6.2831853f*f)*std::sin(3.1415927f*f)+.22f*std::sin(12.566371f*f);
}
int keepsake(const Game& g){
    int selected=g.investigation.film.recalled;
    int found=g.save.bell.home.keepsakes;
    if(selected>=0&&selected<tow::count&&(found&tow::flag(selected)))return selected;
    for(int n=0;n<tow::count;n++)if(found&tow::flag(n))return n;
    return -1;
}
int length(int k){return book[index(k)].length;}
Words title(int k){return book[index(k)].title;}
const Shot& shot(int k,int i){
    auto& seq=book[k==Alarm?River:index(k)];
    return seq.list[std::clamp(i,0,seq.length-1)];
}
const Shot& current(const Game& g){
    auto& s=g.investigation;
    if(s.item==Pier&&s.scene==16&&s.film.watch>=1&&s.film.watch<=int(std::size(watch)))
        return watch[s.film.watch-1];
    return shot(s.item,s.scene);
}
bool allowed(const Game& g,int k){
    if(k==River||k==Alarm)return true;
    if(k==Launch)return g.save.bell.home.launched!=0;
    return k>=Rope&&k<=Pier&&g.save.bosses[k-1];
}
void cue(Game& g,int boss){
    auto& h=g.save.bell.home;
    h.pending=boss+1;h.cut=0;
    if(boss==2)play(g,Pier);
}
void resume(Game& g){
    auto& h=g.save.bell.home;
    if(!h.pending||g.save.pendingReward)return;
    if(h.pending==Pier){g.mode=Mode::Ending;g.selected=0;}
    play(g,h.pending);
}
void play(Game& g,int film,bool replay){
    auto& s=g.investigation;auto& h=g.save.bell.home;
    s={};s.page=bell::Page::Opening;s.item=index(film);s.returnFile=replay;
    s.film.answer=h.guess;s.film.wish=h.request;s.film.corner=h.corner;
    seek(g,replay?0:h.cut);
}
void input(Game& g,const Input& in){
    auto& s=g.investigation;auto& a=s.film;
    const auto& f=current(g);
    const auto action=s.item==Alarm?Act::Read:f.act;
    const bool act=in.enterPressed||in.interactPressed;
    if(s.paused||a.skip)s.age=std::max(0.f,s.age-g.dt);
    else a.seconds+=g.dt;
    if(a.skip){
        if(in.escPressed||in.rightMousePressed||hit(in,149,186,162,30))a.skip=false;
        else if(act||hit(in,326,186,166,30))finish(g);
        return;
    }
    if(in.escPressed||in.rightMousePressed||hit(in,521,323,113,32)){
        if(s.item==Pier&&!s.returnFile){a.skip=true;return;}
        finish(g);return;
    }
    if(in.casePressed&&(s.item==River||s.returnFile)){bell::file(g);return;}
    if(in.jumpPressed||(action!=Act::Walk&&action!=Act::Breathe&&action!=Act::Look&&hit(in,224,323,191,33))){
        s.paused=!s.paused;return;
    }
    if(action==Act::Look){
        if(!s.paused)a.fade=std::clamp(a.fade+(s.shade?1:-1)*g.dt*2.2f,0.f,1.f);
        bool turn=in.shiftPressed||hit(in,211,319,211,40);
        bool next=act||hit(in,14,319,192,40);
        if(turn||(next&&!s.shade)){
            s.shade=!s.shade;a.glimpsed=true;s.paused=false;
            g.sound(s.shade?26:24,.58f);return;
        }
        int was=s.selection;
        if(in.rightPressed||in.downPressed)s.selection=(was+1)%3;
        else if(in.leftPressed||in.upPressed)s.selection=(was+2)%3;
        for(int i=0;i<3;i++)if(in.numberPressed[i]||hit(in,29+i*196,289,189,26))s.selection=i;
        if(in.mousePressed&&in.mouseY>=26&&in.mouseY<=234)
            s.selection=in.mouseX<207?0:in.mouseX<422?1:2;
        if(was!=s.selection){g.sound(25,.36f);return;}
        if(next){
            a.corner=s.selection;
            if(!s.returnFile){
                g.save.bell.home.corner=a.corner;
                g.save.bell.home.cut=kitchen+1;g.writeSave();
            }
            s.paused=false;seek(g,s.scene+1);
        }
        return;
    }
    if(!s.paused&&s.item==River){
        auto crosses=[&](float at){return s.age>=at&&s.age-g.dt<at;};
        if(f.lens==Lens::Bridge){
            if(crosses(1.07f)||crosses(1.83f))g.sound(31,.46f);
            if(crosses(2.45f))g.sound(27,.81f);
            if(crosses(2.87f))g.sound(29,.83f);
        }
        if(f.lens==Lens::Drift&&crosses(2.57f))g.sound(24,.46f);
    }
    if(s.item==Pier&&s.scene==kitchen-2&&!s.paused){
        // The sound belongs to the same frame of the same short memory.
        auto beat=[&](float at){return s.age>=at&&s.age-g.dt<at;};
        if(beat(1.36f)||beat(4.73f))g.sound(35,.6f);
        if(beat(3.37f))g.sound(34,.54f);
    }
    if(action==Act::Walk){walk(g,in,act);return;}
    if(action==Act::Steer){
        if(in.shiftPressed||hit(in,390,320,120,38)){
            s.shade=!s.shade;g.sound(s.shade?28:25,.37f);
        }
        if(act||hit(in,12,320,188,38)){
            a.sailing=true;a.autoWalk=!a.autoWalk;s.paused=false;
        }
        if(s.paused)return;
        int key=int(in.right)-int(in.left);
        if(in.mouseHeld&&in.mouseY<310)key=in.mouseX<320?-1:1;
        if(key){
            a.autoWalk=false;
            if(key>0)a.sailing=true;
        }
        if(!a.sailing)return;
        // Lateral drag makes a tap a nudge. The light buoys are invitations
        // to steer, never a test the player can fail at the end of the story.
        a.run=std::min(1.f,a.run+g.dt/18.f);
        float guide=channel(a.run+.022f);
        float steer=a.autoWalk?std::clamp((guide-a.helm)*6.f-a.turn*1.32f,-1.f,1.f):float(key);
        float current=.043f*std::cos(a.run*31.f);
        a.turn+=g.dt*((steer+current)*2.85f-a.turn*3.9f);
        a.helm=std::clamp(a.helm+a.turn*g.dt,-1.65f,1.65f);
        a.lean+=std::clamp(.26f+.51f*steer-a.lean,-g.dt*2.25f,g.dt*2.25f);
        for(int i=0;i<3;i++){
            float gate=(1+i)*.25f;
            if(a.run>=gate&&a.run-g.dt/18.f<gate){
                bool inChannel=std::abs(channel(gate)-a.helm)<.42f;
                if(inChannel)a.chimes|=1<<i;
                g.sound(inChannel?24+i:31,.43f);s.pulse=.9f;
            }
        }
        if(a.run>=1){s.shade=false;seek(g,s.scene+1);}
        return;
    }
    // Pick which afternoon to tell her about. Untouched, the story plays
    // through normally. Browsing pauses the clock until the player confirms.
    if(s.item==Pier&&s.scene==19&&tow::finished(g)>1){
        int step=(in.rightPressed||hit(in,442,295,42,24))?1:
                 (in.leftPressed||hit(in,156,295,42,24))?-1:0;
        if(step){
            int n=keepsake(g);
            for(int j=0;j<tow::count;j++){
                n=(n+step+tow::count)%tow::count;
                if(tow::done(g,n)){a.recalled=n;break;}
            }
            g.sound(25,.31f);s.age=0;s.paused=true;return;
        }
        if(act||hit(in,198,295,244,24)){
            s.paused=false;seek(g,s.scene+1);return;
        }
    }
    if(action==Act::Guess||action==Act::Request){
        choose(g,in,act||hit(in,18,319,180,40),action==Act::Request);return;
    }
    if(action==Act::Breathe){
        // Every input is an edge. The arm on the other shore bears the
        // weight, so even a brief tap will complete the gesture.
        if(in.shiftPressed||act||in.mousePressed){
            if(!a.warmth)g.sound(26,.85f);
            a.warmth=std::max(.02f,a.warmth);s.paused=false;
        }
        if(a.warmth>0&&!s.paused){
            a.warmth+=g.dt*.75f;
            if(a.warmth>=1){
                if(!s.returnFile){g.save.bell.home.cut=s.scene+1;g.writeSave();}
                seek(g,s.scene+1);
            }
        }
        return;
    }
    float duration=s.item==Alarm?bell::frame(s.scene).seconds:f.duration;
    if(s.item==Pier&&s.scene==16&&g.save.bell.river.seen(ferry::reaches-1)){
        bool next=act||in.rightPressed||in.mousePressed||(!s.paused&&s.age>=duration);
        if((in.leftPressed&&a.watch>0)||(!in.leftPressed&&next&&a.watch<int(std::size(watch)))){
            a.watch+=in.leftPressed?-1:1;s.age=s.pulse=0;
            if(current(g).sound)g.sound(current(g).sound,.42f);
            return;
        }
    }
    if(in.leftPressed){
        if(!s.returnFile&&s.scene<=g.save.bell.home.cut)seek(g,s.scene);
        else seek(g,s.scene-1);
        return;
    }
    if(act||in.rightPressed||in.mousePressed||(!s.paused&&s.age>=duration))seek(g,s.scene+1);
}
void write(std::ostream& out,const Log& h){
    out<<"SHORE2 "<<h.pending<<' '<<h.cut<<' '<<h.guess<<' '<<h.request<<' '
       <<h.returned<<' '<<h.launched<<' '<<h.keepsakes<<' '<<h.letters<<' '<<h.corner<<'\n';
}
bool read(std::istream& in,Log& h){
    h={};
    if(in.eof())return true;
    in>>std::ws;
    if(in.eof())return true;
    std::string tag;
    if(!(in>>tag>>h.pending>>h.cut>>h.guess>>h.request>>h.returned>>h.launched>>h.keepsakes>>h.letters))return false;
    if(tag=="SHORE2"){
        if(!(in>>h.corner)||h.corner<0||h.corner>2)return false;
        if(h.cut&&h.cut!=8&&h.cut!=kitchen+1&&h.cut!=pledge+1&&h.cut!=heart+1)return false;
    }else if(tag=="SHORE"){
        if(h.cut>=30)return false;
        if(h.cut>=23)h.cut+=pledge-23;
    }else return false;
    return h.pending>=0&&h.pending<=Pier&&h.cut>=0&&h.cut<length(h.pending)&&(!h.cut||h.pending==Pier)&&
        h.guess>=0&&h.guess<3&&h.request>=0&&h.request<3&&h.returned>=0&&h.returned<2&&
        h.launched>=0&&h.launched<2&&h.keepsakes>=0&&h.keepsakes<4096&&h.letters>=0&&h.letters<256;
}
bool valid(const Save& s){
    auto& h=s.bell.home;
    return (!h.pending||s.bosses[h.pending-1])&&(!(h.returned||h.launched)||s.bosses[2])&&
        !(h.pending==Pier&&(h.returned||h.launched||s.pendingReward));
}
#include "home_words.inc"
}
