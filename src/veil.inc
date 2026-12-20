// The living and their witnesses do not share a body. A site has one
// anchor, two occupants and a message that may be carried across the Veil.
namespace veil {
namespace {
using W=city::Words;
struct Pair {W host,other,title,voice,take,deliver,answer;};
constexpr Pair people[]={
 {{"莉丝","Lys"},{"安缇的残影","Antea's echo"},{"没剪断的红线","Uncut thread"},
  {"莉丝的针篮还在。一个袖口打着双结的女人向你摊开手。「我是她姐姐。她替我补过这件衣裳。告诉她，最后那一针，我自己来。」","A woman with a double knot on her cuff opens her hand over Lys's basket. 'I'm her sister. She mended this sleeve. Tell her I'll do the last stitch myself.'"},
  {"记住袖口的双结","Remember the double knot"},{"转告安缇想自己缝完最后一针","Tell Lys who wants the last stitch"},
  {"莉丝摸出针篮底下的旧顶针。「她怕疼，连顶针都得垫一层布。我给她缝了整整十三年的袖口。」她终于剪断了那条红线。","Lys finds an old thimble in the basket. 'Always had to pad it for her. I've been mending her sleeve for thirteen years.' At last she cuts the red thread."}},
 {{"伊文","Iven"},{"哨兵洛安","Loan, the sentry"},{"没人接的岗","The watch that never changed"},
  {"「伊文不会说话。上岗前他在石板角上画朵小花，意思是路上平安。那天我只顾着跑，没看见他给我画了什么。」","'Iven can't speak. He draws a flower on his slate for a safe watch. That day I ran. I never looked to see what he drew.'"},
  {"记下哨兵的营号","Remember the sentry's number"},{"在石板上写下洛安的营号","Chalk Loan's number"},
  {"伊文把石板翻过去。整面石板只有一朵花。花瓣已经被手掌磨得发亮。","Iven turns the slate over. A single flower fills the back. His palm has polished the petals smooth."}},
 {{"奈瑞丝","Neris"},{"守库人莎弥","Sami, keeper of keys"},{"退回的钥匙","Returned key"},
  {"「水涌进档案库，我从里面锁了闸板。这样阅览室的人还能从楼梯走。奈瑞丝以为我带着钥匙跑了。你去摸摸门缝。」","‘I locked the flood door from inside the stacks so the readers could take the stairs. Neris thought I'd run off with the key. Feel in the gap.’"},
  {"记住钥匙的位置","Remember where the key fell"},{"告诉奈瑞丝谁留在门内","Tell Neris who stayed inside"},
  {"奈瑞丝从门缝钩出锈钥匙，摆在记录上。「我写的是弃岗。得改两处。她守住了哪扇门，还有谁没去换她。」","Neris hooks out the rusted key and lays it on the record. ‘Desertion, I wrote. Two corrections. Which door she held. And who failed to relieve her.’"}},
 {{"薇","Vey"},{"蒙纱的立镜","Shrouded mirror"},{"只抄了半首的谱","An unfinished song"},
  {"立镜上映着一行练声用的旧谱。「薇，唱到低钟的音高，停住，等刻片针落下。」底下多出一段用指甲划的尾声。","Practice notes in the glass. ‘Vey, hold the low bell's note until the cutter drops.’ Underneath, a coda scratched with a fingernail."},
  {"抄下没唱过的尾声","Copy the coda"},{"把最后几小节念给薇听","Read the missing bars to Vey"},
  {"「这是我自己编的。每次唱到这里，他们就蒙上镜子。你别走，我想试试看，唱完以后还能不能开口。」歌停了一会儿。她轻声说，晚安。","'I wrote that bit. They always covered me up. Stay. I want to see if I can still speak when the song ends.' Silence. Then, very softly, goodnight."}},
 {{"奥伦","Orun"},{"根中的老医师","The physician in the roots"},{"第二个季节","A second season"},
  {"「奥伦问过我愿不愿意再活一季。我说等梨花落完。那棵树在地底，看不见春天。替我告诉他，花落完了。」","'Orun offered me another season. Until the pear blossom falls, I said. This tree can't see spring down here. Tell him the last petal fell.'"},
  {"记下医师的遗愿","Remember his request"},{"告诉奥伦梨花已经落尽","Tell Orun the blossom has fallen"},
  {"奥伦把铲子插进土里。「他教我分辨伤口和新芽。我懂他的意思。」他解开根上的绑带，把那一小块地方留空。","Orun sets his spade down. 'He taught me to tell a bud from a wound. I understand.' He unbinds the roots and leaves that patch bare."}},
 {{"无烬见证者","The Witness"},{"炉匠骆闻","Wen, the fitter"},{"瓷手上的缺口","A chip in porcelain"},
  {"「有一次煤架塌了，那个瓷人用手替我挡了一下。我说要给它补好。可等我回来，它已经被封进了初炉。」","'When the coal rack fell the porcelain one caught it on its hand. I said I'd fix it. By the time I got back they'd sealed it in the kiln.'"},
  {"记下骆闻的修补手法","Remember Wen's technique"},{"替骆闻补好瓷手","Mend the Witness's hand"},
  {"「我留着这个缺口，是为了认出他。」见证者握了握修好的手。「现在我也记得你的手了。」","'I kept the chip so I'd know him.' The Witness flexes the repaired hand. 'Now I'll know your hands too.'"}},
 {{"玛尔","Mal"},{"渡口系缆桩","A mooring post"},{"同一条船","One boat"},
  {"留在岸边的只有一条湿绳。绳尾打了两个结。渡口木牌说，第二个结是船工给岸上的人留的，见到它，就知道船还会回来。","Only a wet rope remains. Two knots. The quay sign says a ferryman ties the second for the ones on shore. It means the boat is coming back."},
  {"记住第二个绳结","Remember the second knot"},{"把第二个结的打法比给玛尔看","Show Mal the return knot"},
  {"玛尔的提灯往岸上照了照。「我以前怕给人空欢喜，后来才懂，他们要等的不是我。是下一条船也能来。」","Mal turns his lantern towards the bank. 'I feared giving false hope. They weren't waiting for me. They needed to know the crossing would stay open.'"}},
 {{"瑟拉","Sera"},{"刮空的石碑","Scraped stone"},{"刻痕的尽头","The last cut"},
  {"石碑被刮去一层，雨水却沿着旧字的笔画往下淌。你用指尖描出「自愿」两个字。下面留着一枚磨断的刻刀头。","Rain runs along letters scraped off the stone. Your finger traces the words 'by consent'. A broken engraving tool lies below."},
  {"记住断刀留下的笔势","Memorise the strokes"},{"替瑟拉描出那两个字","Trace the word for Sera"},
  {"「刮去那两个字，要一把新刀。刻回去，断刀就够了。」你照着记下的刀痕落笔。灵界的字重新在雨里显现。","'It took a new blade to scrape those words away. A broken one can put them back.' You retrace the cuts. Letters return in the rain."}}
};
std::string say(const Game&g,W p){return p.get(g.language);}
}
#include "replies.inc"
// Changing focus at an anchor never selects an answer, accepts a task
// or grants the movement bonuses of a combat shift.
bool listenAcross(Game&g){
    if(!g.canShift()){g.sound(5,.18f);return false;}
    g.spirit=!g.spirit;g.worldCooldown=.27f;g.attackBuffer=g.jumpBuffer=0;
    g.sound(4,.57f);
    if(g.mode==Mode::Dialogue){
        int id=g.npcId%8;
        g.npcId=id+(absent(g,id)?8:0);g.dialogueNode=0;g.selected=0;
    }
    return true;
}
std::string counterpart(const Game&g,int i){return say(g,people[i].other);}
std::string occupant(const Game&g,int i,bool spirit){
    return spirit==shade(i)?say(g,people[i].host):counterpart(g,i);
}
std::string label(const Game&g,const Object&o){
    int i=o.id;
    auto& m=g.save.funerals;
    std::string s=occupant(g,i,g.spirit);
    if(!absent(g,i)&&((m.heard&~m.relayed)&(1<<i)))return s+city::tr(g," · 转交"," / Deliver");
    if(absent(g,i))s+=shade(i)?city::tr(g,"  /  Q 见","  /  Q for ")+say(g,people[i].host):
                              city::tr(g,"  /  Q 回物界","  /  Q to Matter");
    return s;
}
DialogueView alternative(const Game&g,int i){
    auto& p=people[i];
    bool taken=(g.save.funerals.heard&(1<<i))!=0;
    std::string action=city::tr(g,"合上记忆","Leave");
    DialogueView v{say(g,p.other),say(g,p.title),say(g,p.voice),{action}};
    if(g.save.funerals.relayed&(1<<i))v.text=say(g,echoes[i]);
    if(!taken)v.options.insert(v.options.begin(),say(g,p.take));
    else v.options[0]=city::tr(g,"合上记忆","Leave");
    return v;
}
bool pending(const Game&g){
    auto& m=g.save.funerals;
    return g.npcId>=0&&g.npcId<8&&((m.heard&~m.relayed)&(1<<g.npcId));
}
void carry(Game&g,int choice){
    int i=g.npcId-8;
    auto& m=g.save.funerals;
    g.mode=Mode::Playing;
    if(choice||m.heard&(1<<i))return;
    m.heard|=1<<i;g.save.trackedQuest=13;
    g.announceQuest(city::tr(g,"隔界捎信    Q 换界，交给","Across the Veil    Q to reach ")+say(g,people[i].host));
    g.writeSave();
}
void relay(Game&g){
    auto& m=g.save.funerals;int i=g.npcId;
    g.dialogueNode=9;g.selected=0;
    m.relayed|=1<<i;
    constexpr int gifts[]={pack::Flax,pack::Iron,pack::Crystal,pack::Ether,pack::Lily,pack::Silver,pack::Jade,pack::Cinder};
    pack::give(g,gifts[i],3,false);g.save.shards+=16;
    if(m.relayed==255)g.announceQuest(city::tr(g,"隔界捎信    从此换界时恢复 4 魂能","Across the Veil   /   Shifting now restores 4 energy"));
    else g.announceQuest(say(g,people[i].title)+"    +16    "+pack::name(g,pack::Group::Goods,gifts[i])+" ×3");
    g.writeSave();
}
QuestView letters(const Game&g){
    auto& m=g.save.funerals;QuestView q;q.id=13;
    q.title=city::tr(g,"隔界捎信","ACROSS THE VEIL");
    q.reward=city::tr(g,"每封 16 魂屑和物资。送齐后换界恢复 4 魂能。","16 shards and goods per letter. All eight restore 4 energy per shift.");
    int total=0;
    for(int x=m.relayed;x;x&=x-1)total++;
    q.state=total==8?QuestState::Completed:QuestState::Active;
    q.objective=city::tr(g,"已转交  ","Delivered  ")+std::to_string(total)+" / 8";
    if(total==8)return q;
    int todo=m.heard&~m.relayed;int i=0;
    while(i<7&& !((todo?todo:~m.heard)&(1<<i)))++i;
    q.objective+=todo?city::tr(g,"   送往   ","   Take to   ")+say(g,people[i].host):
            city::tr(g,"   寻找   ","   Find   ")+counterpart(g,i);
    q.objective+=city::tr(g,"。在同一处换界，找到另一端。",". Shift at that same spot to reach the other side.");
    pointTo(q,g,0,ObjectKind::Npc,i);q.realm=1+int(todo?shade(i):!shade(i));return q;
}
#include "aftervoices.inc"
} // namespace veil
