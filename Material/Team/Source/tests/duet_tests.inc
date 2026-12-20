// From either chime, with the original body, play the two notes across
// worlds. Then fall the entire well and return using only in-world controls.
void duetJourney(){
    int problems=0,falls=0;
    for(bool other:{false,true}){
        Game g;g.newGame();auto& p=g.player;
        auto idle=[&](int n){while(n-->0)g.update(tick,{});};
        for(int d=0;d<duet::districts;d++){
            auto& h=duet::house(d);
            auto n=h.bell(other),target=h.bell(!other);
            auto report=[&](const char* msg){
                std::cerr<<msg<<" in "<<d<<" from "<<int(other)<<" x="<<p.x/16-80*d<<" y="<<p.y/16
                    <<" dest "<<target.col+.5f<<","<<target.row<<" window "<<g.refrain.answer<<" cooldown "<<p.attackCd<<"\n";
                problems++;
            };
            g.spirit=other;g.enterRoom(0,float(n.x(d)),float(n.y()));g.enemies.clear();idle(32);
            if(!p.grounded||std::abs(n.y()-p.y)>1||g.blocked(p.rect())||duet::cue(g).empty()){
                report("Missing landing");continue;
            }
            int shards=g.save.shards;
            edge(g,&Input::attackPressed);
            if(g.refrain.last.district!=d){report("First strike");continue;}
            edge(g,&Input::shiftPressed);
            if(g.spirit==other||!g.refrain.waiting){report("No shift");continue;}
            for(int frame=0;frame<189;frame++){
                Input in;
                float dx=target.x(d)-p.x;
                float dist=dx-p.vx*std::abs(p.vx)/(p.grounded?2200.f:1460.f);
                in.right=dist>3;in.left=dist< -3;
                int near=int(p.x+((dx>0)?22:-22))/Tile;
                bool obstacle=g.tileSolid(g.room().at(near,int(p.y-10)/Tile),g.spirit);
                bool pool=g.room().at(near,int(p.y+5)/Tile)==TileKind::Water;
                if((p.grounded&&std::abs(dx)>9&&(obstacle||pool))||
                   (p.grounded&&p.inWater&&std::abs(dx)>14))in.jumpPressed=true;
                in.jump=true;
                if(std::abs(dx)<39&&std::abs(target.y()-p.y)<31&&p.attackCd<=0){
                    in.attackPressed=true;g.update(tick,in);break;
                }
                g.update(tick,in);
            }
            idle(31);
            if(!duet::opened(g,d)||g.save.shards!=shards+24){report("Missed duet");continue;}
            edge(g,&Input::attackPressed);idle(20);
            CHECK(g.save.shards==shards+24);
            g.enterRoom(0,float(h.center(d)),42.f*16);g.enemies.clear();idle(30);
            if(!p.grounded||std::abs(p.y-42.f*16)>1){report("Sealed upper lip");continue;}
            Input drop;drop.down=drop.jump=drop.jumpPressed=true;
            for(int i=0;i<360;i++){g.update(tick,drop);drop.jumpPressed=drop.jump=false;if(p.grounded)break;}
            if(!p.grounded||std::abs(p.y-h.bed*16)>2){report("Shaft drop");continue;}
            Input up;up.up=true;
            for(int i=0;i<265&&p.y>42*16;i++)g.update(tick,up);
            if(p.y>42*16||p.body!=Body::Vessel||g.blocked(p.rect())){report("Lift blocked");continue;}
            ++falls;
        }
        if(!problems){
            g.writeSave();Game b;b.continueGame();CHECK(b.hasSave&&b.save.bell.choirs==127);
            CHECK(!b.refrain.waiting&&!b.refrain.stored);
            std::stringstream out;bell::write(out,b.save.bell);
            auto str=out.str();auto at=str.find("DUET ");CHECK(at!=std::string::npos);
            bell::Record record;
            std::stringstream before(str.substr(0,at));CHECK(bell::read(before,record)&&!record.choirs);
            for(auto bad:{"-1","128","2 duplicate","0 0",""}){
                std::stringstream invalid(str.substr(0,at)+"DUET "+bad);CHECK(!bell::read(invalid,record));
            }
        }
    }
    CHECK(problems==0&&falls==14);
    std::cout<<"PASS 14 paired strikes in both directions, free falls, wind lifts, legacy and invalid choir saves\n";
}
void duetFight(){
    Game g;g.newGame();g.enterRoom(0,128,448);g.enemies.clear();
    auto strike=[&](int dir=1){
        g.player.x=128;g.player.y=448;g.player.facing=dir;duet::strike(g);
        g.spirit=!g.spirit;g.veilCrossed();
    };
    auto advance=[&](int frames){while(frames-->0){g.dt=1.f/60;duet::tick(g);}};
    for(int u:{92,150,172,212}){
        Enemy dummy;dummy.x=float(u);dummy.y=448;dummy.hp=dummy.maxHp=100;g.enemies.push_back(dummy);
    }
    auto& wall=g.rooms[0].tiles[27*560+10];
    wall=TileKind::Material;strike();CHECK(g.refrain.waiting&&g.spirit);advance(33);
    CHECK(g.enemies[1].hp==100);
    g.player.x=230;g.player.facing=-1;
    advance(3);
    CHECK(!g.refrain.waiting&&g.enemies[0].hp==100&&g.enemies[1].hp<100&&g.enemies[1].status==3);
    CHECK(g.enemies[2].hp==100&&g.enemies[3].hp==100);
    strike(-1);CHECK(!g.refrain.waiting);advance(210);
    CHECK(g.enemies[0].hp==100);
    strike(-1);CHECK(g.refrain.waiting);
    g.spirit=!g.spirit;g.veilCrossed();advance(60);
    CHECK(g.enemies[0].hp==100&&!g.refrain.waiting);
    wall=TileKind::Spirit;strike();advance(45);
    CHECK(g.enemies[2].hp<100&&g.enemies[3].hp==100);
    g.enterRoom(0,128,448);CHECK(g.refrain.stored==0&&g.refrain.remaining==0);
    std::cout<<"PASS replayed cold strike, weapon reach, original-world cover, recovery, cancellation and reset\n";
}

