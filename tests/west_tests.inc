void spillway(){
    Game g;g.newGame();g.save.seed=g.rng=3468;
    auto visit=[](Game& a,int id,bool shade=false){
        const auto& objects=a.room().objects;
        auto it=std::find_if(objects.begin(),objects.end(),[&](const Object& o){return o.kind==ObjectKind::Sluice&&o.id==id;});
        CHECK(it!=objects.end());
        a.spirit=shade;a.player.x=it->x;a.player.y=it->y;a.player.vx=a.player.vy=0;
        a.player.invuln=2;a.player.grounded=true;
        CHECK(!a.blocked(a.player.rect()));
        a.update(tick,{});
        if(west::hidden(a,id)){
            CHECK(a.nearObject!=int(it-objects.begin()));
            west::use(a,id);CHECK(a.investigation.page==bell::Page::None);
            return;
        }
        CHECK(a.nearObject==int(it-objects.begin()));enter(a);
    };
    visit(g,west::Hatch);CHECK(g.roomId==0);
    mechanism(g,bell::Drain);
    CHECK(g.save.trackedQuest==west::watch);
    visit(g,west::Hatch);
    CHECK(g.roomId==west::room);
    for(auto& spawn:g.room().spawns){
        Enemy e;e.kind=spawn.kind;e.x=spawn.x;e.y=spawn.y;
        if(g.blocked(e.rect()))std::cerr<<"embedded foe "<<spawn.id<<" at "<<e.x<<","<<e.y<<"\n";
        CHECK(!g.blocked(e.rect()));
    }
    int water=0;
    for(int y=0;y<g.room().h;++y)for(int x=0;x<g.room().w;++x)if(g.room().at(x,y)==TileKind::Water){
        ++water;for(auto d:{Vec{0,1},Vec{-1,0},Vec{1,0}}){
            auto k=g.room().at(x+int(d.x),y+int(d.y));CHECK(k==TileKind::Water||k==TileKind::Stone);
        }
    }
    CHECK(water>44);
    visit(g,west::Nurse,true);visit(g,west::Bed,false);
    visit(g,west::Nurse);enter(g);enter(g);CHECK(west::has(g,west::Seen));
    visit(g,west::Bed,true);enter(g);enter(g);CHECK(west::has(g,west::Bedside));
    visit(g,west::Upper);enter(g);CHECK(!west::has(g,west::Fitted));
    visit(g,west::Lower,false);visit(g,west::Catch,true);
    visit(g,west::Catch);enter(g);CHECK(west::has(g,west::Released));
    visit(g,west::Lower,true);enter(g);enter(g);CHECK(west::has(g,west::Witness));
    visit(g,west::Spool,true);enter(g);CHECK(west::has(g,west::Cut));
    visit(g,west::Upper);enter(g);
    CHECK(!west::has(g,west::Fitted)&&g.investigation.attempts==1);
    edge(g,&Input::upPressed);click(g,236,125);move(g);edge(g,&Input::downPressed);click(g,395,219);enter(g);
    CHECK(west::has(g,west::Fitted));
    for(int i=west::gap;i<west::farBank;i++)CHECK(g.room().at(i,32)==TileKind::Platform);
    visit(g,west::Stove);CHECK(west::has(g,west::Camp));
    visit(g,west::Siren);enter(g);CHECK(!west::has(g,west::Safe));
    g.damageEnemy(g.enemies.front(),9000);g.writeSave();
    Game b;b.continueGame();
    CHECK(b.hasSave&&!b.readBackup&&b.roomId==west::room&&b.enemies.size()==10);
    CHECK(b.player.x==119*16+8);
    CHECK(b.room().at(79,32)==TileKind::Platform);
    b.mode=Mode::Dead;edge(b,&Input::enterPressed);
    CHECK(b.roomId==west::room&&b.mode==Mode::Playing&&b.enemies.size()==10);
    auto& boss=b.enemies.back();
    CHECK(boss.kind==west::guardian);
    b.damageEnemy(boss,9000);CHECK(!boss.dead);
    b.player.x=boss.x-119;b.player.y=boss.y;b.player.invuln=100;
    for(int pattern=0;pattern<4;pattern++){
        boss.phase=0;boss.attackCd=0;boss.patternIndex=pattern-1;boss.x=boss.homeX;
        b.dt=tick;west::fight(b,boss,1);CHECK(boss.phase==1&&boss.attackPattern==pattern&&boss.telegraph>.7f);
        if(pattern==0)b.spirit=!b.spirit;
        for(int j=0;j<190&&boss.phase!=3;j++)west::fight(b,boss,1);
        CHECK(boss.phase==3);
        if(pattern==0)CHECK(boss.timer>1.55f);
    }
    b.damageEnemy(boss,9000);CHECK(boss.dead);
    const int earned=b.save.shards;
    visit(b,west::Siren);enter(b);CHECK(west::has(b,west::Safe)&&b.save.shards==earned+60);
    visit(b,west::Siren);enter(b);CHECK(b.save.shards==earned+60);
    visit(b,west::Nurse);visit(b,west::Last,true);
    visit(b,west::Last);enter(b);enter(b);CHECK(west::has(b,west::Farewell)&&b.player.maxHp==110);
    visit(b,west::Ferry);CHECK(b.roomId==0&&!b.spirit&&!b.blocked(b.player.rect()));
    CHECK(b.regionId()==3&&b.player.x==west::exitX);
    visit(b,west::Hatch);CHECK(b.roomId==west::room&&b.enemies.size()==9);
    visit(b,west::Back);CHECK(b.roomId==0&&!b.blocked(b.player.rect()));
    Game c;c.continueGame();
    CHECK(c.hasSave&&!c.readBackup&&c.roomId==0&&c.player.maxHp==110);
    CHECK(west::quest(c).state==QuestState::Completed);
    visit(c,west::Hatch);
    CHECK(c.roomId==west::room&&c.enemies.size()==9);
    std::cout<<"PASS bridge pawl, temporal witnesses, winch, gallery crane, checkpoint, boat & reload\n";
}
