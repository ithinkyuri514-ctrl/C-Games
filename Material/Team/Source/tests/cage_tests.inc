void sixLamps(){
    using namespace sf::cage;
    int tested=0;
    for(int id=0;id<trips;id++){
        std::array<bool,states> seen{};
        std::vector<int> q{dock};seen[dock]=true;
        for(size_t i=0;i<q.size();i++){
            auto c=Cart::from(q[i]);
            for(auto op:{Use,Up,Right,Down,Left}){
                auto trial=c;
                if(!cage::move(id,trial,op))continue;
                int k=trial.code();CHECK(k>=0&&k<states);
                if(seen[k])continue;
                seen[k]=true;q.push_back(k);
            }
        }
        for(int k=0;k<states;k++){
            CHECK(seen[k]==valid(1+id,k));if(!seen[k])continue;
            auto c=Cart::from(k);
            for(int d=0;d<80;d++){
                auto op=guide(id,c);CHECK(op!=Stop);
                if(c.pos==dock&&c.onboard==3){CHECK(op==Use);break;}
                CHECK(cage::move(id,c,op));
            }
            CHECK(c.pos==dock&&c.onboard==3);++tested;
        }
    }
    CHECK(!valid(0,0)&&!valid(4,73)&&!valid(5,dock)&&valid(4,dock));
    Game a;a.newGame();auto& s=a.investigation;auto& b=a.save.bell;
    int count=0;
    for(const auto& o:a.rooms[0].objects)if(o.kind==ObjectKind::Receiver){
        ++count;
        for(bool echo:{true,false}){
            a.spirit=echo;a.enterRoom(0,o.x,o.y);a.enemies.clear();a.update(tick,{});
            CHECK(a.player.grounded&&a.nearObject>=0);
            CHECK(a.room().objects[a.nearObject].kind==ObjectKind::Receiver);
            enter(a);
            if(echo){CHECK(s.page==bell::Page::None&&!b.sortie);continue;}
            CHECK(s.page==bell::Page::Rescue);
            edge(a,&Input::escPressed);CHECK(s.page==bell::Page::None&&!b.sortie);
        }
    }
    CHECK(count==posts);int actions=0;
    for(int t=0;t<trips;t++){
        if(t){
            CHECK(!ready(a));enter(a);CHECK(s.group==3);enter(a);
            CHECK(s.page==bell::Page::None);a.save.bosses[t-1]=true;
        }
        CHECK(ready(a));
        enter(a);enter(a);click(a,472,325);CHECK(s.group==1&&s.item==t&&b.sortie==t+1);
        CHECK(cage::quest(a).state==QuestState::Active);
        int j=0;
        for(;j<73&&s.group==1;j++){
            auto c=Cart::from(b.cart);
            edge(a,&Input::healPressed);CHECK(s.help&&!hint(a).empty());
            edge(a,&Input::healPressed);CHECK(!s.help);
            auto op=guide(t,c);CHECK(op!=Stop);
            if(j%2==0){
                if(op==Use)click(a,524,329);
                else{CHECK(cage::move(t,c,op));click(a,u(c.pos),v(c.pos));}
            }else{
                constexpr bool Input::*bind[]={&Input::upPressed,&Input::rightPressed,&Input::downPressed,
                    &Input::leftPressed,&Input::interactPressed};
                edge(a,bind[op]);
            }
            ++actions;
            if(s.group==1&&Cart::from(b.cart).onboard==1&&j%4==0){
                int code=b.cart;edge(a,&Input::escPressed);CHECK(s.page==bell::Page::None);
                Game back;back.continueGame();
                CHECK(back.hasSave&&code==back.save.bell.cart&&back.save.bell.sortie==b.sortie);
                enter(a);CHECK(s.group==1&&b.cart==code);
            }
        }
        CHECK(s.group==2&&delivered(a)==(t+1)*2&&a.player.maxHp==100+4*(t+1));
        enter(a);enter(a);CHECK(s.page==bell::Page::None);
    }
    enter(a);CHECK(s.group==4);enter(a);
    CHECK(cage::quest(a).state==QuestState::Completed);
    a.save.trackedQuest=cage::watch;a.writeSave();
    Game back;back.continueGame();
    CHECK(back.save.trackedQuest==17&&delivered(back)==6&&back.player.maxHp==112);
    std::cout<<"PASS "<<count<<" receivers both worlds, "<<tested<<" reachable cart states, "<<actions<<" actions, six lamps and save\n";
}
