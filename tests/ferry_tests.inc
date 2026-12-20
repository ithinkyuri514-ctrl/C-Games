// The helm below never writes to a Journey. It finds a path in the fish's
// collision grid, then actually swims it a key at a time, including inertia.
struct Helmsman {
    Game& game;
    const ferry::Journey& a;
    int frames=0,notes=0,wards=0,swaps=0,throws=0;
    explicit Helmsman(Game& g):game(g),a(g.investigation.trip){}
    [[noreturn]]void lost(std::string msg)const{
        auto& z=a.enemies[0];
        std::cerr<<"Ferry "<<a.id<<" t="<<a.time<<" boat "<<a.boat.x<<","<<a.boat.y
            <<" fish "<<a.fish.x<<","<<a.fish.y<<" plate "<<a.patience<<" p="<<a.port
            <<" mode="<<int(a.mode)<<" world "<<a.ghost<<" lit "<<a.lit<<" hp "<<a.hp
            <<" enemy="<<z.hp<<" "<<z.x<<","<<z.y<<"\n";
        throw std::runtime_error(msg);
    }
    void step(Input i={}){
        bool returning=a.rebound!=0;
        game.update(tick,i);
        frames++;throws+=i.attackPressed;swaps+=i.shiftPressed;
        if(!returning&&a.rebound)wards++;
        if(a.mode==ferry::Mode::Debris)lost("Wreck");
        if(a.mode==ferry::Mode::Fold){
            CHECK(game.save.bell.river.seen(a.id));
            ++notes;
            if(a.id==ferry::reaches-1){
                edge(game,&Input::shiftPressed);CHECK(a.turned&&a.mode==ferry::Mode::Fold);
            }
            enter(game);
        }
    }
    void bank(bool dark){
        if(a.ghost!=dark){Input i;i.shiftPressed=true;step(i);}
    }
    void combat(){
        for(int k=0;k<2200;k++){
            int live=0,lit=0;
            for(auto& e:a.enemies)if(e.live()){live++;lit+=e.ghost==a.ghost;}
            if(!live)return;
            Input i;
            if(!lit)i.shiftPressed=true;
            i.attack=true;
            for(auto& q:a.bolts)if(q.life>0&&q.kind<3&&(q.side&(a.ghost?2:1))&&
                std::hypot(q.x-a.hand().x,q.y-a.hand().y+6)<39&&a.reset<=0)i.castPressed=true;
            if(a.enemies[0].kind==ferry::Foe::Kite&&a.enemies[0].action>.42f&&
               a.enemies[0].action<.61f&&a.reset<=0)i.castPressed=true;
            step(i);
        }
        lost("No target");
    }
    void steer(float end){
        bank(false);
        for(int j=0;j<520;j++){
            auto& q=a.boat;
            float gap=end-q.x;
            if(std::abs(gap)<5&&std::abs(q.vx)<9&&q.y>=ferry::sea-1){
                for(int k=0;k<22;k++)step();
                if(std::abs(end-a.boat.x)<7)return;
            }
            float error=gap-q.vx*std::abs(q.vx)/1360;
            Input i;i.right=error>1.5f;i.left=error< -1.5f;
            for(int z:ferry::reach(a.id).reefs)if(z&&(z-q.x)*gap>0&&
                   std::abs(z-q.x)<35&&std::abs(q.vx)>46)i.jumpPressed=true;
            step(i);
        }
        lost("No anchorage "+std::to_string(end));
    }
    void swim(ferry::Point to){
        bank(true);
        constexpr int s=3,w=160,h=90,size=w*h;
        auto id=[=](float x,float y){return int(std::round(x/s))+w*int(std::round(y/s));};
        std::vector<int> way(size,-1),queue;
        int end=id(float(to.x),float(to.y));
        way[end]=end;queue.push_back(end);
        for(size_t k=0;k<queue.size();k++){
            int j=queue[k],x=j%w,y=j/w;
            for(int dx:{0,1,-1})for(int dy:{0,1,-1}){
                int u=x+dx,v=y+dy;
                if(u*s<15||v*s<42||u*s>456||v*s>215)continue;
                int z=u+v*w;
                if(way[z]!=-1)continue;
                bool free=true;
                for(int ox:{-3,3})for(int oy:{-3,3})
                    free&=!ferry::occupied(a,float(u*s+ox),float(v*s+oy));
                if(free){way[z]=j;queue.push_back(z);}
            }
        }
        for(int j=0;j<750;j++){
            auto& f=a.fish;
            if(std::hypot(f.x-to.x,f.y-to.y)<4){
                for(int t=0;t<10;t++)step();
                if(std::hypot(f.x-to.x,f.y-to.y)<7)return;
            }
            int start=id(f.x,f.y);
            if(way[start]==-1){
                float best=100;
                for(auto z:queue){
                    float len=std::hypot(f.x-z%w*s,f.y-z/w*s);
                    if(len<best){best=len;start=z;}
                }
                if(best>14)lost("Swim route to "+std::to_string(to.x)+","+std::to_string(to.y));
            }
            for(int k=0;k<5;k++)start=way[start];
            float dx=start%w*s-f.x-f.vx*std::abs(f.vx)/2240;
            float dy=start/w*s-f.y-f.vy*std::abs(f.vy)/2240;
            Input i;i.right=dx>1;i.left=dx< -1;i.down=dy>1;i.up=dy< -1;
            step(i);
        }
        lost("Swim loop to "+std::to_string(to.x)+","+std::to_string(to.y));
    }
    void through(){
        int prev=a.id;
        bank(false);
        for(int j=0;j<640;j++){
            if(a.id!=prev||a.mode==ferry::Mode::Land)return;
            Input i;i.right=true;
            for(int rock:ferry::reach(a.id).reefs)
                if(rock>a.boat.x&&rock-a.boat.x<39&&a.boat.vx>44)i.jumpPressed=true;
            step(i);
        }
        lost("Could not sail on");
    }
    void chamber(){
        using namespace ferry;
        auto& c=reach(a.id);
        int prev=a.id;
        combat();
        if(c.weight){
            steer(float(c.weight));
            if(!onScale(a)||a.patience<.8f)lost("Pressure plate");
        }else if(c.key==Key::Thread)steer(115);
        swim(c.paper);
        CHECK(game.save.bell.river.seen(a.id));
        if(c.key==Key::Nest)swim(c.locks[0]);
        if(c.key==Key::Chord){
            for(int j=0;j<c.count();j++){
                swim(c.locks[j]);
                Input i;i.attackPressed=true;step(i);
                if(a.lit!=j+1)lost("Tone");
            }
        }
        if(c.key==Key::Thread){
            auto p=c.locks[c.count()-1];
            int x=p.x+19;
            int y=int(p.y+19.f*(p.y-sea+15)/(p.x-a.boat.x));
            swim({x,y});
            for(int k=0;k<46;k++)step();
        }
        if(!ferry::open(a))lost("Closed arch");
        through();
        CHECK(game.save.bell.river.done(prev));
    }
};
void underWay(){
    Game g;g.newGame();
    Helmsman pilot(g);auto& b=g.save.bell.river;
    for(int run=0;run<3;run++){
        g.spirit=false;g.enterRoom(0,float(ferry::gateX(run)),ferry::inletY);
        for(int i=0;i<7;i++)g.update(tick,{});
        if(g.nearObject<0||g.room().objects[g.nearObject].kind!=ObjectKind::Ferry){
            std::cerr<<"Landing "<<run<<" x="<<g.player.x<<" y="<<g.player.y<<" target "<<g.nearObject<<"\n";
            CHECK(false);
        }
        auto& o=g.room().objects[g.nearObject];g.spirit=true;
        CHECK(city::invisible(g,o));g.spirit=false;
        CHECK(!g.blocked(g.player.rect())&&g.player.grounded);enter(g);
        auto& a=g.investigation.trip;
        CHECK(g.investigation.page==bell::Page::Ferry&&a.run()==run);
        for(int k=0;k<7;k++){
            CHECK(a.slot()==k);
            if(k==2){
                g.continueGame();
                CHECK(g.investigation.page==bell::Page::Ferry&&a.id==run*7+k);
                CHECK(b.aboard==a.id+1);
                click(g,577,22);CHECK(a.mode==ferry::Mode::Chart);
                click(g,89,125);CHECK(a.id==run*7);
                int once=g.save.shards;
                pilot.through();CHECK(g.save.shards==once);
                edge(g,&Input::mapPressed);move(g);enter(g);
                CHECK(a.slot()==k);
            }
            pilot.chamber();
        }
        CHECK(a.mode==ferry::Mode::Land&&b.stars()==run+1);
        enter(g);
        CHECK(!b.aboard&&g.investigation.page==bell::Page::None);
        CHECK(g.player.x==ferry::outX(run)&&!g.blocked(g.player.rect()));
        for(int j=0;j<7;j++)g.update(tick,{});
        CHECK(g.player.grounded&&std::abs(g.player.y-ferry::inletY)<3);
        g.spirit=true;g.fishRest=0;g.player.hp=20;
        Projectile p;p.x=g.player.x+40;p.y=g.player.y-14;p.plane=1;p.vx=-120;p.life=1;p.hostile=true;
        g.projectiles={p};ferry::change(g);
        CHECK(!g.projectiles[0].hostile&&g.fishRest>0);
        CHECK((run==0&&g.projectiles[0].life==0)||(run>0&&g.projectiles[0].vx>0));
        CHECK((run==2&&g.player.hp==25)||(run!=2&&g.player.hp==20));
        g.continueGame();CHECK(!b.aboard&&b.stars()==run+1);
    }
    CHECK(b.found==(1<<21)-1&&pilot.notes==21&&pilot.swaps>=42&&pilot.wards>0);
    harbor::play(g,harbor::Pier,true);
    auto& film=g.investigation;
    film.scene=16;
    for(int j=1;j<=6;j++){
        enter(g);
        CHECK(film.scene==16&&film.film.watch==j);
        CHECK(!harbor::line(g).empty());
        if(j==4){
            g.language=Language::English;CHECK(harbor::line(g).find("lap")!=std::string::npos);
            edge(g,&Input::leftPressed);CHECK(film.film.watch==3);
            g.language=Language::Chinese;edge(g,&Input::rightPressed);CHECK(film.film.watch==4);
        }
    }
    for(int i=0;i<300;i++)g.update(tick,{});
    CHECK(film.scene==17&&film.film.watch==0);
    for(auto sample:{"UNDERWAY -1 0 0 0 0 0 0 0","UNDERWAY 22 0 7 7 7 0 0 0",
        "UNDERWAY 0 8 0 0 0 0 0 0","UNDERWAY 0 0 0 0 0 1 0 0","UNDERWAY 0 0 0 7 0 0 0 0",
        "UNDERWAY 0 0 0 0 0 0 0 0 SURPLUS"}){
        std::istringstream f(sample);ferry::Record log;CHECK(!ferry::read(f,log));
    }
    std::cout<<"PASS 21 dual-position locks, 21 notes, 9 guardian phases, "<<pilot.frames
        <<" live frames, "<<pilot.swaps<<" shifts, "<<pilot.wards<<" returns, saves and three physical shortcuts\n";
}
