template<class Capture>
void reviewTow(sf::Game& g,Capture shot){
    using namespace sf;
    g.newGame(3468);
    for(int k=0;k<tow::count;k++){
        g.language=Language::Chinese;
        auto& site=tow::place(k);
        auto& b=g.investigation;
        auto photo=[&](std::wstring n){
            g.roomBanner=g.toastTime=g.messageTime=g.questNoticeTime=g.shake=g.flash=0;
            g.crossing={};shot(L"bell-branch-"+std::to_wstring(k)+L"-"+n);
        };
        g.spirit=false;
        g.enterRoom(0,float(site.tx*Tile+8),float(site.ty*Tile));
        g.update(1.f/60,{});photo(L"door");
        g.spirit=true;g.update(1.f/60,{});photo(L"veil");
        tow::enter(g,k);g.update(1.f/60,{});photo(L"camp");
        g.line.clock=2.6f;
        auto m=g.room().spans[0];
        int y=tow::floorAt(k,m.a.x/16)*16;
        g.enterRoom(tow::room,float(m.a.x),float(y));
        g.update(1.f/60,{});photo(L"a");
        g.player.y=float(m.a.y);g.line.cast.hooked=0;g.line.cast.arrived=true;
        g.cameraY=std::max(0.f,float(m.a.y)-312);
        photo(L"hold");
        g.line.cast={};
        g.spirit=true;g.enterRoom(tow::room,float(m.b.x),float(m.b.y));
        g.save.bell.towpath.lights[k]=1;
        g.update(1.f/60,{});photo(L"b");
        g.cameraX=std::clamp(m.b.x-520.f,0.f,g.room().w*16-960.f);
        g.cameraY=std::max(0.f,float(m.b.y)-288);
        g.line.cast.after=.43f;g.line.cast.trail=0;photo(L"cross");
        g.line.cast={};
        m=g.room().spans[1];
        g.player.x=float(m.a.x);g.player.y=float(m.a.y);
        g.cameraX=std::clamp(m.a.x-490.f,0.f,g.room().w*16-960.f);
        g.cameraY=std::clamp(m.a.y-305.f,0.f,g.room().h*16-540.f);
        g.nearObject=-1;
        g.spirit=false;photo(L"mid");g.spirit=true;photo(L"ghost");
        g.mode=Mode::Map;g.zoom=-1;g.atlasSpirit=true;photo(L"map");
        g.language=Language::English;g.atlasSpirit=false;photo(L"chart");
        g.mode=Mode::Playing;g.language=Language::Chinese;g.spirit=false;
        b={};b.age=2.7f;b.page=bell::Page::Keepsake;b.item=k;b.examined=true;
        g.save.bell.home.keepsakes|=tow::flag(k);
        photo(L"memory");g.language=Language::English;photo(L"memory-en");
        g.save.bell.home.keepsakes=0;b={};tow::leave(g,false);
    }
    g.language=Language::Chinese;
    g.newGame(3468);
}
