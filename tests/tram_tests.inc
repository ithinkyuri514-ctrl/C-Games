void checkTram(){
    using namespace tram;
    Game g;fresh(g);
    Input use;use.interactPressed=true;
    Input shift;shift.shiftPressed=true;
    Input exit;exit.escPressed=true;
    Input hint;hint.numberPressed[0]=true;
    // At spawn the first landing is reachable on foot, without a double
    // jump, a crafted item, an enemy kill or a debug teleport.
    Input up;up.up=true;wait(g,20,up);
    CHECK(g.stairway.active&&g.player.y<447);
    float middle=g.player.y;wait(g,12);CHECK(g.stairway.active&&g.player.y==middle);
    wait(g,96,up);CHECK(!g.stairway.active&&g.player.y==352);
    g.update(frame,use);CHECK(g.tramRide.stop==0&&g.tramRide.page==Page::Photo);
    g.update(frame,exit);CHECK(g.tramRide.page==Page::Closed);
    int stopped=0;
    for(int k=0;k<stops;k++){
        auto& stop=at(k);int x=stop.col*Tile+8,y=stop.row*Tile;
        g.spirit=false;g.enterRoom(0,float(x),float(y));
        CHECK(!g.blocked(g.player.rect())&&g.room().at(stop.col,stop.row)==T::Platform);
        g.spirit=true;CHECK(!g.blocked(g.player.rect()));g.spirit=false;
        wait(g,5);
        if(g.nearObject<0||g.room().objects[g.nearObject].kind!=K::Tram){
            std::cerr<<"station="<<k<<" xy="<<x<<","<<y<<" actual="<<g.player.x<<","<<g.player.y<<"\n";
            CHECK(false);
        }
        g.update(frame,use);auto& u=g.tramRide;
        CHECK(u.page==Page::Photo&&u.stop==k&&quest(g).id==11);
        g.update(frame,shift);CHECK(u.ghost&&!g.spirit);
        Input held;held.shift=true;wait(g,20,held);
        CHECK(u.ghost&&!g.spirit&&g.save.album.found[k]==0);
        g.update(frame,hint);CHECK(u.hint==0);
        for(int n=0;n<cells;n++)if(subject(k,n)<0){
            click(g,104+(n%columns)*72,112+(n/columns)*52);break;
        }
        CHECK(g.save.album.found[k]==0);
        for(int i=0;i<3;i++){
            int n=stop.lost[i].square;
            CHECK(subject(k,n)==i);
            if(i==0){
                u.cursor=n;g.update(frame,use);
                Game saved;CHECK(saved.save.album.found[k]==1&&!lit(saved.save.album,k));
            }else click(g,104+(n%columns)*72,112+(n/columns)*52);
            CHECK(g.save.album.found[k]==unsigned((1<<(i+1))-1));
        }
        g.update(frame,use);CHECK(u.page==Page::Repair);
        auto& stock=g.save.bag.stock;
        stock[stop.cost[0].id]=0;
        g.update(frame,use);CHECK(u.page==Page::Closed&&g.kit.pin==stop.cost[0].id);
        CHECK(!lit(g.save.album,k));g.update(frame,use);CHECK(u.page==Page::Repair);
        for(auto c:stop.cost)stock[c.id]=c.amount;
        click(g,428,294);
        for(auto c:stop.cost)CHECK(stock[c.id]==0);
        CHECK(restored(g.save.album)==++stopped&&lit(g.save.album,k));
        if(k==stops-1){
            CHECK(u.page==Page::Depart);Input right;right.rightPressed=true;
            g.update(frame,right);g.update(frame,use);CHECK(u.page==Page::Home&&g.save.album.ending==2);
            g.update(frame,use);CHECK(quest(g).state==QuestState::Completed);
        }
        CHECK(u.page==Page::Timetable);
        if(!k){
            click(g,157,195);CHECK(u.target==0);g.update(frame,exit);
        }else{
            click(g,95,197);CHECK(u.target==0);
            g.update(frame,use);
            CHECK(u.page==Page::Closed&&g.player.x==at(0).col*Tile+8&&g.player.y==at(0).row*Tile);
            CHECK(!g.blocked(g.player.rect()));
        }
    }
    Game reload;CHECK(reload.save.album.ending==2&&restored(reload.save.album)==7);
    CHECK(reload.save.album.worn==0);
    Input bag;bag.inventoryPressed=true;g.update(frame,bag);click(g,545,72);
    CHECK(g.kit.tab==G::Tickets);
    click(g,73,142);CHECK(g.save.album.worn==6);g.update(frame,bag);
    practice(g);
    auto& p=g.player;
    p.grounded=false;p.y=297;
    g.updatePlayer(shift);CHECK(g.tramRide.airJump&&g.kit.speed>2);
    Input hop;hop.jump=hop.jumpPressed=true;g.updatePlayer(hop);CHECK(p.vy<-295&&!g.tramRide.airJump);
    practice(g);changeTicket(g,1);g.enemies={dummy(480)};
    Input dash;dash.dashPressed=true;g.updatePlayer(dash);CHECK(g.enemies[0].status==2);
    practice(g);changeTicket(g,2);g.updatePlayer(shift);CHECK(g.kit.ward>0);
    practice(g);changeTicket(g,3);
    for(int i=0;i<3;i++){p.attackCd=0;Input strike;strike.attackPressed=true;g.updatePlayer(strike);}
    CHECK(g.projectiles.size()==1&&g.projectiles[0].element==4);
    practice(g);changeTicket(g,5);g.tramRide.cooldown=0;
    p.grounded=false;p.energy=1;g.updatePlayer(shift);CHECK(g.tramRide.freeCast>0);
    Input spell;spell.castPressed=true;g.updatePlayer(spell);CHECK(!g.projectiles.empty()&&g.tramRide.freeCast==0);
    std::istringstream invalid("TRAM 0 1 0 0 0 0 0 0 0 0 0");
    Album wrong;CHECK(!read(invalid,wrong));
    std::cout<<"PASS seven walkable stations in both realms, 21 photo subjects, clues, material tracking, travel, passives, ending, recovery\n";
}
