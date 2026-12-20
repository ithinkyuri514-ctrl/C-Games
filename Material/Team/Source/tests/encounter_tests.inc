// Flat, empty lane for repeatable spacing. The test controls only the
// starting state, then sends the same input edges as the game.
Enemy dummy(float x=526,int kind=0){
    Enemy e;e.x=e.homeX=x;e.y=e.homeY=352;e.hp=e.maxHp=1000;e.kind=kind;
    e.id=167;e.facing=-1;e.grounded=true;e.attackCd=99;return e;
}
void practice(Game& g){
    auto& r=g.rooms[0];
    r.buildings.clear();r.objects.clear();r.districts.clear();
    r.w=84;r.h=45;r.tiles.assign(r.w*r.h,T::Air);
    std::fill(r.tiles.begin()+22*r.w,r.tiles.end(),T::Stone);
    g.roomId=0;g.player=Player{};g.player.x=500;g.player.y=352;g.player.grounded=true;
    g.kit=kit::State{};g.enemies.clear();g.projectiles.clear();g.spirit=false;g.mode=Mode::Playing;
    g.dt=frame;g.attackBuffer=g.worldCooldown=g.jumpBuffer=0;g.time=0;
}
void checkRites(){
    Game g;fresh(g);
    std::set<std::string> styles;
    for(int n=0;n<wild::rulers;n++){
        practice(g);g.enemies.push_back(dummy(635,10+n));
        auto& e=g.enemies.front();e.rite.delay=0;
        g.update(frame,{});
        CHECK(e.rite.active&&e.rite.spirit);
        auto line=wild::pattern(e);CHECK(line.size>=3&&line.size<=16);
        std::ostringstream key;
        for(int k=0;k<line.size;k++){
            const auto& a=line.attacks[k];
            CHECK(!a.live(.1f)&&a.live(a.start)&&a.visible(a.start-.9f)&&!a.live(a.start+a.duration));
            CHECK(line.touches(k,a.x,a.y,0)&&line.touches(k,a.x2,a.y2,0));
            CHECK(!line.touches(k,a.x+490,a.y-515,4));
            key<<a.x<<a.y<<a.start<<a.radius<<a.x2<<a.y2;
        }
        CHECK(styles.insert(key.str()).second);
        // The unshifted attack cannot interrupt. Shifting alone also leaves
        // the seal live. One strike in the other realm breaks every lane.
        Input hit;hit.attackPressed=true;g.update(frame,hit);CHECK(e.rite.active);
        Input shift;shift.shiftPressed=true;g.update(frame,shift);
        CHECK(g.spirit&&e.rite.active);
        g.update(frame,hit);
        CHECK(!e.rite.active&&e.bound>1&&e.hp<e.maxHp&&g.save.intercepted==n+1);
        practice(g);g.enemies.push_back(dummy(635,10+n));
        auto& striker=g.enemies.front();striker.rite.delay=0;
        wild::ritual(g,striker,{});
        auto a=wild::pattern(striker).attacks[0];
        g.player.x=.5f*(a.x+a.x2);g.player.y=.5f*(a.y+a.y2)+10;
        striker.rite.elapsed=a.start-2*frame;wild::ritual(g,striker,{});
        CHECK(g.player.hp==100);
        wild::ritual(g,striker,{});wild::ritual(g,striker,{});
        CHECK(g.player.hp<100);
        for(int i=0;i<250&&striker.rite.active;i++)wild::ritual(g,striker,{});
        CHECK(!striker.rite.active&&striker.phase==3&&striker.timer>.7f);
    }
    g.writeSave();Game restored;CHECK(restored.save.intercepted==wild::rulers);
    std::cout<<"PASS all "<<wild::rulers<<" distinct seal patterns, wind-ups, damage windows, shift and sever, recovery\n";
}
void checkCreatures(){
    using namespace wild;
    Game g;fresh(g);
    for(int k=0;k<species;k++){
        practice(g);g.enemies.push_back(dummy(580));
        auto& e=g.enemies.front();e.breed=k;e.attackCd=0;
        bool committed=false;
        behave(g,e,1);CHECK(e.phase==1&&e.telegraph>=.6f&&e.aimX==500);
        for(int n=0;n<193&&e.phase!=3;n++){
            g.time+=frame;behave(g,e,1);committed|=e.phase==2;
        }
        CHECK(committed&&e.phase==3&&e.attackCd>1);
        int counts[]={3,2,3,2,0,3,1,2,0,0,3,2,1,2,2,4};
        CHECK(int(g.projectiles.size())==counts[k]);
        if(k==Shell||k==Hart||k==Banner||k==Ray||k==Fox)CHECK(e.x<530||g.player.hp<100);
        if(k==Leech)CHECK(g.projectiles[0].special==3);
        if(k==Usurer)CHECK(g.projectiles[0].special==5);
        if(k==Bloom)CHECK(g.projectiles[0].special==4);
        if(k==Puppet)CHECK(g.projectiles[0].y==338);
    }
    for(int k:{Sexton,Puppet,Fox}){
        practice(g);g.enemies={dummy(580),dummy(590)};
        g.enemies.back().hp=3;
        auto& e=g.enemies.front();e.breed=k;e.attackCd=0;
        behave(g,e,1);g.spirit=true;
        for(int i=0;i<120&&e.phase==1;i++)behave(g,e,1);
        if(k==Sexton)CHECK(g.enemies.back().hp==20&&g.projectiles.empty());
        if(k==Puppet)CHECK(g.projectiles[0].y==284);
        if(k==Fox)CHECK(std::abs(e.x-580)<1);
    }
    practice(g);
    for(int i=0;i<entries;i++){
        Enemy e=dummy(550,i<9?i:i<ordinary?0:10+i-ordinary);
        if(i>=9&&i<ordinary)e.breed=i-9;
        CHECK(index(e)==i);
        int material=notes(i).drop;
        CHECK(material>=0&&material<kit::Count);
        int quantity=g.save.bag.stock[material];
        sight(g,e);CHECK(g.save.sighted&(uint64_t(1)<<i));
        trophy(g,e);CHECK(g.save.vanquished&(uint64_t(1)<<i));
        if(i<ordinary)CHECK(g.save.bag.stock[material]>quantity);
    }
    g.writeSave();Game saved;CHECK(saved.save.sighted==((uint64_t(1)<<entries)-1));
    CHECK(saved.save.sighted==saved.save.vanquished);
    Input field;field.fieldPressed=true;g.update(frame,field);CHECK(g.logbook.open);
    wait(g,20);click(g,56,80);CHECK(g.logbook.selected==0);
    click(g,80,305);CHECK(g.logbook.selected==entries-1);
    click(g,583,47);CHECK(!g.logbook.open);
    std::cout<<"PASS "<<species<<" breeds, healing, blink and mirror counters, "<<entries<<" entries, samples, navigation and save\n";
}
void checkLoadouts(){
    Game g;fresh(g);
    Input strike;strike.attackPressed=true;
    Input cast;cast.castPressed=true;
    for(int k=0;k<kit::weaponCount;k++){
        practice(g);
        g.player.weapon=Weapon(k);
        float x=k==9?574:k==7||k==13?603:526;
        g.enemies={dummy(x),dummy(588)};
        g.updatePlayer(strike);
        CHECK(g.player.attackCd>0);
        if(k==8)CHECK(g.projectiles.size()==5&&g.player.vx<0);
        if(k==10){
            CHECK(g.kit.shell>.3f);g.damagePlayer(30,550);
            CHECK(g.player.hp==100&&g.kit.retort>0&&g.enemies[0].hp<935);
        }
        if(k==7||k==13)g.enemies.resize(1);
        for(int j=0;j<60;j++){kit::updateEffects(g);g.updateProjectiles();}
        CHECK(g.enemies[0].hp<1000);
        if(k==7)CHECK(g.kit.diskHits.at(0)==3);
        if(k==9)CHECK(g.enemies[0].hp<960);
        if(k==11)CHECK(g.enemies[1].hp<1000&&g.enemies[0].status==2);
        if(k==13)CHECK(g.enemies[0].x<=535);
    }
    for(int n=0;n<kit::soulCount;n++){
        practice(g);g.enemies={dummy(n==8?591:536)};
        g.player.hp=52;g.player.soul=Soul(n);g.updatePlayer(cast);
        CHECK(g.player.castCd>0&&g.player.energy<100);
        if(n==6)CHECK(g.player.hp==71);
        if(n==7)CHECK(g.enemies[0].bound>2);
        if(n==8)CHECK(g.projectiles.size()==3);
        if(n==9){
            CHECK(g.kit.ward>1);
            g.projectiles.push_back({519,340,-170,0,1,1,11,true,4});
            g.updateProjectiles();
            CHECK(!g.projectiles.empty()&&!g.projectiles.front().hostile&&g.projectiles.front().vx>0);
        }
        for(int j=0;j<168;j++)g.updateProjectiles();
        CHECK(g.enemies[0].hp<1000);
    }
    practice(g);g.enemies={dummy(540)};
    auto& p=g.player;
    p.body=Body::Basalt;kit::landed(g,false,381);CHECK(g.kit.stompCd>0&&g.enemies[0].hp<980);
    g.damagePlayer(20,600);CHECK(p.hp>84&&p.hp<86);
    p.invuln=0;p.body=Body::Rowan;g.damagePlayer(11,556);
    CHECK(g.enemies[0].status==4);
    Input fly;fly.jump=true;
    p.grounded=false;p.body=Body::Drake;kit::mobile(g,fly);
    CHECK(p.vy<0&&p.energy<100&&g.kit.wings>0);
    p.body=Body::Lynx;p.x=506;p.y=340;p.vy=30;
    g.rooms[0].tiles[20*g.room().w+32]=T::Stone;
    Input grip;grip.up=true;kit::mobile(g,grip);CHECK(p.vy==-115);
    grip.jumpPressed=true;kit::mobile(g,grip);CHECK(p.vx<0&&p.vy<-270);
    practice(g);
    auto& store=g.save.bag.stock;
    store.fill(2);CHECK(!kit::use(g,kit::Tea)&&store[kit::Tea]==2);
    p.hp=40;p.energy=31;p.flasks=1;
    CHECK(kit::use(g,kit::Tea)&&p.hp==80);
    CHECK(kit::use(g,kit::Ether)&&p.energy==86);
    CHECK(kit::use(g,kit::Bread)&&p.flasks==2&&p.hp==100);
    for(int id:{kit::Salve,kit::Wind,kit::MirrorOil,kit::Torch}){
        CHECK(kit::use(g,id)&&!kit::use(g,id)&&store[id]==1);
    }
    CHECK(g.kit.armor>49&&g.kit.speed>44&&g.kit.venom>39&&g.kit.lamp>89);
    CHECK(kit::use(g,kit::Bomb));g.enemies={dummy(603),dummy(638)};
    for(int j=0;j<100;j++)g.updateProjectiles();
    CHECK(g.enemies[0].hp<950&&g.enemies[1].hp<950);
    g.rooms=makeWorld();g.enterRoom(0,620,260);CHECK(kit::use(g,kit::Salt));
    CHECK(std::abs(g.player.x-g.save.checkpointX)<2&&!g.spirit);
    std::cout<<"PASS 14 weapons, 10 soul effects, grappling, wall kick, stomp, return strike, flight, consumables and recall\n";
}
