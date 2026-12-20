void studyRecords(){
    using namespace bell;
    Game g;g.newGame();g.mode=Mode::Playing;
    CHECK(!readyCount(g.save));
    file(g);click(g,494,72);
    CHECK(g.investigation.page==Page::File&&g.investigation.group==3);
    enter(g);CHECK(g.investigation.page==Page::File);
    edge(g,&Input::escPressed);
    for(int k=0;k<scenes;k++){
        revisit(g,k);CHECK(g.investigation.page==Page::None);
        g.save.bell.paired=bit(k);CHECK(!admissible(g.save));
    }
    g.save.bell.paired=0;
    auto& u=g.investigation;
    g.save.bell.solved=g.save.bell.inspected=bit(Fork);
    int before=g.save.shards;
    file(g);edge(g,&Input::leftPressed);enter(g);
    CHECK(u.page==Page::Replay);
    click(g,201,330);CHECK(!u.paused);
    for(int frame=0;frame<480;frame++)g.update(tick,{});
    CHECK(u.paused&&u.scene==0);
    click(g,55+5*76+20,248);CHECK(u.scene==5);
    click(g,478,175);CHECK(u.cursor==2);
    click(g,530,325);CHECK(u.mark&&u.answer<0&&!paired(g.save,0));
    click(g,94,330);CHECK(u.shade&&!g.spirit);
    click(g,530,325);CHECK(u.answer==2&&paired(g.save,0));
    enter(g);CHECK(u.page==Page::File&&u.group==3);
    edge(g,&Input::escPressed);
    Game reload;reload.continueGame();
    CHECK(reload.hasSave&&paired(reload.save,0)&&reload.save.shards==before+32);
    g.save.bell.solved=g.save.bell.inspected=255;g.save.bosses[0]=true;
    g.save.bell.district=west::Bedside|west::Fitted|west::Released|west::Witness;
    for(int n:{65,103,114})g.save.city.book[n].complete=true;
    CHECK(readyCount(g.save)==scenes-1);
    for(int j=0;j<scenes;j++){
        const auto& item=plate(j);CHECK(ready(g.save,j)&&!needed(g,j).empty());
        revisit(g,j);
        CHECK(u.page==Page::Replay&&u.paused);
        if(u.answer>=0)edge(g,&Input::jumpPressed);
        edge(g,&Input::shiftPressed);enter(g);
        CHECK(u.sequence==2&&u.attempts==1&&u.answer<0);
        move(g,item.moment); // Both views must be checked on the same frame.
        enter(g);CHECK(u.answer<0&&u.sequence==0);
        edge(g,&Input::shiftPressed);
        int next=(item.object+1)%3;
        for(int i=0;i<next;i++)edge(g,&Input::downPressed);
        enter(g);CHECK(u.sequence==1&&u.answer<0);
        edge(g,&Input::upPressed);enter(g);CHECK(u.answer>=0&&paired(g.save,j));
        edge(g,&Input::shiftPressed);enter(g);
        CHECK(u.page==Page::File&&u.group==3&&u.selection==j);
        edge(g,&Input::casePressed);
    }
    CHECK(g.save.shards==before+32*scenes&&admissible(g.save)&&!readyCount(g.save));
    CHECK(g.save.bell.paired==63);
    std::cout<<"PASS six two-source scenes, clue locks, timeline, playback and single awards\n";
}
