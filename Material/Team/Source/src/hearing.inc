// Optional confrontation at the first rest of the final five cases.
// A family's copy and the operating record show different parts of the truth.
namespace {
struct Test {
    Words label,show,reply;
};
constexpr Test subjects[]={
    {{"撤空许可里的两声轻响","The two taps in the clearance"},
     {"你把两张铜片放在桌上，同时转动。两架音叉先后掉下来，第二声完全重合。","You start both cylinders. A fork drops on each. The second tap lands in perfect unison."},
     {"「那孩子每次试音都把我赶到门外，嫌我的靴子响。那天他也赶了。我在门外听着，等他念到『准许』。」","“He always put me outside for tests. My boots were too loud. That day too. I stood outside waiting for him to say ‘clear’.”"}},
    {{"从西渠调走的车","Where the wagons went"},
     {"「他们要调车运炮。你在下面批了『准』。后来为什么又说车在路上？」","“They took the wagons for the guns. You approved it. Why tell us the wagons were on the way?”"},
     {"「援军说夜里归还。我只把前半句写给了疗所。后半句是，如果桥还在。」他把杯口转了半圈。「桥早就没了。」","“The army said they'd be back by dark. I gave the ward half the message. The rest was ‘if the bridge holds’.” He turns the cup. “It had already fallen.”"}},
    {{"林没收到的信","The letter Lin never opened"},
     {"「你告诉儿子，你会亲自试抬。为什么这封信还压在放水令底下？」","“You wrote that you'd try carrying the bed yourself. Why was the letter still under the order?”"},
     {"「他送过我一张图。我在信纸背面临摹了好多年。等我终于把那座山画得像样了，信已经没有地方可寄了。」","“He drew me a map once. For years I tried to put it on the back of that letter. When I finally had it right, there was no one to send it to.”"}},
    {{"那根接入唱堂的线","The line into the choir"},
     {"你把自己的接线钳放到剑旁。「我也有一句没跟人说过的话。那天，下街有没有走空，我没亲自去看。」","You set your pliers beside his sword. “Here is what I never told anyone. I didn't go down to check, either.”"},
     {"「你要写『没去看』，就把我那句『看过了』也写上。」赫岚把姓名签在空白处。「代行偶只能照着做。换界时别急着出手。让它先学会你的停顿。」","“Put my ‘I checked’ beside your ‘I didn't’.” Harlan signs. “The proxy copies you. Shift while it winds up. Let it learn what it is to hesitate.”"}}
};
constexpr Test boat={
    {"西渠第一船的交接簿","The first boat's transfer book"},
    {"你翻到柳的交接簿。十二个床号。最后一个旁边，画着一座山。「林画在墙上的那条路走得通。」","You open Willow's book. Twelve beds. A hill beside the last. “The route Lin drew worked.”"},
    {"「他问过我能不能躺下来量一次。我怕弄脏军服。」他把书转向穗。「我那时以为从水里救过一个孩子，就够资格替所有孩子说话了。」","“He asked me to lie down and test it. I didn't want to dirty my coat.” He turns the book to Sui. “I saved one child. I thought I could speak for all of them.”"}};
const Test& subject(const Game& g,int k){
    return k==2&&west::has(g,west::Safe)?boat:subjects[std::clamp(k,0,3)];
}
}
bool deposed(const Game& g){return (g.save.bell.hearing&8)!=0;}
std::string hearingLine(const Game& g,int k,int part){
    auto& a=subject(g,k);return (part==0?a.label:part==1?a.show:a.reply).get(g.language);
}
void questionMarshal(Game& g){
    if(!city::isActive(g)||g.save.city.current<115||g.spirit||g.save.city.outcome)return;
    auto& s=g.investigation;s={};s.page=Page::Hearing;s.selection=0;
    while(s.selection<3&&(g.save.bell.hearing&bit(s.selection)))++s.selection;
    g.sound(17,.42f);
}
void hearingInput(Game& g,const Input& in){
    auto& s=g.investigation;
    int& marks=g.save.bell.hearing;
    if(in.escPressed||in.rightMousePressed||(in.mousePressed&&isPoint(in,510,318,123,42))){
        g.player.invuln=std::max(g.player.invuln,.46f);leave(g);return;
    }
    bool accept=in.enterPressed||in.interactPressed;
    if(!s.scene){
        if(in.upPressed||in.downPressed){
            s.selection=(s.selection+(in.downPressed?1:3))%4;s.mark=0;g.sound(11,.48f);
        }
        for(int i=0;i<4;i++)if((in.mousePressed||in.mouseMoved)&&isPoint(in,38,146+i*37,323,34)){
            s.selection=i;accept=accept||in.mousePressed;
        }
        if(!accept)return;
        if(s.selection==3&&(marks&7)!=7){s.mark=3;g.sound(11,.5f);return;}
        s.scene=1;s.age=0;s.mark=0;g.sound(17,.43f);return;
    }
    if(in.leftPressed){--s.scene;s.age=0;return;}
    if(!(accept||in.rightPressed||in.mousePressed))return;
    if(s.scene==1){s.scene=2;g.sound(18,.49f);s.age=0;return;}
    bool first=!(marks&bit(s.selection));
    marks|=bit(s.selection);
    if(first){
        if(s.selection==3){
            g.sound(22);g.announceQuest(city::tr(g,"供词已签。代行偶模仿时，换界让它迟疑。","Deposition signed. Shift while the proxy copies you."));
        }
        g.writeSave();
    }
    s.scene=0;s.age=0;
    for(int i=0;i<4;i++)if(!(marks&bit(i))){s.selection=i;return;}
    if(first){g.player.invuln=1;leave(g);}
}
