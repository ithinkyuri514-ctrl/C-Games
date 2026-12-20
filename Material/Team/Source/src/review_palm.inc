template<class Capture>
void reviewPalm(sf::Game& g,Capture shot){
    using namespace sf;
    g.newGame(3468);
    for(int j=0;j<palm::scenes;j++){
        g.language=Language::Chinese;
        auto photo=[&](std::wstring n){
            g.roomBanner=g.toastTime=g.messageTime=g.questNoticeTime=g.shake=g.flash=0;
            g.crossing={};shot(L"bell-touch-"+std::to_wstring(j)+L"-"+n);
        };
        g.save.bell.home.returned=j>=3;g.save.bell.home.launched=j==4;
        for(int n=0;n<3;n++)g.save.bosses[n]=j>n;
        int x=j==1?2504:j==2?5064:127;
        g.enterRoom(0,float(x),448);g.spirit=false;g.update(1.f/60,{});
        g.time=2.1f;photo(L"bed");g.spirit=true;photo(L"space");g.spirit=false;
        auto& z=g.investigation;z={};z.page=bell::Page::Palm;z.item=j;z.age=1.75f;
        z.scene=0;photo(L"intro");
        z.scene=1;z.trace.rise=1;
        z.trace.ink[0]=palm::glyph(j,false).length*.53f;
        z.trace.ink[1]=palm::glyph(j,true).length*.57f;
        photo(L"gold");z.shade=true;photo(L"sea");
        g.language=Language::English;photo(L"en");
        z.trace.ink[0]=palm::glyph(j,false).length;
        z.trace.ink[1]=palm::glyph(j,true).length;
        z.scene=2;g.language=Language::Chinese;
        z.shade=false;photo(L"answer");
        z.shade=true;photo(L"blue");z.scene=3;photo(L"after");
        z={};
    }
    g.newGame(3468);g.language=Language::Chinese;
}
