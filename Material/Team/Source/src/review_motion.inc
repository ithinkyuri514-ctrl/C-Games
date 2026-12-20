// Offline review of the game's own animation and mix. Stream BGRX to a
// pipe so a test never has to leave a directory full of uncompressed frames.
// --take film first last audio.s16 [fps] [language] [maxTicks] [kitchenCorner]
// --take talk person startingRealm ...   Inspect both replies via Q.
// --take field person startingRealm ...  Movement, landing and attack.
// --take arms facingLeft startingRealm ...  One second per weapon, then a cast.
int takeFilm(sf::Game& game,sf::Renderer& screen,const std::vector<std::wstring>& args){
    using namespace sf;
    if(args.size()<6)return 2;
    const bool talk=args[2]==L"talk",field=args[2]==L"field",arms=args[2]==L"arms";
    const int film=talk||field||arms?0:std::stoi(args[2]),first=std::stoi(args[3]),last=std::stoi(args[4]);
    int fps=args.size()>6?std::stoi(args[6]):30;
    int limit=args.size()>8?std::clamp(std::stoi(args[8]),1,36000):21600;
    if(fps!=15&&fps!=20&&fps!=30&&fps!=60)return 2;
    if(talk||field||arms){if(first<0||first>=(arms?2:8)||last<0||last>1)return 2;}
    else if(film<0||film>=harbor::Alarm||first<0||first>last||last>=harbor::length(film))return 2;
    HANDLE out=GetStdHandle(STD_OUTPUT_HANDLE);
    if(!out||out==INVALID_HANDLE_VALUE||GetFileType(out)!=FILE_TYPE_PIPE)return 3;
    std::ofstream wave(std::filesystem::path(args[5]),std::ios::binary);
    if(!wave)return 3;
    game.newGame(3468);
    game.language=args.size()>7&&args[7]==L"en"?Language::English:Language::Chinese;
    game.reducedMotion=false;game.muted=false;
    game.sounds.clear();
    if(talk||field||arms){
        int room=first==4?4:first==7?11:0;
        auto& items=game.rooms[room].objects;
        auto at=std::find_if(items.begin(),items.end(),[&](const Object& object){
            return object.kind==ObjectKind::Npc&&object.id==(arms?0:first);
        });
        if(at==items.end())return 6;
        game.enterRoom(room,arms?772.f:at->x-32,arms?352.f:at->y);
        game.spirit=last!=0;game.mode=Mode::Playing;
        game.crossing={};game.investigation={};
        game.messageTime=game.roomBanner=game.toastTime=game.questNoticeTime=game.flash=0;
        if(arms){
            game.enemies.clear();
            game.player.facing=first?-1:1;
        }
        if(talk){
            game.mode=Mode::Dialogue;game.selected=0;
            game.dialogueNode=0;game.npcId=first+8*(game.spirit!=veil::shade(first));
        }
    }else{
        game.save.bell.home.cut=first;
        if(args.size()>9)game.save.bell.home.corner=std::clamp(std::stoi(args[9]),0,2);
        harbor::play(game,film,false);
    }
    Audio mixer(Audio::Mode::Offline);
    auto& s=game.investigation;
    std::array<int16_t,736> stereo{};
    int printed=0;
    for(int k=0;k<limit;k++){
        if(arms&&k%60==0&&k/60<pack::weaponCount)game.player.weapon=Weapon(k/60);
        if(k%(60/fps)==0){
            screen.render(game);
            DWORD wrote=0,n=DWORD(screen.pixels.size()*sizeof(uint32_t));
            if(!WriteFile(out,screen.pixels.data(),n,&wrote,nullptr)||wrote!=n)return 4;
            ++printed;
        }
        mixer.setAmbient(game);
        for(auto& e:game.sounds)mixer.play(e.id,e.volume);
        game.sounds.clear();
        int samples=(k+1)*22050/60-k*22050/60;
        mixer.renderStereo(stereo.data(),samples);
        wave.write(reinterpret_cast<const char*>(stereo.data()),samples*4);
        Input keys{};
        if(talk){
            keys.shiftPressed=k==6*60;
            game.update(1.f/60,keys);
            if(k>=12*60-1)break;
            continue;
        }
        if(arms){
            keys.attackPressed=keys.attack=k/60<pack::weaponCount&&k%60==19;
            keys.castPressed=k==60*pack::weaponCount+19;
            keys.up=keys.castPressed||(keys.attack&&game.player.weapon==Weapon::StormRod);
            game.update(1.f/60,keys);
            if(k>=(pack::weaponCount+1)*60-1)break;
            continue;
        }
        if(field){
            keys.right=(k>=43&&k<139)||(k>=220&&k<288);
            keys.left=k>299&&k<383;
            keys.jumpPressed=k==67||k==225;keys.jump=k>=67&&k<80;
            keys.attackPressed=k==144||k==196||k==242||k==403;keys.attack=keys.attackPressed;
            keys.dashPressed=k==317;
            keys.shiftPressed=k==290||k==416;
            game.update(1.f/60,keys);
            if(k>=8*60-1)break;
            continue;
        }
        auto act=harbor::current(game).act;
        if(act==harbor::Act::Walk){
            keys.right=s.age>.46f&&s.film.x<700;
            keys.interactPressed=s.age>6.34f&&s.film.x>=700;
        }
        if((act==harbor::Act::Guess||act==harbor::Act::Request)&&s.age>3.6f)keys.enterPressed=true;
        if(act==harbor::Act::Look){
            keys.shiftPressed=s.age>1.66f&&!s.shade;
            keys.enterPressed=s.age>4.21f;
        }
        if(act==harbor::Act::Breathe&&s.age>.96f)keys.interact=true;
        if(act==harbor::Act::Steer){
            if(!s.film.sailing&&s.age>1.1f)keys.enterPressed=true;
            keys.shiftPressed=(s.film.run>=.28f&&s.film.run<.63f)!=s.shade;
        }
        game.update(1.f/60,keys);
        if(s.page!=bell::Page::Opening||s.item!=film||s.scene>last)break;
    }
    wave.flush();return printed&&wave?0:5;
}
