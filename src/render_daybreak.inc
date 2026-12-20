    void narcissus(int u,int v,int scale,bool large)const{
        Scrawl f=frame(u,v,scale);
        C stem=soul?0x47888a:0x779162,light=soul?0xa0d8c2:0xc8c07a;
        f.pen(stem,{{0,54},{1,15},{0,0}},2);
        f.fill(stem,{{0,35},{-13,29},{-19,11},{-9,18},{1,30}});
        f.pen(light,{{-19,11},{-15,21},{0,35}});
        f.fill(stem,{{0,21},{7,5},{17,4},{9,15}});
        f.pen(light,{{0,21},{11,8},{18,4}});
        C petal=soul?0x8bc8c6:0xcab891;
        int d0=large?6:3;
        for(int k=0;k<6;k++){
            float a=k*1.0471976f+.4f;
            int i=int(d0*std::cos(a)),j=int(d0*std::sin(a));
            f.oval(i,j,d0-1,d0-1,k%2?petal:light);
            f.seg(i,j,2*i,2*j,light);
        }
        f.oval(0,0,d0,d0,0xc7833f);f.oval(0,-1,d0/2,d0/2,0xffdb93);
        if(free||large)f.gleam(0,0,14,opal,.23f);
    }
    void stag(int u,int v)const{
        Scrawl f=frame(u,v,2);
        C dark=0x2e526a,fur=0x528583,edge=0xb4dec3,glint=0xefcb84;
        f.gleam(8,-14,98,0x6ae7c0,.155f);
        for(int k=0;k<4;k++){
            bool near0=k%2;
            int leg=(k<2?-37:29)+(near0?5:-7);
            float a=t*1.76f+k*2.21f;
            int angle=int(std::sin(a)*12),rise=int(std::cos(a)*9);
            int foot=leg+17+angle;
            int knee=leg+(k<2?0:14)+angle;
            C c=near0?fur:dark;
            f.pen(c,{{leg,0},{leg+4,14},{knee,23+rise},{foot,35+rise}},6);
            f.pen(c,{{foot,35+rise},{foot-15,43+rise},{foot-21,41+rise}},3);
            if(near0)f.pen(edge,{{leg-2,13},{knee-3,23+rise},{foot-2,35+rise},{foot-17,42+rise}});
            f.seg(foot-19,42+rise,foot-24,40+rise,glint,4);
        }
        f.fill(fur,{{-63,-26},{-48,-13},{-34,-14},{1,-10},{33,-15},{47,-9},{52,0},{48,10},
            {29,14},{8,8},{-27,13},{-42,12},{-58,2},{-66,-22}});
        f.fill(0x77aca2,{{-62,-29},{-47,-9},{-26,-2},{18,0},{40,-11},{24,-17},{8,-13},{-27,-17}});
        f.pen(edge,{{-61,-28},{-40,-16},{-29,-17},{9,-13},{29,-17},{42,-14},{50,-6}});
        f.fill(fur,{{41,-9},{59,-17},{67,-14},{59,-6},{47,-4}});
        f.pen(edge,{{48,-9},{59,-17},{67,-14},{62,-9}});
        f.fill(fur,{{-77,-41},{-67,-48},{-55,-43},{-48,-18},{-34,5},{-59,3},{-65,-13},{-66,-31},{-74,-28},{-83,-29},{-88,-33}});
        f.fill(0xa6d2b8,{{-87,-33},{-80,-31},{-65,-34},{-61,-11},{-49,10},{-63,1},{-71,-28},{-82,-29}});
        f.fill(fur,{{-62,-39},{-45,-51},{-35,-51},{-46,-41}});
        f.pen(edge,{{-88,-33},{-78,-39},{-71,-48},{-62,-49},{-54,-40},{-47,-50},{-36,-51}});
        f.oval(-72,-39,3,2,dark);f.p(-72,-40,White);f.b(-89,-34,4,3,dark);
        for(int i=-1;i<=1;i+=2){
            int h=i==1?8:-2;
            f.pen(edge,{{-66+h,-46},{-60+h,-57},{-73+i*6,-67},{-78+i*13,-82}},2);
            f.pen(edge,{{-62+h,-56},{-44+h,-66},{-30+h,-86}},3);
            f.pen(edge,{{-44+h,-66},{-28+h,-70},{-17+h,-81}});
            f.pen(edge,{{-39+h,-71},{-41+h,-87}});
            f.pen(edge,{{-69+h,-62},{-59+h,-74},{-61+h,-86}});
            for(int k=0;k<4;k++){
                int a=-31+h-10*k,j=-86+int(6*std::cos(k+i));
                f.oval(a,j,1,2,glint);f.gleam(a,j,7,glint,.27f);
            }
        }
        for(int i=0;i<19;i++)f.oval(-36+int(hash(i,2)%69),-10+int(hash(i,5)%12),1,1,edge);
    }
    void daybreak(){
        int u=676,v=134;
        C sap=soul?0x386672:0x56604a,leaf=soul?0x509988:0x95985b;
        oval(u,v,231,175,mix(sap,opal,.17f));
        for(int i=0;i<12;i++)oval(u,170-i*5,158-i*6,158-i*6,mix(undertone,soul?0x6dcfb4:0xedc779,.11f+i*.024f));
        oval(u,135,64,64,soul?0x89c4bc:0xe2bd7b);gleam(u,134,144,opal,.27f);
        for(int k=0;k<24;k++){
            unsigned h=hash(k,739);
            int a=48+47*k,top=int(h%204)-84;
            if(k>=10&&k<17)top+=231;
            int w=4+k%6;
            for(int j=top;j<400;j++){
                int off=int(w*.7f*std::sin((j-top)*.018f+k));
                b(a+off-w,j,w*2,1,shadow);
                b(a+off-w,j,w/3,1,sap);
            }
            for(int e:{-1,1}){
                int c=top+int((h>>9)%64);
                pen(shadow,{{a,c+112},{a+e*22,c+60},{a+e*42,c+48},{a+e*68,c+14}},9);
                for(int i=0;i<14;i++){
                    unsigned n=hash(i+23*k,e+17);
                    oval(a+e*48+int(n%79)-33,c+int((n>>10)%71)-33,22+int(n%14),16+int(n%15),mix(sap,shadow,.27f+.15f*(n%4)));
                }
            }
        }
        screen(0,0,1280,442,undertone,.38f);
        for(int k=0;k<17;k++){
            int a=146+61*k,v0=31+int(hash(k,101)%102);
            if(k>5&&k<12)v0-=64;
            catenary(a,4,a+97,3,v0,sap,21);
            for(int j=0;j<7;j++){
                int q=a+int(hash(k,j+22)%56);
                int h=v0+int(hash(k,j+8)%56);
                for(int i=0;i<h;i++){
                    int x1=q+int(6*std::sin(i*.117f+t*.56f+j));
                    b(x1,i,2,1,sap);
                    if(i%12==3)oval(x1+(i%24==3?4:-4),i,5,3,j%2?leaf:sap);
                    if(i==h-1&&j%2==1)oval(x1,h,2,4,opal);
                }
            }
        }
        screen(0,0,1280,445,shadow,.24f);
        shafts(704,391,361,-188,opal,.19f);
        for(int i=0;i<47;i++){
            int a=61+i*24;
            int q=264+int(42*std::sin(a*.013f+1.7f))+int(hash(i,63)%57);
            narcissus(a,q,i%6==1?2:1,i%5==3);
        }
        if(soul)stag(u+int(69*std::sin(t*.31f)),224+int(17*std::sin(t*.76f)));
        else{
            // At the end of the shaft the hoist is still knotted round
            // the hand lamp he took on every crossing afterwards.
            int a=671+int(6*std::sin(.77f*t)),h=175;
            pen(shadow,{{660,-33},{a,h-33},{a,h-17}},6);seg(658,-22,a-1,h-25,0xb3a66d,2);
            nimbus(a,h-9,16,15,shadow,3);
            b(a-23,h,47,66,shadow);b(a-19,h+4,39,57,0xac7244);
            b(a-15,h+8,31,47,lit||free?0xf5c865:0x6d594c);
            for(int k=-1;k<=1;k+=2)seg(a+k*16,h+6,a-k*16,h+59,shadow,2);
            b(a-27,h-3,55,7,0x573939);b(a-26,h+63,52,6,0x734c38);
            if(free||lit)gleam(a,h+31,97,Gold,.38f);
        }
    }
