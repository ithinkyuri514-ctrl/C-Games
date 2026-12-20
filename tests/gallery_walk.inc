// Input-only traverse with combat disabled. No teleportation or extra jumps.
// Stand at each fixture, cross the submerged floor and climb the same
// platforms a first-cycle vessel can use.
void walkGallery(){
    Game a;a.newGame();a.save.bell.inspected=a.save.bell.solved=bell::bit(bell::Drain);
    west::enter(a);a.enemies.clear();auto& p=a.player;
    auto walk=[&](int col,int y,bool jump=false,bool drop=false){
        float x=col*16+8.f;
        for(int j=0;j<540;j++){
            Input i;float dx=x-p.x;
            float stop=p.vx*std::abs(p.vx)/(2*(p.grounded?1100.f:730.f));
            if(dx-stop>2)i.right=true;
            if(dx-stop< -2)i.left=true;
            i.down=drop&&p.y<y*16-12;
            i.jumpPressed=(drop||jump)&&j==0;
            i.jump=jump;a.update(tick,i);
            if(p.grounded&&std::abs(p.x-x)<6.5f&&std::abs(p.vx)<18&&std::abs(p.y-y*16)<1.5f)return;
        }
        std::cerr<<"walk failed, target "<<col<<" "<<y<<", at "<<(p.x-8)/16<<" "<<p.y/16<<"\n";
        CHECK(false);
    };
    walk(16,32);walk(67,32);
    walk(74,35);walk(74,50,false,true);
    walk(61,48,true);enter(a);enter(a);CHECK(west::has(a,west::Released));
    walk(76,50);walk(81,56);walk(86,50,true);walk(98,48,true);edge(a,&Input::shiftPressed);CHECK(a.spirit);
    enter(a);enter(a);enter(a);CHECK(west::has(a,west::Witness));
    walk(87,50);edge(a,&Input::shiftPressed);CHECK(!a.spirit);
    walk(81,56);walk(74,50,true);
    for(int j=47;j>=35;j-=3)walk(74,j,true);
    walk(67,32,true);walk(64,29,true);walk(60,26,true);walk(54,23,true);
    enter(a);edge(a,&Input::upPressed);edge(a,&Input::upPressed);move(a);
    edge(a,&Input::downPressed);edge(a,&Input::downPressed);enter(a);
    CHECK(west::has(a,west::Fitted));
    walk(54,32,false,true);walk(119,32);walk(168,32);walk(184,32);
    CHECK(p.body==Body::Vessel);CHECK(a.mode==Mode::Playing);
    std::cout<<"PASS physical gallery traverse both worlds on foot with a starting body\n";
}
