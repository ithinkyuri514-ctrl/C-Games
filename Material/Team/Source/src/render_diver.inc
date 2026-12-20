// The bell and the moving lights in the upper galleries. Depths and
// positions are in world pixels. The player stays visible through the
// moving glass, even when the vessel passes a matching buoy.
struct DiveArt:Scrawl {
    const Game& g;
    float t;
    DiveArt(Renderer& rr,const Game& game):Scrawl{rr,-int(game.cameraX),-int(game.cameraY)},g(game),t(game.reducedMotion?0:game.time){}
    static C lens(bool shade){return shade?0x85ffe4:0xffc867;}
    void pendant(int region,const fathoms::Rib& slab)const{
        if(!slab.x)return;
        int u=(80*region+slab.x)*16+slab.w*8;
        if(tx(u)<-36||tx(u)>ScreenW+36)return;
        int low=(slab.y+1)*16,base=87*16,w=slab.w*8,top=82*16;
        bool blue=slab.ghost;
        C rim=lens(blue),cast=blue?0x458e9c:0xc07638,mid=blue?0x235376:0x804432;
        C deep=blue?0x172c4d:0x341f2d;
        if(blue!=g.spirit){
            // Leave a faint chain of mineral glints on the far face.
            // In particular, there is no opaque cap in the free passage.
            for(int i=0;i<12;i++){
                int h=(i*71+int(9*t))%(low-top);
                int a=u+int((w-1)*std::sin(.071f*h+i));
                p(a,low-h,cast);p(a+1,low-h,mid);
            }
            for(int k:{-1,1}){
                seg(u+k*(w-2),low-7,u,low-2,mid);
                p(u+k*(w-2),low-7,rim);
            }
            return;
        }
        for(int j=top;j<=low;j++){
            int half=w;
            if(j<base)half+=16-std::max(0,j-base+9)*2;
            else if(j>=low-14)half-=std::min(half-2,(j-low+14)*w/15);
            int change=(j%13==2?1:0);
            b(u-half-1,j,2*half+2,1,Ink);
            b(u-half+1,j,2*half-2,1,deep);
            b(u-half+2,j,half,1,mid);b(u-half/2,j,half/2,1,cast);
            b(u+half/3,j,std::max(1,half/3),1,mid);
            p(u-half+change,j,j%5?cast:rim);p(u+half-1,j,cast);
            if(j%17==3&&j<base-7)b(u-half,j,half*2,2,mid);
        }
        for(int dir:{-1,1}){
            pen(deep,{{u+dir*(w+15),base-45},{u+dir*(w+13),base-8},{u+dir*(w-2),base+7},{u+dir*3,base+22}},4);
            pen(rim,{{u+dir*(w+14),base-45},{u+dir*(w+12),base-9},{u+dir*(w-2),base+5},{u+dir*3,base+19}});
            pen(cast,{{u+dir*(w+9),base-23},{u+dir*4,base-9},{u+dir*3,base+5}},2);
            if(slab.w==2)pen(rim,{{u+dir*9,base+4},{u+dir*10,low-23},{u,low-5}});
        }
        // Trade badges distinguish a flap of sail, a postal seal and
        // a crown even when the light in the chamber is weak.
        int face=base-21;
        oval(u,face,w+4,w+5,deep);oval(u,face,w+2,w+2,cast);oval(u,face,w,w,deep);
        Scrawl f{r,tx(u),ty(face)};
        switch(region){
            case 0:
                f.oval(0,0,5,5,cast);f.b(-3,-6,7,3,rim);f.b(-4,4,9,2,rim);f.b(-3,0,7,1,rim);break;
            case 1:
                f.fill(cast,{{-6,4},{2,-7},{4,4}});f.seg(1,-7,1,5,rim);f.b(-6,5,13,2,rim);break;
            case 2:
                f.b(-6,-4,13,9,cast);f.pen(deep,{{-6,-4},{0,1},{6,-4}});f.oval(0,1,2,2,rim);break;
            case 3:
                f.oval(-2,3,3,2,rim);f.pen(rim,{{0,2},{0,-6},{5,-4}},2);break;
            case 4:
                f.fill(cast,{{-5,2},{-1,-6},{3,-1},{5,-3},{5,4},{1,7},{-4,5}});
                f.oval(0,3,2,3,rim);break;
            case 5:
                f.pen(rim,{{-6,-3},{-4,4},{4,4},{6,-3},{3,1},{0,-5},{-3,1},{-6,-3}});break;
            case 6:
                for(int k=0;k<6;k++)f.oval(int(std::cos(1.047f*k)*5),int(std::sin(1.047f*k)*5),2,2,cast);
                f.oval(0,0,3,3,rim);break;
        }
        for(int a:{base+7,low-21}){
            b(u-w-1,a-1,2*w+2,6,Ink);b(u-w,a,2*w,3,mid);b(u-w,a,2*w,1,cast);
            for(int i=-w+3;i<w;i+=6)p(u+i,a+1,rim);
        }
        diamond(r,tx(u),ty(low-9),6,deep);diamond(r,tx(u),ty(low-9),4,rim);p(u,low-9,White);
        gleam(u,low-8,17,rim,.2f);
    }
    void lintels()const{
        if(g.room().h!=tide::mainlandDepth)return;
        for(int region=std::max(0,-x/1280);region<7&&1280*region+x<ScreenW;region++)
            for(int i=0;i<4;i++)pendant(region,fathoms::rib(region,i));
    }
    void hull(int u,int v,bool live)const{
        Scrawl f{r,u,v};
        C c=live?lens(g.spirit):0x77bdbe;
        C brass=live?0xe59951:0xb9814c;
        C pale=live?0xffe5a0:0xe1b977;
        C bronze=0x7b4032;
        float flare=live?g.dive.swell:0;
        f.gleam(0,-14,49+int(flare*25),c,live?.25f+.24f*flare:.15f);
        // A sliding ballast collar and a small hand pump at the crown.
        for(int k=-19;k<=19;k++){
            int h=int(std::sqrt(float(19*19-k*k)));
            int top=-22-h*7/9;
            if(k%2==0)r.blend(u+k,v+top,2,-top-4,c,.055f+(live?.03f:.15f));
            f.b(k,top-2,1,4,Ink);f.b(k,top-1,1,2,brass);
            if(k<0)f.p(k,top,pale);
            if(std::abs(k)>14)f.b(k,top+2,1,2,c);
        }
        f.oval(0,-39,7,4,Ink);f.oval(0,-39,5,3,brass);
        f.b(-6,-39,13,1,pale);f.b(-3,-46,7,6,Ink);f.b(-2,-44,5,4,bronze);f.b(-1,-45,3,4,pale);
        f.oval(0,-46,4,4,Ink);f.oval(0,-46,3,3,c);f.b(-1,-48,2,3,White);
        for(int k:{-1,1}){
            int h=live?(g.spirit?-20:-11):-14;
            f.pen(Ink,{{k*18,-23},{k*18,-13},{k*21,-3}},5);
            f.pen(brass,{{k*18,-24},{k*18,-13},{k*21,-4}},3);
            f.b(k*18,-24,1,9,pale);
            f.b(k*21-4,h-2,8,10,Ink);f.b(k*21-3,h,6,6,bronze);
            f.b(k*21-3,h,6,2,brass);f.b(k*21-3,h+5,6,1,brass);
            f.b(k*21-1,h+2,2,3,c);
            for(int i=0;i<9;i++){
                int s=(i*7+int(t*28))%53;
                int a=k*(23+int(std::sin(t*.82f+2*i)*6)),l=h-s;
                if(i%3){f.p(a,l,0xcceac8);f.p(a+1,l+1,0x52968f);}
                else{f.oval(a,l,2,2,0x59869a);f.oval(a,l,1,1,0x2e6578);f.p(a-1,l-1,0xa7e4d2);}
            }
        }
        f.pen(0xcce2c1,{{-16,-19},{-16,-24},{-13,-29},{-8,-31}},2);
        f.b(-15,-14,1,3,White);f.b(15,-23,1,5,c);
        f.b(-24,-5,49,7,Ink);f.b(-22,-4,45,5,bronze);f.b(-23,-4,47,2,brass);
        for(int i=-3;i<=3;i++)f.b(i*6-1,-3,2,2,pale);
        if(!live){
            f.oval(0,-16,8,8,Ink);f.oval(0,-16,7,7,brass);f.oval(0,-16,6,6,0x28536a);
            for(int i=-1;i<=1;i++)f.seg(i*3,-20,i*3,-12,c);
            f.b(-29,1,59,4,0x63453c);f.b(-28,1,57,1,brass);
        }
        if(live&&flare>0)for(int i=0;i<25;i++){
            float a=i*.251327f;
            int j=int((.6f-flare)*28)+26;
            f.p(int(std::cos(a)*j),-19+int(std::sin(a)*j),c);
        }
    }
    void leading(int u,int v,bool blue,bool go,bool passed,int n,int i)const{
        if(tx(u)<-21||tx(u)>ScreenW+21)return;
        C glow0=lens(blue);
        int pulse=int(2*std::sin(t*4+i));
        if(!go){
            int w=passed?5:7;
            diamond(r,tx(u),ty(v),w+2,Ink);
            diamond(r,tx(u),ty(v),w,passed?0x77aa90:mix(glow0,Ink,.24f));
            diamond(r,tx(u),ty(v),w-2,Ink);
            if(passed)pen(0xbcefc2,{{u-3,v},{u-1,v+2},{u+3,v-3}});
            else b(u-1,v-1,3,3,glow0);
            return;
        }
        int dir=blue?-1:1;
        gleam(u,v,43,glow0,.48f);
        diamond(r,tx(u),ty(v),16,Ink);diamond(r,tx(u),ty(v),13,glow0);diamond(r,tx(u),ty(v),10,0x142038);
        r.text(tx(u)-2,ty(v)-4,std::to_string(n),White);
        for(int k:{-1,1}){
            int a=u+k*(18+pulse);
            seg(a,v-4,a-k*3,v,glow0,2);seg(a,v+4,a-k*3,v,glow0,2);
            for(int j=0;j<2;j++){
                int l=v+dir*(17+5*j+pulse);
                seg(u+k*5,l,u,l+dir*4,Ink,4);seg(u+k*5,l,u,l+dir*4,glow0,2);
            }
        }
    }
    void lead()const{
        int region=tide::local(g);
        if(region<0)return;
        auto& a=g.dive;
        if(!a.riding()){
            for(const auto& o:g.room().objects)if(o.kind==ObjectKind::BellShell&&o.id==8*region){
                int i=int(o.x),v=int(o.y);
                if(tx(i)<-91||tx(i)>ScreenW+92)return;
                // Its cradle hangs from an iron crane clear of the lamp.
                int u=i+(region==5?45:-51),h=v-68;
                pen(Ink,{{i,v-11},{u,h+8},{u,h-66},{i-6,h-66}},5);
                pen(0x90553e,{{i,v-11},{u,h+8},{u,h-66},{i-6,h-66}},3);
                seg(u,h-66,u+24,h-43,0xb38459,2);
                seg(i-7,h-66,i-7,h-48,0x71503f,2);
                b(u-1,h-65,4,27,0x85563c);
                hull(tx(u),ty(h),false);
                for(int j=-4;j<=4;j++)p(u+j*5,h+4,Gold);
                const auto& first=fathoms::route(region).lanterns[0];
                int target=int(first.y(0));
                if(fathoms::ready(g)>=0){
                    C col=lens(first.shade);
                    for(int j=0;j<4;j++){
                        int top=target+17;
                        int gap=std::max(5,h-top-34);
                        int row=top+((j*gap/4-int(t*24))%gap+gap)%gap;
                        seg(i-3,row,i,row-3,col);seg(i+3,row,i,row-3,col);
                    }
                    if(ty(target)>111)leading(i,target,true,true,false,1,0);
                }
                break;
            }
            return;
        }
        const auto& path=fathoms::route(region);
        auto pos=[&](int k){
            auto& line=path.lanterns[k];
            return P{int(line.x(region,a.time)),int(line.y(a.time))};
        };
        for(int k=0;k<path.count;k++){
            auto q=pos(k);
            if(k>0&&k<=a.carried){
                auto last=pos(k-1);
                int cnt=std::max(std::abs(q.u-last.u),std::abs(q.v-last.v));
                for(int j=(int(t*12)%9);j<cnt;j+=9){
                    int u=last.u+(q.u-last.u)*j/cnt,v=last.v+(q.v-last.v)*j/cnt;
                    b(u,v,2,1,0x8dc8b6);
                }
            }
            leading(q.u,q.v,path.lanterns[k].shade,k==a.carried,k<a.carried,k+1,k);
        }
        if(a.carried>=path.count)return;
        auto q=pos(a.carried);
        C c=lens(path.lanterns[a.carried].shade);
        int u=int(g.player.x),v=int(g.player.y)-14;
        float length=std::hypot(float(q.u-u),float(q.v-v));
        if(length<51)return;
        float du=(q.u-u)/length,dv=(q.v-v)/length;
        int i=std::clamp(tx(q.u),66,ScreenW-62),j=std::clamp(ty(q.v),78,ScreenH-127);
        if(i!=tx(q.u)||j!=ty(q.v)){
            diamond(r,i,j,12,Ink);diamond(r,i,j,9,c);
            r.text(i-2,j-4,std::to_string(a.carried+1),Ink);
        }
        for(int k=38+(int(t*27)%13);k<length-21;k+=13){
            int l=u+int(k*du),h=v+int(k*dv);
            b(l-1,h-1,4,4,Ink);b(l,h,2,2,c);
        }
    }
};
