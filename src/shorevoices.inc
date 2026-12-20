// Physical artefacts have no narrator who could be standing beside the
// boat in Spirit. Read either record again at its lamp after the crossing.
struct Record {
    city::Words matter, spirit;
};
constexpr Record records[bays]={
    {{"船头挂着一只小铜铃。铃身刻着靠岸的信号，一慢两快。下头是几行孩子学刻的字。「爹，小瓷会了。」","A brass bell on the bow. One slow, two quick means safe to land. A child's scratches beneath it. ‘I know it now, Dad. Ci.’"},
     {"「我爹总把船划到井底下，在船帮上敲三下。我站上凳子摇这只铃，告诉他今晚是哪一级台阶露在外头。」","‘Dad always rowed under the shaft. Three knocks on the hull. I'd stand on a stool with my bell, tell him which step was dry.’"}},
    {{"一卷斑驳的测深绳。最浅的那一结本该在井底，现在挂在楼梯扶手上。","A sounding line. The low water knot should reach the bottom of the shaft. It's tangled in the banister."},
     {"「第二声刚响，井底下就起了风。我看见下面的水在往上鼓，爹的船还有半条街才到。」","‘A draught up the shaft just after the second bell. The water bulged up. Dad was half a street away.’"}},
    {{"退信袋里有未寄出的求救信。十二户人困在井底的修船间，前门灌水，只剩背墙的风井。","An unsent appeal in the mail sack. Twelve families in the repair yard. Water at the front door. A vent at the back."},
     {"「夜里认灯。我去给他们开灯。绳子缠在腰上，下到修船间只要十来步。我常去给爹送东西。」","‘They'd need the lights. I tied off at my waist. Just a dozen steps down. I took Dad things all the time.’"}},
    {{"修船间用一截鲸肋支着屋顶。沿骨头缠着两路铜线，分别通往楼梯间和后墙。","A whale rib holds up the boat shed. Two copper lines twisted around it, one to the stairway and one to the rear wall."},
     {"「我听见门后头好多人在敲。楼梯那串灯已经泡在水里了，我得把另一串点亮。」","‘So many hands pounding on that door. The stair lights were under. I had to get the other ones going.’"}},
    {{"检修图上写着「两线共地」。在一侧转动灯座，另一侧相连的灯也会亮起或熄灭。","A circuit sketch. Both lines share a return. Turn one switch and the coupled lights change with it."},
     {"「两边的线缠住了。我解开一头，另一头就暗下去。你试试换到旧墙那边。那边的线还没烧断。」","‘The lines were tangled. I'd work one loose, another would go dark. Try the old wall. The wires there haven't burned through.’"}},
    {{"石壁有两排箭头。旧的通往楼梯，新的一直往风井去。最后一支只画了一半，旁边滚着一截粉笔。","Old arrows point to the flooded stairs. New ones lead to the vent. A stick of chalk by the last unfinished arrow."},
     {"「我把灯塞给第一个人。后面的人一个拉一个。绳子卡在门缝里，我怎么也解不开。最后看见那盏灯升得好高。」","‘I gave the first man the lamp. One hand pulling the next. My line caught under the door. Couldn't get it loose. Last I saw the lamp it was so high.’"}},
    {{"获救簿上留下十二个姓。末页写着「带灯的孩子没有上来。把她的铜铃交还船匠。」","Twelve family names. A note on the last page. ‘The girl with the lamp did not surface. Her bell went back to the boatwright.’"},
     {"「爹总叫我站到最高那一级。他回来了，能不能替我问问他，最后一盏灯，有没有人接住？」","‘Dad made me stand on the highest step. When he comes, will you ask him something? Did anybody take the last light?’"}}
};
static_assert(sizeof(shore)/sizeof(*shore)==bays);
int expected(const Song& s){
    if(s.reply==1||s.reply==4)return 2;
    if(s.reply==2||s.reply==3)return 1;
    return 0;
}
std::string call(const Game& g,int nextStep){
    switch(nextStep){
    case 1:return t(g,"船匠摘下铜铃。「我接住了最后那盏灯，没接住她。你要是能见到她，问一句，船能靠岸了吗？」",
                       "The boatwright lifts the bell. ‘I caught that last lamp. Couldn't catch her. If you see her, ask if it's safe to land.’");
    case 2:return t(g,"你比出划船的动作。小瓷摇起铜铃，一慢两快。「跟爹说，可以靠岸。还有，最后那盏灯，有人接住吗？」",
                       "You mime rowing. Ci rings once slowly, twice fast. ‘Tell Dad it's safe to land. Did anybody catch the last lamp?’");
    case 3:return t(g,"你告诉她，是爹接住了那盏灯。小瓷把铜铃举过头顶，一慢两快。「可以靠岸了。记得告诉他，是最上面那一级。」",
                       "You tell her Dad caught the lamp. Ci lifts her bell. One slow, two quick. ‘Safe to land. Tell him to take the very top step.’");
    case 4:return t(g,"你照她的样子打出信号。「我接住了。」船匠从船舱取出那盏灯。「我跟着它，一直找到了风井。十二家人，都在那儿。」",
                       "You tap out her signal. ‘I caught it.’ He takes the lamp from the hold. ‘Followed it to the vent. All twelve families, right there.’");
    case 5:return g.spirit?t(g,"你把十二家人获救的事说给小瓷听。她把铜铃放到一边。「爹也上岸了？那好。我可以去找他们了。」",
                                "You tell Ci about the twelve families. She lays down her bell. ‘And Dad got ashore? Good. I'll go and find them.’"):
                          t(g,"听到「最上面那一级」，船匠终于把缆绳系紧了。他把女儿留下的灯挂到船头。「上来吧。我带你走一遍她照亮的航线。」",
                                "‘The very top step.’ The boatwright finally ties up. He hangs his daughter's lamp on the bow. ‘Come aboard. I'll show you the channel she lit.’");
    default:return g.spirit?t(g,"灯光下，小瓷摇铃的姿势留在井壁上。你试着照做。原来那一级台阶那么高。","Ci's shadow lifts a bell. You try it too. Such a high step."):
                             t(g,"船匠把寻人启事翻过来，写下新航线。背后印着的小船，今天有了第一位客人。","The boatwright turns over a missing notice and writes a timetable. The little boat on the back has its first passenger.");
    }
}
void answer(Game&g,int d){
    auto& s=g.save.song;
    if(s.reply==5){g.notify(call(g,0),7);g.sound(14,.65f);return;}
    if(expected(s)&&expected(s)!=1+int(g.spirit)){
        g.notify(call(g,s.reply),8);g.sound(13,.65f);return;
    }
    s.reply=s.reply==0?(g.spirit?2:1):s.reply<=2?s.reply+2:5;
    g.notify(call(g,s.reply),10);
    g.sound(s.reply==5?14:s.reply==1?13:23,.84f);
    if(s.reply==5){
        pack::give(g,pack::Flax,7,false);g.save.shards+=42;
        g.announceQuest(t(g,"七岸开航   船头按 W + E 向东，S + E 向西","Seven Shores   W + E sail east / S + E sail west"));
        if(g.save.trackedQuest==10)g.save.trackedQuest=-1;
        for(auto& o:g.room().objects)if(o.kind==ObjectKind::TideReader&&o.id==d)
            g.burst(o.x,o.y-31,g.spirit?0x8adfe3:0xffc583,35);
    }else{
        g.save.trackedQuest=10;
        g.announceQuest(g.spirit?t(g,"一慢两快    Q 回物质界，把话捎给船匠","Safe to land    Q to reach the boatwright"):
                                 t(g,"一慢两快    Q 到灵界，去船头找小瓷","Safe to land    Q to reach Ci"));
    }
    g.writeSave();
}
