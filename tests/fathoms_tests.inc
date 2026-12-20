void diveTrials(){
    int count=0,shifts=0,frames=0;
    Game g;g.newGame();
    for(int run=0;run<7;run++){
        auto& c=fathoms::route(run);
        const Object* o=nullptr;
        for(auto& item:g.rooms[0].objects)
            if(item.kind==ObjectKind::BellShell&&item.id==run*8)o=&item;
        CHECK(o!=nullptr);int cost=g.save.shards;
        for(int trial=0;trial<2;trial++){
            g.spirit=trial!=0;
            g.enterRoom(0,o->x,o->y);
            for(int i=0;i<3;i++)g.update(tick,{});
            CHECK(fathoms::ready(g)==run);
            edge(g,&Input::linePressed);
            auto& a=g.dive;auto& p=g.player;
            CHECK(a.riding()&&a.carried==0&&!a.done&&!fathoms::caption(g).empty());
            auto fail=[&](std::string e){
                std::cerr<<e<<" at bay "<<run<<" gate "<<a.carried<<" pos "<<p.x/16-80*run<<","<<p.y/16
                    <<" shade="<<g.spirit<<" vx="<<p.vx<<" vy="<<p.vy<<" active="<<a.riding()<<"\n";
                throw std::runtime_error(e);
            };
            bool hold=false;
            int stage=-1;
            for(int k=0;k<3600&&!a.done;k++){
                if(!a.riding())fail("Lost bell");
                auto& target=c.lanterns[a.carried];
                if(a.carried!=stage){stage=a.carried;hold=false;}
                float aim=target.x(run,a.time);
                float dx=aim-p.x;
                int side=dx>0?1:-1;
                Input i;
                // Maintain depth between lamps. Cross each hanging rib on
                // its clear side, not by toggling inside the collision box.
                bool horizontal=std::abs(dx)>9&&a.carried>0;
                bool bank=target.shade;
                float height=target.y(a.time)+11;
                if(horizontal&&!hold){
                    if(p.y>93.3f*16)height=89.5f*16;
                    else hold=true;
                }
                if(horizontal&&hold){
                    bool need=g.spirit;
                    for(int j=0;j<4;j++){
                        auto& gate=fathoms::rib(run,j);
                        if(!gate.x)continue;
                        float left=(run*80+gate.x)*16.f,right=left+gate.w*16.f;
                        if(p.x<right+30&&p.x>left-30)need=!gate.ghost;
                    }
                    if(g.spirit!=need&&g.worldCooldown<=0){i.shiftPressed=true;shifts++;}
                    bool row=g.spirit==need;
                    float reserve=p.vx*std::abs(p.vx)/1610;
                    if(row&&std::abs(dx)>std::abs(reserve)+1){
                        i.right=side>0;i.left=side<0;
                    }
                    i.jump=true;
                }else{
                    if(std::abs(dx)>5){
                        i.left=dx<0;i.right=dx>0;
                    }
                    float diff=height-p.y;
                    if(std::abs(diff)>13)bank=diff<0;
                    if(g.spirit!=bank&&g.worldCooldown<=0){i.shiftPressed=true;shifts++;}
                    i.jump=std::abs(diff)<7||g.spirit!=bank;
                }
                g.update(tick,i);frames++;
                if(g.blocked(p.rect()))fail("Embedded in a gallery");
            }
            if(!a.done)fail("No passage");
            CHECK(a.carried==c.count&&g.save.shards==cost+21);
            CHECK(fathoms::landed(g,run)&&!fathoms::survivor(g,run).empty());
            edge(g,&Input::linePressed);CHECK(!a.riding());
            count+=c.count;
        }
        g.continueGame();
        CHECK(fathoms::landed(g,run)&&!g.dive.riding());
        CHECK(!tide::solved(g.save.song,run));
        for(int k=0;k<=run;k++)CHECK(tide::record(g,k).find(fathoms::survivor(g,k))!=std::string::npos);
    }
    CHECK(g.save.song.glass==127);
    std::cout<<"PASS 7 tidal vaults, both starting planes, "<<count<<" lights, "<<shifts<<" shifts, "
        <<frames<<" live inputs, single rewards and persistent log\n";
}
