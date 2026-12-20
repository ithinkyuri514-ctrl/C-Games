// The little room behind the station. A meal set down now and a supper
// remembered thirteen years ago can occupy one chair, never one instant.
namespace {
constexpr Setting places[]={
    {{"杏，面包学徒","Apricot, apprentice baker"},{"燕珂","Yan Ke"},
     {"沾着粉的空座","A floury chair"},
     {"「你也先撕最脆的地方？」女孩看看你的左手，又把面包翻了个面。「我娘说，有个人以前也总给她留这一边。」","'You tear off the crispy bit first too?' The girl turns the loaf over. 'Mum says someone used to save this side for her.'"},
     {"「在渡口，那孩子紧紧攥着我的围裙。我拿切面包的手去哄她，一不留神烫在了炉边。你看，拇指上这道。」","‘The baby held on to my apron at the quay. I reached over the stove to soothe her and burned my hand. Here. On the thumb.’"},
     {"杏把围裙上的粉拍了拍。「劳烦你告诉她，我出徒了。你手上那道疤我也有。」","Apricot dusts off her apron. ‘Tell her I passed my trial. I've got that scar too.’"},
     {"「我没看见她上岸。走的时候指头勾着我的围裙，怎么哄都不松手。」","‘I didn't see her land. Had her finger hooked in my apron when I let her go. Wouldn't let go for anything.’"},
     {"你伸出左手比了比杏的疤。燕珂笑了。「她也敢自己看炉子了。长得真快。」","You trace Apricot's scar on your thumb. Yan laughs. ‘Old enough to tend an oven. So soon.’"},
     {"脆皮菇饼","Crisp mushroom pie"},{"生命上限 +12","Max health +12"},pack::Morel},
    {{"伊文，守钟人","Iven, bellward"},{"哨兵洛安","Loan, sentry"},
     {"石板上画着一双倒穿的军靴。去回廊找伊文，或去深谷听猎道里的回声。","Boots on a slate. Meet Iven in the Cloister or the echo on the Bellward Hunt."},
     {"伊文把自己那份切成两半，挪一半到空座前。石板上写着「洛安值前半夜」。他又补了一句。「那天该我去接他的。」","Iven cuts his share in two and pushes half to the empty place. ‘Loan had first watch’, he writes. Then adds, ‘I was due to relieve him.’"},
     {"「那家伙老把大的那半给我，还说戴着头盔看不清。最后一次换岗，我把头盔藏到他凳子底下。」","‘He always gave me the bigger half. Blamed the helmet. Couldn't see. Last change of watch I hid it under his stool.’"},
     {"伊文往凳子底下摸了摸。抽出一条烂了半截的下颌带。他把叉子摆正，写下「我去晚了」。","Iven reaches under the stool and finds half a rotted chin strap. He straightens the fork and writes ‘I was late’."},
     {"「我早走了半刻钟。西坡上有个孩子哭，我听见了。你替我跟他说，他准时来也碰不到我。」","‘I left a quarter early. Heard a child crying on the west slope. Tell him he could've come on time and still missed me.’"},
     {"你报出伊文接岗的时刻。洛安划掉石板上的「晚」字，在旁边画了一朵和伊文一样的小花。","You give the hour Iven arrived. Loan rubs out ‘late’ on the slate and draws the same little flower Iven used to draw."},
     {"守夜姜茶","Night-watch tea"},{"挨打后多护身 0.20 秒","Hit protection +0.20 s"},pack::Tea},
    {{"档案员奈瑞丝","Neris, archivist"},{"摆渡人弥舟","Mizhou, ferryman"},
     {"靠岸簿里夹着一根灯芯。去档案馆东岸，或循水下裂隙找到弥舟的船。","A wick inside the landings book. Find Neris east of the Archive or follow the submerged crack to Mizhou."},
     {"「弥舟那条船，启程时数了二十八人。上岸却只签了二十七个名字。」奈瑞丝指了指最后那个空格。「第一个来问的人就叫我写上『遇难』。」","‘Twenty-eight aboard Mizhou's boat. Twenty-seven signed at the landing.’ Neris points at the gap. ‘They told me to put “lost”.’"},
     {"「最后那个还没长牙，我把她裹在燕珂的围裙里了。去面包铺问一声，那孩子后来叫什么？」","‘The last one didn't have a tooth. Wrapped her up in Yan's apron. Ask at the bakery. What did they name her?’"},
     {"奈瑞丝给杏蘸了一点墨。女孩把面粉拍干净，亲手签上名字，郑重地问要写今夜的日期还是那一夜的。","Neris dips the pen. Apricot dusts off the flour and signs in her own hand. ‘Which date? Tonight or that night?’"},
     {"「我把绳圈抛出去的那会儿，还听见她哭。发动机太吵，再往后就听不清了。」","‘She was crying when I threw the line out. Couldn't hear her over the engine after that.’"},
     {"你把那个字写在手心。弥舟念了两次。「杏。好。下回点名，用不着数包袱了。」","You trace the name on your palm. ‘Apricot.’ Mizhou says it twice. ‘Good. No counting bundles next time.’"},
     {"渡船热茶","Ferryman's tea"},{"对水中的敌人伤害 +20%","Damage to wet foes +20%"},pack::Salt},
    {{"穗，修闸工","Sui, gate fitter"},{"报时学徒阿禾","Ahe, timekeeper"},
     {"勺柄上刻着「穗」。去暮钟下街查清二号闸的事，等她回家。","Sui's spoon. See the Gate Two inquiry through in Downbell so she can come home."},
     {"「我把钥匙交出去了。一觉睡过去，醒来的时候，吓得伸手去摸闸柄。」穗松开拳头。手里是把刻了花的勺。","'I gave the key back. Woke up reaching for the lever.' Sui opens her fist. A spoon with a flower cut into it."},
     {"「穗那把勺子总往地上掉。我把她的位置换到桌角，左手就不会跟人撞了。你还记得吗？」","‘Sui kept dropping her spoon. I moved her to the corner so nobody'd bump her left arm. Remember?’"},
     {"穗把凳子挪到桌角，摊开满是厚茧的左手。「哥哥要是知道，我现在这只手能扳动整道闸。」","Sui takes the corner seat and opens her callused left hand. ‘If he could see me turn a whole gate with this hand now.’"},
     {"阿禾把自己的勺子换到了左边。「小穗不肯一个人坐。后来我就跟她一块挤在桌角。」","Ahe sets his own spoon to the left. ‘She wouldn't sit alone. I squeezed into the corner with her.’"},
     {"你把握闸的姿势比给他看。阿禾照着做了两次，轻声问你：「我妹妹今年，多大了？」","You show him Sui's grip on the lever. He tries it twice. ‘How old is my sister now?’"},
     {"报时糖水","Lantern cordial"},{"换界恢复 6 魂能","Shifting restores 6 energy"},pack::Ether},
    {{"杏的母亲","Apricot's mother"},{"接生者秦杉","Qin, midwife"},
     {"两根腕带系在同一个椅背上。去无名花园的育婴树看看。","Two wrist cords on one chair. Search the nursery tree in the hidden garden."},
     {"「那夜我听见她落了锁。整整十三年，我都以为是我抱着孩子逃得太快，把她关在外头了。」","'I heard the lock fall that night. For thirteen years I thought I'd run too fast with my baby and shut her out.'"},
     {"「我自己落的锁。外头的人拿着一张整间都已撤空的单子。我让她抱着孩子钻过后窗，再把门堵住。」","‘I threw the bolt. The men outside had a form saying we were clear. I got them through the back window and barred the door.’"},
     {"她听完没说话。等门口小小的脚步响起来，她抓住女儿的手，轻声说，「我们一起回去看看她，好不好？」","She says nothing. At a small footfall by the door she takes her daughter's hand. 'Shall we go and visit her together?'"},
     {"秦杉拿着腕牌比了比两根指头。「当时就这么细。你们上岸的时候，给她裹好了吗？」","Shan holds the bracelet up to two fingers. ‘That small. Did they wrap her up for the landing?’"},
     {"「来吧。床边第二块砖是松的。我在那里藏过糖。」她把手指竖在唇边。「给孩子的。」","'Come then. The second tile by the cot is loose. Hid sweets there.' A finger to her lips. 'For the girl.'"},
     {"绯露炖梨","Dew pears"},{"药瓶额外回复 15 生命","Flasks heal 15 more"},pack::Dew},
    {{"拾炭人洛砂","Silt, coal picker"},{"炉匠骆闻","Wen, fitter"},
     {"桌边压着一张小纸条。「等炉子暖了我就回来。」去初炉检修门或百炉坞。","'Home when it's warm.' Find the access grate at the First Kiln or visit Hundred Kilns."},
     {"「我爹骆闻值夜，托人给我带饭。盖子一掀，馒头都湿了。」洛砂翻开饭盒，夹层里有一张画满小孔的纸。","‘Dad used to send my supper from the night shift. Soggy buns every time.’ A diagram full of little holes lies under the tray in Silt's tin."},
     {"「小丫头嫌馒头湿。我拿她的饭盒试了三回，才做出来那个分流阀。打个小孔，把水导出去，就行了。」","'She hated damp bread. Three trials with her lunch tin and I had the valve. A pinhole was enough to drain the lid.'"},
     {"「爹画的最后一笔往外拐。原来他还想把热水送回来。」洛砂在纸上接了一条小小的回路。","‘His last line turns out. Dad meant to run the hot water back.’ Silt draws a little return loop."},
     {"骆闻伸手按住桌上的盒盖。「把我画歪的那根管子告诉她。她眼睛比我尖。」","Wen steadies the lid. 'Show her where my pipe bends wrong. She's got the better eye.'"},
     {"你照洛砂的图在桌上画了一遍。骆闻俯下身，拿手背蹭了蹭眼睛。「这可不只是小孔。她把热气也收回来了。」","You trace Silt's new design. Wen rubs his eyes. 'More than a pinhole. She's saved the heat too.'"},
     {"炉口焦面包","Charred toast"},{"对破绽中的首领伤害 +15%","Exposed boss damage +15%"},pack::Bread},
    {{"缝合师莉丝","Lys, stitcher"},{"抄写员安缇","Antea, clerk"},
     {"一根红线绕过椅背。","A thread runs round the chair."},
     {"「我姐出门前，总把一只碗扣着。搬过三次家，她这个习惯都没改。她怕灰落进去。」","'My sister turned a bowl over before she left. Three houses, same old habit. She hated dust.'"},
     {"「扣过去的那只碗，是留给夜里来投宿的人的。看见碗底朝天，他们就知道，店里还有个空位。」","'An upside-down bowl meant there was a place for a stranger. Anyone coming in late could see it through the window.'"},
     {"莉丝摸索着把碗放到窗边。「我以为她只顾着收拾桌子。」她停了一会儿。「那你进门的时候，看见了吗？」","Lys feels her way to the window with the bowl. 'I thought she was tidying up.' She pauses. 'When you came in, did you see it?'"},
     {"「她缝衣裳的时候得有人跟她说话，不然一坐就是一整夜。你陪她吃顿饭吧。」","'Someone has to talk to her while she sews. Or she'll sit up all night. Stay for supper.'"},
     {"你替莉丝回答，看见了。安缇把最后一把椅子往外挪了一点。她一直在等的那个人，已经坐在桌前了。","You give Lys's answer. Yes, you saw it. Antea pulls the last chair out a little. The one she was waiting for is already seated."},
     {"兰花米糊","Orchid porridge"},{"魂能上限 +18","Max energy +18"},pack::Lily}
};
static_assert(std::size(places)==seatCount);
}
const Setting& setting(int seat){return places[std::clamp(seat,0,seatCount-1)];}
static bool rememberedAtHome(const Memorial&m,int i){
    switch(i){
        case 1:case 5:return (m.heard&mark(i))!=0;
        case 3:return (m.witnessed&mark(11))!=0;
        case 6:return (m.heard&mark(0))!=0;
        default:return false;
    }
}
bool seated(const Game&g,int i,bool spirit){
    if(i<0||i>=seatCount)return false;
    auto& s=g.save;
    auto& m=s.funerals;
    bool met=(m.farewell|m.spoken|m.found)&mark(i);
    if(spirit)return met||rememberedAtHome(m,i);
    switch(i){
    case 0:case 6:return true;
    case 1:return met||s.storyFlags[8]||(m.relayed&2);
    case 2:return met||s.storyFlags[3];
    case 3:return s.city.outcome!=0;
    case 4:return met||s.city.unlocked>=27;
    case 5:return met||s.city.unlocked>=50;
    }
    return false;
}
std::string tableName(const Game&g,int i){
    auto& a=setting(i);
    if(!seated(g,i,g.spirit))return t(g,"空位","Empty place");
    if(g.spirit){
        const auto& m=g.save.funerals;
        if(!(m.farewell&mark(i))&&!rememberedAtHome(m,i))return w(g,tale(i).voice);
        return w(g,a.lost);
    }
    return w(g,a.guest);
}
std::string tableLine(const Game&g,int i,int line){
    auto& a=setting(i);
    auto& m=g.save.funerals;
    if(!seated(g,i,g.spirit))return w(g,g.spirit?tale(i).clue:a.absent);
    if(g.spirit){
        if((m.answers&mark(i))&&line==1)return w(g,a.last);
        return w(g,line?a.remembered:a.then);
    }
    if(i==6&&m.decision&&line==0)
        return m.decision==1?t(g,"「七份信都寄到了。」莉丝摸过碗沿。「我去收回信，别人家的门，我也认得怎么敲了。」",
             "'All seven letters made it.' Lys runs a finger round the bowl. 'Going back for answers, I learnt the right knock for every door.'"):
             t(g,"莉丝把缝合簿留在楼下。「有人来问签过字的是谁。我说，问他们自己去。来吧，桌上没有座次。」",
             "Lys left the ledger downstairs. 'They asked who had signed. Ask them yourselves, I said. Sit. No place cards here.'");
    return w(g,line?a.reply:a.now);
}
QuestView supperQuest(const Game&g){
    const auto& m=g.save.funerals;QuestView q;q.id=14;
    q.title=t(g,"留一副碗筷","A PLACE KEPT FOR YOU");
    q.reward=t(g,"七道家常菜。送完回话，生命上限再加 8。","Seven dishes. Finish all seven exchanges for +8 max health.");
    int done=0,choice=-1,best=-1;
    for(int i=0;i<seatCount;i++){
        if(m.toasts&mark(i)){done++;continue;}
        int priority=(m.answers&mark(i))?5:(m.voices&mark(i))&&seated(g,i,false)?4:
            seated(g,i,true)&&seated(g,i,false)?3:seated(g,i,true)?2:1;
        if(priority>best){best=priority;choice=i;}
    }
    q.objective=t(g,"旅店二楼   ","Inn upstairs    ")+std::to_string(done)+" / 7\n";
    q.state=done==seatCount?QuestState::Completed:QuestState::Active;
    if(done==seatCount){
        q.objective+=t(g,"桌边给你留了位置。回饭厅按 F 入席。","They left you a place. Press F at the table.");
        return q;
    }
    int bit=mark(choice);
    q.objective+=t(g,"座位 ","Seat ")+std::to_string(choice+1)+"   ";
    if(best==1){
        q.objective+=w(g,tale(choice).clue);
        auto& p=path(choice);q.targetRoom=p.from;
        q.targetX=float(p.column*Tile+8);q.targetY=float(p.row*Tile);return q;
    }
    if((m.voices&bit)&&!seated(g,choice,false)){
        q.objective+=w(g,setting(choice).absent);
        if(choice==3||choice==5){
            for(const auto& o:g.rooms[0].objects)if(o.kind==ObjectKind::CityDoor){
                q.targetRoom=0;q.targetX=o.x;q.targetY=o.y;break;
            }
        }
        return q;
    }
    bool echo=best!=4;
    q.realm=echo?2:1;
    q.objective+=best==5?t(g,"在灵魂界把回答捎给等候的人。","Spirit. Carry their answer back."):
        echo?t(g,"在灵魂界听完这把椅子上的往事。","Spirit. Hear what happened here."):
         t(g,"在物质界转述给赴席的人。","Matter. Take the message to the guest.");
    for(const auto& o:g.rooms[0].objects)if(o.kind==ObjectKind::Vigil&&o.targetRoom==int(Sign::Supper)){
        q.targetRoom=0;q.targetX=o.x;q.targetY=o.y;break;
    }
    return q;
}
namespace {
void dine(Game&g){
    auto& v=g.vigil;auto& m=g.save.funerals;int i=v.cursor;
    auto& a=setting(i);
    if(!seated(g,i,false)||g.spirit)return;
    if(m.meal==i){v.notice=2;return;}
    if(!(m.cooked&mark(i))){
        auto& qty=g.save.bag.stock[a.ingredient];
        if(!qty){v.notice=1;g.sound(5,.3f);return;}
        --qty;m.cooked|=mark(i);
    }
    m.meal=i;g.applyTraits();g.writeSave();g.sound(8);v.notice=3;
}
void tableInput(Game&g,const Input&in){
    auto& v=g.vigil;auto& m=g.save.funerals;
    auto hit=[&](int x,int y,int w,int h){
        return in.mousePressed&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;
    };
    if(m.toasts==wholeTable&&(in.harvestPressed||hit(219,14,202,33))){
        v.selection=1-v.selection;v.notice=0;g.sound(11,.4f);return;
    }
    if(v.selection){
        if(in.shiftPressed||hit(29,18,128,27)||hit(291,305,144,27)){
            if(g.canShift()){g.spirit=!g.spirit;g.worldCooldown=.4f;v.arrival=.28f;g.sound(4,.57f);}
        }else if(in.enterPressed||in.interactPressed||in.mousePressed||in.leftPressed||in.rightPressed){
            v.selection=0;g.sound(11,.4f);
        }
        return;
    }
    const bool flip=in.enterPressed||in.interactPressed||hit(41,282,332,27);
    // When there is nobody to talk to, the same key follows that chair into the other world.
    if(in.shiftPressed||hit(29,18,128,27)||(flip&&(!seated(g,v.cursor,g.spirit)||
             (!g.spirit&&!(m.voices&mark(v.cursor)))))){
        if(!g.canShift()){v.notice=4;return;}
        g.spirit=!g.spirit;g.worldCooldown=.4f;g.sound(4,.57f);
        v.notice=0;v.line=0;v.arrival=.28f;
        return;
    }
    int move=int(in.rightPressed||in.downPressed)-int(in.leftPressed||in.upPressed);
    int focus=(v.cursor+move+seatCount)%seatCount;
    for(int i=0;i<seatCount;i++)if(hit(58+i*76,58,70,132))focus=i;
    if(focus!=v.cursor){
        v.cursor=focus;v.line=v.notice=0;g.sound(11,.4f);return;
    }
    if(in.buildPressed||hit(385,282,212,27)){
        dine(g);return;
    }
    int i=v.cursor,bit=mark(i);
    if(!seated(g,i,g.spirit))return;
    if(flip||hit(58+i*76,58,70,132)){
        v.notice=0;v.line=1-v.line;g.sound(11,.46f);
        int before=m.voices|(m.answers<<8)|(m.toasts<<16);
        if(v.line){
            if(g.spirit){
                if(m.answers&bit)m.toasts|=bit;
                m.voices|=bit;
            }else if(m.voices&bit)m.answers|=bit;
            else v.line=0;
        }
        if(before!=(m.voices|(m.answers<<8)|(m.toasts<<16))){
            if(m.toasts==wholeTable){
                g.applyTraits();g.sound(8);g.announceQuest(t(g,"第八副碗筷    生命上限 +8","The eighth place    Max health +8"));
            }
            g.writeSave();
        }
    }
}
} // namespace