void duetCeiling(){
    Game g;g.newGame();
    int seen=0;
    for(int d:{1,3,5})for(bool shade:{false,true}){
        g.spirit=shade;g.save.bosses[0]=d>=3;g.save.bosses[1]=d>=5;
        auto& h=duet::house(d);
        auto n=h.bell(shade);
        g.enterRoom(0,float(n.x(d)),float(n.y()));
        g.enemies.erase(std::remove_if(g.enemies.begin(),g.enemies.end(),[](auto& e){return e.kind<10;}),g.enemies.end());
        for(int i=0;i<310;i++)g.update(tick,{});
        for(auto& e:g.enemies)if(e.kind==10+d/2){
            CHECK(!bell::inArena(g,e)&&!e.rite.active&&e.phase==0&&std::abs(e.homeX-e.x)<2);
            g.player.x=e.x-106;g.player.y=e.y;
            CHECK(bell::inArena(g,e));
            ++seen;
        }
        if(!g.projectiles.empty()||g.player.hp!=g.player.maxHp)
            std::cerr<<"room "<<d<<" plane "<<shade<<" player "<<g.player.hp<<"/"<<g.player.maxHp<<" bolts "<<g.projectiles.size()<<"\n";
        CHECK(g.projectiles.empty()&&g.player.hp==g.player.maxHp);
    }
    CHECK(seen==6);
    std::cout<<"PASS surface guardians at rest while the smith is beneath the rock, both worlds\n";
}
void flueJourney(){
    Game g;g.newGame();auto& p=g.player;
    int faults=0;
    for(int d:{0,4,6})for(bool shade:{false,true}){
        int lip=duet::lip(d)*Tile,mid=duet::house(d).center(d);
        auto report=[&](const char* msg){
            std::cerr<<msg<<" "<<d<<" in "<<int(shade)<<" "<<p.x/Tile-80*d<<"x"<<p.y/Tile<<"\n";faults++;
        };
        auto stand=[&](int x,int y){
            g.spirit=shade;g.enterRoom(0,float(x),float(y));g.enemies.clear();
            for(int j=0;j<36;j++)g.update(tick,{});
        };
        g.save.bell.choirs=0;
        stand(mid,42*Tile);
        int jumps=0;
        for(int j=0;j<520;j++){
            Input rise;rise.jump=true;rise.jumpPressed=p.grounded;
            if(rise.jumpPressed)jumps++;
            g.update(tick,rise);
            if(p.y<=lip+1&&p.grounded)break;
        }
        if(!p.grounded||std::abs(p.y-lip)>1||jumps<4||p.body!=Body::Vessel||g.blocked(p.rect())){
            report("Street jump");continue;
        }
        Input fall;fall.down=fall.jump=fall.jumpPressed=true;
        for(int j=0;j<380;j++){
            g.update(tick,fall);fall.jumpPressed=fall.jump=false;
            if(p.grounded)break;
        }
        if(std::abs(p.y-duet::house(d).bed*16)>1){report("Deep fall");continue;}
        g.save.bell.choirs=1<<d;
        Input up;up.up=true;
        for(int j=0;j<384&&p.y>lip;j++)g.update(tick,up);
        if(p.y>lip||g.blocked(p.rect())){report("Full lift");continue;}
        if(d==0)continue;
        // Each opening is usable in one direction first. The other bank
        // is on a different plane and can be reached only after a switch.
        bool right=shade==(d==4);
        int west=(d==4?19:21),east=(d==4?42:49);
        stand(80*d*16+16*(right?west:east)+8,28*16);
        bool changed=false;
        for(int j=0;j<370;j++){
            Input step;step.right=right;step.left=!right;
            float at=p.x/16-d*80;
            if(!changed&&(right?at>34:at<34)){step.shiftPressed=true;changed=true;}
            g.update(tick,step);
            if(right?at>east:at<west+1)break;
        }
        int x0=int(p.x/16)-80*d;
        if(!changed||g.spirit==shade||(right?x0<east:x0>west)||g.blocked(p.rect()))report("Underpass");
    }
    for(int x=523;x<528;x++)CHECK(g.room().at(x,26)==TileKind::Platform);
    g.enterRoom(0,8400,400);g.enemies.clear();
    for(int j=0;j<50;j++)g.update(tick,{});
    CHECK(p.grounded&&p.y==416&&!g.blocked(p.rect()));
    CHECK(!faults);
    std::cout<<"PASS 6 unpowered shaft climbs, full ascents and 4 mixed-world underpass walks\n";
}
