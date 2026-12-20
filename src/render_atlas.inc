    // One projection for the overview, detailed ward and local survey.
    // The vertical axis includes the lowest walkable cell and dynamic cuts.
    void terrainStrip(const Room& m,int from,int to,int l,int top,int width,int height,
                      int biome,bool known,bool detail){
        using T=TileKind;
        constexpr C hues[]={0xb48966,0xc57353,0x5ba29e,0xb787a3,0x90aa64,0xa6607b,0x68ac7e,
            0xa39c71,0x728fc6,0xe17f4c,0x6c9782,0x9392b0,0xdbb56c};
        C face=hues[std::clamp(biome,0,12)];
        if(g.atlasSpirit)face=mix(face,0x9984ca,.65f);
        auto lineColor=[&](C c){return known?c:mix(c,Ink,.68f);};
        for(int y=0;y<height;y++)
            box(l,top+y,width,1,lineColor(mix(g.atlasSpirit?0x171737:0x111e33,0x0a1120,float(y)/height)));
        auto X=[&](int tx){return l+(tx-from)*width/(to-from);};
        auto Y=[&](int ty){return top+ty*height/m.h;};
        for(int x=from;x<to;x++){
            int px=X(x),w=std::max(1,X(x+1)-px);
            for(int y=0;y<m.h;y++){
                T tile=m.at(x,y);
                if(m.id==0&&tile==T::Air&&wake::rail(g.save.funerals,x,y,g.atlasSpirit))tile=T::Platform;
                if(tile==T::Air)continue;
                if(detail&&tile==T::Platform&&roots::natural(m,x,y))continue;
                if((tile==T::Material&&g.atlasSpirit)||(tile==T::Spirit&&!g.atlasSpirit))continue;
                if((tile==T::WardenGate||tile==T::ChoirGate||tile==T::CrownGate)&&!g.tileSolid(tile,g.atlasSpirit))continue;
                int py=Y(y),h=std::max(1,Y(y+1)-py);
                C c=0x907461;
                if(tile==T::Stone){
                    unsigned grain=hash(x/3,y/2);
                    float f=.49f+.16f*y/m.h+.041f*(grain%5);
                    c=mix(face,0x0a1b2a,f);
                    if(m.at(x,y-1)!=T::Stone)c=mix(face,White,.05f);
                    else if(m.at(x,y+1)!=T::Stone)c=mix(face,Ink,.44f);
                }else if(tile==T::Platform)c=mix(face,White,.32f);
                else if(tile==T::Water)c=0x3289a7;
                else if(tile==T::Material)c=0xf1ab50;
                else if(tile==T::Spirit)c=0x77edef;
                else if(tile==T::Thorns||tile==T::Oil)c=0xc45a6a;
                else c=0xd37d74;
                if(!known&&detail)c=Ink;
                box(px,py,w,h,lineColor(c));
            }
        }
        if(m.id==0&&detail){
            for(int j=0;j<4;j++){
                auto a=roots::get(from/80,j);
                int center=X(a.left+4),last=center;
                int high=Y(a.lip),foot=Y(a.bed);
                for(int v=high;v<foot;v++){
                    int tx=center+int(2*std::sin((v-high)*.4f));
                    ln(last,v,tx,v,0x599088);last=tx;
                }
                for(int level=0;level<a.count();level++){
                    int v=Y(a.lip+level*3);
                    int dx=(level%2?1:-1)*std::max(3,2*width/(to-from));
                    ln(center,v+4,center+dx,v+1,0x618683);
                    ln(center+dx/2,v,center+dx+dx/4,v,0x8ec7a5);
                }
            }
        }
        for(const auto& b:m.buildings){
            if(b.x<from||b.x>=to)continue;
            int x=X(b.x),right=std::min(l+width,X(b.x+b.width)),w=right-x;
            int y=Y(b.floor),a=Y(b.floor-6*b.levels);
            int h=std::min({a-top,detail?11:4,std::max(1,w/2)});
            C roof=lineColor(g.atlasSpirit?0x6db3c7:0xb0785e);
            C line=lineColor(mix(face,0xd7bd92,.56f));
            for(int u=x;u<right;u++){
                int rise=b.buried?0:(w>1?h*(w-std::abs(u*2-x-right+1))/w:h);
                if(b.style==Structure::Gallery||b.style==Structure::Aqueduct)rise=0;
                if(b.style==Structure::Fortress||b.style==Structure::Barracks)
                    rise=std::min(h,((u-x)/3)%2?3:1);
                if(b.style==Structure::Observatory||b.style==Structure::Conservatory){
                    float f=(2.f*u-x-right+1)/w;
                    rise=b.buried?0:int(h*std::sqrt(std::max(0.f,1-f*f)));
                }
                if(g.atlasSpirit&&b.style!=Structure::Gallery)rise=std::max(0,rise-3);
                if(u==x||u==right-1)box(u,a,1,y-a,line);
                box(u,a-rise,1,rise+1,roof);
            }
            if(detail&&w>5&&y-a>6){
                if(g.atlasSpirit&&!b.buried){
                    int u=x+w/2,v=a-h;
                    ln(u,a,u,std::max(top,v-3),Teal);
                    for(int d:{-1,1})ln(u,a-1,u+d*4,std::max(top,v),0x93dbd3);
                }
                if(b.style==Structure::Belfry){
                    r.circle(x+w/2,a+4,2,Gold);r.pixel(x+w/2,a+4,Ink);
                }
                if(b.style==Structure::Foundry){
                    for(int u=x+3;u<x+w;u+=7)box(u,a-h,2,h,0x996857);
                }
            }
            if(detail)for(int k=0;k<b.levels;k++){
                int v=Y(b.floor-6*k);
                for(int notch=x+3;notch<right-1;notch+=6)box(notch,v-5,2,3,lineColor(g.atlasSpirit?0x82e5dc:0xb99867));
            }
        }
        if(!known||!detail)return;
        auto coord=[&](float x,float y){
            return std::pair<int,int>{l+int((x/16-from)*width/(to-from)),top+int(y*height/(16*m.h))};
        };
        if(loft::enabled(m))for(auto& walk:arc::bridges){
            if(walk.end()<from*16||walk.start()>=to*16)continue;
            int lastX=-1,lastY=0;
            for(int step=0;step<=40;step++){
                float pos=walk.start()+(walk.end()-walk.start())*(step/40.f);
                if(pos<from*16||pos>=to*16)continue;
                auto [nx,ny]=coord(pos,walk.at(pos,g.atlasSpirit));
                if(lastX>=0)ln(lastX,lastY,nx,ny,lineColor(g.atlasSpirit?0x629cac:0xcb9963));
                lastX=nx;lastY=ny;
            }
        }
        if(m.id==0)for(int i=0;i<duet::districts;i++){
            auto& site=duet::house(i);
            if(i*80+site.pipe<from||i*80+site.pipe>=to)continue;
            bool lit=duet::opened(g,i);
            int center=X(i*80+site.pipe),lip=Y(42),bed=Y(site.bed);
            box(center-2,lip,5,bed-lip,Ink);
            for(int v=lip+3;v<bed;v+=6){
                C color=lit?Teal:0x636580;
                for(int side:{-1,1})ln(center,v-2,center+2*side,v,color);
            }
            for(bool echo:{false,true}){
                auto note=site.bell(echo);
                auto [x,y]=coord(float(note.x(i)),float(note.y()));
                C color=g.atlasSpirit==echo||lit?(echo?Teal:Gold):0x727083;
                box(x-5,y-10,11,10,Ink);
                box(x-4,y-5,9,2,color);box(x-3,y-8,7,4,color);r.pixel(x,y-9,color);
                box(x-2,y-7,5,2,Ink);box(x-1,y-3,3,2,lit?White:color);
            }
        }
        for(const auto& a:m.objects){
            if(a.y<0)continue;
            if(a.x<from*16||a.x>=to*16||(a.kind!=ObjectKind::Merchant&&a.kind!=ObjectKind::OldMarket&&a.kind!=ObjectKind::Ferry&&(a.kind==ObjectKind::Sluice?west::hiddenIn(g,a.id,g.atlasSpirit):city::invisible(g,a))))continue;
            if((a.kind==ObjectKind::Merchant&&g.atlasSpirit)||(a.kind==ObjectKind::OldMarket&&!g.atlasSpirit))continue;
            auto [x,y]=coord(a.x,a.y);
            if(a.kind==ObjectKind::Ferry){
                C flag=g.atlasSpirit?Muted:g.save.bell.river.passed[a.id]>=7?Teal:Gold;
                box(x-7,y-12,15,13,Ink);box(x-5,y-4,11,2,flag);
                ln(x-6,y-5,x-4,y-3,flag);ln(x+6,y-5,x+4,y-3,flag);
                ln(x-2,y-11,x-2,y-5,flag);ln(x-1,y-10,x+4,y-7,flag);
                box(x-1,y-7,5,1,flag);
            }else if(a.kind==ObjectKind::WindPost){
                C c=loft::received(g,a.id)?0x939ab2:g.atlasSpirit?Teal:Gold;
                int e=y-6;
                gem(x,e,4,Ink);
                ln(x-4,e-3,x,e+2,c);ln(x,e+2,x+4,e-3,c);
                ln(x-4,e-3,x+4,e-3,c);ln(x,e+2,x-2,e+5,Muted);
            }else if(a.kind==ObjectKind::CaseVault&&city::traced(g,casebook.current)){
                gem(x,y-3,6,Ink);gem(x,y-3,5,Violet);gem(x,y-3,3,Ink);gem(x,y-3,2,Gold);
            }else if(a.kind==ObjectKind::Sluice){
                bool person=a.id==west::Bed||a.id==west::Nurse||a.id==west::Last;
                C c=person?(g.atlasSpirit?Teal:0xffbc9e):a.id==west::Back?0xb7bde5:Gold;
                gem(x,y-5,5,Ink);gem(x,y-5,3,c);
                if(!person)gem(x,y-5,1,Ink);
            }else if(a.kind==ObjectKind::Slipway&&g.save.bosses[2]){
                box(x-8,y-4,17,3,Ink);box(x-6,y-3,13,2,Gold);
                ln(x,y-5,x,y-13,Gold);ln(x,y-12,x+5,y-7,Teal);
            }else if(a.kind==ObjectKind::Towpath){
                auto door=tow::Sign(a.targetRoom);
                if(door==tow::Sign::Entrance){
                    C c=tow::done(g,a.id)?Teal:Gold;
                    gem(x,y-6,5,Ink);gem(x,y-6,3,c);
                    for(int side:{-1,1})ln(x+2,y-6,x+5,y-6+3*side,c);
                    r.pixel(x-1,y-6,Ink);
                }else if(door==tow::Sign::Exit||door==tow::Sign::Back||door==tow::Sign::Mooring){
                    box(x-3,y-7,7,8,Ink);box(x-2,y-6,5,6,door==tow::Sign::Mooring?Gold:Teal);
                }else if(door==tow::Sign::Summit&&g.atlasSpirit&&!(g.save.bell.towpath.gift&tow::flag(a.id)))gem(x,y-2,2,Gold);
            }else if(a.kind==ObjectKind::Receiver){
                gem(x,y-5,5,Ink);gem(x,y-5,4,g.atlasSpirit?Muted:cage::ready(g)?0x7ceeb4:Gold);
                gem(x,y-5,2,Ink);
            }else if(a.kind==ObjectKind::Relay){
                bool open=relay::unlocked(g,a.id);
                box(x-5,y-7,11,6,Ink);
                box(x-4,y-6,3,4,open?Teal:Gold);box(x+2,y-6,3,4,Teal);
                if(open)box(x-2,y-5,5,2,Teal);
            }else if(a.kind==ObjectKind::Instrument){
                C c=g.save.bell.fixed(a.id)?0x72d997:Gold;
                box(x-3,y-8,7,7,Ink);box(x-2,y-7,5,5,c);box(x-1,y-6,3,3,Ink);r.pixel(x,y-5,c);
            }else if(a.kind==ObjectKind::Tram){
                C c=tram::lit(g.save.album,a.id)?Teal:0xe7a16c;
                box(x-4,y-6,9,6,Ink);box(x-3,y-5,7,4,c);box(x+1,y-5,1,4,Ink);
            }else if(a.kind==ObjectKind::Forge||a.kind==ObjectKind::Waystone){
                box(x-2,y-5,5,6,Ink);box(x-1,y-4,3,4,Gold);r.pixel(x,y-5,White);
            }else if(a.kind==ObjectKind::Npc||a.kind==ObjectKind::Merchant||a.kind==ObjectKind::OldMarket||a.kind==ObjectKind::Witness){
                if(a.kind==ObjectKind::Npc&&!g.atlasSpirit&&veil::shade(a.id)){
                    gem(x,y-4,3,Ink);gem(x,y-4,2,g.atlasSpirit?Violet:Gold);r.pixel(x,y-4,Ink);
                }else{gem(x,y-4,3,Ink);gem(x,y-4,2,g.atlasSpirit?Teal:0x97df91);}
            }else if(a.kind==ObjectKind::Neighbours){
                box(x-2,y-7,6,4,g.atlasSpirit?Teal:Gold);r.pixel(x-1,y-3,g.atlasSpirit?Teal:Gold);
                box(x-1,y-6,4,2,Ink);
            }else if(a.kind==ObjectKind::Vigil){
                if(a.targetRoom==int(wake::Sign::Threshold)){
                    gem(x,y-5,4,Ink);gem(x,y-5,3,wake::unlocked(g.save.funerals,a.id)?Teal:Gold);
                }else if(a.targetRoom==int(wake::Sign::Supper)){
                    box(x-3,y-5,7,2,Ink);box(x-2,y-4,5,1,Gold);box(x-1,y-3,3,1,Gold);
                }else{gem(x,y-4,4,Ink);gem(x,y-4,3,wake::path(a.id).color);gem(x,y-4,1,Ink);}
            }else if(a.kind==ObjectKind::Trace&&casebook.local().accepted){
                gem(x,y-2,4,Ink);gem(x,y-2,2,Violet);
            }else if(a.kind==ObjectKind::Door||a.kind==ObjectKind::CityDoor||a.kind==ObjectKind::Upwelling){
                box(x-2,y-6,5,6,0x6dbdcb);box(x-1,y-5,3,5,Ink);
            }else if(a.kind==ObjectKind::BellShell&&g.save.song.seen&(1u<<(a.id/8))){
                gem(x,y-2,2,tide::lights(g.save.song,a.id/8)&(1<<(a.id%8))?Gold:0x5389a1);
            }
        }
        for(const auto& e:g.enemies)if(m.id==g.roomId&&e.x>=from*16&&e.x<to*16&&!e.dead&&e.kind>=10){
            auto [x,y]=coord(e.x,e.y);
            for(int d:{-1,1})ln(x-3,y-4-3*d,x+3,y-4+3*d,0xff7567);
        }
        if(m.id==g.roomId&&g.kit.pin>=0&&g.kit.pinX>=from&&g.kit.pinX<to){
            int x=X(g.kit.pinX),y=Y(g.kit.pinY);
            gem(x,y,4,Ink);gem(x,y,3,pack::item(g.kit.pin).color);gem(x,y,1,Ink);
        }
        if(g.roomId==m.id&&g.player.y>=0&&g.player.x>=from*16&&g.player.x<to*16){
            auto [x,y]=coord(g.player.x,g.player.y);
            gem(x,y-4,5,Ink);gem(x,y-4,4,0x78ffe2);gem(x,y-4,2,White);
        }
    }
    #include "render_roof_map.inc"
    void mapLegend(int x,int y,bool main){
        auto key=[&](std::string text,C c){
            gem(x,y+5,2,c);txt(x+8,y,text,Muted);x+=r.textWidth(text)+21;
        };
        key(tr("所在","You"),Teal);key(tr("路炉","Fire"),Gold);
        if(g.atlasSpirit)key(tr("余音","Echoes"),Teal);else key(tr("居民","People"),0x97df91);
        key(main?tr("追踪","Task"):tr("线索","Clue"),Violet);
        auto& a=g.kit;
        if(a.pin>=0)key(pack::name(g,pack::Group::Goods,a.pin),pack::item(a.pin).color);
    }
    void previewSwitch(int x,int y){
        C c=g.atlasSpirit?0x96e0ec:Gold;
        box(x,y,137,21,g.atlasSpirit?0x233249:0x332934);
        gem(x+10,y+10,2,c);
        centre(x+72,zh?y+4:y+7,g.atlasSpirit?tr("灵界    Q 对照","Spirit    Q Flip"):
            tr("物质界    Q 对照","Matter    Q Flip"),c);
    }
    void survey(const Room&map,int chosen){
        auto& d=map.districts[chosen];
        int l=d.x/16,h=l+d.width/16;
        constexpr int w=262,x=63,y=110,height=150;
        terrainStrip(map,l,h,x,y,w,height,d.biome,true,true);
        C c=0x455361;
        ln(x,y-2,x+w,y-2,c);ln(x,y+height+1,x+w,y+height+1,c);
        for(int depth:{0,28,42,61,80,106}){
            int v=y+height*depth/map.h;
            ln(x-6,v,x-1,v,c);ln(x+w+1,v,x+w+6,v,c);
        }
        auto q=trackedQuest(g);
        if(q.targetRoom==0&&q.targetX>=d.x&&q.targetX<d.x+d.width&&q.id>=0){
            int u=x+int((q.targetX-d.x)*w/d.width),v=y+int(q.targetY*height/(map.h*16));
            gem(u,v-1,5,Ink);gem(u,v-1,4,Violet);gem(u,v-1,2,Ink);
        }
        if(g.save.song.seen&(1u<<chosen)){
            int a=x+18*w/80,v=y+80*height/map.h;
            gem(a,v,5,Ink);gem(a,v,3,tide::solved(g.save.song,chosen)?Gold:Teal);
        }
        ln(339,111,339,260,0x334550);
        std::string name=r.localized(d.name);
        txt(352,g.showMeetings?107:111,clipped(r,name,224),Gold);
        uiButton(55,284,115,25,tr("<   上一区","<  Previous"),false);
        uiButton(176,284,115,25,tr("下一区   >","Next  >"),false);
        if(g.showMeetings){
            meetingList(chosen,d);
            return;
        }
        int lit=0,alive=0,people=0,portals=0;
        for(auto& a:map.objects)if(a.x>=d.x&&a.x<d.x+d.width){
            if(a.kind==ObjectKind::Forge&&a.id>=0&&a.id<16&&g.save.checkpoints[a.id])++lit;
            if((a.kind==ObjectKind::Npc&&(g.atlasSpirit||!veil::shade(a.id)))||(a.kind==ObjectKind::Merchant&&!g.atlasSpirit)||(a.kind==ObjectKind::OldMarket&&g.atlasSpirit))++people;
            if(a.kind==ObjectKind::Door)++portals;
        }
        for(auto& e:map.spawns)if(e.x>=d.x&&e.x<d.x+d.width&&!g.spawnDefeated(e))++alive;
        auto info=[&](int y,const char* a,const char* b,int n,C c){
            gem(355,y+5,2,c);txt(365,y,tr(a,b),Muted);
            auto value=std::to_string(n);
            txt(572-r.textWidth(value),y,value,c);
        };
        info(132,"已亮炉火","Lit hearths",lit,Gold);
        if(g.atlasSpirit)info(151,"可交谈的亡魂","Spirits you can meet",people,Teal);
        else info(151,"居民与行商","People and traders",people,0x97df91);
        info(170,"未击倒的敌人","Enemies left",alive,0xea8c73);
        info(189,"通向别处的门","Side doors",portals,Teal);
        std::string tip;
        if(g.save.song.seen&(1u<<chosen))tip=tide::title(g,chosen)+(tide::solved(g.save.song,chosen)?
            tr("  ·  鲸已归航"," / Returned"):tr("  ·  海灯未齐"," / Unlit"));
        else tip=tr("最深处的西井边，白贝偶尔传来敲击声。","Listen beside the lowest west shaft for a tapping shell.");
        wrapLines(r,353,213,222,tip,Teal,3);
        mapLegend(65,265,true);
        uiButton(297,284,288,25,tr("Tab    返回总览","Tab    World map"),false);
    }
    void atlas(){
        frame(tr("暮临下街   /   路炉图","Downbell   /   Waystations"),city::playTime(casebook.ticks));
        previewSwitch(354,35);
        int chosen=routeView.selection<city::siteCount?routeView.selection:city::location(g);
        auto& map=g.room();
        bool marked=city::traced(g,casebook.current);
        for(int i=0;i<city::siteCount;i++){
            auto& s=routeView.sites[i];
            int x=53+i*54;
            bool now=city::location(g)==i,seen=casebook.page().visited&(1<<i),done=city::complete(g,i);
            bool selected=chosen==i;
            C tint=done?Teal:seen?Gold:Muted;
            if(selected)box(x,62,54,88,0x30272e);
            centre(x+27,66,std::to_string(i+1),selected?Gold:tint);
            terrainStrip(map,s.left,s.right+1,x,77,54,56,map.biome,seen,false);
            for(auto& p:s.tasks){
                int px=x+int(54*(p.x/16-s.left)/(s.right-s.left+1));
                int py=76+int(p.y*56/(16*map.h));
                gem(px,py,2,Ink);gem(px,py,1,done?Teal:seen?Gold:Muted);
            }
            if(marked&&seen&&!(casebook.page().found&(1<<i))){
                int px=x+int(54*(s.vaultX/16.f-s.left)/(s.right-s.left+1));
                int py=75+s.vaultY*56/(16*map.h);
                gem(px,py,4,Ink);gem(px,py,3,Violet);gem(px,py,1,Gold);
            }
            if(now){
                int a=int(54*(g.player.x/16-s.left)/(s.right-s.left+1));
                gem(x+a,76+int(g.player.y*56/(16*map.h)),3,0x83ffdd);
                gem(x+a,76+int(g.player.y*56/(16*map.h)),1,White);
            }
            std::string status=done?tr("已结","Done"):seen?tr("点亮","Lit"):tr("未到","Far");
            centre(x+26,zh?136:139,status,tint);
            if(casebook.page().found&(1<<i))gem(x+46,141,2,Violet);
            if(selected){
                for(int z:{x,x+53})ln(z,77,z,132,0xad885f);
                ln(x,76,x+53,76,Gold);ln(x,133,x+53,133,Gold);
            }
        }
        auto& s=routeView.sites[chosen];
        bool known=casebook.page().visited&(1<<chosen);
        terrainStrip(map,s.left,s.right+1,54,158,265,83,map.biome,known,true);
        if(known){
            for(const auto& o:map.objects)if(o.kind==ObjectKind::Marshal&&chosen==0&&!g.atlasSpirit&&!casebook.outcome){
                int x=54+int((o.x/16-s.left)*265/(s.right+1-s.left));
                int y=151+int(o.y*83/(16*map.h));
                gem(x,y,5,Ink);gem(x,y,4,0xff9151);gem(x,y,1,White);
            }else if(o.kind==ObjectKind::Witness&&o.id==chosen){
                int x=54+int((o.x/16-s.left)*265/(s.right+1-s.left));
                int y=156+int(o.y*83/(16*map.h));
                gem(x,y,5,Ink);gem(x,y,4,g.atlasSpirit?Teal:Gold);gem(x,y,2,Ink);
            }
            for(int k=0;k<int(s.tasks.size());k++){
                auto& p=s.tasks[k];
                if(city::achieved(g,chosen,k))continue;
                int x=54+int((p.x/16-s.left)*265/(s.right+1-s.left));
                int y=156+int(p.y*83/(16*map.h));
                gem(x,y,3,Ink);gem(x,y,2,p.realm==2?0x99dcfc:Gold);
                if(p.realm&&p.realm!=1+int(g.atlasSpirit))r.pixel(x,y,Ink);
            }
        }else centre(187,194,tr("尚未抵达","Uncharted"),Muted);
        bool unopened=marked&&known&&!(casebook.page().found&(1<<chosen));
        txt(331,160,clipped(r,w(city::siteName(s.trial)),unopened?174:253),Gold);
        if(unopened){
            gem(521,165,5,Violet);gem(521,165,2,Gold);
            txt(532,160,tr("隐匣","Cache"),Violet);
        }
        int ward=casebook.current/city::casesPerDistrict;
        bool mail=city::collectedMail(g,ward);
        wrapLines(r,331,mail?177:181,253,city::goal(g,chosen),White,mail?3:4,14);
        if(mail)uiButton(331,221,254,23,city::deliveredMail(g,ward)?
            tr("F    重读回信   /   街坊接应","F   Read reply   /   Aid ready"):
            tr("F    回信   /   转动双界信印","F   Reply   /   Turn the seal"),false);
        if(known&&(chosen==0||chosen==4||chosen==9)){
            auto wname=g.atlasSpirit?w(city::testimony(casebook.current/10).voice):w(city::district(casebook.current/10).witness);
            if(chosen==0&&!g.atlasSpirit&&!casebook.outcome&&casebook.current>=115)
                wname=tr("赫岚  ←  炉火  →  穗","Harlan  <  Fire  >  Sui");
            gem(62,253,4,g.atlasSpirit?Teal:Gold);
            txt(73,248,clipped(r,wname,235),g.atlasSpirit?Teal:Gold);
        }else mapLegend(56,248,false);
        txt(331,248,known?tr("左右选择    回车传送至路炉","Left / right    Enter to travel"):
                tr("左右选择    回车标记目的地","Left / right    Enter to mark"),Muted);
        for(int i=0;i<3;i++){
            auto action=i==0?tr("TAB  铭印","TAB   Crests"):i==1?tr("V  卷宗","V   Cases"):tr("返回大陆","Back to mainland");
            uiButton(54+i*179,278,172,27,action,routeView.selection==10+i);
        }
    }
    void meetingList(int chosen,const District& d){
        auto cards=veil::meetings(g,chosen,g.atlasSpirit);
        C ink=g.atlasSpirit?Teal:Gold;
        for(int k=0;k<int(cards.size());k++){
            auto& a=cards[k];
            bool chosenRow=k==g.mapRow,pinned=a.same(g.destination);
            int y=124+k*51;
            box(350,y,229,48,chosenRow?g.atlasSpirit?0x233948:0x383037:0x172434);
            box(350,y,3,48,chosenRow?ink:0x435367);
            box(357,y+2,43,43,0x101928);
            ln(358,y+43,398,y+43,0x857352);
            int base=y+42;
            if(a.trader()){
                if(a.spirit)keeper(379,base,1);else peddler(379,base);
            }else LocalPortrait(r,g,379,base,a.id,1).inRealm(a.spirit);
            txt(405,y+(zh?8:10),clipped(r,a.name(g),157),chosenRow?ink:White);
            txt(405,y+(zh?27:28),clipped(r,a.detail(g),168),pinned?Teal:Muted);
            if(pinned){gem(567,y+13,5,ink);gem(567,y+13,2,Ink);box(567,y+16,1,6,ink);}
            if(chosenRow){
                int u=63+int((a.viaX-d.x)*262/d.width),v=110+int(a.viaY*150/(g.rooms[0].h*Tile));
                gem(u,v-4,4,Ink);gem(u,v-4,3,ink);gem(u,v-4,1,Ink);
                for(int dir:{-1,1}){
                    ln(u+dir*8,v-11,u+dir*8,v+3,ink);
                    for(int sign:{-1,1})ln(u+dir*8,v-4+sign*7,u+dir*5,v-4+sign*7,ink);
                }
                txt(63,266,a.room?tr("此处的门通往支区","Enter the branch at this door"):
                    a.spirit?tr("灵界 · 在此处换界相见","Spirit  /  Shift at this spot"):
                             tr("物质界 · 在此处调查","Matter  /  Visit this spot"),ink);
            }
        }
        if(cards.empty()){
            sigil(r,458,176,chosen+1,0x577178,25);
            centre(464,221,tr("这里还没有相识的人","No contacts here yet"),Muted);
            mapLegend(65,265,true);
        }
        bool cancel=g.mapRow<int(cards.size())&&cards[g.mapRow].same(g.destination);
        auto hint=cancel?tr("上下选择    Enter 取消标记","Up / down   Select    Enter   Unpin"):
                         tr("上下选择    Enter 标记位置","Up / down   Select    Enter   Pin");
        uiButton(297,284,288,25,cards.empty()?tr("Tab    返回总览","Tab    World map"):hint,!cards.empty());
    }
