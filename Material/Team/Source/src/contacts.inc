// A sketchbook is a view over known addresses. Flipping a sheet never
// calls interact(), changes the current plane or advances a letter.
namespace veil {
std::vector<Visit> knownContacts(const Game& g,bool spirit){
    std::vector<Visit> stops;
    if(g.rooms.empty())return stops;
    for(int k=0;k<int(g.rooms[0].districts.size());++k){
        int row=0;
        for(auto& a:meetings(g,k,spirit))stops.push_back({k,row++,a});
    }
    return stops;
}
int contactIndex(const Game& g,const std::vector<Visit>& stops){
    for(int i=0;i<int(stops.size());i++)if(stops[i].region==g.zoom&&stops[i].row==g.mapRow)return i;
    return 0;
}
void readPortrait(Game& g,const Input& in){
    auto hit=[&](int x,int y,int w,int h){return in.mousePressed&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;};
    if(in.mapPressed){
        g.mapPortrait=false;g.mode=Mode::Playing;return;
    }
    if(in.escPressed||in.rightMousePressed||in.harvestPressed||in.attackPressed||hit(577,30,26,27)||hit(245,308,77,23)){
        g.mapPortrait=false;g.sound(11,.34f);return;
    }
    if(in.shiftPressed||hit(322,280,109,25)){
        g.atlasSpirit=!g.atlasSpirit;g.sound(4,.36f);return;
    }
    auto all=knownContacts(g,g.atlasSpirit);
    int count=int(all.size());
    if(!count){g.mapPortrait=false;return;}
    int i=contactIndex(g,all);
    int delta=int(in.rightPressed||in.downPressed||hit(284,280,35,25))
             -int(in.leftPressed||in.upPressed||hit(245,280,35,25));
    if(delta){
        i=(i+count+delta)%count;
        g.zoom=all[i].region;g.mapRow=all[i].row;
        g.sound(11,.37f);return;
    }
    if(in.enterPressed||in.interactPressed||hit(434,280,161,25)){
        auto& a=all[i].spot;
        g.destination=g.destination.same(a)?Meeting{}:a;
        g.sound(11,.55f);
    }
}
namespace {
struct Sketch {W first,again;};
constexpr Sketch addresses[8][2]={
    {
     {{"她每穿一次针，就把眼镜推上额头。我的七道缝线，她闭着眼也找得到。","She pushes her glasses up to thread the needle. She can find my seven stitches with her eyes shut."},
      {"她剪下线头，在针篮边给我腾了个位置。她头一回问起，那年醒过来疼不疼。","She snips the thread and clears a seat for me. For the first time she asks if waking up that year hurt."}},
     {{"她把袖子卷到手肘才肯写字。袖口两圈红线，耳下有颗和莉丝一样的小痣。","She rolls up her sleeves to write. Two red loops on the cuff, a tiny mole just like the one under Lys's ear."},
      {"那枚针终于穿过了布。她拿指腹摸了摸自己的针脚，笑它歪得像妹妹刚学的时候。","The needle came through. She ran a finger along the seam and laughed. Just as crooked as her sister's first try."}}
    },{
     {{"他把粉笔掰到刚好藏在掌心的长度。别人在等钟响，他在看谁还没到。","He breaks the chalk to fit his palm. While others wait for the bell, he counts the faces still missing."},
      {"他把石板挂回胸前。这一回，白花朝外。","He hangs the slate over his heart again. This time the flower faces out."}},
     {{"新头盔大了一号。他往盔里塞了块布，还是得仰头才看得见我。","The helmet is a size too big. Even with a rag tucked inside it he has to tip his head back to see me."},
      {"他把换岗的时刻又算了一遍，摘下手套，终于肯说自己站累了。","He checks the time of the relief once more, takes off his gloves and admits his feet are tired."}}
    },{
     {{"她写下一个名字，要等墨迹干透才翻页。左耳下的鳃痕随着呼吸一开一合。","She waits for each name to dry before turning the page. The gill marks under her ear open with each breath."},
      {"她划掉「失踪」，把闸板钥匙放在那一行。书页第一次没有急着合上。","She strikes out MISSING. The key rests on the line and holds the ledger open."}},
     {{"书库里的水还没退。她站在最深的地方，钥匙却一直举在水面上方。","The stacks are still flooded. She stands in the deepest part, keeping her key above the water."},
      {"手里的钥匙只剩一圈影子。她从门内推了推，说这回一定有人会来开。","Only an outline remains in her hand. She nudges the door from inside. Someone will open it this time."}}
    },{
     {{"绒布遮着镜子。凑近一点，能听见有人在另一头试音。","Velvet covers the mirror. Close up, I can hear someone warming up on the other side."},
      {"绒布的一角落在地上，镜面能映出一排亮着灯的空座。","One corner of the cloth has slipped. Empty seats glow in the glass."}},
     {{"她不再有手。每次抬眼，五根细线就从袖口升起。镜中倒影总慢半拍。","Her hands are gone. When she looks up, five lines rise from her cuffs. Her reflection lags half a beat."},
      {"最后一个音落下，她和镜子同时眨了眼。她向台下欠了欠身。","The last note falls. She and her mirror blink together. She bows."}}
    },{
     {{"梨树下的园丁时常跪着不动。得看见骨面下那两点绿光，才知道他醒着。","The gardener kneels under the pear tree. Only two green lights behind the mask tell me he is awake."},
      {"旧绑带在风里晾着。空出来的那块土上，他一粒种子也没撒。","The old bindings dry in the wind. He has planted nothing in the little patch of bare earth."}},
     {{"有根树须连着他的听诊器。他侧过头听的时候，整棵梨树都跟着静下来。","A root runs into his stethoscope. When he inclines his head to listen the whole pear tree grows still."},
      {"那一季过完了。花瓣落在他的眼镜上，他没去掸。","A season at last. A petal settles on his lens. He lets it stay."}}
    },{
     {{"火光照着瓷手的断口。它合拢手指，要过好一会才发觉少了一截。","Fire shines through the chipped hand. It closes its fingers and waits for a thumb that falls short."},
      {"它用补好的拇指握住我的手。这次炉门开得很轻。","The mended thumb closes over my hand. The little fire door opens gently now."}},
     {{"护目镜架在帽檐上，门牙缺了个小角。他笑得太快，险些没看清钳子里的碎瓷。","Goggles on his cap, a notch in his front tooth. I nearly miss the bit of porcelain between the tongs."},
      {"他反复张开空钳子，像是想起那只瓷手第一次朝他张开的样子。","He opens the empty tongs over and over, like the first time that porcelain hand opened for him."}}
    },{
     {{"渡口没有船。绳上打了两个结，第二个还潮着。","No boat at the landing. Two knots in the line, the second still wet."},
      {"我试着单手打了那个结。以前棠给我看过，原来是这个意思。","I tied that knot with one hand. Tang showed me how once. Now I know what she meant."}},
     {{"他一直望着空船位。帽檐下的海盐结成一圈，和胡子一样白。","He watches the empty berth. Salt dries on the brim of his hat, as white as his whiskers."},
      {"他把灯举得高了些。河对面也亮起了一点。","He raises the lantern a little higher. A light answers across the river."}}
    },{
     {{"碑上有两处凹痕。下雨的时候，那两处比别的字干得慢。","Two hollows in the stone. After rain, those two take longer to dry."},
      {"指尖顺着字缝一走，便能摸到刻刀停顿过的地方。","My fingers can follow the letters now, right to the place the blade once stopped."}},
     {{"她垂着眼，墨字不停地从面纱上落下。刻刀举了很久，不肯替人落笔。","She looks down. Ink falls from her veil. She will hold the blade all night before signing for someone else."},
      {"她抬眼看着我。面纱上的字分开，给我的名字留了一处空白。","She looks up. The letters part to leave room for my name, should I choose to write it."}}
    }
};
}
Portrait describe(const Game& g,const Meeting& a){
    if(a.trader()){
        int n=market::returned(g);
        auto note=a.spirit?
            (n==market::count?W{"桂婆把摇铃放回台阶。她说以后要去看一趟玛拉的摊子，看看那个小不点长得有多高。","Gui puts the bell back on the step. She wonders how tall that little girl at the counter has grown."}:
                              W{"桂婆每次拉开抽屉，先低头看一眼柜台下面。我问她在找什么，她摇了摇小铃。","Before opening a drawer, Gui peers under the counter. I ask her what she is looking for. She rings a small bell."}):
            (n>=3?W{"玛拉在算盘上拨掉了两成。旧物修好了三件，她说这份手艺以后值钱。","Mara knocks a fifth off the price. Three pieces mended. She says there is a living in those hands."}:
                  W{"玛拉用一只耳朵听我说话，另一只留给柜台下那串小铃。","Mara listens to me with one ear. The other is for the small bells under the counter."});
        auto q=market::quest(g);
        auto p=q.objective.find("   ");
        return {say(g,note),say(g,{"柜台下的台阶","Under the Counter"}),p==std::string::npos?q.objective:q.objective.substr(p+3),
                say(g,{"物归原主","Returned"})+"  "+std::to_string(n)+" / 6"};
    }
    int i=std::clamp(a.id,0,7);
    auto& p=people[i];auto& m=g.save.funerals;
    bool done=m.relayed&(1<<i),heard=m.heard&(1<<i);
    auto& sketch=addresses[i][int(a.spirit)];
    std::string action=done?say(g,p.answer):heard?say(g,p.deliver):
        say(g,shade(i)?W{"物质界","Matter"}:W{"灵魂界","Spirit"})+"  /  "+say(g,p.other)+"   ·   "+say(g,p.take);
    return {say(g,done?sketch.again:sketch.first),say(g,p.title),action,
        done?say(g,{"已送达","Delivered"}):heard?say(g,{"待转交","In hand"}):say(g,{"待寻访","To find"})};
}
}
