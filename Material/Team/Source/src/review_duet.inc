template<class Capture>
void reviewDuet(sf::Game& g,Capture shot){
    using namespace sf;
    g.newGame(3468);
    for(int d=0;d<duet::districts;d++){
        g.language=Language::Chinese;
        auto& stop=duet::house(d);
        auto photo=[&](std::wstring n){
            g.roomBanner=g.toastTime=g.messageTime=g.questNoticeTime=g.shake=g.flash=0;
            g.crossing={};shot(L"bell-choir-"+std::to_wstring(d)+L"-"+n);
        };
        auto stand=[&](int x,int y){
            g.spirit=false;g.enterRoom(0,float(x),float(y));g.update(1.f/60,{});
        };
        stand(stop.light.x(d),stop.light.y());
        g.time=3.25f;photo(L"upper");g.spirit=true;photo(L"shade");
        g.spirit=false;duet::strike(g);g.spirit=true;g.veilCrossed();
        g.player.x+=62;g.player.y-=29;
        g.refrain.waiting=false;g.refrain.remaining=.218f;g.refrain.answer=2.42f;g.refrain.hall=d;
        photo(L"echo");g.save.bell.choirs|=1<<d;
        stand(stop.center(d),42*Tile);g.spirit=true;photo(L"on");
        stand(stop.center(d),54*Tile);g.time=4.1f;
        g.refrain.rising=.23f;photo(L"mid");g.spirit=true;photo(L"middle");
        stand(stop.center(d),stop.bed*Tile);g.time=2.17f;
        photo(L"low");g.spirit=true;photo(L"below");
        stand(stop.center(d),59*Tile);g.mode=Mode::Map;g.zoom=-1;g.atlasSpirit=false;
        photo(L"map");g.mode=Mode::Playing;
        if(duet::lip(d)<42){
            stand(stop.center(d),duet::lip(d)*Tile);
            g.cameraY=172;g.time=1.84f;
            photo(L"cellar");g.spirit=true;photo(L"crypt");
            stand(stop.center(d),34*Tile);
            g.cameraY=304;g.time=2.56f;photo(L"throat");
        }
        stand(1280*d+345,448);g.cameraX=float(1280*d);g.cameraY=0;
        g.nearObject=-1;g.time=1.37f;photo(L"surface");g.spirit=true;photo(L"veil");
        stand(1280*d+834,448);g.cameraX=float(1280*d+320);g.cameraY=0;
        g.nearObject=-1;g.time=2.18f;photo(L"street");g.spirit=true;photo(L"night");
    }
    for(int j=0;j<arc::count;j++){
        auto& bridge=arc::bridges[j];
        for(bool shade:{false,true}){
            int x=(bridge.start()+bridge.end())/2;
            g.language=Language::Chinese;g.spirit=shade;
            g.enterRoom(0,float(x),bridge.at(float(x),shade));
            for(int f=0;f<43;f++)g.update(1.f/60,{});
            g.roomBanner=g.toastTime=g.messageTime=g.questNoticeTime=g.shake=g.flash=0;
            g.crossing={};g.time=4.71f;
            shot(L"bell-arch-"+std::to_wstring(j)+(shade?L"-veil":L"-day"));
        }
    }
    g.language=Language::Chinese;g.newGame(3468);
}
