// One page per known address. The drawn plane is not required to be the
// one the player occupies. Use the dialogue window itself as a print block.
struct PortraitBook:JournalArt {
    using JournalArt::JournalArt;
    void draw(){
        const auto visits=veil::knownContacts(g,g.atlasSpirit);
        if(visits.empty())return;
        int row=veil::contactIndex(g,visits);
        auto& place=visits[row];auto& a=place.spot;
        auto page=veil::describe(g,a);
        bool past=a.spirit,pinned=g.destination.same(a);
        int id=a.trader()?8:a.id;
        C rail=past?0x356678:0x875e42,light0=past?0x9af5e2:0xffcf88,
          paper=past?0x101e30:0x201d29,well=past?0x0b1526:0x151621,
          inset=past?0x172f41:0x322633;
        r.blend(0,0,UiW,UiH,0x060713,.92f);
        box(22,19,597,322,Ink);box(24,21,593,318,rail);box(25,22,591,316,paper);
        for(int i=0;i<110;i++)box(27,23+i,588,1,mix(well,paper,i/110.f));
        ln(231,23,231,286,rail);
        for(int j=0;j<3;j++){
            int h=67+j*91;
            box(222,h,18,4,Ink);ln(222,h+1,239,h+1,rail);
            gem(231,h+1,4,rail);gem(231,h+1,2,light0);
        }
        // Two native art pixels per engraving sample, with no smoothed edges.
        static Renderer stamp(164,282);
        std::fill(stamp.pixels.begin(),stamp.pixels.end(),0u);
        InterviewArt(stamp,g,id,past).window(true);
        for(int v=111;v<=274;v++){
            for(int u=44;u<=148;u++){
                uint32_t c=stamp.pixels[v*164+u];
                box(23+2*(u-44),14+2*(v-111),2,2,c&0xffffff);
            }
        }
        txt(251,zh?37:39,tr("暮临城   /   双界留影册","VESPER    /    PORTRAITS"),light0);
        std::string count=std::to_string(row+1)+" / "+std::to_string(visits.size());
        txt(567-r.textWidth(count),zh?37:39,count,Muted);
        closeButton(r,580,36);
        ln(248,57,593,57,rail);gem(248,57,2,light0);
        auto name=a.trader()?past?tr("桂婆","Grandma Gui"):tr("玛拉","Mara"):a.name(g);
        txt(250,74,name,White);
        int u=253+r.textWidth(name);
        if(u<450){
            gem(u+10,80,2,rail);
            txt(u+21,74,past?tr("灵魂界","Spirit"):tr("物质界","Matter"),light0);
        }
        std::string address=r.localized(a.room?g.rooms[a.room].name:g.rooms[0].districts[place.region].name);
        txt(250,96,clipped(r,address,268),Muted);
        r.glow(563,92,33,light0,.13f);
        if(!a.trader())LocalPortrait(r,g,563,112,id,1).inRealm(past,-1,true);
        else if(past)keeper(563,112,1);else peddler(563,112);
        ln(539,113,587,113,rail);
        wrapLines(r,250,123,334,page.memory,0xf0dfc7,3,16);
        box(244,180,351,95,well);
        box(244,180,351,25,inset);
        ln(244,180,594,180,rail);gem(255,192,3,rail);gem(255,192,1,light0);
        txt(266,zh?186:188,clipped(r,page.title,205),light0);
        txt(583-r.textWidth(page.progress),zh?186:188,page.progress,Teal);
        wrapLines(r,256,213,326,page.action,0xbdcad1,4,14);
        // A quiet strip of controls. The arrows go through visited locations,
        // including side chambers, without stopping on undiscovered cards.
        uiButton(245,280,35,25,"<",false);uiButton(284,280,35,25,">",false);
        uiButton(322,280,109,25,past?tr("Q   物质界","Q   Matter"):tr("Q   灵魂界","Q   Spirit"),false);
        uiButton(434,280,161,25,pinned?tr("Enter  取消标记","Enter   Unpin"):tr("Enter  标记此处","Enter   Pin"),true);
        uiButton(245,308,77,23,tr("J 地图","J Map"),false);
        centre(460,zh?313:315,pinned?tr("已标记    左右翻阅    M 返回游戏","Pinned    Arrows to browse    M return"):
            tr("左右翻阅    Q 对照两界    M 返回游戏","Arrows to browse   Q compare   M return"),Muted);
    }
};
