    // A hand on each side of the old seam. The extra finger is sewn into
    // the cloth itself. In Matter the right-hand patch has come unstitched.
    void palm(int u,int v,int side,bool six,C c){
        Scrawl a{r,u,v,1,side};
        a.fill(c,{{-7,-2},{4,-4},{7,-2},{6,7},{2,10},{-3,10},{-7,5}});
        a.seg(-5,5,-11,-3,c,3);
        for(int j=0;j<(six?5:4);j++){
            int nx=-6+j*(six?3:4);
            int h=9+(2-std::abs(j-2))*2;
            a.seg(nx,-1,nx+nx/5,-h,c,six?2:3);
        }
        a.seg(-3,4,-1,7,mix(c,pale,.36f));
    }
    void sail(int u,int v,bool patched){
        C linen=soul?0x86b7d3:0xcf9258;
        C edge=soul?0xbadbd9:0xedd296;
        for(int s:{-1,1}){
            int a=u+s*96;
            plank(a,v,a-s*9,v-154,7);
            plank(a,v-12,a-s*38,v-72,4);
            wheel(a-s*9,v-140,9,s*1.f,dust);
            rope(a-s*9,v-140,u+s*39,v-160,3,trim,2);
            light(a+s*7,v-94,37,true);
        }
        plank(u-109,v-137,u+109,v-137,5,true);
        plank(u-101,v-78,u+95,v-75,3);
        for(int j=-1;j<=1;j++)thread(u+75*j,v-133,88-6*j,trim,j+6);
        for(int i=-64;i<=64;i++){
            int swing=int(2.7f*std::sin(t*1.6f+i*.06f));
            int a=u+i,top=v-130+(64*64-i*i)/412,end=v-55-i/12+swing;
            int width0=end-top;
            float fold=.16f+.08f*std::sin(i*.29f+t*1.6f)+.09f*std::sin(i*.12f-t*.83f);
            C c=mix(linen,iron,fold);
            if(!patched&&i>3){
                int tear=std::max(0,42-std::abs(i-34)*2)+int(hash(i,87)%6);
                end-=tear;
            }
            b(a,top,1,end-top,c);b(a,top,1,6,mix(linen,edge,.57f));
            if(i%14==0){
                b(a,top,1,end-top,mix(c,edge,.29f));
                seg(a,top-6,a+1,v-138,iron);b(a-1,top+2,3,2,trim);
            }
            if(i%5==0)for(int f=5;f<std::min(end-top,width0);f+=12)p(a,top+f,mix(c,iron,.12f));
            b(a,end-3,1,3,i%5?edge:trim);
            if(i%9<4)p(a,end-5,trim);
        }
        for(int j=0;j<16;j++)seg(u-2,v-119+j*4,u+1,v-118+j*4,trim);
        palm(u-24,v-91,-1,false,soul?0x3a538f:0x9e3d38);
        if(patched){
            palm(u+23,v-91,1,true,soul?0x146677:0x265769);
            gleam(u,v-91,45,amber,.23f);
        }else{
            for(int j=0;j<4;j++)thread(u+23+4*j,v-98+j%3,19+j*4,dust,j+2);
        }
        // Bench, half-spools and two open shears.
        for(int q:{-76,63}){
            plank(u+q-23,v-22,u+q+23,v-22,5);
            for(int a:{-1,1})plank(u+q+17*a,v-19,u+q+17*a,v+14,4);
            for(int i=0;i<3;i++){
                int x1=u+q-15+i*10;
                b(x1,v-40,6,15,i?trim:glassBlue);b(x1-1,v-41,8,2,iron);
                b(x1+1,v-37,1,10,gleamEdge);b(x1-1,v-27,8,2,iron);
            }
        }
    }
    void vat(int u,int v,int w,C tint,int index){
        int h=w*2/3;
        for(int col=-w;col<=w;col++){
            int depth=h-(col*col*h/(w*w*4));
            float q=std::abs(col)/float(w);
            C side=mix(trim,iron,.1f+.66f*q);
            b(u+col,v-h,1,depth+8,col%7?side:iron);
            if(col%7==1)b(u+col,v-h,1,depth+4,mix(side,gleamEdge,.32f));
        }
        for(int i:{0,1}){
            rim(u,v-3-i*h/2,w-2,7,iron,4,0,0,32);
            rim(u,v-5-i*h/2,w-2,7,trim,1,0,0,32);
        }
        oval(u,v-h,w+2,10,iron);oval(u,v-h,w,9,gleamEdge);
        oval(u,v-h,w-2,8,mix(tint,iron,.36f));oval(u,v-h+1,w-4,6,tint);
        rim(u-4,v-h+1,w/3+int(std::sin(t*4+index)*3),3,mix(tint,pale,.65f));
        if(soul||open)gleam(u,v-h,37,tint,.4f);
        for(int j=0;j<10;j++){
            int a=u+int(hash(index,j)%(2*w-8))-w+4;
            int rise=(int(t*21)+j*23)%58;
            int x1=a+int(rise*.15f*std::sin(t*1.7f+j));
            C c=mix(tint,iron,rise*.012f);
            if(soul&&rise>24)seg(x1,v-h-rise,x1+5,v-h-rise+3,c);
            else if(rise<20)oval(x1,v-h-rise,2,1,c);
            else p(x1,v-h-rise,c);
        }
    }
    void dyehouse(int u,int v){
        for(int j:{-89,86}){
            plank(u+j,v+12,u+j,v-153,6);wheel(u+j,v-131,11,t*.14f,gleamEdge);
            plank(u+j,v-90,u+j*2/3,v-128,5);
        }
        rope(u-97,v-132,u+97,v-141,15,iron,4);
        rope(u-97,v-134,u+97,v-143,15,trim);
        constexpr C dyes[]={0x9a4168,0x3477aa,0x387e74,0xbb7048,0x8f4867};
        for(int j=-2;j<=2;j++){
            int a=u+j*35,top=v-122-j*j*3-j*2,h=j==0?76:55-(j+1)%3*7;
            int sw=int(std::sin(t*1.8f+j*3)*5);
            C c=soul?mix(dyes[j+2],lamp,.39f):dyes[j+2];
            if(soul&&j==0){
                // A robe slipped through the sleeves which used to hang empty.
                pen(gleamEdge,{{a-21,top+6},{a,top-5},{a+21,top+6}},2);
                fill(0x4397c3,{{a-8,top+2},{a-27,top+10},{a-33,top+37},{a-23,top+42},{a-10,top+20},{a-8,top+31},{a-27,top+71},{a+6+sw,top+77},{a+28,top+69},{a+9,top+30},{a+11,top+20},{a+20,top+41},{a+30,top+36},{a+23,top+8},{a+7,top+2},{a,top+12}});
                pen(pale,{{a-10,top+3},{a+6,top+24},{a+5,top+30}},2);
                pen(amber,{{a+10,top+4},{a-6,top+28},{a-11,top+46}});
                b(a-10,top+26,21,5,trim);b(a-10,top+26,21,2,amber);
                pen(amber,{{a-25,top+68},{a+6+sw,top+73},{a+25,top+67}},2);
                gleam(a,top+38,42,lamp,.32f);continue;
            }
            for(int y0=0;y0<h;y0++){
                int w=12+y0/26,dx=sw*y0/h;
                C line=mix(c,iron,.22f+.16f*std::cos((y0-t*7)*.24f));
                b(a-w+dx,top+y0,w*2,1,line);
                b(a-w+dx,top+y0,3,1,c);p(a+w+dx-4,top+y0,trim);
                if(y0==h-4||y0==4)b(a-w+dx,top+y0,2*w,1,pale);
            }
            b(a-8,top-5,3,8,trim);b(a+7,top-5,3,8,gleamEdge);
        }
        for(int j=-1;j<=1;j++)vat(u+60*j,v-2,29,j==0?0x449ecd:dyes[j*2+2],j+5);
    }

    void gauge(int u,int v){
        int top=v-137;
        wall(u,v,80,111,25,true);
        for(int s:{-1,1}){
            int a=u+s*82;
            duct(a,top,158,6,dust);
            b(a-4,top+4,8,117,0xcca268);
            for(int i=0;i<24;i++){
                int h=top+7+5*i;
                seg(a-4,h,a+(i%4?-1:2),h,iron);
            }
            int reading=soul?29:85;
            pen(lamp,{{a+s*9,top+reading-4},{a,top+reading},{a+s*9,top+reading+4}},2);
            wheel(a,top,9,.38f,gleamEdge);
            rope(a,top,u,top+2,4,iron,2);
            thread(a+s*14,top+7,57,dust,s);
        }
        int water=top+(soul?29:85);
        C blue=soul?0x41baca:0x265669;
        // Glass-fronted test tank with the model pilot boat hanging
        // from its two hooks just at the height of the old reading.
        r.blend(u-76,water,153,v-water,blue,.62f);
        for(int i=0;i<6;i++){
            int e=water+int(hash(i,k)%21);
            int x1=u-72+int(hash(i,14)%121);
            seg(x1,e,x1+18,e,mix(blue,amber,.4f));
        }
        int wave=int(std::sin(2.4f*t)*2);
        int rest=water+wave;
        for(int s:{-1,1}){
            int a=u+s*42;
            seg(a,top+1,a,rest+1,trim,2);
            seg(a-1,top+1,a-1,rest+1,gleamEdge);
            pin(a,rest,3,false);
        }
        fill(iron,{{u-59,rest-7},{u,rest-1},{u+55,rest-8},{u+42,rest+8},{u-35,rest+10}});
        pen(gleamEdge,{{u-56,rest-6},{u-20,rest},{u+25,rest-1},{u+55,rest-9}},2);
        for(int j=-4;j<5;j++)seg(u+j*10,rest-1,u+j*9,rest+6,dust);
        seg(u+23,rest-23,u+23,rest,trim,2);
        pennant(u+23,rest-23,-1,lamp,16);
        seg(u-76,water,u+76,water,lamp);
        wheel(u,top+3,24,t*.15f,dust,8);
        for(int i:{-64,-57,48,61})seg(u+i,top+54,u+i-8,top+69,mix(dust,lamp,.5f));
        if(soul)for(int i=0;i<8;i++){
            int a=u-64+int(hash(i,56)%120),e=v-(i*31+int(t*22))%90;
            rim(a,e,3,3,lamp);
        }
    }
    void organ(int u,int v,int span,bool pipes){
        int rise=pipes?49:13;
        for(int j=-span;j<=span;j++){
            int a=u+j*11,high=54+rise*std::abs(j*j)/(span*span)+int(hash(j,2)%14);
            if(soul)high=127-high/2+int(std::sin(.54f*j)*27);
            int e=v-high;
            C alloy=mix(trim,gleamEdge,j%2?.52f:.25f);
            duct(a,e,high+12,5,alloy);oval(a,e,6,3,iron);oval(a,e-1,5,2,trim);
            oval(a,e-2,4,2,iron);
            int stopY=e+11;
            b(a-3,stopY,7,4,iron);b(a-3,stopY+3,7,1,lamp);
            if((soul||open)&&j%3==0){
                int height0=(int(t*32)+j*7+144)%42;
                C c=mix(lamp,ash,height0/50.f);
                rim(a,e-height0,2+height0/6,1+height0/12,c);
                p(a,e-height0-9,lamp);
                if(j==0||j==6)gleam(a,e,21,lamp,.38f);
            }
        }
        int w=span*11+7;
        band(u,v-41,w,gleamEdge);band(u,v-22,w+4,trim);
        for(int j=-17;j<=17;j++){
            int nx=u+j*4;
            int delta=(soul||open)&&std::sin(j+t*3)>.8f?3:0;
            b(nx,v-21+delta,3,8,mix(pale,plaster,.24f));
            if((j+20)%7!=2&&(j+20)%7!=6)b(nx-1,v-21+delta,2,5,iron);
        }
        wheel(u,v-46,21,(open?t:1)*.37f,trim,12);pin(u,v-46,5,soul||open);
    }
    void bloom(int u,int v,int h,C c,int j){
        int a=u+int(8*std::sin(t*1.4f+j)),e=v-h;
        seg(u,v,a,e,mix(0x63894a,trim,.25f),2);
        for(int i:{-1,1}){
            int l=u+i*15;
            fill(soul?0x296766:0x496134,{{u,v-3},{l,v-h/2-2},{u+i*9,v-h/2+10}});
            seg(u,v-2,l,v-h/2,soul?0x6eb690:0x859656);
        }
        int size=(soul||open)?5:2;
        for(int i=0;i<5;i++){
            float phase=i*1.257f+.4f;
            int mx=int(std::cos(phase)*size),my=int(std::sin(phase)*size);
            oval(a+mx,e+my,size-1,size-1,c);p(a+mx,e+my-2,amber);
        }
        oval(a,e,2,2,pale);
        if(size>=4)gleam(a,e,21,c,.28f);
    }
    void garden(int u,int v){
        for(int l=-2;l<=2;l++){
            int w=33,h=91-18*std::abs(l),a=u+l*39;
            glass(a,v-9,17,h-14,soul||l==0,true);
            rim(a,v-h,w/2+6,29,dust,4,0,32,64);
            light(a,v-h-26,13,l==0||soul);
        }
        for(int j=0;j<46;j++){
            int x1=u+int(hash(j,181)%222)-110;
            int e=v-118+int(hash(j,25)%20);
            if(soul||open){
                int a=v-(int(t*59)+int(hash(j,44)%103))%124;
                b(x1,a,1,4,mix(lamp,0x528296,.5f));
            }
            if(j%3==0)thread(x1,e,14+int(hash(j,2)%47),0x627851,j);
        }
        for(int j=-6;j<=6;j++){
            int a=u+j*16,h=28+int(hash(j,48)%46);
            C tint=j%3==0?0xec8c70:j%3==1?0xfdcd72:0xbd97d7;
            bloom(a,v-7,h,soul?mix(lamp,tint,.35f):tint,j*3);
        }
        band(u,v-9,111,dust);
    }

    void anteroom(){
        int v=gy(42),u=sx(k==1?26:24);
        if(!on(u,470))return;
        // The east bank carries the tools and scraps, leaving the central
        // silhouettes of the two upright bells readable even when unlit.
        switch(k){
        case 0:sail(u-8,v,soul||open);break;
        case 1:dyehouse(u-2,v);break;
        case 2:gauge(u,v);break;
        case 3:organ(u-2,v,9,true);break;
        case 4:hammer(u+12,v,true);break;
        case 5:stars(u+9,v-97,76);break;
        case 6:garden(u+16,v-13);break;
        }
        if(k!=5){
            int a=sx(44);
            int e=v-(k==1?29:k==4?4:0);
            if(k==1)prism(a+22,e+8,83,soul);
            if(k==2)wheel(a,e-67,39,t*.37f,trim,9,true);
            if(k==3){
                for(int j=0;j<3;j++){
                    int x1=a-35+j*26;
                    duct(x1,e-131+j*12,165,8,trim);
                    wheel(x1,e-80+j*9,10,t*.53f,dust);
                }
            }
            if(k==4){
                for(int j=0;j<=2;j++)duct(a+j*17-42,e-136+j*18,152,6+j,trim);
                light(a-53,e-111,57,true);
            }
            if(k==6){
                for(int i=-2;i<=2;i++)bloom(a+8*i,e,55+9*i,i%2?0x8ac574:0xf4c262,i+7);
            }
            if(k==0){
                for(int j=0;j<4;j++){
                    int x1=a-45+j*18,high=44+int(hash(j,34)%24);
                    duct(x1,e-high,high,8,j%2?0x886359:0xc79e70);
                    b(x1-11,e-high-3,23,5,dust);pin(x1,e-high,3,false);
                }
                plank(a-56,e-98,a+24,e-99,5,true);
                for(int j=0;j<4;j++)thread(a-49+j*19,e-98,24,gleamEdge,4+j);
            }
        }
        footing(u,v+21,75,105);
    }
