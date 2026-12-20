    void regent(int a,int u,int v){
        int i=arc::Crown;
        if(!soul){
            // Layers of interlocking bronze links lead into the empty
            // helm. The sword arm forms a tunnel above the street.
            for(int j=0;j<12;j++){
                int nx=a+6+j*11,e=walk(i,nx)+11;
                rim(nx,e,11,j%2?10:5,iron,6,-8);
                rim(nx,e,11,j%2?10:5,j%2?trim:dust,4,-8);
                rim(nx,e-1,11,j%2?9:4,gleamEdge,1,-8,34,60);
            }
        }else{
            for(int j=0;j<6;j++){
                int nx=a+11+j*21,e=walk(i,nx);
                int slip0=int(4*std::sin(2*t+j));
                pen(0x336994,{{nx,e},{nx+4,e+15},{nx-12,e+21+slip0},{nx-15,e-6}},3);
                pen(lamp,{{nx-15,e+6},{nx-12,e+21+slip0},{nx+3,e+15}});
                star(nx,e+14,2,lamp);
            }
        }
        int y0=gy(17);
        // In the other world time has eaten away everything except the
        // eyes, gilt filigree and the vacant space where the voice was.
        for(int s:{-1,1}){
            int nx=u+s*49;
            int bottom=grade(nx);
            if(!soul){
                wall(nx,bottom,12,bottom-y0+4,51+s,true);
                for(int j=0;j<4;j++)band(nx,y0+5+j*23,15,trim);
                pennons(nx,y0+18,s,roof,70,7+s);
            }
            int l=s*(61+(soul?int(std::sin(t*1.54f)*6):0));
            pen(iron,{{nx,y0+31},{u+l,y0-42},{u+s*27,y0-87}},11);
            pen(soul?glassBlue:dust,{{nx,y0+31},{u+l,y0-42},{u+s*27,y0-87}},7);
            for(int j=0;j<6;j++){
                int e=y0-72+j*16;
                int a0=u+s*(44+std::min(11,j*4));
                pen(dust,{{a0,e+12},{a0+14*s,e},{a0+s*17,e-13}},6);
                pen(gleamEdge,{{a0,e+12},{a0+14*s,e},{a0+s*17,e-13}});
            }
        }
        C mask=soul?0x141932:0x3b3043,bronze=soul?0x258ca2:0x896245;
        if(!soul){
            fill(iron,{{u-49,y0-4},{u-53,y0-62},{u-37,y0-101},{u,y0-110},{u+42,y0-98},{u+54,y0-65},{u+48,y0+12},{u,y0+64}});
            fill(mask,{{u-42,y0},{u-46,y0-61},{u-33,y0-93},{u,y0-102},{u+37,y0-89},{u+45,y0-60},{u+39,y0+11},{u,y0+54}});
            for(int j=-3;j<=3;j++){
                int nx=u+j*8;
                seg(nx,y0+6-std::abs(j)*3,nx,y0+47-std::abs(j)*9,iron,5);
                seg(nx-2,y0+7-std::abs(j)*3,nx-2,y0+47-std::abs(j)*9,trim);
            }
        }
        for(int s:{-1,1}){
            int e=y0-33+(soul?-5:2);
            pen(iron,{{u,e+12},{u+35*s,e-5},{u+43*s,e-17}},16);
            pen(bronze,{{u,e+12},{u+35*s,e-5},{u+43*s,e-17}},8);
            pen(gleamEdge,{{u,e+9},{u+34*s,e-8},{u+41*s,e-17}},2);
            int eye=u+23*s;
            seg(u+7*s,e+18,u+36*s,e+4,iron,9);
            seg(u+14*s,e+14,u+32*s,e+6,soul?lamp:0xc1534c,3);
            gleam(eye,e+10,19,soul?lamp:0xec5244,.42f);
        }
        if(!soul)pen(dust,{{u,y0-65},{u,y0-22},{u-4,y0+11},{u+3,y0+8}},8);
        diamond(r,u,y0-38,12,iron);diamond(r,u,y0-38,9,bronze);
        diamond(r,u,y0-38,5,soul?lamp:0x963547);p(u,y0-41,pale);
        int fork=soul?v-47:y0-79;
        for(int j=-2;j<=2;j++){
            int nx=u+20*j,top0=fork-37-std::abs(j)*3+(soul?int(8*std::sin(t*2+j)):0);
            fill(iron,{{nx-15,fork+7},{nx+j*9,top0},{nx+14,fork+7}});
            fill(bronze,{{nx-11,fork+6},{nx+j*9,top0+6},{nx+10,fork+6}});
            seg(nx-11,fork,nx+j*9,top0+2,gleamEdge);
            pin(nx+j*9,top0+3,3,true);diamond(r,nx,fork-7,4,lamp);
        }
        for(int j=0;j<3;j++)band(u,fork+3+j*5,46+j,gleamEdge);
    }
