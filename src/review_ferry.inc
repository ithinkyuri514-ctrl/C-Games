template<class Capture>
void reviewFerry(sf::Game& g,Capture shot){
    using namespace sf;
    g.newGame(3468);g.language=Language::Chinese;
    for(int k=0;k<3;k++){
        g.newGame(3468);
        g.enterRoom(0,float(ferry::gateX(k)),ferry::inletY);
        g.update(1.f/60,{});
        g.roomBanner=g.toastTime=g.messageTime=g.shake=g.flash=0;g.crossing={};
        shot(L"bell-dock-"+std::to_wstring(k));
        g.spirit=true;shot(L"bell-dock-"+std::to_wstring(k)+L"-s");g.spirit=false;
        auto& rec=g.save.bell.river;
        for(int j=0;j<7;j++){
            int id=7*k+j;
            g.investigation={};
            rec.passed[k]=j;
            ferry::begin(g,k);
            auto& a=g.investigation.trip;
            a.mode=ferry::Mode::Row;
            for(int f=0;f<64;f++){
                Input i;i.right=true;g.update(1.f/60,i);
            }
            auto take=[&](std::wstring n){shot(L"bell-canal-"+std::to_wstring(id)+L"-"+n);};
            a.boat.x=109;a.fish.x=195;a.fish.y=104;a.cut=0;
            if(!j)a.boat.x=65;
            take(L"row");a.ghost=true;take(L"fish");
            if(j==6){
                for(int p=0;p<3;p++){
                    auto& e=a.enemies[0];
                    a.ghost=e.ghost=p==1?k!=1:k==1;
                    e.attacks=p;e.wind=.51f;e.tx=a.hand().x;e.ty=a.hand().y;
                    e.hp=e.limit-p*(e.limit/3);
                    take(L"fight"+std::to_wstring(p));
                }
            }
            a.mode=ferry::Mode::Fold;a.queued=id;a.pageTime=1.82f;
            take(L"note");
            a.turned=true;a.litTime=1.45f;
            if(id==20)take(L"light");
            g.language=Language::English;take(L"en");g.language=Language::Chinese;
            rec.found|=ferry::flag(id);
            a.mode=ferry::Mode::Chart;a.cursor=j;take(L"chart");
            if(j==6){
                a.mode=ferry::Mode::Land;rec.passed[k]=7;a.rebound=1;take(L"end");
                g.language=Language::English;take(L"ending");g.language=Language::Chinese;
            }
        }
    }
    harbor::play(g,harbor::Pier,true);
    g.investigation.scene=16;
    for(int j=1;j<=6;j++){
        g.investigation.film.watch=j;g.investigation.age=2.3f;
        shot(L"bell-watch-"+std::to_wstring(j));
    }
    g.newGame(3468);g.mode=Mode::Title;
}
