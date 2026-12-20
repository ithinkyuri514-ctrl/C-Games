// Exercise the world through its interaction radius (including the dimension
// and release edge) so a painted doorway with no reachable prompt fails.
const Object& special(const Room&r,K kind,int id,int tag=-1){
    for(auto& o:r.objects)if(o.kind==kind&&o.id==id&&(tag<0||o.targetRoom==tag))return o;
    throw std::runtime_error("Missing witness or door "+std::to_string(r.id)+" / "+std::to_string(id));
}
void face(Game&g,Object o,bool use=true){
    g.player.x=o.x;g.player.y=o.y;g.player.vx=g.player.vy=0;g.player.dashTime=0;
    g.player.invuln=1;g.stairway=Stairway{};
    if(g.blocked(g.player.rect()))std::cerr<<"Blocked object "<<g.roomId<<" kind "<<int(o.kind)<<" id "<<o.id<<" tag "<<o.targetRoom<<" at "<<o.x<<","<<o.y<<"\n";
    CHECK(!g.blocked(g.player.rect()));
    g.update(frame,{});
    if(g.nearObject<0||g.room().objects[g.nearObject].kind!=o.kind)std::cerr<<"Prompt "<<int(o.kind)<<"."<<o.id<<" at "<<o.x<<","<<o.y<<" room "<<g.roomId<<" actual "<<g.nearObject<<"\n";
    CHECK(g.nearObject>=0);
    auto& offered=g.room().objects[g.nearObject];CHECK(offered.kind==o.kind&&offered.id==o.id);
    if(use){Input e;e.interactPressed=true;g.update(frame,e);}
}
void checkWitnesses(){
    Game g;fresh(g);
    Input confirm;confirm.enterPressed=true;
    Input q;q.shiftPressed=true;
    for(int i=0;i<8;i++){
        int area=i==4?4:i==7?11:0;
        auto o=special(g.rooms[area],K::Npc,i);
        g.spirit=!veil::shade(i);g.enterRoom(area,o.x,o.y);g.enemies.clear();
        face(g,o);CHECK(g.mode==Mode::Dialogue&&g.npcId==8+i);
        std::string name=dialogueView(g).speaker;
        auto original=dialogueView(g).text;
        CHECK(dialogueView(g).options.size()==2);
        auto prior=g.save.funerals.heard;auto supplies=g.save.bag.stock;
        g.selected=1;g.update(frame,q);
        CHECK(g.mode==Mode::Dialogue&&g.spirit==veil::shade(i)&&g.npcId==i&&g.selected==0);
        CHECK(dialogueView(g).speaker!=name&&g.dialogueNode==0);
        click(g,83,123);
        CHECK(g.spirit!=veil::shade(i)&&g.npcId==8+i&&g.selected==0&&dialogueView(g).speaker==name);
        CHECK(g.save.funerals.heard==prior&&g.save.bag.stock==supplies);
        wait(g,36);CHECK(g.mode==Mode::Dialogue&&g.worldCooldown==0);
        g.update(frame,confirm);CHECK(g.mode==Mode::Playing);
        CHECK((g.save.funerals.heard&(1<<i))&&g.save.trackedQuest==13);
        auto letter=trackedQuest(g);
        CHECK(letter.id==13&&letter.realm==1+int(veil::shade(i))&&letter.targetRoom==area);
        CHECK(letter.targetX==o.x&&letter.targetY==o.y);
        g.update(frame,q);CHECK(g.spirit==veil::shade(i)&&g.crossing.kind==Passage::Veil);
        face(g,o);CHECK(g.npcId==i&&dialogueView(g).speaker!=name);
        auto options=dialogueView(g).options;
        int before=g.save.shards;
        click(g,288,222+(int(options.size())-2)*(options.size()>5?18:22));
        CHECK(g.dialogueNode==9&&g.save.shards==before+16&&!dialogueView(g).text.empty());
        g.update(frame,confirm);CHECK(g.dialogueNode==0);
        auto pending=g.save.funerals.relayed;
        click(g,92,298);CHECK(g.npcId==8+i&&g.dialogueNode==0&&dialogueView(g).options.size()==1);
        g.update(frame,q);CHECK(g.npcId==i&&g.save.shards==before+16&&g.save.funerals.relayed==pending);
        CHECK(g.dialogueNode==0);
        CHECK(dialogueView(g).options.size()+1==options.size());
        auto greeting=dialogueView(g).text;
        // Enter the host's first topic, then select the follow-up through the UI.
        g.update(frame,confirm);CHECK(g.dialogueNode==1&&dialogueView(g).options.size()==3);
        click(g,288,244);CHECK(g.dialogueNode==5);
        auto first=dialogueView(g).text;
        g.save.funerals.farewell=255;
        auto after=dialogueView(g).text;
        CHECK(first!=after&&first!=greeting&&!first.empty()&&!after.empty());
        g.update(frame,confirm);CHECK(g.dialogueNode==0);
        if(i!=5)CHECK(dialogueView(g).text==after);
        g.save.funerals.farewell=0;
        CHECK(dialogueView(g).text==greeting);
        g.npcId=i+8;
        auto response=dialogueView(g);CHECK(!response.text.empty()&&response.text!=original&&response.options.size()==1);
        g.mode=Mode::Playing;
    }
    CHECK(g.save.funerals.relayed==255);
    Game restored;restored.continueGame();CHECK(restored.save.funerals.relayed==255);
    auto merchant=special(g.rooms[0],K::Merchant,0);
    g.spirit=false;g.enterRoom(0,merchant.x,merchant.y);face(g,merchant);CHECK(g.mode==Mode::Shop);
    g.mode=Mode::Playing;g.spirit=true;
    g.interact();CHECK(g.mode==Mode::Playing);CHECK(city::invisible(g,merchant));
    g.update(frame,{});CHECK(g.nearObject<0||g.room().objects[g.nearObject].kind!=K::Merchant);
    city::enter(g,0,0);g.route.panel=city::Panel::None;g.enemies.clear();
    for(int ch=0;ch<city::districtCount;ch++){
        using city::Panel;
        g.save.city.unlocked=city::caseCount-1;
        city::enter(g,ch*10,0);g.route.panel=Panel::None;g.enemies.clear();
        auto& file=g.save.funerals;
        const auto& line=city::testimony(ch);
        const auto seat=special(g.room(),K::Witness,0);
        g.spirit=true;face(g,seat);CHECK(g.route.panel==Panel::Echo);
        CHECK(std::string(line.voice.en)!=city::district(ch).witness.en);
        int saved=file.witnessed;auto loot=g.save.bag.stock;
        click(g,87,160);CHECK(!g.spirit&&g.route.panel==Panel::Talk);
        g.update(frame,q);CHECK(g.spirit&&g.route.panel==Panel::Echo&&saved==file.witnessed&&g.save.bag.stock==loot);
        wait(g,36);CHECK(g.route.panel==Panel::Echo);
        g.update(frame,confirm);CHECK(file.witnessed&(1<<ch));
        g.update(frame,q);CHECK(!g.spirit);
        face(g,seat);CHECK(g.route.panel==Panel::Verify);
        click(g,104,194);CHECK(g.spirit&&g.route.panel==Panel::Echo);
        g.update(frame,q);CHECK(!g.spirit&&g.route.panel==Panel::Verify&&!(file.verified&(1<<ch)));
        click(g,251,192+31*((line.answer+1)%3));CHECK(g.route.answerFailed&&!(file.verified&(1<<ch)));
        click(g,251,192+31*line.answer);CHECK((file.verified&(1<<ch))&&g.route.panel==Panel::Signed);
        g.update(frame,confirm);CHECK(g.route.panel==Panel::Talk);
        g.route.panel=Panel::None;
        int qty=g.save.bag.stock[pack::Cinder];
        g.spirit=true;face(g,seat);g.update(frame,confirm);
        g.spirit=false;face(g,seat);CHECK(g.route.panel==Panel::Talk);
        CHECK(g.save.bag.stock[pack::Cinder]==qty);
    }
    g.writeSave();
    Game copy;copy.continueGame();CHECK(copy.save.funerals.verified==4095);
    auto records=journalEntries(copy);
    CHECK(lorePages(records,2).size()==8&&lorePages(records,3).size()==12);
    auto witness=lorePages(records,3);
    copy.lorePage=witness[11];copy.mode=Mode::Codex;
    Input index;index.harvestPressed=true;
    copy.update(frame,index);CHECK(copy.loreIndex&&copy.loreSection==3&&copy.loreCursor==11);
    click(copy,72,315);CHECK(copy.loreCursor==0);
    click(copy,228,135);CHECK(!copy.loreIndex&&copy.lorePage==witness[1]);
    click(copy,309,315);CHECK(copy.loreIndex);
    click(copy,280,76);CHECK(copy.loreSection==2&&copy.loreCursor==0);
    copy.update(frame,confirm);CHECK(!copy.loreIndex&&copy.lorePage==lorePages(records,2)[0]);
    click(copy,589,43);CHECK(copy.mode==Mode::Playing&&!copy.loreIndex);
    std::cout<<"PASS twelve witnesses verified across realms, including retries and one-time rewards.\n";
    std::cout<<"PASS eight crossed letters, spirit hosts, empty stalls, absent witnesses and durable quest targets\n";
}
void checkSevenNames(){
    Game g;fresh(g);auto& m=g.save.funerals;
    using namespace wake;
    auto use=[&](Sign type){face(g,special(g.room(),K::Vigil,m.current,int(type)));};
    Input e,esc,key;e.enterPressed=true;esc.escPressed=true;key.memorialPressed=true;
    std::array<int,count> permutation{{0,3,6,4,2,5,1,7}};
    int base=g.save.checkpointRoom;
    for(int i:permutation){
        auto& a=path(i);auto door=special(g.rooms[a.from],K::Vigil,i);
        g.spirit=false;g.enterRoom(a.from,door.x,door.y);
        CHECK(g.player.x==door.x);face(g,door);
        CHECK(active(g)&&m.current==i&&g.room().spawns.size()==13&&g.enemies.size()==13);
        CHECK(g.save.checkpointRoom==base&&g.roomBanner>0&&!g.blocked(g.player.rect()));
        CHECK(g.crossing.age==0&&g.crossing.duration>.3f);
        CHECK(waiting(g)&&quest(g).targetRoom==room);
        for(auto& foe:g.enemies){
            if(g.blocked(foe.rect()))std::cerr<<"Spawn in stone "<<i<<"."<<foe.id<<" at "<<foe.x<<","<<foe.y<<"\n";
            CHECK(!g.blocked(foe.rect()));
        }
        for(int y=1;y<g.room().h-1;y++)for(int x=1;x<g.room().w-1;x++)if(g.room().at(x,y)==T::Water){
            for(auto k:{g.room().at(x-1,y),g.room().at(x+1,y),g.room().at(x,y+1)})CHECK(k==T::Stone||k==T::Water);
        }
        auto& keeper=g.enemies.back();g.damageEnemy(keeper,9900);
        CHECK(keeper.hp==keeper.maxHp&&!keeper.dead);
        use(Sign::Witness);CHECK(g.vigil.page==Page::None);
        g.spirit=true;use(Sign::Witness);CHECK(g.vigil.page==Page::Conversation);
        g.update(frame,e);CHECK(g.vigil.line==1);
        g.update(frame,e);CHECK(g.vigil.page==Page::None);
        g.spirit=false;use(Sign::Hatch);CHECK(g.player.y==vault(i)*16&&!g.blocked(g.player.rect()));
        int money=g.save.shards;g.spirit=true;use(Sign::Trace);
        CHECK(!(m.found&mark(i))&&g.save.shards==money&&g.vigil.page==Page::None);
        g.spirit=false;use(Sign::Trace);
        CHECK((m.found&mark(i))&&g.save.shards==money+13&&g.vigil.page==Page::Relic);
        g.update(frame,e);use(Sign::Trace);CHECK(g.save.shards==money+13);
        g.update(frame,e);use(Sign::Rope);CHECK(g.player.y==road(i,shaft(i))*16);
        use(Sign::Offering);CHECK(g.vigil.page==Page::Riddle);
        click(g,260,228+30*((tale(i).correct+1)%3));CHECK(!(m.solved&mark(i)));
        click(g,260,228+30*tale(i).correct);CHECK((m.solved&mark(i))&&g.vigil.page==Page::Outcome);
        g.update(frame,esc);use(Sign::Refuge);
        CHECK(m.rest&mark(i));
        g.player.invuln=0;g.damagePlayer(1000,0);CHECK(g.mode==Mode::Dead);
        g.update(frame,e);CHECK(active(g)&&g.mode==Mode::Playing&&int(g.player.x)/16==rest(i)+1);
        for(auto& foe:g.enemies)if(foe.id==firstFoe+9||foe.id==firstFoe+10)g.damageEnemy(foe,10000);
        CHECK(!waiting(g));g.writeSave();
        Game back;back.continueGame();CHECK(active(back)&&back.save.funerals.current==i);
        CHECK(back.enemies.size()==11&&!waiting(back)&&back.save.checkpointRoom==base);
        CHECK(back.save.funerals.solved==m.solved&&int(back.player.x)/16==rest(i)+1);
        auto& boss=g.enemies.back();
        g.player.x=boss.x-77;g.player.y=boss.y;g.damageEnemy(boss,12000);
        CHECK((m.fallen[i]&rulerBit)&&m.equipped==i);
        use(Sign::Survivor);CHECK(g.vigil.page==Page::Goodbye);
        g.update(frame,e);
        if(i==7){
            CHECK(g.vigil.page==Page::Vote&&victories(m)==255);
            g.update(frame,e);CHECK(!m.decision&&g.vigil.page==Page::None);
            g.update(frame,key);Input choose;choose.buildPressed=true;g.update(frame,choose);
            click(g,260,258);CHECK(m.decision==1&&g.vigil.page==Page::Epilogue);
            g.update(frame,esc);
        }
        use(Sign::Egress);
        CHECK(!active(g)&&g.roomId==a.from&&!g.blocked(g.player.rect()));
        if(std::abs(g.player.x-(a.exitColumn*16+8))>1)std::cerr<<"Landing "<<i<<" actual "<<g.player.x<<","<<g.player.y<<" want "<<a.exitColumn*16+8<<","<<a.exitRow*16<<"\n";
        CHECK(std::abs(g.player.x-(a.exitColumn*16+8))<=1);
        wait(g,35);CHECK(int(g.player.x)/16==a.exitColumn&&g.player.grounded);
        face(g,door);CHECK(g.enemies.size()==10&&!waiting(g));
        for(auto& foe:g.enemies)CHECK(foe.kind<10);
        use(Sign::Return);CHECK(!m.inside&&g.roomId==a.from);
    }
    Game final;final.continueGame();CHECK(victories(final.save.funerals)==255&&final.save.funerals.decision==1);
    wake::enter(final,3);wake::leave(final,false);
    city::enter(final,0,0);CHECK(city::isActive(final)&&!active(final)&&final.rooms.size()>=15);
    city::leave(final);CHECK(final.save.funerals.solved==255);
    std::cout<<"PASS eight hidden passages, winches, physical seals, choices, deaths, shortcuts, boss persistence and city interop\n";
}

