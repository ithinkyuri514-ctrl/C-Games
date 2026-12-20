// Isolated deterministic frames. Never loaded by the interactive game.
template<class Capture>
void reviewBell(sf::Game& g,Capture shot,bool homeOnly=false){
    using namespace sf;
    g.newGame(3468);
    auto& b=g.investigation;
    auto photo=[&](std::wstring n){
        g.roomBanner=g.toastTime=g.messageTime=g.questNoticeTime=g.shake=g.flash=0;
        g.crossing={};shot(L"bell-"+n);
    };
    for(bool en:{false,true}){
        g.language=en?Language::English:Language::Chinese;
        auto tag=en?L"-en":L"";
        for(int i=0;i<harbor::Alarm;i++){
            harbor::play(g,i,true);
            for(int j=0;j<harbor::length(i);j++){
                b.scene=j;b.age=2.75f;b.film.x=654;
                if(harbor::shot(i,j).act==harbor::Act::Steer){
                    b.film.run=.22f;b.film.sailing=true;b.film.helm=.45f;b.film.lean=.4f;
                    b.shade=true;photo(L"channel"+std::wstring(tag));b.shade=false;
                }
                if(i==harbor::Pier&&j==harbor::kitchen){
                    for(int z=0;z<3;z++)for(bool now:{false,true}){
                        b.shade=now;b.film.glimpsed=true;b.selection=z;b.film.fade=now?1.f:0.f;
                        photo(L"room-"+std::to_wstring(z)+(now?L"-now":L"-then")+tag);
                    }
                    b.film.fade=.51f;photo(L"room-now"+std::wstring(tag));
                    b.shade=false;b.film.fade=0;b.film.glimpsed=false;b.selection=1;
                }
                if(i==harbor::Pier&&j==15){b.age=5.87f;photo(L"apricot"+std::wstring(tag));b.age=2.75f;}
                if(i==harbor::Pier&&(j==19||j==20)){
                    g.save.bell.home.keepsakes=17;b.film.recalled=4;
                    photo(L"remember-"+std::to_wstring(j)+tag);
                    g.save.bell.home.keepsakes=0;b.film.recalled=-1;
                }
                if(i==harbor::Pier&&j==harbor::kitchen-2){
                    for(int z=0;z<7;z++){
                        b.age=.29f+z*.267f;
                        photo(L"cup-"+std::to_wstring(z)+tag);
                    }
                    b.age=2.75f;
                }
                if(i==harbor::Launch&&j==harbor::length(i)-1){
                    for(int z=0;z<3;z++){
                        g.save.bell.home.corner=b.film.corner=z;
                        photo(L"supper-"+std::to_wstring(z)+tag);
                    }
                    g.save.bell.home.corner=b.film.corner=1;
                }
                auto key=L"home-"+std::to_wstring(i)+L"-"+std::to_wstring(j);
                photo(key+tag);
                if(harbor::shot(i,j).act==harbor::Act::Walk){
                    b.film.x=112;photo(key+L"-start"+tag);
                    b.film.x=701;photo(key+L"-touch"+tag);
                    b.shade=true;b.film.x=686;b.film.fade=1;photo(key+L"-matter"+tag);
                    b.shade=false;b.film.fade=0;
                }
            }
        }
        if(homeOnly)continue;
        harbor::play(g,harbor::Alarm,true);
        for(int k=0;k<bell::cuts;k++){
            b.scene=k;b.age=2.5f;
            photo(L"scene-"+std::to_wstring(k)+tag);
        }
        b={};g.spirit=false;
        for(int k=0;k<bell::count;k++){
            auto& w=bell::works(k);
            g.enterRoom(w.room,float(w.x+(k==0||k==6?16:-22)),float(w.y));
            g.update(1.f/60.f,{});
            photo(L"place-"+std::to_wstring(k)+tag);
            g.spirit=true;photo(L"echo-"+std::to_wstring(k)+tag);g.spirit=false;
            bell::open(g,k);b.age=1.8f;
            photo(L"bench-"+std::to_wstring(k)+tag);
            b.examined=b.shade=true;b.attempts=1;b.sequence=1;
            photo(L"trace-"+std::to_wstring(k)+tag);
            b.help=true;photo(L"nudge-"+std::to_wstring(k)+tag);
            g.save.bell.solved=bell::bit(k);bell::open(g,k);photo(L"solved-"+std::to_wstring(k)+tag);
            g.save.bell.solved=0;b={};
        }
        {
            auto original=g.save;
            g.save.bell.solved=255;g.save.bosses[0]=true;
            g.save.bell.district=west::Fitted|west::Bedside;
            for(int i:{65,103,114})g.save.city.book[i].complete=true;
            bell::file(g,3);photo(L"file-3"+std::wstring(tag));
            for(int id=0;id<bell::scenes;id++){
                auto& a=bell::plate(id);bell::revisit(g,id);
                b.scene=a.moment;b.cursor=a.object;
                b.val[0]=b.val[1]=bell::bit(b.scene);b.help=true;
                std::wstring name=L"plate-"+std::to_wstring(id);
                photo(name+tag);b.shade=true;photo(name+L"-b"+tag);
                b.answer=a.object;photo(name+L"-proof"+tag);
            }
            g.save=original;b={};
        }
        {
            auto original=g.save;g.spirit=false;
            g.enterRoom(0,232,352);g.enemies.clear();g.update(1.f/60,{});
            photo(L"tube-inn"+std::wstring(tag));
            for(int i=0;i<3;i++){
                if(i)g.save.bosses[i-1]=true;
                g.save.bell.sortie=i+1;
                cage::use(g,0);b.age=1.3f;
                auto name=L"line-"+std::to_wstring(i);
                photo(name+tag);
                b.sequence=1;photo(name+L"-sui"+tag);
                b.group=cage::control;b.sequence=0;
                photo(name+L"-cart"+tag);
                auto c=cage::Cart{};
                for(int j=0;j<18;j++){
                    auto op=cage::guide(i,c);
                    if(c.onboard)break;
                    if(!cage::move(i,c,op))break;
                }
                g.save.bell.cart=c.code();b.cursor=c.pos;b.help=true;
                photo(name+L"-help"+tag);
                g.save.bell.cart=cage::dock;g.save.bell.sortie=i+2;
                b.group=cage::arrival;photo(name+L"-land"+tag);
                b={};
            }
            photo(L"tube-home"+std::wstring(tag));g.spirit=true;photo(L"tube-empty"+std::wstring(tag));g.spirit=false;
            g.save=original;
        }
        for(int id=0;id<relay::count;id++){
            auto left=relay::pad(id,0),right=relay::pad(id,1);
            g.spirit=left.shade;
            g.enterRoom(0,float(relay::center(id,left.col)),float(left.row*Tile));g.enemies.clear();
            for(int j=0;j<60;j++)g.update(1.f/60,{});
            std::wstring name=L"cut-"+std::to_wstring(id);
            photo(name+tag);
            Input flip;flip.shiftPressed=true;g.update(1.f/60,flip);
            for(int j=0;j<100;j++)g.update(1.f/60,{});
            photo(name+L"-b"+tag);
            g.player.x=float(relay::center(id,right.col));g.player.y=float(right.row*Tile);
            for(int j=0;j<90;j++)g.update(1.f/60,{});
            photo(name+L"-gate"+tag);
            g.save.bell.passages=0;relay::clear(g);relay::restore(g);
        }
        g.spirit=false;
        for(int i=0;i<5;i++)g.save.city.book[i].complete=true;
        for(int i=0;i<3;i++){bell::file(g,i);photo(L"file-"+std::to_wstring(i)+tag);}
        bell::quiz(g,0);photo(L"reason"+std::wstring(tag));
        g.save.bell.reasoned=1;photo(L"reason-done"+std::wstring(tag));
        g.save.bell.reasoned=0;g.save.city={};b={};
        g.save.bell.solved=g.save.bell.inspected=bell::bit(bell::Drain);
        west::enter(g);
        auto spot=[&](int col,int y,bool z,const wchar_t* file){
            g.spirit=z;g.enterRoom(west::room,float(16*col+8),float(y*16));
            g.update(1.f/60,{});
            photo(L"west-"+std::wstring(file)+tag);
        };
        spot(17,32,false,L"beds");west::use(g,west::Nurse);photo(L"west-willow"+std::wstring(tag));b={};
        spot(25,32,true,L"lin");west::use(g,west::Bed);photo(L"west-bed"+std::wstring(tag));b={};
        spot(65,32,false,L"lip");
        g.mode=Mode::Map;g.zoom=-1;
        for(int realm=0;realm<2;realm++){g.atlasSpirit=realm!=0;photo(L"west-map-"+std::to_wstring(realm)+tag);}
        g.mode=Mode::Playing;
        spot(72,32,true,L"ghost");spot(62,48,false,L"pawl");spot(96,48,true,L"print");
        g.save.bell.district|=west::Released|west::Witness;
        spot(55,23,false,L"tower");west::use(g,west::Upper);b.val[0]=2;b.val[1]=3;photo(L"west-winch"+std::wstring(tag));
        Input key;key.interactPressed=true;west::answer(g,key);
        spot(81,32,false,L"deck");spot(145,32,false,L"crane");
        for(int j=0;j<4;j++){
            auto& e=g.enemies.back();e.phase=1;e.attackPattern=j;e.aimX=g.player.x;e.aimY=g.player.y-12;e.timer=e.telegraph=.54f;
            photo(L"west-warn-"+std::to_wstring(j)+tag);
        }
        g.save.bell.district|=west::Cleared|west::Safe;g.save.bell.tales=2047;g.clinic={4.2f,true};
        spot(180,32,false,L"boat");g.clinic={};spot(190,32,false,L"pier");spot(190,32,true,L"empty");
        g.newGame(3468);
        for(int i=0;i<3;i++){
            for(auto& s:g.rooms[0].spawns)if(s.kind==10+i){
                g.enterRoom(0,s.x-(i==0?97:147),448);
                g.cameraX=g.player.x-388;g.cameraY=97;
                for(auto& e:g.enemies)if(e.kind==10+i){
                    e.facing=-1;g.lastMove={1,2};
                    std::wstring base=L"tower-"+std::to_wstring(i);
                    for(int n=0;n<6;n++){
                        g.spirit=false;e.hp=e.maxHp*.69f;e.enraged=false;
                        e.phase=1;e.attackPattern=n;bell::lockOn(g,e);
                        e.timer=e.telegraph=.28f;
                        std::wstring v=base+(n==4?std::wstring():L"-alt"+std::to_wstring(n));
                        photo(v+tag);
                        g.spirit=true;e.enraged=true;e.hp=e.maxHp*.32f;
                        if(n==4)photo(v+L"-echo"+tag);
                    }
                    break;
                }
                g.save.bosses[i]=true;g.spirit=false;break;
            }
        }
        g.newGame(3468);
        for(int row=0;row<3;row++){
            g.enterRoom(0,2432,448);g.cameraX=2432-472;g.cameraY=97;
            g.enemies.clear();
            for(int j=0;j<3;j++){
                Enemy e;e.kind=row*3+j;e.id=6+j;
                e.phase=1;e.attackPattern=0;e.x=2150+j*272.f;e.y=448.f-(e.kind==2||e.kind==7?44:0);
                e.facing=j==2?-1:1;e.aimX=e.x+e.facing*105;e.aimY=448;
                e.timer=e.telegraph=.12f;
                g.enemies.push_back(e);
            }
            photo(L"patrol-"+std::to_wstring(row)+tag);
        }
        g.newGame(3468);
        if(!en){
            for(int n=0;n<3;n++){
                g.save.bosses.fill(n==2);g.save.bell.solved=n==2?255:0;
                g.save.bell.sortie=n==2?4:1;
                for(int x:{232,2082,3357,4708,5841,6702,8007}){
                    g.enterRoom(0,float(x),448);g.cameraX=std::max(0,x-480)*1.f;g.cameraY=91;g.spirit=n==1;
                    std::wstring name=L"quay-"+std::to_wstring(x)+(n==1?L"-b":n==2?L"-c":L"");
                    photo(name);
                }
            }
            g.newGame(3468);
        }
        g.save.city.unlocked=119;
        for(int ch=0;ch<12;ch++){
            city::enter(g,10*ch+9,9);g.route.panel=city::Panel::None;
            auto it=std::find_if(g.enemies.begin(),g.enemies.end(),[](const Enemy&e){return e.kind>=13;});
            if(it==g.enemies.end())continue;
            auto& e=*it;g.player.x=e.x-137;g.player.y=e.y;g.spirit=false;g.nearObject=-1;
            g.cameraX=g.player.x-385;g.cameraY=g.player.y-326;
            e.hp=e.maxHp*.62f;e.facing=-1;city::arms::prime(g,e);e.timer=.42f;
            std::wstring base=L"duel-"+std::to_wstring(ch);
            photo(base+tag);
            e.phase=2;e.telegraph=0;e.timer=1.4f;e.actionTime=.36f;
            photo(base+L"-hit"+tag);
            g.spirit=true;e.actionTime=city::arms::interval+.36f;
            photo(base+L"-echo"+tag);
            if(ch==11){
                e.phase=0;e.telegraph=0;e.attackPattern=-1;g.spirit=false;
                photo(L"brake-idle"+std::wstring(tag));
                const auto& seat=g.route.sites.back().tasks[0];
                g.player.x=seat.x-167;e.x=seat.x-122;e.facing=-1;
                g.cameraX=seat.x-543;
                g.route.brake.travel=.88f;g.save.bell.teeth=1;
                photo(L"brake-turn"+std::wstring(tag));g.spirit=true;
                photo(L"brake-elsewhere"+std::wstring(tag));g.spirit=false;
                g.route.brake.travel=0;g.save.bell.teeth=3;
                e.phase=1;e.attackPattern=18;e.telegraph=e.timer=.5f;
                bell::lockOn(g,e);photo(L"brake-set"+std::wstring(tag));
            }
        }
        g.newGame(3468);
        g.save.city.unlocked=115;city::enter(g,115,0);g.route.panel=city::Panel::None;
        photo(L"court"+std::wstring(tag));bell::questionMarshal(g);
        photo(L"questions"+std::wstring(tag));b.scene=2;b.selection=3;photo(L"statement"+std::wstring(tag));
        b={};g.newGame(3468);
        for(int i=1;i<=4;i++){g.save.endingOutcome=i;g.mode=Mode::Ending;photo(L"ending-"+std::to_wstring(i)+tag);}
        g.mode=Mode::Playing;g.save.endingOutcome=0;g.logbook.open=true;
        g.save.sighted=g.save.vanquished=(1ull<<wild::entries)-1;
        for(int k=0;k<wild::entries;k++){
            g.logbook.selected=k;photo(L"bestiary-"+std::to_wstring(k)+tag);
        }
        g.newGame(3468);
    }
    g.language=Language::Chinese;g.newGame(3468);
}
