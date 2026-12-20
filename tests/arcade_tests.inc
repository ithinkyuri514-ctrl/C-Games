void walkArcades(){
    Game g;g.newGame();int good=0,errors=0;
    for(bool dark:{false,true})for(int k=0;k<arc::count;k++)for(int turn:{1,-1}){
        auto& bridge=arc::bridges[k];auto& p=g.player;
        int a=bridge.start(),b=bridge.end();
        int u=turn>0?a+8:b-8;
        auto height=[&](float x){return bridge.at(x,dark);};
        g.spirit=dark;g.enterRoom(0,float(u),height(float(u))-2);g.enemies.clear();
        p.body=Body::Vessel;
        for(int j=0;j<16;j++)g.update(tick,{});
        int limit=4*(b-a);
        int middle=(a+b)/2;
        bool problem=false;
        auto fail=[&](int why){
            std::cerr<<"arc "<<k<<" in "<<dark<<" to "<<turn<<" pos "<<p.x-1280*bridge.d<<" y "<<p.y
                     <<" expected "<<height(p.x)<<" case "<<why<<"\n";
            errors++;problem=true;
        };
        int walked=0;
        for(int j=0;j<limit;j++){
            if((turn==1&&p.x>=b-6)||(turn<0&&p.x<=a+6))break;
            Input command;command.left=turn<0;command.right=turn>0;
            g.update(tick,command);walked+=1;
            bool lip=p.x<a+13||p.x>b-13;
            if(g.blocked(p.rect())){fail(1);break;}
            if(!lip&&std::abs(p.y-height(p.x))>1.1f){fail(2);break;}
        }
        if(!problem&&walked>=limit)fail(3);
        if(problem)continue;
        if(turn>0){
            g.enterRoom(0,float(middle),height(float(middle))-3);g.enemies.clear();
            for(int j=0;j<18;j++)g.update(tick,{});
            if(!p.grounded||!arc::onBank(g,p.x,p.y)){fail(4);continue;}
            float before=p.y;
            Input drop;drop.jumpPressed=drop.jump=drop.down=true;g.update(tick,drop);
            drop.jumpPressed=drop.jump=false;
            for(int j=0;j<10;j++)g.update(tick,drop);
            CHECK(p.y>before+5&&!p.grounded);
            // Crossing back from underneath does not eject the actor.
            g.enterRoom(0,float(middle),height(float(middle))+22);g.enemies.clear();
            p.vy=-300;
            for(int j=0;j<14;j++)g.update(tick,{});
            if(p.y>=before-5){fail(5);continue;}
            for(int j=0;j<48;j++)g.update(tick,{});
            if(!p.grounded||std::abs(p.y-before)>1.1f){fail(6);continue;}
        }
        ++good;
    }
    CHECK(!errors&&good==arc::count*4);
    std::cout<<"PASS "<<good<<" curved crossings on foot, both worlds, drops and upward jumps\n";
}
