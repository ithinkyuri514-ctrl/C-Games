    void map(){
        auto& course=tow::place(k);
        JournalArt a(r,g);
        r.panel(40,43,560,276,course.name.get(g.language));
        closeButton(r,574,51);a.previewSwitch(395,50);
        a.uiButton(205,50,160,21,tr("Tab   大陆","Tab   Mainland"),false);
        constexpr int l=55,v=91,w=530,h=145;
        a.terrainStrip(g.room(),0,g.room().w,l,v,w,h,2,true,true);
        for(int j=0;j<int(g.room().spans.size());j++){
            auto& link=g.room().spans[j];
            auto p0=link.end(g.atlasSpirit),q=link.end(!g.atlasSpirit);
            auto X=[&](int x0){return l+x0*w/(16*g.room().w);};
            auto Y=[&](int y0){return v+y0*h/(16*g.room().h)-5;};
            int x0=X(p0.x),y0=Y(p0.y);
            bool fixed=tow::fixed(g,j);
            C c=!fixed?g.atlasSpirit?Teal:Gold:0x90ea9d;
            for(int i=1;i<13;i++){
                int dx=(X(q.x)-x0)*i/13,dy=(Y(q.y)-y0)*i/13;
                p(x0+dx,y0+dy,mix(c,Ink,.32f));
            }
            diamond(r,X(q.x),Y(q.y),2,g.atlasSpirit?Gold:Teal);
            diamond(r,x0,y0,link.latch>=0?6:4,Ink);diamond(r,x0,y0,link.latch>=0?4:2,c);
            if(link.latch<0)continue;
            diamond(r,x0,y0,2,Ink);
            int n=tow::number(k,link.latch);
            int realm=tow::direction(k,link.latch);
            auto label=fixed?tr("已通","OPEN"):std::to_string(1+n)+(realm==2?tr("  入灵界","  TO S"):realm==1?tr("  回现世","  TO M"):"");
            int e=std::max(v+10,y0-21);
            int a0=std::clamp(x0,l+r.textWidth(label)/2+2,l+w-3-r.textWidth(label)/2);
            if(e+11>=y0)e=y0+11;
            b(a0-r.textWidth(label)/2-3,e-2,r.textWidth(label)+6,16,Ink);
            a.centre(a0,e,label,fixed?Teal:realm==2?Teal:Gold);
        }
        for(auto& o:g.room().objects){
            if(o.kind!=ObjectKind::Towpath)continue;
            int n=o.targetRoom;
            if(n!=int(tow::Sign::Mooring)&&n!=int(tow::Sign::Back)&&n!=int(tow::Sign::Exit))continue;
            int x0=l+int(o.x*w/(16*g.room().w));
            int y0=v+int(o.y*h/(16*g.room().h));
            auto label=n==int(tow::Sign::Back)?tr("入口","BACK"):n==int(tow::Sign::Mooring)?tr("泊点","CAMP"):tr("东岸","EAST");
            a.centre(std::clamp(x0,l+18,l+w-18),std::min(221,y0+6),label,White);
        }
        auto tip=tow::hint(g);
        a.centre(320,76,tr("大环是机关，小环是捷径。虚线通向另一界。","LARGE RINGS OPERATE THE WORKS     SMALL RINGS CONNECT     DOTS CROSS THE VEIL"),Muted);
        wrapLines(r,57,243,523,course.goal.get(g.language),Gold,1,14);
        wrapLines(r,57,262,523,tip,White,2,14);
        a.centre(320,297,tr("Z   抛索或松开     Q   沿索换界     空格   蹬离     M   收起","Z   CAST OR RELEASE    Q   CROSS    SPACE   KICK OFF    M   CLOSE"),Teal);
    }
    void gauge(){
        if(g.mode!=Mode::Playing||!tow::active(g))return;
        const auto& line=g.line.cast;
        bool riding=line.hooked>=0;
        int i0=riding?line.hooked:line.target;
        bool yes=tow::ready(g);
        int n=tow::stations(k),nx=tow::next(g);
        std::string words;
        if(yes)words=!tow::unlocked(g)?tr("Q   回现世","Q   MATTER"):tr("东岸已开   >","EAST OPEN   >");
        else if(nx<0)words=tow::hint(g);
        else{
            int target=tow::direction(k,nx);
            int dx=g.room().spans[nx].end(g.spirit).x-int(g.player.x);
            words=std::abs(dx)>40?(dx>0?">   ":"<   "):"";
            if(k==6&&riding)words+=tow::aligned(6,std::max(i0,0),g.line.clock)?tr("Q   现在","Q   NOW"):tr("等白针入金","WAIT FOR GOLD");
            else if(target!=0&&i0==nx&&target==int(g.spirit)+1)words+=tr("从另一界出发","START ON THE OTHER SIDE");
            else if(riding)words+=tr("Q   渡界    空格   离索","Q   CROSS   SPACE   JUMP");
            else words+=tr("Z   引船索     M   机关图","Z   TOWLINE    M   PLAN");
        }
        int width0=r.textWidth(words)+n*15+24,l=634-width0;
        r.blend(l,60,width0,22,Ink,.82f);
        for(int i=0;i<n;i++){
            int u=l+11+15*i;bool fixed=tow::fixed(g,i);
            diamond(r,u,71,6,fixed?0x438e7b:0x70604d);
            diamond(r,u,71,4,fixed?Teal:i==nx?Gold:0x172330);
            if(fixed)diamond(r,u,71,2,0xfffdd8);
        }
        r.text(l+15*n+13,g.language==Language::Chinese?65:67,words,yes?Teal:White);
        if(line.wait>0)b(l,81,int(width0*(1.f-line.wait/1.85f)),1,Teal);
    }
