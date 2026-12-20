    void hammer(int u,int v,bool forge){
        for(int s:{-1,1}){
            int a=u+63*s;
            duct(a,v-151,169,8,trim);band(a,v-49,12,gleamEdge);
            plank(a,v-53,a+s*29,v+2,7);
            plank(a,v-97,a-29*s,v-132,7);
        }
        band(u,v-133,86,gleamEdge);band(u,v-113,77,trim);
        float theta=t*2.5f;
        bool working=open||soul;
        int stroke=working?int(36*std::pow(.5f+.5f*std::cos(theta),3.f)):4;
        int y1=v-57+stroke;
        for(int i:{-1,1}){
            int a=u+i*35;
            wheel(a,v-122,30,working?i*theta:.45f*i,trim,11,true);
            int e=v-122+int(std::cos(theta)*13),x1=a+i*int(std::sin(theta)*14);
            plank(x1,e,u+i*22,y1-14,4,true);pin(x1,e,4,working);
        }
        duct(u,v-135,120-(v-y1-15),12,trim);
        band(u,y1-20,31,gleamEdge);
        fill(iron,{{u-29,y1-16},{u+29,y1-16},{u+23,y1+2},{u-23,y1+2}});
        b(u-23,y1-14,46,11,dust);b(u-20,y1-7,40,6,trim);
        for(int i=-2;i<3;i++)b(u+8*i-1,y1-16,3,11,iron);
        for(int i=0;i<3;i++)band(u,v-8*i,34-3*i,dust);
        C hot=soul?0x70ebd9:forge?0xff5e2b:0xffb337;
        b(u-18,v-19,38,4,hot);b(u-9,v-20,19,2,pale);
        gleam(u,v-20,44+stroke,hot,(forge?.35f:.16f)+.32f*stroke/36.f);
        for(int j=-11;j<=11;j++){
            float f=std::fmod(t*2.5f+6.28f+.01f*std::abs(j),6.2831853f);
            if(!working||f>1.4f)continue;
            int dx=int(j*f*5),rise=int((52+hash(j,27)%35)*f-68*f*f);
            seg(u+dx,v-19-rise,u+dx+j/4,v-21-rise,j%3==0?pale:hot);
        }
    }
    void stars(int u,int v,int w){
        // A gimbal set in a shallow dome, with separate ecliptic and polar
        // rings. A pair of otherwise unremarkable stars line up in Spirit.
        float clock=t*.172f;
        for(int s:{-1,1}){
            int nx=u+s*w;
            plank(nx,v-8,nx+s*18,v+w+35,7);
            plank(nx,v+w-12,nx-s*42,v+w+15,5);
            light(nx+s*10,v,32,soul||s>0,3);
        }
        oval(u,v,w,w,iron);oval(u,v,w-4,w-4,soul?0x1d2852:0x262041);
        for(int i=0;i<129;i++){
            int px=int(hash(i,51)%(2*w))-w,py=int(hash(i,7)%(2*w))-w;
            if(px*px+py*py>(w-4)*(w-4))continue;
            if(i%15==0)star(u+px,v+py,1,mix(amber,lamp,.37f));
            else p(u+px,v+py,mix(dust,lamp,i%3?.53f:.17f));
        }
        rim(u,v,w-1,w-1,trim,4);rim(u,v,w-2,w-2,gleamEdge);
        for(int i=0;i<36;i++){
            float q=i*.174533f;
            int dx=int(std::sin(q)*w),dy=int(std::cos(q)*w);
            int s=i%3?15:8;
            seg(u+dx,v+dy,u+dx-dx/s,v+dy-dy/s,i%3?trim:gleamEdge);
        }
        for(int i=0;i<3;i++){
            int a=w*(i+2)/5,l=a*2/3,s=(i-1)*a/2;
            rim(u,v,a,l,dust,2,s);
            rim(u,v-1,a,l,gleamEdge,1,s,42,69);
            float q=clock*(2.f+i*.65f)+i*2.15f;
            int px=int(std::cos(q)*a),py=int(std::sin(q)*l)+px*s/a;
            C hue=i==0?0x52b4a8:i==1?0xffad64:0xb095da;
            oval(u+px,v+py,7,7,iron);oval(u+px,v+py,6,6,hue);
            oval(u+px+2,v+py+2,4,4,mix(hue,iron,.58f));p(u+px-2,v+py-4,pale);
            if(i==2)rim(u+px,v+py,11,3,amber,1,-4);
            if(soul)gleam(u+px,v+py,23,hue,.28f);
        }
        star(u,v,16,amber);oval(u,v,9,9,lamp);oval(u-2,v-2,6,6,pale);
        gleam(u,v,34,lamp,.33f);
        if(soul||open){
            C c=0x98fef1;
            pen(mix(c,trim,.43f),{{u-28,v-11},{u-7,v-24},{u+22,v-19},{u+32,v-27},{u+32,v-8},{u+22,v-19},{u+4,v-5},{u-28,v-11}});
            for(auto a:{P{-28,-11},P{-7,-24},P{22,-19},P{32,-27},P{32,-8},P{4,-5}})star(u+a.u,v+a.v,2,c);
        }
        for(int s:{-1,1})pin(u+s*w,v,5,open);
    }
    void gears(int u,int v,int w,int n,float speed){
        int a=u-w;
        for(int j=0;j<n;j++){
            int rad=(j%2?2:3)*w/(n*2);
            int e=v-rad;
            int nx=a+rad;
            wheel(nx,e,rad,t*speed*(j%2?1.f:-.72f),dust,9,true);
            pin(nx,e,5,open||soul);a+=rad*2-4;
        }
    }

    void engine(){
        // Looking down into the working level, the old cutting floor gives
        // way to cramped mechanical spaces. All suspended loads have both
        // a hoist and a visible counterweight, even from underneath.
        int v=gy((k==1||k==4)?57:59),u=sx(k==5?30:k==2?34:39);
        if(!on(u,305))return;
        if(k==0){
            // The ropewalk: strands drift together at the spinning head.
            for(int j=0;j<10;j++){
                int a=u+52+j*6,top=v-135+(j%3)*12;
                rope(a,top,u-34,v-47,11+j%5,j%2?trim:gleamEdge);
                duct(a,top,161,3,dust);
                pin(a,top,3,open);
            }
            wheel(u-33,v-47,38,(open?1.7f:.49f)*t,trim,10);
            wheel(u+84,v-43,24,-.83f*t,dust,10,true);
            for(int i:{-32,31})plank(u+i-33,v-4,u-33,v-47,4,true);
            thread(u+101,v-112,46,dust,2);light(u+60,v-142,37,true);
            for(int j=0;j<5;j++){
                int a=u-30+j*18;oval(a,v-8,11,11,iron);oval(a,v-8,9,9,trim);
                rim(a,v-8,6,6,plaster);pin(a,v-8,2,false);
            }
        }else if(k==1){
            // A geode, split to let chalk be quarried a layer at a time.
            prism(u+35,v-3,soul?156:123,soul||open);
            int a=sx(30);
            crane(a,v+64,1,soul,1);
            for(int j=0;j<5;j++)quartz(a+j*9,v+41,36+j*8,8-j*6,j%2?0x7f67ab:0xaf86b3,soul);
        }else if(k==2){
            int x1=sx(34);
            for(int s:{-1,1})plank(x1+s*65,v+25,x1,v-68,8);
            wheel(x1,v-68,73,-t*.23f,trim,18,true);
            wheel(x1,v-68,34,t*.55f,gleamEdge,9);
            for(int i=0;i<6;i++)duct(x1-102+i*10,v-45-i*11,135,4,glassBlue);
            for(int i=0;i<56;i++){
                int a=x1-53+int(hash(i,29)%36);
                int e=(int(t*113)+i*53)%130;
                b(a,v-e,1,6,mix(glassBlue,amber,.36f));
            }
            light(x1+21,gy(44),51,true);
        }else if(k==3){
            // Ranks of wooden bass pipes wind into the lung below.
            organ(u+28,v-7,8,false);
            for(int j=-2;j<=2;j++){
                int a=u+18*j;
                duct(a,v-177,82+16*j,6,dust);
                oval(a,v-97+j*16,8,4,iron);
                pin(a,v-96+j*16,3,open);
            }
            for(int i:{-80,53})light(u+i,v-171,48,true);
        }else if(k==4){
            // Spent moulds beneath a twin-mouthed smelter.
            kiln(u+42,v+14,true,open?3:1);
            gears(u-54,v+39,64,4,open?.91f:.17f);
            for(int j=0;j<4;j++){
                int a=u-7+j*16;
                thread(a,v-172,73+j*11,trim,j);
                oval(a,v-96+j*11,6,3,iron);
            }
        }else if(k==5){
            for(int j=0;j<4;j++){
                int a=u-39+j*44;
                int low=v-98+int(std::cos(.3f*t+j)*31);
                duct(a,v-169,low-v+172,2,trim);
                wheel(a,low,17,.25f*t+j,dust,7);
                thread(a,low+14,21,trim,j);pin(a,low+37,6,soul);
            }
            gears(u+44,v-7,105,5,soul?.66f:.12f);
            wheel(u-13,v-99,47,-.3f*t,trim,17);pin(u-13,v-99,7,true);
        }else{
            // The rain collector is an actual glass canopy over the roots.
            for(int j=0;j<3;j++){
                int a=u-109+j*81,w=47;
                int e=v-98-(j%2)*58;
                rim(a,e,w,22,iron,5,0,0,32);
                rim(a,e-1,w,21,glassBlue,3,0,0,32);
                duct(a,e+20,v-e+12,3,trim);
                light(a+21,e+21,23,true);
                for(int i=0;i<30;i++){
                    int x1=a+int(hash(j,i)%84)-42;
                    int y1=e+3-(int(t*87)+i*173)%86;
                    b(x1,y1,1,6,glassBlue);
                }
            }
            for(int j=-5;j<=6;j++){
                int a=u+j*19;
                bloom(a,v+10,71+int(hash(k,j)%54),soul?0x85f2be:j%2?0xef9567:0xcac571,j);
            }
        }
        footing(u,v+39,k==5?56:84,109);
    }
