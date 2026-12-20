void patrols(){
    Game g;g.newGame();g.dt=tick;
    Room& r=g.rooms[0];r.w=54;r.h=34;r.tiles.assign(r.w*r.h,TileKind::Air);
    constexpr float floor=352;
    for(int y=22;y<34;y++)for(int x=0;x<r.w;x++)r.tiles[y*r.w+x]=TileKind::Stone;
    auto spawn=[&](int kind,int d,bool other,int distance)->Enemy&{
        g.player=Player{};g.player.invuln=0;g.player.x=408.f+distance*d;g.player.y=floor;
        g.enemies.assign(1,Enemy{});g.projectiles.clear();g.spirit=other;
        Enemy& e=g.enemies[0];
        e.x=e.homeX=408;e.y=e.homeY=floor-(street::airborne(kind)?58:0);
        e.kind=kind;e.id=94;e.hp=e.maxHp=500;e.grounded=true;
        g.updateEnemies();
        CHECK(e.phase==1&&e.telegraph>0&&e.facing==d);
        return e;
    };
    auto tell=[&](Enemy& e){
        for(int i=0;i<75&&e.phase==1;i++)g.updateEnemies();
        CHECK(!e.telegraph&&e.phase!=1);
    };
    for(bool side:{true,false})for(int d:{-1,1}){
        for(int k:{0,3,4}){
            for(int move=0;move<5;move++){
                auto& e=spawn(k,d,side,32);
                if(move==1)g.player.x=e.x-d*14;
                if(move==2)g.player.x=e.x+d*(street::reach(k)+14);
                if(move==3)g.player.y-=street::height(k)+1;
                int wall=25+d*2+21*r.w;
                if(move==4){g.player.x=e.x+d*47;r.tiles[wall]=TileKind::Stone;}
                tell(e);
                CHECK(e.phase==2&&e.facing==d);
                CHECK((g.player.hp<100)==(move==0));
                r.tiles[wall]=TileKind::Air;
                for(int i=0;i<12;i++)g.updateEnemies();
                CHECK(e.phase==3);
            }
        }
        for(int k:{1,5,7}){
            auto& e=spawn(k,d,side,129);
            g.spirit=!side;g.player.x=e.x-d*82;
            tell(e);
            CHECK(g.projectiles.size()==1&&e.phase==3);
            auto& p=g.projectiles.front();
            CHECK(p.vx*d>0&&p.activeIn(side)&&p.activeIn(!side)==(k==5));
            if(k==7){
                CHECK(p.special==5);
                // Let the light pass over the street and loop back.
                p.vy=0;
                for(int i=0;i<92;i++)g.updateProjectiles();
                CHECK(g.projectiles.size()==1&&g.projectiles[0].vx*d<0);
            }
        }
        for(int k:{6,8}){
            auto& e=spawn(k,d,side,85);
            g.player.x=e.x-254*d;tell(e);
            CHECK(e.phase==2&&e.vy<0);
            for(int j=0;j<65&&e.phase==2;j++){CHECK(g.projectiles.empty());g.updateEnemies();}
            CHECK(e.grounded&&e.phase==3&&g.player.hp==100);
            CHECK(std::abs((e.x-408)*d-street::span(k))<7);
            CHECK(g.projectiles.size()==(k==6?2:0));
        }
        for(bool wall:{false,true}){
            auto& e=spawn(2,d,side,144);
            int stop=25+3*d;
            if(wall)for(int i=16;i<22;i++)r.tiles[i*r.w+stop]=TileKind::Stone;
            tell(e);
            CHECK(e.phase==2&&e.vx*d>0);
            for(int i=0;i<55&&e.phase==2;i++)g.updateEnemies();
            CHECK(e.phase==3&&((g.player.hp<100)==!wall));
            if(wall)for(int i=16;i<22;i++)r.tiles[i*r.w+stop]=TileKind::Air;
        }
        for(int k:{10,11,12}){
            Enemy& e=spawn(0,d,side,28);
            e.kind=k;e.phase=3;e.timer=.9f;e.x=g.player.x;
            g.updateEnemies();CHECK(g.player.hp==100);
        }
    }
    std::cout<<"PASS 9 patrol moves: both facings, both planes, warning, cover, landing and recovery\n";
}
