    // These silhouettes must stay legible without colour or animation.
    // Their three fixed frames are the registration holes of the press.
    void mark(int x,int y,int id,C c){
        static constexpr unsigned sigils[][11]={
            {0x020,0x030,0x038,0x0bc,0x19e,0x39e,0x336,0x326,0x18c,0x0d8,0x070}, // flame
            {0x104,0x088,0x050,0x020,0x0f8,0x18c,0x306,0x3fe,0x020,0x020,0x070}, // bell
            {0x020,0x020,0x222,0x222,0x3fe,0x122,0x122,0x0a2,0x07c,0x020,0x070}, // fork
            {0x01c,0x030,0x060,0x0c2,0x0c7,0x181,0x180,0x0c2,0x0c6,0x07c,0x038}, // moon
            {0x000,0x104,0x0f8,0x18c,0x272,0x673,0x272,0x18c,0x0f8,0x104,0x000}, // eye
            {0x101,0x183,0x1c7,0x0ee,0x06c,0x038,0x010,0x038,0x07c,0x0c6,0x082}, // shears
            {0x070,0x088,0x104,0x088,0x070,0x020,0x020,0x020,0x03c,0x028,0x03c}, // key
            {0x020,0x020,0x0a8,0x124,0x1fc,0x020,0x020,0x3fe,0x1fc,0x0f8,0x000}, // ship
        };
        for(int i=0;i<11;i++)for(int j=0;j<11;j++)if(sigils[id][i]&(1u<<j))
            box(x-10+2*j,y-10+2*i,2,2,c);
    }
    void prints(){
        const auto& b=routeView.plate;
        const auto& ep=city::episode(g,b.page);
        const bool read=city::traced(g,b.page);
        C ink=b.echo?0x101c31:0x271d25,thread=b.echo?0x2c4b59:0x553838;
        C pen=b.echo?Teal:Gold;
        frame(tr("蜡拓片    /    ","Wax print    /    ")+city::caseTitle(g,b.page),
              b.echo?tr("灵界印","Spirit impression"):tr("物质印","Matter impression"));
        box(55,65,285,155,thread);box(56,66,283,153,ink);
        for(int i=0;i<2000;i++){
            int x=58+int(hash(2,i)%279),y=68+int(hash(14,i)%148);
            box(x,y,i%4==0?2:1,1,mix(ink,thread,.35f));
        }
        for(int d:{-1,1}){
            int x=197+d*132;
            for(int k=-5;k<=5;k++)ln(x,142+12*k,x-d*(k%2?3:6),142+12*k,thread);
            for(int m:{-1,1}){
                int y=142+m*69;
                ln(x,y,x-20*d,y,thread);ln(x,y,x,y-11*m,thread);
                ln(x,y-11*m,x-11*d,y,thread);gem(x,y,3,pen);
            }
        }
        Relief(r,g,197,145,4,b.page,b.echo).draw();
        for(int k=0;k<3;k++){
            int x=57+k*95;
            bool on=b.focus==k;
            C accent=on?(b.miss==k?0xff8970:read||b.hint?Teal:Gold):thread;
            box(x,222,91,52,accent);
            box(x+1,223,89,50,on?(read||b.hint?0x1c353c:0x352933):0x151f2d);
            mark(x+45,244,city::glyph(g,b.page,k,b.echo),on?White:pen);
            if(on){
                for(int d:{-1,1}){gem(x+45+d*30,245,3,accent);gem(x+45+d*30,245,1,Ink);}
                box(x+32,271,27,3,accent);
            }
            centre(x+46,259,std::to_string(k+1),on?accent:Muted);
        }
        box(348,68,1,205,0x363b48);
        txt(359,70,tr("第五站  ·  现场记录","Stop five  /  Field notes"),Gold);
        wrapLines(r,359,91,224,w(ep.clue),White,4,13);
        ln(360,147,583,147,0x393941);gem(583,147,2,pen);
        if(read){
            txt(359,156,tr("原主留下的余音","The owner's echo"),Teal);
            wrapLines(r,359,176,225,w(city::impression(b.page).echo),White,5,13);
            bool all=bits(casebook.book[b.page].found)==city::siteCount;
            gem(365,255,5,Violet);gem(365,255,2,Gold);
            wrapLines(r,377,249,207,all?tr("本案隐匣已全部开启","All caches opened"):
                tr("M   路炉图标出了未开的隐匣","M   Caches marked on this route"),Violet,2,12);
        }else{
            txt(359,156,tr("谁留下了这道刻痕？","Whose hand left this mark?"),Teal);
            wrapLines(r,359,176,224,tr("蜡上叠着三道印。对照事发时的旧痕，找出位置一直没变的那道。按 Q 翻面，用左右键选出原印。",
                    "One mark on the wax matches the original imprint in Spirit. Use Q to compare, then left or right to select the mark that did not move."),White,5,13);
            std::string note=b.miss==-2?tr("先按 Q 翻面，再确认刻痕。","Use Q to see the other side first."):
                b.miss>=0?tr("这枚印移过位置。再看一眼。","That one moved. Look again."):
                b.hint?tr("已标出原印。对照两面再确认。","The original is framed. Compare both."):
                tr("翻动拓片不会改变脚下的世界。","Turning the print won't shift you.");
            wrapLines(r,359,248,225,note,b.miss!=-1?0xffab86:b.hint?Teal:Muted,2,13);
        }
        uiButton(55,284,125,26,b.echo?tr("Q  看物质印","Q  Matter"):tr("Q  看灵界印","Q  Spirit"),false);
        if(!read){
            uiButton(185,284,105,26,tr("F  提示","F  Hint"),false);
            uiButton(295,284,176,26,tr("E  确认刻痕","E  Check mark"),true);
        }else centre(328,zh?291:293,tr("余音已收进卷宗","Echo filed in the casebook"),Teal);
        uiButton(476,284,110,26,tr("R  收起","R  Back"),read);
    }