void checkVoicesAndArts(){
    Game g;fresh(g);
    std::set<std::string> names,clues,openings,endings;
    for(auto lang:{Language::Chinese,Language::English}){
        g.language=lang;
        for(int i=0;i<city::caseCount;i++){
            const auto& a=city::episode(i);
            CHECK(names.emplace(a.name.get(lang)).second);
            CHECK(clues.emplace(a.clue.get(lang)).second);
            CHECK(openings.emplace(a.lead.get(lang)).second);
            CHECK(*a.discovery.get(lang)&&*a.clue.get(lang));
        }
        for(int households=0;households<=12;households++){
            auto& v=g.save.city.verdict;
            std::fill(v.begin(),v.end(),2);std::fill_n(v.begin(),households,1);
            for(int k:{0,7,8,12}){
                g.save.funerals.verified=(1<<k)-1;
                int outcome=city::verdictEnding(g);
                CHECK(outcome==(k>=8&&households>=4&&households<=8?4:households>=8?1:households<=4?2:3));
                g.save.city.outcome=uint8_t(outcome);
                auto ending=city::outcome(g);
                CHECK(!ending.empty());endings.insert(ending);
            }
        }
    }
    CHECK(endings.size()==8);
    fresh(g);
    Input x;x.skillPressed=true;
    for(int i=0;i<wake::count;i++){
        practice(g);g.vigil={};
        auto& m=g.save.funerals;m.equipped=i;m.seen=255;m.fallen.fill(wake::rulerBit);
        auto& p=g.player;
        p.energy=1;p.invuln=0;p.hp=p.maxHp-19;
        g.update(frame,x);
        CHECK(g.vigil.cast==-1&&g.vigil.recovery==0);
        g.enemies.push_back(dummy(563));
        if(i==2||i==5)g.projectiles.push_back({592,340,-30,0,2,1,17,true});
        p.energy=80;
        g.update(frame,x);
        CHECK(g.vigil.cast==i&&g.vigil.recovery>5.8f&&p.energy<63);
        auto& e=g.enemies[0];
        if(i<6)CHECK(e.hp<e.maxHp);
        switch(i){
        case 0: CHECK(p.x<503&&g.vigil.end>699);break;
        case 1: CHECK(p.x>630&&p.invuln>.25f);break;
        case 2: CHECK(p.hp>=p.maxHp-8&&g.projectiles.empty());break;
        case 3: CHECK(g.vigil.end==563);break;
        case 4: CHECK(e.bound>1.75f);break;
        case 5: CHECK(!g.projectiles.empty()&&!g.projectiles[0].hostile&&g.projectiles[0].vx>0);break;
        case 6: {
            CHECK(g.vigil.shield>3);auto health=p.hp;g.damagePlayer(35,e.x);
            CHECK(g.vigil.shield<=0&&health==p.hp&&e.hp<e.maxHp);break;
        }
        case 7: CHECK(p.vy<0&&!p.grounded&&g.projectiles.size()==8);break;
        }
        auto cooldown=g.vigil.recovery;
        g.update(frame,x);
        CHECK(p.energy>61&&g.vigil.recovery<cooldown);
    }
    std::cout<<"PASS both languages, 120 distinct leads and clues, four verdicts, eight inherited arts through input and cooldowns\n";
}

