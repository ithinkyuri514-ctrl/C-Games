template<class Capture>
void reviewRoof(sf::Game& g,Capture shot){
    using namespace sf;
    g.newGame(3468);
    for(int d=0;d<8;d++){
        g.language=Language::Chinese;
        auto& stop=loft::place(d);
        auto photo=[&](std::wstring n){
            g.roomBanner=g.toastTime=g.messageTime=g.questNoticeTime=g.shake=g.flash=0;
            g.crossing={};shot(L"bell-roof-"+std::to_wstring(d)+L"-"+n);
        };
        auto stand=[&](int x,int y){
            g.spirit=false;g.enterRoom(0,float(x),float(y));g.update(1.f/60,{});
        };
        if(d<7){
            stand(loft::x(d,stop.air[0].col),stop.air[0].low*Tile);
            g.time=2.51f;photo(L"eave");g.spirit=true;photo(L"edge");
            for(int i=1;i<=3;i++){
                auto& a=stop.air[i];int py=(a.low+a.high)*8;
                stand(a.x(d,py),py);g.time=1.87f;
                g.kite.unfolded=true;g.kite.vent=i;g.player.grounded=false;g.player.vy=-173;
                g.spirit=a.wind==loft::Moon;
                photo(i==1?L"sail":i==2?L"dive":L"wind");
            }
            g.kite={};stand(loft::x(d,stop.nest.col)-31,stop.nest.row*16);
            g.time=2.57f;photo(L"high");g.spirit=true;photo(L"ghost");
            g.mode=Mode::Map;g.zoom=-2;g.atlasSpirit=true;photo(L"map");g.atlasSpirit=false;g.language=Language::English;photo(L"chart");g.language=Language::Chinese;
            g.atlasSpirit=false;g.mode=Mode::Playing;
        }
        g.save.bell.mail|=1<<d;
        auto& z=g.investigation;z={};z.page=bell::Page::Letter;z.item=d;z.age=2.86f;
        photo(L"front");z.scene=1;photo(L"back");
        z.shade=true;photo(L"light");
        g.language=Language::English;z.shade=false;photo(L"en");z.scene=0;photo(L"en2");
        z={};
    }
    g.language=Language::Chinese;g.newGame(3468);
}
