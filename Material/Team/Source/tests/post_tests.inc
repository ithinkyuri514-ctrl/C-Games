void checkCirculation(){
    using namespace city;
    Game g;fresh(g);
    auto& j=g.save.city;j.unlocked=caseCount-1;
    std::set<std::string> names;
    for(int ch=0;ch<districtCount;ch++){
        CHECK(names.insert(dispatch(ch).sender.en).second&&names.insert(dispatch(ch).recipient.en).second);
        CHECK(!collectedMail(g,ch)&&!deliveredMail(g,ch));
    }
    for(unsigned seed=0;seed<3;seed++)for(int ch=0;ch<districtCount;ch++){
        int family=0,pact=0,parcel=0,worker=0;
        g.save.seed=3468+seed*177u;
        for(int leaf=0;leaf<casesPerDistrict;leaf++){
            j.current=ch*casesPerDistrict+leaf;
            buildDistrict(g);
            std::set<int> types;
            for(const auto& s:g.route.sites){
                family+=s.trial==Trial::Refuge;pact+=s.trial==Trial::Pact;
                parcel+=s.trial==Trial::Relay;worker+=s.trial==Trial::Witness;
                CHECK(types.insert(int(s.trial)).second);
            }
            if(leaf==reliefCase)CHECK(g.route.sites[reliefStop].trial==Trial::Pact);
            if(leaf==witnessCase(ch))CHECK(g.route.sites[witnessStop(ch)].trial==Trial::Witness);
            if(leaf==mailCase)CHECK(g.route.sites[mailStop].trial==Trial::Relay);
        }
        CHECK(family==1&&pact==1&&parcel==1&&worker==1);
    }
    // Recreate the former wire format rather than testing new -> new only.
    j.current=17;j.unlocked=17;
    j.oldStreets=18;j.book[4].complete=true;
    j.book[17].sites[4].flags=3;
    buildDistrict(g);const auto& prior=g.route.sites;
    std::vector<std::pair<Trial,int>> samples;
    for(auto& s:prior)samples.emplace_back(s.trial,s.right);
    auto blocks=g.rooms[roomIndex].tiles;
    std::ostringstream out;saveJournal(out,j);std::istringstream raw(out.str());
    std::string blank,first,rings;
    std::getline(raw,blank);std::getline(raw,first);std::getline(raw,rings);
    first=first.substr(0,first.rfind(' '));first.replace(0,7,"CHIMES");
    std::ostringstream priorFormat;priorFormat<<first<<"\n"<<raw.rdbuf();
    std::istringstream older(priorFormat.str());Journal legacy;
    CHECK(loadJournal(older,legacy));CHECK(legacy.oldStreets==18&&legacy.unlocked==17);
    j=legacy;buildDistrict(g);CHECK(g.rooms[roomIndex].tiles==blocks);
    for(int i=0;i<siteCount;i++)CHECK(std::make_pair(g.route.sites[i].trial,g.route.sites[i].right)==samples[i]);
    CHECK(j.book[17].sites[4].flags==3&&collectedMail(g,0));
    for(int bad:{-2,512,0}){
        j.stamps[8]=bad;std::ostringstream text;saveJournal(text,j);
        std::istringstream input(text.str());CHECK(!loadJournal(input,legacy));
    }
    std::cout<<"PASS three complete street plans, one named household and each contract once per ward, saved layout migration and invalid post seals\n";
}
void checkPost(){
    using namespace city;
    Game g;fresh(g);
    Input shift,leave,map,help;
    shift.shiftPressed=leave.interactPressed=map.mapPressed=help.harvestPressed=true;
    auto& j=g.save.city;j.unlocked=caseCount-1;
    int positions=0,turns=0,changes=0;
    for(int ch=0;ch<districtCount;ch++){
        int leaf=ch*casesPerDistrict+mailCase;
        j.current=leaf;
        for(int start=0;start<512;start++)for(int side=0;side<2;side++){
            j.stamps[ch]=start;g.spirit=side!=0;
            int steps=0;
            while(j.stamps[ch]){
                CHECK(++steps<=13);
                int command=sealHint(g);
                if(command==3){g.spirit=!g.spirit;continue;}
                CHECK(command!=0&&std::abs(command)<=2);
                int r=std::abs(command)==2?1:g.spirit?2:0;
                j.stamps[ch]=nudgeSeal(ch,j.stamps[ch],r,command>0?1:-1);
            }
            CHECK(sealHint(g)==0);++positions;
        }
        j.stamps[ch]=-1;
        j.page().accepted=true;
        enter(g,leaf,mailStop);g.enemies.clear();
        auto& s=g.route.sites[mailStop];CHECK(s.trial==Trial::Relay);
        Object post=special(g.room(),K::Neighbours,mailStop);CHECK(invisible(g,post));
        for(int k=0;k<3;k++){
            auto& task=s.tasks[k];CHECK(task.realm==(k==2?2:1));
            const auto& mark=special(g.room(),K::CaseTask,mailStop*16+k);
            g.spirit=k==2;
            face(g,mark);
            CHECK(achieved(g,mailStop,k)&&!fieldLine(g,mailStop,k).empty()&&g.message==fieldLine(g,mailStop,k));
        }
        CHECK(homeReady(g,mailStop)&&!invisible(g,post)&&collectedMail(g,ch)&&!deliveredMail(g,ch));
        face(g,post);CHECK(g.spirit&&g.route.panel==Panel::Post);
        CHECK(firesideName(g,mailStop).find(dispatch(ch).recipient.get(g.language))==0);
        g.update(frame,shift);CHECK(!g.spirit);
        CHECK(firesideName(g,mailStop).find(dispatch(ch).sender.get(g.language))==0);
        int coins=g.save.shards;
        for(int step=0;step<16&&sealPosition(g,ch);step++){
            if(step%2)click(g,83,290);else g.update(frame,help);
            int cause=sealHint(g);
            CHECK(g.route.sealHelp==cause);
            Input key;
            if(cause==3)key.shiftPressed=true;
            if(cause==1)key.rightPressed=true;
            if(cause==-1)key.leftPressed=true;
            if(cause==2)key.downPressed=true;
            if(cause==-2)key.upPressed=true;
            if(step%2)g.update(frame,key);
            else if(cause==3)click(g,239,290);
            else click(g,cause==1?118:cause==-1?80:cause==2?238:181,262);
            changes+=cause==3;turns++;
            if(step==0){
                int value=sealPosition(g,ch);
                g.update(frame,leave);
                Game saved;saved.continueGame();CHECK(sealPosition(saved,ch)==value);
                g.update(frame,map);CHECK(g.route.panel==Panel::Atlas);
                int sel=g.route.selection;
                if(ch%2)click(g,424,234);else g.update(frame,help);
                CHECK(g.route.panel==Panel::Post&&g.route.remembered==sel);
            }
        }
        CHECK(deliveredMail(g,ch)&&g.save.shards==coins+21);
        g.update(frame,help);click(g,126,261);
        g.update(frame,shift);g.update(frame,leave);
        CHECK(g.route.panel==Panel::Atlas&&g.save.shards==coins+21);
        Game restored;restored.continueGame();CHECK(deliveredMail(restored,ch));
        for(int i=0;i<4;i++){
            j.book[ch*10+reliefCase].sites[reliefStop].decisions=1+(i&1);
            j.book[ch*10+witnessCase(ch)].sites[witnessStop(ch)].decisions=1+int(i>=2);
            j.book[ch*10+9].accepted=true;
            enter(g,ch*10+9,9);
            const auto pos=std::find_if(g.enemies.begin(),g.enemies.end(),[&](const Enemy&e){return e.kind==13+ch;});
            CHECK(pos!=g.enemies.end());
            auto& p=g.player;
            p.x=pos->x-81;p.y=pos->y;p.hp=51;p.energy=0;p.flasks=0;p.invuln=0;
            callNeighbours(g);CHECK(!g.route.aidUsed);
            g.spirit=((i+ch)&1)!=0;
            p.hp=37;g.worldCooldown=0;g.dt=frame;
            bool side=g.spirit;
            g.updatePlayer(shift);CHECK(g.spirit!=side&&g.route.aidUsed);
            int hp=37+(side?26:0)+(i%2?14:0),energy=(side?0:45)+(i<2?14:0);
            CHECK(p.hp==hp&&p.energy>=energy&&p.energy<energy+1);
            CHECK(p.flasks==(i%2?0:1)&&p.invuln==(i<2?.8f:1.6f));
            p.hp=1;p.energy=0;callNeighbours(g);CHECK(p.hp==1&&p.energy==0);
        }
    }
    std::cout<<"PASS "<<positions<<" seal states, "<<turns<<" live input steps, "<<changes<<" changes, 12 letters, 48 court assists, no repeat rewards\n";
}
void checkHunters(){
    using namespace city;
    Game g;fresh(g);g.save.city.unlocked=119;
    int hunts=0,debts=0;
    for(int ch=0;ch<districtCount;ch++){
        bool hunt=false,debt=false;
        for(int leaf=0;leaf<10&&(!hunt||!debt);leaf++){
            enter(g,10*ch+leaf);g.route.panel=Panel::None;
            for(int i=0;i<siteCount;i++){
                auto& s=g.route.sites[i];auto& flags=g.save.city.page().sites[i];
                if(s.trial==Trial::Hunt&&!hunt){
                    Enemy e{};e.id=firstEnemy+foesPerSite*i+3;CHECK(marked(g,e.id));
                    for(int k=0;k<2;k++){
                        bool physical=s.tasks[k].realm==1;
                        flags.flags=uint16_t(1<<k);
                        CHECK(std::abs(weaponEffect(g,e,10,-1)-(physical?13:10))<.01f);
                        CHECK(std::abs(weaponEffect(g,e,10,3)-(physical?10:13))<.01f);
                    }
                    flags.flags=3;g.spirit=false;
                    auto first=fieldLine(g,i,1);flags.dead=8;
                    CHECK(!first.empty()&&fieldLine(g,i,1)!=first);
                    hunt=true;++hunts;
                }
                if(s.trial==Trial::Tithe&&!debt){
                    CHECK(!fieldLine(g,i,2).empty());debt=true;++debts;
                }
            }
        }
    }
    CHECK(hunts==12&&debts>=10);
    std::cout<<"PASS physical and elemental hunter assistance, pre/post victory accounts and liberated debtors\n";
}
