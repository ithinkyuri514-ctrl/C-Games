// Each reunion is optional and down the road. Check all district variants,
// both prices, sustained keys and the real street selection code.
void checkNeighbourhoods(){
    using namespace city;
    Game g;fresh(g);
    g.save.city.unlocked=caseCount-1;
    std::array<unsigned,districtCount> coverage{};
    int tested=0;
    std::set<std::string> petitions,consequences;
    Input q;q.shiftPressed=true;
    Input yes;yes.enterPressed=true;
    for(unsigned seed:{3468u,9381u,15724u,177u,5123u}){
        for(int page=0;page<caseCount;page++){
            auto& j=g.save.city;
            int ch=page/casesPerDistrict;
            if(coverage[ch]==7)continue;
            g.save.seed=seed;
            j.book[page]=Record{};j.book[page].accepted=true;
            enter(g,page);g.enemies.clear();
            for(int i=0;i<siteCount;i++){
                auto& site=g.route.sites[i];
                bool shelter=site.trial==Trial::Refuge;
                int bit=shelter?1:site.trial==Trial::Pact?2:site.trial==Trial::Witness?4:0;
                if(!bit||(coverage[ch]&bit))continue;
                auto o=special(g.room(),K::Neighbours,i);
                CHECK(int(o.x)>site.tasks.back().x);
                CHECK(invisible(g,o)&&!homeReady(g,i));
                if(!shelter)CHECK(petitions.insert(meeting(g,i).request.en).second);
                for(int choice=0;choice<(shelter?1:2);choice++){
                    auto& log=j.page().sites[i];log=SiteLog{};
                    CHECK(!homeReady(g,i));
                    for(int a=0;a<int(site.tasks.size());a++){
                        auto& task=site.tasks[a];auto mark=special(g.room(),K::CaseTask,i*16+a);
                        CHECK(task.realm!=0);
                        g.spirit=task.realm==1;
                        CHECK(needsShift(g,mark));
                        int before=j.freed;
                        face(g,mark);CHECK(j.freed==before&&g.route.panel==Panel::None&&!achieved(g,i,a));
                        g.spirit=!g.spirit;CHECK(!needsShift(g,mark));
                        face(g,mark);
                        if(!shelter&&a==int(site.tasks.size())-1){
                            CHECK(g.route.panel==Panel::Accord&&g.route.index==a&&g.route.station==i);
                            if(bit==2){
                                g.save.shards=0;g.update(frame,yes);
                                CHECK(!achieved(g,i,a)&&g.route.panel==Panel::Accord);
                            }
                            g.save.shards=180;
                            g.player.hp=(ch%2?11.f:74.f);
                            const float hp=g.player.hp;
                            g.route.selection=choice;g.update(frame,yes);
                            if(bit==2)CHECK(g.player.hp==(choice?std::max(1.f,hp-17.f):std::min(g.player.maxHp,hp+21.f)));
                            CHECK(log.decisions==choice+1&&j.freed==before+choice);
                            CHECK(g.save.shards==188+(choice?0:bit==2?-16:14));
                        }else if(shelter){
                            CHECK(j.freed==before+1&&g.message==bedside(g,i,a));
                        }
                        CHECK(achieved(g,i,a)&&g.route.panel==Panel::None);
                    }
                    CHECK(homeReady(g,i)&&!invisible(g,o));
                    g.spirit=false;face(g,o);CHECK(g.route.panel==Panel::Fireside);
                    int coins=g.save.shards;
                    auto line=fireside(g,i),name=firesideName(g,i);
                    if(!shelter)CHECK(consequences.insert(line).second);
                    g.update(frame,q);
                    CHECK(g.spirit&&g.route.panel==Panel::Fireside);
                    CHECK(line!=fireside(g,i)&&name!=firesideName(g,i));
                    click(g,166,256);CHECK(!g.spirit&&line==fireside(g,i));
                    click(g,88,163);CHECK(g.spirit);
                    click(g,236,284);
                    CHECK(g.route.panel==Panel::None&&g.save.shards==coins);
                    g.writeSave();
                    Game restored;restored.continueGame();
                    CHECK(homeReady(restored,i)&&fireside(restored,i)==line);
                    tested++;
                }
                coverage[ch]|=bit;
            }
        }
    }
    for(auto x:coverage)CHECK(x==7);
    CHECK(petitions.size()==24&&consequences.size()==48&&tested==60);
    std::cout<<"PASS 12 shelters and 24 local appeals, 60 fireside outcomes, both realms, wrong-plane prompts, payment and save\n";
}
