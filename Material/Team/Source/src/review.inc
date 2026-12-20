// Reproducible gameplay states for the native --gallery review. They use
// the same map builder, visibility tests, input handlers and renderer as play.
// Only invoked with an isolated save directory.
template<class Capture>
bool reviewCampaign(sf::Game& g,sf::Renderer& paint,Capture capture){
 using namespace sf;
 using O=ObjectKind;
 using P=city::Panel;
 bool valid=true;
 auto reset=[&](){
    g.newGame(3468);g.language=Language::Chinese;
    g.logbook.open=false;g.crossing={};g.flash=0;g.time=3.2f;g.selected=0;
    g.enterRoom(0,128,448);
 };
 auto shot=[&](std::wstring name){
    g.roomBanner=g.toastTime=g.questNoticeTime=g.messageTime=0;
    g.sounds.clear();g.flash=0;g.crossing={};capture(name);
 };
 auto place=[&](int room,O kind,int id,int tag=-1,int offset=-21){
    auto& objects=g.rooms[room].objects;
    for(int k=0;k<int(objects.size());k++){
        auto o=objects[k];if(o.kind!=kind||o.id!=id||(tag>=0&&o.targetRoom!=tag))continue;
        g.enterRoom(room,o.x+offset,o.y);
        if(std::abs(g.player.x-o.x)>48||std::abs(g.player.y-o.y)>44)g.enterRoom(room,o.x,o.y);
        g.nearObject=k;return;
    }
    throw std::logic_error("Missing gallery landmark");
 };
 auto pair=[&](std::wstring name){
    g.spirit=false;wild::shift(g,false);shot(name+L"-matter");auto original=paint.pixels;
    g.spirit=true;wild::shift(g,false);shot(name+L"-spirit");valid=valid&&original!=paint.pixels;
    g.spirit=false;wild::shift(g,false);
 };
 reset();
 pair(L"inn");
 {
    place(0,O::Merchant,0,-1,0);
    g.interact();if(g.mode!=Mode::Shop||g.spirit)return false;
    Input shift,take;shift.shiftPressed=take.enterPressed=true;
    g.update(1.f/60,shift);
    if(!g.spirit||!g.marketVisit.desk)return false;
    shot(L"old-stall");
    for(int i=0;i<market::count;i++){
        g.selected=i;
        const auto& a=market::token(i);
        g.update(1.f/60,take);g.update(1.f/60,shift);
        pack::give(g,a.material,a.quantity,false);
        if(g.spirit||!g.marketVisit.desk||g.selected!=i)return false;
        g.update(1.f/60,take);
        if(market::stage(g,i)!=market::Stage::Fixed)return false;
        if(i==1)shot(L"market-mara");
        g.update(1.f/60,shift);g.update(1.f/60,take);
        if(!g.spirit||market::stage(g,i)!=market::Stage::Home)return false;
        shot(L"pledge-"+std::to_wstring(i));
    }
    g.update(1.f/60,shift);shot(L"market-warmth");
    g.mode=Mode::Playing;g.player.x=143;g.nearObject=-1;
    pair(L"market-repaired");
 }
 reset();
 for(int id=0;id<8;id++){
    g.mode=Mode::Playing;g.spirit=false;
    place(id==4?4:id==7?11:0,O::Npc,id);
    std::wstring prefix=L"anchor-"+std::to_wstring(id);
    pair(prefix);
    g.interact();
    if(g.mode!=Mode::Dialogue||g.npcId!=id+(veil::shade(id)?8:0))return false;
    auto before=dialogueView(g).speaker;
    shot(prefix+L"-talk");
    Input key;key.shiftPressed=true;g.update(1.f/60,key);
    if(!g.spirit||g.npcId!=id+(veil::shade(id)?0:8)||dialogueView(g).speaker==before)return false;
    shot(prefix+L"-echo");
 }
 reset();g.save.funerals.heard=g.save.funerals.relayed=255;
 for(int id:{0,1,2,4,5,6}){
    g.mode=Mode::Playing;g.spirit=veil::shade(id);
    place(id==4?4:0,O::Npc,id);g.interact();g.dialogueNode=9;
    shot(L"letter-return-"+std::to_wstring(id));
 }
 reset();g.enterRoom(0,72,352);
 auto& m=g.save.funerals;
 m.seen=m.found=m.spoken=m.farewell=127;m.voices=127;g.save.city.outcome=1;
 g.vigil.page=wake::Page::Supper;g.vigil.cursor=0;
 pair(L"supper");
 m.toasts=m.cooked=m.answers=127;g.vigil.selection=1;
 shot(L"eighth-place");
 for(int id=0;id<wake::gateCount;id++){
    reset();g.save.bosses.fill(true);int x=(159+160*id)*16+8;
    g.enterRoom(0,float(x-43),448);g.vigil.cursor=id;
    std::wstring name=L"gate-"+std::to_wstring(id);
    shot(name+L"-portal");g.vigil.page=wake::Page::Threshold;pair(name);
    auto& a=wake::gallery(id);m.crossings[id]=1+a.exit[0]+27*a.exit[1];
    g.vigil.page=wake::Page::None;pair(name+L"-bridge");
 }
 reset();place(0,O::Tram,0);g.tramRide.page=tram::Page::Photo;
 g.tramRide.stop=0;g.tramRide.cursor=19;g.save.album.seen=1;
 shot(L"tram-now");g.spirit=true;g.tramRide.ghost=true;shot(L"tram-then");
 reset();auto& song=g.save.song;
 song.seen=127;
 for(int i=0;i<tide::bays;i++)song.touched[i]=tide::goal(i)^tide::lights(song,i);
 song.port=2;place(0,O::TideReader,2,-1,27);
 pair(L"boat");
 for(int id=0;id<wake::count;id++){
    reset();g.save.endingOutcome=4;g.save.bosses.fill(true);
    std::wstring name=L"vigil-"+std::to_wstring(id);
    auto& entry=wake::path(id);
    place(entry.from,O::Vigil,id,int(wake::Sign::Entrance));shot(name+L"-entrance");
    wake::enter(g,id);
    int approach=wake::rest(id)-20;
    g.enterRoom(wake::room,float(approach*16+8),float(wake::road(id,approach)*16));
    pair(name+L"-approach");
    m.found|=1<<id;
    int column=(wake::shaft(id)+wake::mouth(id))/2;
    g.enterRoom(wake::room,float(column*16+8),float(wake::vault(id)*16));
    pair(name+L"-workshop");
    m.fallen[id]=wake::sentries;m.rest|=1<<id;
    column=wake::court(id)-3;
    g.enterRoom(wake::room,float(column*16+8),float(wake::road(id,column)*16));
    auto& e=g.enemies.back();
    if(e.kind!=wake::firstBoss+id)return false;
    e.aimX=g.player.x;e.aimY=g.player.y;e.telegraph=.38f;e.phase=1;e.attackPattern=id%3;
    shot(name+L"-boss");
    e.phase=0;e.rite.delay=0;g.dt=1.f/60;wild::ritual(g,e,{});e.rite.elapsed=.65f;
    shot(name+L"-ritual");g.vigil.page=wake::Page::Index;g.vigil.cursor=id;
    shot(name+L"-record");
 }
 reset();g.save.shards=200;
 g.save.bag.stock.fill(8);g.save.bodies.fill(true);g.save.weapons.fill(true);g.save.souls.fill(true);
 g.kit.open=true;
 for(int i=0;i<pack::tabCount;i++){
    g.kit.tab=pack::Group(i);g.kit.selection=i==1?14:i==2?6:i==3?8:i==4?12:2;
    shot(L"inventory-"+std::to_wstring(i));
 }
 g.kit.open=false;g.logbook.open=true;g.save.vanquished=g.save.sighted=(1ull<<wild::entries)-1;
 for(int i:{0,15,26,41}){g.logbook.selected=i;shot(L"bestiary-"+std::to_wstring(i));}
 for(int k=0;k<wild::pairs;k++){
    reset();g.enterRoom(0,758,448);g.enemies.clear();g.worldCooldown=0;g.mode=Mode::Playing;
    Enemy mark;
    mark.x=mark.homeX=820;mark.y=mark.homeY=k==2?381.f:448.f;mark.facing=-1;
    mark.kind=k==2?2:0;mark.hp=mark.maxHp=70;mark.id=137;
    mark.tethered=true;mark.breed=wild::pairAt(k).living;mark.attackCd=0;
    g.enemies.push_back(mark);
    g.update(1.f/60,{});
    auto prefix=L"twin-"+std::to_wstring(k);
    shot(prefix+L"-thread");
    Input key;key.shiftPressed=true;
    g.update(1.f/60,key);
    if(!g.spirit||g.enemies[0].breed!=wild::pairAt(k).echo||!g.enemies[0].seam)return false;
    shot(prefix+L"-parry");
    key={};key.fieldPressed=true;g.update(1.f/60,key);
    key={};key.harvestPressed=true;g.update(1.f/60,key);
    if(!g.logbook.open||!g.logbook.threadPage)return false;
    shot(prefix+L"-notes");
    g.language=Language::English;shot(prefix+L"-english");
 }
 reset();g.save.visited.fill(true);g.mode=Mode::Map;g.zoom=0;
 shot(L"map-detail");g.atlasSpirit=true;shot(L"map-detail-spirit");g.atlasSpirit=false;
 {
    Input names,shift,pin;names.harvestPressed=true;shift.shiftPressed=true;pin.enterPressed=true;
    g.update(1.f/60,names);
    if(!g.showMeetings||g.atlasSpirit)return false;
    for(int i=0;i<5;i++){
        g.zoom=i;auto list=veil::meetings(g,i,false);
        if(list.empty()||list.size()>3)return false;
        g.mapRow=int(list.size())-1;
        auto key=L"visitors-"+std::to_wstring(i);
        shot(key+L"-matter");
        g.update(1.f/60,shift);
        if(g.spirit||!g.atlasSpirit)return false;
        g.update(1.f/60,pin);
        shot(key+L"-spirit");
        g.language=Language::English;shot(key+L"-en");g.language=Language::Chinese;
        g.update(1.f/60,shift);
    }
    g.mode=Mode::Playing;shot(L"visit-pin");
 }
 reset();g.mode=Mode::Forge;g.forgeTab=1;g.selected=3;shot(L"forge-merchant");
 g.selected=9;shot(L"forge-recipe");
 {
    Input key;key.enterPressed=true;g.update(1.f/60,key);
    if(!g.kit.open||g.kit.selection!=pack::recipeFor(pack::Group::Spirit,9))return false;
    shot(L"forge-workshop");
 }
 reset();auto& journal=g.save.city;
 journal.unlocked=city::caseCount-1;
 city::enter(g,0);g.route.panel=P::None;
 for(int page=0;page<city::caseCount;page++){
    auto& rec=journal.book[page];rec.accepted=true;rec.rubbing=1;
    // View any page from the book without travelling to it.
    g.spirit=false;
    city::open(g,P::Ledger,page%10);g.route.tab=page/10;
    if(!page)shot(L"print-book");
    Input key,flip,hint,accept;
    key.healPressed=flip.shiftPressed=hint.harvestPressed=accept.interactPressed=true;
    g.update(1.f/60,key);
    if(g.route.panel!=P::Lightbox||g.route.plate.page!=page)return false;
    std::wstring name=L"print-"+std::to_wstring(page);
    shot(name+L"-matter");
    g.update(1.f/60,flip);
    if(g.spirit||!g.route.plate.echo)return false;
    shot(name+L"-spirit");
    g.update(1.f/60,hint);g.update(1.f/60,accept);
    if(!city::traced(g,page))return false;
    if(page%10==0||page==9||page==23||page>=117){
        shot(name+L"-read");
        g.language=Language::English;shot(name+L"-en");g.language=Language::Chinese;
    }
    g.update(1.f/60,key);
    if(g.route.panel!=P::Ledger||g.route.selection!=page%10||g.route.tab!=page/10)return false;
 }
 city::open(g,P::Memory);shot(L"print-memory");
 journal.page().visited=0x017f;journal.page().found=0x21;
 city::open(g,P::Atlas,4);shot(L"print-caches");
 reset();
 journal.unlocked=city::caseCount-1;
 for(int ch=0;ch<city::districtCount;ch++){
    std::wstring name=L"district-"+std::to_wstring(ch);
    city::enter(g,ch*10);shot(name+L"-letter");g.route.panel=P::None;
    place(city::roomIndex,O::Witness,0);pair(name+L"-seat");
    g.interact();if(g.route.panel!=P::Talk)return false;
    shot(name+L"-witness");
    Input key;key.shiftPressed=true;g.update(1.f/60,key);
    if(g.route.panel!=P::Echo||!g.spirit)return false;
    shot(name+L"-echo");
    city::enter(g,ch*10+9,9);g.route.panel=P::None;
    auto pos=std::find_if(g.enemies.begin(),g.enemies.end(),[](const Enemy&e){return e.kind>=13;});
    if(pos==g.enemies.end())return false;
    g.enterRoom(city::roomIndex,pos->x-108,pos->y);
    for(auto& e:g.enemies)if(e.kind>=13){
        e.rite.delay=0;g.dt=.016f;wild::ritual(g,e,{});e.rite.elapsed=.69f;
    }
    shot(name+L"-court");
 }
 for(int page:{0,50}){
    city::enter(g,page);g.route.panel=P::None;
    journal.page().accepted=true;journal.page().sites[0].flags=7;
    place(city::roomIndex,O::Neighbours,0,-1,32);
    std::wstring name=page?L"coalhouse":L"refuge";
    pair(name);g.interact();if(g.route.panel!=P::Fireside)return false;pair(name+L"-meeting");
 }
 city::enter(g,0);g.route.panel=P::None;
 g.route.station=9;g.route.index=2;
 place(city::roomIndex,O::CaseTask,9*16+2);
 city::open(g,P::Accord);shot(L"worker");
 city::open(g,P::Atlas);shot(L"ward-map");
 city::open(g,P::Table);g.route.board.make(0,3468);shot(L"twin-lights");
 for(int i=0;i<int(city::Machine::Count);i++){
    city::open(g,P::Device);g.route.machine.build(city::Machine(i),139,7);
    shot(L"machine-"+std::to_wstring(i));
 }
 for(int ch=0;ch<city::districtCount;ch++){
    int leaf=ch*city::casesPerDistrict+city::mailCase;
    journal.book[leaf].accepted=true;
    g.spirit=false;
    city::enter(g,leaf,city::mailStop);g.route.panel=P::None;
    journal.page().sites[city::mailStop].flags=7;
    place(city::roomIndex,O::Neighbours,city::mailStop,-1,0);
    g.interact();if(g.route.panel!=P::Post)return false;
    if(ch==0||ch==7)pair(L"dispatch-"+std::to_wstring(ch));
    for(int step=0;step<16&&!city::deliveredMail(g,ch);step++){
        Input key;
        int turn=city::sealHint(g);
        key.shiftPressed=turn==3;key.rightPressed=turn==1;key.leftPressed=turn==-1;
        key.upPressed=turn==-2;key.downPressed=turn==2;
        g.update(1.f/60,key);
    }
    if(!city::deliveredMail(g,ch)||g.route.panel!=P::Post)return false;
    shot(L"reply-"+std::to_wstring(ch));
 }
 reset();
 for(int state:{0,1}){
    g.save.city.archiveDrained=state==1;city::refreshArchive(g);
    g.enterRoom(0,3380,448);
    g.cameraX=2590;g.cameraY=199;
    pair(state?L"drained":L"reservoir");
 }
 reset();
 journal.unlocked=city::caseCount-1;
 journal.book[city::caseCount-1-city::casesPerDistrict+1].accepted=true;
 journal.verdict.fill(1);g.save.funerals.witnessed=4095;
 place(0,O::CityDoor,0,-1,0);g.interact();
 if(g.route.panel!=P::Harbour)return false;
 shot(L"windows-book");
 Input read;read.harvestPressed=true;g.update(1.f/60,read);
 if(g.route.panel!=P::Windows||city::windowCount(g)!=12)return false;
 for(int ch=0;ch<city::districtCount;ch++){
    g.route.windowPage=ch;
    std::wstring label=L"street-"+std::to_wstring(ch);
    g.route.windowPast=true;shot(label+L"-before");
    g.route.windowPast=false;
    for(int side:{1,2}){
        journal.verdict[ch]=uint8_t(side);
        pair(label+(side==1?L"-home":L"-council"));
    }
 }
 g.route.windowPage=city::districtCount;
 for(int crown=1;crown<=4;crown++)for(int cityEnd=1;cityEnd<=4;cityEnd++){
    g.save.endingOutcome=crown;journal.outcome=uint8_t(cityEnd);
    g.language=(cityEnd+crown)%2==0?Language::Chinese:Language::English;
    pair(L"after-"+std::to_wstring(crown)+L"-"+std::to_wstring(cityEnd));
 }
 reset();return valid;
}
