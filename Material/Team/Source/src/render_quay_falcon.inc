    // Instead of a bell, the old barracks keep the hinges of the drawbridge
    // under two great metal wings. The spectre can still beat them.
    void aerie(int u,int v){
        int e=v-56;
        C light0=soul?lamp:0xd29567;
        if(!soul){
            for(int j=0;j<4;j++){
                int ny=v-17*j;
                int w=65-j*6;
                b(u-w,ny-18,2*w+1,20,iron);
                b(u-w+4,ny-16,2*w-7,17,j%2==0?0x402035:0x472635);
                for(int x0=-w+6;x0<w;x0+=8)b(u+x0,ny-14,2,13,dust);
                band(u,ny-3,w+4,trim);
            }
            for(int j=-2;j<=2;j++){
                int h=(3-std::abs(j))*17;
                int a=u+j*23;int top0=e-h-26;
                wall(a,e+7,11,h+12,j+6,true);
                glass(a,e-2,4,h-8,j!=0);
                band(a,top0+23,14,gleamEdge);
                tiles(a,top0+20,15,47,0x462637);
                seg(a,top0-24,a,top0-42,iron,3);
                int s=j<=0?-1:1;
                if(j%2==0)pennant(a,top0-40,s,0xb13448,43,true);
            }
        }
        for(int s:{-1,1}){
            int flex=soul?int(16+18*std::sin(2*t)):0;
            int h0=e+22;
            // Individual overlapping flights sweep from the beak out.
            for(int j=0;j<7;j++){
                int a=u+s*(12+j*5);
                int tip=u+s*(43+j*8);
                int ny=h0+25-j*12-(7+j)*flex/10;
                C feather=soul?mix(0x266886,0x88e4e3,.115f*j):mix(0x552536,0xf9b46b,.092f*j);
                fill(iron,{{u,h0+9},{a,h0+6-j*4},{tip,ny-10},{tip-s*9,ny+5},{a,h0+15-j*3}});
                fill(feather,{{a,h0+8-j*4},{tip-s*3,ny-6},{tip-s*11,ny+4},{a,h0+13-j*3}});
                pen(light0,{{a,h0+8-j*4},{tip-s*3,ny-6},{tip-s*11,ny+5}});
                if(soul&&j%2==1)thread(tip,ny,24+j*5,glassBlue,j);
            }
            diamond(r,u+s*31,h0-6,15,iron);
            diamond(r,u+s*31,h0-6,13,trim);
            diamond(r,u+s*31,h0-6,11,dust);
            pin(u+s*31,h0-6,6,true);
            if(!soul){
                int a=u+s*53;
                plank(a,v-2,a,e+2,4);
                rope(a,e+10,u+s*87,e-21,18,dust,3);
                pennons(a,v+8,s,0x982c41,68,s+2);
            }
        }
        int m=e+6;
        fill(iron,{{u-26,m-11},{u+4,m-28},{u+34,m-2},{u+33,m+25},{u+20,m+17},{u+14,m+31},{u-19,m+51},{u-14,m+28},{u-30,m+37}});
        fill(soul?glassBlue:0x97674c,{{u-22,m-11},{u+3,m-25},{u+22,m-7},{u+5,m+22},{u-15,m+45},{u-7,m+16},{u-26,m+31}});
        pen(light0,{{u-24,m-11},{u+2,m-26},{u+24,m-6}},2);
        pen(iron,{{u-11,m-4},{u+7,m+6},{u+23,m-5}},8);
        pen(light0,{{u-11,m-8},{u+9,m+1},{u+26,m-7}},2);
        oval(u+6,m+5,6,5,iron);oval(u+7,m+5,3,3,lamp);p(u+8,m+4,pale);
        fill(light0,{{u+21,m-1},{u+31,m+3},{u+30,m+20},{u+27,m+12},{u+12,m+13}});
        if(soul){
            gleam(u,e,62,lamp,.16f);
            int a=u+int(std::sin(t*1.7f)*12);
            for(int j=0;j<9;j++){
                int y0=v+7+31*j;
                int nx=a+int(24*std::sin(t*1.7f+j*1.3f));
                pen(0x3b7897,{{nx-13,y0},{nx+1,y0-6},{nx+7,y0-18}},4);
                seg(nx-19,y0+7,nx+9,y0-18,lamp);
            }
        }else{
            for(int n=1;n<=2;n++){
                int ny=v+96*n;
                int dx=n==1?12:-8;
                int a=u+dx;
                int dist=int(13*std::sin(n-t*.83f));
                seg(a-29,ny-85,a+33,ny-85,dust,4);
                for(int s:{-1,1})seg(a+21*s,ny-85,a+17*s+dist,ny-42,dust,2);
                int c=a+dist;
                fill(iron,{{c-21,ny-42},{c+21,ny-42},{c+15,ny-18},{c,ny-7},{c-15,ny-18}});
                fill(roof,{{c-18,ny-39},{c+18,ny-39},{c+12,ny-20},{c,ny-10},{c-12,ny-20}});
                pen(gleamEdge,{{c-13,ny-32},{c,ny-23},{c+13,ny-32}},3);
                pin(c,ny-29,3,false);
            }
        }
    }
