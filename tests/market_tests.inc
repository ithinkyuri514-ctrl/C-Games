void checkMarket(){
    using market::Stage;
    Game g;fresh(g);
    Input shift,yes,tab,leave,held,heal,track;
    shift.shiftPressed=yes.enterPressed=tab.codexPressed=leave.interactPressed=heal.healPressed=track.harvestPressed=true;
    held.mouseHeld=held.shift=held.interact=true;
    for(int i:{0,1}){
        auto gui=special(g.rooms[0],K::OldMarket,i);
        auto mara=special(g.rooms[0],K::Merchant,i);
        CHECK(gui.x==mara.x&&gui.y==mara.y);
        g.spirit=false;g.enterRoom(0,mara.x,mara.y);g.enemies.clear();
        CHECK(city::invisible(g,gui)&&!city::invisible(g,mara));
        face(g,mara);CHECK(g.mode==Mode::Shop&&!g.marketVisit.desk);
        g.update(frame,tab);CHECK(g.marketVisit.desk&&!g.spirit);
        g.update(frame,tab);CHECK(!g.marketVisit.desk);
        g.update(frame,shift);
        CHECK(g.spirit&&g.marketVisit.desk&&city::invisible(g,mara)&&!city::invisible(g,gui));
        g.save.shards=400;CHECK(!g.purchase(0)&&g.save.shards==400);
        g.update(frame,leave);face(g,gui);CHECK(g.mode==Mode::Shop&&g.marketVisit.desk);
        g.update(frame,tab);CHECK(g.spirit&&g.marketVisit.desk);
        click(g,432,65);CHECK(!g.spirit&&!g.marketVisit.desk);
        g.update(frame,leave);
    }
    auto stall=special(g.rooms[0],K::OldMarket,0);
    g.spirit=true;g.enterRoom(0,stall.x,stall.y);g.enemies.clear();
    face(g,stall);
    std::set<std::string> lines;
    for(int i:{3,5,2,1,0,4}){
        int count=market::returned(g);
        const auto& a=market::token(i);
        CHECK(lines.insert(a.answer.zh).second);
        int before=g.save.bag.stock[a.reward];
        click(g,142,120+29*i);CHECK(g.selected==i&&market::stage(g,i)==Stage::Lost);
        if(i%2)g.update(frame,yes);else click(g,402,297);
        wait(g,19,held);
        CHECK(g.spirit&&market::stage(g,i)==Stage::Known&&g.save.trackedQuest==15);
        auto q=market::quest(g);CHECK(q.id==15&&q.realm==1&&q.state==QuestState::Active);
        if(i%2)click(g,418,298);else g.update(frame,shift);
        CHECK(!g.spirit&&g.marketVisit.desk&&g.selected==i);
        g.update(frame,yes);CHECK(market::stage(g,i)==Stage::Known&&g.save.bag.stock[a.material]==0);
        if(i==3){
            g.update(frame,track);CHECK(g.kit.pin==a.material&&g.mode==Mode::Playing);
            face(g,special(g.room(),K::Merchant,0));click(g,125,308);
            CHECK(g.marketVisit.desk&&g.selected==i&&!g.spirit);
        }
        if(i==2){
            Game loaded;loaded.continueGame();CHECK(loaded.save.trackedQuest==15&&market::stage(loaded,i)==Stage::Known);
        }
        kit::give(g,a.material,a.quantity+2,false);
        CHECK(market::quest(g).state==QuestState::Ready);
        if(i%2)g.update(frame,yes);else click(g,316,303);
        CHECK(market::stage(g,i)==Stage::Fixed&&g.save.bag.stock[a.material]==2);
        g.update(frame,yes);wait(g,16,held);CHECK(!g.spirit&&g.save.bag.stock[a.material]==2&&g.kit.pin==-1);
        CHECK(g.save.bag.stock[a.reward]==before&&market::quest(g).realm==2);
        if(i==0){Game loaded;loaded.continueGame();CHECK(market::stage(loaded,i)==Stage::Fixed&&loaded.save.bag.stock[a.material]==2);}
        if(i%2)click(g,418,298);else g.update(frame,shift);
        CHECK(g.spirit&&g.selected==i);
        if(i%2)g.update(frame,yes);else click(g,380,302);
        CHECK(market::stage(g,i)==Stage::Home&&market::returned(g)==count+1);
        wait(g,16,held);g.update(frame,yes);click(g,380,305);
        CHECK(g.save.shards==400&&g.save.bag.stock[a.reward]==before+a.amount);
        CHECK(market::price(g,0)==(count+1<3?55:44));
    }
    CHECK(g.save.funerals.returned==market::full&&market::quest(g).state==QuestState::Completed);
    g.update(frame,shift);CHECK(!g.spirit);
    click(g,137,308);click(g,101,119);
    CHECK(g.save.weapons[3]&&g.save.shards==356);
    wait(g,30,held);CHECK(g.mode==Mode::Shop&&g.save.shards==356);
    Game restored;restored.continueGame();
    CHECK(restored.save.funerals.returned==market::full&&restored.save.weapons[3]);
    restored.player.energy=5;restored.player.hp=19;restored.player.flasks=1;
    restored.update(frame,heal);
    CHECK(restored.player.flasks==0&&restored.player.energy>=21&&restored.player.energy<22);
    std::ostringstream text;
    wake::write(text,restored.save.funerals);
    auto base=text.str().substr(0,text.str().find("STALL"));
    wake::Memorial m;std::istringstream legacy(base);CHECK(wake::read(legacy,m)&&m.stubs==0);
    for(auto corrupt:{"STALL 1 2 0","STALL 0 0 1","STALL 64 0 0","STALL -1 0 0"}){
        std::istringstream broken(base+corrupt);CHECK(!wake::read(broken,m));
    }
    std::cout<<"PASS both markets, six keepsakes out of order, keys and mouse, costs, discount, flask, legacy saves and repeat prevention\n";
}
