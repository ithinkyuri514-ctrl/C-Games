namespace {
using city::Words;
struct Sheet { Words building,date,front,back,pencil; };
// The charts stayed in the hull. The matching skyline in each drawing
// lets the smith remember what he wrote on the reverse, one year at a time.
constexpr Sheet papers[]={
 {{"挂帆楼","Sailmaker's Walk"},{"第一年   /   试衣","Year 1    /    The fitting"},
  {"棠，今天裁缝来送衣裳。她说，两件都得试。我说有一件主人不在。她说，那你先试你的。","Tang, the tailor brought our wedding clothes. Both to be tried on, she said. I told her one of us was away. Then try yours first, she said."},
  {"我试了。她让我转过来，替我把领子翻好。她一走，我就把领子竖了回去。原本那是你的事。","I did. She turned me round and folded my collar down for me. As soon as she left, I turned it up again. That was your job."},
  {"第一张航图。背面印着一片蓝，衣裳还没干透。","Our first chart. A blue stain on the back. The cloth was still damp."}},
 {{"白隼堡","White Falcon Keep"},{"第二年   /   你的靴子","Year 2    /    Your boots"},
  {"西桥贴了张告示，让人去认河里捞起来的东西。有一双靴子，左脚上打了块白补丁。","They laid out the things dredged from the West Bridge. There was a pair of boots. A white patch on the left one."},
  {"排到我，才想起我给你补的是右脚。我松了好大一口气。可后头有人哭了。我陪她把靴子拿回了家。","I got to the front of the line and remembered I'd patched your right one. Such relief. Then someone behind me began to cry. I helped her carry the boots home."},
  {"告示背面写着一条巷名。墨已经洇开了。","A lane named in running ink on the back of the notice."}},
 {{"潮汐书阁","Tidal Scriptorium"},{"第三年   /   读错的字","Year 3    /    Misread"},
  {"我又去查过船册。有人在你的名字旁边添了一个字。隔着半个柜台，我一眼看成了「归」。","I went back to see the shipping register. Someone had added a mark to your name. Across the counter I was sure it said RETURNED."},
  {"凑近一看，是「待」。我站得太久，管卷宗的姑娘给我搬了张凳子。从那以后，每次去，那儿都有一张凳子。","Up close, it said AWAITING. I'd been standing so long the archivist fetched me a stool. Every time I went back, the stool was there."},
  {"有人用很细的笔，添了只缺角的小圆凳。","A little round stool, chipped along one edge, added in a fine hand."}},
 {{"鸣钟天井","The Singing Court"},{"第五年   /   楼下的人","Year 5    /    Downstairs"},
  {"他们把西边的钟修好了。今天它刚响，我就从桌子底下钻出来，手里还捏着一碗汤。","They repaired the west bell. When it rang today I found myself crawling out from under the table, still holding my soup."},
  {"楼下有人上来敲门。我说没事，碗没摔。他在门外坐下，说，他带了面包。我们隔着门吃完了晚饭。","The man downstairs came up. I told him I was fine. I hadn't even dropped the bowl. He sat outside and said he'd brought bread. We ate supper with the door between us."},
  {"页边有一圈汤渍。底下记着那个人爱吃葱。","A ring of broth. A note to remember that he likes onions."}},
 {{"赤铜烟道","Copper Flues"},{"第七年   /   开工","Year 7    /    Open again"},
  {"我收了个徒弟。让他去找削桨的刀，他找半天，说每把都刻着「棠」。我说是，连我的也刻了。","I've taken an apprentice. I sent him for the oar knife. He came back saying they all said TANG. I said yes. Even mine."},
  {"他问，你师傅厉害吗？我本来想纠正他，后来想了想，告诉他，你跟着我好好学，能有她一半厉害。","“Was your teacher good?” I nearly corrected him. Then I said, “If you work very hard, one day you'll be half as good as she was.”"},
  {"右下角有块削坏的木片。上面歪歪斜斜也是个「棠」。","A ruined shaving tucked into the corner. On it, a child's attempt at your name."}},
 {{"王冠瞭台","Crown Lookout"},{"第十年   /   借宿","Year 10    /    A spare bed"},
  {"一场大雨，旅店住满了。莉丝敲我家门，问能不能借个铺。屋里那两只箱子，我一个人也挪得动。","Rain filled every bed in the inn. Lys knocked and asked if someone could sleep here. I could move both trunks by myself, it turned out."},
  {"半夜听见屋里有人打鼾。我躺着听了好一会儿。第二天我告诉莉丝，往后要是住满了，还有我这里。","I woke to someone snoring. I lay there listening for a long while. In the morning I told Lys, next time you're full, remember me."},
  {"在一张原本只画了床的图上，多添了张行军铺。","A folding cot has been drawn beside the bed."}},
 {{"等风台","Windward Steps"},{"第十三年   /   今晚","Year 13    /    Tonight"},
  {"面包房那个小姑娘来订船，拿了一包碎钱。她说，等她攒够了，想请所有人坐船去吃顿早饭。","The girl from the bakery brought a bag of small change. When she has enough, she wants to take everyone out on the river for breakfast."},
  {"我说，我有一条，借你。话一出口，手心就全是汗。棠，我今晚去西桥找她。你要是也肯借，就让我做个梦吧。","I said, I have a boat you can borrow. My hands were sweating. I'll go find her on the West Bridge tonight. Tang, if you agree, could you tell me in a dream?"},
  {"纸折成了四折，正好放进装铜鱼的口袋。","Folded twice to fit the pocket where I keep the little fish."}},
 {{"明早   /   船头夹层","Tomorrow   /   Under the bow seat"},{"下水那天拆   /   棠","For launch day    /    Tang"},
  {"我说话一紧张就打嗝，成亲那天要说的，先写下来。要是我顺顺当当说完了，这张纸就给咱俩垫桌脚。","I get hiccups when I'm nervous. So I've written down what I mean to say at our wedding. If I get through it, we can use this to steady the table."},
  {"你总怕带人出海。怕船不够好，怕起风，怕有人从船上掉下去。我想跟你约好一件事。往后咱们轮流害怕。轮到你的时候，我掌舵。","You're always afraid to take anyone out. The boat, the weather, someone going overboard. Let's make a promise. We'll take turns being scared. When it's your turn, I'll steer."},
  {"我在背面写下「今天轮到我」。把舵交给了杏。","On the back I wrote, “My turn today.” I handed Apricot the tiller."}}
};
static_assert(std::size(papers)==count+1);
const Sheet& sheet(int d){return papers[std::clamp(d,0,count)];}
}
std::string placeName(const Game& g,int d){return sheet(d).building.get(g.language);}
std::string title(const Game& g,int d){return sheet(d).date.get(g.language);}
std::string mail(const Game& g,int d,int side){
    auto& s=sheet(d);
    return (side==0?s.front:side==1?s.back:s.pencil).get(g.language);
}
std::string label(const Game& g,const Object& o){
    if(o.targetRoom)return received(g,o.id)?title(g,o.id):
         tr(g,"航图背后的字","Writing behind the chart");
    return tr(g,"解下风筝   /   ","Unfurl   /   ")+placeName(g,o.id);
}
