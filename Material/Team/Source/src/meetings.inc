// The atlas projects one realm at a time. A map pin is local to the session
// and does not change the hero's world, the journal or any case progress.
namespace veil {
std::string Meeting::name(const Game&g)const{
    if(id<0)return {};
    if(trader())return spirit?city::tr(g,"桂婆的旧摊","Gui's old counter"):city::tr(g,"行商玛拉","Mara, the peddler");
    return occupant(g,id,spirit);
}
std::string Meeting::detail(const Game&g)const{
    auto t=[&](const char* a,const char* b){return city::tr(g,a,b);};
    if(trader())return spirit?t("旧当票 · 赎物","Stubs and keepsakes"):t("交易 · 修补遗物","Trade and repairs");
    auto& m=g.save.funerals;
    if(m.relayed&(1<<id))return t("已捎信 · 回访","Delivered / Return");
    if(m.heard&(1<<id))return spirit==shade(id)?t("可转交口信","Deliver your message"):t("已记下口信","Message in hand");
    if(room)return room==4?t("缠根深谷","Rootbound Hollow"):t("覆写礼拜堂","Palimpsest Chapel");
    if(!spirit&&shade(id))return t("旧物 · 寻找口信","An object holds a clue");
    if(!spirit&&id==5)return t("瓷偶 · 初炉记录","Archivist of the kiln");
    if(spirit&&!shade(id))return t("余音 · 听取遗愿","Listen for a last wish");
    return t("交谈","Conversation");
}
std::vector<Meeting> meetings(const Game&g,int region,bool spirit){
    std::vector<Meeting> cards;
    auto& main=g.rooms[0];
    if(region<0||region>=int(main.districts.size()))return cards;
    auto& d=main.districts[region];
    if(!g.save.visited[d.sourceRoom])return cards;
    for(auto& a:main.objects){
        if(a.x<d.x||a.x>=d.x+d.width)continue;
        if(a.kind==ObjectKind::Npc||a.kind==ObjectKind::Merchant){
            int id=a.kind==ObjectKind::Npc?a.id:a.id+8;
            cards.push_back({id,0,a.x,a.y,a.x,a.y,spirit});
        }
        // A branch appears under its near entrance only once it is explored.
        if(a.kind==ObjectKind::Door&&a.requirement!=12&&a.targetRoom>0&&
           a.targetRoom<int(g.rooms.size())&&g.save.visited[a.targetRoom]){
            for(auto& b:g.rooms[a.targetRoom].objects)if(b.kind==ObjectKind::Npc)
                cards.push_back({b.id,a.targetRoom,b.x,b.y,a.x,a.y,spirit});
        }
    }
    std::sort(cards.begin(),cards.end(),[](auto a,auto b){return a.viaX<b.viaX;});
    return cards;
}
void readMap(Game& g,const Input& in){
    auto hit=[&](int x,int y,int w,int h){return in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;};
    const auto& main=g.rooms[0];
    int here=g.roomId==0?std::clamp(int(g.player.x/1280),0,6):0;
    for(auto& a:main.objects)if(a.kind==ObjectKind::Door&&a.requirement!=12&&a.targetRoom==g.roomId)here=int(a.x/1280);
    auto known=[&](int k){return k>=0&&k<int(main.districts.size())&&g.save.visited[main.districts[k].sourceRoom];};
    auto change=[&](int n){g.zoom=n;g.mapRow=0;g.sound(11,.37f);};
    if(in.attackPressed||(in.mousePressed&&hit(469,325,130,26))){
        auto all=knownContacts(g,g.atlasSpirit);
        if(all.empty())return;
        int k=g.zoom<0?here:g.zoom;
        auto it=std::find_if(all.begin(),all.end(),[&](auto& t){
            return k==t.region&&t.row==(g.showMeetings&&g.zoom>=0?g.mapRow:0);
        });
        if(it==all.end())it=all.begin();
        g.zoom=it->region;g.mapRow=it->row;
        g.showMeetings=g.mapPortrait=true;
        g.sound(11,.45f);return;
    }
    if(in.harvestPressed||(in.mousePressed&&hit(200,49,116,23))){
        if(g.zoom<0){change(here);g.showMeetings=true;}
        else{g.showMeetings=!g.showMeetings;g.sound(11,.43f);}
        return;
    }
    if(in.codexPressed||(in.mousePressed&&(hit(319,49,73,23)||(g.zoom>=0&&!g.showMeetings&&hit(297,284,288,25))))){
        change(g.zoom>=0?-1:here);return;
    }
    bool previous=in.leftPressed||(in.mousePressed&&g.zoom>=0&&hit(55,284,115,25));
    bool next=in.rightPressed||(in.mousePressed&&g.zoom>=0&&hit(176,284,115,25));
    if(previous||next){
        int delta=next?1:-1;
        int k=g.zoom<0?here:g.zoom;
        for(int j=0;j<7;j++){
            k=(k+delta+7)%7;
            if(known(k)){change(k);break;}
        }
        return;
    }
    if(in.mousePressed&&hit(59,76,522,g.zoom<0?141:31)){
        int k=std::clamp((in.mouseX-59)*7/522,0,6);
        if(known(k))change(g.zoom==k?-1:k);
        return;
    }
    if(g.zoom>=0&&g.showMeetings){
        auto list=meetings(g,g.zoom,g.atlasSpirit);
        int n=int(list.size());
        if(n>0){
            int d=int(in.downPressed)-int(in.upPressed);
            g.mapRow=(g.mapRow+n+d)%n;
            bool confirm=in.enterPressed||(in.mousePressed&&hit(297,284,288,25));
            for(int k=0;k<n;k++)if((in.mouseMoved||in.mousePressed)&&hit(350,124+k*51,229,48)){
                g.mapRow=k;if(in.mousePressed)confirm=true;
            }
            if(confirm){
                auto& card=list[g.mapRow];
                g.destination=g.destination.same(card)?Meeting{}:card;
                g.sound(11,.55f);
            }
        }else if(in.enterPressed||(in.mousePressed&&hit(297,284,288,25)))change(-1);
        return;
    }
    if(in.enterPressed)change(g.zoom>=0?-1:here);
}
std::string bearing(const Game&g){
    const auto& pin=g.destination;
    if(pin.id<0)return {};
    float x=pin.x,y=pin.y;
    bool via=g.roomId!=pin.room;
    if(via){
        x=pin.viaX;y=pin.viaY;
        if(g.roomId!=0)for(auto& a:g.room().objects){
            if(a.kind!=ObjectKind::Door||a.targetRoom!=0||a.requirement==12)continue;
            x=a.x;y=a.y;break;
        }
    }
    int dx=int(x-g.player.x),dy=int(y-g.player.y);
    std::string v=via?city::tr(g,"门","Door"):pin.spirit?city::tr(g,"灵","Spirit"):city::tr(g,"物","Matter");
    if(dx< -34)v+="  < "+std::to_string(-dx/16);
    else if(dx>34)v+="  "+std::to_string(dx/16)+" >";
    else if(dy>32)v+="  v";
    else if(dy< -32)v+="  ^";
    else if(!via&&g.spirit!=pin.spirit)v+="  Q";
    else v+="  E";
    return "[M]  "+pin.name(g)+"   "+v;
}
} // namespace veil
