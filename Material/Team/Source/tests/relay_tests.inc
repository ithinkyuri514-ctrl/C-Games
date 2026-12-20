// Walk the three maintenance cuts with the same starting body and Q as play.
// Only the starting position and hostile population are set by the test.
void walkCuts(){
    Game a;a.newGame();
    auto& p=a.player;
    auto idle=[&](int n){while(n-->0)a.update(tick,{});};
    int i=0;
    auto walk=[&](int col,int y,bool jump=false){
        float x=float(relay::center(i,col));
        for(int j=0;j<260;j++){
            Input input;
            float stop=p.vx*std::abs(p.vx)/(2*(p.grounded?1100.f:730.f));
            input.right=x-p.x-stop>2;input.left=x-p.x-stop< -2;
            input.jumpPressed=jump&&j==0;input.jump=jump;a.update(tick,input);
            if(p.grounded&&std::abs(p.x-x)<6.5f&&std::abs(p.vx)<18&&std::abs(p.y-y*16)<1.7f)return;
        }
        std::cerr<<"cut "<<i<<" goal "<<col<<" "<<y<<", at "<<(p.x-8)/16-relay::first(i)<<" "<<p.y/16<<"\n";
        CHECK(false);
    };
    for(;i<3;i++){
        auto& s=a.echoTrack;
        a.spirit=false;
        a.enterRoom(0,float(relay::center(i,54)),42*16.f);a.enemies.clear();idle(45);
        walk(52,62);walk(49,60,true);walk(54,57,true);walk(49,54,true);walk(54,51,true);
        walk(relay::mark,relay::base);idle(8);
        auto flip=[&](){
            bool before=a.spirit;edge(a,&Input::shiftPressed);CHECK(a.spirit!=before);
        };
        int gate=relay::first(i)+relay::wall;
        CHECK(s.id==i&&!relay::unlocked(a,i));
        CHECK(a.rooms[0].at(gate,relay::base-2)==TileKind::Stone);
        CHECK(!pack::mayDig(a,gate,relay::base-2));
        CHECK(!pack::mayDig(a,relay::first(i)+72,relay::base));
        CHECK(a.nearObject>=0&&a.room().objects[a.nearObject].kind==ObjectKind::Relay);
        CHECK(!relay::cue(a).empty());enter(a);CHECK(a.mode==Mode::Playing);
        int n=a.save.shards;
        auto left=relay::pad(i,0),right=relay::pad(i,1);
        if(left.shade)flip();
        if(i)walk(left.col-3,relay::base);
        walk(left.col,left.row,i!=0);idle(12);CHECK(relay::onPad(a,i)==0);
        flip();CHECK(!relay::landed(s)&&s.n>=27&&s.held==0);
        CHECK(!relay::unlocked(a,i));
        if(i==1){
            int wet=relay::first(i)+73;
            CHECK(a.rooms[0].at(wet,relay::base+1)==TileKind::Water);
            idle(100);CHECK(s.dry&&a.rooms[0].at(wet,relay::base+1)==TileKind::Air);
            walk(61,relay::base);flip();CHECK(!s.dry&&a.rooms[0].at(wet,relay::base+1)==TileKind::Water);
            walk(62,relay::base);walk(65,relay::base-3,true);idle(20);flip();
        }
        idle(96);CHECK(relay::landed(s));
        CHECK(!relay::unlocked(a,i));
        auto pose=relay::position(s);
        CHECK(std::abs(pose.x-relay::center(i,left.col))<8);
        if(!i)walk(73,relay::base);
        walk(right.col,right.row,i==0);
        if(i==2){
            CHECK(s.loaded&&!relay::unlocked(a,i));
            walk(72,relay::base);idle(8);flip();
        }
        CHECK(relay::unlocked(a,i)&&a.save.shards==n+25);
        CHECK(a.rooms[0].at(gate,relay::base-2)==TileKind::Air);
        if(i==1){walk(76,relay::base+3);walk(79,relay::base,true);}
        walk(87,relay::base);
        CHECK(a.save.shards==n+25&&p.body==Body::Vessel&&relay::cue(a).empty());
        walk(90,51);walk(90,48,true);walk(95,45,true);walk(90,42,true);
        walk(99,42,true);CHECK(s.id==-1);
        a.writeSave();Game b;b.continueGame();
        CHECK(b.save.bell.passages==((1<<(i+1))-1));
        CHECK(b.rooms[0].at(gate,relay::base-2)==TileKind::Air);
        if(i>0)CHECK(b.rooms[0].at(233,relay::base+1)==TileKind::Air);
    }
    for(int kind:{12,24}){
        Enemy e;e.kind=kind;e.attackPattern=kind==12?4:18;e.stampSpirit=a.spirit;
        CHECK(!bell::copyBreak(a,e));e.stampSpirit=!e.stampSpirit;
        CHECK(bell::copyBreak(a,e)&&e.seam>.84f&&e.seam<1.f);
    }
    std::cout<<"PASS all three cross-world cuts on foot, replay, wet and dry sump, release and reload\n";
}
