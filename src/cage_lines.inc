// Sui's service line runs beside the court relay. It has no recorder.
// The cage crew and the patients in the west ward are two different groups.
namespace {
struct Run {
    Words title,fromInn,fromGate,first,second,arrive,answer;
};
constexpr Run calls[]={
    {{"没响的铃","The silent bell"},
     {"阿荻把窗台上六盏小油灯一字排开。「连穗一起下去七个。我把她那盏留在门口。你替我听一会儿行吗？」",
      "Adi lines up six lamps on the sill. ‘Seven went down, counting Sui. Hers is by the door. Would you listen for a bit?’"},
     {"「娘？……铸魂师？你醒啦！」穗在另一头喘气。「他们下去帮我顶住闸板。退路叫水截断了。上面那两个，看得见他们的灯吗？」",
      "‘Mum? Oh! You're awake!’ Sui is out of breath. ‘They came to hold the gate for me. Water cut them off. The first two. Can you see their lights?’"},
     {"「别急，还有一个。他把灯举起来了！」","‘Wait! One more. He's lifting his lamp!’"},
     {"「两个都进来了。把我们拉回白灯那头。」","‘Both in. Pull us back to the white lamp.’"},
     {"听筒里有一阵很大的响动。阿荻说，有个浑身是水的男人刚冲进旅店，抱着她转了一圈。他把第二个人也抱上了楼。",
      "A great clatter. Adi says a soaking wet man ran into the inn, picked her up and spun her round. Then he carried the other man upstairs."},
     {"「刚才铃没响，我还以为上面又没人了。」穗顿了顿。「这次要走，先跟我说一声。行吗？」",
      "‘The bell didn't ring. I thought there was no one up there again.’ A pause. ‘If you have to go this time, tell me first. All right?’"}},
    {{"钟卫的另一只手","The other hand"},
     {"「钟卫一松手，第二段绞索就能动了。」穗让你把脸贴到观测镜上。「你看，旁边还有根细一点的。」","‘When the Warden let go, the second cable came free.’ Sui directs you to the inspection glass. ‘See that thinner line?’"},
     {"「钟楼里的铁匠给它装过一根救生索。那两个人就是靠它吊着，才没让水卷走。」镜子里，绳上的两盏小灯正在晃。","‘The tower smith fitted a lifeline to its other hand. That's all that kept those two above water.’ Two lamps swing on the rope."},
     {"「这个我扶住了。把手还能扳回去，去接另一个。」","‘I've got this one. You can throw the lever back. Find the other.’"},
     {"「都上来了。回程要把岔道扳回来。」","‘Both aboard. Throw the points back on the way home.’"},
     {"第四个上来的人正是钟楼的铁匠。有人递给他一条毯子。他往手里看，手指蜷着，怎么也松不开。","The fourth man is the tower smith. Somebody offers him a blanket. He looks down at his hands. His fingers won't open."},
     {"穗说：「他不敢把绳子拴死，怕水涨上来，没法给同伴再提一截。你等会儿……好了，阿荻把他的手捂开了。」","Sui says, ‘He couldn't tie it off. If the water rose he'd have to pull his friend higher. Wait… there. They've warmed his hands enough to open them.’"}},
    {{"第七盏","The seventh light"},
     {"「歌声停了。换轨铃也听得清了。」穗敲了敲管子。「底下有两个人。一个是我师傅，另一个是……你听。」",
      "‘The singing stopped. I can hear the points again.’ Sui taps the line. ‘Two down here. My master, and… listen.’"},
     {"「告诉阿荻，我看着她闺女呢！」一个老太太中气十足。「先接我们俩。丫头能走检修梯，我这条腿可不成。」",
      "‘Tell Adi I'm watching her girl!’ An old woman in splendid voice. ‘Take us two first. Sui can climb the service ladder. My leg won't.’"},
     {"「她还在等她搭档。这个笼子能坐两个。」","‘Still waiting for the other one. Room for two.’"},
     {"「师傅，缩一下脚！好了，往白灯那头送。」","‘Feet in, master! There. Back to the white light.’"},
     {"阿荻隔着管子，一个名字一个名字地叫。六个人，六声「在」。然后她叫了第七个名字。你没有松开听筒。",
      "Adi calls the roll through the pipe. Six names, six answers. She calls the seventh. You keep the receiver to your ear."},
     {"很长一段时间，只有水声。终于，穗说，「在。娘，能叫他也答一声吗？」你贴近听筒。「我在。」",
      "For a long time there is only water. At last, ‘Here. Mum, will you ask him to answer too?’ You lean in. ‘I'm here.’"}}
};
const Run& run(const Game& g){return calls[std::clamp(g.investigation.item,0,trips-1)];}
}
std::string marker(const Game&g,int postId){
    if(g.spirit)return tr(g,"检修管 · 旧刻痕","Pipe / Old inscription");
    if(delivered(g)==6)return tr(g,"绿漆听筒 · 报平安","Green receiver / All safe");
    if(!ready(g))return tr(g,"绿漆听筒 · 回话","Green receiver / Check in");
    if(postId==0)return tr(g,"阿荻 · 接听检修管","Adi / Take the call");
    return tr(g,"绿漆听筒 · 接通二号闸","Green receiver / Gate Two");
}
std::string header(const Game&g,int trip){
    return calls[std::clamp(trip,0,trips-1)].title.get(g.language);
}
std::string caption(const Game&g){
    const auto& s=g.investigation;auto& a=run(g);int n=delivered(g);
    auto c=Cart::from(g.save.bell.cart);
    if(s.group==complete){
        if(g.save.city.outcome)
            return tr(g,"七盏灯全搬进了屋里。你问阿荻能不能叫穗来听。「她睡着了。」阿荻压低声音。「你下回自己来吧。门给你留着。」",
                        "All seven lamps are inside. You ask for Sui. ‘Asleep,’ whispers Adi. ‘Come in person next time. We'll leave the door open.’");
        return tr(g,"门外还剩一盏灯。阿荻说，「穗有检修梯能走。她说要把下街的制动锁死才肯回家。你陪她走一段吧。」",
                    "One light still outside. ‘Sui has a ladder out. She's going to lock the brake in Downbell. Walk with her a while, if you go.’");
    }
    if(s.group==blocked){
        if(n==2)return tr(g,"穗在管子里数你这头的脚步。「往东去，灰烬回廊。钟卫手里攥着吊笼的绞索。请你让它松开。小心，别砍断了。」",
                            "Sui listens to your footsteps. ‘East to Ashen Cloister. The Warden has the cable in its fist. Get it to let go. Don't cut it.’");
        return tr(g,"几个人在管子里齐声唱着同一个低音。阿荻好不容易才听清穗的声音。「帷幕教堂……叫他们停一下。听不见换轨铃，我不敢让人上车。」",
                    "A single low note in many voices. Adi can barely hear her. ‘Veil Cathedral… quiet them. I can't put people on if I can't hear the points.’");
    }
    if(s.group==arrival){
        if(s.item==2&&s.sequence&&g.save.city.outcome)
            return tr(g,"「在，娘。」穗吸了口气，笑出来。「闸锁好了。你能不能开一下后门？我两只手都腾不开，得扶着师傅。」",
                        "‘Here, Mum.’ A laugh. ‘Gate locked. Could you open the back door? I've got both hands full helping my master.’");
        return (s.sequence?a.answer:a.arrive).get(g.language);
    }
    if(s.group==briefing)return (s.sequence?a.fromGate:a.fromInn).get(g.language);
    if(s.mark>0)return tr(g,"那边的轨道不通。亮轨能走，有横闩的轨道要先换向。","No clear rail that way. Follow the light or throw the matching lever to open a latch.");
    if(s.sequence&&s.age<4)return (c.onboard==3?a.second:a.first).get(g.language);
    if(pickup(s.item,c)>=0)return tr(g,"灯下有人。把吊笼停稳，按 E 接人。","A worker under the light. Press E to help them aboard.");
    if(lever(s.item,c.pos)>=0)return tr(g,"按 E 扳动把手，同样标记的道岔会一起换向。","Press E to throw this lever. Every switch with the same mark will turn.");
    if(c.onboard==3)return c.pos==dock?tr(g,"两个人都到了。开门让他们上岸。","Both workers here. Open the door."):
        tr(g,"都上来了。带他们回最左边的白灯。","Both aboard. Return to the white lamp on the far left.");
    return s.item==0?tr(g,"沿亮轨靠近两盏黄灯，按 E 接人。两个人都上来再回左边的白灯。","Follow the rails. Press E to take on both workers at the gold lamps. Return to the white lamp on the left."):
        tr(g,"找到两盏黄灯。把手可以来回扳，每个把手只管相同标记的道岔。","Find both gold lamps. Each lever throws the switches with its mark. You can throw them back.");
}
std::string action(const Game&g){
    auto& s=g.investigation;
    if(s.group==control){
        auto c=Cart::from(g.save.bell.cart);
        if(pickup(s.item,c)>=0)return tr(g,"E   拉上吊笼","E   Board worker");
        if(lever(s.item,c.pos)>=0)return tr(g,"E   扳动把手","E   Throw lever");
        if(c.pos==dock&&c.onboard==3)return tr(g,"E   开门","E   Open door");
        return {};
    }
    if(s.group==briefing&&s.sequence)return tr(g,"E   握住摇柄","E   Take the crank");
    if(s.group==blocked||s.group==complete||(s.group==arrival&&s.sequence&&!ready(g)))
        return tr(g,"E   挂回听筒","E   Hang up");
    return tr(g,"E   继续听","E   Listen");
}
std::string hint(const Game&g){
    const auto& s=g.investigation;
    auto op=s.answer>=0&&s.answer<=Stop?Step(s.answer):guide(s.item,Cart::from(g.save.bell.cart));
    constexpr Words labels[]={{"W  向上","W  Up"},{"D  向右","D  Right"},{"S  向下","S  Down"},{"A  向左","A  Left"}};
    return op<Use?std::string(labels[op].get(g.language)):action(g);
}
std::string callout(const Game&g){
    auto& s=g.investigation;
    if(s.group==complete)return tr(g,"阿荻   /   暮钟旅店","ADI    /    DOWNBELL INN");
    if(s.group==arrival&&!s.sequence)return tr(g,"暮钟旅店   /   人已接回","DOWNBELL INN    /    LANDED");
    if(s.group==briefing&&!s.item&&!s.sequence)return tr(g,"阿荻   /   暮钟旅店","ADI    /    DOWNBELL INN");
    return tr(g,"穗   /   二号闸检修管","SUI    /    GATE TWO");
}
