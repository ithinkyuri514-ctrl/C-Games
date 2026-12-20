    // Cross a whale's fossil bed in Matter. In Spirit its last passage
    // swims through the same ribs, with a calf following behind the eye.
    void cetacean(int u,int v,int scale,bool small=false){
        C dark=0x10223f,back=small?0x387f9a:0x235882,mid=small?0x3da8b3:0x2887a7;
        C bright=small?0x9eecd4:0x70ebce;
        Scrawl f{r,u,v,scale,-1};
        int tide=int(6*std::sin(t*1.27f+small));
        f.fill(dark,{{-31,6},{20,-12},{59,-7+tide/2},{86,-12+tide},{98,-19+tide},
           {120,-18+tide},{139,-27+tide},{130,-14+tide},{111,-7+tide},{120,5+tide},
           {117,20+tide},{110,10+tide},{98,6+tide},{87,-2+tide},{69,5+tide},{12,33},{-33,32}});
        f.fill(mid,{{49,-5+tide/2},{88,-9+tide},{103,-17+tide},{119,-16+tide},{136,-24+tide},
           {128,-17+tide},{111,-12+tide},{105,-7+tide},{92,-6+tide},{70,3+tide}});
        f.fill(back,{{-97,-12},{-80,-27},{-51,-36},{-27,-37},{-2,-34},{12,-31},{20,-38},
                      {25,-32},{29,-23},{54,-8+tide/2},{89,-9+tide},{56,9},{-7,26},{-44,31},{-85,19},{-102,7}});
        f.pen(mid,{{-101,-3},{-92,-16},{-77,-26},{-49,-34},{-12,-34},{10,-29},{28,-23},{56,-7+tide/2},{77,-7+tide}},4);
        f.pen(bright,{{-92,-17},{-80,-26},{-51,-36},{-27,-37},{-2,-34},{9,-31}});
        f.pen(bright,{{70,-7+tide},{91,-11+tide},{103,-17+tide},{119,-17+tide},{134,-24+tide}});
        f.fill(0x286285,{{-104,6},{-92,10},{-72,13},{-45,19},{-11,23},{41,12},{66,5},
                            {24,26},{-28,38},{-54,36},{-91,23}});
        f.pen(dark,{{-104,5},{-83,10},{-62,12},{-36,18},{-17,18}},2);
        for(int i=0;i<10;i++){
            int a=-94+i*6;
            int y1=12+i;
            f.pen(0x164667,{{a,y1},{a+12,y1+9},{a+31,29+std::min(i,6)}});
        }
        for(int i=0;i<85;i++){
            int a=int(hash(i,93)%117)-79;
            int e=int(hash(i,174)%22)-20;
            f.p(a,e,a>17?mid:mix(back,bright,.36f));
        }
        f.oval(-52,4,6,4,dark);f.oval(-53,3,3,2,bright);f.p(-54,3,0xffffff);
        f.gleam(-52,4,10,bright,.4f);
        int turn=int(7*std::sin(t*1.32f+(small?1.1f:0.f)));
        f.fill(dark,{{-29,10},{-8,13},{12,37+turn},{17,53+turn},{11,56+turn},{-15,38+turn},{-29,20}});
        f.fill(mid,{{-28,9},{-11,13},{7,35+turn},{14,51+turn},{-9,34+turn},{-22,19}});
        f.pen(bright,{{-27,13},{-12,34+turn},{12,55+turn}});
        if(!small)for(int j=0;j<27;j++){
            int rise=int(t*14+hash(j,48)%61)%61;
            f.p(-46+int(std::sin(t+j)*19)+rise/4,-34-rise,bright);
        }
    }
    void fossil(int u,int v,bool skull,int size){
        C ivory=soul?0x5594af:0x9b947c;
        C shade=soul?0x264564:0x4b4144;
        Scrawl f{r,u,v,size,1};
        if(skull){
            f.fill(iron,{{-137,-46},{-83,-74},{-37,-81},{-2,-73},{45,-26},{84,-23},{119,-36},{87,-10},
                     {31,-2},{-16,27},{-76,22},{-138,5}});
            f.fill(shade,{{-135,-42},{-84,-69},{-44,-78},{-9,-67},{19,-48},{42,-21},{104,-27},
                     {67,-10},{19,-2},{-24,20},{-78,17},{-132,1}});
            f.pen(ivory,{{-137,-45},{-81,-72},{-44,-79},{-5,-69},{23,-45},{41,-24},{83,-26}},5);
            f.oval(-36,-33,28,23,iron);f.oval(-31,-26,20,13,0x101927);
            f.pen(ivory,{{-70,-33},{-62,-46},{-52,-52},{-34,-57},{-18,-52}},3);
            f.pen(iron,{{-116,-49},{-82,-58},{-79,-52},{-113,-43}},4);
            f.pen(iron,{{-136,-14},{-90,-8},{-67,3},{-31,4},{-10,-9}},4);
            for(int j=0;j<14;j++){
                int a=-134+j*6;
                int e=-18+std::max(0,17-std::abs(12-j)*2);
                f.seg(a,e,a+1,e+6+j%4,ivory,3);f.p(a,e,amber);
            }
            f.pen(ivory,{{-135,2},{-112,8},{-91,14},{-71,25},{-22,24},{17,5}},5);
            f.pen(shade,{{-131,5},{-105,12},{-74,26},{-39,26}},2);
            if(soul){f.gleam(-31,-29,28,lamp,.36f);f.star(-34,-29,2,lamp);}
        }else for(int i=-3;i<=3;i++){
            int a=32*i,e=std::abs(i)*6;
            int h=82-e;
            f.pen(iron,{{a+33,e+19},{a-2,e},{a-14,-h/3},{a-11,-h/2},{a+4,-h},{a+19,-h-7}},13);
            f.pen(shade,{{a+34,e+19},{a-1,e},{a-12,-h/3},{a-10,-h/2},{a+5,-h},{a+21,-h-9}},10);
            f.pen(ivory,{{a+3,e},{a-8,-h/3},{a-6,-h/2},{a+8,-h+2},{a+24,-h-10}},2);
            f.pen(ivory,{{a-16,-h/3},{a-14,-h/2},{a,-h},{a+13,-h-8}});
            f.seg(a+2,-h+5,a+7,-h+6,iron);
            if(i%2==0)f.pen(shade,{{a+8,-h},{a+22,-h-8},{a+29,-h-23}},4);
        }
    }
    void quartz(int u,int v,int h,int bend,C color,bool lit){
        int w=h/8+4;
        C a=mix(color,iron,lit?.13f:.48f);
        C side=mix(color,iron,lit?.42f:.72f);
        C shade=mix(color,iron,.84f);
        int top=v-h,tip=u+bend;
        fill(shade,{{u-w,v+28},{tip-w,top+h/4},{tip,top},{tip+w,top+h/5},{u+w,v+26}});
        fill(side,{{u-w,v+12},{tip-w,top+h/4},{tip,top},{u-1,v+5}});
        fill(a,{{tip-w,top+h/4},{tip,top},{tip+w,top+h/5},{tip-1,top+h/3}});
        pen(lit?0xeaffed:color,{{u-w,v+4},{tip-w,top+h/4},{tip,top}});
        seg(tip-1,top+h/3,u,v,mix(color,iron,.27f));
        for(int j=0;j<3;j++){
            int e=top+h/2+j*h/9;
            int x0=u+(v-e)*bend/h;
            seg(x0-w+1,e,x0-1,e-3,mix(shade,a,.54f));
            seg(x0+1,e-3,x0+w-2,e-9,mix(shade,a,.22f));
        }
        if(lit){
            gleam(tip,top+8,h/2,color,.42f);
            star(tip-1,top+2,3,0xfff8d6);
        }
    }
    void prism(int u,int v,int h,bool lit){
        for(int j=-3;j<=3;j++){
            int height=h-std::abs(j)*h/5;
            quartz(u+j*18,v+int(hash(u+cx,j)%18),height,j*14,
                   soul?(j%2?0x68e5cb:0x6da5de):(j%2?0xb297eb:0xeeacca),lit);
        }
    }
    void lift(int u,int v,int top,bool raised,int direction0){
        int y0=raised?top+50:v-22;
        for(int i:{-1,1}){
            int a=u+i*49;
            seg(a,0,a,y0-33,iron,5);
            seg(a-2,0,a-2,y0-33,trim,1);
            for(int q=(cy%12);q<y0-32;q+=12){
                b(a-3,q,7,7,iron);b(a-2,q+1,2,4,trim);
            }
            seg(a,y0-43,a,y0+13,iron,6);
            wheel(a,top-12,13,raised?1.f:0.f,trim);
        }
        for(int j=-3;j<=3;j++){
            b(u+j*13-2,y0-13,4,24,iron);b(u+j*13-2,y0-13,1,24,trim);
        }
        plank(u-54,y0-12,u+54,y0-12,3,true);plank(u-62,y0+9,u+62,y0+9,9);
        canvas(u,y0-48,61,soul?0x288697:0x3c5b9a,1,58);
        int a=u-76;
        int weight=raised?v-22:top+39;
        b(a-1,0,3,weight,iron);b(a-12,weight-17,25,39,iron);b(a-10,weight-15,21,33,trim);
        b(a-8,weight-12,17,28,plaster);
        int d0=direction0==1?1:-1;
        C ink=d0>0?Gold:Teal;
        pen(ink,{{a-5,weight},{a,weight+d0*7},{a+5,weight}},2);
        seg(a,weight-d0*8,a,weight+d0*7,ink,2);
        light(u+28,y0-40,16,raised||soul);
    }
