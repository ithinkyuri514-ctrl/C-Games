namespace {
struct WordAtTheQuay{city::Words ask,body,discovered;};
// The neighbours can remember an ordinary moment without giving away the
// discovery at the next gate. Ghosts never report a post-mortem observation.
constexpr WordAtTheQuay neighbours[]={
 {{"我听见棠了。能把她带回来吗？","I heard Tang. Can I bring her back?"},
  {"莉丝把针放下了。「那年给你缝第一针时，底下还有脉搏。今晚也是。棠没有了。」她没去碰那条鱼。「要是见到她，你们好好说会儿话。」","Lys puts down the needle. “That first stitch, there was a pulse under it. There is tonight too. Tang's stopped.” She leaves the fish alone. “If you see her, take time to talk.”"},
  {"莉丝把我按回椅子，等我把话说完。「好。我替你看了十三年的脉。这还是头一次，听你自己说想活。」","Lys sits me down and lets me finish. “I've checked your pulse for thirteen years. It's the first time I've heard you say you want to live.”"}},
 {{"棠来过钟楼吗？","Was Tang ever at this tower?"},
  {"伊文拿过铜鱼，放在石板上描了一圈，又在旁边画了第二条。鱼尾系在两个不同的地方。一头画着船，一头是他的钟。","Iven traces my brass fish twice on the slate. He ties the two tails to different things. A boat and his bell."},
  {"他比了比鱼眼的位置，特意抹掉一个。又写：「那条扔不得。它给我们领过路。」","He rubs out one of the eyes. Writes beneath it. KEEP THAT ONE. IT LED US OUT."}},
 {{"能查到她的船号吗？","Can we find her boat number?"},
  {"「在修船匠那一栏找不到。你等等。」奈瑞丝踩上了最高一级凳子。「她那年考过了，是领航员。」","“She isn't listed with the boatwrights. Wait.” Neris climbs to the top shelf. “She passed the examination that year. Look under Pilots.”"},
  {"「七号引船。出港一次，回港零次。」她往下指了指。家属栏里有我的名字，写歪了，像是挤上去的。","“Pilot Seven. One departure, no return.” She points below. My name has been squeezed into the narrow space for next of kin."}},
 {{"能不能再听一次她的声音？","Could I hear her voice again?"},
  {"「我只听得见从闸里传进来的声音。有人敲了两下管子，叫我把耳朵贴上去。」薇蹲下来，等我也蹲下。","“I only heard what came through from the gate. Someone tapped twice for me to put my ear to the pipe.” Vey crouches, waiting for me to do the same."},
  {"里面传来一阵咚咚的响声。我认出来了。棠总爱把凿柄抵在牙齿上，因为她嫌那两只手不够用。","Two muffled knocks. I know the sound. Tang always held her chisel between her teeth. She said two hands were far too few."}},
 {{"她那双桨，用的是什么木料？","What wood did she use for our oars?"},
  {"「白榆。她还专程来问，木头老了，身上的伤会不会长好。你猜我怎么说？」","“White elm. She asked if the old wounds in the wood would ever heal. Guess what I told her.”"},
  {"「你看这个节疤。树一辈子都带着它。一圈，一圈，后来那些年轮就全绕着它长。」","“See this knot? It's there for the life of the tree. Ring after ring, all those years grow round it.”"}},
 {{"查七号引船的最后一道令。","Last order to Pilot Seven."},
  {"瓷偶咬住铜牌。「七号引船，原地待命。领航员确认。等待解令。」它张开嘴，等我把铜牌取走。","The figure bites the brass plate. “Pilot Seven, hold position. Acknowledged by pilot. Await relief order.” It opens its mouth for me to take the plate back."},
  {"瓷偶在空白的指令纸上压出日期。今天。七号引船的最后一行终于有了句号。","The figure stamps a date on the empty slip. Today. A full stop at the end of Pilot Seven's last line."}},
 {{"你的船头为什么绑着两根绳？","Why two ropes on your bow?"},
  {"「我扔给岸上一根。另一根先扔到我船上来了。绳头挂着你手里那样的鱼。」","“I threw one to the bank. Somebody else got to me first with the other one. A fish on the end, just like yours.”"},
  {"「棠喊，把篮子往中间放。生怕雨淋着那个娃娃。自己一身全湿透了。」他把船头的空地方指给我看。","“Tang yelled to move the basket inboard. So worried about the rain on that baby. Soaked to the skin herself.” He shows me the space in the bow."}},
 {{"同一条令，能扣住亡者多久？","How long can an order hold the dead?"},
  {"「原来只能留到换班。我们把换班托付给王冠机，因为它从来不睡。现在我多希望它能睡一觉。」","“Till relief came. We left the roster to the Crown because it never slept. Now I'd give anything to see it close its eyes.”"},
  {"「解了呀。」瑟拉仰着脸站了一会儿。「以前我想走，脖子后头就像有人提住了衣领。现在只是风。」","“It's gone.” Sera tips her head back. “Before, when I tried to leave, I felt a hand on my collar. Now there's only wind.”"}}
};
bool hasNews(const Game& g,int id){
    const auto& s=g.save;
    switch(id){
        case 1:case 2:case 6:return s.bosses[0];
        case 3:case 4:return s.bosses[1]||s.bell.home.keepsakes;
        default:return s.bosses[2];
    }
}
int askAt(const Game& g){return g.npcId==5&&!g.save.bosses[2]?3:2;}
void boatConversation(const Game& g,DialogueView& v){
    int id=g.npcId;
    const auto& m=neighbours[id];
    const auto& h=g.save.bell.home;
    if(g.dialogueNode==0){
        std::string ask=m.ask.get(g.language);
        if(id==0){
            if(g.save.bosses[2]){
                v.title=city::tr(g,"第一次下水","The first launch");
                v.text=h.launched?
                    city::tr(g,"「有空也带我去坐一趟？我忙了大半辈子，还没见过海。」莉丝说。","“When there's time, could I come along? All these years and I've never seen the sea,” says Lys."):
                    city::tr(g,"「杏先去东岸等你了。起来慢一点。先试试这两条腿，能不能自己走回家。」","“Apricot went ahead to the eastern shore. Easy, now. See if those legs can get you home.”");
                v.options[0]=city::tr(g,"我还能换界吗？","Can I still cross?");
                ask=city::tr(g,"我在渡口见到棠了。","I met Tang at the slip.");
            }
            v.options[2]=ask;
        }else v.options.insert(v.options.begin()+askAt(g),ask);
    }else if(g.dialogueNode==6){
        v.title=m.ask.get(g.language);
        v.text=(hasNews(g,id)?m.discovered:m.body).get(g.language);
        if(id==0)v.options={"Ask another question",city::tr(g,"当年是谁救出了穗？","Who saved Sui?"),"Return to the journey"};
    }else if(!id&&g.dialogueNode==1&&g.save.bosses[2]){
        v.text=city::tr(g,"「摸摸心口。缝线还在发热吧？以后你想去看那些老朋友，随时去。记得回来吃饭。」","“Feel that warmth in the stitches? You can still see your old friends. Be home for supper.”");
    }
}
} // namespace
