// Each voice is tied to one object and one time. The patient can describe
// his own test lift. Only the present-day staff can report today's headcount.
bool hidden(const Game& g,int id){return hiddenIn(g,id,g.spirit);}
bool hiddenIn(const Game& g,int id,bool shade){
    if(id==Hatch)return false;
    if(id==Nurse)return shade||has(g,Safe);
    if(id==Last)return shade||!has(g,Safe);
    if(id==Bed||id==Lower||id==Spool)return !shade;
    if(id==Siren||id==Ferry||id==Catch||id==Upper)return shade;
    return false;
}
std::string name(const Game& g,int id){
    if(id==Hatch&&!g.save.bell.fixed(bell::Drain))return tr(g,"西渠检修门 · 水封","Service hatch / Sealed");
    if(id==Siren&&has(g,Safe))return tr(g,"交接簿","Transfer book");
    if(id==Siren&&!has(g,Cleared))return tr(g,"被吊钩压住的信号线","Signal caught in the hook");
    if(id==Upper&&has(g,Fitted))return tr(g,"桥已放平","Bridge lowered");
    if(id==Catch&&has(g,Released))return tr(g,"已松开的铁棘爪","Released pawl");
    return fixtures[std::clamp(id,0,Count-1)].name.get(g.language);
}
void tick(Game& g){
    if(g.roomId!=room)return;
    if(!alert(g))for(auto& e:g.enemies)if(e.kind==guardian)e.rite.active=false;
    if(g.clinic.driving){
        g.clinic.wheels+=g.dt;
        if(g.clinic.wheels>=7.2f){
            g.clinic.driving=false;
            g.sound(17,.57f);
        }
    }
}
void use(Game& g,int id){
    if(id<0||id>=Count||hidden(g,id))return;
    if(id==Hatch){
        if(!g.save.bell.fixed(bell::Drain)){
            g.notify(tr(g,"水压咬住了门闩。沿上层栈道向右找分水阀。","Water pins the latch. Look for a valve to the right on this walkway."),5);
        }else if(g.spirit)g.notify(tr(g,"梯子这头是空的。回到现世攀下去。","No ladder in the old shaft. Climb down in Matter."));
        else enter(g);
        return;
    }
    if(g.roomId!=room)return;
    if(id==Back){
        if(g.spirit)g.notify(tr(g,"梯子只在现世。","The ladder is in Matter."));
        else leave(g,false);
        return;
    }
    if(id==Ferry&&has(g,Safe)){leave(g,true);return;}
    if(id==Stove){
        setCamp(g);save(g,Camp);g.sound(8);
        g.notify(tr(g,"续上炉火。在西渠遇险会从这里醒来。","Stoked. If you fall in the gallery, you will wake here."));
        return;
    }
    auto& s=g.investigation;
    s={};s.item=id;s.page=bell::Page::Testimony;s.shade=g.spirit;
    if(id==Upper){s.val[0]=0;s.val[1]=0;}
    if(id==Siren&&has(g,Safe))s.scene=3;
    g.sound(g.spirit?18:17,.44f);
}
Speech speech(const Game& g){
    auto& s=g.investigation;
    switch(s.item){
    case Nurse:
        if(has(g,Fitted))return {{"护士长 · 柳","Willow"},
            {"我试着推了一床过去。到码头，头顶的吊钩就追着我们砸。床上缝了铁条，它把病床当成了货箱。","I tried pushing one across. A hook chased us down the pier. It takes the iron in the beds for freight."},
            {"去东岸停下吊机","Stop the crane at the pier"},1};
        if(has(g,Bedside))return {{"护士长 · 柳","Willow"},
            {"林画的？原来那条蓝线是检修路。老桥下有铁梯，顺着下去，找两边的桥脚。","Lin drew it? That blue line is a service path. Climb down under the bridge. Check both piers."},
            {"查看桥脚","Inspect the piers"},1};
        if(s.scene==0)return {{"护士长 · 柳","Willow"},
            {"你钻过来的那道门，人得侧身过。我们还有十二个下不了床的。水刚才从地砖缝里冒上来了。","You came through that hatch sideways. Twelve here can't stand. Water just came up between the tiles."},
            {"床头那些车轮呢？","What about those wheels?"},1};
        return {{"护士长 · 柳","Willow"},
            {"推得动，转不过弯。十七床那孩子想从旧桥走，还在墙上画过图。那床早空了，我没舍得擦。","They roll. They won't turn on the stairs. The boy in 17 drew us a way over the bridge. I never wiped it off."},
            {"看看十七床","See bed 17"},1};
    case Bed:
        if(!s.scene)return {{"十七床 · 林","Lin / Bed 17"},
            {"你也来量我的床？他们每次量完，就把我抬到楼梯口，再抬回来。最后一次我带了炭笔。","Measuring again? They always carry me to the stairs and back. Last time I took a piece of charcoal."},
            {"你画了什么？","What did you draw?"},2};
        return {{"十七床 · 林","Lin / Bed 17"},
            {"床不用转弯。放平桥就直通船坞。爹总说我小，他自己躺上去试一回就懂了。你去看桥底，我把夹手的地方圈了。","Lower the bridge and it's straight to the boats. Father says I'm too young. Try it on your back, Father. Look under the bridge. I circled where my fingers caught."},
            {"记下林的话","Remember Lin"},2};
    case Wall:
        if(g.spirit)return {{"炭笔还未收起","An unfinished drawing"},
            {"小小的手印把山脚擦花了。桥上，两个大人正试着抬一副担架。图边另有一根吊带，一直伸到绞盘上方。","A palm has smudged the hill. Two figures carry a bed. At the edge a sling rises past the winch into the rafters."},
            {"记下吊带的位置","Mark the sling"},3};
        return {{"墙上的北山","The painted pass"},
            {"抬担架的人画得很小。一个人的大衣上，画着督闸官的三道金线。桥旁是两列数字，涂过又改，最后全划掉了。","A tiny bearer wears the gate marshal's three gold stripes. Two lists of numbers by the bridge have been crossed out."},
            {"收起拓片","Keep a tracing"},3};
    case Spool:
        return {{"空吊带","An empty sling"},
            {"只有影子还系在梁上。记住这道反扣，拉紧时它会在最外一圈打滑。吊机勾中你时也能用它脱身。","Only its shadow hangs here. Learn the slip hitch on the outer loop. It can release you from a crane hook."},
            {"习得脱钩 · 免疫拽回","Learn to slip the hook"},4};
    case Relief:
        if(has(g,Fitted))return {{"桥头的检修图","Bridge diagram"},
            {"新指印抹去了一条锈迹。桥脚的铁梯还通向检修廊。站在桥板上按住下再跳，可以下去。","A fresh handprint on the rust. The iron ladders still reach the gallery. Hold down and jump through the deck."},
            {"离开","Leave"},3};
        return {{"桥头的检修图","Bridge diagram"},
            {"从断处下到桥底。左手铁梯通西桥脚，退棘爪。右手通东桥脚，核对试抬刻度。两处查完，在上方的绞盘放桥。","Drop into the gap. Left ladder to the west pawl. Right to the east trial marks. Check both, then lower the bridge from the high winch."},
            {"抄下检修次序","Note the order"},3};
    case Catch:
        if(has(g,Released))return {{"西桥脚","West pier"},
            {"棘爪已经退出来了，第二齿上的红漆正对指针。","The pawl is free. Red paint on tooth two lines up with the pointer."},
            {"西侧 · 二","West / Two"},4};
        return {{"西桥脚","West pier"},
            {"一颗锈钉卡住了棘爪。用锤柄一撬，底下露出红漆。打到第二齿，西面的栏柱就能缩回去。","A nail has jammed the pawl. Prise it back to expose the paint. The west rail folds at the second tooth."},
            {"拔钉，记下第二齿","Pull the nail / Two"},4};
    case Lower:
        if(!s.scene)return {{"东桥脚 · 旧日的压痕","East pier / Old indentations"},
            {"桥底倒挂着一双发黑的手印。一只手的拇指上包着纱布。指印往右挪了两次，在第三齿停住。","Black handprints on the underside of the bridge. One thumb is bandaged. Two moves to the right. It stops at the third tooth."},
            {"看清最后一格","Study that notch"},4};
        return {{"炭笔圈住的地方","A charcoal ring"},
            {"东栏落到第三齿，圈里的手终于能松开了。回到现世，在桥西边登上木架，找绞盘。","At three the east rail clears the hand. Go back to Matter and climb the scaffold west of the bridge."},
            {"东侧 · 三","East / Three"},4};
    case Upper:
        if(has(g,Fitted))return {{"撤栏绞盘","Hoist"},
            {"两排栏杆已经收进桥腹。把桥上的锁销扣牢，担架就能直达东岸了。","The rails are stowed below the deck. A stretcher can now roll straight to the east pier."},
            {"去东岸","Go east"},4};
        if(!has(g,Released))return {{"西轴卡死了","West axle jammed"},
            {"铁链往桥下绷得笔直。下到断桥底，沿平台往左。在现世把西桥脚的棘爪撬开。","The chain pulls straight down. Drop into the gap and head left. Free the west pawl in Matter."},
            {"离开","Leave"},4};
        if(!has(g,Witness))return {{"指针已断","Missing pointer"},
            {"东边只剩一截断针。下到桥底往右走，在灵界寻找最后一次试抬的痕迹。","Only the stub of an east pointer. Descend under the bridge and look right in Spirit for the last test lift."},
            {"离开","Leave"},4};
        return {{"两根传动轴","Two drive shafts"},
            {"两排铁栏都要收进桥腹。转到各自的检修刻度，拉下手柄放桥。","Fold both railings beneath the deck. Set each axle to its service mark, then pull the handle."},
            {"放桥","Lower"},4};
    case Siren:
        if(has(g,Safe))return {{"交接簿 · 第一船","Transfer book / First boat"},
            {"十二人，一床不少。柳在纸角补了一行小字。「余下病区照此转运。不要等钟响。」","Twelve aboard. Willow adds a line in the margin. Move the other wards the same way. Don't wait for a bell."},
            {"去码头","To the pier"},5};
        if(!has(g,Cleared))return {{"信号线被压住了","Cable pinned"},
            {"吊钩一受力就把整条信号线绷紧了。引开吊机，找机会打掉它胸前的离合器。","The crane is pulling on the cable. Draw it away. Strike the clutch on its chest."},
            {"松开信号线","Let go"},4};
        if(!has(g,Fitted))return {{"两声短响","Two short taps"},
            {"柳在病房那头应了两下。船可以靠岸，病床还过不来。去西面收下桥栏。","Willow answers twice. Boats can land, beds can't pass. Lower the rails in the west."},
            {"去修桥","Repair the bridge"},1};
        return {{"病房的回音","An answer from the ward"},
            {"一声、两声。第三下却像是敲在了枕头上。一个虚弱的声音问：「船上，能看到山吗？」","One tap, two. The third lands on a pillow. A frail voice asks, “Will we see the hills from the boat?”"},
            {"「把床转过来，朝北靠。」","“Turn the bed to the north.”"},1};
    case Ferry:return {{"空泊位","An empty berth"},
        {"系船缆还绕在桩上。沿木道往左，码头尽头有座信号台。","Mooring line still coiled on the cleat. Follow the pier left to the signal post."},
        {"去信号台","Find the signal"},5};
    case Last:
        if(!s.scene)return {{"接船员 · 燕青","Yen, ferryman"},
            {"听说你见过十七床。那孩子托我刻了一条船，刻得实在不像。我怕他笑话，一拖就是六年。","You saw bed 17? He asked me to carve him a boat. Awful little thing. I kept putting it off, afraid he'd laugh. Six years."},
            {"听他讲完","Listen"},5};
        return {{"接船员 · 燕青","Yen, ferryman"},
            {"刚才我把它放进水里了。跑得比我这条还快。拿着，船上备的止血带。留着给你自己用。","Just put it in the water. Faster than mine. Take the spare tourniquet. Keep it for yourself."},
            {"收好止血带","Take the tourniquet"},5};
    default:return {};
    }
}