void checkSupper(){
    using namespace sf::wake;
    Game g;fresh(g);
    auto& m=g.save.funerals;
    Input q,e,cook,f;q.shiftPressed=true;e.interactPressed=true;cook.buildPressed=true;f.harvestPressed=true;
    auto door=special(g.rooms[0],K::Vigil,0,int(Sign::Supper));
    face(g,door);
    auto& v=g.vigil;
    CHECK(v.page==Page::Supper&&m.dined&&questEntries(g).back().id==14);
    for(int i=0;i<seatCount;i++){
        CHECK(!seated(g,i,true));
        CHECK(seated(g,i,false)==(i==0||i==6));
    }
    g.update(frame,cook);CHECK(v.notice==1&&m.meal==-1);
    g.save.bag.stock[kit::Morel]=1;
    g.update(frame,e);CHECK(g.spirit&&v.page==Page::Supper);
    click(g,420,292);CHECK(m.meal==-1&&g.save.bag.stock[kit::Morel]==1);
    click(g,120,293);CHECK(!g.spirit&&!m.voices&&!m.answers);
    click(g,425,291);CHECK(m.meal==0&&g.player.maxHp==112&&g.save.bag.stock[kit::Morel]==0);
    g.update(frame,cook);CHECK(m.meal==0&&v.notice==2&&g.save.bag.stock[kit::Morel]==0);
    click(g,169,128);CHECK(v.cursor==1);
    g.update(frame,cook);CHECK(m.meal==0);
    click(g,597,28);CHECK(v.page==Page::None);
    Game back;back.continueGame();
    CHECK(back.save.funerals.dined&&back.save.funerals.meal==0&&back.player.maxHp==112);
    CHECK(!seated(back,1,true));back.save.funerals.heard=2;
    CHECK(seated(back,1,true)&&!seated(back,1,false));
    CHECK(supperQuest(back).targetX==door.x);
    // First identify the echo, then talk to the guest, and finally bring
    // back the reply. A repeated E on the same side cannot complete it.
    m.seen=m.spoken=127;g.save.city.outcome=1;
    g.save.trackedQuest=14;
    face(g,door);CHECK(v.page==Page::Supper);
    for(int i=0;i<seatCount;i++){
        int bit=mark(i);
        CHECK(seated(g,i,false)&&seated(g,i,true));
        if(i)click(g,93+i*76,112);
        CHECK(v.cursor==i);
        auto present=tableName(g,i);
        if(i){
            auto k=setting(i).ingredient;g.save.bag.stock[k]=2;
            g.update(frame,cook);g.update(frame,cook);
            CHECK(m.meal==i&&g.save.bag.stock[k]==1);
        }
        g.update(frame,q);
        CHECK(g.spirit&&tableName(g,i)!=present&&!v.line);
        g.update(frame,e);
        CHECK((m.voices&bit)&&!(m.answers&bit)&&v.line==1);
        CHECK(supperQuest(g).realm==1);
        g.update(frame,e);CHECK(!(m.answers&bit));
        click(g,107,27);CHECK(!g.spirit);
        click(g,256,299);CHECK(m.answers&bit);
        CHECK(!(m.toasts&bit)&&supperQuest(g).realm==2);
        g.update(frame,q);g.update(frame,e);
        CHECK((m.toasts&bit)&&tableLine(g,i,v.line)==setting(i).last.get(g.language));
        g.update(frame,q);CHECK(!g.spirit);
    }
    CHECK(m.toasts==wholeTable&&m.cooked==wholeTable&&g.player.maxEnergy==118&&g.player.maxHp==108);
    CHECK(supperQuest(g).state==QuestState::Completed);
    g.update(frame,f);CHECK(v.selection==1);
    click(g,346,318);CHECK(v.selection==1&&g.spirit);
    click(g,462,320);CHECK(!v.selection);
    g.update(frame,q);click(g,86,119);g.update(frame,cook);
    CHECK(!g.spirit&&m.meal==0&&g.save.bag.stock[kit::Morel]==0&&g.player.maxHp==120&&g.player.maxEnergy==100);
    back.continueGame();CHECK(back.save.funerals.toasts==wholeTable&&back.save.trackedQuest==14&&back.player.maxHp==120);
    std::stringstream s;wake::write(s,m);
    auto old=s.str().substr(0,s.str().find("TABLE"));
    std::istringstream without(old);
    Memorial loaded;
    CHECK(wake::read(without,loaded)&&!loaded.dined&&loaded.meal==-1);
    for(auto data:{"TABLE 0 1 0 -1 0 1","TABLE 0 0 128 -1 0 1","TABLE 0 0 0 1 0 1","TABLE 1 0 0 -1 1 1",
                   "TABLE 0 0 0 23 0 1","TABLE 1 1 0 -1 1 0","TABLE 1 0"}){
        std::istringstream bad(old+data);CHECK(!wake::read(bad,loaded));
    }
    fresh(g);practice(g);
    auto& p=g.player;p.invuln=0;m.meal=1;
    g.damagePlayer(10,542);CHECK(p.invuln>1.09f);
    practice(g);m.meal=3;p.energy=10;g.update(frame,q);CHECK(p.energy>=16&&g.spirit);
    practice(g);m.meal=4;p.flasks=1;p.hp=12;
    Input heal;heal.healPressed=true;g.update(frame,heal);CHECK(p.hp==72&&p.flasks==0);
    for(int i:{2,5}){
        practice(g);
        auto hit=[&](int meal){
            m.meal=meal;
            Enemy enemy=dummy(565,i==5?10:0);enemy.phase=3;
            if(i==2)g.rooms[0].tiles[21*84+35]=T::Water;
            g.damageEnemy(enemy,20,-1);return enemy.maxHp-enemy.hp;
        };
        float initial=hit(-1),better=hit(i);
        CHECK(std::abs(better-initial*(i==2?1.2f:1.15f))<.01f);
    }
    std::cout<<"PASS seven dining pairs, absent guests, deliveries, eighth place, alternate meals, all seven effects and save compatibility\n";
}
void checkJoined(){
    using namespace sf::wake;
    Game g;fresh(g);
    Input x;x.skillPressed=true;
    auto& m=g.save.funerals;
    m.seen=m.found=255;m.fallen.fill(rulerBit|sentries);
    int steps=0;
    for(int i=0;i<count;i++){m.paired|=job(i).steps<<(2*i);steps+=job(i).steps;}
    CHECK(steps==17);
    for(int i=0;i<count;i++){
        CHECK(together(m,i));
        practice(g);g.vigil={};m.equipped=i;
        auto& p=g.player;p.invuln=0;p.hp=p.maxHp-25;
        g.enemies.push_back(dummy(560));
        if(i==0)g.enemies.push_back(dummy(404));
        if(i==2)for(int k:{0,15})g.projectiles.push_back({548.f+k,339,-20,0,2,1,17,true});
        if(i==3)g.enemies.push_back(dummy(668));
        if(i==5)g.projectiles.push_back({706,340,-32,0,2,1,17,true});
        g.update(frame,x);
        CHECK(g.vigil.reinforced&&g.vigil.cast==i);
        switch(i){
            case 0:CHECK(g.enemies[1].hp<999&&g.vigil.back<337);break;
            case 1:CHECK(p.invuln>.91f);break;
            case 2:CHECK(p.hp>=95&&g.projectiles.empty());break;
            case 3:CHECK(g.enemies[1].hp<999);break;
            case 4:CHECK(p.hp>=85&&g.enemies[0].bound>1.75f);break;
            case 5:CHECK(!g.projectiles.empty()&&!g.projectiles.front().hostile&&g.projectiles.front().damage>=50);break;
            case 6:{
                CHECK(g.vigil.blocks==2);float old=p.hp;
                for(int b:{1,0}){p.invuln=0;g.damagePlayer(20,560);CHECK(p.hp==old&&g.vigil.blocks==b);}
                p.invuln=0;g.damagePlayer(20,560);CHECK(p.hp<old);break;
            }
            case 7:CHECK(p.invuln>.35f&&g.projectiles.size()==12);break;
        }
    }
    g.writeSave();Game back;back.continueGame();
    CHECK(back.save.funerals.paired==m.paired);
    std::cout<<"PASS seventeen paired actions, eight distinct upgrades to inherited arts, persisted enhancements\n";
}

