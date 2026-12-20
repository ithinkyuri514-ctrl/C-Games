// In the upper city, each rediscovered memory is written on the back
// of one chart. Use the old bench, but keep the moving illustration and
// the writing on separate surfaces. The ink is always typeset at UI size.
struct AirLetter:JournalArt {
    int k;
    float t;
    bool pencil;
    AirLetter(Renderer& ink,const Game& game):JournalArt(ink,game),k(g.investigation.item),
        t(g.reducedMotion?2.5f:g.investigation.age),pencil(g.investigation.shade){}
    void draw(){
        Shipyard yard(r,t);
        yard.table(false,true,false,false);
        r.blend(0,0,960,540,0x100e21,pencil?.6f:.22f);
        Scrawl f{r,0,0,1,1};
        C paper=pencil?0xabc8ce:0xffdd9c;
        C edge=pencil?0x6488a4:0xd6955e;
        C fox=pencil?0x366783:0xa84d32;
        // Stack of sheets, linen fold, register lines just visible
        // through the paper and a black silk thread sewn along the spine.
        f.fill(0x1b1221,{{381,73},{853,49},{902,419},{437,456}});
        f.fill(edge,{{386,69},{855,41},{892,406},{429,436}});
        f.fill(mix(paper,fox,.22f),{{411,37},{884,77},{873,437},{410,402}});
        for(int i=0;i<371;i++){
            int j=i+55;
            int x0=404+int(hash(i/3,k)%5);
            int w=455+int(hash(k,i/5)%6);
            f.b(x0-1,j,w+4,1,i<368?edge:fox);
            int short0=std::min(i,366-i);
            if(short0<3)continue;
            float dark=.12f*(1-short0/175.f)+.012f*(hash(8,i)%3);
            f.b(x0+3,j,w-4,1,mix(paper,fox,dark));
        }
        for(int j=0;j<23;j++){
            int a=423+int(hash(j,47)%410),v=67+int(hash(j,23)%327);
            r.blend(a,v,7+int(hash(j,19)%11),1,fox,.12f);
        }
        for(int i=0;i<145;i++){
            int a=419+i*3,v=315+int(43*std::sin(.035f*i+k)+21*std::sin(.088f*i));
            for(int j=-4;j<=4;j++){
                r.blend(a,v+5*j,4,1,fox,.074f);
                if(j==0&&i%6==0)r.blend(a,v+2,2,2,fox,.19f);
            }
        }
        for(int j=0;j<9;j++){
            int v=76+j*39;
            f.oval(415,v,3,3,0x351823);
            f.pen(0x663434,{{398,v+4},{395,v-3},{401,v-6},{415,v}},4);
            f.pen(0xd08d53,{{395,v-3},{401,v-7},{415,v-1}});
        }
        r.blend(426,132,405,2,fox,.79f);r.blend(426,136,405,1,fox,.37f);
        r.blend(427,350,397,1,fox,.42f);
        f.fill(edge,{{824,419},{860,388},{861,421}});
        f.fill(paper,{{822,418},{857,385},{820,386}});
        f.pen(fox,{{820,417},{820,385},{858,385}});
        // A half pressed lacquer seal showing the little fish.
        int ax=847,y=82;
        f.oval(ax-2,y+3,27,27,0x471925);f.oval(ax,y,26,25,pencil?0x205667:0x95262b);
        f.oval(ax,y-2,24,22,pencil?0x508ab8:0xce4328);
        f.oval(ax,y,21,20,pencil?0x184759:0x87212b);
        C gold=pencil?0xc4fffa:0xffb34c;
        f.fill(gold,{{ax-13,y-11},{ax-4,y-4},{ax+5,y-9},{ax+11,y-6},{ax+16,y},{ax+6,y+7},{ax-5,y+5},{ax-13,y+9},{ax-10,y}});
        f.p(ax+8,y-3,fox);f.b(ax+8,y-3,3,3,fox);
        f.seg(ax-4,y,ax+5,y+4,fox,2);
        // The compass on the cloth remains shared across all eight charts.
        DeepWorks tools(r,g,std::min(k,6));
        tools.rim(219,219,143,136,pencil?0x4e9cab:0x9c533b,2);
        tools.rim(219,219,149,141,pencil?0x407580:0x673540);
        for(int j=0;j<64;j++){
            float phi=j*.09817477f;
            int inner=j%4==0?126:132;
            f.seg(219+int(inner*std::cos(phi)),219+int((inner-7)*std::sin(phi)),
                  219+int(141*std::cos(phi)),219+int(134*std::sin(phi)),j%4==0?gold:edge);
        }
        float spin=pencil?.92f:-.56f;
        int dx=int(113*std::cos(spin)),dy=int(113*std::sin(spin));
        f.seg(219-dx,219-dy,219+dx,219+dy,pencil?0x609ca4:0xaa654b);
        for(int j=0;j<8;j++)f.star(219+int(151*std::cos(.785f*j)),219+int(142*std::sin(.785f*j)),4,gold);
        f.gleam(219,213,155,pencil?0x45e6f9:0xff9b48,.24f);
        keepsake();
        r.blend(33,370,360,49,0x150f20,.83f);
        r.blend(0,441,960,99,0x0e0e1a,.8f);
        if(g.investigation.pulse>0&&!g.reducedMotion)r.blend(407,56,452,360,paper,g.investigation.pulse*.48f);
    }
    #include "render_roof_keepsakes.inc"
    void caption(){
        const auto& s=g.investigation;
        const C ink=pencil?0x10223c:0x381921;
        const C heading=pencil?0x194863:0x822a23;
        auto l=loft::title(g,k);
        txt(296,zh?64:66,l,heading);
        auto value=loft::mail(g,k,pencil?2:s.scene);
        auto rows=wrapped(r,249,value);
        int step=std::min(22,128/std::max(1,int(rows.size())));
        int y=151-int(rows.size())*step/2+(step-(zh?12:8))/2;
        for(auto& line:rows){txt(295,y,line,ink);y+=step;}
        txt(296,zh?248:250,pencil?tr("航图上留下的痕迹","Marks on the chart"):
            k==7?tr("留给我的信","The one she left me"):tr("写给棠，未寄","For Tang, unsent"),heading);
        std::string count=pencil?tr("背面","Reverse"):std::to_string(s.scene+1)+"   /   2";
        txt(528-r.textWidth(count),zh?248:250,count,heading);
        centre(141,zh?256:259,loft::placeName(g,k),pencil?Teal:Gold);
        std::string top=k==7?tr("下水的早晨","Launch day"):
             tr("明早   /   船舱里的旧航图    ","Tomorrow    /    Charts in the hold    ")+std::to_string(loft::total(g))+" / 7";
        r.blend(23,14,r.textWidth(top)+28,23,Ink,.87f);
        txt(37,zh?19:21,top,White);
        uiButton(112,301,186,42,pencil?tr("Q   看信","Q   Read"):tr("Q   透过纸背","Q   Hold to the light"),pencil);
        uiButton(322,301,220,42,pencil?tr("E   回到信里","E   Back to the letter"):s.scene?tr("E   收好","E   Put away"):tr("E   继续读","E   Keep reading"),true);
        uiButton(575,12,57,33,"Esc",false);
    }
};
