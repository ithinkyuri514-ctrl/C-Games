std::string nook(const Game& g,int i){
    constexpr Words labels[]={{"门框","Doorpost"},{"小板凳","Stool"},{"窗台","Windowsill"}};
    return labels[std::clamp(i,0,2)].get(g.language);
}
std::string reflection(const Game& g){
    auto& s=g.investigation;int i=s.selection;
    if(!s.shade&&!s.film.glimpsed)return shot(Pier,kitchen).words.get(g.language);
    constexpr Words then[]={
        {"门上只有一道长刻痕。棠拿我当尺子，量过一根桅杆。","One cut in the post. Tang once measured a mast against my height."},
        {"桌底下藏着一包糖。她说等成亲那天，给来敲门的小孩儿。","Sweets under the table. For the children who'd knock on our wedding day."},
        {"棠把窗台锯得很宽，说往后累了，可以在这儿坐坐。","Tang made the sill wide enough to sit on after a long day."}
    };
    constexpr Words now[]={
        {"长刻痕还在。下面多了十来道短的，挤挤挨挨往上长。","A dozen smaller marks climb the wood below that long one."},
        {"桌下多了一张小板凳。最短的那条腿底下，垫着去年的潮汐表。","A stool now. Last year's tide book props up the shortest leg."},
        {"窗台上多了三盆薄荷。推开窗，能听见楼下的人在叫我的名字。","Three pots of mint. I open the window. Someone below calls my name."}
    };
    return (s.shade?now:then)[std::clamp(i,0,2)].get(g.language);
}
std::string visitors(const Game& g,int angle,int cut){
    constexpr Words later[][3]={
        {
            {"「头一道是杏四岁那年。踮着脚量的。去年她终于肯承认了。」","“The first one's Apricot at four. On tiptoe. She finally admitted it last year.”"},
            {"「那上面，怎么还有条比你高的？」","“And the one up there? Taller than you?”"},
            {"「上个月她搬了把椅子。说我得先把门加高，不然等她长到十六岁，就进不来了。」","“Last month she fetched a chair. Says I'd better raise the lintel or she won't get through the door when she's sixteen.”"}
        },{
            {"「那把凳子是杏做的。她八岁那年，说也想学木工。头一天就锯短了一条腿。」","“Apricot made that. Eight years old and keen to be a carpenter. Cut one leg too short on the first day.”"},
            {"「师傅也不帮着修一修？」","“And her master never fixed it?”"},
            {"「她不让。每年一换新潮表，她都要跟我去挑一本。得一样厚。」","“She won't let me. Every year we go to pick out a new tide book together. Has to be exactly as thick.”"}
        },{
            {"「楼下那位卖鱼的大娘，隔两天就来问我借几片薄荷。」","“The fishmonger downstairs comes up for a little mint every other day.”"},
            {"「我记得她家有一院子的薄荷呀。」","“Didn't she have a whole yard of it?”"},
            {"「嗯。借三片，还一碗鱼汤。后来我也厚起脸皮，端着碗去找她借葱。」","“Yes. Borrows three leaves. Brings back a bowl of fish soup. These days I take my bowl downstairs and ask to borrow an onion.”"}
        }
    };
    return later[std::clamp(angle,0,2)][std::clamp(cut,0,2)].get(g.language);
}
std::string afterTea(const Game& g){
    constexpr Words later[]={
        {"杏在门上又画了一道。我们争了半天她有没有踮脚。等我再端起杯子，茶已经凉了。","Apricot makes a new mark. We argue for ages about whether she's on tiptoe. By the time I pick up my cup again, the tea is cold."},
        {"杏坐在那张小凳子上，给我讲面包房里今天出的糗。等我再端起杯子，茶已经凉了。","Apricot sits on her little stool and tells me about today's mishap at the bakery. By the time I pick up my cup again, the tea is cold."},
        {"杏下楼借葱。我们挪了挪，给端着汤上来的大娘让了个座。等我再端起杯子，茶已经凉了。","Apricot goes down for an onion. We squeeze up to make room for the fishmonger and her soup. When I pick up my cup again, the tea is cold."}
    };
    return later[std::clamp(g.save.bell.home.corner,0,2)].get(g.language);
}
