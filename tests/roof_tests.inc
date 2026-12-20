// Begin on a real eave. The first flight starts from the roof interaction.
// Thereafter only held gliding, A/D, Q and the final E are allowed.
void flyTheMail(){
    Game g;g.newGame();
    int failed=0,frames=0;
    for(int d=0;d<loft::count;d++){
        auto& air=loft::place(d).air;
        auto& nest=loft::place(d).nest;
        auto& p=g.player;auto& b=g.save.bell;
        p=Player{};g.spirit=false;
        auto fail=[&](const char* what,int n){
            std::cerr<<"Wind post "<<d<<" ("<<what<<") step "<<n<<" at "<<p.x/16-80*d<<","<<p.y/16
                     <<" v "<<p.vx<<","<<p.vy<<" shift "<<g.spirit<<" grounded "<<p.grounded<<" sail "<<g.kite.unfolded<<"\n";
            failed++;
        };
        // Start at street level and climb the switchbacks. The tests may
        // dismiss the creatures, but never place the actor on a roof.
        auto it=std::find_if(g.rooms[0].buildings.begin(),g.rooms[0].buildings.end(),[&](const Building& a){
            int col=d*80+air[0].col;
            return stairs::enabled(a)&&col>=a.x&&col<a.x+a.width;
        });
        CHECK(it!=g.rooms[0].buildings.end());
        int left=it->x*16,w=it->width*16,base=it->floor*16;
        int first=stairs::position(left,w,false,0);
        g.enterRoom(0,d==0?128.f:float(first),float(base));
        g.enemies.clear();
        auto approach=[&](int x){
            for(int i=0;i<100;i++){
                int dx=int(x-p.x);
                if(std::abs(dx)<8&&std::abs(p.vx)<19.f)break;
                Input walk;
                float gap=dx-p.vx*.043f;
                walk.left=gap< -4;walk.right=gap>4;
                g.update(tick,walk);
            }
            for(int i=0;i<6;i++)g.update(tick,{});
        };
        for(int i=0;i<14;i++)g.update(tick,{});
        for(int h=0;h<it->levels;h++){
            approach(stairs::position(left,w,h%2!=0,0));
            Input up;up.up=true;
            for(int i=0;i<105;i++)g.update(tick,up);
            g.update(tick,{});
            if(std::abs(p.y-(base-96*(h+1)))>1){fail("stairs",h);break;}
        }
        approach(loft::x(d,air[0].col));
        if(g.nearObject<0||g.room().objects[g.nearObject].kind!=ObjectKind::WindPost){fail("entrance",0);continue;}
        CHECK(p.grounded&&g.player.body==Body::Vessel);
        edge(g,&Input::mapPressed);
        CHECK(g.zoom==-2&&g.mode==Mode::Map&&!g.atlasSpirit);
        edge(g,&Input::shiftPressed);CHECK(g.atlasSpirit&&!g.spirit);
        edge(g,&Input::codexPressed);CHECK(g.zoom==-1);
        click(g,548,57);CHECK(g.zoom==-2);edge(g,&Input::mapPressed);
        int shards=g.save.shards;
        enter(g);
        int n=0;
        for(int i=0;i<1040;i++){
            if(n<4&&p.y<=air[n].high*16+5)n++;
            if(n==4&&p.grounded&&std::abs(p.y-nest.row*16)<1&&std::abs(p.x-loft::x(d,nest.col))<17)break;
            Input in;
            float target=float(n==4?loft::x(d,nest.col):air[n].x(d,int(p.y)));
            bool stream=n<4&&g.kite.vent==n;
            if(n<4&&!air[n].in(g.spirit)&&g.worldCooldown<=0)in.shiftPressed=true;
            if(!stream){
                float dist=target-p.x-p.vx*std::abs(p.vx)/1460.f;
                in.left=dist< -5;in.right=dist>5;
            }
            in.jump=n<4||std::abs(target-p.x)>35;
            g.update(tick,in);frames++;
            if(g.blocked(p.rect())||p.x<d*1280||p.x>(1+d)*1280){fail("geometry",n);break;}
        }
        if(n!=4||!p.grounded||std::abs(p.y-nest.row*16)>2){fail("crossing",n);continue;}
        if(g.nearObject<0||g.room().objects[g.nearObject].kind!=ObjectKind::WindPost||
           g.room().objects[g.nearObject].targetRoom!=1){fail("missed letter",n);continue;}
        CHECK(g.cameraY< -200&&p.body==Body::Vessel);
        bool side=g.spirit;
        enter(g);CHECK(g.investigation.page==bell::Page::Letter&&loft::received(g,d));
        edge(g,&Input::shiftPressed);CHECK(g.investigation.shade&&g.spirit==side);
        enter(g);CHECK(g.investigation.scene==0&&!g.investigation.shade);
        enter(g);CHECK(g.investigation.scene==1);enter(g);CHECK(g.investigation.page==bell::Page::None);
        enter(g);edge(g,&Input::escPressed);CHECK(g.save.shards==shards+20);
        CHECK(b.mail&(1<<d));
        Input drop;drop.down=drop.jump=drop.jumpPressed=true;
        for(int i=0;i<180;i++){g.update(tick,drop);drop.jump=drop.jumpPressed=false;}
        CHECK(p.y>nest.row*16+350);
    }
    CHECK(!failed&&loft::total(g)==7&&!loft::reply(g));
    g.writeSave();Game back;back.continueGame();CHECK(back.hasSave&&loft::total(back)==7&&!back.kite.unfolded);
    std::stringstream ss;bell::write(ss,back.save.bell);std::string raw=ss.str();
    auto at=raw.find(" MAIL ");CHECK(at!=std::string::npos);
    for(auto tail:{"-1","256","255","1 xyz",""}){
        std::istringstream in(raw.substr(0,at)+" MAIL "+tail);bell::Record rec;CHECK(!bell::read(in,rec));
    }
    std::istringstream old(raw.substr(0,at));bell::Record before;CHECK(bell::read(old,before)&&!before.mail);
    for(int col:{158,159,318,319,442,443,478,479})for(int row=loft::top-2;row<=0;row++){
        auto tile=g.rooms[0].at(col,row);CHECK(g.tileSolid(tile,true,true)&&g.tileSolid(tile,false,true));
    }
    std::cout<<"PASS seven flights in "<<frames<<" frames, sky seals, all unsent letters, revisit and reload\n";
}
