// Physical records are compared in the case file. No NPC crosses planes.
// Timeline columns are shared reference marks, not a universal clock.
namespace {
constexpr Exposure plates[]={
    {{"多出来的一声","A sound out of place"},
     {{"第一次传令","First broadcast"},{"下一次传令","Next broadcast"}},
     {{"喇叭","Horn"},{"试音叉","Fork"},{"检修管","Service line"}},
     {"找到第二遍才出现的那一声长响。","Find the long knock heard only in the second broadcast."},
     {"比过两声短音之后，留意右管上那根红线绷紧的瞬间。","After the two short sounds, look for a taut red thread on the right."},
     {"粗管里，阿禾又念了一遍放水令。细管上那条红布却只绷紧了一回。陶婶教过穗，够不着门闩就敲两短一长。那孩子在等人开门。",
      "Ahe repeats the order. The red thread on the thin line pulls tight only once. Two short, one long. When Sui couldn't reach the bolt, Tao taught her how to ask to be let in."},5,2},
    {{"第一道刀痕","The first cut"},
     {{"钟室内壁","Inside the belfry"},{"桥头的倒影","From the bridge"}},
     {{"槌索","Rope"},{"低钟","Low bell"},{"护腕","Gauntlet"}},
     {"找到绳股刚断、钟槌还没碰到铜壁的那一刻。","Find what breaks just before the hammer can reach the bell."},
     {"看左侧，刀刃从暗处挑出来，第一根绳股断开时还绷得笔直。","Watch the left. The rope is still taut as the first strand parts."},
     {"刀从钟室里伸出来。随后，守卫用刀背去砸那只还在拉索的铁手。他一共出过两刀。第二刀，砍的是自己。",
      "The blade comes from inside. Next the keeper strikes the iron hand that is still hauling. Two blows. The second aimed at himself."},3,0},
    {{"一床的宽度","A bed's width"},
     {{"试抬那晚","The trial lift"},{"撤下护栏","Rails lowered"}},
     {{"尾轮","Rear wheel"},{"床边把手","Bed handle"},{"桥墩","Pier"}},
     {"找出第一次试抬时，最先撞上桥栏的部件。","What caught the rail first when they tried to carry the bed?"},
     {"床轮没有出轨。对照两幅图，在黄漆刚刚蹭掉的地方停住。","The wheel stayed on track. Stop at the first fresh scratch of yellow paint."},
     {"两侧的木把手会卡住。林在纸上把「锯掉」划掉了，旁边写着「别锯。护士抬我们的时候，手要放在这里。」后来他画出了能收起的栏杆。",
      "The grips catch. Lin crossed out ‘Saw them off’. Beside it, ‘Don't. Where would the nurses put their hands?’ Below that, a new drawing of folding rails."},4,1},
    {{"绿光的去向","The stray green beam"},
     {{"井底信号镜","Well mirror"},{"缆房接收镜","Cable station"}},
     {{"井边提灯","Lamp"},{"转镜","Pivot"},{"卸货窗","Unload shutter"}},
     {"井边第三次闪光时，哪一扇窗把报平安变成了卸货令？","Which shutter reads the third flash from the well as a command to unload?"},
     {"第一次是第 2 格。隔一格闪一次。最后一次，右窗的三枚销同时缩了进去。","The first flash is frame 2. Skip one frame each time. Watch the three catches on the right."},
     {"穗按着哥哥教的次序打灯。货索那头，第三道光让最后一枚销缩了进去。缆匠照规矩卸下滤箱。那本该是送去救人的东西。",
      "Sui used her brother's signal. The third flash released the last catch on the freight line. The crew unloaded the filter exactly as trained. The pump never got it."},5,2},
    {{"收手","The release"},
     {{"你的检修手势","Your test gesture"},{"代行偶的蜡槽","Proxy roll"}},
     {{"复位齿","Reset tooth"},{"压杆","Lever"},{"瓷手","Porcelain hand"}},
     {"手已经松开，开关却不再复位。找出最先被人改过的零件。","Your hand lets go. The switch stays down. Find the first altered part."},
     {"两个轮子的齿原先一样高。左边的转轮露出切口时，杆还没有落下。","Watch the wheel before the lever drops. A flat spot appears on the left."},
     {"锉平的一齿先转到压杆下，才轮到你留下的动作。有人在你到场前就改好了机器。可那一声「下街已经走完」，你没有下去看。",
      "The flat tooth comes round before the lever drops. Someone had prepared the machine before you arrived. But when they told you Downbell was empty you didn't go and see."},2,0},
    {{"松手以前","Before he let go"},
     {{"末船的铜筒","Last ferry"},{"手轮边的残影","At the gate wheel"}},
     {{"船缆","Hawser"},{"腕绳","Wrist loop"},{"闸齿","Gate teeth"}},
     {"找出船尾刚离开闸齿时，闸工仍然握紧的那一处。","What did he hold tight until the stern cleared the teeth?"},
     {"从尾栏离开铁齿的第一格往中间看。红绳又在腕上绕了一圈。","Stop when the stern rail first clears the teeth. Look for the extra red loop at the centre."},
     {"甲板上有人伸手。阿禾本来够得着。他低头看见一截襁褓还在铁齿下，才把绳绕上第二圈。船尾过去了。那只手还留在船外，等他来拉。",
      "A hand reaches down. Ahe could have taken it. Then he sees the baby's blanket still beneath the teeth and loops his wrist again. The stern passes. The hand stays out, waiting."},6,1}
};
static_assert(std::size(plates)==scenes);
}
const Exposure& plate(int i){return plates[std::clamp(i,0,scenes-1)];}
bool paired(const Save&s,int id){return id>=0&&id<scenes&&(s.bell.paired&bit(id));}
bool ready(const Save&s,int id){
    switch(id){
    case 0:return s.bell.fixed(Fork);
    case 1:return s.bell.fixed(Winch)&&s.bosses[0];
    case 2:return (s.bell.district&(west::Bedside|west::Fitted))==(west::Bedside|west::Fitted);
    case 3:return s.city.book[65].complete&&s.bell.fixed(Mirror);
    case 4:return s.city.book[103].complete&&s.bell.fixed(Cam);
    case 5:return s.city.book[114].complete&&s.bell.fixed(Choir);
    default:return false;
    }
}
bool admissible(const Save& s){
    if(s.bell.paired<0||s.bell.paired>=bit(scenes))return false;
    for(int i=0;i<scenes;i++)if(paired(s,i)&&!ready(s,i))return false;
    return true;
}
int readyCount(const Save& s){
    int n=0;
    for(int i=0;i<scenes;i++)n+=ready(s,i)&&!paired(s,i);
    return n;
}
std::string needed(const Game&g,int id){
    auto t=[&](const char*cn,const char*en){return city::tr(g,cn,en);};
    auto line=[](bool on){return on?" +   ":" -   ";};
    if(id==2)return line(west::has(g,west::Bedside))+t("西渠 · 在灵界听十七床说话","West Cut / Listen at bed 17 in Spirit")+"\n"+
        line(west::has(g,west::Fitted))+t("放平西渠的检修桥","Lower the service bridge");
    int device=id==1?Winch:id==3?Mirror:id==4?Cam:id==5?Choir:Fork;
    std::string a=line(g.save.bell.fixed(device))+std::string(works(device).name.get(g.language))+"   /   "+works(device).place.get(g.language)+"\n";
    if(id==0)return a+line(true)+t("旅店的传令录音","The broadcast in the inn");
    if(id==1)return a+line(g.save.bosses[0])+t("打败灰烬守卫","Defeat the Cinder Warden");
    int page=id==3?65:id==4?103:114;
    return a+line(g.save.city.book[page].complete)+t("下街案卷 ","Downbell ")+city::caseTitle(g,page);
}
void revisit(Game&g,int id){
    if(!ready(g.save,id))return;
    auto& s=g.investigation;s={};s.page=Page::Replay;s.item=id;s.paused=true;
    if(paired(g.save,id)){
        const auto& a=plate(id);s.answer=s.cursor=a.object;s.scene=a.moment;
        s.val[0]=s.val[1]=bit(s.scene);
    }else s.val[0]=1;
    g.sound(16,.46f);
}

