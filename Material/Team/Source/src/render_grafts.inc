// Actual objects found in the sealed gallery. A patrol sees them at their
// original size. The ledger enlarges the same stitches, cuts and water marks.
void exhibit(Renderer& r,int x,int y,int s,int id){
    Figure a{r,x,y,s,1};
    constexpr uint32_t red=0xb43945,thread=0xff8d63,paper=0xf1d999,oak=0x99573c,
        shade=0x592d37,steel=0x67829a,tin=0xb1cfcd,dark=0x272039;
    if(id==0){
        for(int v=1;v<22;v++){
            int d=std::max(5,int(9*std::sin(v*.17f)+3-v*.13f));
            a.patch(-d-1,v,2*d+3,1,Ink);a.patch(-d,v,2*d+1,1,oak);
            a.patch(2-d,v,d+3,1,v<3?0xb37650:0xdba666);
            if(v%3==1)a.pin(5-d,v,paper);
        }
        a.patch(-6,19,13,2,shade);a.patch(-7,20,14,1,Gold);
        a.thread(-6,17,-9,9,paper);a.thread(4,17,7,11,shade);
        a.patch(-6,4,10,10,shade);a.patch(-5,5,8,8,paper);
        for(int u=-6;u<=4;u+=2)a.pin(u,13,thread);
        a.patch(-4,10,6,1,oak);a.patch(-4,8,3,1,oak);a.bead(3,6,2,2,red);a.pin(3,7,thread);
    }else if(id==1){
        for(int f:{1,-1}){
            Figure b{r,x+s*(f>0?-4:4),y-(f<0?0:4*s),s,f};
            b.patch(-8,0,14,5,Ink);b.patch(-10,1,6,3,Ink);b.patch(-3,3,9,14,dark);
            b.patch(-9,2,13,2,oak);b.patch(-6,4,10,2,shade);
            b.patch(-2,5,6,11,oak);b.patch(2,6,3,10,shade);b.thread(-8,4,-3,6,Gold);
            b.patch(-4,15,11,3,shade);b.patch(-4,17,11,1,Gold);
            for(int i=7;i<14;i+=2)b.patch(-3,i,4,1,tin);
            b.thread(4,15,8,11,red);b.bead(7,10,2,2,Gold);b.pin(7,9,shade);
        }
    }else if(id==2){
        a.patch(-7,0,15,17,shade);a.patch(-6,1,8,15,oak);
        for(int i:{-5,-1,1,4})a.thread(i,3,i+1,15,shade);
        for(int v:{4,12})for(int u=-7;u<=7;u++)a.pin(u,v+int(std::sin(u)),v==4?tin:Teal);
        for(int i=-1;i<3;i++)a.thread(-10+i,21,8+i,6,i==0?Gold:oak);
        for(int i=0;i<7;i++)a.thread(3+i,7,7+i,2,i==1?paper:oak);
        a.thread(-12,21,-10,19,tin);
        for(int u=0;u<5;u++)a.thread(1+u*2,17+u%2,3+u*2,20+u%2,steel);
    }else if(id==3||id==7){
        for(int u=-12;u<=12;u++){
            int bend=int(std::cos(u*.28f)*1.9f);int h=17-((u*19+24)%7==2);
            a.patch(u,2+bend,1,h,oak);
            a.patch(u,4+bend,1,h-3,id==3?0x345274:paper);
            a.pin(u,2+bend,shade);
        }
        for(int u:{-12,11}){
            a.patch(u,0,3,21,oak);a.patch(u,1,1,20,Gold);a.patch(u-1,20,5,2,paper);
        }
        if(id==3){
            a.thread(-8,13,-4,7,tin);a.thread(-4,7,6,15,tin);
            a.thread(6,15,4,8,steel);a.thread(-4,7,4,8,steel);
            a.jewel(-8,13,Gold);a.jewel(-4,7,Gold);a.jewel(6,15,Teal);
            a.thread(2,6,6,10,thread);a.thread(6,6,2,10,thread);
        }else{
            for(int j=0;j<7;j++)a.patch(j<4?-8:1,16-(j%4)*2,6-j%3,1,oak);
            a.patch(1,9,8,1,red);a.bead(7,5,3,3,red);a.jewel(7,5,Gold);
            a.thread(-10,4,4,16,Ink);a.thread(1,14,7,21,steel);a.thread(3,13,8,20,Ink);
        }
    }else if(id==4||id==6){
        for(int j=0;j<2;j++){
            int u=7-14*j,v=5+j*7;
            int f=1-j*2;
            a.patch(u-5,v-4,11,10,shade);
            a.patch(u-4,v-3,9,8,id==4?paper:steel);
            a.patch(u-5,v-4,11,1,Gold);
            a.patch(u-3,v,7,1,oak);a.patch(u-3,v-2,5,1,oak);
            a.thread(u,v+4,u-f*3,v+9,red);a.thread(u-f*3,v+9,0,17-j*2,thread);
            a.bead(u,v+4,1,1,red);
        }
        if(id==6){
            a.thread(-10,2,9,18,tin);a.thread(9,18,9,21,tin);a.thread(9,21,6,17,tin);
            a.bead(-1,10,2,2,red);a.bead(3,13,2,2,red);a.pin(-1,11,thread);a.pin(3,14,thread);
        }else{
            a.thread(-2,5,-1,16,0x83b278);a.bead(-4,7,2,1,0xa8d579);a.bead(1,12,2,1,0x679951);
        }
    }else{
        for(int j=-1;j<=1;j++){
            a.patch(j*10-3,1,7,17,dark);a.patch(j*10-2,1,5,16,j<0?oak:j?tin:steel);
            a.patch(j*10-2,2,1,15,j<0?thread:j?White:tin);
        }
        a.patch(-13,5,26,6,shade);a.patch(-12,8,25,2,oak);
        a.bead(0,12,9,9,dark);a.bead(0,12,8,8,red);a.bead(0,12,6,6,shade);
        for(int f:{-1,1})a.thread(-5,12-5*f,5,12+5*f,Gold);
        a.bead(0,12,3,3,oak);a.bead(0,12,1,1,tin);a.jewel(-6,17,thread);
    }
}
struct LedgerArt : JournalArt {
    using Pg=wake::Page;
    const wake::Visit& v;
    const wake::Memorial& m;
    LedgerArt(Renderer& rr,const Game& gg):JournalArt(rr,gg),v(gg.vigil),m(gg.save.funerals){}
    void skill(){
        if(g.mode!=Mode::Playing||!m.seen)return;
        bool ready=m.equipped>=0;
        auto s=ready?"X  "+w(wake::tale(m.equipped).skill):tr("N  缝合簿","N  Grafts");
        if(ready&&wake::together(m,m.equipped))s+=" +";
        C a=ready?wake::path(m.equipped).color:Gold;
        bool ok=v.recovery<=0&&g.player.energy>=18;
        if(ready&&!ok)s+=v.recovery>0?"  "+std::to_string(int(std::ceil(v.recovery)))+"s":tr("  缺魂","  -18");
        int w=std::max(74,r.textWidth(s)+17+(ready?15:0));
        r.blend(6,81,w,18,Ink,.8f);
        txt(11,zh?84:87,s,ready&&!ok?Muted:a);
        if(ready)txt(w-8,87,"N",Gold);
        if(v.shield>0)box(6,98,int(w*v.shield/3.6f),v.blocks>1?3:1,Teal);
    }
    void route(int id){
        const bool here=wake::active(g)&&m.current==id;
        const int lo=wake::shaft(id),hi=wake::mouth(id),jct=wake::court(id);
        const C hue=wake::path(id).color;
        const int bit=wake::mark(id);
        box(246,156,333,83,0x090f1e);
        auto at=[&](int column){return 253+column*313/(jct+44);};
        auto top=[](int height){return 158+height;};
        int a=at(lo),b=at(hi),d=top(wake::vault(id));
        for(int x=1;x<jct+44;x++){
            int y=top(wake::road(id,x));
            ln(at(x),y,at(x),231,0x202139);
            ln(at(x),y,at(x-1),top(wake::road(id,x-1)),0x8494ad);
        }
        for(int c:{lo,hi}){
            ln(at(c),top(wake::road(id,c)),at(c),d,0x8c745f);
            gem(at(c),top(wake::road(id,c)),2,Gold);
        }
        ln(a,d,b,d,0x8c745f);
        gem((a+b)/2,d,4,hue);gem((a+b)/2,d,2,m.found&bit?hue:Ink);
        gem(at(wake::rest(id)),top(wake::ledge(id))-3,4,m.rest&bit?Gold:Muted);
        if(!(m.fallen[id]&wake::rulerBit))gem(at(jct),top(wake::ledge(id))-4,5,0xed7067);
        if(here){
            for(auto& e:g.enemies)if(!e.dead&&(e.id==wake::firstFoe+9||e.id==wake::firstFoe+10))
                gem(at(int(e.x/16)),top(int(e.y/16))-4,3,0xf35951);
            int x=at(int(g.player.x/16)),y=top(int(g.player.y/16));
            ln(x,y-3,x-3,y-9,Teal);ln(x,y-3,x+3,y-9,Teal);box(x-2,y-9,5,4,Teal);
        }
        txt(252,zh?206:208,tr("物证","Clue"),hue);
        txt(483,zh?212:215,tr("路炉","Hearth"),Gold);
        txt(531,zh?212:215,(m.fallen[id]&wake::rulerBit)?tr("出口","Exit"):tr("守卫","Boss"),(m.fallen[id]&wake::rulerBit)?Teal:0xe98179);
    }
    void index(){
        int id=v.cursor,k=wake::mark(id),wins=wake::wins(m);
        const auto& a=wake::tale(id);
        C hue=wake::path(id).color;bool won=m.fallen[id]&wake::rulerBit;
        frame(tr("七人之名   /   缝合簿","SEVEN NAMES   /   GRAFT LEDGER"),
              tr("战技   ","ARTS   ")+std::to_string(wins)+" / 8");
        txt(55,zh?60:64,tr("W S  选页     N  合上","W S  Select   N  Close"),Muted);
        for(int i=0;i<8;i++){
            bool yes=i==id,done=m.fallen[i]&wake::rulerBit;
            int y=77+i*27;
            box(51,y,179,25,yes?0x363037:0x141f2d);
            C c=wake::path(i).color;
            if(yes)box(51,y,2,25,c);
            gem(63,y+12,5,c);
            if(!done)gem(63,y+12,4,Ink);
            if(m.seen&wake::mark(i))gem(63,y+12,2,c);
            if(wake::together(m,i))txt(201,y+9,"+",Teal);
            txt(75,y+(zh?6:9),clipped(r,w(wake::tale(i).place),139),yes?White:done?c:Muted);
            if(i==m.equipped)txt(218,y+9,"X",Gold);
        }
        if(wins==8)uiButton(52,296,177,23,m.decision?tr("G  尾声","G  Afterword"):tr("G  处理原件","G  Decide its fate"),true);
        else centre(141,302,tr("寻回七人和最后一页","Seven and the blank page"),Muted);
        txt(247,zh?63:65,w(a.skill)+"    /    "+(won?tr("已继承","Inherited"):tr("击败守卫后继承","Defeat the guardian")),hue);
        wrapLines(r,247,83,332,w(a.effect),0xc0cfd0,2);
        ln(247,115,578,115,0x3e3f48);
        if(v.line==0){
            if((m.seen&k)||wake::active(g)){
                wrapLines(r,247,120,332,wake::active(g)&&id==m.current?wake::objective(g):w(a.clue),White,2);
                route(id);
            }else{
                wrapLines(r,247,125,332,w(a.clue),White,3,16);
                wrapLines(r,247,186,332,tr("旧物连着胸口的缝线。到灵界问死者，到物质界找遗物。","A red seam ties you to each relic. Hear the dead in Spirit. Search for evidence in Matter."),Muted,3);
            }
        }else if(v.line==1){
            txt(247,126,(m.found&k)?w(a.artifact):tr("物质界   /   物证","Matter   /   Evidence"),Gold);
            wrapLines(r,247,148,332,(m.found&k)?w(a.truth):tr("沿井口的吊索下到旧街。两井之间有一件实物，查清来历就能解开路炉边的机关，削去守卫的护甲。也可以带着它的护甲迎战。","Ride a winch down. Between two shafts lies a clue to the ward by the hearth. Break it to weaken the guardian, or fight it at full strength."),White,5,15);
            if(m.found&k){
                const auto& job=wake::job(id);
                std::string outcome=wake::together(m,id)?"+ "+w(job.gift):
                    w(job.name)+"   "+std::to_string(wake::finished(m,id))+"/"+std::to_string(job.steps)+tr("    井下触发","  Below");
                txt(247,225,clipped(r,outcome,332),Teal);
            }
        }else{
            txt(247,126,(m.spoken&k)?w(a.voice):tr("灵魂界   /   回声","Spirit   /   Echo"),Teal);
            std::string line=(m.farewell&k)?w(a.parting):(m.spoken&k)?w(a.confession):
                tr("门内的遗物旁留着回声。按 Q 换界。","Inside the door, an echo lingers by a relic. Shift with Q.");
            wrapLines(r,247,148,332,line,White,5,15);
            if(!(m.farewell&k))txt(247,225,tr("战后触碰东侧的红线，记下真名。","After battle touch the thread to the east."),Muted);
        }
        uiButton(246,248,330,27,v.line==0?tr("Q   路线        1 / 3    >","Q    Route       1 / 3    >"):
            v.line==1?tr("Q   物证        2 / 3    >","Q    Evidence    2 / 3    >"):
            tr("Q   留言        3 / 3    >","Q    Message     3 / 3    >"),false);
        uiButton(246,283,333,31,won?tr("E   装配战技     X 施放   18 魂能","E   Equip art     X Cast   18 energy"):
                 tr("E   查看路线","E   View route"),won);
    }
    void picture(){
        const bool record=v.page==Pg::Vote||v.page==Pg::Epilogue;
        const bool voice=v.page==Pg::Conversation;
        int id=record?7:v.cursor;
        C color=wake::path(id).color;
        int cy=164;
        box(55,75,128,233,0x091121);
        for(int f:{-1,1})for(int i=0;i<6;i++)ln(119+f*(51-i*3),85+i*2,119+f*(58-i*3),142,mix(0x283446,color,.16f));
        for(int l:{67,171})ln(l,105,l,258,0x3d4051);
        for(int k=0;k<101;k++){
            int span=int(std::sqrt(float(51*51-(k-50)*(k-50))));
            int y=cy+k-50;
            box(119-span,y,2*span+1,1,mix(0x101a2a,color,.11f+span*.001f));
            r.pixel(119-span,y,color);r.pixel(119+span,y,color);
        }
        r.glow(119,cy,60,color,.22f);
        if(voice)faded(r,118,cy+53,graftVoice[id],g.time,3);
        else exhibit(r,117,cy+33,3,id);
        for(int f:{1,-1})for(int a:{-1,1})gem(119+f*52,cy+a*62,3,color);
        gem(119,cy-55,5,color);gem(119,cy+55,5,color);
        wrapLines(r,75,244,97,record?tr("缝合簿原件","First copy"):voice?w(wake::tale(id).voice):w(wake::tale(id).artifact),color,3,14);
        for(int k=0;k<8;k++){
            int x=70+k*14;
            gem(x,295,4,(m.fallen[k]&wake::rulerBit)?wake::path(k).color:0x384451);
            if(k==id)gem(x,295,2,White);
        }
    }
    void show(){
        if(v.page==Pg::Index){index();return;}
        int id=v.cursor;
        const auto& a=wake::tale(id);
        bool vote=v.page==Pg::Vote||v.page==Pg::Epilogue;
        frame(tr("七人之名    /    ","SEVEN NAMES    /    ")+(vote?tr("最后一针","Last Stitch"):w(a.place)),v.page==Pg::Conversation?tr("灵界回声","Echo"):tr("N  合上","N  Close"));
        picture();
        bool choice=v.page==Pg::Vote||v.page==Pg::Riddle;
        std::string title,body,follow;
        std::string more=tr("E    记下","E   Remember");
        switch(v.page){
        case Pg::Conversation:
            title=v.line?tr("你问    ","You ask    ")+w(a.reply):w(a.voice);
            body=w(v.line?a.confession:a.opening);
            if(!v.line)more=tr("E   追问","E   Ask");
            else follow=tr("物质界的两口井之间，有人留下了物证。","In Matter, search between the two shafts for evidence.");
            break;
        case Pg::Relic:
            title=w(a.artifact);body=w(a.truth);
            follow=tr("东边路炉旁有座机关。物证能帮你拆掉守卫的护甲。","The ward by the eastern hearth feeds the guardian. Use this evidence to disarm it.");
            if(!wake::together(m,id))
                follow=tr("留在井下，与灵界回声合力可强化战技。也可以带物证往东，在路炉旁拆掉守卫的护甲。","Work with the echo here to strengthen your art. Or take this clue east to disarm the ward by the hearth.");
            else follow=w(wake::job(id).result);
            break;
        case Pg::Riddle:
            title=tr("解开机关","Disarm the ward");
            body=w(a.question);
            follow=v.line?tr("卡住了。再看一眼物证。","It jams. Read the evidence again."):tr("物证    ","Evidence    ")+w(a.artifact);break;
        case Pg::Outcome:
            title=tr("解开的结","The unknotted stitch");body=w(a.unbound);
            follow=tr("守卫失去护甲。红印护卫仍守着它的门。","The guardian's armour is gone. Check for stamped guards at its gate.");
            if(!wake::waiting(g))follow=wake::objective(g);
            break;
        case Pg::Goodbye:
            title=tr("心跳里多出的那一声","A beat you can call your own");body=w(a.parting);
            follow=tr("战技   ","Inherited   ")+w(a.skill)+"   /   "+w(a.effect);
            if(wake::victories(m)==255&&!m.decision)more=tr("E   翻到最后一页","E   Turn to the last page");
            break;
        case Pg::Vote:
            title=tr("两份底册","Two copies");
            body=tr("莉丝留了两份底册。一份给家属，一份留给你。交出名字，家人就能认领死者，王庭的旧吏也能顺着笔迹找到他们。磨掉名字，这段来历将只剩你能作证。","Lys made two copies. Their families can claim the dead by name, but the Crown's surviving clerks can trace them too. Rub out the names and only you will know who they were.");
            follow=tr("选定后记入本轮存档。","Your decision lasts this cycle.");break;
        case Pg::Epilogue:{
            title=m.decision==1?tr("回执","Receipts"):tr("针孔","Needle holes");
            body=m.decision==1?tr("七户人家各收到自己那一页。第一封回信只写了一行字。「燕珂总说，等孩子长出牙来，就把面包烤脆些。她等到了吗？」","Each family gets its page. The first reply reads, 'Yan Ke always said she'd bake a crisper loaf once the child had teeth. Did she get the chance?'"):
                tr("莉丝把磨去名字的纸迎着光。七处针孔，一处也没少。她把纸收回袖袋。「要是有人来找他们，我带他来问你。你还认得每一道疤。」","Lys holds the page to the light. Seven pinholes. She folds it into her cuff. 'If anyone comes looking I'll send them to you. You know each scar.'");
            const char* cn[]={"你攥着空白的第八页。","余烬圣所的饭桌多了七只空碗。","灵魂之门已开。有人愿意再回来，坐一会儿。","炉边另挂了一本新册。第一页上只有你的名字。","天亮后，安缇留下的红线晒在了圣所的窗台。"};
            const char* en[]={"You keep the eighth page.","Seven empty bowls sit on the sanctuary table.","The gate stands open. Some return to sit a while.","A new register by the kiln bears only your name.","At dawn, Antea's thread dries on a sanctuary sill."};
            int k=std::clamp(g.save.endingOutcome,0,4);follow=tr(cn[k],en[k]);break;}
        default:return;
        }
        wrapLines(r,202,73,374,title,Gold,2,15);
        wrapLines(r,202,109,374,body,White,choice?5:6,16);
        if(!follow.empty())wrapLines(r,202,choice?194:216,374,follow,v.page==Pg::Riddle&&v.line?0xf09979:Teal,choice?1:3,14);
        if(choice){
            for(int k=0;k<3;k++){
                std::string word=v.page==Pg::Vote?(k==0?tr("我还没想好","Leave the pages for now"):k==1?
                    tr("把每一页送到家人手里","Send each page to a family"):tr("磨去名字，交还莉丝","Erase the names and return it to Lys")):w(a.answers[k]);
                uiButton(200,216+k*30,375,26,word,v.selection==k);
            }
        }else uiButton(200,267,375,39,more,true);
    }
};
