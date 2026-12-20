#include "game.h"
#include "liquids.h"
#include <algorithm>
#include <cmath>

namespace sf::city {
#include "neighbours.inc"
namespace {
constexpr uint32_t sun=0xf2bf68,moon=0x77e7d8;
constexpr unsigned mask(int i){return 1u<<unsigned(i);}
int count(unsigned x){int n=0;while(x){n+=int(x&1);x>>=1;}return n;}
bool regionOkay(int k){return k>=0&&k<siteCount;}
void healAtRest(Game& g){
    g.applyTraits();g.player.hp=g.player.maxHp;g.player.energy=g.player.maxEnergy;g.player.flasks=3;
}
int step(int from,int amount,int size){return (from+amount+size)%size;}
void close(Game&g){g.route.panel=Panel::None;g.route.hover=-1;g.route.resume=false;}
void reward(Game& g,int crest){
    auto& j=g.save.city;
    if(j.owned&mask(crest))return;
    j.owned|=mask(crest);
    for(int& a:j.crests)if(a<0){a=crest;break;}
    g.notify(tr(g,"取得铭印 · ","Crest acquired · ")+crestName(crest).get(g.language),3);
}
void cross(Game& g,int index,int task){
    auto& route=g.route;
    auto& j=g.save.city;
    auto& log=j.page().sites[index];
    auto& s=route.sites[index];
    auto& p=s.tasks[task];
    if(log.flags&mask(task))return;
    bool prior=complete(g,index);
    log.flags|=uint16_t(mask(task));
    if(p.kind==Task::Console)++j.solved;
    if(p.kind==Task::Seal&&brake::fitted(g)&&index==siteCount-1){
        g.route.brake.flash=.45f;g.route.brake.travel=0;
        g.notify(g.save.bell.teeth==3?tr(g,"穗没松手。「听，它不响了。」","Sui still grips the wheel. ‘Listen. It stopped.’"):
            tr(g,"你握住手轮另一侧。穗轻声数着。「一、二……压！」","You grip the other spoke. Sui counts quietly. ‘One, two … now!’"),5);
        g.sound(20,.55f);
    }
    if(p.kind==Task::Guest){
        ++j.freed;g.player.flasks=std::min(3,g.player.flasks+1);
        if(s.trial==Trial::Refuge)g.notify(bedside(g,index,task),6);
    }
    const auto line=fieldLine(g,index,task);
    if(!line.empty())g.notify(line,6);
    if(p.kind==Task::Heart||p.kind==Task::Lantern)healAtRest(g);
    if(s.trial==Trial::Cistern&&p.kind==Task::Valve){
        bool drain=task==0;
        fillBasin(g.rooms[roomIndex],{s.valveLeft,s.valveRight,s.water,s.bed},drain?s.bed:s.water);
        g.notify(drain?tr(g,"闸门已开。去池底的灵界听回声。","Drained. Read the echo in spirit on the pool bed."):
            tr(g,"水重回暗渠，旧路重新通行。","Water returns to the canal."),3);
    }
    g.save.shards+=3;
    g.player.energy=std::min(g.player.maxEnergy,g.player.energy+18);
    g.burst(p.x,p.y-18,p.realm==2?moon:sun,18);g.sound(p.kind==Task::Gong?7+p.payload:7,.65f);
    if(!prior&&complete(g,index)){
        g.announceQuest(std::to_string(doneCount(g))+" / "+std::to_string(siteCount)+"    "+siteName(s.trial).get(g.language)+
            (homeReady(g,index)?tr(g," · 前方有人等你"," / Someone ahead"):tr(g," · 事情办妥"," · Resolved")));
        // The blood guarantee is the price of admission. It must survive
        // the station reward (the next waystation can still restore HP).
        if(s.trial!=Trial::Pact||log.decisions!=2)
            g.player.hp=std::min(g.player.maxHp,g.player.hp+21);
        g.save.shards+=5;
        if(route.focus==index)route.focus=-1;
    }
    g.progressDirty=true;
}
void finishCase(Game& g,int side){
    auto& book=g.save.city;
    int page=book.current,chapter=page/casesPerDistrict;
    if(!book.page().complete){
        book.page().complete=true;bell::chapter(g,page);
        if(page%casesPerDistrict==casesPerDistrict-1)book.verdict[chapter]=uint8_t(side+1);
        book.unlocked=std::min(caseCount-1,std::max(book.unlocked,page+1));
        g.save.shards+=41;
        reward(g,(chapter*2+page%2)%crestCount);
        // Build choices open here as well as in the old world.
        if(page==0){g.save.bodies[1]=true;g.save.weapons[1]=true;g.save.souls[1]=true;}
        if(page==2){g.save.bodies[3]=true;g.save.weapons[2]=true;}
        if(page==4){g.save.bodies[2]=true;g.save.souls[2]=true;}
        if(page==6)g.save.weapons[3]=true;
        if(page==8){g.save.weapons[4]=true;g.save.souls[3]=true;}
        if(page==11){g.save.weapons[5]=true;g.save.souls[4]=true;}
        if(page==14)g.save.souls[5]=true;
        if(page==caseCount-1)book.outcome=uint8_t(verdictEnding(g));
    }
    healAtRest(g);g.sound(8);
    open(g,Panel::Conclusion);
    g.writeSave();
}
int liveMark(const Game& g,int i){
    return g.route.sites[i].targetFoes&~g.save.city.page().sites[i].dead;
}
void lastBell(Game&g){
    auto& j=g.save.city;
    int n=doneCount(g);
    if(n!=siteCount){
        g.route.focus=tracked(g);
        g.notify(tr(g,"还有未解决的委托。用 M 选择到过的路炉。","An errand remains. Travel to a lit ember with M."),4);
        open(g,Panel::Atlas,tracked(g));return;
    }
    if(j.page().complete){open(g,Panel::Conclusion);return;}
    open(g,Panel::Memory);
}
}
#include "post.inc"
bool below(const Game& g,int i){
    if(!regionOkay(i))return false;
    auto& s=g.route.sites[i];
    int x=int(g.player.x/16)-s.left;
    // A downhill boot can sit below the nominal cell top. Compare with the
    // full bank, or a shallow part of a slope would flicker into the vault.
    if(!s.chamber||x<0||x>=int(s.road.size()))return false;
    bool shaft=std::min(std::abs(s.west-g.player.x),std::abs(s.east-g.player.x))<72;
    return g.player.y>s.road[x]*Tile+(shaft?4:Tile+2);
}
bool achieved(const Game& g,int i,int task){
    return regionOkay(i)&&task>=0&&task<16&&(g.save.city.page().sites[i].flags&mask(task));
}
int outstanding(const Game& g,int i){
    if(!regionOkay(i))return 0;
    auto& s=g.route.sites[i];
    int required=count(liveMark(g,i));
    for(int k=0;k<int(s.tasks.size());k++)if(!achieved(g,i,k))required++;
    return required;
}
bool complete(const Game& g,int i){return outstanding(g,i)==0;}
int doneCount(const Game& g){
    int n=0;for(int i=0;i<siteCount;i++)if(complete(g,i))++n;
    return n;
}
int location(const Game&g){
    int x=int(g.player.x)/Tile;
    for(int i=0;i<siteCount;i++)if(x<=g.route.sites[i].right)return i;
    return siteCount-1;
}
int tracked(const Game&g){
    if(regionOkay(g.route.focus)&&!complete(g,g.route.focus))return g.route.focus;
    int start=location(g);
    for(int i=0;i<siteCount;i++){
        int next=(start+i)%siteCount;
        if(!complete(g,next))return next;
    }
    return -1;
}
int suggested(const Game&g,int i){
    if(!regionOkay(i))return -1;
    auto& s=g.route.sites[i];
    for(int q=0;q<int(s.tasks.size());q++){
        if(achieved(g,i,q))continue;
        if(s.trial==Trial::Tribunal&&liveMark(g,i))return -1;
        return q;
    }
    return -1;
}
int nextPage(const Game&g){return std::min(g.save.city.current+1,g.save.city.unlocked);}
bool hasCrest(const Game&g,int id){
    const auto& a=g.save.city.crests;
    return std::find(a.begin(),a.end(),id)!=a.end();
}
void equip(Game&g,int id){
    if(id<0||id>=crestCount)return;
    auto& j=g.save.city;
    if(!(j.owned&mask(id)))return;
    auto& a=j.crests;
    auto found=std::find(a.begin(),a.end(),id);
    if(found!=a.end())*found=-1;
    else {
        found=std::find(a.begin(),a.end(),-1);
        if(found==a.end())a[std::clamp(g.route.tab,0,2)]=id;
        else *found=id;
    }
    g.sound(8,.6f);g.writeSave();
}
std::string goal(const Game&g,int i){
    if(i<0)return tr(g,"去最东端敲响证人钟。","Ring the witness bell at the eastern end.");
    if(complete(g,i))return tr(g,"此处已安定。","The neighbourhood is safe.");
    auto& s=g.route.sites[i];
    if(s.chamber&&s.buriedTask>=0&&!achieved(g,i,s.buriedTask)&&suggested(g,i)==s.buriedTask&&!below(g,i))
        return tr(g,"到下层印记处，按住 S 再按跳跃下井。","At the shaft mark hold Down and press Jump to descend.");
    if(suggested(g,i)<0&&liveMark(g,i))
        return tr(g,"击败红印目标 × ","Defeat marked foes × ")+std::to_string(count(liveMark(g,i)));
    return instruction(s.trial).get(g.language);
}
int verdictEnding(const Game&g){
    const auto& book=g.save.city;
    const int privateCount=int(std::count(book.verdict.begin(),book.verdict.end(),1));
    // Completion of the main road alone already exceeds the old activity
    // quotas. The joint hearing now requires actual paired testimony.
    if(count(g.save.funerals.verified)>=8&&privateCount>=4&&privateCount<=8)return 4;
    return privateCount>=8?1:privateCount<=4?2:3;
}
std::string outcome(const Game&g){
    switch(g.save.city.outcome){
    case 1:return tr(g,"家门里的听证。每家先领回自家那段原声。第三天，一个老人把试音筒带到城楼。第四天，又来了七家。门口的卫兵把门卸下来，给他们拼了一张长桌。",
        "A hearing at home. Each family gets its own recording. On day three an old man brings his to the tower. On day four seven more come. The guard lifts the door off its hinges to make a table.");
    case 2:return tr(g,"百灯议会。先放给全城听的是那道假命令。再放一遍，唱针越过接缝，满街都是年轻人憋不住的一声咳嗽。这一次，谁都能听出来，后面接着的是「试音，一号闸」。",
        "The Council of Lamps. The city hears the false order, then the uncut groove. Over every street comes a boy's stifled cough. Then the words anyone can hear now. ‘Test. Gate One.’");
    case 3:return tr(g,"两班船。夜船接伤员，早船把证人送去开庭。天亮换班时，阿荻看见女儿靠着船桅睡着了。她催船工快走，好让穗多睡一趟。",
        "Two ferries. The night boat carries patients, the morning one witnesses. At daybreak Adi finds Sui asleep against the mast. She waves the boat on. Let her sleep another crossing.");
    case 4:return tr(g,"双界合证。你指认阿禾手上的绳结。穗翻出打捞时留下的旧照片，绳结一模一样。审判官划掉「误报撤空」，问该怎么写。阿荻说：「我儿子守住了最后一班船。」",
        "A joint hearing. You describe the knot on Ahe's wrist. Sui has the salvage photograph. It matches. The judge strikes out ‘false clearance’. Adi tells him what to write. ‘My son held the last boat.’");
    default:return {};
    }
}
void open(Game&g,Panel panel,int selection){
    auto& u=g.route;
    u.selection=std::max(0,selection);u.hover=-1;u.panel=panel;u.resume=false;u.tab=0;
    if(panel==Panel::Ledger){u.tab=g.save.city.current/casesPerDistrict;u.letterPage=0;}
    if(panel==Panel::Letter)u.letterPage=0;
    if(panel==Panel::Atlas)g.atlasSpirit=g.spirit;
    g.sound(11,.54f);
}
void visit(Game&g,int i,bool replenish){
    i=std::clamp(i,0,siteCount-1);
    auto& j=g.save.city;
    j.page().visited|=uint16_t(mask(i));j.rest=i;
    g.progressDirty=true;
    if(replenish)healAtRest(g);
}

void enter(Game& g,int page,int camp){
    auto& j=g.save.city;
    page=std::clamp(page,0,j.unlocked);camp=std::clamp(camp,0,siteCount-1);
    j.current=page;j.inside=true;
    float cooldown=g.route.assistCd;
    int track=g.route.track;
    g.route=State{};
    g.route.assistCd=cooldown;
    if(j.local().accepted&&!j.local().resolved)
        g.route.track=track>=0&&track<3&&!(j.local().found&mask(track))?track:missing(g)<0?3:missing(g);
    buildDistrict(g);
    g.route.fieldFound=complete(g,4);
    if(g.route.fieldFound&&j.page().accepted&&!j.page().rubbing)j.page().rubbing=1;
    g.spirit=false;g.mode=Mode::Playing;
    const auto& s=g.route.sites[camp];
    g.enterRoom(roomIndex,float(s.campX),float(s.campY));
    visit(g,camp,true);
    g.roomBanner=0;g.questNoticeTime=g.messageTime=0;
    g.player.invuln=2;
    g.attackBuffer=g.coyote=g.jumpBuffer=0;
    if(!j.page().accepted)open(g,Panel::Letter);
    g.writeSave();
}
void leave(Game& g){
    auto& j=g.save.city;
    float cooldown=g.route.assistCd;g.route=State{};g.route.assistCd=cooldown;j.inside=false;g.spirit=false;g.mode=Mode::Playing;
    g.enterRoom(j.returnRoom,j.returnX,j.returnY);
    g.messageTime=g.questNoticeTime=0;
    // The city has its own embers. Keep the last hearth chosen on the mainland.
    g.writeSave();
}
void restore(Game&g){
    refreshArchive(g);
    if(g.save.city.inside)enter(g,g.save.city.current,g.save.city.rest);
}
void respawn(Game&g){
    g.player=Player{};g.player.body=g.save.body;g.player.soul=g.save.soul;g.player.weapon=g.save.weapon;
    enter(g,g.save.city.current,g.save.city.rest);
    g.notify(tr(g,"路炉仍亮着。你救过的人都还在。","Your ember still burns. Everyone you rescued is safe."),3);
}

// Share the actual actor's realm with the interaction prompt. A chair in
// the wrong world points to Q and never offers to rescue the empty chair.
bool needsShift(const Game&g,const Object&o){
    switch(o.kind){
    case ObjectKind::CaseTask:{
        int i=o.id/16,k=o.id%16;
        if(!regionOkay(i)||k<0||k>=int(g.route.sites[i].tasks.size()))return false;
        int target=g.route.sites[i].tasks[k].realm;
        return target!=0&&target!=1+int(g.spirit);
    }
    case ObjectKind::Trace:return (o.id!=0)!=g.spirit;
    case ObjectKind::Slipway:return g.spirit;
    case ObjectKind::TideReader:return tide::changeBank(g,o.id);
    case ObjectKind::Vigil:
        if(o.targetRoom==int(wake::Sign::Witness))return !g.spirit;
        if(o.targetRoom==int(wake::Sign::Trace))return g.spirit&&!(g.save.funerals.found&mask(o.id));
        return false;
    default:return false;
    }
}
std::string markerName(const Game&g,const Object&o){
    switch(o.kind){
    case ObjectKind::Forge:if(o.label=="SOULFORGE")return tr(g,"灵魂熔炉","Soulforge");return o.label;
    case ObjectKind::Slipway:
        if(g.spirit)return tr(g,"缆绳上的双结","A double knot");
        if(loft::reply(g))return tr(g,"船头夹层   /   棠的信","Under the bow seat   /   Tang's letter");
        return g.save.bell.home.launched?tr(g,"明早   /   船坞","Tomorrow   /   Boatyard"):tr(g,"杏   /   推船下水","Apricot   /   Launch");
    case ObjectKind::Marshal:return tr(g,"督闸官赫岚 · 对质","Marshal Harlan / Confront");
    case ObjectKind::Ferry:return ferry::label(g,o.id);
    case ObjectKind::Bedside:return palm::label(g,o.id);
    case ObjectKind::WindPost:return loft::label(g,o);
    case ObjectKind::Towpath:return tow::marker(g,o);
    case ObjectKind::Receiver:return cage::marker(g,o.id);
    case ObjectKind::Relay:return relay::title(g,o.id);
    case ObjectKind::Sluice:return west::name(g,o.id);
    case ObjectKind::Instrument:return std::string(bell::works(o.id).name.get(g.language))+(g.save.bell.fixed(o.id)?tr(g," · 复查"," / Read"):tr(g," · 拆检"," / Inspect"));
    case ObjectKind::Npc:return veil::label(g,o);
    case ObjectKind::OldMarket:return tr(g,"桂婆的旧摊 · 旧物","Gui's counter · Lost goods");
    case ObjectKind::Vigil:return wake::prompt(g,o);
    case ObjectKind::Sign:return wake::inscription(g,o,true);
    case ObjectKind::Tram:return tram::prompt(g,o.id);
    case ObjectKind::BellShell:case ObjectKind::TideReader:case ObjectKind::Upwelling:
        return tide::prompt(g,o);
    case ObjectKind::CityDoor:return tr(g,"暮临下街 · 长夜卷宗","Downbell · The long night");
    case ObjectKind::Waterwheel:return g.save.city.archiveDrained?tr(g,"升起水闸","Refill the canal"):tr(g,"放空水池","Drain the canal");
    case ObjectKind::CaseTask:{
        int i=o.id/16,k=o.id%16;if(!regionOkay(i)||k>=int(g.route.sites[i].tasks.size()))return {};
        auto& p=g.route.sites[i].tasks[k];
        if(i==siteCount-1&&brake::fitted(g)){
            if(liveMark(g,i))return g.save.bell.teeth==3?tr(g,"击败代行偶","Defeat the proxy"):
                tr(g,"引开代行偶","Draw the proxy away");
            if(g.spirit)return tr(g,"Q  回到现世操作手轮","Q  Handwheel in matter");
            return g.save.bell.teeth==3?tr(g,"取出末张蜡片","Retrieve the wax"):
                tr(g,"扳下街侧制动","Set the street brake");
        }
        std::string s=taskName(p.kind,p.realm).get(g.language);
        if((g.route.sites[i].trial==Trial::Relay&&g.save.city.current>=g.save.city.oldStreets&&k!=1)||
           (p.kind==Task::Guest&&g.route.sites[i].trial==Trial::Refuge)||
           p.kind==Task::Captain||p.kind==Task::Bellkeeper)s=resident(g,i,k);
        if(p.realm==1)s+=tr(g," · 物质"," · Matter");
        if(p.realm==2)s+=tr(g," · 灵界"," · Spirit");
        return s;}
    case ObjectKind::Neighbours:return firesideName(g,o.id);
    case ObjectKind::Waystone:return tr(g,"路炉 · 休整和锻造","Waystation · Rest & forge");
    case ObjectKind::CaseExit:return tr(g,"敲响证人钟","Ring the witness bell");
    case ObjectKind::CaseVault:return tr(g,"隐匣 · 取回铭印","Secret cache · Recover a crest");
    case ObjectKind::Trace:{
        auto title=std::string(personal(g.save.city.current/casesPerDistrict).trace[o.id].get(g.language));
        if(needsShift(g,o))title+=g.spirit?tr(g," · 物质"," · Matter"):tr(g," · 灵界"," · Spirit");
        return title;
    }
    case ObjectKind::Witness:{
        int ch=g.save.city.current/casesPerDistrict;
        const auto& book=g.save.funerals;
        if(g.spirit)return testimony(ch).voice.get(g.language)+tr(g," · 亡者"," / Echo");
        std::string name=district(ch).witness.get(g.language);
        if(!(book.verified&mask(ch)))name+=book.witnessed&mask(ch)?tr(g," · 对证"," / Verify"):tr(g,"   Q 听亡者","   Q Hear the dead");
        return name;
    }
    default:return o.label;
    }
}
bool invisible(const Game& g,const Object& o){
    if(o.kind==ObjectKind::Ferry)return g.spirit;
    if(o.kind==ObjectKind::Bedside)return palm::hidden(g,o.id);
    if(o.kind==ObjectKind::Slipway)return !g.save.bosses[2];
    if(o.kind==ObjectKind::Marshal)return g.spirit||g.save.city.outcome!=0;
    if(o.kind==ObjectKind::Sluice)return west::hidden(g,o.id);
    if(o.kind==ObjectKind::Vigil&&o.targetRoom==int(wake::Sign::Threshold))
        return o.id<0||o.id>=wake::gateCount||!g.save.bosses[o.id];
    if(o.kind==ObjectKind::Merchant)return g.spirit;
    if(o.kind==ObjectKind::OldMarket)return !g.spirit;
    if(o.kind==ObjectKind::Neighbours)return !homeReady(g,o.id);
    if(o.kind==ObjectKind::Trace)return (g.save.city.local().found&mask(o.id))!=0;
    if(o.kind==ObjectKind::CaseTask)return achieved(g,o.id/16,o.id%16);
    if(o.kind==ObjectKind::CaseVault)return g.save.city.page().found&mask(o.id);
    if(o.kind==ObjectKind::Memory||o.kind==ObjectKind::Reliquary||
        o.kind==ObjectKind::BodyShrine||o.kind==ObjectKind::SoulShrine)
        return o.id>=0&&o.id<int(g.save.collected.size())&&g.save.collected[o.id];
    return false;
}
bool interact(Game&g,const Object& o){
    auto& j=g.save.city;
    auto& u=g.route;
    switch(o.kind){
    case ObjectKind::CityDoor:{
        j.returnRoom=0;j.returnX=o.x;j.returnY=o.y;
        open(g,Panel::Harbour);
        return true;}
    case ObjectKind::Waterwheel:{
        j.archiveDrained=!j.archiveDrained;
        refreshArchive(g);g.burst(o.x-9,o.y-18,moon,26);
        g.sound(8);g.writeSave();
        g.notify(j.archiveDrained?tr(g,"水退了。石阶下有一行指甲刻的字，‘还有人’。","The water falls. Scratched into a step are the words STILL HERE."):
            tr(g,"河水又流向了下街。","Water flows to the lower street again."),4);
        return true;}
    case ObjectKind::Trace:readTrace(g,o.id);return true;
    case ObjectKind::Witness:{
        int ch=j.current/casesPerDistrict;
        u.answerFailed=false;
        if(g.spirit)open(g,Panel::Echo);
        else if((g.save.funerals.witnessed&~g.save.funerals.verified)&mask(ch))
            open(g,Panel::Verify);
        else meet(g,ch);
        return true;
    }
    case ObjectKind::Neighbours:
        if(homeReady(g,o.id)){
            u.station=o.id;
            if(u.sites[o.id].trial==Trial::Relay)postOpen(g,false);
            else open(g,Panel::Fireside);
        }
        return true;
    case ObjectKind::CaseExit:lastBell(g);return true;
    case ObjectKind::Waystone:{
        visit(g,o.id,true);g.mode=Mode::Forge;g.forgeTab=0;g.selected=int(g.player.body);
        g.writeSave();g.sound(8);return true;}
    case ObjectKind::CaseVault:{
        if(j.page().found&mask(o.id))return true;
        j.page().found|=uint16_t(mask(o.id));
        g.save.shards+=15;
        g.burst(o.x,o.y-16,sun,27);
        reward(g,(j.current*7+o.id+3)%crestCount);
        if(g.messageTime<=0)g.notify(tr(g,"取回 15 枚魂屑","15 shards reclaimed"),2);
        if(!g.save.pendingReward)g.offerTraits();
        g.writeSave();return true;}
    case ObjectKind::CaseTask:break;
    default:return false;
    }
    int index=o.id/16,k=o.id%16;
    if(!regionOkay(index)||k>=int(u.sites[index].tasks.size())||achieved(g,index,k))return true;
    const auto& s=u.sites[index];
    const auto& p=s.tasks[k];
    if(p.order>0&&count(j.page().sites[index].flags)<p.order){
        u.focus=index;
        g.notify(goal(g,index),3);return true;
    }
    if(p.realm!=0&&p.realm!=1+int(g.spirit)){
        g.notify(p.realm==1?tr(g,"按 Q 回到物质世界。","Return to matter with Q."):tr(g,"按 Q 进入灵魂世界。","Enter spirit with Q."),2);
        return true;
    }
    u.station=index;u.index=k;
    if(s.trial==Trial::Tribunal&&liveMark(g,index)){g.notify(goal(g,index),2);return true;}
    if(p.kind==Task::Console){
        u.machine.build(Machine(p.payload),s.seed,j.current/casesPerDistrict);
        open(g,Panel::Device);
    }else if(p.kind==Task::Captain||p.kind==Task::Bellkeeper){
        open(g,Panel::Accord);
    }else{
        cross(g,index,k);
    }
    return true;
}

void advance(Game&g,const Input& in){
    if(g.route.boost>0)g.route.boost-=g.dt;
    if(g.route.ward>0)g.route.ward-=g.dt;
    if(g.route.aidLight>0)g.route.aidLight-=g.dt;
    if(!isActive(g)||g.route.panel!=Panel::None)return;
    auto& j=g.save.city;
    int index=location(g);
    auto& s=g.route.sites[index];
    g.route.subMs+=1000.0*g.dt;
    uint64_t ms=uint64_t(g.route.subMs);g.route.subMs-=ms;
    if(in.left||in.right||in.jump||in.attack||in.attackPressed||in.castPressed||in.dashPressed||in.interactPressed||in.shiftPressed||in.healPressed)g.route.idleMs=0;
    else g.route.idleMs+=ms;
    if(g.route.idleMs<8000)j.ticks+=ms;
    if(!(j.page().visited&mask(index))&&g.player.x>=s.campX-47){
        visit(g,index,false);
        g.player.hp=std::min(g.player.maxHp,g.player.hp+36);
        g.player.flasks=std::min(3,g.player.flasks+1);
        g.announceQuest(tr(g,"路炉已点亮 · ","Ember lit · ")+siteName(s.trial).get(g.language));
        g.burst(float(s.campX),float(s.campY-12),sun,16);
    }
    // The fifth site always carries the investigative clue. Its recovery
    // follows task and sentry flags already in every save, in either order.
    if(!g.route.fieldFound&&complete(g,4)){
        g.route.fieldFound=true;g.route.fieldTime=7;
        if(!j.page().rubbing&&j.page().accepted){j.page().rubbing=1;g.progressDirty=true;}
        g.sound(7,.65f);
    }else if(g.route.fieldTime>0)g.route.fieldTime-=g.dt;
    if(g.route.grace>0)g.route.grace-=g.dt;
    if(g.route.spark>0)g.route.spark-=g.dt;
}

namespace {
void menuTravel(Game& g,int i){
    if(i==siteCount){open(g,Panel::Crests);return;}
    if(i==siteCount+1){open(g,Panel::Ledger,g.save.city.current%casesPerDistrict);return;}
    if(i==siteCount+2){leave(g);return;}
    g.route.focus=i;
    if(!(g.save.city.page().visited&mask(i))){
        close(g);g.notify(tr(g,"已标出目的地。先到路炉旁点亮它。","Marked on the map. Visit the ember to enable travel."),3);
        return;
    }
    if(location(g)==i&&std::abs(g.player.x-g.route.sites[i].campX)<20){close(g);return;}
    // A marked camp is a real rest point, hence an intentional, safe warp.
    const auto& s=g.route.sites[i];
    g.spirit=false;
    g.enterRoom(roomIndex,float(s.campX),float(s.campY));
    g.roomBanner=0;visit(g,i,true);g.writeSave();close(g);
}
void choice(Game& g,int k){
    auto& u=g.route;auto& j=g.save.city;
    int pos=u.station;
    const auto& s=u.sites[pos];
    if(s.trial==Trial::Pact){
        if(k==0){
            if(g.save.shards<16){g.sound(5,.45f);return;}
            g.save.shards-=16;g.player.flasks=3;
        }else{
            g.player.hp=std::max(1.f,g.player.hp-17);j.freed++;
        }
    }else if(!k){g.player.energy=g.player.maxEnergy;g.save.shards+=14;}
    else {j.freed++;g.player.hp=g.player.maxHp;}
    j.page().sites[pos].decisions=uint8_t(k+1);
    cross(g,pos,u.index);close(g);
    g.notify(fireside(g,pos),6);g.writeSave();
}
void deviceControls(Game&g,const Input& in){
    auto& b=g.route.machine;
    int n=b.n,delta=int(in.rightPressed)-in.leftPressed;
    int v=int(in.downPressed)-in.upPressed;
    bool tide=b.kind==Machine::Tide;
    int cap=tide?2*n:n*n;
    int width=192/n;
    b.cursor=step(b.cursor,delta+v*n,cap);
    bool activate=in.interactPressed||in.enterPressed||in.jumpPressed;
    auto hit=[&](int x,int y,int w,int h){return in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;};
    for(int i=0;i<cap;i++){
        int x=76+(i%n)*width,y=87+(i/n)*width,w=width,h=width;
        if(tide){
            if(i<n){x=51;y=87+i*width;w=23;}
            else y=62,h=23;
        }
        if((in.mousePressed||in.mouseMoved)&&hit(x,y,w,h)){
            b.cursor=i;
            activate=activate||in.mousePressed;
        }
    }
    if(in.numberPressed[0]||(in.mousePressed&&hit(330,214,76,24))){
        b.help=b.hint();if(b.help>=0)b.cursor=b.help;g.sound(7,.6f);
    }else if(in.numberPressed[1]||(in.mousePressed&&hit(411,214,76,24))){
        b.undo();g.sound(4,.5f);
    }else if(in.numberPressed[2]||(in.mousePressed&&hit(492,214,76,24))){
        b.reset();g.sound(4,.5f);
    }else if(activate){
        b.act(b.cursor);g.sound(11,.8f);
        if(b.solved()){
            cross(g,g.route.station,g.route.index);
            close(g);g.writeSave();g.notify(tr(g,"机关重新转动了。","The mechanism turns again."),2);
        }
    }
}
}

#include "streets_after.inc"
#include "lightbox.inc"
bool menu(Game& g,const Input& in){
    if(g.mode!=Mode::Playing)return false;
    if(readingWindows(g,in)||inspectPrint(g,in))return true;
    if(g.route.panel==Panel::Post){postMenu(g,in);return true;}
    if(personalMenu(g,in))return true;
    auto& u=g.route;auto& j=g.save.city;
    auto hit=[&](int x,int y,int w,int h){
        return in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;
    };
    if(u.panel==Panel::None){
        if(!isActive(g))return false;
        if(in.mapPressed){open(g,Panel::Atlas,location(g));return true;}
        if(in.questPressed){open(g,Panel::Ledger,j.current%casesPerDistrict);return true;}
        if(in.codexPressed){open(g,Panel::Crests);return true;}
        return false;
    }
    bool touch=in.mouseMoved||in.mousePressed;
    bool confirm=in.enterPressed||in.interactPressed;
    bool cancel=in.escPressed||in.rightMousePressed||(in.mousePressed&&hit(578,34,22,22));
    if(cancel||(u.panel==Panel::Atlas&&in.mapPressed)||(u.panel==Panel::Crests&&in.codexPressed)||
       (u.panel==Panel::Ledger&&in.questPressed)){
        if(u.panel==Panel::Letter&&!j.page().accepted){leave(g);return true;}
        if(u.panel==Panel::Ledger&&!isActive(g)){open(g,Panel::Harbour);return true;}
        close(g);return true;
    }
    int dx=int(in.rightPressed)-in.leftPressed,dy=int(in.downPressed)-in.upPressed;
    int& sel=u.selection;
    auto button=[&](int id,int x,int y,int w,int h){
        if(touch&&hit(x,y,w,h)){sel=id;confirm=confirm||in.mousePressed;}
    };
    if(u.panel==Panel::Fireside){
        if(in.shiftPressed||(in.mousePressed&&(hit(54,71,99,149)||hit(82,244,477,23))))
            veil::listenAcross(g);
        else if(confirm||(in.mousePressed&&hit(82,274,477,23)))close(g);
        return true;
    }
    if(u.panel==Panel::Device){
        deviceControls(g,in);return true;
    }
    if(u.panel==Panel::Atlas){
        sel=step(sel,dx+(dy==0?0:(sel<siteCount?siteCount-sel:-sel+location(g))),siteCount+3);
        if(in.shiftPressed||(in.mousePressed&&hit(354,34,139,22))){
            g.atlasSpirit=!g.atlasSpirit;g.sound(11,.45f);return true;
        }
        if(collectedMail(g,j.current/casesPerDistrict)&&(in.harvestPressed||(in.mousePressed&&hit(331,221,254,23)))){
            postOpen(g,true);return true;
        }
        for(int i=0;i<siteCount;i++)button(i,53+i*54,63,54,87);
        for(int i=0;i<3;i++)button(siteCount+i,54+i*179,278,172,27);
        if(in.questPressed){open(g,Panel::Ledger,j.current%casesPerDistrict);return true;}
        if(in.codexPressed){open(g,Panel::Crests);return true;}
        if(confirm)menuTravel(g,sel);
        return true;
    }
    if(u.panel==Panel::Crests){
        sel=step(sel,dx+6*dy,crestCount);
        for(int i=0;i<crestCount;i++)button(i,57+(i%6)*56,84+(i/6)*51,50,45);
        for(int i=0;i<3;i++)if(in.numberPressed[i]||(in.mousePressed&&hit(57+109*i,254,103,35)))u.tab=i;
        if(in.mapPressed){open(g,Panel::Atlas,location(g));return true;}
        if(in.questPressed){open(g,Panel::Ledger,j.current%casesPerDistrict);return true;}
        if(confirm)equip(g,sel);
        return true;
    }
    if(u.panel==Panel::Ledger){
        int limit=j.unlocked/casesPerDistrict;
        if(in.mousePressed&&hit(51,60,30,21))dx=-1;
        if(in.mousePressed&&hit(229,60,30,21))dx=1;
        int old=u.tab;
        u.tab=step(u.tab,dx,limit+1);
        int end=std::min(casesPerDistrict,j.unlocked-u.tab*casesPerDistrict+1);
        sel=old!=u.tab?0:step(sel,dy,end);
        for(int i=0;i<end;i++)button(i,53,86+22*i,203,20);
        int page=sel+u.tab*casesPerDistrict;
        if(old!=u.tab)u.letterPage=0;
        if(in.shiftPressed||(in.mousePressed&&hit(276,68,303,25))){
            u.letterPage^=1;g.sound(11,.4f);return true;
        }
        if(in.mousePressed&&hit(275,275,298,28))confirm=true;
        if(in.mapPressed&&isActive(g)){open(g,Panel::Atlas,location(g));return true;}
        if(in.codexPressed&&isActive(g)){open(g,Panel::Crests);return true;}
        if(confirm){
            if(page==j.current&&isActive(g)){close(g);return true;}
            enter(g,page,page==j.current?j.rest:0);
        }
        return true;
    }
    int size=u.panel==Panel::Harbour?3:
        u.panel==Panel::Conclusion||u.panel==Panel::Choice||u.panel==Panel::Accord?2:1;
    sel=step(sel,dx+dy,size);
    for(int i=0;i<size;i++)button(i,81,304-(size-i)*27,478,24);
    if(!confirm)return true;
    switch(u.panel){
    case Panel::Harbour:
        if(sel==0){
            int n=j.page().complete?nextPage(g):j.current;
            enter(g,n,n==j.current?j.rest:0);
        }else if(sel==1)open(g,Panel::Ledger,j.current%casesPerDistrict);
        else close(g);
        break;
    case Panel::Letter:
        j.page().accepted=true;visit(g,j.rest,false);close(g);g.writeSave();
        g.announceQuest(caseTitle(g,j.current));break;
    case Panel::Memory:
        if(j.current%casesPerDistrict==casesPerDistrict-1)open(g,Panel::Choice);
        else finishCase(g,0);
        break;
    case Panel::Choice:finishCase(g,sel);break;
    case Panel::Accord:choice(g,sel);break;
    case Panel::Conclusion:{
        const int n=nextPage(g);
        if(sel)leave(g);
        else if(j.current==caseCount-1)open(g,Panel::Reunion,j.familiar>=0?j.familiar:0);
        else enter(g,n);
        break;}
    default:break;
    }
    return true;
}
} // namespace sf::city
