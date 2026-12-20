void checkTwins(){
    using namespace wild;
    Game g;fresh(g);
    std::set<int> claimed;
    for(int i=0;i<pairs;i++){
        auto& two=pairAt(i);
        CHECK(two.living!=two.echo&&thread(two.living)==i&&thread(two.echo)==i);
        CHECK(claimed.insert(two.living).second&&claimed.insert(two.echo).second);
        for(bool ghost:{false,true}){
            practice(g);g.spirit=ghost;g.player.energy=47;
            g.enemies.push_back(dummy(535));
            auto& e=g.enemies.front();
            e.breed=ghost?two.echo:two.living;e.tethered=true;e.attackCd=0;
            e.id=37+i;
            g.update(frame,{});
            CHECK(e.phase==1&&e.telegraph>0&&g.player.hp==100);
            e.status=3;e.statusTime=4;
            float prev=e.hp;
            Input key;key.shiftPressed=true;g.update(frame,key);
            CHECK(g.spirit!=ghost&&e.breed==(ghost?two.living:two.echo));
            CHECK(e.status==3&&e.statusTime>3&&e.hp==prev&&e.bound>0&&e.seam>1.5f);
            CHECK(!e.telegraph&&e.phase==3&&g.projectiles.empty());
            CHECK(g.save.sighted&(1ull<<index(e)));
            g.update(frame,key);CHECK(g.spirit!=ghost);
            int charge=int(g.player.energy);
            auto d=affinity(g,e,10,-1);
            g.damageEnemy(e,10);
            CHECK(!e.seam&&std::abs(prev-e.hp-1.5f*d)<.01f);
            CHECK(int(g.player.energy)==charge+8);
            g.damageEnemy(e,10);
            CHECK(std::abs(prev-e.hp-2.5f*d)<.01f&&int(g.player.energy)==charge+8);
            Input field;field.fieldPressed=true;g.update(frame,field);
            CHECK(g.logbook.open&&g.logbook.selected==index(e)&&!g.logbook.threadPage);
            Input tab;tab.harvestPressed=true;g.update(frame,tab);
            CHECK(g.logbook.threadPage);
            click(g,403,294);CHECK(!g.logbook.threadPage);
            g.update(frame,field);CHECK(!g.logbook.open);
            g.damageEnemy(e,4000);
            CHECK(e.dead&&g.save.defeated[37+i]);
            int shards=g.save.shards;
            wait(g,40);g.update(frame,key);CHECK(g.spirit==ghost&&e.dead);
            g.damageEnemy(e,100);CHECK(g.save.shards==shards);
        }
    }
    CHECK(int(claimed.size())==species&&thread(-1)==-1&&thread(species)==-1);
    // A menu, a blocked Q or an idle shift cannot produce a free counter.
    practice(g);g.enemies.push_back(dummy(548));auto& e=g.enemies.front();
    e.tethered=true;e.breed=Shell;e.phase=1;e.timer=.4f;e.telegraph=.4f;
    g.mode=Mode::Dialogue;g.npcId=0;g.reducedMotion=true;
    Input shiftKey;shiftKey.shiftPressed=true;
    g.update(frame,shiftKey);
    CHECK(g.spirit&&e.breed==Leech&&!e.bound&&!e.seam&&e.phase==1);
    g.mode=Mode::Playing;g.worldCooldown=0;
    g.rooms[0].tiles[21*g.room().w+31]=T::Material;
    g.update(frame,shiftKey);
    CHECK(g.spirit&&e.breed==Leech&&!e.seam);
    g.rooms[0].tiles[21*g.room().w+31]=T::Air;
    g.update(frame,shiftKey);
    CHECK(!g.spirit&&e.breed==Shell&&e.seam>1);
    wait(g,99);CHECK(e.seam==0);
    int linked=0;
    for(int n=0;n<12;n++){
        fresh(g,179+313*n);
        for(auto& enemy:g.enemies)if(enemy.tethered){
            int k=thread(enemy.breed);CHECK(k>=0&&enemy.kind<10);
            CHECK(enemy.breed==pairAt(k).living);linked++;
        }
        g.spirit=true;wild::shift(g,false);
        for(auto& enemy:g.enemies)if(enemy.tethered)
            CHECK(enemy.breed==pairAt(thread(enemy.breed)).echo);
        city::enter(g,0);
        for(auto& enemy:g.enemies)if(city::marked(g,enemy.id))CHECK(!enemy.tethered);
    }
    CHECK(linked>50);
    std::cout<<"PASS "<<pairs<<" shared-life pairs both ways, timed parry, no duplicate kill or reward, field notes and "<<linked<<" mainland tethers\n";
}
