void sail(Game& g,const Input& in){
    auto& k=g.kite;auto& p=g.player;
    if(!here(g)||p.y>383){
        if(k.unfolded||k.lift>0||k.automatic>0)k={};
        return;
    }
    k.whistle=std::max(0.f,k.whistle-g.dt);
    k.automatic=std::max(0.f,k.automatic-g.dt);
    k.lift=std::max(0.f,k.lift-g.dt);
    k.roll+=(std::clamp(p.vx*.0033f,-.5f,.5f)-k.roll)*std::min(1.f,9.f*g.dt);
    int thermal=inStream(g,true);
    bool letGo=in.down||p.dashTime>0||p.dropTime>0||in.harvest||g.line.cast.hooked>=0;
    if(letGo||(!in.jump&&k.automatic<=0)){
        k.unfolded=false;k.vent=-1;
        if(letGo)k.automatic=0;
        return;
    }
    if(thermal<0&&!k.unfolded&&(p.y>0||p.grounded))return;
    // A normal held jump off a roof may unfurl the kite. The first moment
    // of the jump keeps its full strength so the take-off is never clipped.
    if(p.grounded&&thermal<0&&!in.jumpPressed){k.unfolded=false;k.vent=-1;return;}
    k.unfolded=true;
    if(thermal>=0){
        int d=district(p.x);
        auto& a=place(d).air[thermal];
        if(thermal!=k.vent&&k.whistle<=0){k.whistle=.92f;g.sound(33,.33f);}
        k.lift=.15f;k.vent=thermal;
        float limit=(a.high*16-p.y)*4.f-27.f;
        p.vy=std::min(p.vy,std::clamp(limit,-214.f,-19.f));
        if(!in.left&&!in.right){
            // Let the line draw the craft along a pitched chimney.
            float drift=214.f*a.twist/float(a.low-a.high);
            p.vx=std::clamp(float(a.x(d,int(p.y))-p.x)*5.f+drift,-125.f,125.f);
        }
        p.grounded=false;p.jumps=0;
        if(g.frameCount%6==0)g.burst(p.x,p.y+9,g.spirit?0xabeee7:0xf6b46c,1);
    }else{
        k.vent=-1;
        if(p.vy>=0)p.vy=std::min(p.vy,35.f);
    }
    int dir=int(in.right)-int(in.left);
    if(dir){
        // Apply sail thrust after ordinary air resistance. Approaching an
        // obstacle never teleports the actor past it.
        p.vx+=std::clamp(dir*(g.spirit?180.f:163.f)-p.vx,-1110.f*g.dt,1110.f*g.dt);
    }
}
std::string skyCue(const Game& g){
    if(!here(g)||g.player.y>379)return {};
    auto& k=g.kite;int i=inStream(g,false);
    int d=district(g.player.x);
    if(i>=0&&!place(d).air[i].in(g.spirit)){
        return g.spirit?tr(g,"Q   借烟囱的热风","Q   CATCH THE WARM UPDRAUGHT"):
                        tr(g,"Q   借海里的风","Q   CATCH THE OTHER WIND");
    }
    if(k.unfolded){
        if(i>=0&&g.player.y<0){
            auto& a=place(d).air[i];
            int dir=(i<=2?place(d).air[i+1].col:place(d).nest.col);
            if(g.player.y<a.high*16+47&&i<4){
                if(dir<a.col+a.twist)return tr(g,"<   向左滑翔","<   GLIDE LEFT");
                return tr(g,"向右滑翔   >","GLIDE RIGHT   >");
            }
        }
        return tr(g,"按住空格滑翔    Q   换风    S   下降","HOLD SPACE   SAIL    Q   CHANGE WIND    S   DIVE");
    }
    if(i==0&&std::abs(g.player.y-place(d).air[0].low*16)<48.f)
        return tr(g,"升空时按住空格   /   金风在现世，青风在灵界","HOLD SPACE    /    GOLD IN MATTER, GREEN IN SPIRIT");
    if(g.player.y<0&&g.nearObject<0)
        return placeName(g,d)+tr(g,"   /   按住空格滑翔","    /    HOLD SPACE TO SAIL");
    return {};
}
