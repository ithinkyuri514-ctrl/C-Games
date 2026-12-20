    // The horizon follows altitude much more slowly than the nearest layer.
    // Six river districts under open sky. Six in the caves below the Cut.
    void distantReeds(int u,int v,int h,C leaf,C light0){
        for(int i=-4;i<=4;i++){
            int n=i+int(std::sin(t+i)*2);
            int a=u+i*3+n,e=v-h*int(hash(u,i+4)%5+6)/10;
            pen(leaf,{{u+i*2,v},{u+i*3,(e+v)/2},{a,e}},2);
            b(a-1,e-8,3,9,light0);
            if(i&1)seg(a,e+13,a+8,e+3,leaf);
        }
    }
    void airship(int u,int v,int scale,C deep,C middle,C high){
        Scrawl f{r,u,v,scale,1};
        f.fill(deep,{{-31,-5},{-17,-1},{12,-1},{32,-8},{26,2},{9,7},{-15,7},{-24,3}});
        for(int i=-15;i<=19;i+=7){f.b(i,1,4,2,middle);f.p(i+1,1,high);}
        f.b(-8,-54,2,54,deep);f.b(12,-38,1,37,deep);
        f.fill(middle,{{-10,-51},{-22,-38},{-29,-17},{-25,-10},{-10,-6},{-13,-27}});
        f.fill(middle,{{-4,-46},{3,-39},{10,-27},{8,-12},{-2,-15}});
        f.fill(middle,{{14,-35},{26,-25},{30,-13},{16,-10}});
        f.seg(-26,-6,-7,-54,deep);f.seg(-6,-51,13,-35,deep);f.seg(-6,-6,12,-36,deep);
        f.seg(13,-35,30,-7,deep);f.seg(-7,-52,5,-49,high);
        f.seg(5,-49,13,-50,high);f.seg(-30,-6,30,-8,deep);
        f.b(20,-8,4,3,high);f.gleam(21,-8,8,high,.22f);
    }
    void skyScape(int horizon){
        constexpr C skies[]={0x302346,0,0x192f50,0,0,0x272449,0x27344a,0,0,0x251832,0x3f395f,0};
        constexpr C waters[]={0xf88850,0,0xa1bf9b,0,0,0xffb258,0xffcd91,0,0,0xda4737,0xffb184,0};
        C high=soul?0x0d1531:skies[k],low=soul?mix(0x408eac,lamp,.23f):waters[k];
        Waterline sky(r,t,cx/2);
        int h=horizon/2,sun=k==10?154:335;
        sky.sky(high,low,h,sun,!soul,k==6&&!soul);
        if(k==6){
            // Only a drowned tower survives in the waking harbour.
            sky.tower(370-cx/14,h+5,18,120,0x454058,0x96636c,0xffc967,!soul);
            sky.tower(313-cx/14,h+14,23,94,0x393654,0x734862,0xffed91,false);
        }
        if(soul){
            for(int i=0;i<4;i++){
                int u=(390+i*323-cx/4+int(t*6)+32768)%1240-138;
                int v=horizon-165-52*(i%3)+int(7*std::sin(t+i));
                airship(u,v,i==1?2:1,0x24466d,0x427a99,0x93f6db);
            }
        }else if(k==0||k==5){
            airship(401-cx/6,horizon-11,2,0x512d48,0x98514d,amber);
            sky.gulls(215-cx/29,h-108,0x483446);
        }
        if(k==9){
            for(int i=0;i<9;i++){
                int u=157*i-cx/5-40;
                int high0=93+hash(i,82)%175;
                C color=soul?0x214670:0x4d2334;
                int chimney=horizon-high0;
                fill(color,{{u-39,horizon},{u-22,horizon-112},{u-14,chimney},{u+12,chimney},
                            {u+16,horizon-90},{u+46,horizon}});
                for(int j=0;j<4;j++)b(u-19,chimney+7*j,37,4,color);
                for(int l=0;l<28;l++){
                    int dist=(int(t*32)+l*4)%110;
                    int a=u+dist/4+int(std::sin(i+dist*.06f)*dist*.12f);
                    int v=chimney-dist;
                    oval(a,v,10+dist/6,4+dist/10,mix(color,high,dist*.0065f));
                    if(l%3==0)b(a-10,v+5,9,1,mix(color,lamp,.28f));
                }
                if(!soul)gleam(u,chimney+5,63,0xff6230,.66f);
                b(u-11,chimney,23,2,lamp);
            }
        }
        if(k==2||k==10){
            for(int l=0;l<2;l++)for(int i=0;i<22;i++){
                int u=i*78-71-(cx/(6-2*l))%730;
                int v=horizon+25-std::abs(int(36*std::sin(i*.4f+l*4)));
                C shadow=mix(high,low,.39f-l*.19f);
                int h0=44+int(hash(i,l)%91);
                if(k==2){
                    seg(u-9,v,u,v-h0,shadow,10);
                    for(int j=0;j<4;j++){
                        float a=j*1.5707963f+t*.6f+i;
                        int dx=int(32*std::cos(a)),dy=int(32*std::sin(a));
                        seg(u,v-h0,u+dx,v-h0+dy,shadow,2);
                        seg(u+dx/3,v-h0+dy/3,u+dx,v-h0+dy,shadow,6);
                    }
                }else{
                    seg(u,v+50,u,v-h0,shadow,6);
                    for(int j=0;j<9;j++){
                        int n=int(hash(i,j)%58)-29;
                        oval(u+n,v-h0+int(hash(j,i)%33),28,20,shadow);
                    }
                }
            }
        }
        sky.water(h,mix(high,low,.36f),mix(high,Ink,.44f),sun-cx/24,soul?0xc1fff0:0xffffbb);
        r.blend(0,0,960,540,0x0c1731,soul?.11f:k==9?.12f:.24f);
        for(int i=0;i<10;i++){
            int u=(113*i+1190-int(cx*.38f))%1190-48;
            if(k==5)distantReeds(u,horizon+60,122,0x403542,0x84533e);
            if(k==0||k==5){
                int y0=horizon+7+int(hash(i,3)%60);
                seg(u,y0,u,y0-39,iron,4);b(u-3,y0-39,7,4,plaster);
                b(u-2,y0-40,5,1,gleamEdge);
                rope(u,y0-25,u+112,horizon-16,29,mix(iron,roof,.22f));
            }
        }
        sky.seeds(42,!soul);
    }
    void hollow(int waterY){
        C cavern=soul?0x0b1126:0x141323;
        C foggy=soul?0x327791:mix(0x1e1935,tow::place(k).light,k==3?.43f:.32f);
        int high=waterY-171;
        for(int j=0;j<540;j+=2){
            float z0=std::max(0.f,1-std::abs(j-high)*.0036f);
            b(0,j,960,2,mix(cavern,foggy,z0*z0));
        }
        // Split shafts of light at the mouth of each vertical fissure.
        for(int i=0;i<6;i++){
            int u=331*i+121-int(cx*.13f)-136;
            if(!on(u,174))continue;
            gleam(u-60,high-30,148,lamp,.22f);
            for(int q=0;q<3;q++){
                int e=u+q*17;
                for(int y0=0;y0<waterY;y0+=3)
                    r.blend(e-y0/3,y0,(q==0?6:2)+(q==0?y0/8:y0/28),3,lamp,.072f*(1.f-float(y0)/waterY));
            }
        }
        for(int l=0;l<3;l++){
            int pan=cx/(9-l*3),px=59+53*l;
            for(int j=-1;j<27;j++){
                int n=j+pan/px;
                unsigned code=hash(n,k*3+l);
                int u=j*px-pan%px;
                if(!on(u,190))continue;
                int w=px/3+int(code%29),deep=high-65+int(code%176)+l*29;
                int cut=deep-(l==0?21:64+l*21)-int(hash(l,n)%74);
                C color=mix(foggy,cavern,.45f+.22f*l),edge=mix(color,lamp,.08f);
                for(int d0:{-1,1}){
                    int v=d0<0?cut:deep;
                    int h=d0<0?-v-40:630-v;
                    if(d0>0&&v>540)continue;
                    int bias=int(code%33)-16;
                    fill(color,{{u-w,v+h},{u-2*w/3,v+h/3},{u-8,v+11*d0},{u,v},{u+12,v+16*d0},
                                {u+w/2,v+h/2},{u+w+bias,v+h}});
                    fill(edge,{{u-3,v+6*d0},{u,v},{u+10,v+d0*11},{u+w/2,v+h/2},{u+10,v+h/3}});
                    for(int p0=-3;p0<=3;p0++){
                        int dx=u+p0*w/4,drop=int(hash(p0,n)%51)+std::abs(p0)*7;
                        fill(mix(color,cavern,.25f),{{dx-6,v+h},{dx,v+d0*drop},{dx+14,v+h}});
                    }
                }
                if((n%4==1&&l==1)||(n%3==0&&k==8)){
                    int radius=11+int(code%15);
                    b(u-radius,0,radius*2,540,color);
                    b(u-radius,0,4,540,edge);b(u+6,0,3,540,edge);
                    for(int j0=0;j0<13;j0++){
                        b(u-radius-4,j0*44+9,radius*2+9,8,color);
                        b(u-radius-4,j0*44+10,radius*2+9,2,edge);
                    }
                }
            }
        }
        int v=waterY-145;
        for(int j=0;j<14;j++){
            int u=j*117-cx/4%117-33;
            C c=mix(cavern,foggy,.28f);
            if(k==1||k==8||k==11){
                b(u-5,v+20,121,9,c);
                b(u-4,v+16,120,3,c);
                for(int l=0;l<8;l++)b(u+14*l,v+11,2,12,c);
                seg(u,v,u+69,v+20,c,2);
                if(j%2==0){
                    b(u-20,v-71,35,105,c);
                    fill(c,{{u-26,v-70},{u-8,v-121},{u+19,v-71}});
                    for(int a=-1;a<=1;a++)for(int row=0;row<4;row++)
                        b(u+a*9-5,v-57+12*row,3,7,mix(c,lamp,.2f+.43f*(hash(a+row,j)%2)));
                }
                b(u,v+23,14,205,c);
                for(int i=0;i<38;i++){
                    b(u+i+14,v+24,1,40-int(std::sqrt(40.f*40.f-(i-39.f)*(i-39.f))),c);
                    b(u+116-i,v+24,1,40-int(std::sqrt(40.f*40.f-(i-39.f)*(i-39.f))),c);
                }
            }else if(k==4){
                for(int a=0;a<2;a++){
                    int f=u-27*a;
                    pen(c,{{f+36,v+178},{f+9,v+135},{f-11,v+46},{f+1,v+14},{f+21,v-8}},
                        7-a*3);
                }
            }else if(k==7){
                seg(u-60,0,u+40,540,c,3);seg(u-61,0,u+39,540,trim);
                int y0=(u+int(t*14)+1344)%510;
                b(u-73+y0*10/54,y0,29,19,c);b(u-71+y0*10/54,y0+2,20,3,mix(c,lamp,.5f));
            }
        }
        Waterline h(r,t,cx/4);
        h.water(waterY/2,foggy,cavern,266,lamp,.54f);
        h.seeds(124,!soul);
    }
