// Bellward paired counterweights survived the palace. The ironwork in
// one world can be moved only by putting weight on the corresponding
// brass shoe in the other. Gates cut EDGES, never floor cells. A person
// can therefore always retrace a step, even when the second gate shuts.
namespace {
constexpr Gallery walks[]={
    {{0,8},{8,0},
     {{511,0,0},{511,0,0}},{{0,0},{0,0}},
     {{0,1,6},{1,5,3},{0,5,2},{1,1,7}},4,
     {"第三响以前","Before the third stroke"},
     {{"砾  /  修桥工","Li  /  Bridgewright"},{"守钟队长  /  钟甲的主人","Captain  /  Inside the bell"}},
     {{"「我七岁那年，从这儿钻过去的。桥断了，底下有个人一直用肩膀顶着。我想把最后这根柱子给他换上。」",
       "'I crawled through here when I was seven. A man under the broken bridge held it up on his shoulder. I brought a post to take his place.'"},
      {"「伊文，别敲第三下。上头那孩子还没过去。」他看不见修桥工。你指了指老兵肩膀底下的铜踏板。",
       "'Iven, hold the third stroke. There's still a child on the bridge.' He cannot see the bridgewright. You point at the brass tread under his shoulder."}},
     {{"砾钉好柱子，又把栏杆装低了一寸。「七岁的人，最好不用踮脚，就能够到栏杆。」她把十三年前那道小手印留在了原处。",
       "Li lowers the rail by an inch. 'At seven you ought to reach the rail on flat feet.' She leaves her little handprint right where it was."},
      {"你在队长肩上拍了两下。他慢慢直起腰。「长这么高了？」铃舌落在你掌心。它轻得像一截小指头。",
       "Two taps on his shoulder. He straightens slowly. 'She's that tall now?' A clapper falls into your hand, as light as a child's finger."}},
     {"旧钟舌  ·  打断首领仪式时，定身延长 0.36 秒","Clapper  /  Sever a ritual to bind the boss for 0.36 s longer"}},
    {{0,8},{8,0},
     {{463,124,0},{511,56,0}},{{68,0},{16,0}},
     {{0,1,6},{1,5,3},{0,13,12},{1,2,7}},4,
     {"唱名册的空行","A rest in the roll call"},
     {{"岚  /  风箱学徒","Lan  /  Organ apprentice"},{"长纱后的领唱","The cantor behind the veil"}},
     {{"「每拉一次风箱，镜子里就有个孩子替我唱。我一直以为她喜欢。你看，她把嘴捂住了。」岚抱着琴管，想把风引到窗外。",
       "'When I pulled the bellows, a child sang for me in the glass. I thought she liked it. Look at her hands over her mouth.' Lan wants to pipe the wind outside."},
      {"「我把死者的名字全谱成了歌。孩子唱到最后，就会轮到她自己的。」领唱低头翻着谱子。最后一页还是满的。",
       "'I set the names of the dead to music. At the end comes the child's own name.' The cantor turns another leaf. Even the last page is full."}},
     {{"高窗吹进一片叶子，落在最后一行。岚把叶子压平，照着叶脉画了一段休止符。「她想唱的时候，自己会开口。」",
       "A leaf blows in through the high window. Lan presses it flat and copies its veins as a long rest. 'She can sing whenever she likes now.'"},
      {"领唱撕下尾页。薇没再唱。琴管里传来一声轻轻的呼气。镜上起了雾，雾里浮出一扇开向花园的窗。",
       "The cantor tears out the last page. Vey stops singing. A soft breath travels up the pipe. The glass mists over. A window opens on a garden in the mist."}},
     {"空琴管  ·  打断首领仪式时，额外恢复 12 魂能","Open pipe  /  Sever a ritual to restore 12 extra energy"}},
    {{0,26},{26,0},
     {{511,254,508},{31,252,480}},{{64,4},{4,64}},
     {{0,3,23},{1,13,8},{0,14,3},{1,1,10},{0,22,0}},5,
     {"第一双鞋","The first pair of shoes"},
     {{"铸魂师  /  王座背后","Soulsmith  /  Behind the throne"},{"阿斯特的女儿  /  长冬","Aster's daughter  /  Long winter"}},
     {{"王座后有条小楼梯。你手里的瓷片还是暖的。墙上画着一双赤脚，只有三寸长。楼梯尽头，一双小鞋搁在没有把手的门外。",
       "Behind the throne is a narrow stair. Your shard of porcelain is still warm. A child's bare feet are drawn on the wall. Her shoes lie outside a door without a handle."},
      {"「父亲叫瓷人给我捂脚。我想自己走一走。他听不见了。」小女孩用脚尖碰了碰踏板，墙的另一面传来齿轮的声音。",
       "'Father told the china man to warm my feet. I wanted to walk a little. He couldn't hear me anymore.' She tries the tread with her toes. Gears turn beyond the wall."}},
     {{"你把小鞋推到门里。瓷片凉下来了。最后一道王令的背面，是个父亲量鞋样时画的一对歪歪扭扭的脚印。",
       "You slide the shoes inside. The china cools. On the back of the last royal order, two crooked footprints where a father measured for a pair of shoes."},
      {"她迈了一步，仔细看了看雪里的脚印，然后又迈了一步。她把最后两样东西留给你。一只装过炭的暖炉，还有开门的钥匙。",
       "She takes a step, studies the print in the snow, then takes another. She leaves a little foot warmer and the key to the door."}},
     {"白瓷暖炉  ·  打断首领仪式时，恢复 8 生命","Foot warmer  /  Sever a ritual to restore 8 health"}}
};
static_assert(std::size(walks)==gateCount);
constexpr int encode(int a,int b){return 1+a+b*gateNodes;}
}
const Gallery& gallery(int i){return walks[std::clamp(i,0,gateCount-1)];}
int anchor(const Memorial&m,int i,bool spirit){
    int n=m.crossings[i];
    if(!n)return gallery(i).start[int(spirit)];
    return spirit?(n-1)/gateNodes:(n-1)%gateNodes;
}
bool unlocked(const Memorial&m,int i){
    auto& a=gallery(i);
    return m.crossings[i]==encode(a.exit[0],a.exit[1]);
}
bool usable(const Gallery& a,int realm,int pos){
    return pos>=0&&pos<gateNodes&&(a.deck[realm][pos/9]&mark(pos%9));
}
int latch(const Gallery&a,int realm,int pos,int delta){
    if(std::abs(delta)!=1)return -1;
    for(int i=0;i<a.count;i++){
        auto b=a.bars[i];
        if(b.realm==realm&&b.edge==std::min(pos,pos+delta))return i;
    }
    return -1;
}
bool walk(const Gallery&a,int realm,int pos,int other,int delta){
    int next=pos+delta;
    if(!usable(a,realm,next)||!usable(a,realm,pos))return false;
    if(std::abs(delta)==9)return a.ladder[realm][std::min(pos,next)/9]&mark(pos%9);
    if(std::abs(delta)!=1||next/9!=pos/9)return false;
    int gate=latch(a,realm,pos,delta);
    return gate<0||a.bars[gate].plate==other;
}
int pathHint(const Memorial&m,int i,bool side){
    // Search both positions AND the currently visible world. Changing
    // worlds is one move. This also handles players returning mid-crossing.
    if(unlocked(m,i))return 0;
    constexpr int states=gateNodes*gateNodes*2;
    struct Node {int pos[2],side,first;};
    std::array<Node,states> todo;
    bool seen[states]{};
    int from=0,n=0;
    auto push=[&](Node z){
        int key=(z.pos[0]+z.pos[1]*gateNodes)*2+z.side;
        if(!seen[key]){seen[key]=true;todo[n++]=z;}
    };
    const auto& a=gallery(i);
    push({{anchor(m,i,0),anchor(m,i,1)},int(side),0});
    while(from<n){
        Node z=todo[from++];
        if(z.pos[0]==a.exit[0]&&z.pos[1]==a.exit[1])return z.first;
        for(int delta:{1,-1,9,-9,changeSide}){
            Node step=z;
            if(delta==changeSide)step.side=1-step.side;
            else if(walk(a,z.side,z.pos[z.side],z.pos[1-z.side],delta))step.pos[z.side]+=delta;
            else continue;
            if(!step.first)step.first=delta;
            push(step);
        }
    }
    return 0;
}
std::string crossingLine(const Game&g,int i){
    const auto& a=gallery(i);int side=int(g.spirit);
    if(!unlocked(g.save.funerals,i))return w(g,a.intro[side]);
    if(i==0&&g.spirit&&g.save.storyFlags[8])return t(g,
        "你在他手里写下伊文的名字。「那晚两声钟，第一声是我教他敲的。第二声那么轻，他是怕惊醒我。」",
        "You write Iven's name on his palm. 'The first stroke was as I taught him. That soft second one? He was afraid of waking me.'");
    if(i==1&&g.spirit&&g.save.storyFlags[5])return t(g,
        "领唱找到了歌谱上那一行空白。薇已经自己取了名字。她要把那个名字唱给谁听，不必再由领唱来定。",
        "The cantor finds the empty line. Vey has chosen a name. Whom she sings it to is hers to decide.");
    if(i==2&&!g.spirit){
        switch(g.save.endingOutcome){
        case 2:return t(g,"你把小鞋推到门里。通向城外的路上多了一行脚印。你掩上门。门闩留在雪地里，谁都可以拿走。",
                           "You slide the shoes inside. Fresh prints lead out of town. You leave the bolt in the snow where anyone can pick it up.");
        case 3:return t(g,"你把小鞋推到门里。要守炉的人，迟早得学会听见一个小孩说冷。也得听见她说，够了，我要出去了。",
                           "You slide the shoes inside. A keeper must hear when a child says she is cold. And when she says she is warm enough to go.");
        case 4:return t(g,"你把小鞋推到门里。城里亮起一扇扇窗。没人替她挑哪一家。有人把门推开，在台阶上给她让了个位子。",
                           "You slide the shoes inside. Windows light up across the city. Nobody picks one for her. A door opens. Someone makes room on the step.");
        }
    }
    return w(g,a.after[side]);
}
std::string inscription(const Game&g,const Object&o,bool title){
    const auto& s=o.label;
    int id=s=="THE BELL'S WARNING"||s=="THE WARDEN'S SEAL"?0:
           s=="MIRROR LITURGY"||s=="THE CHOIR'S SEAL"?1:
           s=="THE EMPTY THRONE"||s=="THE CROWN'S SEAL"?2:-1;
    if(id<0||!g.save.bosses[id])return title?s:o.text;
    const bool fixed=unlocked(g.save.funerals,id);
    if(title)return w(g,gallery(id).name)+(fixed?t(g,"  ·  双门已开","  /  Both open"):t(g,"  ·  门内","  /  Inside"));
    if(id==1&&o.x>6200){
        if(!fixed)return t(g,"这根管子从大教堂东边的城门一路通到这里。里面有一片叶子。",
                            "This pipe runs all the way from the east door of the Cathedral. A leaf inside.");
        return g.spirit?t(g,"叶子顺着铜管飞了出来。隔着两条街，你听见领唱在给一个人伴奏。",
                         "A leaf flies out of the pipe. Two streets away the cantor is singing harmony for someone."):
                        t(g,"管口挂着一片干叶子。学徒给风箱接了根细管，连这里都听得见风琴了。",
                         "A dry leaf catches at the mouth of the pipe. The apprentice has carried the organ all the way here.");
    }
    if(fixed)return g.spirit?t(g,"旧桥在风里升高了三层。踩着余音过河，或按住下再跳，去看桥下的遗物。",
                                      "The echo of the bridge floats three steps higher. Down and jump to drop beneath it."):
                                  t(g,"桥已经补好了。脚下有下行的路。按住下再跳，就能穿过桥板。",
                                      "Fresh planks span the gap. Hold down and jump to slip through them.");
    switch(id){
    case 0:return g.spirit?t(g,"老兵一直撑着断桥。城门的铜环动了。站在拱门下按 E。","An old shoulder still bears the bridge. Press E beneath the arch."):
                              t(g,"有人在封条上钉了一把小锤。修桥工在城门底下等人搭把手。","A tiny hammer hangs on the seal. The bridgewright needs a hand under the arch.");
    case 1:
        return g.spirit?t(g,"门里有一行没唱完的谱子。一个女人在窄梯上来回踱步。","An unfinished bar. A woman paces the narrow stair inside the gate."):
                          t(g,"合唱停了，风箱还在响。去大教堂东门看看是谁拉着它。","The pipes have stopped. Someone still works the bellows in the east gate.");
    default:return g.spirit?t(g,"有个声音说冷。去王座后那座门，找一串小小的足印。","A little voice in the cold. Find the prints under the arch behind the throne."):
                                 t(g,"这只鞋是给谁做的？另一只还在王城东门内。","Who was this shoe made for? Its mate lies in the eastern gate.");
    }
}
namespace {
void thresholdInput(Game&g,const Input&in){
    auto& v=g.vigil;auto& m=g.save.funerals;
    int i=v.cursor,realm=int(g.spirit);
    auto& a=gallery(i);
    auto hit=[&](int x,int y,int w,int h){
        return in.mousePressed&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;
    };
    if(in.shiftPressed||hit(21,11,133,28)){
        if(!g.canShift()){v.notice=8;return;}
        g.spirit=!g.spirit;g.worldCooldown=.30f;v.arrival=.22f;
        v.gateKey=v.gateHint=v.notice=0;v.stride=v.repeat=0;g.sound(4,.45f);return;
    }
    if(unlocked(m,i)){
        if(in.enterPressed||in.interactPressed||hit(442,314,177,32))close(g);
        return;
    }
    if(in.harvestPressed||hit(479,12,93,27)){
        v.gateHint=pathHint(m,i,g.spirit);v.notice=0;g.sound(11,.4f);return;
    }
    int pos=anchor(m,i,g.spirit),other=anchor(m,i,!g.spirit);
    int d=in.rightPressed?1:in.leftPressed?-1:in.upPressed?9:in.downPressed?-9:0;
    if(!d)for(int step:{-9,-1,1,9}){
        if(!usable(a,realm,pos+step))continue;
        if(hit(gateX(pos+step)-31,gateY(pos+step)-42,63,57)){d=step;break;}
    }
    if(!d&&v.gateKey){
        int held=in.right?1:in.left?-1:in.up?9:in.down?-9:0;
        v.repeat-=g.dt;
        if(held!=v.gateKey)v.gateKey=0;
        else if(v.repeat<=0)d=held;
    }
    if(!d)return;
    if(!walk(a,realm,pos,other,d)){
        int b=latch(a,realm,pos,d);
        v.gateKey=0;v.notice=b<0?6:b+1;g.sound(5,.14f);return;
    }
    v.repeat=v.gateKey==d?.19f:.32f;v.gateKey=d;
    v.stepFrom=pos;v.stride=.14f;
    pos+=d;m.crossings[i]=realm?encode(other,pos):encode(pos,other);
    v.notice=v.gateHint=0;
    bool fixed=pos==a.exit[realm];
    for(int k=0;k<a.count;k++)if(a.bars[k].realm!=realm&&a.bars[k].plate==pos){
        fixed=true;v.notice=10+k;
    }
    if(unlocked(m,i)){
        v.gateKey=v.notice=0;
        g.sound(8);g.announceQuest(w(g,a.name)+"   /   "+w(g,a.gift));g.writeSave();
    }else if(fixed){
        v.gateKey=0;g.sound(7,.5f);g.writeSave();
    }else g.sound(11,.26f);
}
} // namespace
