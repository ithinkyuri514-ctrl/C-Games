std::string name(const Game& g,int d){
    constexpr Words places[]={
        {"缝帆间","Sail loft"},{"白石染坊","Chalk dyehouse"},{"测潮库","Tide gauge"},
        {"气管琴廊","Pipe gallery"},{"铆钉工场","Rivet foundry"},{"王家星盘","Royal orrery"},{"雨灯花圃","Rain gardens"}
    };
    return places[std::clamp(d,0,districts-1)].get(g.language);
}
std::string letter(const Game& g,int d){
    constexpr Words notes[]={
        {"新帆上缝着两只很丑的手印。一只大一点，一只多了根手指。那回她笑得连针都穿不进去。","Two awful handprints sewn on a sail. One too big, one with six fingers. She laughed too hard to thread the needle."},
        {"婚服的染样压在石板下。她在一块湖蓝上画了圈，旁边有我的字。「别管他们说什么，你穿蓝的好看。」","A swatch of wedding cloth, lake blue. She circled it. My writing next to it. “Never mind what they say. Blue suits you.”"},
        {"一把旧潮尺，背面刻着小船过闸要吃多深的水。刻线最浅的是救生艇。她一早就试过这条路。","On a tide rod she marked the depth each hull needed at the gate. The lowest mark is the skiff. She had tested this route."},
        {"我们在管口试过婚礼的曲子。走到街角才知道，试了八遍，整条街都听了八遍。","We tried out the music for our wedding at the speaking pipe. Eight times. At the corner we discovered the whole street had heard it."},
        {"她把第一批铆钉全退了回来。「船肚里的钉头得磨圆。万一有人要光脚从这儿跑过去呢？」","She sent back my first batch of rivets. “Round off the heads. What if somebody has to run barefoot down that deck?”"},
        {"两张出港证，目的地一栏空着。我记得她说，一起在海上过一晚，再决定去哪儿。","Two sailing permits. No destination. She wanted us to spend a night at sea before deciding where to go."},
        {"装花籽的纸袋上写着「给他们回来的那天」。袋子空了。风把一片花瓣吹到我手里。","An empty seed packet marked FOR THE DAY THEY COME HOME. The wind presses one petal into my hand."}
    };
    return notes[std::clamp(d,0,districts-1)].get(g.language);
}
std::string cue(const Game& g){
    int d=district(g);
    if(d<0)return {};
    auto& a=g.refrain;
    const auto& h=house(d);
    if(lip(d)<42&&g.player.y<36*16){
        if(g.player.y<=lip(d)*Tile+2)
            return name(g,d)+tr(g,"    /    S + 空格   下潜","    /    S+SPACE   DESCEND");
        if(opened(g,d))return tr(g,"W   借风上街","W   RIDE TO STREET LEVEL");
        return tr(g,"下面的双钟能唤醒风井","THE BELLS BELOW WILL WAKE THE DRAUGHT");
    }
    if(opened(g,d)){
        if(g.player.y>h.light.y()+42)return tr(g,"W   借风上升","W   RIDE THE UPDRAUGHT");
        if(a.bloom>0||std::abs(g.player.x-h.center(d))<29)
            return tr(g,"风井通了    S + 空格   落下    W   回升","DRAUGHT   S+SPACE   DROP   W   RISE");
        return {};
    }
    if(g.player.y>45*16)return tr(g,"上面的双钟能唤醒风井","THE PAIRED BELLS ABOVE OPEN THIS DRAUGHT");
    bool nearBell=sounding(g,g.player.x,g.player.y,g.spirit)==d;
    auto n=h.bell(g.spirit);
    std::string dir=(n.x(d)<g.player.x?"<  ":"  >");
    if((a.answer>0&&a.hall==d)||(a.waiting&&a.play.district==d)){
        if(nearBell)return tr(g,"J   和回声一起敲钟","J   ANSWER THE ECHO");
        return tr(g,"去另一座钟下挥击","STRIKE THE OTHER BELL")+dir;
    }
    if(a.last.district==d&&a.stored>0)
        return tr(g,"Q   让刚才的你再敲一次","Q   LET THE ECHO REPEAT YOUR STRIKE");
    if(nearBell)return tr(g,"J   敲钟    Q   留下回声","J   STRIKE    Q   LEAVE AN ECHO");
    return name(g,d)+tr(g,"    /    双钟","    /    PAIRED BELLS")+dir;
}
