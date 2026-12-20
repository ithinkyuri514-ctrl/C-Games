// The brake shoe, worn chains and winch drum read even in the small bestiary.
// The big hook winds up and leaves the machine during the actual attack.
struct CraneArt {
    using C=uint32_t;
    Renderer& r;int x,y;const Enemy& e;float t;
    static constexpr C iron=0x342c3b,dark=0x100f1b,steel=0x667789,rust=0x934439;
    void hook(int a,int b,C c,int side){
        r.circle(a,b-1,4,dark);r.circle(a,b-1,3,c);r.circle(a,b-1,1,iron);
        for(int i=-1;i<=1;i++){
            r.line(a+i,b,a+i,b+6,dark);r.line(a+i,b+6,a+side*4+i,b+10,dark);
            r.line(a+side*4+i,b+10,a+side*8+i,b+7,dark);
        }
        r.line(a,b,a,b+6,c);r.line(a,b+6,a+side*4,b+10,c);
        r.line(a+side*4,b+10,a+side*8,b+7,c);r.line(a+side*8,b+7,a+side*8,b+3,c);
    }
    void shaft(int ax,int ay,int bx,int by,int size,C c){
        int u=std::abs(ax-bx)<std::abs(ay-by);
        for(int i=-size;i<=size;i++)r.line(ax+i*u,ay+i*(1-u),bx+i*u,by+i*(1-u),
            std::abs(i)==size?dark:i==1?iron:i==-1?mix(c,Gold,.27f):c);
    }
    void wheel(int a,int b,int d,C c,float angle){
        r.circle(a,b,d+2,dark);r.circle(a,b,d+1,c);r.circle(a,b,d,iron);r.circle(a,b,d-2,dark);
        for(int i=0;i<8;i++){
            float ph=angle+i*.7854f;r.line(a,b,a+int(std::cos(ph)*d),b+int(std::sin(ph)*d),c);
        }
        r.circle(a,b,3,dark);r.circle(a,b,2,c);r.pixel(a-1,b-1,White);
    }
    void draw(){
        int f=e.facing;
        Figure p{r,x,y,1,f};
        C c=e.hitFlash>0?White:e.enraged?0xf27a47:0xc08046;
        C glow=e.phase==3?Teal:e.enraged?0xfe7854:Gold;
        float u=e.phase==1?1-std::min(1.f,e.timer):0;
        int d=e.phase==3?9:0;
        for(int i:{-1,1}){
            shaft(x,y-23,x+18*i,y-9,5,steel);
            wheel(x+17*i,y-7,6,c,e.x/7);p.patch(i*17-9,12,18,3,iron);
            p.patch(i*17-8,14,15,1,c);
        }
        p.patch(-12,8,24,10,dark);p.patch(-10,11,20,5,rust);
        for(int i=-7;i<=7;i+=3)p.patch(i,12,1,3,c);
        p.patch(-23,23-d,46,15,dark);p.patch(-22,24-d,43,12,iron);
        p.patch(-21,32-d,42,3,c);
        p.patch(-17,35-d,9,16,iron);p.patch(-16,39-d,3,11,c);p.patch(-20,49-d,15,2,steel);
        for(int k=0;k<5;k++)p.patch(-20+4*k,26-d,2,4,rust);
        int a=x+f*(38-int(u*9)),b=y-60+d-int(u*12);
        shaft(x-15*f,y-45+d,a,b,2,steel);
        shaft(x+7*f,y-34+d,a,b,5,c);
        for(int i=1;i<6;i++){
            int v=(a-x)*i/6;int h=(b-y+34-d)*i/6;
            r.line(x+v,y-35+d+h,x+v,y-44+d+(b-y+44-d)*i/6,steel);
        }
        wheel(a,b,6,c,t);wheel(x-17*f,y-27+d,7,steel,-t);
        if(e.phase==2&&e.attackPattern==0){
            float q=std::clamp((e.actionTime-.05f)/.27f,0.f,1.f);
            if(e.actionTime>.45f)q=std::clamp((.61f-e.actionTime)/.16f,0.f,1.f);
            int hx=x+int((e.aimX-e.x)*q),hy=y-31+int((e.aimY-e.y+31)*q);
            shaft(a,b,hx,hy,1,steel);hook(hx,hy-3,e.stampSpirit?Teal:Gold,f);
        }else{
            int len=std::max(9,21-int(u*10)+int(std::sin(5*t)*2));
            r.line(a,b,a,b+len,steel);
            for(int k=0;k<len;k+=3)r.pixel(a+1,b+k,c);
            hook(a,b+len,e.phase==1&&e.attackPattern==0?(e.stampSpirit?Teal:Gold):c,f);
        }
        p.patch(-6,31-d,14,14,dark);p.patch(-4,34-d,11,9,iron);p.patch(-5,42-d,13,2,c);
        p.patch(1,37-d,10,2,glow);p.patch(5,34-d,4,1,steel);
        wheel(x,y-24+d,12,c,t*(e.phase==3?.09f:1.22f));
        r.circle(x,y-24+d,7,dark);r.circle(x,y-24+d,5,glow);r.circle(x,y-24+d,3,iron);
        r.line(x-1,y-26+d,x+2,y-23+d,White);
        r.glow(x,y-24+d,26,glow,e.phase==3?.53f:.24f);
        if(e.enraged)for(int i=0;i<7;i++){
            int h=(int(t*21)+i*8)%29;p.pin(-15+int(std::sin(i*8+t)*6),52+h,h%2?rust:Gold);
        }
    }
    void warn(const Game& g){
        int ax=int(e.aimX-g.cameraX);
        C c=e.attackPattern==0&&e.stampSpirit?Teal:0xffad63;
        if(e.attackPattern==0){
            int sy=y-31,ay=int(e.aimY-g.cameraY);
            int n=std::max(5,std::abs(ax-x)/6);
            for(int j=0;j<n;j++)r.rect(x+(ax-x)*j/n,sy+(ay-sy)*j/n,3,1,c);
            diamond(r,ax,ay,10,c);diamond(r,ax,ay,8,iron);hook(ax,ay-4,c,e.facing);
            r.text(ax-4,ay-24,"Q",g.spirit==e.stampSpirit?Gold:Teal);
        }else if(e.attackPattern==1){
            r.blend(ax-30,y-204,60,204,rust,.2f);
            for(int d:{-1,1})for(int j=0;j<200;j+=9)r.rect(ax+30*d,y-8-j,1,5,c);
            r.line(ax-30,y-2,ax+30,y-2,c);
            for(int i=0;i<3;i++)for(int d:{-1,1})r.line(ax,y-110+i*10,ax+9*d,y-119+i*10,c);
        }else if(e.attackPattern==2){
            for(int d:{-1,1})for(int j=0;j<3;j++){
                int u=2408+d*(194-j*67)-int(g.cameraX);
                r.line(u-8,y-2,u+8,y-2,Teal);
                for(int k=0;k<52;k+=6)r.rect(u-1,y-6-k,2,3,Teal);
                for(int i=0;i<=j;i++)r.circle(u-2*j+i*4,y-63,1,c);
            }
        }else{
            for(int j=0;j<std::abs(ax-x)+62;j+=16)for(int d:{-1,1})
                r.line(x+j*e.facing,y-7,x+(j-5)*e.facing,y-7+d*4,c);
            if(e.enraged)for(int j=0;j<std::abs(ax-x)+62;j+=16)r.line(x+j*e.facing,y-16,x+(j+5)*e.facing,y-20,Teal);
        }
    }
    void weight(const Game& g){
        if(e.phase!=2||e.attackPattern!=1)return;
        int ax=int(e.aimX-g.cameraX),b=y-int(std::max({0.f,1.f-e.actionTime/.16f,(e.actionTime-.32f)/.29f})*187);
        shaft(ax,y-246,ax,b-27,2,steel);
        for(int i=0;i<4;i++){r.rect(ax-27+i*3,b-7-6*i,54-i*6,6,iron);r.rect(ax-25+i*3,b-7-6*i,50-i*6,2,i==0?Gold:rust);}
    }
};
