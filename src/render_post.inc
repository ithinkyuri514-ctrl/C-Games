    void guestBook(int x,int y){
        // The register in the inn. A key lies between two stitched pages.
        C ink=g.spirit?0x365972:0x8b5b40;
        C paper=g.spirit?0xb4e5dd:0xffdda5,trim=g.spirit?Teal:Gold;
        for(int d:{-1,1}){
            for(int i=0;i<34;i++){
                int a=x+d*i,b=y-20-(33-i)*i/46;
                box(a,b,1,44,0x402434);
                box(a,b+37,1,5,0x803136);
                r.pixel(a,b+40,trim);
                if(i>=31)continue;
                box(a,b+1,1,37,0xb38764);
                box(a,b+1,1,34,mix(paper,ink,i==0?.85f:i*.0061f));
                if(i>=4&&i<=26)r.pixel(a,b+5,0xab5b42);
                unsigned seed=hash(i/3,d);
                for(int j=0;j<6;j++){
                    if(i<5||i>=27||i%8==3||(seed>>(j*3))%6==1)continue;
                    r.pixel(a,b+9+4*j+int(seed>>j&1),j==4?0xc75a45:ink);
                }
            }
            ln(x+d*32,y-19,x+d*32,y+22,0xb88353);
        }
        box(x-1,y-19,3,40,ink);
        for(int i=-1;i<=1;i++)ln(x-2,y+i*10,x+2,y+i*10+2,trim);
        box(x-11,y+12,4,19,0xa03540);
        ln(x-9,y+25,x-7,y+30,0xca5845);
        for(int i=0;i<11;i++){
            ln(x+1+i,y+16-i,x-6+i,y+16-i,0x44333b);
            ln(x+1+i,y+15-i,x-6+i,y+15-i,trim);
        }
        ln(x-3,y+15,x+19,y-7,0x714436);ln(x-2,y+15,x+20,y-7,0xffc667);
        for(int d:{0,4})ln(x+1+d,y+13-d,x+4+d,y+16-d,Gold);
        r.circle(x+20,y-7,6,0x815838);r.circle(x+20,y-8,6,Gold);
        r.circle(x+20,y-8,3,ink);r.pixel(x+18,y-12,White);
        r.glow(x+14,y-3,23,trim,.24f);
    }
    void mailDesk(){
        int ch=casebook.current/city::casesPerDistrict;
        const auto& a=city::dispatch(ch);
        int save=city::sealPosition(g,ch);
        bool sent=save==0;
        auto accent=g.spirit?Teal:Gold;
        frame(tr("摆渡人的信   /   ","Ferryman's Letter   /   ")+w(city::episode(ch*city::casesPerDistrict+city::mailCase).name),
            sent?tr("已送达","Delivered"):tr("两界信印","Twin seal"));
        constexpr int cx=162,cy=151;
        const float t=g.reducedMotion?0.f:g.time;
        auto point=[&](float angle,float radius){
            float a0=(angle-2)*.7853981634f;
            return std::pair<int,int>{cx+int(std::round(std::cos(a0)*radius)),cy+int(std::round(std::sin(a0)*radius))};
        };
        auto disk=[&](int radius,C color){r.circle(cx,cy,radius,color);};
        C edge=sent?0x598c81:0x795540;
        disk(83,0x0c111f);disk(81,edge);disk(80,0x201e2c);
        for(int j=0;j<64;j++){
            auto [x,y]=point(j*.125f,80);
            auto [u,v]=point(j*.125f,j%8==0?73.f:j%4==0?76.f:78.f);
            ln(x,y,u,v,j%8?0x795c47:Gold);
        }
        int base=city::stampOrigin(ch);
        int middle=city::notch(save,1);
        int gap[4]={city::notch(save,0),middle,city::notch(save,2),0};
        const C zones[]={0xc18145,0xa68cc2,0x49b6b8};
        int angle=base;
        for(int k=0;k<3;k++){
            int rad=71-k*18;
            C c=zones[k];
            bool active=sent||k==1||g.spirit==(k==2);
            disk(rad,mix(c,Ink,.21f));disk(rad-1,mix(c,Ink,active?.57f:.76f));
            disk(rad-3,mix(c,Ink,active?.78f:.87f));
            for(int slot=0;slot<8;slot++){
                auto [x,y]=point(slot+.5f,rad-2.f);auto [u,v]=point(slot+.5f,rad-17.f);
                ln(x,y,u,v,mix(c,Ink,.65f));
                auto [h,d]=point(slot+.5f,rad-8.f);
                gem(h,d,2,Ink);gem(h,d,1,mix(c,Ink,.43f));
            }
            int curve=city::stampCurve(ch,k);
            float start=float(angle+gap[k]);
            for(int j=0;j<36;j++){
                float f=j/35.f;
                auto [x,y]=point(start+f*f*(3.f-2.f*f)*curve,rad-17*f);
                r.circle(x,y,3,0x100f1b);
            }
            for(int j=0;j<36;j++){
                float f=j/35.f;
                auto [x,y]=point(start+f*f*(3.f-2.f*f)*curve,rad-17*f);
                r.circle(x,y,1,mix(c,White,active?.37f:.11f));
                if((j-int(t*23)+512)%16<2)r.pixel(x,y,White);
            }
            for(int j:{0,1}){
                auto [x,y]=point(start+curve*j,rad-17.f*j);
                gem(x,y,4,Ink);gem(x,y,3,c);gem(x,y,1,White);
            }
            angle+=curve;
        }
        angle=base;
        int previous=0;
        for(int k=0;k<4;k++){
            auto [x,y]=point(float(angle),71.f-k*18);
            if(k==0){
                auto [u,v]=point(float(base),81);gem(u,v,7,Ink);gem(u,v,5,Gold);gem(u,v,2,White);
                ln(u,v,x,y,Gold);
            }
            if(gap[k]==previous){
                auto link=point(float(angle+gap[k]),71.f-k*18);
                r.glow(link.first,link.second,11,Teal,.36f);
                gem(link.first,link.second,3,Teal);gem(link.first,link.second,1,White);
            }
            previous=gap[k];
            if(k<3)angle+=city::stampCurve(ch,k);
        }
        disk(15,0x44676c);disk(14,0x151a2a);
        auto [sx,sy]=point(float(angle),16);
        ln(cx,cy,sx,sy,Teal);gem(sx,sy,3,Teal);
        gem(cx,cy,8,Ink);gem(cx,cy,7,sent?Teal:0x945150);gem(cx,cy,4,Ink);gem(cx,cy,2,White);
        if(sent)r.glow(cx,cy,77,Teal,.19f);
        ln(289,71,289,299,0x57414a);gem(289,181,4,edge);
        box(325,67,248,65,g.spirit?0x102631:0x27212b);
        box(325,67,2,65,accent);r.glow(362,100,30,accent,.23f);
        RoadCompany(r,g,city::mailStop).correspondent(360,125);
        txt(396,zh?78:81,clipped(r,w(g.spirit?a.recipient:a.sender),169),accent);
        txt(396,zh?102:105,g.spirit?tr("亡者   /   Q 见生者","Echo   /   Q to Matter"):tr("生者   /   Q 听亡者","Sender   /   Q to Spirit"),Muted);
        std::string line=w(sent?(g.spirit?a.reply:a.today):(g.spirit?a.echo:a.courier));
        wrapLines(r,320,141,261,line,White,5,13);
        ln(320,209,575,209,0x33424f);
        if(sent){
            wrapLines(r,320,217,260,tr("本区首领战，半血以下换界可获一次接应。","Shift at half HP or less for aid once per ward boss fight."),Gold,2,14);
            wrapLines(r,320,247,260,city::supportLine(g,ch,g.spirit),accent,2,13);
            centre(cx,251,tr("街坊接应   /   魂屑 +21","Aid unlocked   /   +21 shards"),Teal);
        }else{
            auto note=ch>=8?tr("中环牵动两侧。","Middle turns both."):ch>=4?tr("中环牵动外环。","Middle turns rim."):tr("三环独立转动。","Rings turn freely.");
            wrapLines(r,320,216,260,tr("把金色外印的线接到青色内印。","Link the gold rim to the teal core. ")+note,Gold,2,14);
            wrapLines(r,320,246,260,g.spirit?tr("灵界  A/D 内环    W/S 中环","Spirit   A/D core   W/S middle"):tr("物界  A/D 外环    W/S 中环","Matter   A/D rim   W/S middle"),accent,2);
            int next=routeView.sealHelp;
            uiButton(59,248,49,24,"A <",next==-1);
            uiButton(110,248,49,24,"D >",next==1);
            uiButton(166,248,49,24,"W <",next==-2);
            uiButton(217,248,49,24,"S >",next==2);
            uiButton(57,278,101,24,tr("F   提示","F   Hint"),false);
        }
        uiButton(165,278,104,24,g.canShift()?tr("Q   换界","Q   Shift"):tr("位置受阻","Blocked"),routeView.sealHelp==3);
        uiButton(326,277,247,25,routeView.fromAtlas?tr("E   回地图","E   Back to map"):tr("E   收好信件","E   Keep letter"),sent);
    }
