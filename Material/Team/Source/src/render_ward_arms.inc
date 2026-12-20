// Small, readable mechanisms. A solid square means the brass mechanism
// is dangerous in Matter. The diamond belongs to its impression in Spirit.
struct RelicArt {
    using C=uint32_t;
    Renderer& r;
    const Game& g;
    const Enemy& e;
    int cx=0,cy=0,x=0,y=0,f=1,n=0;
    C edge=0,metal=0,glint=0,velvet=0;
    static constexpr C dark=0x0c0a1d;
    int sx(float u)const{return int(std::round(u))-cx;}
    int sy(float v)const{return int(std::round(v))-cy;}
    void b(int u,int v,int a,int h,C c){r.rect(x+(f==1?u:1-u-a),y+v,a,h,c);}
    void l(int u,int v,int a,int h,C c){r.line(x+u*f,y+v,x+a*f,y+h,c);}
    void ball(int u,int v,int radius,C c){r.circle(x+u*f,y+v,radius,c);}
    void dot(int u,int v,int radius,C c){diamond(r,x+u*f,y+v,radius,c);}
    void wheel(int u,int v,int a,float angle){
        ball(u,v,a+1,dark);ball(u,v,a,edge);ball(u,v,a-1,metal);ball(u,v,a-2,dark);
        for(int i=0;i<8;i++){
            float p=angle+i*.785398f;
            l(u,v,u+int(std::cos(p)*(a-2)),v+int(std::sin(p)*(a-2)),i%3?metal:glint);
        }
        dot(u,v,2,edge);
    }
    void cable(int ax,int ay){
        int u=x+ax*f,v=y+ay;
        r.line(u-1,v,u-1,ay>0?y-30:0,dark);
        r.line(u,v,u,ay>0?y-30:0,metal);
        for(int j=v;j>std::max(v-117,0);j-=7)r.rect(u-1,j-4,3,2,edge);
    }
    void needle(float t){
        for(int d:{-1,1}){
            int u=-6,v=d*2;
            for(int j=1;j<24;j++){
                int a=-6-3*j,h=d*(3+int(std::sin(j*.5f+t*23)*j*.43f));
                l(u,v,a,h,mix(edge,velvet,j/24.f));u=a;v=h;
            }
        }
        for(int i=-12;i<=12;i++){
            int a=std::max(0,(13-i)/4);
            b(i,-a-1,1,2*a+3,dark);b(i,-a,1,2*a+1,i%7==0?glint:edge);
            if(a>1)b(i,1,1,a,metal);
        }
        dot(-7,0,3,dark);dot(-7,0,1,glint);
    }
    void bell(){
        cable(0,-14);ball(0,-14,5,dark);ball(0,-14,3,edge);ball(0,-14,2,dark);
        for(int v=-14;v<=9;v++){
            int w=std::min(11,7+(v+14)/2)+std::max(0,v-3);
            b(-w-1,v,2*w+3,2,dark);b(-w,v,2*w+1,1,metal);
            b(-w,v,3,1,edge);if(v%8==0)b(-w,v,w*2,1,edge);
        }
        ball(1,-3,8,dark);ball(1,-3,7,edge);ball(1,-3,6,velvet);
        l(-4,-3,6,-3,metal);l(1,-9,1,2,metal);
        b(-16,9,33,3,edge);b(-14,9,25,1,glint);ball(1,13,2,glint);
    }
    void thorns(float t){
        for(int i=0;i<10;i++){
            float a=i*.62832f+t*11;
            int u=int(std::cos(a)*9),v=int(std::sin(a)*9);
            int j=int(std::cos(a+.2f)*16),k=int(std::sin(a+.2f)*16);
            l(u,v,j,k,edge);l(u+1,v,j,k,glint);
            if(i%2)dot(u,v,3,0x9c3655);
        }
        wheel(0,0,11,t*11);dot(0,0,5,dark);dot(0,0,3,0xc45371);b(0,-1,1,2,glint);
    }
    void block(bool seal,int wave){
        if(seal){
            int u=sx(e.aimX),v=sy(e.aimY)-14-(wave?104:159);
            r.line(u,v,x,y,metal);r.line(u+1,v,x+1,y,dark);
            diamond(r,u,v,4,edge);diamond(r,u,v,2,dark);
            ball(0,-4,9,dark);ball(0,-5,8,metal);ball(0,-5,6,edge);ball(0,-5,4,velvet);
            dot(0,-4,2,glint);
            b(-8,1,17,6,metal);b(-12,6,25,6,dark);b(-11,6,23,4,edge);b(-11,10,23,2,0xe94c39);
        }else{
            b(-13,-13,27,27,dark);b(-12,-12,25,24,edge);b(-10,-10,21,21,velvet);
            for(int i:{-1,1}){
                b(-9,i*4,18,2,metal);b(4*i,-8,2,16,glint);
            }
            b(-11,11,23,2,glint);b(-6,-16,13,4,metal);
        }
    }
    void cart(float t){
        for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++)l(0,j*4+i,21,j*3,i==0?glint:metal);
        b(-13,-8,25,17,dark);b(-11,-7,21,13,metal);
        for(int i=-1;i<=1;i++)b(-2+i*6,-7,4,13,edge);
        b(-8,-25,2,20,metal);b(-8,-24,2,19,glint);
        for(int i=0;i<20;i++){
            int v=int(2*std::sin(i*.35f+t*19));
            b(-8-i,-24+v,1,10-i/3,0xb73447);b(-8-i,-25+v,1,1,glint);
        }
        for(int j:{-8,8})wheel(j,7,5,t*17);
    }
    void piston(float t){
        b(-6,-100,13,99,dark);b(-4,-99,9,95,metal);b(-4,-99,2,93,edge);
        for(int j=0;j<5;j++)b(-9,-23+4*j,19,3,j%2?metal:edge);
        b(-13,-7,27,18,dark);b(-11,-6,23,16,metal);
        for(int d=-9;d<=9;d+=6)b(d,-5,2,11,glint);
        for(int j=-12;j<=12;j++){
            b(j,8,1,5,edge);
            b(j,10,1,3+int(2*std::sin(j*.61f+t*28)),glint);
        }
    }
    void basket(){
        int u=sx(e.aimX),v=sy(e.aimY)-166;
        for(int d:{-1,1}){
            r.line(u+d*230,v,x,y-16,metal);
            r.line(u+d*230,v-1,x,y-17,dark);
            l(0,-15,d*12,-4,edge);
            l(d*12,-4,d*7,10,glint);l(d*13,-3,d*8,9,metal);
        }
        wheel(0,-16,4,0);
        b(-12,-5,25,14,dark);b(-11,-4,23,9,metal);
        for(int i=-10;i<11;i+=4)b(i,-3,2,12,velvet);
        for(int j:{-5,1,7})b(-10,j,21,2,edge);
        dot(0,1,5,dark);dot(0,1,3,glint);b(-6,-7,12,2,0xa95446);
    }
    void lid(int wave){
        int u=sx(e.aimX)-f*121,v=sy(e.aimY)-14;
        for(int j=-4;j<=4;j++){
            r.line(x,y+j,u,v+j,std::abs(j)==4?dark:j==-3?edge:velvet);
        }
        diamond(r,u,v,7,dark);diamond(r,u,v,5,metal);
        for(int i=-14;i<=14;i++){
            int w=9-std::abs(i)/3;
            b(-w-2,i,2*w+5,2,dark);b(-w,i,w*2+1,1,edge);
            b(-w+2,i,w*2-3,1,velvet);
        }
        b(-1,-11,3,20,glint);b(-6,-5,13,2,edge);if(wave)b(-4,4,9,1,edge);
    }
    void hound(float t){
        int gait=int(std::sin(t*35)*5);
        for(int i:{-1,1}){
            for(int d:{-1,1}){
                int k=gait*i;
                l(d*8,1,d*6+k,7,metal);l(d*6+k,7,d*8+k,11,edge);b(d*8+k,10,5,2,glint);
            }
        }
        l(-7,-3,-19,-7,edge);l(-19,-7,-24,-15,metal);l(-22,-12,-13,-4,velvet);
        for(int j=-11;j<8;j++){
            int v=std::abs(j)/5;
            b(j,-6+v,1,12-v*2,dark);b(j,-5+v,1,9-v*2,metal);
            b(j,-6+v,1,2,edge);
        }
        for(int i=-6;i<5;i+=4)l(i,-5,i+3,2,glint);
        dot(9,-5,9,dark);dot(9,-6,7,metal);l(7,-10,3,-16,edge);l(7,-10,6,-15,glint);
        b(13,-5,7,5,edge);b(12,-3,7,2,dark);b(15,-3,1,3,glint);
        b(10,-8,3,2,glint);l(3,-9,5,1,0xff535b);dot(6,2,2,edge);
    }
    void skiff(float t){
        for(int d:{-1,1}){
            l(d*15,-8,0,8,glint);l(d*16,-10,d*10,4,edge);
            for(int j=0;j<8;j++)l(d*13,-5+j,d*7,7+j/2,j==1?edge:metal);
        }
        b(-10,-4,20,12,velvet);b(-14,-5,29,2,edge);b(-9,5,18,2,glint);
        for(int j=0;j<17;j++)b(-9,-20+j,j,1,j%7?metal:edge);
        l(-9,-22,-9,-5,glint);
        for(int i=0;i<16;i++)b(-13-i*2,4+int(4*std::sin(t*32+i*.58f)),3,1,i%4?metal:glint);
    }
    void fist(){
        for(int j=-2;j<=2;j++)l(-10,-6+j*3,-47,-4+j*4,metal);
        b(-16,-8,9,17,dark);b(-14,-9,4,18,edge);
        b(-10,-9,18,18,metal);
        for(int i=-2;i<=1;i++){
            b(-4,i*5,16,4,dark);b(-4,i*5,14,3,edge);
            b(5,i*5,3,3,glint);b(-1,i*5,1,3,velvet);
        }
        l(-6,-7,5,3,glint);l(-7,-6,4,4,glint);dot(-4,2,3,velvet);
    }
    void drawWave(int wave){
        using namespace city::arms;
        float age=e.phase==1?-e.timer:e.actionTime;
        float t=(age-wave*interval)/travel;
        if(t>=1||t< -1.01f)return;
        auto pt=sample(e,wave,t);
        bool active=pt.shade==g.spirit;
        C color=pt.shade?0x67f7df:0xffb164;
        edge=active?color:mix(color,0x453957,.53f);
        glint=active?mix(edge,0xfffeec,.72f):edge;
        metal=mix(edge,dark,active?.51f:.68f);velvet=mix(edge,dark,.79f);
        int size=int(pt.radius);
        x=sx(pt.x);y=sy(pt.y);f=pt.facing;
        // Place markers by distance along the curve, not screen refresh.
        int prevX=x,prevY=y;
        for(int j=0;j<=85;j++){
            float q=j/85.f;if(q<=t)continue;
            auto a=sample(e,wave,q);
            int u=sx(a.x),v=sy(a.y);
            if(std::abs(u-prevX)+std::abs(v-prevY)<(active?7:15))continue;
            prevX=u;prevY=v;
            r.rect(u-2,v-2,5,5,dark);
            if(pt.shade)diamond(r,u,v,2,edge);else r.rect(u-1,v-1,3,3,edge);
            if(!active)r.pixel(u,v,dark);
        }
        if(t<0){
            auto strike=sample(e,wave,.50f);
            int u=sx(strike.x),v=sy(strike.y);
            int w=size+4+int(std::max(0.f,-t)*14);
            for(int d:{-1,1}){
                r.line(u-w*d,v-6,u-w*d,v+6,dark);
                r.line(u-(w-1)*d,v-5,u-(w-1)*d,v+5,edge);
                for(int j:{-5,5})r.line(u-w*d,v+j,u-(w-4)*d,v+j,edge);
            }
        }else{
            for(int i=0;i<9;i++){
                auto a=sample(e,wave,t-.009f*i);
                r.glow(sx(a.x),sy(a.y),size+7-i,color,(active?.135f:.038f)*(1.f-i*.071f));
            }
        }
        if(x< -80||x>r.width+80||y< -80||y>r.height+120)return;
        if(active)r.glow(x,y,41,edge,t<0?.19f:.42f);
        // Always keep the silhouette and a small broken marker on an
        // inactive relic so a blind shift into its path is avoidable.
        switch(n){
        case 0:needle(t);break; case 1:bell();break; case 2:thorns(t);break;
        case 3:block(false,wave);break;case 4:cart(t);break;case 5:piston(t);break;
        case 6:basket();break;case 7:lid(wave);break;case 8:hound(t);break;
        case 9:skiff(t);break;case 10:block(true,wave);break;case 11:fist();break;
        }
        int v=y-size-15;
        if(pt.shade){
            diamond(r,x,v,7,dark);diamond(r,x,v,5,edge);if(!active)diamond(r,x,v,3,dark);
        }else{
            r.rect(x-6,v-6,13,13,dark);r.rect(x-4,v-4,9,9,edge);if(!active)r.rect(x-3,v-3,7,7,dark);
        }
        if(active){
            r.pixel(x,v,White);
            for(int j=0;j<32;j++){
                float a=j*.1963495f;
                if(j%4==3)continue;
                int u=x+int(std::cos(a)*(size+3)),w=y+int(std::sin(a)*(size+3));
                r.pixel(u,w,dark);r.pixel(u,w-1,glint);
            }
        }
    }
    void draw(){
        n=e.kind-13;cx=int(g.cameraX);cy=int(g.cameraY);
        int front=e.stampSpirit==g.spirit?0:1;
        drawWave(1-front);drawWave(front);
    }
};
