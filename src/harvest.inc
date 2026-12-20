// A location id includes the streamed case. An edited cell in a previous
// ward must never reappear in a different ward that happens to share its x/y.
namespace {
bool waterworks(const Game&g,int x,int y){
    const auto& m=g.room();
    for(auto& pair:m.spans)for(auto& end:{pair.a,pair.b})
        if(std::abs(x-end.x/Tile)<2&&y>=end.y/Tile-3&&y<=end.y/Tile+1)return true;
    if(g.roomId==0&&relay::fixture(x,y))return true;
    if(g.roomId==0&&x>=0&&x<560){
        auto& stop=duet::house(x/80);
        if(std::abs(x%80-stop.pipe)<=1&&y>=std::min(39,duet::lip(x/80))&&y<=stop.bed+1)return true;
        for(auto n:{stop.light,stop.dark})
            if(std::abs(x%80-n.col)<=2&&y>=n.row-3&&y<=n.row+2)return true;
    }
    if(g.roomId==0&&x>=ArchivePool.left-1&&x<=ArchivePool.right+1&&
        y>=ArchivePool.surface-1&&y<=ArchivePool.bed+1)return true;
    if(city::isActive(g))for(auto& a:g.route.sites)if(a.valveLeft>=0&&x>=a.valveLeft-1&&
        x<=a.valveRight+1&&y>=a.water-1&&y<=a.bed+1)return true;
    for(int u=x-1;u<=x+1;u++)for(int v=y-1;v<=y+1;v++)if(m.at(u,v)==T::Water)return true;
    return false;
}
bool underHouse(const Room& r,int x,int y){
    for(const auto& a:r.buildings)
        if(x>=a.x-1&&x<=a.x+a.width&&y>=a.floor-1&&y<a.floor+3)return true;
    for(const auto& a:r.supports)if(std::abs(x-a.x)<2&&std::abs(y-a.foot)<3)return true;
    return false;
}
bool planted(const Game&g,int x,int y){
    auto it=g.save.bag.changed.find(key(g,x,y));
    return it!=g.save.bag.changed.end()&&(it->second==Edict::Planted||it->second==Edict::DugAndPlanted);
}
bool accessible(const Game& g,float x,float y,int tx,int ty){
    auto& p=g.player;
    float dx=x-p.x,dy=y-p.y+12;
    if(dx*dx+dy*dy>84*84)return false;
    for(int j=1;j<14;j++){
        float u=p.x+dx*j/14.f,v=p.y-12+dy*j/14.f;
        if(int(u/16)==tx&&int(v/16)==ty)break;
        if(g.solidAt(u,v))return false;
    }
    return true;
}
void collected(Game& g,Node& n){
    if(n.gone)return;
    n.gone=true;g.save.bag.changed[n.key]=Edict::Gathered;
    int amount=n.richness;g.progressDirty=true;
    int companion=g.save.city.familiar;
    if(companion==0&&(n.material==Timber||n.material==Flax))++amount;
    if(companion==1&&n.material==Reed)amount+=2;
    if(companion==2&&(n.draw==Draw::Herb||n.draw==Draw::Bud||n.draw==Draw::Pool))
        g.player.hp=std::min(g.player.maxHp,g.player.hp+12);
    if(g.save.album.worn==0&&(n.draw==Draw::Herb||n.draw==Draw::Pool)){
        amount++;g.player.hp=std::min(g.player.maxHp,g.player.hp+5);
    }
    give(g,n.material,amount);
    if(g.player.body==Body::Rowan&&n.draw!=Draw::Stone)g.player.hp=std::min(g.player.maxHp,g.player.hp+9);
    g.burst(float(n.x),float(n.y)-6,item(n.material).color,18);g.sound(7,.64f);
}
}
bool handhold(const Game& g,int x,int y){
    if(x<0||y<0||x>=g.room().w||y>=g.room().h)return false;
    auto it=g.save.bag.changed.find(key(g,x,y));
    return it!=g.save.bag.changed.end()&&
         (it->second==Edict::Removed||it->second==Edict::DugAndPlanted);
}
bool available(const Game& g,const Node& n){
    return !n.gone&&(!n.realm||n.realm==1+int(g.spirit));
}
// A trace has a metal face and a memory face. They occupy the same rock:
// cutting either spends both, so choosing a world matters at each branch.
static int faceOf(const Game& g,int x,int y,bool echo){
    const auto& m=g.room();
    if(x<0||y<0||x>=m.w||y>=m.h||m.at(x,y)!=T::Stone)return -1;
    unsigned k=unsigned(y*m.w+x);
    const auto& seams=g.kit.seams;
    if(k>=seams.size()||!seams[k])return -1;
    static constexpr int metals[]={Copper,Iron,Silver,Cinder,Iron,Copper,Silver,Cinder};
    static constexpr int echoes[]={Crystal,Jade,Flax,Crystal,Crystal,Flax,Jade,Flax};
    return (echo?echoes:metals)[seams[k]-1];
}
int mineral(const Game& g,int x,int y){return faceOf(g,x,y,g.spirit);}
namespace {
void traceSeams(Game& g,unsigned seed){
    auto& ore=g.kit.seams;
    const auto& m=g.room();
    ore.assign(m.tiles.size(),0);
    // Bent lodes cross cell edges. Dates of discovery, drainage, and chip
    // order never affect which ore the unmined half of a vein contains.
    for(int row=22;row<=m.h-4;row+=8)for(int col=4;col<m.w-4;col+=12){
        unsigned code=noise(seed^(col*3907u+row*617u));
        int x=col+int(code%9),y=row+int((code>>12)%7);
        int dx=(code>>21)&1?1:-1,dy=(code>>7)&1?1:-1;
        int n=4+int((code>>22)%6);
        int kind=y<36?int((code>>11)%2):y<51?int((code>>3)%3):int((code>>9)%4);
        if(code%3==0)kind+=4;
        auto vein=[&](int a,int b){
            if(a<3||a>=m.w-3||b<8||b>=m.h-3||m.at(a,b)!=T::Stone||
               m.at(a,b-1)==T::Air||m.at(a,b-1)==T::Platform)return;
            if(g.roomId==0&&m.at(a,0)!=T::Air&&b>=28&&
               (m.at(a,0)==T::WardenGate||m.at(a,0)==T::CrownGate||m.at(a,0)==T::ChoirGate))return;
            if(waterworks(g,a,b)||underHouse(m,a,b))return;
            ore[b*m.w+a]=uint8_t(kind+1);
        };
        for(int i=0;i<n;i++){
            vein(x,y);
            unsigned path=noise(code+i*13u);
            if(i==n/2){vein(x-dx,y+dy);vein(x-dx,y+2*dy);}
            if(path%4==1)dy=-dy;
            if(path%5>=2)x+=dx;else y+=dy;
        }
    }
}
}
void prepare(Game&g){
    auto& a=g.kit;auto& m=g.rooms[g.roomId];auto& delta=g.save.bag.changed;
    a.effort=a.stroke=0;a.open=a.forge=false;a.flora.clear();a.aim={};a.worked={};a.buildX=a.buildY=-1;
    a.sling=0;a.wallCd=0;a.pinX=a.pinY=-1;a.compass=0;a.stompCd=0;a.needRelease=a.pickHeld=false;
    auto root=prefix(g);
    // Rebuild from the unedited terrain, including when revisiting a resident
    // room in this process. Reapply the overlay after material placement.
    auto begin=delta.lower_bound(root),end=delta.lower_bound(root+nodeSpace);
    for(auto it=begin;it!=end;it++){
        size_t k=it->first-root;if(k>=m.tiles.size()||(g.roomId==0&&relay::fixture(int(k%m.w),int(k/m.w))))continue;
        m.tiles[k]=it->second==Edict::Planted?T::Air:T::Stone;
    }
    const unsigned seed=g.save.seed+root*43u+239u;
    traceSeams(g,seed);
    auto sprout=[&](int x,int y,int mat,int realm,Draw draw,int amount){
        uint32_t id=root+nodeSpace+y*m.w+x;
        bool cut=delta.find(id)!=delta.end();
        int u=x*16+8;
        int h=int(groundY(m,x,y,float(u)));
        int v=draw==Draw::Stone?h+6:h;
        a.flora.push_back({x,y,u,v,mat,realm,draw,id,amount,cut});
    };
    for(int y=3;y<m.h-3;y++)for(int x=3;x<m.w-3;x++){
        if(m.at(x,y)!=T::Stone||tide::plug(g,x,y)>=0||(g.roomId==0&&relay::fixture(x,y)))continue;
        // A drained bed still carries the same harvest. Restoring a save or
        // crossing a district boundary cannot turn reeds into fresh ore.
        bool wet=m.at(x,y-1)==T::Water;
        if(!wet&&g.roomId==0&&x>ArchivePool.left&&x<ArchivePool.right&&
           y>ArchivePool.surface&&y<=ArchivePool.bed)wet=true;
        if(!wet&&city::isActive(g))for(const auto& s:g.route.sites)
            if(s.valveLeft>=0&&x>s.valveLeft&&x<s.valveRight&&y>s.water&&y<=s.bed){wet=true;break;}
        if(!wet&&m.at(x,y-1)!=T::Air)continue;
        unsigned v=noise(seed+x*73u+y*541u);
        bool staged=g.roomId==0&&y<34&&x<=65&&(x==19||x==22||x==40||x==43||x==65);
        if(!staged&&v%(wet?4u:7u)!=0)continue;
        if(!staged&&underHouse(m,x,y)&&!wet)continue;
        bool busy=false;
        for(auto& o:m.objects)if(std::abs(o.x-(x*16+8))<26&&std::abs(o.y-y*16)<28){busy=true;break;}
        if(!staged&&busy)continue;
        if(!staged&&m.at(x,y-2)!=T::Air&&!wet)continue;
        if(wet){sprout(x,y,Reed,0,Draw::Pool,2+int(v%3));continue;}
        int n=int((v>>6)%20),q=int((v>>14)%3);
        if(staged){
            if(x==19)sprout(x,y,Timber,1,Draw::Wood,4);
            if(x==22)sprout(x,y,Crystal,2,Draw::Crystal,2);
            if(x==40)sprout(x,y,Copper,1,Draw::Stone,3);
            if(x==43)sprout(x,y,Dew,1,Draw::Herb,3);
            if(x==65)sprout(x,y,Flax,2,Draw::Bud,2);
        }else if(n<6){
            int id=n==0?Flax:n==1||n==2?Lily:n==3?Jade:n==4?Crystal:y>=38?Jade:Flax;
            sprout(x,y,id,2,id==Flax?Draw::Bud:id==Lily?Draw::Herb:Draw::Crystal,1+q);
        }else if(n<12){
            int id=y>39?(n<11?Morel:Dew):n%2?Timber:Dew;
            sprout(x,y,id,1,id==Timber?Draw::Wood:Draw::Herb,2+q);
        }else{
            int id=(y>49&&n==19)?Silver:(n==12&&y>=61)?Cinder:n%4==0?Silver:
                y>35&&n%4!=1?Iron:n==18?Iron:Copper;
            sprout(x,y,id,1,Draw::Stone,1+q);
        }
    }
    std::sort(a.flora.begin(),a.flora.end(),[](const Node& l,const Node& r){return l.x<r.x;});
    for(auto it=begin;it!=end;it++){
        size_t k=it->first-root;if(k>=m.tiles.size()||(g.roomId==0&&relay::fixture(int(k%m.w),int(k/m.w))))continue;
        m.tiles[k]=it->second==Edict::Removed?T::Air:T::Platform;
    }
}
bool mayDig(const Game& g,int x,int y){
    const auto& m=g.room();
    if(g.roomId==west::room&&((x>=69&&x<=93&&y<57)||(x>=118&&x<=195&&y<=35)))return false;
    if(x<3||x>=m.w-3||y<3||y>=m.h-3||m.at(x,y)!=T::Stone)return false;
    if(waterworks(g,x,y)||underHouse(m,x,y))return false;
    if(wake::active(g)){
        int i=g.save.funerals.current;
        if((x>=wake::west(i)-4&&x<=wake::east(i)+3&&y>=wake::ledge(i)-3&&y<=wake::ledge(i)+2)||
           ((std::abs(x-wake::shaft(i))<4||std::abs(x-wake::mouth(i))<4)&&y>=wake::vault(i)-2&&y<=wake::vault(i)+2))
            return false;
    }
    // The buried part of a locked seal is permanent too.
    if(g.roomId==0&&y>=28){
        auto cap=m.at(x,0);
        if(cap==T::WardenGate||cap==T::ChoirGate||cap==T::CrownGate)return false;
    }
    auto near=[&](float u,float v){return std::abs(u-x*16-8)<28&&v>=y*16-37&&v<=y*16+20;};
    for(auto& o:m.objects)if(near(o.x,o.y))return false;
    for(auto& e:m.spawns)if(near(e.x,e.y))return false;
    if(g.save.checkpointRoom==g.roomId&&near(g.save.checkpointX,g.save.checkpointY))return false;
    if(city::isActive(g))for(const auto& a:g.route.sites)if(a.chamber&&
        (std::abs(x*16+8-a.west)<94||std::abs(x*16+8-a.east)<94)&&
        (std::abs(y*16-a.deep)<34||std::abs(y*16-a.upperWest)<32||std::abs(y*16-a.upperEast)<32))return false;
    // Leave one tooth of stone supporting a seal, a root or an upright door.
    bool face=false;
    for(int d:{-1,1})for(auto t:{m.at(x+d,y),m.at(x,y+d)}){
        if(t==T::Air||t==T::Platform)face=true;
        if(t==T::WardenGate||t==T::CrownGate||t==T::ChoirGate)return false;
    }
    if(!face)return false;
    for(auto& node:g.kit.flora)if(node.col==x&&node.row==y&&!node.gone)return false;
    return true;
}
bool remove(Game& g,int tx,int ty){
    auto& m=g.rooms[g.roomId];
    int x=tx*16+8,y=ty*16+8;
    if(tx<1||ty<1||tx>=m.w-1||ty>=m.h-1||!accessible(g,float(x),float(y),tx,ty))return false;
    auto id=key(g,tx,ty);
    if(planted(g,tx,ty)){
        auto& d=g.save.bag.changed;
        if(d[id]==Edict::DugAndPlanted)d[id]=Edict::Removed;
        else d.erase(id);
        m.tiles[ty*m.w+tx]=T::Air;
        g.progressDirty=true;give(g,Timber,1);g.burst(float(x),float(y),item(Timber).color,9);g.sound(4);return true;
    }
    if(!mayDig(g,tx,ty))return false;
    int d=tide::plug(g,tx,ty);
    if(d>=0){
        tide::knock(g,d);
        g.kit.needRelease=true;
        give(g,Jade,2);
        return true;
    }
    int prize=mineral(g,tx,ty);
    if(prize>=0&&tide::complete(g.save.song)==7){
        give(g,faceOf(g,tx,ty,!g.spirit),1,false);
    }
    m.tiles[ty*m.w+tx]=T::Air;g.save.bag.changed[id]=Edict::Removed;g.progressDirty=true;
    if(prize>=0&&g.save.album.worn==4){
        give(g,prize,1,false);
        g.burst(float(x),float(y),0xff9659,15);
        for(auto& e:g.enemies)if(!e.dead&&std::hypot(e.x-x,e.y-y)<111)g.damageEnemy(e,28,0);
    }
    if(prize<0)prize=Flint;
    give(g,prize,1);
    if(prize!=Flint){g.sound(7,.45f);g.burst(float(x),float(y),item(prize).color,10);}
    g.burst(float(x),float(y),item(prize).color,12);g.sound(4);return true;
}
bool build(Game&g,int x,int y){
    auto& m=g.rooms[g.roomId];
    auto& stock=g.save.bag.stock;
    if(stock[Timber]==0&&stock[Seed]==0){tell(g,tr(g,"需要赤榆枝或灵种。","Find red elm or a root seed."));return false;}
    if(x<2||y<2||x>=m.w-2||y>=m.h-2||m.at(x,y)!=T::Air||waterworks(g,x,y)||
        (g.roomId==0&&wake::rail(g.save.funerals,x,y,g.spirit))||
        !accessible(g,x*16.f+8,y*16.f+8,x,y))return false;
    for(const auto& o:m.objects)if(std::abs(o.x-x*16-8)<17&&std::abs(o.y-y*16)<26)return false;
    bool rooted=false;
    for(int j=1;j<=5;j++){
        if(m.at(x,y+j)==T::Stone||m.at(x+j,y)==T::Stone||m.at(x-j,y)==T::Stone)rooted=true;
    }
    if(!rooted&&!planted(g,x-1,y)&&!planted(g,x+1,y))return false;
    auto id=key(g,x,y);
    auto& delta=g.save.bag.changed;
    bool dug=delta.find(id)!=delta.end();
    delta[id]=dug?Edict::DugAndPlanted:Edict::Planted;
    stock[stock[Seed]?Seed:Timber]--;
    m.tiles[y*m.w+x]=T::Platform;
    g.burst(x*16.f+8,y*16.f,0x92e49f,10);g.sound(7,.64f);g.progressDirty=true;
    return true;
}
void locate(Game&g){
    auto& a=g.kit;
    a.pinX=a.pinY=-1;a.pinSide=0;a.compass=.31f;
    int id=a.pin;
    if(id<0||id>=Tea)return;
    const auto& m=g.room();
    int x=int(g.player.x)/16,y=int(g.player.y)/16;
    float best=1.e20f;
    auto rate=[&](int dx,int dy,int side,int extra){
        // Include a modest cost for a side change or a deep excavation.
        if(g.roomId==0){
            for(int col:{158,318,442,478})if(std::min(x,dx)<col&&std::max(x,dx)>=col&&
                g.tileSolid(m.at(col,0),g.spirit))return;
        }
        float dist=std::hypot(dx-x,1.37f*(dy-y))+extra+(side&&side!=int(g.spirit)+1?3:0);
        if(dist>=best)return;
        best=dist;a.pinX=dx;a.pinY=dy;a.pinSide=side;
    };
    for(auto& n:a.flora)if(n.material==id&&!n.gone)rate(n.col,n.row,n.realm,0);
    if(id==Fang||id==Cinder){
        for(const auto& e:g.enemies)if(!e.dead&&(id==Fang?(e.kind!=2&&e.kind!=4&&e.kind!=5&&e.kind!=7):
           (city::marked(g,e.id)||e.kind>=10)))rate(int(e.x)/16,int(e.y)/16,0,id==Fang?0:8);
    }
    if(id>Flax&&id!=Cinder)return;
    if(id!=Copper&&id!=Iron&&id!=Jade&&id!=Silver&&id!=Flax&&id!=Cinder&&id!=Crystal&&id!=Flint)return;
    int limit=id==Flint?7:35;
    for(int v=std::max(3,y-limit);v<std::min(m.h-3,y+limit+1);v++)
        for(int u=std::max(3,x-limit);u<std::min(m.w-3,x+limit+1);u++){
            if(m.at(u,v)!=T::Stone)continue;
            int side=0;
            if(id==Flint){if(mineral(g,u,v)>=0)continue;}
            else if(faceOf(g,u,v,false)==id)side=1;
            else if(faceOf(g,u,v,true)==id)side=2;
            else continue;
            if(mayDig(g,u,v))rate(u,v,side,4);
        }
}
void tick(Game&g,Input& in){
    if(g.kit.pin>=0&&(g.kit.compass-=g.dt)<=0)locate(g);
    auto& a=g.kit;
    for(auto p:{&a.lamp,&a.speed,&a.venom,&a.armor,&a.charge,&a.spark,&a.stroke,&a.shell,
                &a.retort,&a.ward,&a.stompCd,&a.freeze,&a.wallCd})
        if(*p>0)*p=std::max(0.f,*p-g.dt);
    for(int i=0;i<4;i++)if(in.numberPressed[i]){
        use(g,g.save.bag.hot[i]);
        if(g.route.panel!=city::Panel::None)return;
    }
    // Mouse mining starts only on a fresh world click. Holding down after
    // choosing a menu item cannot start a dig or a combat action.
    if(!in.mouseHeld)a.pickHeld=false;
    if(in.mousePressed){
        float mx=g.cameraX+in.mouseX*1.5f,my=g.cameraY+in.mouseY*1.5f;
        int x=int(mx/Tile),y=int(my/Tile);
        bool pick=false;
        if(std::hypot(mx-g.player.x,my-g.player.y+12)<82){
            pick=(mayDig(g,x,y)||planted(g,x,y))&&accessible(g,x*16.f+8,y*16.f+8,x,y);
            if(!pick)for(const auto& n:a.flora)if(available(g,n)&&
                std::hypot(mx-n.x,my+5-n.y)<21&&accessible(g,float(n.x),float(n.y)-4,n.col,n.row)){
                pick=true;break;
            }
        }
        a.pickHeld=pick;
        if(pick){in.attackPressed=false;in.harvestPressed=true;}
    }
    if(a.pickHeld&&in.mouseHeld)in.harvest=true;
}
void work(Game&g,const Input&in){
    auto& a=g.kit;
    auto& p=g.player;
    float mx=g.cameraX+1.5f*in.mouseX,my=g.cameraY+1.5f*in.mouseY;
    int tx=int(mx/16),ty=int(my/16);
    bool pointed=std::hypot(mx-p.x,my-p.y+12)<82;
    a.buildX=pointed?tx:int((p.x+32*p.facing)/16);
    a.buildY=pointed?ty:int((p.y-25)/16);
    a.aim={};
    if(in.buildPressed){
        if(!build(g,a.buildX,a.buildY)&&a.notice<=0)
            tell(g,tr(g,"在四格内找一处靠近岩壁的空位。","Aim near stone within four tiles."));
        return;
    }
    bool hold=(in.harvest||in.harvestPressed)&&(!a.pickHeld||pointed);
    if(!hold)a.needRelease=false;
    if(a.needRelease)return;
    bool atShell=in.down&&tide::plug(g,int(p.x/16),int(p.y+8)/16)>=0&&
        g.room().at(int(p.x/16),80)==T::Stone;
    if(atShell)pointed=false;
    float best=86;
    auto it=std::lower_bound(a.flora.begin(),a.flora.end(),p.x-87,[](const Node& node,float x){return node.x<x;});
    for(;!atShell&&it!=a.flora.end()&&it->x<p.x+87;++it){
        const auto& n=*it;
        if(!available(g,n))continue;
        float d=std::hypot(n.x-p.x,n.y-p.y+10);
        if(pointed&&std::hypot(n.x-mx,n.y-5-my)<21)d-=90;
        else if(pointed&&hold)continue;
        if(d>best||!accessible(g,float(n.x),float(n.y)-4,n.col,n.row))continue;
        best=d;
        a.aim={n.col,n.row,int(it-a.flora.begin()),Target::Node,float(n.x),float(n.y)};
    }
    if(a.aim.kind==Target::None&&(pointed||hold)){
        if(!pointed){
            int dx=in.down||in.up?0:p.facing;
            tx=int((p.x+dx*17)/16);
            ty=int((p.y+(in.up?-32:in.down?8:-9))/16);
            if(!in.up&&!in.down&&g.room().at(tx,ty)==T::Air)ty=int((p.y-14)/16);
        }
        if(tx>0&&tx<g.room().w&&ty>0&&ty<g.room().h&&accessible(g,tx*16.f+8,ty*16.f+8,tx,ty)){
            Target kind=Target::None;
            if(planted(g,tx,ty))kind=Target::Reclaim;
            else if(g.room().at(tx,ty)==T::Stone){
                kind=mayDig(g,tx,ty)?Target::Dig:Target::Protected;
            }
            a.aim={tx,ty,-1,kind,tx*16.f+8,ty*16.f+8};
        }
    }
    auto& work=a.aim;
    if(work.kind==Target::None||work.kind==Target::Protected){
        if(in.harvestPressed)tell(g,work.kind==Target::Protected?
           tr(g,"这里承着地基、水池或另一界的矿脉。","A foundation, bank or otherworld vein rests here."):
           tr(g,"靠近发光的植物或矿簇，或指向岩层再按 F。","Approach a deposit, or aim at rock and hold F."));
        a.effort=0;return;
    }
    if(work.tx!=a.worked.tx||work.ty!=a.worked.ty||work.kind!=a.worked.kind)a.effort=0;
    a.worked=work;
    if(!hold){a.effort=std::max(0.f,a.effort-g.dt*.42f);return;}
    bool rock=work.kind==Target::Dig||
        (work.kind==Target::Node&&a.flora[work.index].draw==Draw::Stone);
    float duration=rock?(p.body==Body::Basalt?.29f:.58f):.26f;
    if(rock&&g.save.city.familiar==5)duration/=1.3f;
    a.effort+=(in.harvestPressed?.11f:g.dt)/duration;
    if(a.stroke<=0){
        a.stroke=.20f;
        g.burst(work.x,work.y-3,rock?0xefbc71:0x8ee8a6,4);g.sound(rock?1:11,.28f);
    }
    if(a.effort<1)return;
    if(work.kind==Target::Node){collected(g,a.flora[work.index]);a.needRelease=true;}
    else remove(g,work.tx,work.ty);
    a.aim={};a.effort=0;
}
