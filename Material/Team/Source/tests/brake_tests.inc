void streetBrake(){
    Game g;g.newGame();g.dt=tick;
    auto& j=g.save.city;
    j.unlocked=119;
    for(int n=0;n<119;n++)j.book[n].accepted=j.book[n].complete=true;
    j.book[119].accepted=true;
    city::enter(g,119,9);
    CHECK(city::brake::fitted(g));
    auto& chair=g.route.sites.back().tasks.front();
    auto boss=[](Game& a)->Enemy&{
        auto it=std::find_if(a.enemies.begin(),a.enemies.end(),[](const Enemy& f){return f.kind==24;});
        CHECK(it!=a.enemies.end());return *it;
    };
    auto& e=boss(g);
    auto& p=g.player;
    auto& b=g.save.bell;
    p.x=chair.x-255;p.y=chair.y;
    e.x=chair.x;e.y=chair.y;e.attackCd=10;
    CHECK(!city::brake::safe(g,e));
    for(int i=0;i<144;i++)city::ai(g,e,p.x-e.x,0,1);
    // Let it cover the actual ground itself before the first stroke.
    CHECK(e.x<chair.x-106&&b.teeth==0);
    for(int i=0;i<90;i++)city::ai(g,e,p.x-e.x,0,1);
    CHECK(b.teeth==1);
    g.writeSave();
    Game back;back.continueGame();
    CHECK(back.save.bell.teeth==1&&city::brake::fitted(back)&&!back.readBackup);
    CHECK(back.route.brake.travel==0);
    e.x=chair.x;e.phase=0;g.route.brake.travel=0;
    for(int i=0;i<200;i++)city::brake::ratchet(g,e);
    CHECK(b.teeth==1);
    e.phase=3;e.attackPattern=18;e.seam=1.53f;e.timer=1.53f;g.spirit=true;
    for(int i=0;i<49;i++)city::ai(g,e,p.x-e.x,0,1);
    CHECK(b.teeth==2&&city::brake::cue(g,e).find("穗")==std::string::npos);
    p.x=chair.x+535;e.x=chair.x+134;
    for(int i=0;i<200;i++)city::brake::ratchet(g,e);
    CHECK(b.teeth==2);
    p.x=chair.x+213;
    for(int i=0;i<87;i++)city::brake::ratchet(g,e);
    CHECK(b.teeth==3);
    for(int k=0;k<4;k++){
        g.lastMove={k,1};e.phase=1;e.timer=.01f;e.attackPattern=18;
        bell::lockOn(g,e);g.projectiles.clear();
        city::ai(g,e,p.x-e.x,0,1);
        CHECK(e.phase==3&&e.seam>1&&g.projectiles.empty());
    }
    auto stop=[&](Game& game){
        auto& lynchpin=game.route.sites.back().tasks.front();
        game.player.x=lynchpin.x;game.player.y=lynchpin.y;
        auto& f=boss(game);
        game.damageEnemy(f,300000);CHECK(f.dead);
        game.spirit=true;enter(game);CHECK(!city::complete(game,9));
        game.spirit=false;enter(game);CHECK(city::complete(game,9));
        CHECK(city::episode(game,119).clue.en[0]);
    };
    stop(g);stop(back);
    for(auto data:{"BELL 0 0 0 0 0 0 0 0 0 0 7","BELL 0 0 0 0 0 0 0 0 0 0 7 BRAKE 2"}){
        bell::Record test;std::stringstream row(data);CHECK(bell::read(row,test));
    }
    for(auto data:{"BRAKE 4","BRAKE -1","BRAKE","BRAKE 1 xx","CATCH 2"}){
        bell::Record test;std::stringstream row("BELL 0 0 0 0 0 0 0 0 0 0 7 "+std::string(data));
        CHECK(!bell::read(row,test));
    }
    std::cout<<"PASS proxy lure, Sui's three brake teeth, both modes of stopping, 4 imitations and reload\n";
}
