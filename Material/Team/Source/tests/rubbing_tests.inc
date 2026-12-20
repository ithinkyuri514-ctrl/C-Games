void checkRubbings(){
    using namespace city;
    Game g;fresh(g);auto& j=g.save.city;auto& u=g.route;
    std::set<std::string> zh,en;
    std::set<Print> forms;
    std::set<int> symbols,right;
    Input key,flip,hint,accept,leave,move;
    key.healPressed=flip.shiftPressed=hint.harvestPressed=accept.interactPressed=true;
    leave.escPressed=move.rightPressed=true;
    open(g,Panel::Ledger);
    CHECK(!canInspect(g,0)&&!traced(g,0));
    g.update(frame,key);CHECK(u.panel==Panel::Ledger);
    j.unlocked=caseCount-1;
    for(int page=0;page<caseCount;page++){
        auto& rec=j.book[page];
        const auto& rub=impression(page);
        CHECK(*rub.echo.zh&&*rub.echo.en&&zh.insert(rub.echo.zh).second&&en.insert(rub.echo.en).second);
        forms.insert(rub.form);
        for(unsigned seed:{7u,11u,93u,536u,1379u,2401u,177u,20009u}){
            g.save.seed=seed;
            std::set<int> a,b;
            int same=0;
            int keep=sharedSign(g,page);right.insert(keep);
            for(int n=0;n<3;n++){
                int l=glyph(g,page,n,false),r=glyph(g,page,n,true);
                CHECK(l>=0&&l<8&&r>=0&&r<8);
                a.insert(l);b.insert(r);symbols.insert(r);
                if(l==r){same++;CHECK(keep==n);}
            }
            CHECK(a==b&&a.size()==3&&same==1);
        }
        j.current=page;rec.accepted=true;rec.rubbing=1;
        CHECK(canInspect(g,page)&&!traced(g,page));
        int target=sharedSign(g,page);
        bool world=g.spirit=(page&1)!=0;
        int prior=g.save.shards;
        unsigned rng=g.rng;
        open(g,Panel::Ledger,page%10);u.letterPage=page%2;
        if(page%2)click(g,507,103);else g.update(frame,key);
        CHECK(u.panel==Panel::Lightbox&&u.plate.page==page&&u.plate.echo==world);
        g.update(frame,accept);CHECK(u.plate.miss==-2&&rec.rubbing==1);
        g.update(frame,flip);CHECK(g.spirit==world&&u.plate.echo!=world&&u.plate.compared);
        click(g,74+95*((target+1)%3),246);
        CHECK(u.plate.miss>=0&&!traced(g,page));
        g.update(frame,move);g.update(frame,hint);
        CHECK(u.plate.focus==target);
        if(page%2)click(g,74+95*target,246);else g.update(frame,accept);
        CHECK(traced(g,page)&&!rec.complete&&rec.found==0&&g.rng==rng);
        g.update(frame,leave);
        CHECK(u.panel==Panel::Ledger&&u.selection==page%10&&u.letterPage==page%2);
        open(g,Panel::Memory);click(g,81,175);
        CHECK(u.panel==Panel::Lightbox&&u.plate.focus==target);
        g.update(frame,accept);click(g,500,293);
        CHECK(u.panel==Panel::Memory&&rec.rubbing==2&&g.save.shards==prior&&g.spirit==world);
        rec.complete=true;
    }
    CHECK(int(forms.size())==int(Print::Count)&&symbols.size()==8&&right.size()==3);
    j.current=0;g.writeSave();Game back;back.continueGame();
    for(int k=0;k<caseCount;k++)CHECK(traced(back,k));
    std::ostringstream text;saveJournal(text,j);
    auto s=text.str();auto first=s.find("PRINTS ");CHECK(first!=std::string::npos);
    auto old=s;old.erase(first,old.find('\n',first)+1-first);std::istringstream v7(old);
    Journal restored;
    CHECK(loadJournal(v7,restored)&&restored.book[1].rubbing==1);
    s[first+7]='3';std::istringstream bad(s);CHECK(!loadJournal(bad,restored));
    std::cout<<"PASS 120 paired rubbings, "<<forms.size()<<" forms, 960 comparisons, sealed saves, legacy ledger, no world or quest drift\n";
}
