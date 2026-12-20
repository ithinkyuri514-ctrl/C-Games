    // Passengers on the last ferry and the families on the launching
    // slips. Draw on the same half cell grid as the speaking cast.
    void neighbour(int id,float t,bool aboard,bool serving=false){
        using namespace acting;
        sub=2;
        static constexpr C dye[]={0x365174,0x912f40,0x714262,0x246762,0x57629c,0xa04736,0x21617d,0x52415a};
        static constexpr C hair[]={0x512636,0x8d3938,0x252034,0x4c2d4d,0x47203b,0x39203b,0x45273e,0x8e5b4e};
        static constexpr C lining[]={0xc58c63,0xe98457,0xc09284,0x789789,0xca8892,0xcb784c,0x43adab,0xb27a5e};
        C coat=dye[id%8],bright=lining[id%8],fold=mix(ink,coat,.57f),cap=hair[id%8];
        C skin=id%5==0?0xb95d45:id%3==0?0xd77b54:0xf5a56a;
        C shadow=mix(skin,brun,.71f),light=mix(skin,white,.64f);
        C scarf=id%2?0xf0b958:0xbd3843;
        float time=t+id*.63f;
        int kind=id%7;
        bool small=id==9||id==11,child=aboard&&id==4,beard=kind==0||kind==3;
        float brace=aboard?beat(t,1.16f,1.97f,3.16f)+.5f*beat(t,4.13f,4.97f,5.81f):0.f;
        float wave=serving||aboard||!(id%4==1||id==8||id==11)?0:hold(t,.23f+id*.09f,.86f+id*.12f,4.72f,5.46f);
        float gaze=hold(std::fmod(time,6.48f),.32f,.6f,1.56f,1.84f);
        int wind=px(2.4f*std::sin(time*2.36f));
        int w=small?9:10+id%4;
        int h=(small?-49:-(59+((id*11)%15)))+px(4*brace+std::sin(time*2.49f));
        int neck=h+14,waist=small?-24:-32;
        int a=px(wind*.56f-3*brace-2*wave);
        for(int side:{-1,1}){
            int u=side*6;
            if(serving){
                float step=std::sin(t*8)*hold(t,.36f,.79f,2.63f,3.21f);
                u+=px(9*side*step);
            }
            seg(u,waist,u,-5,ink,11);seg(u,waist,u,-5,side>0?0x413343:0x2a233e,7);
            b(u-5,-11,9,8,cap);b(u-6,-11,11,2,bright);
            b(u-10,-5,14,5,ink);b(u-8,-4,11,2,brun);b(u-8,-4,5,1,bright);
        }
        int tail=waist+(kind==3||kind==4||kind==6?18:9);
        fill(ink,{{a-w-2,neck},{a-4,neck-5},{a+6,neck-5},{a+w+4,neck+4},{w-1,waist},
                  {w+5+wind,tail},{-w-4,tail+1},{-w,waist}});
        fill(coat,{{a-w,neck+1},{a-2,neck-4},{a+4,neck-4},{a+w+2,neck+5},{w-4,waist},
                   {w+2+wind,tail-2},{-w-2,tail},{-w+2,waist}});
        fill(fold,{{a+3,neck},{a+w,neck+4},{w-4,waist},{w,tail-3},{3,tail-5},{6,waist}});
        pen(bright,{{a-w,neck+3},{-w+2,waist},{-w-2,tail-1},{-6,tail-2}},2);
        seg(a-7,neck+2,-3,waist+2,bright);
        for(int j=0;j<3;j++)b(a-4,neck+5+j*5,2,2,j?bright:cloth);
        seg(-w,waist,w,waist,ink,5);seg(-w,waist-1,w,waist-1,brun,3);
        b(-5,waist-3,6,5,bright);b(-4,waist-2,4,3,ink);
        pen(ink,{{a-10,neck-6},{a-3,neck-2},{a+12,neck-6}},7);
        pen(scarf,{{a-10,neck-6},{a-3,neck-2},{a+12,neck-6}},5);
        seg(a-9,neck-8,a-3,neck-5,light);
        if(child)basket(t,brace);
        int xx=x,yy=y;
        x=tx(a-1);y=ty(h+px(2*gaze+brace));
        int jaw=beard?14:small?10:12;
        fill(ink,{{-11,-6},{-9,-12},{1,-14},{9,-9},{11,0},{9,7},{-2,jaw},{-8,jaw-1},
                   {-10,7},{-10,5},{-13,4},{-11,0}});
        fill(shadow,{{-10,-5},{-6,-10},{8,-5},{6,6},{-2,jaw-2},{-8,jaw-2},
                      {-9,5},{-11,3},{-10,1}});
        fill(skin,{{-10,-5},{-3,-9},{3,-4},{-1,3},{0,6},{-7,9},{-9,4},{-12,3},{-9,1}});
        b(-11,2,2,2,light);p(-8,4,shadow);
        pen(cap,{{-9,-3-int(aboard)},{-6,-4},{-1,-3}},2);
        if(blink(t,id*.77f+.15f)==2)pen(ink,{{-9,0},{-5,1},{-2,0}});
        else{
            b(-9,-1,6,3,cloth);
            int j=-7+px(gaze*2);
            b(j-1,-2,3,4,ink);p(j-1,0,white);p(j,1,bright);
            pen(ink,{{-9,-1},{-6,-2},{-4,-2},{-2,0}});
            if(kind==1||kind==4)seg(-4,-2,-1,-2,ink);
        }
        seg(-6,3,-2,4,shadow);p(-3,3,light);
        if(aboard||wave>.5f){
            if(std::sin(6*time)>.51f)b(-9,6,5,2,black);
            else seg(-9,6,-4,7,brun);
        }else seg(-9,6,-4,5,brun);
        oval(4,2,3,4,brun);b(3,0,3,4,skin);p(4,2,shadow);b(4,6,2,2,cloth);
        if(beard){
            C grey=kind?0xb1a19c:cap;
            fill(ink,{{-10,7},{-5,8},{2,4},{5,6},{1,12},{-6,16},{-11,12}});
            pen(grey,{{-9,9},{-6,13},{-2,10},{2,7}},3);
            seg(-9,5,-4,5,grey,2);seg(-4,5,-1,7,grey,2);
            seg(-7,10,-6,12,bright);
        }
        fill(cap,{{-11,-6},{-7,-13},{0,-16},{10,-11},{12,-5},{10,4},{7,7},{6,-3},
                  {2,0},{0,5},{-1,-6},{-6,-4},{-5,-7},{-9,-5}});
        pen(bright,{{-10,-8},{-7,-12},{-1,-15},{6,-12}});
        if(kind==0||kind==6){
            fill(ink,{{-14,-4},{-10,-14},{2,-18},{10,-12},{15,-3},{12,8},{8,12},{6,-4},{-2,-9}});
            fill(coat,{{-11,-6},{-9,-13},{2,-16},{8,-12},{12,-5},{11,7},{8,-4},{-2,-11}});
            pen(bright,{{-12,-6},{-4,-11},{2,-10},{8,-5},{9,2}},2);
            b(1,-14,3,3,cloth);
        }else if(kind==1||kind==4){
            oval(6,-12,7,6,ink);oval(6,-12,5,5,cap);
            pen(bright,{{3,-14},{6,-16},{9,-13}});b(6,-10,2,3,cloth);
            pen(scarf,{{-8,-11},{-1,-12},{9,-7}},3);
            for(int i=0;i<5;i++){
                int u=8+i%2*2+wind*i/5,v=1+4*i;
                oval(u,v,4,4,ink);oval(u,v,3,3,cap);seg(u-2,v,u,v-1,bright);
            }
        }else if(kind==2||kind==5){
            fill(ink,{{-12,-6},{-8,-18},{6,-18},{13,-8},{12,-4}});
            fill(coat,{{-10,-8},{-7,-16},{5,-16},{10,-8}});
            seg(-15,-6,13,-8,ink,4);seg(-15,-7,12,-9,bright,2);
            b(-7,-11,5,3,cloth);
            if(kind==5)pen(bright,{{5,-10},{8,-21},{11,-24}},2);
        }else{
            for(int j=0;j<6;j++)seg(-10+j*4,-9+j%2,-6+j*3,-11,0xbfc0b2,3);
        }
        if(serving){
            pen(0xc3b4ad,{{-10,-6},{-6,-10},{-1,-10},{4,-6},{6,-1}},2);
            pen(0xf2d6ab,{{-9,-6},{-5,-8},{1,-7}});
            seg(-3,1,0,2,shadow);seg(-9,4,-10,6,shadow);
            pen(0xf6c578,{{3,5},{2,8},{5,10},{7,8},{7,6}});
            oval(-4,4,2,1,0xbd6151);
        }
        x=xx;y=yy;
        P shoulder{a+6,neck+2},target=child?P{-6,-34+px(2*brace)}:P{2,waist};
        if(aboard&&!child)target={-8+int(id%3)*2,waist+px(3*brace)};
        if(serving)target={-22,-42};
        if(wave>0)target=arc(target,{-9+px(7*std::sin(time*7)),h-7},wave,3);
        P elbow=bend(shoulder,target,small?10.f:14.f,small?11.f:14.f,-1);
        pen(ink,{shoulder,elbow,target},10);
        pen(fold,{shoulder,elbow,target},8);
        pen(coat,{shoulder,elbow,target},6);
        seg(shoulder.u+1,shoulder.v-3,elbow.u+1,elbow.v-3,bright,2);
        P cuff=move(elbow,target,.69f);
        oval(cuff.u,cuff.v,4,4,bright);oval(cuff.u,cuff.v,3,3,fold);
        oval(target.u,target.v,4,4,ink);oval(target.u,target.v,3,3,skin);
        b(target.u-2,target.v-2,4,1,light);
        if(wave>.63f)for(int i=-1;i<=1;i++)seg(target.u+2*i,target.v,target.u+3*i,target.v-6+std::abs(i),skin,2);
    }
    void basket(float t,float brace){
        int xx=x,yy=y;
        x=tx(-12);y=ty(-34+acting::px(2*brace+std::sin(2.73f*t)));
        pen(ink,{{-18,0},{-13,-14},{-6,-18},{6,-18},{15,-10},{17,0}},5);
        pen(0xae6940,{{-18,0},{-13,-14},{-6,-18},{6,-18},{15,-10},{17,0}},3);
        oval(0,0,19,9,brun);oval(0,-3,18,8,cloth);
        oval(-6,-6,10,9,ink);oval(-6,-7,9,8,white);
        oval(-7,-7,6,6,cheek);oval(-7,-8,5,5,dough);
        seg(-11,-9,-9,-8,brun);seg(-6,-8,-4,-9,brun);
        b(-9,-5,3,1,brun);p(-10,-7,white);
        pen(0xb94744,{{-3,-2},{5,-7},{11,-5}},3);
        b(-19,-1,38,14,ink);b(-18,0,36,11,0xbc633e);
        for(int i=0;i<9;i++)seg(-17+4*i,1,-16+4*i,10,brun,2);
        for(int k=0;k<2;k++)for(int j=0;j<5;j++)b(-17+j*7,2+k*4,5,2,0xe0984f);
        b(-19,0,38,2,cloth);b(-15,11,30,1,0xe0984f);
        x=xx;y=yy;
    }
