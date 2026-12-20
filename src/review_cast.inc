// Focused, repeatable character checks, before & after a delivered note.
template<class Take>
void reviewCompany(sf::Game& game,Take capture){
    using namespace sf;
    game.newGame(3468);
    auto fresh=game.save;
    for(int i=0;i<8;i++){
        std::wstring key=L"bell-cast-"+std::to_wstring(i)+L"-";
        game.save=fresh;
        int room=i==4?4:i==7?11:0;
        auto where=std::find_if(game.rooms[room].objects.begin(),game.rooms[room].objects.end(),[&](const Object& a){
            return a.kind==ObjectKind::Npc&&a.id==i;
        });
        if(where==game.rooms[room].objects.end())continue;
        for(int j=0;j<2;j++){
            bool shade=j==1;
            game.save=fresh;game.mode=Mode::Playing;game.spirit=shade;
            game.enterRoom(room,where->x-41,where->y);
            game.spirit=shade;game.nearObject=-1;
            game.crossing={};game.messageTime=game.roomBanner=game.toastTime=game.questNoticeTime=game.flash=0;
            game.language=Language::Chinese;
            auto name=[&](const std::wstring& k){capture(key+k+(shade?L"s":L"m"));};
            name(L"world");
            game.mode=Mode::Dialogue;game.selected=0;
            game.dialogueNode=0;game.npcId=i+8*(shade!=veil::shade(i));
            name(L"talk");
            game.language=Language::English;name(L"english");
            game.language=Language::Chinese;
            game.save.funerals.heard=game.save.funerals.relayed=255;
            if(game.npcId<8)game.dialogueNode=9;
            name(L"after");game.mode=Mode::Playing;name(L"done");
        }
    }
    game.newGame(3468);game.mode=Mode::Map;game.zoom=-1;
    game.save.visited.fill(true);
    game.save.funerals={};
    game.language=Language::Chinese;game.atlasSpirit=false;game.mapPortrait=false;
    capture(L"bell-visitors-world");
    Input album{};album.attackPressed=true;
    game.update(1.f/60,album);
    auto tour=veil::knownContacts(game,false);
    for(auto& a:tour){
        auto key=L"bell-sitter-"+std::to_wstring(a.spot.id)+L"-";
        game.zoom=a.region;game.mapRow=a.row;
        for(int j=0;j<2;j++){
            game.save.funerals={};
            game.atlasSpirit=j==1;
            auto name=[&](const std::wstring& k){capture(key+k+(j?L"s":L"m"));};
            game.language=Language::Chinese;name(L"page");
            game.language=Language::English;name(L"en");
            game.save.funerals.heard=game.save.funerals.relayed=255;
            game.save.funerals.returned=market::full;
            name(L"letter");
            game.language=Language::Chinese;name(L"sent");
        }
    }
    game.newGame(3468);game.mode=Mode::Title;
}
