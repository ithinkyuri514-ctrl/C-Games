// The inn's dining room shares one table and one view. Its present-day
// repair work vanishes on the older side of the glass.
struct SupperArt:JournalArt {
    const wake::Memorial& m;
    const wake::Visit& v;
    const bool past;
    const float t;
    const C rim,linen,brass,plank,felt,light;
    explicit SupperArt(Renderer& canvas,const Game& game):
        JournalArt(canvas,game),m(game.save.funerals),v(game.vigil),past(game.spirit),
        t(game.reducedMotion?5.f:game.time),rim(past?0x89edec:0xffd686),
        linen(past?0x8494c4:0xffe0ab),brass(past?0x5e84a6:0xce8548),
        plank(past?0x242040:0x54262a),felt(past?0x143450:0x842f37),light(past?0x83a6ff:0xff914a){}
    void dish(int x,int y,int a,int b,C c){
        for(int i=-b;i<=b;i++){
            int d=int(a*std::sqrt(1.f-float(i*i)/(b*b+.4f)));
            box(x-d,y+i,d*2+1,1,c);
        }
    }
    void window(int x,int arch){
        C night=past?0x171945:0x202037;
        C sky=past?0x168793:0xb85e57;
        const int roof=52+arch;
        for(int u=-47;u<=47;u++){
            int k=std::abs(u);
            int z=roof+k*k/77+k/5;
            ln(x+u,z-7,x+u,142,k>44?brass:Ink);
            if(k>41)continue;
            for(int j=z;j<=137;j+=4)
                box(x+u,j,1,4,mix(night,sky,(j-roof)/78.f));
            if(k%8==0)r.pixel(x+u,z-3,brass);
            int j=z+int(hash(x,u)%62);
            if(u%5==0)r.pixel(x+u,j,linen);
        }
        if(x==320){
            r.glow(x,80,47,rim,.33f);r.circle(x,78,20,rim);
            r.circle(x+(past?0:6),past?78:72,past?17:18,past?0x101731:0x44304a);
            if(past){r.circle(x,78,6,Teal);gem(x,78,5,White);}
        }
        // Low slate aprons and seven separate silhouettes on the horizon.
        for(int i=0;i<7;i++){
            int u=x-36+i*12,y=83+int(hash(x,i)%31);
            C wall=i%2?0x22213c:0x292848;
            box(u-5,y,11,54,wall);
            int n=int(hash(x*3,i)%10);
            for(int j=0;j<15+n;j++){
                int d=(15+n-j)*5/(15+n);box(u-d,y-j,2*d+1,1,wall);
            }
            ln(u,y-18-n,u,y,wall);
            for(int j=0;j<4;j++)if(hash(u,j)%2)box(u-2+j%2*4,y+4+j/2*8,1,4,past?0x9aeacd:0xe69961);
        }
        for(int d:{-1,1}){
            int u=x+22*d;
            box(u-2,roof+11,5,80,Ink);ln(u-1,roof+11,u-1,136,plank);
            ln(x+d,roof,u,roof+29,Ink);ln(u,roof+29,u+18*d,roof+19,Ink);
        }
        for(int y:{88,117,137}){box(x-42,y,85,3,Ink);box(x-42,y,84,1,plank);}
        if(past){
            // The cut through the old glass reaches into the drowned city.
            ln(x-14,roof+12,x-7,78,0x779cca);ln(x-7,78,x-10,89,rim);
            ln(x-7,77,x-27,74,0x779cca);ln(x-10,89,x+9,114,0x779cca);
            for(int i=0;i<13;i++){
                int z=118+i*2;
                int u=x-38+int(hash(x,i)%51)+int(std::sin(t+i)*4);
                box(u,z,3+int(hash(i,x)%20),1,i%4?0x3a4d7c:0x82e5da);
            }
        }
    }
    void lantern(int x,int y){
        C flame=past?Teal:0xffb556;
        ln(x,0,x,y,brass);
        for(int i=4;i<y-6;i+=6){box(x-1,i,3,4,Ink);ln(x-1,i,x-1,i+3,linen);}
        for(int i=-7;i<=7;i++){
            int n=std::abs(i);
            box(x+i,y-6+n,1,24-2*n,Ink);
            if(n<6)box(x+i,y+1,1,11,n==5?brass:flame);
        }
        box(x-7,y-1,15,2,brass);box(x-6,y+12,13,1,brass);
        gem(x,y+19,2,rim);box(x-2,y+2,4,10,0xfff7cd);
        r.glow(x,y+5,39,flame,.35f+.04f*std::sin(t*3+x));
        r.glow(x,y+5,17,flame,.48f);
    }
    void setting(){
        r.clear(past?0x0c1128:0x150f1d);
        for(int i=0;i<12;i++)for(int j=0;j<23;j++){
            int x=30*j-(i%2)*16,y=13*i;
            C c=mix(plank,Ink,.19f+.09f*(hash(j,i)%6));
            box(x,y,29,12,c);box(x+2,y,26,1,mix(c,brass,.16f));
        }
        for(int x:{92,206,320,434,548})window(x,x==320?-7:6);
        for(int x:{35,149,263,377,491,605}){
            box(x-9,0,19,145,Ink);box(x-7,2,14,142,plank);
            for(int j:{-6,2,4})ln(x+j,12,x+j,142,mix(plank,brass,.28f));
            for(int y:{47,91,129}){
                box(x-10,y,21,6,Ink);box(x-9,y+1,19,3,brass);
                gem(x,y+4,3,Ink);gem(x,y+3,1,linen);
            }
            for(int d:{-1,1})for(int j=0;j<6;j++)ln(x+d*6,73+j,x+d*44,39+j,j==5?brass:plank);
        }
        for(int d:{-1,1}){
            int u=d<0?0:609;
            for(int j=0;j<6;j++){
                int x=u+5*j;
                box(x,21,6,121,j%2?felt:mix(felt,Ink,.3f));
                ln(x,39,x,139,mix(felt,linen,.22f));
                if(past)ln(x,92-j*4,x+7*d,96-j*4,Ink);
            }
            box(u,92,32,4,brass);box(u,93,32,1,linen);
        }
        box(0,0,640,43,Ink);
        for(int j=0;j<13;j++){box(j*52-14,0,51,41,mix(plank,Ink,.48f));box(j*52-11,0,1,40,plank);}
        box(0,39,640,8,Ink);box(0,40,640,2,brass);box(0,44,640,2,plank);
        for(int x:{35,149,263,377,491,605}){
            if(x!=605)for(int j=0;j<114;j++){
                int y=40+int(std::sin(j*.02755f)*14);
                r.pixel(x+j,y,brass);
                if(j%14==1){ln(x+j,y,x+j,y+6,plank);gem(x+j,y+7,2,j%42==1?rim:brass);}
            }
            lantern(x,x%3==0?62:55);
        }
        for(int j=0;j<62;j++){
            int x=int(hash(54,j)%638),y=142-(int(hash(43,j)%88)+int(t*(5+j%5)))%88;
            r.pixel(x,y,j%3?brass:rim);if(j%12==0)r.glow(x,y,5,light,.39f);
        }
    }
    void chair(int i){
        int x=93+i*76;
        bool focus=!v.selection&&i==v.cursor,here=wake::seated(g,i,past);
        C trim=focus?rim:brass;
        C frame=past?0x273158:0x622f2c;
        if(focus){
            r.glow(x,119,60,rim,.19f);
            for(int k=-28;k<=28;k++)if((k+28)%5==1)ln(x+k,85+std::abs(k)/3,x+k,142,mix(rim,plank,.78f));
        }
        for(int j=-24;j<=24;j++){
            int y=91+(j*j)/62;box(x+j,y,1,142-y,Ink);
            box(x+j,y+2,1,4,frame);
            if(std::abs(j)<19)box(x+j,y+7,1,141-y-7,mix(felt,Ink,.52f));
            if(std::abs(j)<20)r.pixel(x+j,y+3,trim);
        }
        for(int d:{-1,1}){
            int a=x+d*22;box(a-2,94,5,49,Ink);box(a-1,94,2,46,frame);
            gem(a,96,5,Ink);gem(a,96,3,trim);r.pixel(a,95,linen);
        }
        if(here){
            if(past)faded(r,x,160,graftVoice[i],t,2);
            else{
                constexpr int folk[]={11,13,14,11,2,5,12};
                Figure fig{r,x,163,2,i>3?-1:1};
                fig.person(folk[i],t,false,false);
                if(i==0){
                    fig.bead(-1,29,6,3,0xf0ddbd);fig.patch(-7,27,13,2,0xcd8354);
                    fig.bead(-6,30,3,2,0xffedce);fig.bead(4,31,3,2,0xffedce);
                    fig.patch(-4,9,9,6,0xffe2ae);fig.thread(-5,15,5,15,0xa45239);
                }
                if(i==1){fig.patch(-5,9,12,7,Ink);fig.patch(-4,10,10,5,0x354358);fig.jewel(1,12,linen);}
                if(i==3){fig.thread(-4,17,3,12,Gold);fig.bead(3,13,1,1,rim);fig.patch(0,24,4,1,0xbc4854);}
                if(i==5)fig.patch(-5,25,12,2,0xc65731);
            }
        }else{
            C c=wake::seated(g,i,!past)?rim:brass;
            int h=114;
            ln(x-5,h,x+4,h-8,c);ln(x-5,h,x+4,h+7,c);
            ln(x+5,h,x-4,h+8,c);ln(x+5,h,x-4,h-7,c);
            gem(x,h,2,c);
        }
        if(focus){
            int y=68+int(2*std::sin(t*3));
            gem(x,y,8,Ink);gem(x,y,6,rim);gem(x,y,3,plank);
            for(int j=0;j<4;j++)ln(x-j,y+11-j,x+j,y+11-j,rim);
        }
    }
    void course(int x,int index){
        bool here=wake::seated(g,index,past),selected=!v.selection&&index==v.cursor;
        C plate=selected?rim:linen;
        int bit=1<<index;
        C seam=(m.toasts&bit)?Teal:(m.answers&bit)?Violet:(m.voices&bit)?Gold:brass;
        dish(x,160,23,6,mix(plank,Ink,.6f));
        dish(x,157,18,5,plank);dish(x,156,18,5,plate);dish(x,156,14,3,felt);
        int f=index==3?-1:1;
        ln(x+f*21,161,x+f*25,151,brass);ln(x+f*22,161,x+f*26,151,plate);
        dish(x+f*26,150,3,3,plate);
        if(!here||past){
            if(index==6||!here){
                dish(x,155,11,3,plate);dish(x,152,10,5,plate);
                box(x-5,146,11,3,brass);box(x-4,146,9,1,linen);
            }else{
                for(int j=0;j<5;j++)gem(x-10+j*5,154-int(3*std::sin(t*2+j)),1,j%2?Teal:Violet);
                ln(x-12,154,x+10,154,0x498895);
            }
        }else{
            if(index==0||index==5){
                dish(x,153,13,6,0x88432e);dish(x,151,12,5,0xdf813f);
                for(int a=-6;a<=7;a+=5)ln(x+a-2,152,x+a+1,147,0xffcf7a);
            }else{
                dish(x,153,11,5,plate);dish(x,151,12,4,plank);
                dish(x,151,10,3,index%2?0xdb7541:0x9b4934);
                dish(x-4,150,4,1,rim);dish(x+4,151,2,1,0xbac984);
            }
            for(int c:{-4,3})for(int k=0;k<11;k++){
                int d=int(std::sin(t*2+k*.4f+c)*2);
                r.blend(x+c+d,145-k,1,1,linen,.8f-k*.06f);
            }
        }
        if(selected){box(x-34,169,69,2,rim);box(x-32,171,65,12,plank);}
        for(int d:{-1,1}){ln(x+d*10,177,x+d*27,177,seam);gem(x+d*28,177,1,seam);}
        gem(x,177,6,Ink);gem(x,177,4,seam);
        if(!(m.toasts&bit))gem(x,177,2,(m.voices&bit)?White:plank);
        else{ln(x-2,177,x,179,Ink);ln(x,179,x+3,175,Ink);}
    }
    void board(){
        box(0,141,640,54,Ink);box(0,143,640,24,plank);
        for(int j=0;j<6;j++){
            int y=143+j*4;
            ln(0,y,640,y,mix(plank,brass,.47f));
            for(int k=0;k<24;k++){
                int x=int(hash(k,j)%630);
                box(x,y+2,3+int(hash(k,24-j)%14),1,mix(plank,Ink,.38f));
            }
        }
        box(0,166,640,20,felt);box(0,166,640,1,brass);box(0,185,640,1,brass);
        for(int i=0;i<7;i++)course(93+i*76,i);
        for(int x:{33,607}){
            dish(x,158,13,4,Ink);dish(x,156,10,3,brass);
            for(int d:{-1,0,1}){
                int a=x+d*9,y=119+std::abs(d)*11;
                ln(a,y+9,x,153,brass);box(a-2,y,5,12,brass);
                box(a-1,y,3,12,linen);box(a-1,y-3,1,4,Ink);
                gem(a,y-6,4,rim);box(a,y-10,1,7,White);r.glow(a,y-6,21,light,.32f);
            }
        }
    }
    void eighth(){
        // Look into the water from the player's side of the table. There
        // is a place here for a single soul, even after all seven goodbyes.
        box(0,189,640,171,Ink);box(0,190,640,153,mix(plank,Ink,.76f));
        for(int j=0;j<12;j++){
            box(0,192+13*j,269,12,mix(plank,Ink,.17f+.09f*(j%4)));
            for(int k=0;k<8;k++)box(int(hash(k,j)%211),195+13*j+k,36,1,mix(plank,brass,.11f));
        }
        box(34,192,177,155,felt);
        for(int u:{36,206}){box(u,192,3,155,brass);for(int y=199;y<345;y+=14)gem(u,y,3,linen);}
        dish(124,272,78,46,Ink);dish(124,268,78,44,brass);
        dish(124,265,75,45,linen);dish(124,264,71,41,brass);
        dish(124,263,69,39,linen);dish(124,264,62,34,plank);
        dish(124,265,60,33,past?0x18263c:0x9a3b22);
        for(int i=0;i<20;i++){
            int x=92+int(hash(i,8)%64),y=247+int(hash(9,i)%35);
            dish(x,y,3+i%5,2,past?0x28456e:i%3?0xe68e45:0x79a055);
        }
        if(past){
            r.circle(122,262,24,0x395b85);r.circle(122,262,19,0x0a1c38);
            for(int j=0;j<8;j++){
                int x=122+int(29*std::sin(j*.7854f)),y=263+int(24*std::cos(j*.7854f));
                gem(x,y,4,Ink);gem(x,y,2,rim);
            }
            gem(122,262,9,Teal);gem(122,262,6,Ink);gem(122,262,3,White);
        }
        r.glow(117,247,73,light,.23f);
        for(int j=0;j<12;j++)ln(214+j,329,228+j/2,259,j<2?linen:brass);
        dish(229,247,13,21,linen);dish(230,248,10,17,brass);
        dish(227,244,7,13,plank);dish(224,248,2,5,rim);
        for(int c:{-28,-11,3,21})for(int k=0;k<42;k++){
            int a=124+c+int(std::sin(k*.177f+t+c)*(k*.12f+2));
            int y=251-k;
            r.blend(a,y,3,1,linen,.57f-k*.013f);
        }
        txt(291,203,tr("第八副碗筷","An eighth place"),rim);
        txt(497,203,tr("生命上限 +8","Max health +8"),Teal);
        std::string note=past?tr("七道影子都低着头。你在碗里看见自己的倒影。抬一抬手，只有它跟着动。有人在碗底刻了一行小字，「借你的那双手，往后想做点什么？」",
            "Seven bowed heads. You lift a hand. Only the face in the broth moves with you. A line is cut into the bowl. 'What will you do with those hands we lent you?'"):
            tr("杏把面包往你这边推了推。莉丝问你叫什么，问到一半，自己笑了。她把多出来的那张名牌翻过去，等着你自己写。你在背面写下了今晚的菜单。",
            "Apricot passes the bread. Lys starts to ask your name, smiles and turns the last card over for you to write it yourself. On the back you write tonight's menu.");
        wrapLines(r,291,229,306,note,White,5,14);
        uiButton(291,305,144,27,past?tr("Q   吃晚饭","Q   Eat"):tr("Q   看碗底","Q   Look inside"),true);
        uiButton(445,305,154,27,tr("E   回席间","E   Return"),true);
    }
    void dialogue(){
        int i=v.cursor,bit=1<<i;
        auto& a=wake::setting(i);
        bool here=wake::seated(g,i,past);
        bool unlocked=m.cooked&bit;
        box(26,194,588,119,past?0x0e172b:0x18121c);
        ln(27,194,612,194,mix(brass,Ink,.47f));
        ln(375,203,375,272,mix(brass,Ink,.52f));
        txt(41,202,wake::tableName(g,i),rim);
        std::string code=std::to_string(i+1)+" / 7";
        txt(362-r.textWidth(code),205,code,brass);
        wrapLines(r,41,223,323,wake::tableLine(g,i,v.line),White,4,14);
        if(past){
            txt(390,202,tr("隔席回音","A message across time"),Teal);
            const char* zhLine= !here?"座上只剩旧物。循着左侧的线索，去找留下它的人。":
                (m.toasts&bit)?"回话已送到。椅背上的线结松开了。":
                (m.answers&bit)?"你带来了回话。把它捎给等候的人。":
                (m.voices&bit)?"已记下往事。换回物质界，替这位客人捎句话。":"听完这段往事，或许有人已经等了十三年。";
            const char* enLine= !here?"Follow the clue to find who left this seat.":
                (m.toasts&bit)?"Reply delivered. The knot at the back of the chair has come loose.":
                (m.answers&bit)?"You have their reply. Give it to the one waiting here.":
                (m.voices&bit)?"Shift back to Matter. Tell the guest here what you heard.":"Someone may have waited thirteen years to hear the rest.";
            wrapLines(r,390,224,204,tr(zhLine,enLine),0xb0c7db,3,14);
        }else{
            txt(390,202,w(a.dish),Gold);
            auto cost=pack::name(g,pack::Group::Goods,a.ingredient);
            int qty=g.save.bag.stock[a.ingredient];
            std::string state=!here?tr("客人还没到","Awaiting guest"):
                v.notice==1?tr("还缺一份","Need one more"):
                v.notice==3||i==m.meal?tr("正在享用","Active"):
                unlocked?tr("已学会，可免费换餐","Learned / switch freely"):cost+"  "+std::to_string(qty)+" / 1";
            txt(390,223,clipped(r,state,205),v.notice==1?0xff9280:Muted);
            wrapLines(r,390,244,202,w(a.effect),White,2,14);
        }
        bool flip=!here||(!past&&!(m.voices&bit));
        std::string go=flip?(past?tr("E   查看现在的座位","E   See this seat now"):tr("E   查看从前的座位","E   See this seat then")):
            v.line?tr("E   回想初次见面","E   Listen again"):
            past?((m.answers&bit)?tr("E   捎回回答","E   Bring the reply"):tr("E   记下往事","E   Hear the rest")):
            ((m.answers&bit)?tr("E   重温回话","E   Recall their answer"):tr("E   转述往事","E   Carry the message"));
        uiButton(41,282,332,27,go,true);
        if(!past){
            std::string cook=!here?tr("等客入席","Guest absent"):m.meal==i?tr("已生效","Active"):
                unlocked?tr("G   换餐","G   Switch dish"):tr("G   一起下厨","G   Cook together");
            uiButton(385,282,212,27,cook,here&&m.meal!=i);
        }else{
            int replies=0;
            for(int k=m.toasts;k;k&=k-1)replies++;
            centre(489,zh?289:291,tr("已回信  ","Replies   ")+std::to_string(replies)+" / 7",Teal);
        }
        ln(41,320,597,320,plank);
        txt(41,332,tr("A / D  选座    Q  换界    Esc  离开","A / D  Seat    Q  Shift    Esc  Leave"),Muted);
        std::string active=m.meal<0?tr("每次享用一道菜","One dish at a time"):
            tr("餐点  ","Dish   ")+w(wake::setting(m.meal).dish);
        if(v.notice==4)active=tr("门外被挡住了","Exit obstructed");
        txt(597-r.textWidth(active),332,active,m.meal<0?Muted:rim);
    }
    void draw(){
        setting();
        for(int i=0;i<wake::seatCount;i++)chair(i);
        board();
        if(!g.reducedMotion&&v.arrival>0)r.blend(0,0,640,189,Ink,.84f*v.arrival/.28f);
        uiButton(29,18,128,27,past?tr("Q  灵魂界","Q  Spirit"):tr("Q  物质界","Q  Matter"),true);
        box(219,14,202,33,Ink);box(221,16,198,29,plank);
        for(int x:{234,406}){gem(x,30,4,brass);gem(x,30,2,rim);}
        centre(320,zh?23:26,m.toasts==wake::wholeTable&&!v.selection?
            tr("F   第八副碗筷","F    An eighth place"):tr("旅店  ·  留一副碗筷","A place kept for you"),rim);
        uiButton(583,17,30,31,"X",false);
        if(v.selection)eighth();else dialogue();
    }
};
