void handsAcross(){
    Game g;g.newGame();auto& s=g.investigation;
    CHECK(palm::bedside(g).empty()&&palm::valid(g.save));
    std::vector<std::string> answers;
    for(int id=0;id<palm::scenes;id++){
        int x=id==1?2504:id==2?5064:53;
        if(id==1||id==2){
            CHECK(palm::hidden(g,id));
            g.enterRoom(0,float(x),448);g.update(tick,{});
            CHECK(g.nearObject<0||g.room().objects[g.nearObject].kind!=ObjectKind::Bedside);
        }
        g.save.bell.home.launched=id==4;g.save.bell.home.returned=id>=3;
        if(id&&id<4)g.save.bosses[id-1]=true;
        if(id==3){g.save.endingOutcome=1;g.save.endingsSeen[0]=true;}
        CHECK(palm::chapter(g,0)==id);
        for(int j=0;j<2;j++){
            bool side=(j+id)%2!=0;
            auto before=palm::choice(g.save,id);
            g.spirit=side;g.enterRoom(0,float(x),448);g.enemies.clear();g.update(tick,{});
            CHECK(g.nearObject>=0&&g.room().objects[g.nearObject].kind==ObjectKind::Bedside);
            enter(g);CHECK(s.page==bell::Page::Palm&&s.item==id&&!s.scene&&s.returnFile==bool(j));
            enter(g);CHECK(s.scene==1);
            if(s.shade!=side)edge(g,&Input::shiftPressed);
            CHECK(s.shade==side);
            Input hold;hold.attack=true;
            for(int n=0;n<38;n++)g.update(tick,hold);
            float old=s.trace.ink[int(side)];
            CHECK(old>0&&s.scene==1);
            click(g,84,331);CHECK(s.shade!=side&&g.spirit==side&&s.trace.ink[int(!side)]==0);
            edge(g,&Input::shiftPressed);CHECK(s.shade==side&&s.trace.ink[int(side)]==old);
            auto& path=palm::glyph(id,side);
            if(id==0&&j==0){
                edge(g,&Input::escPressed);CHECK(!palm::choice(g.save,id));
                enter(g);enter(g);CHECK(s.scene==1&&s.trace.ink[0]==0);
            }
            for(float k=0;k<path.length;k+=.6f){
                auto p=path.point(k);
                CHECK(palm::onScreenX(p.x)>41&&palm::onScreenX(p.x)<924);
                CHECK(palm::onScreenY(p.y)>46&&palm::onScreenY(p.y)<309);
            }
            bool mouse=(id+j)%3==1,guide=(id+j)%3==2;
            if(guide){enter(g);CHECK(s.trace.guided);}
            for(int n=0;n<387&&s.scene==1;n++){
                Input frame;
                if(mouse){
                    frame.mouseHeld=true;
                    auto goal=path.point(s.trace.ink[int(side)]+3);
                    frame.mouseX=palm::onScreenX(goal.x)*2/3;
                    frame.mouseY=palm::onScreenY(goal.y)*2/3;
                }else if(!guide)frame.attack=true;
                g.update(tick,frame);
            }
            CHECK(s.scene==2&&s.shade==side);
            CHECK(palm::valid(g.save));
            CHECK(j?palm::choice(g.save,id)==before:palm::choice(g.save,id)==1+int(side));
            auto a=palm::caption(g,id,3,side);
            CHECK(!a.empty()&&std::find(answers.begin(),answers.end(),a)==answers.end());
            answers.push_back(a);
            for(int i=0;i<119;i++)g.update(tick,hold);
            CHECK(s.scene==2);
            enter(g);CHECK(s.scene==3);enter(g);
            CHECK(s.page==bell::Page::None&&g.spirit==side&&!g.attackBuffer);
        }
    }
    CHECK(!palm::bedside(g).empty()&&answers.size()==10);
    g.writeSave();
    std::stringstream ss;bell::write(ss,g.save.bell);
    std::string data=ss.str();auto start=data.find(" TOUCH ");CHECK(start!=std::string::npos);
    bell::Record record;
    std::istringstream legacy(data.substr(0,start));CHECK(bell::read(legacy,record)&&record.touches==0);
    std::istringstream now(data);CHECK(bell::read(now,record)&&record.touches==g.save.bell.touches);
    for(auto bad:{"-1","3","12","1024","1 2",""}){
        std::istringstream broken(data.substr(0,start)+" TOUCH "+bad);
        CHECK(!bell::read(broken,record));
    }
    std::cout<<"PASS 10 strokes, two live junctions, drag/hold/guide, choice and save compatibility\n";
}
