    void turtle(int u,int v,float beat)const{
        // A glass-domed loggerhead keeps time with the pumps. Mineral
        // seams follow the individual plates of its carapace.
        Scrawl f=frame(u,v,2);
        C glass=0x35748a,deep=0x234363,pen0=0x8cd1b4;
        int lift=int(19*std::sin(beat));
        f.fill(deep,{{-18,-1},{-36,9},{-49,35-lift},{-38,31-lift},{-20,16},{0,4}});
        f.fill(glass,{{24,0},{60,-5},{80,5},{64,5},{57,12},{20,9}});
        f.pen(pen0,{{55,0},{70,4},{54,5}});
        f.fill(glass,{{-36,-7},{-61,-10},{-74,4},{-46,6},{-36,14}});
        f.oval(-68,-4,15,10,glass);f.oval(-75,0,11,7,glass);
        f.pen(pen0,{{-86,-2},{-82,-10},{-71,-16},{-63,-16},{-53,-9},{-40,-8}});
        f.pen(0x779d99,{{-85,4},{-76,8},{-61,7},{-44,11},{-36,16}},3);
        f.pen(deep,{{-86,1},{-80,2},{-74,0},{-69,2}});
        for(int k=0;k<4;k++)f.seg(-67+k*6,4,-64+k*6,8,deep,2);
        f.oval(-74,-7,4,4,deep);f.oval(-75,-7,2,2,0xffca77);f.p(-76,-8,White);
        f.oval(2,0,54,18,deep);
        f.oval(2,3,47,13,glass);
        for(int j=-4;j<=3;j++)f.seg(j*10+3,9,j*10+9,15,0xb7c995,2);
        for(int k=-53;k<55;k++){
            int high=int(std::sqrt(float(55*55-k*k))*.61f);
            f.b(k,-high,1,high+5,mix(glass,deep,.4f+.31f*std::sin(k*.21f)));
            f.b(k,-high,1,2,pen0);f.b(k,1,1,4,0x7fb9ae);
        }
        for(int k=-2;k<=2;k++){
            int a=k*18,h=-29+2*k*k;
            f.pen(pen0,{{a-8,h},{a-3,h+8},{a+3,h+9},{a+8,h},{a+8,-9},{a+2,-2},{a-4,-3},{a-8,-7},{a-8,h}});
            f.pen(0x6dacaa,{{a-7,-7},{a-2,-12},{a+5,-12},{a+8,-9}});
            f.star(a-3,h+7,2,0xf6ceb0);
        }
        for(int j=0;j<2;j++){
            int a=j?31:-29,h=j?-lift/2:lift;
            int e=j?29:51;
            f.fill(0x377989,{{a-9,4},{a+6,7},{a+29,e+h-15},{a+37,e+h},{a+18,e+h-6},{a,21+h/3}});
            f.pen(pen0,{{a-9,4},{a,20+h/3},{a+18,e+h-6},{a+37,e+h}});
            for(int k=0;k<5;k++)f.seg(a+k*3-2,10+k*4+h*k/8,a+7+k*4,9+k*4+h*k/8,0x6bab9c);
        }
        f.gleam(-37,-7,87,0x82ffef,.115f);
    }
    void retort(int u,int v,int zoom,int id)const{
        if(!on(u,103*zoom))return;
        Scrawl f=frame(u,v,zoom);
        C brass=soul?0x39657d:0x98573e,gold=soul?0x629ca5:0xd58a55;
        C steel=soul?0x314667:0x48313f,flame=soul?0x60aebe:0xf78238;
        f.b(-45,4,90,152,shadow);
        for(int k=-1;k<=1;k++){
            int h=87+24*(k==0);
            f.b(k*22-7,-h,14,h,shadow);f.b(k*22-5,-h,4,h,steel);
            for(int j=1;j<=3;j++)f.b(k*22-9,-j*19-19,18,4,brass);
        }
        f.oval(0,0,48,64,shadow);f.oval(0,0,44,61,steel);
        for(int k=-37;k<38;k+=9){
            f.seg(k,-38,k,36,brass,2);
            if(k%3==0)f.seg(k,-39,k-5,-48,gold,2);
        }
        for(int k:{-40,34}){
            f.b(-47,k,95,7,shadow);f.b(-46,k+1,93,5,brass);
            for(int j=-4;j<=4;j++)f.oval(10*j,k+3,1,1,gold);
        }
        f.oval(0,-2,34,32,shadow);f.oval(0,-2,31,29,brass);
        f.oval(0,-2,27,25,shadow);
        for(int k=-22;k<=22;k++){
            int h=int((11+6*std::sin(t*2.17f+k*.3f+id)+6*std::cos(k*.4f-t*1.5f))*(1-.0012f*k*k));
            int low=int(std::sqrt(23.f*23-k*k));
            f.b(k,-h,1,h+low-2,flame);
            f.b(k,3-h/2,1,low+h/2-4,gold);
            if(k%3)f.p(k,-h-2,flame);
        }
        for(int k=-3;k<=3;k++)f.seg(k*7,-22,k*7,19,shadow,3);
        f.b(-25,-3,51,3,brass);f.gleam(0,0,59,flame,.27f);
        for(int i=0;i<6;i++){
            f.b(-31,48+i*7,62,4,shadow);
            if(free)f.b(-23,49+i*7,46,2,flame);
        }
        for(int k=0;k<66;k++){
            unsigned a=hash(k,id);
            int x0=int(a%97)-49;
            int q=59-((int((a>>7)%143)+int(t*(k%11+13)))%143);
            f.p(x0+int(std::sin(t+q*.11f)*4),q,k%3?flame:gold);
        }
    }
    void brine(){
        for(int i=0;i<8;i++){
            int u=91+149*i,dir=i%2?-1:1;
            retort(u,173+(i%3)*62,1,i+2);
            for(int j=0;j<3;j++){
                int a=u+dir*47;
                pen(shadow,{{a+dir*j*17,-28},{a+dir*j*17,134-j*7},{u,180-j*7}},13);
                pen(soul?0x31496b:0x643c3f,{{a+dir*j*17,-28},{a+dir*j*17,134-j*7},{u,180-j*7}},8);
            }
        }
        screen(0,0,1280,429,mix(undertone,shadow,.49f),.61f);
        retort(414,184,1,31);retort(687,171,2,32);retort(978,213,1,33);
        for(int j=0;j<3;j++){
            int u=j==0?289:j==1?514:873,v=227+j*27;
            capstan(u,v,2,(lit?1.f:.25f)*(j==1?-t:t));
            catenary(u,v-51,u+103,v+6,13,shadow,14);
        }
        screen(0,0,1280,420,shadow,soul?.46f:.2f);
        if(soul)turtle(645+int(83*std::sin(t*.33f)),162+int(36*std::sin(.43f*t)),t*.97f);
        else{
            for(int i=0;i<9;i++){
                int a=280+i*96;
                gleam(a,274+(i%3)*29,80,0xff5f33,.11f);
            }
        }
    }
