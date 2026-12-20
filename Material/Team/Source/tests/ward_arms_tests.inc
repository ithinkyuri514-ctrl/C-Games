void wardWeapons(){
    namespace arms=city::arms;
    Game g;g.newGame();g.enemies.clear();
    auto& p=g.player;
    const float x=p.x+174,y=p.y;
    for(int i=0;i<city::districtCount;i++){
        CHECK(*arms::name(i).zh&&*arms::name(i).en);
        for(bool shade:{false,true})for(int wave=0;wave<2;wave++)for(int side=0;side<2;side++)for(int hz:{30,120}){
            g.dt=1.f/hz;g.spirit=shade;p={};p.x=x;p.y=y;
            Enemy e;e.kind=13+i;e.x=e.homeX=x-92;e.y=e.homeY=y;e.hp=68;e.maxHp=100;
            city::ai(g,e,92,0,1);
            CHECK(arms::running(e)&&e.phase==1&&e.summons==1&&e.timer>=1);
            for(int j=0;j<hz/2;j++){
                city::ai(g,e,p.x-e.x,p.y-e.y,1);wild::ritual(g,e,{});
                CHECK(e.phase==1&&!e.rite.active&&p.hp==100);
            }
            // Sample from the actual armed target. Teleporting the player
            // does not move it. Test a single pass in isolation.
            e.phase=2;e.telegraph=0;e.actionTime=wave*arms::interval;
            p.x=e.aimX;p.y=e.aimY;
            float origin=p.x,ground=p.y;
            auto c=arms::sample(e,wave,.5f);
            CHECK(c.shade==(shade!=(wave==1))&&c.radius>0&&c.radius<18);
            g.spirit=side?!c.shade:c.shade;
            while(arms::running(e)){
                float t=(e.actionTime-wave*arms::interval)/arms::travel;
                // Exclude the small overlap at the start of the second
                // warning: damage from the preceding pass is valid there.
                if(t<.13f||t>.85f)p.x=origin+512;else p.x=origin;
                arms::update(g,e);
                CHECK(origin==e.aimX&&ground==e.aimY);
            }
            CHECK(e.phase==3&&e.timer>1);
            if(side?(p.hp!=100):(p.hp>=100)) {
                std::cerr<<"ward "<<i<<" shade "<<shade<<" wave "<<wave
                         <<" side "<<side<<" hz "<<hz<<" health "<<p.hp<<"\n";
                CHECK(false);
            }
            g.particles.clear();g.floatTexts.clear();
        }
        p={};p.x=x;p.y=y;g.dt=tick;
        Enemy e;e.kind=13+i;e.x=e.homeX=x-92;e.y=e.homeY=y;e.hp=23;e.maxHp=100;
        e.summons=1;
        city::ai(g,e,92,0,1);
        CHECK(e.phase==1&&e.summons==2&&arms::running(e));
        p.x+=325;
        int n=0;while(arms::running(e)&&++n<270)city::ai(g,e,p.x-e.x,0,1);
        CHECK(p.hp==100&&e.phase==3);
        e.phase=0;e.attackCd=0;
        city::ai(g,e,p.x-e.x,0,1);
        CHECK(!arms::running(e)&&e.phase==1&&e.summons==2);
    }
    std::cout<<"PASS twelve custodians, both relays, 192 plane/time combinations and ground escapes\n";
}
void walkLandings(){
    Game g;g.newGame();g.save.seed=g.rng=3468;g.save.city.unlocked=119;
    int jumps=0;
    for(int ch=0;ch<12;ch++){
        int page=ch*10+9;g.save.city.book[page].accepted=true;city::enter(g,page,9);
        auto& s=g.route.sites.back();
        CHECK(s.trial==city::Trial::Tribunal&&!s.walks.empty());
        const auto& dais=s.tasks.front();int target=int(dais.x)/16;
        // Begin at the physical dais with its defender removed. Use only
        // directional input and the standard body for the entire ascent.
        for(bool shade:{false,true}){
            g.spirit=shade;g.enterRoom(city::roomIndex,dais.x,dais.y);
            g.route.panel=city::Panel::None;g.enemies.clear();g.update(tick,{});
            auto walk=[&](float x,float y,bool jump){
                for(int i=0;i<120;i++){
                    auto& p=g.player;
                    Input a;
                    float braking=p.vx*std::abs(p.vx)/(2*(p.grounded?1100.f:730.f));
                    float dx=x-p.x-braking;
                    a.left=dx< -2;a.right=dx>2;a.jump=jump;a.jumpPressed=jump&&!i;
                    g.update(tick,a);
                    if(p.grounded&&std::abs(p.x-x)<6&&std::abs(p.vx)<19&&std::abs(p.y-y)<1.5f)return;
                }
                std::cerr<<"landing "<<ch<<" layer "<<shade<<" want "<<x<<"/"<<y
                         <<" got "<<g.player.x<<"/"<<g.player.y<<"\n";
                CHECK(false);
            };
            const auto& bottom=s.walks.front();
            walk((bottom.col+bottom.width*.5f)*Tile,dais.y,false);
            for(const auto& a:s.walks){
                for(int i=a.col;i<a.col+a.width;i++)CHECK(g.room().at(i,a.row)==TileKind::Platform);
                if(a.col<=target)continue;
                walk((a.col+a.width*.5f)*Tile,float(a.row*Tile),true);++jumps;
            }
            CHECK(g.player.body==Body::Vessel&&std::abs(g.player.x-s.vaultX)<24&&std::abs(g.player.y-s.vaultY)<2);
            CHECK(g.nearObject>=0&&g.room().objects[g.nearObject].kind==ObjectKind::CaseVault);
        }
    }
    std::cout<<"PASS "<<jumps<<" physical jumps to twelve relic roofs, both worlds and base vessel\n";
}
