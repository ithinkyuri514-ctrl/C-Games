void checkJourneys(const std::filesystem::path& dir){
    auto bytes=[](const std::filesystem::path& file){
        std::ifstream stream(file,std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(stream),{});
    };
    auto path=dir/"soulforge.sav",slot2=dir/"soulforge-2.sav",slot3=dir/"soulforge-3.sav";
    auto title=[](Game& g){
        Input in;in.escPressed=true;
        if(g.investigation.page==bell::Page::Opening){
            g.update(frame,in);CHECK(g.mode==Mode::Playing&&g.investigation.page==bell::Page::None);
        }
        g.update(frame,in);CHECK(g.mode==Mode::Pause);
        g.selected=3;in={};in.enterPressed=true;g.update(frame,in);
        CHECK(g.mode==Mode::Title&&g.hasSave&&!g.journeyActive);
    };
    Game g;
    CHECK(g.mode==Mode::Title&&!g.hasSave&&!g.slotOccupied&&!g.journeyActive);
    click(g,313,181);CHECK(g.journeyActive&&g.mode==Mode::Playing);
    g.save.shards=187;g.save.bag.stock[kit::Morel]=8;title(g);
    auto original=bytes(path);CHECK(!original.empty());
    click(g,314,184);CHECK(g.confirmRestart&&g.selected==0);
    Input held;held.mouseHeld=true;held.mouseX=315;held.mouseY=184;wait(g,36,held);
    CHECK(g.confirmRestart&&bytes(path)==original);
    Input enter;enter.enterPressed=true;g.update(frame,enter);
    CHECK(!g.confirmRestart&&g.mode==Mode::Title&&bytes(path)==original);
    click(g,421,310);CHECK(g.saveSlot==1&&!g.hasSave&&!g.slotOccupied&&!g.journeyActive);
    click(g,317,201);CHECK(g.mode==Mode::Title&&bytes(slot2).empty());
    click(g,312,184);CHECK(g.mode==Mode::Playing&&g.save.bag.stock[kit::Morel]==0);
    g.save.shards=367;g.save.bag.stock[kit::Lily]=18;title(g);
    auto second=bytes(slot2);
    {Game restart;CHECK(restart.saveSlot==1&&restart.hasSave&&restart.save.shards==367);}
    Input key;key.numberPressed[2]=true;g.update(frame,key);
    CHECK(g.saveSlot==2&&!g.hasSave);
    g.update(frame,enter);g.save.shards=52;g.writeSave();g.save.shards=55;title(g);
    // Damaged primary -> valid backup. Writing during recovery must not
    // replace the good backup with the rejected bytes.
    auto backup=dir/"soulforge-3.sav.bak";
    auto safe=bytes(backup);CHECK(!safe.empty());
    {std::ofstream bad(slot3,std::ios::binary|std::ios::trunc);bad<<"damaged";}
    Game recovered;
    CHECK(recovered.saveSlot==2&&recovered.readBackup&&recovered.save.shards==52);
    recovered.update(frame,enter);CHECK(recovered.mode==Mode::Playing);
    recovered.save.shards=63;title(recovered);
    CHECK(!recovered.readBackup&&bytes(backup)==safe&&bytes(slot3)!=safe);
    key={};key.rightPressed=true;recovered.update(frame,key);
    CHECK(recovered.saveSlot==0&&recovered.save.shards==187&&recovered.save.bag.stock[kit::Morel]==8);
    CHECK(bytes(path)==original&&bytes(slot2)==second);
    CHECK(!recovered.journeyActive);
    std::cout<<"PASS new journey, held pointer, default cancel, three isolated slots, restart and damaged save recovery\n";
}
