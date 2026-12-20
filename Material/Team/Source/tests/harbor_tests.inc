void settleHarbor(){
    using namespace harbor;
    auto opening=[](const Game& g){return g.investigation.page==bell::Page::Opening;};
    auto boss=[](Game& g,int id){
        g.enterRoom(id*2+1,800,448);
        for(auto& e:g.enemies)if(e.kind==id+10){
            g.damageEnemy(e,100000);CHECK(e.dead);return;
        }
        throw std::runtime_error("expected gate guardian");
    };
    Game g;g.newGame();
    for(int i=0;i<films;i++)CHECK(allowed(g,i)==(i==River||i==Alarm));
    for(int i=0;i<8;i++){
        g.mode=Mode::Dialogue;g.npcId=i;g.dialogueNode=0;g.spirit=veil::shade(i);
        auto v=dialogueView(g);
        int idx=i==5?3:2;
        CHECK(int(v.options.size())>idx&&v.options[idx]!=v.options.back());
        auto before=g.save.storyFlags;chooseDialogue(g,idx);
        CHECK(g.dialogueNode==6&&g.save.storyFlags==before);
        CHECK(!dialogueView(g).text.empty());
        chooseDialogue(g,0);CHECK(g.dialogueNode==0);
    }
    CHECK(g.save.bell.home.letters==255);
    g.mode=Mode::Playing;g.spirit=false;
    g.enterRoom(0,53,448);g.update(tick,{});
    enter(g);enter(g);CHECK(g.investigation.page==bell::Page::Palm);
    edge(g,&Input::shiftPressed);enter(g);
    for(int t=0;t<382;t++)g.update(tick,{});
    CHECK(palm::choice(g.save,0)==2&&g.investigation.scene==2);
    enter(g);enter(g);g.continueGame();CHECK(palm::choice(g.save,0)==2);
    const auto lastLine=palm::bedside(g);CHECK(!lastLine.empty());
    for(int id=0;id<2;id++){
        boss(g,id);
        CHECK(g.mode==Mode::Choice&&g.save.pendingReward);
        Game reward;reward.continueGame();
        CHECK(reward.mode==Mode::Choice&&!opening(reward));
        Input in;in.numberPressed[0]=true;reward.update(tick,in);
        CHECK(!reward.save.pendingReward&&opening(reward)&&reward.investigation.item==1+id);
        g.continueGame();CHECK(opening(g)&&g.investigation.item==1+id);
        for(int f=0;f<length(id+1);f++){
            CHECK(g.investigation.scene==f);enter(g);
        }
        CHECK(!opening(g)&&!g.save.bell.home.pending);
        CHECK(allowed(g,id+1)&&!allowed(g,id+2));
    }
    g.spirit=true;boss(g,2);CHECK(g.mode==Mode::Ending&&opening(g));
    CHECK(g.save.endingOutcome>0&&allowed(g,Pier));
    auto& s=g.investigation;
    enter(g);enter(g);
    CHECK(shot(s.item,s.scene).act==Act::Walk);
    edge(g,&Input::shiftPressed);CHECK(s.shade);
    for(int i=0;i<50;i++)g.update(tick,{});
    CHECK(s.film.fade>.99f);
    enter(g);CHECK(!s.shade);
    enter(g);for(int i=0;i<364;i++)g.update(tick,{});
    CHECK(s.film.x>=700&&s.scene==2);
    edge(g,&Input::escPressed);CHECK(s.film.skip);edge(g,&Input::escPressed);CHECK(!s.film.skip);
    enter(g);CHECK(s.scene==3);
    for(int i=3;i<7;i++)enter(g);
    CHECK(shot(s.item,s.scene).act==Act::Guess);
    click(g,300,288);CHECK(s.film.answer==1&&s.scene==8);
    g.continueGame();CHECK(s.scene==8&&s.film.answer==1&&s.item==Pier&&g.mode==Mode::Ending);
    for(int i=8;i<kitchen;i++){
        if(i==22)CHECK(harbor::line(g)==lastLine);
        enter(g);
    }
    CHECK(shot(s.item,s.scene).act==Act::Look&&s.selection==1&&!s.shade);
    std::string initial=harbor::line(g);
    for(int k=0;k<3;k++){
        click(g,74+k*196,296);CHECK(s.selection==k);
        edge(g,&Input::shiftPressed);CHECK(s.shade&&s.scene==kitchen);
        auto now=harbor::line(g);CHECK(now!=initial);
        for(int j=0;j<32;j++)g.update(tick,{});
        CHECK(s.film.fade==1);
        click(g,319,328);CHECK(!s.shade&&now!=harbor::line(g));
        for(int j=0;j<32;j++)g.update(tick,{});
        CHECK(s.film.fade==0);
    }
    enter(g);CHECK(s.shade);click(g,520,141);enter(g);
    CHECK(s.scene==kitchen+1&&g.save.bell.home.corner==2);
    auto window=harbor::line(g);
    g.continueGame();CHECK(s.scene==kitchen+1&&window==harbor::line(g)&&!s.shade);
    for(int i=kitchen+1;i<pledge;i++)enter(g);
    CHECK(shot(s.item,s.scene).act==Act::Request);
    edge(g,&Input::leftPressed);enter(g);CHECK(s.film.wish==2&&s.scene==pledge+1);
    g.continueGame();CHECK(s.scene==pledge+1&&s.film.wish==2&&s.film.answer==1);
    for(int i=pledge+1;i<heart;i++)enter(g);
    CHECK(shot(s.item,s.scene).act==Act::Breathe);
    edge(g,&Input::shiftPressed);
    for(int i=0;i<96;i++)g.update(tick,{});
    CHECK(s.scene==heart+1);
    enter(g);enter(g);
    CHECK(g.mode==Mode::Ending&&!opening(g)&&g.save.bell.home.returned);
    CHECK(!g.spirit&&g.roomId==0&&g.player.x==128&&g.save.checkpointX==128&&g.save.checkpointRoom==0);
    enter(g);CHECK(g.mode==Mode::Playing);
    g.enterRoom(0,8400,416);g.update(tick,{});
    CHECK(g.nearObject>=0&&g.room().objects[g.nearObject].kind==ObjectKind::Slipway);
    CHECK(questEntries(g)[0].state==QuestState::Active&&questEntries(g)[0].targetX==8400);
    g.spirit=true;enter(g);CHECK(!opening(g)&&!allowed(g,Launch));
    g.save.bell.mail=127;
    CHECK(!loft::reply(g));
    g.spirit=false;enter(g);CHECK(opening(g)&&s.item==Launch);
    for(int j=0;j<length(Launch);j++){
        CHECK(s.scene==j);
        if(shot(Launch,j).act!=Act::Steer){enter(g);continue;}
        edge(g,&Input::shiftPressed);CHECK(s.shade&&!s.film.sailing);
        Input steer;steer.right=true;
        for(int i=0;i<18;i++)g.update(tick,steer);
        CHECK(s.film.helm>0&&s.film.sailing&&s.film.run>0);
        edge(g,&Input::jumpPressed);float at=s.film.run;
        for(int i=0;i<20;i++)g.update(tick,{});
        CHECK(s.film.run==at);edge(g,&Input::jumpPressed);
        enter(g);CHECK(s.film.autoWalk);
        for(int i=0;i<1150&&s.scene==j;i++)g.update(tick,{});
        CHECK(s.scene==j+1&&s.film.chimes==7);
    }
    CHECK(!opening(g)&&allowed(g,Launch));
    CHECK(questEntries(g)[0].state==QuestState::Completed);
    g.continueGame();CHECK(!opening(g)&&allowed(g,Launch));
    CHECK(loft::reply(g)&&!loft::received(g,7));
    g.enterRoom(0,8400,416);g.update(tick,{});
    int money=g.save.shards;
    enter(g);CHECK(s.page==bell::Page::Letter&&s.item==7);
    enter(g);CHECK(loft::received(g,7)&&s.scene==1);
    click(g,157,328);CHECK(s.shade);
    edge(g,&Input::escPressed);CHECK(s.page==bell::Page::None);
    g.continueGame();CHECK(g.save.bell.mail==255&&loft::reply(g)&&g.save.shards==money);
    auto outcome=g.save.endingOutcome;
    g.enterRoom(0,1560,448);g.spirit=true;float oldX=g.player.x,oldY=g.player.y;
    play(g,Pier,true);s.scene=7;click(g,80,289);
    CHECK(s.film.answer==0&&g.save.bell.home.guess==1);
    edge(g,&Input::escPressed);
    CHECK(g.spirit&&g.player.x==oldX&&g.player.y==oldY&&g.save.endingOutcome==outcome&&s.page==bell::Page::File&&s.selection==Pier);
    play(g,Pier,true);
    g.save.bell.home.keepsakes=4095;
    s.scene=19;
    std::vector<std::string> variants;
    for(int j=0;j<12;j++){
        CHECK(keepsake(g)==j);enter(g);CHECK(s.scene==20);
        auto message=harbor::line(g);
        CHECK(std::find(variants.begin(),variants.end(),message)==variants.end());
        variants.push_back(message);
        edge(g,&Input::leftPressed);CHECK(s.scene==19);
        edge(g,&Input::rightPressed);CHECK(s.scene==19&&s.paused);
    }
    CHECK(keepsake(g)==0&&s.film.wish==2&&s.film.answer==1);
    g.save.bell.home.keepsakes=0;
    edge(g,&Input::escPressed);CHECK(!opening(g));
    play(g,Launch,true);s.scene=4;enter(g);
    for(int i=0;i<1100;i++)g.update(tick,{});
    CHECK(s.scene==5&&s.film.chimes==7);edge(g,&Input::escPressed);
    CHECK(g.save.endingOutcome==outcome&&g.spirit&&g.player.x==oldX&&g.player.y==oldY);
    play(g,Pier,true);s.scene=kitchen;
    click(g,65,290);enter(g);enter(g);
    CHECK(s.scene==kitchen+1&&s.film.corner==0&&g.save.bell.home.corner==2&&harbor::line(g)!=window);
    edge(g,&Input::escPressed);
    Log old;std::stringstream legacy("SHORE 3 24 1 2 0 0 0 0");
    CHECK(read(legacy,old)&&old.cut==pledge+1&&old.request==2&&old.corner==1);
    for(auto bad:{"SHORE2 3 8 1 2 0 0 1 0 3","SHORE2 3 28 1 2 0 0 0 0 0","SHORE2 3 8 1 2 0 0 0 0","SHORE 9 0 1 2 0 0 0 0","SHORE 3 30 0 0 0 0 0 0","SHORE 0 0 0 0 0 0 4096 0","SHORE 1 0 1 0 0 0 0 256","SHORE 1 0"}){
        Log h;std::stringstream ss(bad);CHECK(!read(ss,h));
    }
    std::cout<<"PASS 8 witnesses, 3 gates, kitchen, 4 reload checkpoints, playable pier, bedside, launch and immutable replay\n";
}
