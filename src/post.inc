// Keep the post seal in the ward, not the current instanced street. A
// completed fifth case in a legacy journal can also collect its letter.
const Letter& dispatch(int chapter){
    static constexpr Letter letters[]={
#include "dispatches.inc"
    };
    static_assert(std::size(letters)==districtCount);
    return letters[std::clamp(chapter,0,districtCount-1)];
}
bool collectedMail(const Game&g,int ch){
    if(ch<0||ch>=districtCount)return false;
    const auto& j=g.save.city;
    int page=ch*casesPerDistrict+mailCase;
    if(page>j.unlocked)return false;
    auto& record=j.book[page];
    return record.complete||(page>=j.oldStreets&&(record.sites[mailStop].flags&7)==7);
}
bool deliveredMail(const Game&g,int ch){
    return collectedMail(g,ch)&&g.save.city.stamps[ch]==0;
}
int sealPosition(const Game&g,int ch){
    int seal=g.save.city.stamps[ch];
    if(seal<0){
        unsigned h=unsigned(ch+17)*37201u^g.save.seed;
        seal=(1+int(h%7))|((1+int((h/17)%7))<<3)|((1+int((h/349)%7))<<6);
    }
    return seal;
}
int notch(int seal,int ring){return (seal>>(3*ring))&7;}
int stampOrigin(int ch){return (ch*3+7)%8;}
int stampCurve(int ch,int ring){
    // Letter strokes run from rim to core. Reverse some seams, so a
    // clockwise turn in one ward need not solve the next.
    static constexpr int curves[12][3]={
        {1,1,-1},{-1,2,-1},{2,-1,2},{1,-2,-2},
        {-2,1,2},{2,2,-2},{-1,-2,1},{1,2,2},
        {2,-2,2},{-1,1,-2},{-2,-2,1},{2,1,1}};
    return curves[ch][ring];
}
int nudgeSeal(int ch,int seal,int ring,int dir){
    if(!seal||ring<0||ring>2)return seal;
    auto move=[&](int r,int d){
        int shift=r*3;
        seal=(seal&~(7<<shift))|(((notch(seal,r)+d+8)%8)<<shift);
    };
    move(ring,dir);
    if(ring==1&&ch>=4)move(0,(ch&1)?dir:-dir);
    if(ring==1&&ch>=8)move(2,(ch&1)?-dir:dir);
    return seal;
}
int sealHint(const Game&g){
    auto& j=g.save.city;
    int ch=j.current/casesPerDistrict,seal=sealPosition(g,ch);
    if(!seal)return 0;
    int main=g.spirit?2:0;
    if(int offset=notch(seal,1))return offset>4?2:-2;
    if(int offset=notch(seal,main))return offset>4?1:-1;
    return 3;
}
namespace {
int ruling(const Journal& j,int ch,bool escort){
    const int page=ch*casesPerDistrict+(escort?witnessCase(ch):reliefCase);
    if(page<j.oldStreets)return 0;
    const auto& log=j.book[page].sites[escort?witnessStop(ch):reliefStop];
    return log.decisions;
}
void postOpen(Game&g,bool fromAtlas){
    auto& u=g.route;
    u.fromAtlas=fromAtlas;u.remembered=u.selection;u.sealHelp=0;
    open(g,Panel::Post);
}
}
std::string supportLine(const Game&g,int ch,bool spirit){
    const auto& j=g.save.city;
    int paid=ruling(j,ch,false),wages=ruling(j,ch,true);
    std::string v=spirit?tr(g,"入灵界","Spirit"):tr(g,"回物质界","Matter");
    int hp=(spirit?0:26)+(paid==2?14:0),energy=(spirit?45:0)+(wages==1?14:0);
    if(hp)v+=tr(g,"   生命 +","   HP +")+std::to_string(hp);
    if(energy)v+=tr(g,"   魂能 +","   SP +")+std::to_string(energy);
    if(paid==1)v+=tr(g,"   药瓶 +1","   +1 flask");
    if(wages==2)v+=tr(g,"   护身 1.6 秒","   guard 1.6s");
    return v;
}
void callNeighbours(Game&g){
    if(!isActive(g)||g.route.aidUsed||g.player.hp*2>g.player.maxHp)return;
    const auto& j=g.save.city;
    int ch=j.current/casesPerDistrict;
    if(j.current%casesPerDistrict!=casesPerDistrict-1||!deliveredMail(g,ch))return;
    auto& p=g.player;
    for(auto& boss:g.enemies)if(!boss.dead&&boss.kind==13+ch&&
            std::abs(p.x-boss.x)<560&&std::abs(p.y-boss.y)<320){
        g.route.aidUsed=true;g.route.aidLight=1.45f;
        int paid=ruling(j,ch,false),wages=ruling(j,ch,true);
        if(paid==1)p.flasks=std::min(p.flasks+1,3);
        const int hp=(g.spirit?0:26)+(paid==2?14:0),energy=(g.spirit?45:0)+(wages==1?14:0);
        p.hp=std::min(p.maxHp,p.hp+hp);p.energy=std::min(p.maxEnergy,p.energy+energy);
        p.invuln=std::max(p.invuln,wages==2?1.6f:.8f);
        g.burst(p.x,p.y-21,g.spirit?moon:sun,34);g.sound(8,.8f);
        g.floatTexts.push_back({p.x,p.y-63,1.65f,(g.spirit?dispatch(ch).recipient:dispatch(ch).sender).get(g.language),g.spirit?moon:sun});
        return;
    }
}
void postMenu(Game&g,const Input&in){
    auto& u=g.route;auto& j=g.save.city;
    int ch=j.current/casesPerDistrict;
    auto hit=[&](int x,int y,int w,int h){return in.mousePressed&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;};
    int seal=sealPosition(g,ch);
    if(!collectedMail(g,ch)||in.escPressed||in.rightMousePressed||in.mapPressed||
       in.enterPressed||in.interactPressed||hit(578,34,22,22)||hit(326,277,247,25)){
        if(g.progressDirty)g.writeSave();
        if(u.fromAtlas)open(g,Panel::Atlas,u.remembered);
        else close(g);
        return;
    }
    if(in.shiftPressed||hit(325,67,248,66)||hit(165,278,104,24)){
        if(veil::listenAcross(g))u.sealHelp=0;
        else g.notify(tr(g,"换界受阻，请先挪开。","Step clear before shifting."),2);
        return;
    }
    if(!seal)return;
    if(in.harvestPressed||hit(57,278,101,24)){
        u.sealHelp=sealHint(g);g.sound(7,.4f);return;
    }
    int cmd=(in.leftPressed||hit(59,248,49,24))?-1:(in.rightPressed||hit(110,248,49,24))?1:
        (in.upPressed||hit(166,248,49,24))?-2:(in.downPressed||hit(217,248,49,24))?2:0;
    if(!cmd)return;
    int ring=std::abs(cmd)==2?1:g.spirit?2:0;
    seal=nudgeSeal(ch,seal,ring,cmd>0?1:-1);
    j.stamps[ch]=seal;u.sealHelp=0;g.progressDirty=true;
    g.sound(7+ring,.47f);
    if(!seal){
        g.save.shards+=21;g.writeSave();
        g.announceQuest(tr(g,"回信已送达    街坊愿在庭战时为你接应","Reply delivered    Help in the ward court"));
        g.sound(8,.79f);
    }
}
