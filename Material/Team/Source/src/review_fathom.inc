template<class Capture>
void reviewShore(sf::Game& g,Capture shot){
    using namespace sf;
    g.newGame(3468);
    for(int d=0;d<tide::bays;d++){
        g.language=Language::Chinese;
        auto take=[&](std::wstring n){
            g.roomBanner=g.toastTime=g.messageTime=g.questNoticeTime=g.shake=g.flash=0;
            g.crossing={};shot(L"bell-shore-"+std::to_wstring(d)+L"-"+n);
        };
        tide::knock(g,d);
        auto lamp=[&](int index){
            for(auto& o:g.room().objects)
                if(o.kind==ObjectKind::BellShell&&o.id==d*8+index)return o;
            return Object{};
        };
        auto visit=[&](int pos){
            auto o=lamp(pos);
            g.spirit=false;
            g.enterRoom(0,o.x,o.y);g.update(1.f/60,{});
        };
        visit(0);take(L"west");g.spirit=true;take(L"echo");
        Input z;z.linePressed=true;g.update(1.f/60,z);
        for(int i=0;i<108;i++)g.update(1.f/60,{});
        take(L"rise");g.language=Language::English;take(L"en");g.language=Language::Chinese;
        auto& route=fathoms::route(d);
        auto& q=route.lanterns[2];
        g.spirit=q.shade;g.player.x=q.x(d,1)-47;g.player.y=q.y(1)+11;g.dive.carried=2;
        g.cameraX=std::clamp(g.player.x-ScreenW*.42f,0.f,float(g.room().w*16-ScreenW));
        g.cameraY=std::min(float(g.room().h*16-ScreenH),g.player.y-250);
        g.nearObject=-1;
        take(L"high");
        visit(tide::lamps(d)/2);take(L"centre");
        g.spirit=true;take(L"shade");
        visit(tide::lamps(d)-1);take(L"east");g.spirit=true;take(L"last");
        g.save.song.glass|=1u<<d;take(L"trace");
        g.save.song.touched[d]^=tide::goal(d)^tide::lights(g.save.song,d);take(L"free");
        visit(tide::lamps(d)/2);take(L"relit");
        g.spirit=true;take(L"moon");
    }
    for(int k=0;k<3;k++){
        g.spirit=false;g.enterRoom(0,float((150+160*k)*16+8),448);g.enemies.clear();g.update(1.f/60,{});
        g.roomBanner=g.toastTime=g.messageTime=g.questNoticeTime=0;g.crossing={};
        shot(L"bell-grate-"+std::to_wstring(k));
    }
    g.newGame(3468);g.mode=Mode::Title;
}