void checkInterlocks(){
    using namespace sf::wake;
    Game g;fresh(g);
    auto& m=g.save.funerals;
    int all=0,walked=0,shifts=0;
    for(int i=0;i<gateCount;i++){
        const auto door=special(g.rooms[0],K::Vigil,i,int(Sign::Threshold));
        CHECK(city::invisible(g,door));
        wake::interact(g,door);CHECK(g.vigil.page==Page::None);
        g.save.bosses[i]=true;CHECK(!city::invisible(g,door));
        g.spirit=false;
        face(g,door);CHECK(g.vigil.page==Page::Threshold&&g.vigil.cursor==i);
        auto& a=gallery(i);
        // Flood the two-person state space. Every reachable state can be
        // walked backwards, every hint is executable, no living face needs
        // to appear in Spirit, and all switches are in the playable graph.
        constexpr int n=gateNodes;
        bool seen[n*n]{};
        std::vector<int> queue;
        auto push=[&](int x,int y){
            int key=x+n*y;
            if(!seen[key]){seen[key]=true;queue.push_back(key);}
        };
        for(int k=0;k<a.count;k++){
            auto b=a.bars[k];CHECK(usable(a,b.realm,b.edge)&&usable(a,b.realm,b.edge+1)&&usable(a,1-b.realm,b.plate));
        }
        push(a.start[0],a.start[1]);
        for(size_t head=0;head<queue.size();head++){
            Memorial probe;probe.crossings[i]=queue[head]+1;
            if(unlocked(probe,i))continue;
            for(int side:{0,1}){
                int who=anchor(probe,i,side),other=anchor(probe,i,!side);
                int first=pathHint(probe,i,side);
                CHECK(first==changeSide||walk(a,side,who,other,first));
                if(first==changeSide)CHECK(pathHint(probe,i,!side)!=changeSide);
                for(int d:{-1,1,-9,9})if(walk(a,side,who,other,d)){
                    CHECK(walk(a,side,who+d,other,-d));
                    push(side?other:who+d,side?who+d:other);
                }
            }
        }
        CHECK(seen[a.exit[0]+n*a.exit[1]]);
        all+=int(queue.size()*2);
        int turns=0;
        while(!unlocked(m,i)&&turns++<90){
            bool z=g.spirit;
            int before=anchor(m,i,z);
            click(g,515,26);int d=g.vigil.gateHint;
            CHECK(d!=0);
            if(d==changeSide){
                click(g,112,26);CHECK(g.spirit!=z);shifts++;
            }else{
                if(turns%2)click(g,gateX(before+d),gateY(before+d)-10);
                else{
                    Input move;move.downPressed=d==-9;move.rightPressed=d==1;
                    move.leftPressed=d==-1;move.upPressed=d==9;
                    g.update(frame,move);
                }
                CHECK(anchor(m,i,z)==before+d);walked++;
            }
            if(turns==4){
                click(g,597,20);CHECK(g.vigil.page==Page::None);
                Game back;back.continueGame();
                CHECK(back.save.funerals.crossings==m.crossings);
                face(g,door);CHECK(g.vigil.page==Page::Threshold);
            }
        }
        CHECK(unlocked(m,i)&&turns<85);
        Input shift;shift.shiftPressed=true;
        auto first=crossingLine(g,i);g.update(frame,shift);CHECK(first!=crossingLine(g,i));
        Input done;done.interactPressed=true;g.update(frame,done);
        CHECK(g.vigil.page==Page::None);
        face(g,door);CHECK(g.vigil.page==Page::Threshold);
        click(g,505,320);CHECK(g.vigil.page==Page::None);
    }
    g.writeSave();Game back;back.continueGame();
    for(int i=0;i<gateCount;i++){
        CHECK(unlocked(back.save.funerals,i));
        for(bool spirit:{false,true}){
            back.spirit=spirit;
            int x=doorstep(i)+1,y=bridgeLevel(spirit);
            CHECK(rail(back.save.funerals,x,y,spirit));
            CHECK(!rail(back.save.funerals,x,y,!spirit));
            CHECK(back.room().at(x,y)==T::Air);
            auto& p=back.player;p.x=x*16+8;p.y=381;p.vy=260;p.dropTime=0;p.grounded=false;
            back.movePlayer(0,75);CHECK(p.grounded&&p.y==y*16);
            Input down;down.down=down.jumpPressed=true;
            back.update(frame,down);CHECK(p.dropTime>0&&!p.grounded&&p.y>y*16);
            p.dropTime=0;
        }
    }
    std::set<std::string> horizons;g.spirit=false;
    for(int k=1;k<=4;k++){g.save.endingOutcome=k;horizons.insert(crossingLine(g,2));}
    CHECK(horizons.size()==4);
    practice(g);g.enemies.push_back(dummy(635,13));auto& boss=g.enemies.back();
    boss.rite.delay=0;g.update(frame,{});CHECK(boss.rite.active);
    g.player.energy=15;g.player.hp=35;
    Input shift;shift.shiftPressed=true;g.update(frame,shift);
    Input attack;attack.attackPressed=true;g.update(frame,attack);
    CHECK(!boss.rite.active&&boss.bound>1.5f&&g.player.hp>=43&&g.player.energy>=41);
    std::cout<<"PASS three post-battle gates, "<<all<<" position and realm combinations, "<<walked<<" steps, "<<shifts<<" shifts via mouse + keys, four dawns and ritual counters\n";
}
