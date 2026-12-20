// Every combination of switches must be recoverable in a finite number of
// moves. For each shore prove that the starting position needs BOTH worlds.
void checkSong(){
    for(int d=0;d<7;d++){
        int n=tide::lamps(d);
        for(int state=0;state<=tide::goal(d);state++){
            tide::Song s;
            s.touched[d]=state;
            int budget=12;
            while(!tide::solved(s,d)){
                int move=tide::next(s,d);
                CHECK(move>=0&&move<2*n&&budget-->0);
                s.touched[d]^=tide::chord(d,move%n,move>=n);
            }
            CHECK(tide::next(s,d)<0);
        }
        for(bool realm:{true,false})for(int state=0;state<=tide::goal(d);state++){
            tide::Song s;
            for(int i=0;i<n;i++)if(state&(1<<i))s.touched[d]^=tide::chord(d,i,realm);
            CHECK(!tide::solved(s,d));
        }
    }
}
void checkCrossing(Game&g){
    CHECK(tide::quest(g).state==QuestState::Ready);
    CHECK(tide::complete(g.save.song)==7);
    const auto lit=g.save.song;
    const auto at=g.save.shards;
    for(int last=0;last<tide::bays;last++)for(int first:{0,1}){
        auto& s=g.save.song;
        s=lit;
        // Erase one chord on the shore that will be relit last.
        s.port=-1;s.reply=0;s.touched[last]^=tide::chord(last,0,bool(first));
        for(auto& known:s.marks)known&=~(1u<<last);
        CHECK(tide::complete(s)==6);
        auto seek=[&](K k,int code)->Object{
            for(auto& o:g.rooms[0].objects)if(o.kind==k&&o.id==code)return o;
            throw std::runtime_error("No port");
        };
        auto lamp=seek(K::BellShell,last*8),boat=seek(K::TideReader,last);
        auto reach=[&](Object dest){
            g.enterRoom(0,dest.x,dest.y);g.enemies.clear();wait(g,41);
            CHECK(!g.blocked(g.player.rect()));
            CHECK(g.nearObject>=0);
            auto& a=g.room().objects[g.nearObject];CHECK(a.kind==dest.kind&&a.id==dest.id);
        };
        auto tap=[&](int dir=0){
            Input e;e.interactPressed=true;e.up=dir>0;e.down=dir<0;
            g.update(frame,e);
        };
        auto reverse=[&](){
            Input q;q.shiftPressed=true;wait(g,38);
            g.update(frame,q);
        };
        g.spirit=bool(first);reach(lamp);tap();
        CHECK(s.port==last&&s.reply==0&&tide::complete(s)==7);
        CHECK((s.marks[first]&(1u<<last))&&!(s.marks[1-first]&(1u<<last)));
        auto message=g.message;
        reverse();tap();
        CHECK(g.spirit!=bool(first)&&g.message!=message&&(s.marks[1-first]&(1u<<last)));
        reverse();reach(boat);
        int before=g.save.shards;
        tap();CHECK(s.reply==first+1&&city::needsShift(g,boat));
        auto firstCall=g.message;
        tap(1);CHECK(tide::local(g)==last&&s.reply==first+1&&g.message==firstCall);
        CHECK(tide::quest(g).realm==2-first);
        reverse();CHECK(!city::needsShift(g,boat));
        tap();CHECK(s.reply==first+3&&g.save.shards==before);
        auto reply=g.message;
        CHECK(reply!=firstCall);
        Game saved;saved.continueGame();
        CHECK(saved.save.song.port==last&&saved.save.song.reply==first+3&&saved.save.song.marks==s.marks);
        reverse();tap();CHECK(s.reply==5&&g.save.shards==before+42);
        tap();CHECK(g.save.shards==before+42);
        CHECK(tide::quest(g).state==QuestState::Completed);
        for(int dir:{1,-1}){
            tap(dir);wait(g,6);
            CHECK(tide::local(g)==(dir==1?(last+1)%7:last));
            CHECK(g.player.grounded&&!g.blocked(g.player.rect()));
            CHECK(g.spirit==bool(first));
            CHECK(g.nearObject>=0&&g.room().objects[g.nearObject].kind==K::TideReader);
        }
        CHECK(g.save.shards==before+42);
    }
    g.save.shards=at;
    std::stringstream old;old<<"SHORES 127";
    for(unsigned a:lit.touched)old<<' '<<a;
    old<<" TRAM";
    tide::Song historical;
    CHECK(tide::read(old,historical)&&historical.port==0&&historical.reply==0);
    std::string tag;CHECK((old>>tag)&&tag=="TRAM");
    for(auto bad:{"SHORES2 0 0 0 0 0 0 0 0 1 5 0 0","SHORES2 0 0 0 0 0 0 0 0 -1 0 1 0"}){
        std::stringstream broken(bad);CHECK(!tide::read(broken,historical));
    }
    std::cout<<"PASS last light in each of seven ports, both calls first, saved reply, paid once, east/west sail, old shore saves\n";
}
void checkSevenShores(){
    checkSong();
    Game g;fresh(g);
    int swaps=0,steps=0;
    for(int d=0;d<7;d++){
        auto& p=g.player;
        // The test begins at the shell, above the sealed layer. From here to
        // the returning tide it issues only normal movement and action input.
        int x=d*80+18;
        p=Player{};g.spirit=false;g.enterRoom(0,x*16.f+8,80.f*16);
        g.enemies.clear();
        if(!kit::mayDig(g,x,80)){
            std::cerr<<"plug "<<d<<" blocked "<<int(g.room().at(x,80))<<" "<<int(g.room().at(x,79))<<" player "<<p.x<<","<<p.y<<"\n";
            for(auto a:g.room().supports)if(std::abs(a.x-x)<=1)std::cerr<<"support "<<a.x<<" foot "<<a.foot<<"\n";
        }
        CHECK(!g.blocked(p.rect())&&kit::mayDig(g,x,80));
        Input mine;mine.down=mine.harvest=true;
        for(int j=0;j<44&&g.room().at(x,80)==T::Stone;j++)g.update(frame,mine);
        for(int u=x-1;u<=x+1;u++)CHECK(g.room().at(u,80)==T::Air);
        wait(g,120);
        CHECK(tide::local(g)==d&&p.grounded);
        CHECK(g.save.song.seen&(1u<<d));
        CHECK(p.body==Body::Vessel);
        Input tap;tap.interactPressed=true;
        Input shift;shift.shiftPressed=true;
        Input rise;rise.up=true;
        for(int i=0;i<240&&p.y>1250;i++)g.update(frame,rise);
        CHECK(p.y<1280);wait(g,150);
        CHECK(tide::local(g)==d);
        auto find=[&](K kind,int code)->const Object&{
            for(const auto& o:g.room().objects)if(o.kind==kind&&o.id==code)return o;
            throw std::runtime_error("shore post absent");
        };
        auto walk=[&](const Object& dest){
            int stall=0;
            for(int j=0;j<1800;j++){
                float dx=dest.x-p.x;
                if(std::abs(dx)<=4&&std::abs(dest.y-p.y)<6&&p.grounded&&
                    g.nearObject>=0&& &g.room().objects[g.nearObject]==&dest){
                    wait(g,7);return;
                }
                Input move;
                float stop=p.vx*std::abs(p.vx)/1460.f;
                move.right=dx>std::max(1.f,stop);move.left=dx<std::min(-1.f,stop);
                stall=std::abs(p.vx)<1&&std::abs(dx)>4?stall+1:0;
                if(stall>=3&&g.worldCooldown<=0&&g.canShift()){move.shiftPressed=true;++swaps;}
                if(stall>47){move.jump=true;move.jumpPressed=stall==50;}
                g.update(frame,move);
            }
            std::cerr<<"route failed in shore "<<d<<" at "<<p.x<<","<<p.y<<" -> "<<dest.x<<","<<dest.y<<" spirit="<<g.spirit<<"\n";
            CHECK(false);
        };
        walk(find(K::TideReader,d));
        g.update(frame,tap);CHECK(g.messageTime>0);
        int n=tide::lamps(d);
        for(int i=0;!tide::solved(g.save.song,d);i++){
            CHECK(i<n*2);
            int m=tide::next(g.save.song,d);
            auto& target=find(K::BellShell,d*8+m%n);
            walk(target);
            if((m>=n)!=g.spirit){
                wait(g,40);CHECK(g.canShift());g.update(frame,shift);
                CHECK(g.spirit==(m>=n));++swaps;
            }
            int before=tide::lights(g.save.song,d);
            g.update(frame,tap);++steps;
            CHECK((before^tide::lights(g.save.song,d))==tide::chord(d,m%n,g.spirit));
        }
        CHECK(tide::complete(g.save.song)==d+1);
        int coins=g.save.shards;
        g.update(frame,tap);CHECK(coins==g.save.shards);
        walk(find(K::Upwelling,d));g.update(frame,tap);wait(g,5);
        CHECK(p.grounded&&p.y==448.f&&int(p.x/1280)==d&&!g.blocked(p.rect()));
    }
    checkCrossing(g);
    CHECK(tide::quest(g).state==QuestState::Completed);
    CHECK(g.save.bag.stock[kit::Jade]>=14);
    g.writeSave();
    Game restored;restored.continueGame();
    CHECK(tide::complete(restored.save.song)==7);
    for(int d=0;d<7;d++)CHECK(restored.room().at(18+d*80,80)==T::Air);
    restored.spirit=true;Input leap;leap.dashPressed=leap.up=true;
    wait(restored,6,leap);CHECK(restored.player.y<420);
    std::cout<<"PASS seven shores, both-realm puzzles, well climb, mine and walk "<<steps<<" chords, "<<swaps<<" shifts, return and save\n";
}
