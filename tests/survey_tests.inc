void checkNavigation(){
    Game g;fresh(g);
    Input key;key.inventoryPressed=true;g.update(frame,key);
    click(g,72,72);g.kit.selection=kit::Crystal;
    Input pin;pin.harvestPressed=true;g.update(frame,pin);
    CHECK(g.kit.pin==kit::Crystal&&g.kit.pinSide==2&&g.kit.pinX>=0);
    int px=g.kit.pinX;
    g.update(frame,key);
    Input map;map.mapPressed=true;g.update(frame,map);
    CHECK(!g.kit.open&&g.mode==Mode::Map&&g.zoom<0);
    Input shift;shift.shiftPressed=true;g.update(frame,shift);
    CHECK(!g.spirit&&g.atlasSpirit);
    click(g,76,120);CHECK(g.zoom==0);
    click(g,442,56);CHECK(!g.atlasSpirit);
    g.update(frame,map);CHECK(g.mode==Mode::Playing&&g.kit.pinX==px);
    g.update(frame,key);click(g,190,72);
    int need=kit::shortage(g,0);CHECK(need>=0);
    g.update(frame,pin);
    CHECK(need==g.kit.pin);
    g.update(frame,pin);CHECK(g.kit.pin==-1);
    g.update(frame,key);
    city::enter(g,0,0);
    city::open(g,city::Panel::Atlas,0);
    CHECK(!g.atlasSpirit);
    click(g,415,42);CHECK(g.atlasSpirit&&!g.spirit);
    g.update(frame,shift);CHECK(!g.atlasSpirit&&!g.spirit);
    g.update(frame,map);CHECK(g.route.panel==city::Panel::None);
    city::leave(g);
    // Hovering over the inventory must not arm a click after it closes.
    g.enterRoom(0,308,400);g.enemies.clear();
    wait(g,10);
    auto it=std::find_if(g.kit.flora.begin(),g.kit.flora.end(),[](auto n){return n.col==19&&n.row<34;});
    CHECK(it!=g.kit.flora.end());
    auto point=[&](float x,float y,bool edge){
        Input a;a.mouseX=int((x-g.cameraX)/1.5f);a.mouseY=int((y-g.cameraY)/1.5f);
        a.mouseHeld=true;a.mousePressed=edge;g.update(frame,a);
    };
    for(int i=0;i<25;i++)point(float(it->x),float(it->y)-5,false);
    CHECK(!it->gone);
    for(int i=0;i<25;i++)point(float(it->x),float(it->y)-5,i==0);
    CHECK(it->gone&&g.player.attackCd==0&&g.save.bag.stock[kit::Timber]>=4);
    wait(g,3);
    // Walk the vertical centre without using the branch-jump route.
    int climbs=0;
    for(int d=0;d<7;d++)for(int j=0;j<4;j++){
        const auto a=roots::get(d,j);
        g.player=Player{};g.enterRoom(0,float(a.x()),float(a.bed*16));g.enemies.clear();
        g.player.facing=(j%2)?-1:1;
        Input up;up.up=true;
        wait(g,195,up);wait(g,42);
        if(g.player.y>a.lip*16+1)
            std::cerr<<"climb failed at "<<d<<" / "<<j<<" pos "<<g.player.x<<","<<g.player.y<<" vs "<<a.lip*16<<"\n";
        CHECK(g.player.y<=a.lip*16+1&&!g.blocked(g.player.rect()));++climbs;
    }
    std::cout<<"PASS both map previews, zoom, ingredient tracking, mouse harvest and "<<climbs<<" climbable landmarks\n";
}