namespace {
void rewindInput(Game&g,const Input&in){
    auto& s=g.investigation;
    auto hit=[&](int x,int y,int w,int h){return in.mousePressed&&isPoint(in,x,y,w,h);};
    const auto& a=plate(s.item);
    auto back=[&](){int id=s.item;file(g,3);g.investigation.selection=id;};
    if(in.escPressed||in.rightMousePressed||in.casePressed||hit(548,7,82,28)){back();return;}
    bool lock=in.enterPressed||in.interactPressed||hit(496,315,122,32);
    if(s.answer>=0){
        if(lock)back();
        else if(in.shiftPressed||hit(22,315,138,32)){s.shade=!s.shade;g.sound(4,.4f);}
        else if(in.jumpPressed||hit(165,315,148,32)){s.answer=-1;s.scene=0;s.cursor=0;s.paused=true;s.mark=0;s.help=false;
            s.shade=false;s.age=0;s.val={};s.val[0]=1;s.attempts=0;s.returnFile=false;}
        return;
    }
    int was=s.scene;
    if(in.shiftPressed||hit(22,315,138,32)){
        s.shade=!s.shade;s.paused=true;s.mark=s.age=0;g.sound(4,.45f);
    }else if(in.healPressed||hit(359,315,126,32)){
        s.help=!s.help;s.paused=true;s.mark=0;g.sound(11,.36f);
    }else if(in.jumpPressed||hit(165,315,148,32)){
        s.paused=!s.paused;s.age=s.mark=0;
    }else if(in.leftPressed||in.rightPressed){
        s.paused=true;s.scene=(s.scene+(in.leftPressed?stills-1:1))%stills;
    }else if(in.upPressed||in.downPressed){
        s.cursor=(s.cursor+(in.upPressed?2:1))%3;s.paused=true;s.mark=0;
    }else if(!lock){
        for(int j=0;j<stills;j++)if(hit(55+j*76,237,74,38)){s.scene=j;s.paused=true;}
        for(int j=0;j<3;j++)if(in.numberPressed[j]||hit(40+190*j,50,180,180)){
            s.cursor=j;s.mark=0;s.paused=true;
        }
        if(!s.paused&&s.age>=.88f){
            s.scene=(s.scene+1)%stills;s.age=0;
            if(!s.scene)s.paused=true;
        }
    }
    if(s.scene!=was){
        s.mark=s.age=0;s.pulse=.28f;
        bool tap=s.item==0&&s.shade&&(s.scene==2||s.scene==3||s.scene==5);
        g.sound(tap?19:16,tap?.60f:.24f);
    }
    s.val[s.shade]|=bit(s.scene);
    if(!lock)return;
    s.paused=true;
    if(!((s.val[0]&s.val[1])&bit(s.scene))){
        s.mark=2.f;s.sequence=0;g.sound(11,.44f);return;
    }
    if(s.scene!=a.moment||s.cursor!=a.object){
        s.mark=2.75f;++s.attempts;
        s.sequence=s.scene==a.moment?1:s.scene<a.moment?2:3;
        g.sound(6,.45f);return;
    }
    s.answer=a.object;g.sound(12,.82f);
    if(!paired(g.save,s.item)){
        g.save.bell.paired|=bit(s.item);g.save.shards+=32;g.writeSave();
        s.returnFile=true;
    }
}
}
