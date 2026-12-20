    void privateTracker(){
        auto& f=casebook.local();
        if(!f.accepted||f.resolved)return;
        int k=routeView.track>=0?routeView.track:city::missing(g);
        if(k>=0&&k<3&&(f.found&(1<<k)))k=city::missing(g);
        bool home=k<0||k==3;
        int a=city::location(g),dest=0,y=0,realm=0;
        std::string sign;
        if(!home){
            auto& e=routeView.evidence[k];
            dest=e.x;y=e.y;realm=k==0?1:2;
            if(e.spot==city::Discovery::Underground&&!city::below(g,e.site)){
                auto& s=routeView.sites[e.site];
                bool east=g.player.x>(s.east+s.west)/2;
                dest=east?s.east:s.west;
                y=east?s.upperEast:s.upperWest;
                if(std::abs(dest-g.player.x)<71&&std::abs(y-g.player.y)<16)sign=tr("下井","Descend");
            }
        }else{
            realm=1;float best=1e8f;
            for(auto& o:g.room().objects)if(o.kind==ObjectKind::Witness&&std::abs(g.player.x-o.x)<best){
                best=std::abs(g.player.x-o.x);dest=int(o.x);y=int(o.y);
            }
        }
        if(city::below(g,a)&&(home||a!=routeView.evidence[k].site||routeView.evidence[k].spot!=city::Discovery::Underground)){
            auto& shaft=routeView.sites[a];
            bool east=dest>g.player.x;
            dest=east?shaft.east:shaft.west;y=east?shaft.upperEast:shaft.upperWest;
            if(std::abs(dest-g.player.x)<80)sign=tr("出井","Climb");
        }
        if(sign.empty()){
            int dx=int(dest-g.player.x);
            if(std::abs(dx)>43)sign=dx<0?"< "+std::to_string(-dx/16):std::to_string(dx/16)+" >";
            else if(std::abs(y-g.player.y)>40)sign=y>g.player.y?" v ":" ^ ";
            else sign=realm&&realm!=int(g.spirit)+1?" Q ":" E ";
        }
        std::string title=home?tr("返回委托人 · 物","Witness · Matter"):w(city::personal(casebook.current/10).trace[k]);
        if(!home)title+=k?tr(" · 灵"," · Spirit"):tr(" · 物"," · Matter");
        std::string count=std::to_string(bits(f.found))+"/3";
        int tail=25+r.textWidth(sign)+r.textWidth(count);
        int width=std::min(249,std::max(153,tail+r.textWidth(title)));
        int x=634-width;
        r.blend(x,78,width,19,0x100f22,.83f);
        gem(x+6,87,2,Violet);
        txt(x+12,zh?81:84,clipped(r,title,width-tail),0xddb1fc);
        txt(627-r.textWidth(sign),hasCjk(sign)?81:84,sign,White);
        txt(621-r.textWidth(sign)-r.textWidth(count),84,count,Muted);
    }
    void portrait(int chapter,int x,int y,bool group=false){
        box(x,y,100,141,0x705540);box(x+1,y+1,98,139,0x18212d);
        for(int i=-47;i<=47;i++){
            int h=int(std::sqrt(2209.f-i*i));
            box(x+50+i,y+50-h,1,75+h,0x202a38);
        }
        r.glow(x+50,y+65,52,chapter%3?0x9f6597:0xf1a745,.17f);
        sigil(r,x+50,y+52,chapter,0x775840,33);
        for(int d:{-1,1}){
            gem(x+50+43*d,y+7,2,Gold);gem(x+50+43*d,y+134,2,Gold);
            ln(x+50+d*40,y+51,x+50+d*40,y+120,0x453c37);
        }
        if(group&&g.spirit)bondMark(r,x+50,y+99,chapter,g.time,3);
        else if(group)familiarSprite(r,x+50,y+99,chapter,g.time,3);
        else if(g.spirit&&routeView.panel==P::Echo)faded(r,x+48,y+121,witnessBase+chapter,g.time,3);
        else if(g.spirit)anchorProp(r,x+45,y+122,7,3,g.time);else witnessSprite(r,x+45,y+122,chapter,g.time,3);
        ln(x+9,y+123,x+91,y+123,0x7f6548);
        if(!group&&(routeView.panel==P::Talk||routeView.panel==P::Echo||routeView.panel==P::Verify||routeView.panel==P::Signed)){
            box(x+5,y+124,90,17,0x11192a);
            centre(x+50,y+(zh?125:129),g.canShift()?tr("Q  换界","Q   Shift"):tr("门外受阻","Blocked"),g.spirit?Teal:Gold);
        }
        for(int i=0;i<14;i++){
            int a=x+12+int(hash(i,chapter)%73);
            int b=y+102-(int(g.time*9+hash(i,523)%91)%91);
            r.pixel(a,b,i%4?0xa27f60:Gold);
        }
    }
    void people(){
        int chapter=casebook.current/city::casesPerDistrict;
        const auto& f=casebook.local();const auto& person=city::district(chapter);
        const auto& story=city::personal(chapter);
        auto mark=std::to_string(bits(f.found))+"/3";
        std::string who=w(person.witness);
        if(routeView.panel==P::Echo||routeView.panel==P::Verify||routeView.panel==P::Signed){
            auto& a=city::testimony(chapter);int key=1<<chapter;
            bool ghost=routeView.panel==P::Echo,signedOff=(g.save.funerals.verified&key)!=0;
            frame(tr("双界证词   /   ","TESTIMONY   /   ")+w(person.name),
                tr("核实  ","SIGNED   ")+std::to_string(bits(g.save.funerals.verified))+" / 12");
            portrait(chapter,57,74);
            centre(107,231,ghost?tr("亡者  /  灵","Dead / Spirit"):tr("生者  /  物","Living / Matter"),ghost?Teal:Gold);
            gem(106,277,16,0x51413b);gem(106,277,14,0x191f33);
            sigil(r,106,277,chapter+1,signedOff?Gold:ghost?Teal:Muted,10);
            txt(175,76,ghost?w(a.voice):who,ghost?Teal:Gold);
            if(routeView.panel==P::Verify){
                wrapLines(r,174,103,394,w(a.question),White,3,15);
                txt(174,157,routeView.answerFailed?tr("两份证词对不上。Esc 离开，按 Q 回灵界重听。","That does not match. Esc, then Q to hear the echo again."):tr("说出亡者告诉你的细节。","Tell the witness what you heard."),routeView.answerFailed?0xf39071:Teal);
                for(int i=0;i<4;i++)uiButton(171,180+i*31,402,27,i==3?tr("稍后再谈  /  先聊别的","Later  /  Ask about something else"):w(a.options[i]),routeView.selection==i);
            }else{
                wrapLines(r,176,102,395,ghost?(signedOff?veil::lastWord(g,chapter):w(a.story)):w(a.consequence),White,5,16);
                ln(177,189,571,189,0x4f463d);
                bool heard=(g.save.funerals.witnessed&key)!=0;
                std::string note=ghost&&!signedOff?
                    (heard?tr("证词已存。Q 回物质界，找","Saved. Q to Matter for "):
                     tr("按 E 记下证词。带回物质界，找","E to record this first. Take it to "))+who:
                    tr("证词已核实。截断这片街区首领的仪式，额外补充一瓶药，破绽延长。","Verified. Interrupt the district boss's rite to refill a flask and extend its opening.");
                wrapLines(r,176,201,395,note,Teal,3,15);
                uiButton(177,262,395,38,ghost?(heard?tr("E    合上口供","E   Close account"):tr("E    记下口供","E   Take statement")):tr("E    收下心烬，继续交谈","E   Take heart coal and continue"),true);
            }
        }else if(routeView.panel==P::Talk){
            frame(who,w(person.name));
            portrait(chapter,57,74);
            txt(173,74,w(story.name),Gold);
            std::string msg=f.resolved?w(story.truth):f.found==7?w(story.question):w(story.request);
            wrapLines(r,173,97,397,msg,White,4);
            std::string note=f.resolved?tr("同行 · ","Companion · ")+w(story.token):f.accepted?city::traceHint(g,city::missing(g)):tr("私事 · 三件物证   /   同行者与两枚心烬","Optional · 3 clues   /   Companion and 2 heart coal");
            txt(173,156,clipped(r,note,403),Teal);
            for(int i=0;i<4;i++)uiButton(171,180+i*31,402,27,city::talkLine(g,i),routeView.selection==i);
            centre(107,230,f.resolved?w(story.token):tr("物证  ","Clues  ")+mark,Teal);
            familiarSprite(r,106,276,chapter,g.time,2);
            centre(107,291,tr("双灯棋  ","Wins  ")+std::to_string(bits(f.wins))+" / 10",Gold);
        }else if(routeView.panel==P::Investigation){
            frame(tr("私事   /   ","Personal   /   ")+w(story.name),mark);
            txt(60,70,who,Teal);
            wrapLines(r,60,91,515,w(story.request),White,3,14);
            for(int i=0;i<3;i++){
                int y=145+i*36;
                bool found=f.found&(1<<i),select=routeView.selection==i;
                box(59,y,518,32,select?0x3e3433:0x172434);
                box(59,y,2,32,select?Gold:0x35435a);
                gem(76,y+16,6,found?Teal:i?Violet:Gold);
                if(!found)gem(76,y+16,4,Ink);
                txt(91,y+(zh?9:12),w(story.trace[i]),select?Gold:White);
                std::string desc=found?tr("查阅证词","Review evidence"):city::traceHint(g,i);
                txt(563-r.textWidth(desc),y+(zh?9:12),desc,found?Teal:Muted);
            }
            auto action=f.resolved?tr("炉边故人 · 更换同行者","Friends by the fire · Change companion"):
                f.found==7?tr("找委托人对证 · 第 1、5 或 10 站","Give your answer to the witness · Stop 1, 5 or 10"):
                tr("标记下一件物证","Track next clue");
            uiButton(59,266,518,32,action,routeView.selection==3);
            centre(318,305,tr("回车  查阅或标记    /    Esc  返回","Enter to read or track   /   Esc to leave"),Muted);
        }else if(routeView.panel==P::Evidence||routeView.panel==P::Victory){
            bool win=routeView.panel==P::Victory;
            int k=std::clamp(routeView.inspect,0,2);
            auto& b=routeView.board;
            frame(win?tr("双灯棋   /   两盏灯都回家了","Twin Lights   /   Both are home"):w(story.name),
                win?std::to_string(b.history.size())+tr(" 步"," moves"):mark);
            portrait(chapter,61,84,win);
            txt(182,86,win?who:w(story.trace[k]),Gold);
            wrapLines(r,182,111,382,win?city::gameReply(g,chapter):w(story.evidence[k]),White,5,15);
            std::string info=win?(routeView.firstWin?tr("首次胜出 · 碧玉 +1    魂屑 +16","First win · Jade +1    Shards +16"):
                tr("这一局的彩头已经领过了。","The prize for this board was already claimed.")):
                f.resolved?w(story.truth):city::traceHint(g,city::missing(g));
            wrapLines(r,182,196,382,info,Teal,4,14);
            uiButton(64,269,247,29,win?tr("回到桌边","Talk"):tr("收好证物","Keep the evidence"),routeView.selection==0);
            uiButton(324,269,247,29,win?tr("再来一盘","Play again"):tr("整理线索","Review clues"),routeView.selection==1);
        }else if(routeView.panel==P::Answer){
            frame(w(story.name),who);
            wrapLines(r,72,77,482,w(story.question),Gold,3);
            if(routeView.answerFailed)wrapLines(r,72,125,482,w(story.objection),0xf9a791,4);
            else{
                for(int i=0;i<3;i++){
                    gem(81+i*166,146,3,Teal);txt(93+i*166,zh?140:143,clipped(r,w(story.trace[i]),142),Teal);
                }
            }
            for(int i=0;i<4;i++)uiButton(72,193+i*28,492,25,i<3?w(story.options[i]):tr("再看看物证","Read the clues again"),routeView.selection==i);
        }else if(routeView.panel==P::Reunion){
            int k=std::clamp(routeView.selection,0,11);
            auto& other=casebook.friends[k];const auto& c=city::personal(k);const auto& d=city::district(k);
            int count=0;for(auto& ally:casebook.friends)count+=ally.resolved;
            frame(g.spirit?tr("隔界守护   /   同行印记","Across the Veil   /   Companion bonds"):tr("炉边故人   /   同行者","Friends by the fire   /   Companions"),std::to_string(count)+" / 12");
            for(int i=0;i<12;i++){
                int x=54+i%4*69,y=77+i/4*63;bool have=casebook.friends[i].resolved;
                box(x,y,64,57,i==k?0x4b3735:have?0x1a3636:0x151f2d);
                box(x,y,64,2,i==k?Gold:have?Teal:0x26364b);
                if(have){
                    if(g.spirit)bondMark(r,x+32,y+47,i,g.time,2);
                    else familiarSprite(r,x+32,y+44,i,g.time,2);
                    if(casebook.familiar==i)gem(x+55,y+9,4,Gold);
                }else{
                    sigil(r,x+32,y+30,i,0x3c5266,14);
                    if(i<=casebook.unlocked/10)txt(x+5,y+6,std::to_string(bits(casebook.friends[i].found))+"/3",Muted);
                }
            }
            centre(188,278,tr("方向键选择   ·   回车切换","Arrows select   ·   Enter equips"),Muted);
            bool known=k<=casebook.unlocked/10;
            txt(344,80,known?w(d.witness):tr("尚未相遇","Not yet met"),Teal);
            txt(344,102,known?w(c.token):"---",Gold);
            if(known){
                wrapLines(r,344,125,230,other.resolved?w(c.power):tr("调查 · ","Look into · ")+w(c.name),White,4,13);
                if(casebook.verdict[k])wrapLines(r,344,183,230,w(casebook.verdict[k]==1?d.aftermathMercy:d.aftermathOath),0xd6b387,5,13);
                else wrapLines(r,344,190,230,w(d.name),Muted,2);
            }
            uiButton(344,262,229,32,!other.resolved?tr("还需完成私事","Solve their mystery"):casebook.familiar==k?tr("留在炉边","Rest by the fire"):g.spirit?tr("系上印记","Bind this sign"):tr("邀请同行","Travel together"),other.resolved);
        }
    }
    void boardGame(){
        auto& b=routeView.board;auto& p=b.now;
        int ch=casebook.current/city::casesPerDistrict;
        constexpr C ivory=0xf6d99c,blue=0x6fe4de;
        bool night=p.world!=0;
        std::string stat=std::to_string(b.history.size())+tr(" 步    最少 "," moves    Par ")+std::to_string(b.need);
        frame(tr("双灯棋   /   ","Twin Lights   /   ")+w(city::district(ch).witness),stat);
        box(61,64,244,244,0x805839);box(62,65,242,242,0x100e1c);
        for(int i=0;i<49;i++){
            int x=64+i%7*34,y=67+i/7*34,q=b.board[i],a=x+16,c=y+17;
            bool wall=q==1,closed=q>=2&&q!=2+p.world;
            C color=q==2?ivory:q==3?blue:night?0x617299:0x847564;
            C spot=q>=2?mix(0x132135,color,.27f):night?(i%2?0x222642:0x272d4b):(i%2?0x413337:0x4d3d3c);
            box(x,y+2,33,31,wall?0x15182a:closed?0x18202a:spot);
            ln(x,y+1,x+32,y+1,mix(color,Ink,.36f));
            if(wall){
                for(int j=0;j<4;j++){
                    int v=y+3+j*7;
                    for(int z=0;z<2;z++){
                        int start=z?16+4*(j%2):1;
                        int end=z?32:15+4*(j%2);
                        box(x+start,v,end-start,6,0x313044);
                        box(x+start,v,end-start,1,0x575266);
                    }
                }
            }else{
                for(int d:{-1,1})gem(a+12*d,c+11,1,mix(color,Ink,.2f));
                if(q>=2){
                    for(int d:{-1,1})ln(a+13*d,c-11,a+13*d,c+10,color);
                    gem(a,c-12,2,color);
                }
                if(closed)for(int j=0;j<5;j++)ln(x+5+5*j,y+26,x+9+5*j,y+8,mix(color,Ink,.54f));
            }
            if(i==b.hearth){
                r.glow(a,c,16,0xff8834,.29f);
                for(int d:{-1,1})for(int j=0;j<3;j++)ln(a,c-13+j,a+12*d,c-2+j,ivory);
                box(a-9,c,19,11,0x2c1d2a);box(a-6,c+2,13,9,0x993a2b);
                gem(a,c+7,4,0xffae3c);gem(a+1,c+5,2,White);
            }
            for(int k=0;k<3;k++)if(b.wick[k]==i){
                bool lit=p.lit&(1<<k);
                if(!lit){r.glow(a,c,14,color,.22f);gem(a,c,8,0x2a1724);gem(a,c,6,Gold);gem(a,c,3,White);}
                else{ln(a-4,c,a,c+5,Teal);ln(a,c+5,a+7,c-6,Teal);}
            }
            if(i==p.girl){
                int t=a-(i==p.dog?5:0);
                r.circle(t,c,9,0x181828);r.circle(t,c-3,6,0xd25c55);r.circle(t+1,c-3,4,0xffcca2);
                box(t-1,c-4,1,2,Ink);box(t+3,c-4,1,2,Ink);
                box(t-4,c+1,9,7,0xb53b42);ln(t-4,c+2,t+3,c+2,ivory);
                for(int d:{-1,1})ln(t+5*d,c,t+7*d,c+9,0xff9567);
            }
            if(i==p.dog)familiarSprite(r,a+(i==p.girl?6:0),c+10,0,g.time);
        }
        txt(320,71,night?tr("灵界   /   上下相反","Spirit   /   Vertical mirror"):
            tr("物质界   /   左右相反","Matter   /   Horizontal mirror"),night?blue:ivory);
        std::string rule=tr("方向键走，狗跟着镜像移动。借墙挡住一方，一起取三盏灯，再同站屋中。Q 换界，金格属物质，青格属灵界。",
            "Walk with arrows. Walls stop either pawn. Collect 3 lights, then meet at the house. Q swaps realms. Gold is matter, teal is spirit.");
        wrapLines(r,320,94,257,rule,White,5,13);
        auto label=b.helper<0?routeView.note:tr("提示 · ","Hint · ")+std::string(
            b.helper==0?tr("向上","Up"):b.helper==1?tr("向右","Right"):b.helper==2?tr("向下","Down"):
            b.helper==3?tr("向左","Left"):tr("Q 换界","Shift with Q"));
        if(label.empty())label=tr("灯盏   ","Lights   ")+std::to_string(bits(p.lit))+" / 3";
        centre(448,159,label,Gold);
        constexpr int xx[]={426,471,426,381,426},yy[]={182,213,244,213,213};
        for(int k=0;k<5;k++){
            uiButton(xx[k],yy[k],42,28,k==4?"Q":"",b.helper==k);
            if(k==4)continue;
            int x=xx[k]+21,y=yy[k]+14,dx=(k==1)-(k==3),dy=(k==2)-(k==0);
            C color=b.helper==k?Gold:0xbacdde;
            for(int d:{-1,1})for(int t:{0,1})
                ln(x-3*dx+dy*5*d+t,y-3*dy+dx*5*d,x+3*dx+t,y+3*dy,color);
        }
        for(int k=0;k<3;k++){
            std::string tool=k==0?tr("1 提示","1 Hint"):k==1?tr("2 撤销","2 Undo"):tr("3 重来","3 Reset");
            uiButton(320+k*87,281,83,24,tool,false);
        }
    }