void checkVeins(){
    Game g;fresh(g,121);
    auto& m=g.rooms[0];
    for(int y=23;y<77;y++)for(int x=4;x<145;x++){
        if(!kit::mayDig(g,x,y)||kit::mineral(g,x,y)<0||m.at(x-1,y)!=T::Air||m.at(x-1,y-1)!=T::Air)continue;
        int a=kit::mineral(g,x,y);
        g.spirit=true;int b=kit::mineral(g,x,y);
        CHECK(a!=b&&b>=0);
        g.player.x=x*16-8;g.player.y=y*16+13;
        if(g.blocked(g.player.rect())){g.spirit=false;continue;}
        CHECK(kit::remove(g,x,y));
        CHECK(kit::mineral(g,x,y)<0&&g.save.bag.stock[b]==1&&g.save.bag.stock[a]==0);
        g.spirit=false;CHECK(!kit::remove(g,x,y)&&g.save.bag.stock[a]==0);
        g.writeSave();Game back;back.continueGame();
        CHECK(back.room().at(x,y)==T::Air&&back.save.bag.stock[b]==1);
        for(int d=0;d<7;d++){
            back.save.song.seen|=1<<d;
            back.save.song.touched[d]=tide::goal(d)^tide::lights(back.save.song,d);
        }
        Game both;fresh(both,121);both.player=g.player;both.save.song=back.save.song;
        CHECK(kit::remove(both,x,y));
        CHECK(both.save.bag.stock[a]==1&&both.save.bag.stock[b]==1);
        std::cout<<"PASS shared-vein depletion, persistence and seven-shore double yield\n";
        return;
    }
    CHECK(false);
}
void checkMeetings(){
    Game g;fresh(g);
    Input map,show,shift,enter,down,escape,book;
    map.mapPressed=show.harvestPressed=shift.shiftPressed=enter.enterPressed=true;
    down.downPressed=escape.escPressed=book.inventoryPressed=true;
    CHECK(veil::meetings(g,1,true).empty());
    Input look,turn;
    look.attackPressed=true;turn.rightPressed=true;
    g.update(frame,map);g.update(frame,look);
    CHECK(g.mode==Mode::Map&&g.mapPortrait&&g.zoom==0&&!g.atlasSpirit);
    auto here=veil::knownContacts(g,false);
    CHECK(!here.empty()&&here.size()<10);
    for(auto& spot:here)CHECK(spot.region==0&&spot.spot.room==0);
    g.update(frame,turn);wait(g,35);
    CHECK(veil::contactIndex(g,here)==1);
    g.update(frame,shift);wait(g,40);
    CHECK(!g.spirit&&g.atlasSpirit&&veil::contactIndex(g,here)==1);
    g.update(frame,enter);
    CHECK(g.destination.same(veil::knownContacts(g,true)[1].spot));
    click(g,467,300);CHECK(g.destination.id==-1);
    click(g,587,41);CHECK(!g.mapPortrait&&g.mode==Mode::Map&&g.showMeetings);
    click(g,517,332);CHECK(g.mapPortrait&&g.atlasSpirit);
    click(g,379,298);CHECK(!g.atlasSpirit);
    click(g,302,298);CHECK(veil::contactIndex(g,here)==int(2%here.size()));
    click(g,261,298);CHECK(veil::contactIndex(g,here)==1);
    g.update(frame,escape);CHECK(!g.mapPortrait&&g.mode==Mode::Map);
    g.update(frame,map);CHECK(g.mode==Mode::Playing&&g.save.funerals.heard==0);
    CHECK(!g.spirit&&g.save.funerals.relayed==0);
    g.save.visited[1]=true;
    CHECK(veil::meetings(g,1,true).size()==1);
    g.save.visited.fill(true);
    std::set<int> ids;
    for(int zone=0;zone<7;zone++){
        auto a=veil::meetings(g,zone,false),b=veil::meetings(g,zone,true);
        CHECK(a.size()==b.size()&&a.size()<=3);
        for(size_t k=0;k<a.size();k++){
            CHECK(a[k].id==b[k].id&&a[k].name(g)!=b[k].name(g)&&!a[k].same(b[k]));
            CHECK(a[k].x==b[k].x&&a[k].y==b[k].y&&a[k].viaX==b[k].viaX);
            CHECK(int(a[k].viaX/1280)==zone);
            CHECK(ids.insert(a[k].id).second);
            for(auto& card:{a[k],b[k]}){
                auto& room=g.rooms[card.room];
                auto it=std::find_if(room.objects.begin(),room.objects.end(),[&](auto& obj){
                    return obj.x==card.x&&obj.y==card.y&&
                        obj.kind==(card.trader()?(card.spirit?K::OldMarket:K::Merchant):K::Npc);
                });
                CHECK(it!=room.objects.end());
                if(!card.trader())CHECK(card.name(g)==veil::occupant(g,it->id,card.spirit));
            }
        }
    }
    CHECK(ids.size()==10);
    g.update(frame,map);g.update(frame,look);
    auto tour=veil::knownContacts(g,false);
    CHECK(tour.size()==10);
    for(int k=0;k<10;k++){
        CHECK(g.mapPortrait&&veil::contactIndex(g,tour)==k);
        for(int side:{0,1}){
            auto card=veil::knownContacts(g,side==1)[k].spot;
            CHECK(g.atlasSpirit==card.spirit);
            for(auto language:{Language::Chinese,Language::English}){
                g.language=language;
                auto entry=veil::describe(g,card);
                CHECK(!entry.memory.empty()&&!entry.title.empty()&&!entry.action.empty()&&!entry.progress.empty());
            }
            g.update(frame,shift);
        }
        g.update(frame,turn);
    }
    CHECK(veil::contactIndex(g,tour)==0);
    g.update(frame,map);
    CHECK(g.mode==Mode::Playing&&!g.mapPortrait&&g.save.funerals.heard==0&&g.save.funerals.relayed==0);
    CHECK(!g.spirit&&g.destination.id==-1);
    std::cout<<"PASS portrait book, 10 visited addresses in both planes and languages, single-step input and pinning\n";
    g.save.trackedQuest=1;g.writeSave();
    g.update(frame,map);g.update(frame,show);g.update(frame,down);
    CHECK(g.showMeetings&&g.zoom==0&&g.mapRow==1);
    click(g,231,290);CHECK(g.zoom==1&&g.mapRow==0);
    click(g,86,297);CHECK(g.zoom==0);
    g.update(frame,down);
    g.update(frame,shift);g.update(frame,enter);
    CHECK(!g.spirit&&g.destination.spirit&&g.destination.id==0);
    auto old=g.destination;
    click(g,378,192);CHECK(g.destination.id==-1);
    click(g,378,192);CHECK(g.destination.same(old));
    g.update(frame,map);
    CHECK(g.mode==Mode::Playing&&g.save.trackedQuest==1&&g.save.funerals.heard==0);
    g.enterRoom(0,old.x,old.y);
    CHECK(veil::bearing(g).back()=='Q');
    g.spirit=true;CHECK(veil::bearing(g).back()=='E');
    for(int i=0;i<int(g.room().objects.size());i++){
        auto& o=g.room().objects[i];
        if(o.kind==K::Npc&&o.id==0)g.nearObject=i;
    }
    g.interact();CHECK(g.mode==Mode::Dialogue&&g.npcId==8&&g.destination.id==-1);
    g.update(frame,escape);
    g.enterRoom(11,176,448);g.update(frame,map);click(g,247,56);
    CHECK(g.showMeetings&&g.zoom==4);
    click(g,390,242);CHECK(g.destination.room==11&&g.destination.id==7);
    g.update(frame,map);g.enterRoom(0,128,448);
    CHECK(veil::bearing(g).back()=='>');
    g.continueGame();CHECK(g.destination.id==-1&&g.save.trackedQuest==1);
    // Clicking or pressing Enter on locked equipment directs to the right
    // recipe, without crafting, changing the equipped item or consuming stock.
    fresh(g);g.mode=Mode::Forge;g.save.bag.stock.fill(80);
    int made=0;
    for(auto group:{G::Flesh,G::Spirit,G::Arms}){
        g.forgeTab=group==G::Flesh?0:group==G::Spirit?1:3;
        for(int i=1;i<kit::slots(group);i++){
            int index=kit::recipeFor(group,i);
            g.selected=i;
            if(i%2==0)click(g,87+i/7*135,125+i%7*23);else g.update(frame,enter);
            if(index<0){
                CHECK(!g.kit.open&&g.kit.note==kit::source(g,group,i));
                continue;
            }
            CHECK(g.kit.open&&g.kit.forge&&g.kit.tab==G::Workshop&&g.kit.selection==index);
            CHECK(!kit::owns(g,group,i));
            auto& rec=kit::book()[index];CHECK(rec.group==group&&rec.result==i);
            g.update(frame,escape);
            g.update(frame,book);CHECK(g.kit.open&&g.kit.selection==index);
            g.update(frame,book);CHECK(!g.kit.open&&g.mode==Mode::Forge);
            made++;
        }
    }
    CHECK(made==16);
    for(int n:g.save.bag.stock)CHECK(n==80);
    std::cout<<"PASS 10 paired atlas contacts, two explored side routes, pins and 16 direct workshop recipes\n";
}
