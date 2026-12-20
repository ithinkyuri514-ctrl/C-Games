bool onScale(const Journey& a){
    int at=reach(a.id).weight;
    return !at||(std::abs(a.boat.x-at)<=19&&a.boat.y>=sea-2);
}
bool touch(const Journey& a,int eye){
    auto& c=reach(a.id);
    auto p=c.locks[eye];
    if(!p.x)return false;
    auto& f=a.fish;
    if(c.key==K::Thread){
        float x=a.boat.x,y=a.boat.y-15,vx=f.x-x,vy=f.y-y;
        float length=vx*vx+vy*vy;
        if(length<1||!onScale(a))return false;
        float t=std::clamp(((p.x-x)*vx+(p.y-y)*vy)/length,0.f,1.f);
        return dist(x+vx*t,y+vy*t,float(p.x),float(p.y))<=9.7f;
    }
    return dist(f.x,f.y,float(p.x),float(p.y))<=18;
}
bool open(const Journey& a){
    return a.latched||(reach(a.id).key==K::Nest&&touch(a,0));
}
bool occupied(const Journey& a,float x,float y){
    for(auto z:reach(a.id).ribs){
        if(!z.x)continue;
        float h=z.y>0?z.y-y:y+z.y;
        if(h>=-6&&std::abs(x-z.x)<10+std::min(h*.08f,9.f))return true;
    }
    return false;
}
std::string notice(const Game& g){
    auto& a=g.investigation.trip;
    auto& c=reach(a.id);
    if(a.blink>0)return tr(g,"礁石    /    行船时按空格越过去","Reef    /    Row and press Space to vault");
    if(a.douse>0)return tr(g,"铃柄刻了顺序，先去亮起的那一只。","Listen for the next lit bell.");
    if(open(a)){
        if(a.ghost)return tr(g,"闸开了    /    Q 回船，铜鱼会留在这里","Lock open    /    Q back to the boat. The fish stays.");
        return tr(g,"顺水向右，驶入下一道拱门","Row right through the open arch");
    }
    if(a.boss()){
        if(a.ghost!=a.enemies[0].ghost)
            return tr(g,"它潜去了另一界    /    Q 追击","It slipped between worlds    /    Q to pursue");
        return tr(g,"J 迎击     K 格挡并反射     Q 避开单界攻势","J fire     K return fire     Q slip a single-world attack");
    }
    if(c.weight&&!onScale(a)&&a.fish.x<c.screen-8&&!a.latched)
        return a.ghost?tr(g,"Q 回到船上，将船停在金环里","Q to the boat. Rest inside the gold ring."):
            tr(g,"把船留在金环里，放铜鱼穿过铁网","Hold the boat in the gold ring to open the fish screen");
    if(!a.ghost&&c.key!=K::Thread)return tr(g,"Q 走进灵界，船会在这里等你","Q to the fish in Spirit. Your boat stays here.");
    if(c.key==K::Nest)return tr(g,"让铜鱼留在青灯里，换回小船","Rest the fish in the blue lamp, then shift");
    if(c.key==K::Thread){
        if(!a.ghost&&a.fish.x<c.locks[0].x)return tr(g,"Q 放出铜鱼，牵线穿过所有的环","Q to the fish. Pull your thread through all the eyes.");
        return tr(g,"让连线同时穿过所有的环，稍停片刻","Thread all the eyes at once. Hold for a moment.");
    }
    return tr(g,"靠近铜铃，按刻痕顺序敲响   J / E","At each bell, J or E in the order of the marks");
}
