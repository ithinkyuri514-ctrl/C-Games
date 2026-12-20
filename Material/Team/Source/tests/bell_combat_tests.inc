// Cover collision and all three reflectors from both sides of the Veil.
// Dormant shots keep flying. They cannot hurt, feed a skill or be stolen.
void planes(){
    Game g;g.newGame();g.enemies.clear();g.dt=tick;
    auto& p=g.player;
    for(bool shade:{false,true}){
        g.spirit=shade;
        auto shots=[&]{
            g.projectiles.clear();g.particles.clear();g.vigil.recovery=0;
            for(int plane:{2-int(shade),1+int(shade)}){
                Projectile a{p.x,p.y-12,48,0,2,3,12,true,3};
                a.plane=plane;g.projectiles.push_back(a);
            }
            p.energy=p.maxEnergy;p.invuln=0;
        };
        auto reflected=[&]{
            auto& v=g.projectiles;CHECK(v.size()==2);
            CHECK(v[0].hostile&&v[0].life>0&&!v[0].activeIn(shade)&&v[0].vx>0);
            CHECK(!v[1].hostile&&v[1].plane==0&&v[1].vx<0);
        };
        shots();float hp=p.hp;
        g.projectiles.pop_back();g.updateProjectiles();
        CHECK(p.hp==hp&&g.projectiles.size()==1&&g.projectiles[0].x>p.x);
        g.spirit=!shade;g.updateProjectiles();
        CHECK(p.hp<hp&&g.projectiles.empty());
        g.spirit=shade;
        shots();g.kit.ward=.2f;g.updateProjectiles();reflected();g.kit.ward=0;
        shots();g.save.city.familiar=9;g.route.assistCd=0;city::follow(g);reflected();
        g.save.city.familiar=-1;
        shots();g.save.funerals.equipped=5;wake::cast(g);reflected();
        shots();g.save.funerals.equipped=2;wake::cast(g);
        CHECK(g.projectiles[0].life>0&&g.projectiles[1].life==0);
        g.save.bell.inspected=g.save.bell.solved=bell::bit(bell::Roots);
        shots();g.worldCooldown=0;Input q;q.shiftPressed=true;g.updatePlayer(q);
        CHECK(g.spirit!=shade&&g.projectiles[0].life==0&&g.projectiles[1].life>0);
    }
    std::cout<<"PASS dormant/active bolts, phase purge and three reflectors in each world\n";
}
void testimony(){
    using namespace bell;
    Game g;g.newGame();
    auto& j=g.save.city;
    j.unlocked=115;
    for(int n=0;n<115;n++)j.book[n].accepted=j.book[n].complete=true;
    j.book[115].accepted=true;
    city::enter(g,115);g.enemies.clear();
    auto& v=g.room().objects;
    auto it=std::find_if(v.begin(),v.end(),[](const Object& o){return o.kind==ObjectKind::Marshal;});
    CHECK(it!=v.end());
    g.player.x=it->x;g.player.y=it->y;
    auto& s=g.investigation;
    g.spirit=true;g.update(tick,{});
    CHECK(g.nearObject!=it-v.begin()&&city::invisible(g,*it));
    g.nearObject=int(it-v.begin());g.interact();CHECK(s.page==Page::None);
    g.spirit=false;g.update(tick,{});
    CHECK(g.nearObject==it-v.begin());
    enter(g);CHECK(s.page==Page::Hearing);
    click(g,90,265);CHECK(s.scene==0&&s.mark>0&&!deposed(g));
    for(int k=0;k<3;k++){
        click(g,90,152+k*37);CHECK(s.scene==1&&s.selection==k);
        enter(g);CHECK(s.scene==2);
        enter(g);CHECK(s.scene==0&&(g.save.bell.hearing&bit(k)));
    }
    edge(g,&Input::escPressed);CHECK(!deposed(g)&&g.save.bell.hearing==7);
    Game back;back.continueGame();CHECK(back.hasSave&&!back.readBackup&&back.save.bell.hearing==7);
    enter(g);CHECK(s.page==Page::Hearing&&s.selection==3);
    enter(g);enter(g);enter(g);CHECK(deposed(g)&&s.page==Page::None);
    back.continueGame();CHECK(back.hasSave&&deposed(back)&&!back.readBackup);
    j.outcome=3;CHECK(city::invisible(g,*it));
    std::cout<<"PASS physical hearing, living-only marshal, partial and signed deposition saves\n";
}
void copies(){
    using namespace bell;
    Game g;g.newGame();g.enemies.clear();g.dt=tick;
    auto& p=g.player;
    for(bool shade:{false,true})for(int kind:{12,24}){
        for(int action=0;action<4;action++)for(int answer=0;answer<3;answer++){
            g.projectiles.clear();g.spirit=shade;
            Enemy e;e.kind=kind;e.x=e.homeX=p.x+182;e.y=e.homeY=100;e.facing=-1;e.phase=1;
            remember(g,action,3);
            e.attackPattern=kind==24?18:4;lockOn(g,e);
            remember(g,(action+1)%4,1);
            CHECK(isCopy(e)&&e.imprint.move==action&&e.stampSpirit==shade);
            g.save.bell.hearing=kind==24&&answer?15:0;
            g.save.bell.solved=kind==12&&answer?bit(Cam):0;
            if(answer!=1)g.spirit=!shade;
            int n=g.save.bell.parries;
            if(kind==24)city::ai(g,e,p.x-e.x,p.y-e.y,1);
            else alternate(g,e,1);
            if(answer==2){
                CHECK(e.phase==3&&e.seam>=1.5f&&g.projectiles.empty()&&g.save.bell.parries==n+1);
            }else{
                CHECK(e.phase==2&&g.save.bell.parries==n);
                if(action==2)CHECK(e.vx< -350);
                else{
                    CHECK(g.projectiles.size()==(action==1?5u:action==3?3u:1u));
                    for(const auto& bolt:g.projectiles)CHECK(bolt.activeIn(shade)&&!bolt.activeIn(!shade));
                }
            }
        }
    }
    std::cout<<"PASS four copied actions, locked attack origin and 48 proxy/crown combinations\n";
}
void legacyGuide(){
    const auto dir=std::filesystem::path(std::getenv("SOULFORGE_SAVE_DIR"));
    const auto name=dir/"soulforge.sav";
    auto bit=[](int n){return uint64_t(1)<<n;};
    Game g;g.newGame();
    g.save.vanquished=bit(0)|bit(21)|bit(43);
    g.save.sighted=g.save.vanquished|bit(20)|bit(31);g.writeSave();
    std::ifstream in(name,std::ios::binary);
    std::string data((std::istreambuf_iterator<char>(in)),{});in.close();
    auto i=data.find('\n')+1,last=data.rfind("BELL ");
    CHECK(last!=std::string::npos&&i&&last>i);
    auto payload=data.substr(i,last-i);
    uint32_t sum=2166136261u;
    for(unsigned char c:payload){sum^=c;sum*=16777619u;}
    { std::ofstream out(name,std::ios::binary|std::ios::trunc);out<<"SOULFORGE 7 "<<sum<<'\n'<<payload; }
    uint64_t won=bit(0)|bit(25)|bit(47),known=won|bit(20)|bit(35);
    for(int pass=0;pass<2;pass++){
        Game b;b.continueGame();CHECK(b.hasSave&&!b.readBackup);
        CHECK(b.save.vanquished==won&&b.save.sighted==known);
        CHECK(!b.save.bell.paired&&!b.save.bell.district);
        b.writeSave();
    }
    std::cout<<"PASS v0.7 field journal migration and no duplicate shift on v0.8 reload\n";
}
