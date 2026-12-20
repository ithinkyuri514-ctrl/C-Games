    void balloon(int u,int v,int w,int high,C dye,bool fish=false){
        // The harness hangs from a continuous, lobed silk envelope. In
        // Spirit the silk becomes scales with a dorsal fin and a glass eye.
        if(!on(u,w+44)||v+high< -21||v-high>605)return;
        int tail=int(std::sin(t*2.2f+k)*7);
        C span=mix(dye,iron,.5f);
        if(fish){
            fill(span,{{u-w+12,v-6},{u-w-32,v-high+tail},{u-w-18,v+tail},{u-w-29,v+high+tail},{u-w+16,v+11}});
            pen(amber,{{u-w+7,v-4},{u-w-32,v-high+tail},{u-w-18,v+tail}});
            if(soul)pen(amber,{{u-w-29,v+high+tail},{u-w+12,v+7}});
            for(int i=0;i<5;i++){
                int a=u-w*2/3+i*w/5;
                fill(iron,{{a,v-high/2},{a-11,v-high-14},{a+23,v-high+4}});
                seg(a-9,v-high-12,a+19,v-high+5,gleamEdge);
            }
        }
        oval(u,v,w+2,high+2,iron);
        for(int j=-high;j<=high;j++){
            float phi=j/float(high+1);
            int width=int(std::sqrt(1-phi*phi)*w);
            float dark=.12f+.17f*phi+.46f*phi*phi;
            for(int i=-width;i<=width;i++){
                int stripe=10*(i+width)/std::max(1,2*width);
                int diff=10*(i+width)%(2*width);
                C c=mix(stripe%2?mix(dye,amber,fish?.15f:.39f):dye,iron,dark);
                if(diff<11||i==-width||i==width)c=trim;
                else if(diff<18||j==-high+2)c=gleamEdge;
                if(fish&&((i+400+j/5%2*3)%7==3&&(j+100)%6==3))c=lamp;
                p(u+i,v+j,c);
            }
        }
        for(int i:{-1,1})rim(u,v+high*i/4,w-w/24,high/3,trim,1,0,0,32);
        for(int i=0;i<9;i++){
            float angle=.314159f*(1+i);
            int dx=int(w*std::cos(angle)),dy=int(high*std::sin(angle));
            int a=u+dx;
            pin(a,v+dy,2,false);
            if(i%2==0)seg(a,v+dy,u+dx*3/5,v+high+53,dust);
        }
        if(fish){
            int eye=u+w*7/10;
            oval(eye,v-3,7,7,iron);rim(eye,v-3,7,7,gleamEdge,2);
            oval(eye+2,v-4,3,3,lamp);p(eye+3,v-5,pale);
            seg(eye+w/6,v+6,u+w-1,v+4,iron,2);
            pen(gleamEdge,{{u+5,v},{u-9,v+high/2+tail},{u+18,v+4}});
            if(soul)gleam(eye,v-4,21,lamp,.28f);
        }
        band(u,v+high+51,w*3/5+3,trim);
    }
    void gondola(int u,int v,int w,int h,C c){
        for(int j=0;j<h;j++){
            float f=j/float(h);
            int l=int(w*(1.f-f*f*.49f));
            b(u-l-1,v+j,2*l+3,1,iron);
            b(u-l+1,v+j,2*l-2,1,j%7?mix(c,iron,.23f+.63f*f):iron);
            if(j%7==1)b(u-l+1,v+j,2*l-2,1,mix(trim,iron,.21f+.4f*f));
            if(j%7==3)for(int i=-l+1;i<l;i+=17)p(u+i,v+j,dust);
        }
        for(int j=-2;j<=2;j++){
            int dx=w*j/3;
            int end=dx*3/4;
            plank(u+dx,v+1,u+end,v+h-2,3,false);
            if(h>=43){
                int a=u+dx+w/6-3;
                oval(a,v+h/3,6,6,iron);pin(a,v+h/3,4,j%2==0||soul);
            }
        }
        for(int s:{-1,1}){
            int a=u+s*w;
            pen(iron,{{a,v},{a+s*9,v-16},{a+s*7,v-20},{a+s,v-18}},5);
            pen(gleamEdge,{{a,v},{a+s*9,v-16},{a+s*7,v-20},{a+s,v-18}});
            pin(a+s*3,v-18,3,true);
            light(a-s*6,v+4,h/2,true,3);
        }
        band(u,v+h-2,w/2+2,trim);
        band(u,v,w,gleamEdge);
        for(int a=u-w+4;a<u+w;a+=13)p(a,v+2,amber);
    }
    void tieDown(int a,int start,int size){
        int col=std::clamp((a+cx)/Tile,0,g.room().w-1);
        int row=17;
        while(row<33&&g.room().at(col,row)!=T::Stone)++row;
        int foot=gy(row)+3;
        if(start<foot&&foot>=-3&&start<r.height){
            int e=std::max(-9,start),last=std::min(foot,r.height+4);
            b(a-2,e,4,last-e,iron);b(a-1,e,1,last-e,trim);
            for(int j=foot-49;j>e-5;j-=73)if(j<r.height){
                b(a-3,j,6,5,iron);b(a-2,j,4,2,dust);p(a-1,j,gleamEdge);
            }
            if(foot<r.height+49){
                pen(iron,{{a-size,foot},{a,foot-25},{a+size,foot}},5);
                pen(dust,{{a-size,foot},{a,foot-25},{a+size,foot}},3);
                band(a,foot-8,size,trim);
                pin(a,foot-25,3,false);
            }
        }
    }
    void perches(int u,int v,const loft::Shelf& rail,int i){
        int w=rail.radius*16+8;
        bool bright=rail.wind==loft::Common||((rail.wind==loft::Moon)==soul);
        C glow=rail.wind==loft::Common?amber:rail.wind==loft::Sun?0xffb65c:0x77f7df;
        if(!bright){
            // Fading tie-downs still indicate the far side's route, but the
            // bright walkable edge and the entire hull are gone.
            for(int j=-w;j<w;j+=6)r.blend(u+j,v,2,1,glow,.36f);
            for(int s:{-1,1})pen(dust,{{u+s*w,v},{u+s*(w-8),v+9},{u+s*(w-13),v+12}});
            return;
        }
        int family=(i+2*k)%4;
        if(soul&&family==0)family=1;
        if(family==0||family==1){
            int span=std::max(40,w*4/5),hh=family==0?47:27,tip=v-119-hh;
            balloon(u,tip,span,hh,rail.wind==loft::Sun?0x9f452d:roof,family==1);
            for(int s:{-1,1}){
                int nx=u+s*(span*3/5);
                seg(nx,tip+hh+52,u+s*(w-6),v,iron,2);
                seg(nx+1,tip+hh+52,u+s*(w-6)+1,v,trim);
                light(nx,tip+hh+52,21,s==-1);
            }
            gondola(u,v,w-1,27,roof);
        }else if(family==2){
            // The tether runs down to the masonry below, wherever the
            // player is in the vertical pan.
            for(int s:{-1,1}){
                int nx=u+(w-13)*s;
                tieDown(nx,v+3,11);
                pennons(nx,v,s,soul?glassBlue:roof,57,k+i+s);
            }
            duct(u,v+6,49,10,dust);
            wheel(u,v+41,26,(soul?2.f:-1.f)*t,trim,9,true);
            for(int s:{-1,1})plank(u,v+52,u+(w-8)*s,v,5);
            for(int j=-1;j<=1;j++){
                int a=u+j*(w-11);
                plank(a,v-23,a,v,3,true);pin(a,v-24,3,true);
                if(j<1)rope(a,v-21,a+w-11,v-21,7,trim);
            }
            band(u,v,w,glow);
        }else{
            // A caught sail in Matter, a living fan of bones in the Veil.
            for(int j=-2;j<=2;j++){
                int a=u+j*w/2,h=79-j*j*12;
                pen(iron,{{u,v+65},{a-j*9,v+34},{a,v}},8);
                pen(soul?glassBlue:trim,{{u,v+65},{a-j*9,v+34},{a,v}},5);
                if(soul){
                    seg(a,v,a+6*j,v-h/2,glassBlue,3);
                    star(a+6*j,v-h/2,j?2:4,lamp);
                }else if(j!=0){
                    int side=j<0?-1:1;
                    fill(dust,{{a,v-2},{a-j*9,v+32},{a+side*11,v-33}});
                    pen(gleamEdge,{{a-j*9,v+32},{a+side*11,v-33}});
                }
            }
            if(soul)gleam(u,v+6,71,lamp,.16f);
            tieDown(u,v+60,16);
            band(u,v,w,glow);wheel(u,v+41,18,t*.54f,trim,6);
        }
        b(u-w,v,2*w,1,glow);
    }
    #include "render_roof_stations.inc"