namespace {
bool activeWinch(const Game& g){
    return g.investigation.item==Upper&&has(g,Released|Witness)&&!has(g,Fitted);
}
void close(Game& g){
    g.investigation={};g.player.invuln=std::max(g.player.invuln,.42f);
}
}
void answer(Game& g,const Input& in){
    auto& s=g.investigation;
    bool closeWinch=activeWinch(g)&&in.mousePressed&&in.mouseX>=578&&in.mouseX<604&&in.mouseY>=39&&in.mouseY<64;
    if(in.escPressed||in.rightMousePressed||closeWinch){close(g);return;}
    bool yes=in.interactPressed||in.enterPressed||in.mousePressed;
    if(activeWinch(g)){
        int mx=in.mouseX,my=in.mouseY;
        if(in.healPressed||(in.mousePressed&&my>296&&mx<340)){s.help=!s.help;return;}
        if(in.leftPressed||in.rightPressed){s.cursor=1-s.cursor;g.sound(17,.41f);return;}
        int direction=int(in.upPressed)-int(in.downPressed);
        if(in.mousePressed&&my>=111&&my<254&&mx>=161&&mx<480){
            s.cursor=mx<320?0:1;direction=my<179?1:-1;
        }
        if(direction){s.val[s.cursor]=(s.val[s.cursor]+direction+5)%5;s.mark=0;g.sound(17+s.val[s.cursor]%3,.46f);return;}
        if(!yes||(in.mousePressed&&(my<289||mx<360)))return;
        if(s.val[0]!=2||s.val[1]!=3){s.mark=2.4f;s.attempts++;g.sound(11,.55f);return;}
        bridge(g.rooms[room]);save(g,Fitted);g.shake=3;g.sound(21);close(g);
        g.announceQuest(tr(g,"桥已放平。东岸的吊机开始沿轨道移动。","Bridge down. The crane stirs on its rails."));
        return;
    }
    if(!yes&&!in.rightPressed)return;
    if(s.scene==0&&((s.item==Nurse&&!has(g,Fitted)&&!has(g,Bedside))||
        s.item==Bed||s.item==Lower||s.item==Last)){s.scene=1;s.age=0;g.sound(17,.35f);return;}
    switch(s.item){
    case Nurse:save(g,Seen);break;
    case Bed:save(g,Bedside);break;
    case Wall:save(g,Mural);break;
    case Spool:
        if(!has(g,Cut)){g.sound(20);g.save.shards+=20;save(g,Cut);
            g.announceQuest(tr(g,"反扣 · 吊钩不再能把你拖走    +20 碎魂","Slip hitch / No hook drag    +20 shards"));}
        break;
    case Catch:save(g,Released);g.sound(21,.6f);break;
    case Lower:save(g,Witness);g.sound(19,.53f);break;
    case Siren:
        if(has(g,Fitted|Cleared)&&!has(g,Safe)){
            g.clinic={0,true};g.save.shards+=60;save(g,Safe);g.sound(22);
            g.announceQuest(tr(g,"第一船 · 灯亮了。往右可搭船去大教堂。  +60 碎魂",
                "First boat / Lights ahead. Sail east to the cathedral.  +60 shards"));
        }
        break;
    case Last:
        if(!has(g,Farewell)){
            save(g,Farewell);g.applyTraits();g.player.hp=g.player.maxHp;g.sound(8);
            g.announceQuest(tr(g,"渡船的止血带 · 本轮生命上限 +10","Boat tourniquet / +10 max health this journey"));
        }
        break;
    default:break;
    }
    close(g);
}
QuestView quest(const Game& g){
    QuestView q;q.title=tr(g,"能看见北山吗","Will We See the Hills?");q.id=watch;
    q.reward=tr(g,"60 碎魂、东岸航线。向接船员领止血带。","60 shards and passage east. Talk to Yen for a tourniquet.");
    q.state=has(g,Safe)?QuestState::Completed:QuestState::Active;
    q.targetRoom=room;
    int point=Hatch;
    if(has(g,Safe)){
        point=has(g,Farewell)?Ferry:Last;
        q.objective=has(g,Farewell)?tr(g,"十二人都已离开病房。渡船直达大教堂。","All twelve are safe. Boats sail to the cathedral."):
            tr(g,"十二人上船。去东岸码头右端，找接船员燕青。","Twelve aboard. Talk to Yen at the far right of the pier.");
    }else if(g.roomId!=room){
        q.objective=tr(g,"从档案所分水阀向左，到上层栈道的检修门。","Take the upper walkway left of the archive valve. Enter the hatch.");
    }else if(!has(g,Seen)&&!has(g,Bedside)&&!has(g,Released)&&!has(g,Witness)){
        point=Nurse;q.realm=1;q.objective=tr(g,"在现世向柳问起病房，或去灵界看看十七床。","See Willow in Matter or visit bed 17 in Spirit.");
    }else if(!has(g,Released)){
        point=Catch;q.realm=1;q.objective=tr(g,"从断桥跳下去，往左退开西桥脚的棘爪。","Jump down the bridge gap. Free the pawl on the left in Matter.");
    }else if(!has(g,Witness)){
        point=Lower;q.realm=2;q.objective=tr(g,"往右越过桥底的水池，在灵界查看东桥脚的手印。","Cross the pool below the bridge. Inspect the right pier in Spirit.");
    }else if(!has(g,Fitted)){
        point=Upper;q.realm=1;q.objective=tr(g,"沿铁梯登上西边的木架。在现世放下桥面。","Climb to the west scaffold. Lower the bridge in Matter.");
    }else if(!has(g,Cleared)){
        q.targetX=float(pos(151));q.targetY=512;q.objective=tr(g,"去东岸，打掉封廊吊机的离合器。","Strike the clutch on the east pier crane.");return q;
    }else{
        q.realm=1;point=Siren;q.objective=tr(g,"在现世拉响东岸信号台，给病房发信。","Call the ward at the signal post in Matter.");
    }
    if(point==Hatch||g.roomId!=room){q.targetRoom=0;q.targetX=hubX;q.targetY=hubY;}
    else{q.targetX=float(pos(fixtures[point].x));q.targetY=float(row(fixtures[point].y));}
    return q;
}
