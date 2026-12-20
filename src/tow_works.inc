namespace {
int boatmen(int k){return k==8?10:5+(k%4);}
int remaining(const Game& g){
    int k=id(g),all=flag(boatmen(k))-1;
    return countBits(all&~g.save.bell.towpath.foes[k]);
}
int pattern(int k,int ring){
    return k!=3?flag(ring):ring==0?3:ring==1?2:6;
}
bool garden(const Game& g){
    return active(g)&&id(g)==10&&g.save.bell.towpath.lights[10]==needed(10);
}
bool sequence(int k){return k==1||k==2||k==5||k==9||k==11;}
void pluck(Game& g,int index,int latch){
    int k=id(g);auto& log=g.save.bell.towpath;
    int& lit=log.lights[k];
    if(done(g,k)||lit==needed(k))return;
    auto& motion=g.line;
    int prior=lit;
    int n=next(g);
    int realm=direction(k,latch);
    bool inOrder=!sequence(k)||n==latch;
    bool isRight=realm==0||realm==1+int(g.spirit);
    motion.last=index;motion.spark=1.4f;
    if(!inOrder||!isRight||!aligned(k,latch,motion.clock)){
        motion.signal=-1;
        g.notify(!inOrder?tr(g,"听下一处的回声。留意发亮的缺口。","Find the answering chime. Watch the bright notch."):
            !isRight?(realm==2?tr(g,"反向穿索，落到灵界。","Reverse the line. Land in Spirit."):
            tr(g,"反向穿索，落到现世。","Reverse the line. Land in Matter.")):
            tr(g,"镜片没有接到光。等白针指向金色。","The lens missed the beam. Wait for gold."),3);
        g.sound(19,.4f);return;
    }
    if(k==3)lit^=pattern(k,latch);
    else lit|=pattern(k,latch);
    if(lit==prior)return;
    motion.signal=1;
    auto end=g.room().spans[index].end(g.spirit);
    g.burst(float(end.x),float(end.y-16),place(k).light,25);
    g.sound(lit==needed(k)?30:20+latch,.59f);g.progressDirty=true;
    if(ready(g)){
        g.player.energy=std::min(g.player.maxEnergy,g.player.energy+20);
        g.notify(garden(g)?tr(g,"棚顶落雨了。回到现世，沿树根往东。","Rain on canvas. Return to Matter at the eastern root."):
            tr(g,"机关已解开。去东端取回船上的旧物。","The mechanism opens. Recover a keepsake to the east."),4);
    }else if(k==8&&lit==needed(k))g.notify(hint(g),4);
    else if(k==3)g.notify(tr(g,"发亮的石英   ","Lit quartz   ")+std::to_string(countBits(lit))+" / 3",3);
    else g.notify(place(k).name.get(g.language)+std::string("    ")+std::to_string(countBits(lit))+" / "+std::to_string(notes(k)),2);
}
void finish(Game& g){
    int k=id(g);auto& s=g.save;
    bool gift=!done(g,k);
    if(gift){
        s.bell.home.keepsakes|=flag(k);s.shards+=42;
        pack::give(g,pack::Ether,1,false);
        g.player.energy=g.player.maxEnergy;
    }
    g.sound(24,.67f);g.writeSave();
    auto& v=g.investigation;v={};v.page=bell::Page::Keepsake;v.item=k;v.examined=gift;
    g.attackBuffer=g.jumpBuffer=0;
}
}
bool ready(const Game& g){
    return active(g)&&g.save.bell.towpath.lights[id(g)]==needed(id(g))&&
         (id(g)!=8||remaining(g)==0);
}
bool unlocked(const Game& g){return ready(g)&&(!garden(g)||!g.spirit);}
bool aligned(int k,int latch,float time){
    return k!=6||std::cos(time*1.77f+latch*2.094f)>.23f;
}
int direction(int k,int i){
    if(k==4)return 2;
    if(k==7)return i==1?1:2;
    if(k==9)return i==1?2:1;
    if(k==11)return i==1?1:2;
    return 0;
}
int next(const Game& g){
    int k=id(g),lit=g.save.bell.towpath.lights[k];
    if(k==3){
        // Inverse of the three coupled toggles. Also a shortest route
        // when the player comes back after arbitrary experiments.
        int a=lit^7;
        if(a&1)return 0;
        if(a&4)return 2;
        if(a)return 1;
    }else for(int j=0;j<notes(k);j++){
        int i=charts[k].order[j];if(!(lit&flag(i)))return i;
    }
    return -1;
}
void write(std::ostream& out,const Record& a){
    out<<"FISH "<<a.inside<<' '<<a.rest<<' '<<a.visited<<' '<<a.gift;
    for(int i=0;i<count;i++)out<<' '<<a.lights[i]<<' '<<a.foes[i];
    out<<'\n';
}
bool read(std::istream& in,Record& a){
    a={};if(in.eof())return true;
    in>>std::ws;if(in.eof())return true;
    std::string tag;
    if(!(in>>tag>>a.inside>>a.rest>>a.visited>>a.gift)||tag!="FISH")return false;
    if(a.inside< -1||a.inside>=count||a.rest<0||a.rest>1||(a.rest&&a.inside<0)||
       a.visited<0||a.visited>=flag(count)||a.gift<0||(a.gift&~a.visited))return false;
    if(a.inside>=0&&!(a.visited&flag(a.inside)))return false;
    for(int i=0;i<count;i++){
        if(!(in>>a.lights[i]>>a.foes[i])||a.lights[i]<0||a.lights[i]>needed(i)||
           a.foes[i]<0||a.foes[i]>=flag(boatmen(i)))return false;
        if((a.foes[i]||a.lights[i])&&!(a.visited&flag(i)))return false;
    }
    return true;
}
bool valid(const Save& s){
    const auto& a=s.bell.towpath;
    if(a.inside>=0&&(s.room||s.city.inside||s.funerals.inside||(s.bell.district&west::Inside)||s.bell.home.pending))return false;
    if(s.bell.home.keepsakes&~a.visited)return false;
    for(int i=0;i<count;i++)if(s.bell.home.keepsakes&flag(i))
        if(a.lights[i]!=needed(i)||(i==8&&a.foes[i]!=flag(boatmen(i))-1))return false;
    return true;
}
void enter(Game& g,int k,bool reload){
    if(k<0||k>=count)return;
    auto& log=g.save.bell.towpath;
    if(!reload)log.rest=0;
    log.inside=k;log.visited|=flag(k);
    int old=int(g.rooms.size());
    if(old<=room)g.rooms.resize(room+1);
    for(int j=old;j<room;j++){g.rooms[j].id=j;g.rooms[j].playable=false;}
    auto& area=g.rooms[room];area=Room{};terrainAt(area,k);
    float x=float(col(10)),y=float(row(charts[k].level[0]));
    if(log.rest)for(auto& o:area.objects)if(o.kind==ObjectKind::Towpath&&o.targetRoom==int(Sign::Mooring)){x=o.x;y=o.y;}
    g.spirit=false;g.enterRoom(room,x,y);g.mode=Mode::Playing;
    g.messageTime=g.questNoticeTime=0;g.flash=.12f;
    if(!reload){
        g.save.trackedQuest=watch;g.announceQuest(say(g,place(k).goal));g.writeSave();g.sound(24,.51f);
    }
}
void restore(Game& g){
    int k=g.save.bell.towpath.inside;
    if(k>=0)enter(g,k,true);
}
void respawn(Game& g){
    g.player=Player{};g.player.body=g.save.body;g.player.weapon=g.save.weapon;g.player.soul=g.save.soul;
    g.applyTraits();g.player.hp=g.player.maxHp;g.player.energy=g.player.maxEnergy;
    enter(g,id(g),true);g.notify(tr(g,"营火还亮着。引船索的位置没有改变。","The fire is lit. Your work on the lines holds."),4);
}
void leave(Game& g,bool forward){
    int k=id(g);auto& a=place(k);
    if(forward&&!done(g,k))return;
    auto& log=g.save.bell.towpath;
    log.inside=-1;log.rest=0;
    g.spirit=false;g.investigation={};g.mode=Mode::Playing;
    g.enterRoom(0,float(col(forward?a.outX:a.tx)),float(row(forward?a.outY:a.ty)));
    if(g.save.trackedQuest==watch)g.save.trackedQuest=0;
    g.player.invuln=1.6f;g.writeSave();g.sound(25,.4f);
    g.notify(forward?tr(g,"沿河走到了前面的街区。","A shortcut along the river."):tr(g,"回到原来的入口。","Back at the entrance."),3);
}
bool defeated(const Game& g,int slot){
    int i=slot-first;
    return active(g)&&i>=0&&i<maxFoes&&(g.save.bell.towpath.foes[id(g)]&flag(i));
}
void arm(Game& g,Enemy& e){
    if(!active(g)||e.id<first||e.id>=first+maxFoes)return;
    const int k=id(g),n=e.id-first;
    using namespace wild;
    constexpr int breed[count][2]={{Shell,Sexton},{Puppet,Fox},{Railjaw,Rivet},{Sexton,Usurer},
        {Leech,Hart},{Bloom,Fox},{Banner,Usurer},{Rivet,Railjaw},{Sexton,Shell},{Salamander,Rivet},{Bloom,Hart},{Puppet,Banner}};
    bool flying=e.kind==2||e.kind==7;
    e.breed=flying?(k%2?Owl:Ray):breed[k][(n/2)%2];
    // Guards in the narrow alley are anchored and present in both worlds.
    e.tethered=k!=8&&(n%3==1);
    e.stampSpirit=(n/3)%2==0;e.reversePair=false;
    if(k==8){e.breed=flying?Kite:n%2?Sexton:Shell;e.hp=e.maxHp=86.f+g.save.cycle*12;}
}
void killed(Game& g,const Enemy& e){
    if(!active(g)||e.id<first||e.id>=first+maxFoes)return;
    g.save.bell.towpath.foes[id(g)]|=flag(e.id-first);g.progressDirty=true;
    if(id(g)==8&&remaining(g)==0)g.announceQuest(tr(g,"最后一个守链者倒下了。","The last chain guard falls."));
}
std::string hint(const Game& g){
    if(!active(g))return {};
    int k=id(g),n=next(g);
    if(k==8&&remaining(g)&&n<0)return tr(g,"守链者   剩下 ","Chain guards   ")+std::to_string(remaining(g));
    if(ready(g)){
        if(garden(g)&&g.spirit)return tr(g,"Q  回现世，走到东边的树根。","Q to Matter. Walk to the eastern root.");
        return tr(g,"东边的水门已经开了。","The eastern gate is open.");
    }
    return say(g,place(k).tip);
}
std::string marker(const Game& g,const Object& o){
    int k=o.id;
    switch(Sign(o.targetRoom)){
        case Sign::Entrance:return say(g,place(k).name)+(done(g,k)?tr(g,"  · 已寻回"," / Found"):tr(g,"  · 支路"," / Branch"));
        case Sign::Back:return tr(g,"原路离开","Return");
        case Sign::Mooring:return tr(g,"靠岸   /   登记复活点","Moor   /   Set camp");
        case Sign::Summit:return g.save.bell.towpath.gift&flag(k)?tr(g,"空木匣","Empty coffer"):tr(g,"高处的工具匣","Rooftop kit");
        case Sign::Plaque:return tr(g,"船匠的刻痕","Read the marks");
        case Sign::Exit:return unlocked(g)||done(g,k)?tr(g,"取回旧物，前往东岸","Keepsake and east exit"):tr(g,"查看水门","Check sluice");
        default:return {};
    }
}
void use(Game& g,const Object& o){
    auto& a=g.save.bell.towpath;
    int k=o.id;
    if(Sign(o.targetRoom)==Sign::Entrance){
        if(g.roomId==0)enter(g,k);
        return;
    }
    if(!active(g)||id(g)!=k)return;
    switch(Sign(o.targetRoom)){
        case Sign::Back:leave(g,false);return;
        case Sign::Exit:
            if(unlocked(g)||done(g,k))finish(g);
            else{g.notify(hint(g),6);g.sound(19,.41f);}
            return;
        case Sign::Summit:
            if(!g.spirit){g.notify(tr(g,"灵界里，铜锁已经锈穿。","The lock has rusted through in Spirit."),4);return;}
            if(a.gift&flag(k)){g.notify(say(g,place(k).discovery),5);return;}
            a.gift|=flag(k);
            pack::give(g,k%2?pack::Silver:pack::Jade,4);
            pack::give(g,k%3?pack::Salve:pack::Wind,1);
            g.save.shards+=26;g.sound(12);g.notify(say(g,place(k).discovery),6);
            g.writeSave();return;
        case Sign::Mooring:
            a.rest=1;g.player.hp=g.player.maxHp;g.player.energy=g.player.maxEnergy;g.player.flasks=3;
            g.sound(12,.53f);g.writeSave();
            g.notify(tr(g,"已在这里靠岸。离开支路时恢复大路上的复活点。","Moored here. Exit to restore the previous mainland camp."),4);return;
        case Sign::Plaque:
            g.notify(hint(g),7);g.sound(21,.42f);return;
        default:return;
    }
}
void page(Game& g,const Input& in){
    auto& s=g.investigation;
    if(in.escPressed||in.rightMousePressed||(in.mousePressed&&in.mouseY>=291&&in.mouseX<295)){
        s={};g.player.invuln=1;return;
    }
    if(in.enterPressed||in.interactPressed||(in.mousePressed&&in.mouseY>=291&&in.mouseX>=295)){
        g.attackBuffer=g.jumpBuffer=0;leave(g,true);
    }
}
void advance(Game& g,const Input&){
    auto& m=g.line;
    m.clock+=g.dt;m.spark=std::max(0.f,m.spark-g.dt);
    if(!active(g))return;
    m.danger=std::max(0.f,m.danger-g.dt);
    int k=id(g);
    if(k==6&&m.cast.hooked>=0){
        int a=g.room().spans[m.cast.hooked].latch;
        if(a>=0&&!aligned(k,a,m.clock-g.dt)&&aligned(k,a,m.clock))g.sound(21,.43f);
    }
    // A successful repair alters the region in real time.
    float target=float(countBits(g.save.bell.towpath.lights[k]))/notes(k);
    m.length+=std::clamp(target-m.length,-g.dt*.36f,g.dt*.36f);
    if(k==2||k==5||k==8){
        m.drift=k==5?-42.f:k==8?23.f:48.f*m.length;
    }
    if(k==7||k==10||k==11){
        float wind=std::sin(m.clock*1.4f+k*.72f);
        m.push=(g.spirit?1.f:-1.f)*(k==10?49.f:31.f)*wind;

    }
}
QuestView quest(const Game& g){
    QuestView q;q.id=watch;q.state=QuestState::Active;
    auto& m=g.save.bell.towpath;
    int k=active(g)?id(g):0;
    if(!active(g)){
        while(k<count-1&&done(g,k))k++;
        for(int j=0;j<count;j++)if((m.visited&flag(j))&&!done(g,j)){k=j;break;}
    }
    auto& route=place(k);
    q.title=tr(g,"引船索   ","Towlines   ")+std::to_string(finished(g))+" / 12";
    q.reward=tr(g,"每处 42 魂屑。4 处伸长引船索，8 处回魂，12 处获得空中再跳。","42 shards each. At 4 gain reach, 8 recover energy, 12 gain an air jump.");
    if(!active(g)){
        if(finished(g)==count){
            q.state=QuestState::Completed;q.objective=tr(g,"十二段日子都记在手记里了。","All twelve moments are in the journal.");return q;
        }
        q.targetRoom=0;q.targetX=float(col(route.tx));q.targetY=float(row(route.ty));
        q.objective=say(g,route.name)+"   /   "+say(g,route.goal);return q;
    }
    q.title=say(g,route.name);
    q.targetRoom=room;q.targetX=float(col(g.room().w-9));q.targetY=float(row(charts[k].level[8]));
    q.objective=say(g,route.goal)+"  "+hint(g);
    int i=next(g);
    if(i>=0){
        const auto& a=g.room().spans[i];
        int dest=direction(k,i);
        Point point=a.end(dest?dest==1:g.spirit);
        q.targetX=float(point.x);q.targetY=float(point.y);
        if(dest)q.realm=3-dest;
    }else if(k==8){
        for(auto& e:g.enemies)if(!e.dead&&e.id>=first){q.targetX=e.x;q.targetY=e.y;break;}
    }else if(garden(g))q.realm=1;
    return q;
}
