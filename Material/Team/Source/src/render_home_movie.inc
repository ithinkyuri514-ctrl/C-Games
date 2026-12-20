void tellAfternoon(Renderer& r,const Game& g,int k);
struct HomeFilm:JournalArt {
    using Lens=harbor::Lens;
    using Act=harbor::Act;
    const bell::State& s;
    const harbor::Shot& f;
    static constexpr C black=0x080b18,warm=0xffdfa2,dim=0x9dadbd;
    HomeFilm(Renderer& surface,const Game& game):JournalArt(surface,game),s(game.investigation),f(harbor::current(game)){}
    void draw(){
        r.clear(black);
        float now=g.reducedMotion?(f.lens==Lens::Bridge?1.9f:2.74f):s.age;
        HomeSet h(r,now);
        bool last=s.item==harbor::Pier;
        switch(f.lens){
        case Lens::Kitchen:case Lens::Teacup:case Lens::Corner:case Lens::Place:case Lens::Later:
            LandingHouse(r,g,now).draw(f.lens);break;
        case Lens::Bridge:h.bridge();break;
        case Lens::Drift:h.below(false,false);break;
        case Lens::Beacon:h.road(false);break;
        case Lens::FarBank:h.road(true);break;
        case Lens::Fare:h.guessAgain(g,true);break;
        case Lens::Crossing:h.crosswalk(s);break;
        case Lens::Passenger:h.ferry();break;
        case Lens::Crown:h.below(false,true,last);break;
        case Lens::Catch:h.below(true,false);break;
        case Lens::Workers:AlarmArt(r,g).underground();break;
        case Lens::Cylinder:AlarmArt(r,g).recorder();break;
        case Lens::Scraper:h.table(false,false,false,false);break;
        case Lens::Haul:
            if(s.item==harbor::Hull)h.table(false,false,true,false);
            else{h.table(false,false,false,false);Carving{{r,478,198,10,1}}.token(true,true);}
            break;
        case Lens::DryDock:h.alone();break;
        case Lens::Yard:
            if(s.item==harbor::Launch)h.shed(true,true);
            else h.guessAgain(g,false);
            break;
        case Lens::Pulse:h.sickbed(g,false,true);break;
        case Lens::Ceiling:h.sickbed(g,false,false);break;
        case Lens::Breath:h.sickbed(g,true,false);break;
        case Lens::Wake:h.answerAtDawn(g,true);break;
        case Lens::Letter:
            if(s.scene==20&&harbor::keepsake(g)>=0)tellAfternoon(r,g,harbor::keepsake(g));
            else if(s.scene==20)h.shed(true,true);
            else h.ferry();
            break;
        case Lens::Meet:case Lens::Turn:case Lens::Face:case Lens::Pair:
            if(last&&s.scene==15){
                h.table(false,false,false,false);
                Carving{{r,-4,15,3,1}}.apricotName(g.reducedMotion?6.f:now);
            }else h.closeUp(g,f.lens!=Lens::Face);
            break;
        case Lens::Palm:case Lens::Wrist:
            h.table(true,!last,false,false,s.scene==harbor::heart-1);break;
        case Lens::Needle:case Lens::Pull:{
            h.below(false,false);
            r.blend(0,15,960,394,black,.67f);
            Carving a{{r,12,43,3,1}};
            if(f.lens==Lens::Needle){
                a.open(2,true,false);
                Carving{{r,457,231,3,1}}.token(false,true);
                r.glow(460,232,123,Teal,.32f);
            }else{
                a.open(1+int(10*s.film.warmth),true,false);
                a.tracing(160,59,true);
                r.blend(0,0,960,405,0xffddb1,std::min(1.f,s.film.warmth*s.film.warmth));
            }
            break;}
        case Lens::Grip:h.answerAtDawn(g,false);break;
        case Lens::Slip:h.launch(false,false);break;
        case Lens::Sail:h.launch(false,true);break;
        case Lens::Course:MorningChannel(r,g,now).draw();break;
        case Lens::WakeLine:h.launch(true,true);break;
        case Lens::Cup:h.table(false,false,false,true);break;
        }
        r.rect(0,0,960,35,black);
        for(int row=0;row<103;row++)r.blend(0,284+row,960,1,black,std::pow(row/103.f,1.65f));
        r.rect(0,387,960,155,black);
        if(!g.reducedMotion&&s.age<.36f)r.blend(0,0,960,540,black,.93f*std::clamp(1.f-s.age/.36f,0.f,1.f));
    }
    void caption(){
        int n=harbor::length(s.item);
        const bool choice=f.act==Act::Guess||f.act==Act::Request;
        C head=s.shade?Gold:Teal;
        Carving{{r,40,15,1,1}}.token(false,s.item<harbor::Launch);
        txt(69,zh?6:9,w(harbor::title(s.item)),warm);
        int gap=std::min(24,261/n);
        for(int j=0;j<n;j++){
            int x=603-(n-j)*gap;
            box(x,12,gap-3,2,0x434155);
            if(j<=s.scene)box(x,12,j==s.scene?std::clamp(int((gap-3)*(f.act==Act::Steer?s.film.run:s.age/f.duration)),2,gap-3):gap-3,2,Gold);
        }
        std::string who=w(f.voice);
        if(f.act==Act::Walk)who=s.shade?tr("现世   /   守夜的人","MATTER   /   BEDSIDE"):tr("灵界   /   渡口","SPIRIT   /   PIER");
        if(f.act==Act::Look){
            who=s.shade?tr("现世   /   今夜","MATTER   /   TONIGHT"):tr("灵界   /   十三年前","SPIRIT   /   THIRTEEN YEARS AGO");
            for(int j=0;j<3;j++)uiButton(29+j*196,289,189,26,std::to_string(j+1)+"  "+harbor::nook(g,j),s.selection==j);
        }
        int header=f.act==Act::Look?237:247;
        txt(38,header,who,head);
        int a=50+r.textWidth(who);
        ln(a,header+6,597,header+6,0x4c3a43);gem(598,header+6,2,Gold);
        auto lines=wrapped(r,557,harbor::line(g));
        int y0=f.act==Act::Look?255:choice?263:270;
        for(auto& line:lines){txt(38,y0,line,0xffe9ca);y0+=16;}
        if(choice)for(int j=0;j<3;j++)
            uiButton(29+j*196,279,189,32,std::to_string(j+1)+"  "+harbor::option(g,j),s.selection==j);
        if(s.item==harbor::Pier&&s.scene==19&&tow::finished(g)>1){
            auto name=w(tow::place(harbor::keepsake(g)).name);
            uiButton(156,295,42,22,"<",false);
            uiButton(199,295,242,22,tr("提起   ","Recall   ")+name,true);
            uiButton(442,295,42,22,">",false);
        }
        ln(30,320,609,320,0x282b40);
        std::string current=s.paused?tr("空格   继续","SPACE   PLAY"):tr("空格   暂停","SPACE   PAUSE");
        std::string go=choice?tr("E   确定","E   CONFIRM"):tr("E   下一幕","E   NEXT");
        if(f.act==Act::Walk){
            go=s.shade?tr("E   转身","E   TURN"):s.film.x>=700?tr("E   坐到她身边","E   SIT BESIDE HER"):tr("A D   走动    E   自动走","A D   WALK   E   AUTO");
            if(!s.paused)current=s.shade?tr("Q   回到渡口","Q   RETURN TO PIER"):tr("Q   听见现世","Q   HEAR MATTER");
        }else if(f.act==Act::Look){
            go=s.shade?tr("E   讲给棠听","E   TELL TANG"):tr("E   带她回家","E   SHOW HER");
            current=s.shade?tr("Q   再看从前","Q   THEN"):tr("Q   看看现在","Q   NOW");
            txt(404,332,tr("A D   环顾","A D   LOOK"),Teal);
        }else if(f.act==Act::Steer){
            go=s.film.autoWalk?tr("E   自己掌舵","E   MANUAL"):tr("E   自动掌舵","E   AUTO STEER");
            current=s.paused?tr("空格   出发","SPACE   RESUME"):tr("A  D   掌舵","A D   STEER");
            txt(405,332,tr("Q   引航","Q   GUIDE"),Teal);
        }else if(f.act==Act::Breathe){
            go=tr("Q   握紧她的手","Q   SQUEEZE HER HAND");
            current=tr("或按 E 回到现世","OR E   RETURN TO MATTER");
        }
        txt(37,332,go,f.act==Act::Read?dim:warm);
        r.centered(332,current,s.paused?Gold:dim);
        txt(533,332,tr("ESC   跳过","ESC   SKIP"),dim);
        if(s.film.skip){
            r.blend(0,0,640,360,black,.78f);
            box(124,127,392,104,0x513745);box(125,128,390,102,0x10172a);
            r.centered(140,tr("直接回到现世？","RETURN DIRECTLY TO MATTER?"),warm);
            r.centered(162,tr("之后可在航行日志里回看这段重逢。","You can revisit this meeting in the logbook."),dim);
            uiButton(149,186,162,30,tr("ESC   留在这里","ESC   STAY"),false);
            uiButton(326,186,166,30,tr("E   跳过余下剧情","E   SKIP TO END"),true);
        }
    }
};
