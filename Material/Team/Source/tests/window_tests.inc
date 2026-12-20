void checkWindows(){
    using namespace city;
    Game g;fresh(g);
    auto& j=g.save.city;
    auto& u=g.route;
    CHECK(windowCount(g)==1);
    auto checkKeys=[&](Panel p){
        open(g,p,1);
        Input read,left,right,shiftKey,past,leave;
        read.harvestPressed=true;left.leftPressed=right.rightPressed=true;
        shiftKey.shiftPressed=past.downPressed=leave.interactPressed=true;
        g.spirit=false;
        if(p==Panel::Harbour)click(g,78,204);else g.update(frame,read);
        CHECK(u.panel==Panel::Windows&&u.windowPage==0&&windowVersion(g)==0);
        auto line=windowLine(g);
        g.update(frame,left);CHECK(u.windowPage==0);
        g.update(frame,past);CHECK(!u.windowPast);
        g.update(frame,shiftKey);
        CHECK(g.spirit&&u.panel==Panel::Windows&&windowLine(g)!=line&&!g.save.funerals.witnessed);
        click(g,220,297);CHECK(!g.spirit);
        g.update(frame,leave);
        CHECK(u.panel==p&&u.selection==1);
    };
    checkKeys(Panel::Harbour);checkKeys(Panel::Conclusion);
    std::set<std::string> echoes,stories;
    Input turn,look,flip,close;
    turn.leftPressed=look.upPressed=flip.shiftPressed=close.escPressed=true;
    for(int ch=0;ch<districtCount;ch++){
        int leaf=ch*casesPerDistrict;
        j.current=j.unlocked=leaf;
        if(ch)CHECK(windowCount(g)==ch);
        j.page().accepted=true;
        CHECK(windowCount(g)==ch+1);
        g.save.funerals.witnessed|=1<<ch;
        for(int side:{1,2}){
            j.verdict[ch]=uint8_t(side);
            open(g,Panel::Conclusion,1);
            Input f;f.harvestPressed=true;g.update(frame,f);
            CHECK(u.panel==Panel::Windows&&u.windowPage==ch&&windowVersion(g)==side);
            const auto decision=j.verdict;
            std::string after=windowLine(g);
            CHECK(!g.spirit&&stories.insert(after).second);
            click(g,400,302);CHECK(windowLine(g)!=after&&windowVersion(g)==0);
            g.update(frame,flip);CHECK(g.spirit&&windowVoice(g).find(testimony(ch).voice.get(g.language))==0);
            auto voice=windowLine(g);
            g.update(frame,look);CHECK(windowLine(g)!=voice&&echoes.insert(windowLine(g)).second);
            g.update(frame,flip);CHECK(!g.spirit&&windowLine(g)==after);
            g.update(frame,turn);CHECK(u.windowPage==(ch?ch-1:ch));
            click(g,149,298);CHECK(u.windowPage==ch);
            g.update(frame,close);
            CHECK(u.panel==Panel::Conclusion&&u.selection==1&&decision==j.verdict&&j.current==leaf);
        }
    }
    j.outcome=1;CHECK(windowCount(g)==12);
    std::set<std::string> dawn,night;
    for(int crown=1;crown<=4;crown++)for(int result=1;result<=4;result++){
        g.save.endingOutcome=crown;j.outcome=uint8_t(result);
        open(g,Panel::Harbour);
        click(g,80,201);CHECK(u.panel==Panel::Windows&&windowCount(g)==13&&u.windowPage==12);
        CHECK(!g.spirit&&dawn.insert(windowLine(g)).second);
        g.update(frame,look);CHECK(windowVersion(g)==3);
        click(g,210,126);CHECK(g.spirit&&night.insert(windowLine(g)).second);
        g.update(frame,flip);
        click(g,493,303);CHECK(u.panel==Panel::Harbour);
    }
    CHECK(!g.save.funerals.verified&&!g.save.city.ticks);
    std::cout<<"PASS windows: 12 before and 24 rulings, both worlds, 16 combined epilogues, click/key return and no re-vote\n";
}
