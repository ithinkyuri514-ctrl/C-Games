    // The old shipwrights' dial has two paddles. Below the high-water
    // mark they only point to the hour. Across the seam they become the
    // oars of the small boat Tang couldn't bring home.
    void railFish(int u,int v,int dir,int scale,C brass,C shine){
        Scrawl f{r,u,v,scale,dir};
        f.fill(iron,{{-26,-11},{-11,-5},{-3,-8},{11,-8},{23,0},{14,7},{1,10},{-12,5},{-27,12},{-21,0}});
        f.fill(brass,{{-23,-8},{-10,-3},{-1,-7},{12,-6},{21,0},{11,6},{0,7},{-10,3},{-24,10},{-18,0}});
        f.pen(shine,{{-22,-8},{-11,-3},{-1,-7},{11,-6},{20,0}});
        f.pen(dust,{{10,-6},{6,0},{9,6}},2);
        f.pen(shine,{{5,-5},{2,0},{5,5}});
        f.pen(shine,{{-3,-6},{-12,-13},{4,-8}});
        f.pen(shine,{{-3,6},{-9,11},{4,6}});
        f.oval(13,-2,3,3,iron);f.p(13,-3,pale);
        for(int j=0;j<3;j++)f.pen(dust,{{-2-4*j,-2},{-4-4*j,0},{-2-4*j,3}});
        f.seg(13,3,20,1,iron);
    }
    void tideClock(int u,int v){
        int ny=v-56;
        if(!soul){
            for(int s:{-1,1}){
                int a=u+s*54;
                b(a-7,ny-6,15,62,iron);b(a-5,ny-6,9,62,plaster);
                for(int j=-4;j<=2;j+=3)b(a+j,ny+4,1,40,trim);
                glass(a,ny+34,3,24,s<0);
                for(int j=0;j<3;j++)band(a,ny+40+4*j,8+j,j==0?gleamEdge:trim);
                tiles(a,ny,13,36,0x213e52);light(a+s*10,ny+14,24,true,3);
                seg(a,ny-35,a,ny-49,dust,2);pennant(a,ny-49,s,roof,32);
                plank(u+s*43,v,u+s*63,v-14,5);
            }
            b(u-46,ny,92,57,iron);b(u-44,ny,88,54,0x253449);
            for(int j=0;j<5;j++)band(u,v-j*4,48+j,j%3?trim:gleamEdge);
            for(int j=0;j<4;j++)rim(u,ny,54-j*4,52-j*4,j%2?trim:iron,6,0,32,64);
            for(int j=-3;j<=3;j++){
                int nx=u+12*j;
                int tip=ny-65+j*j*3;
                seg(nx,ny-35,nx,tip,dust,3);stud(nx,tip,j==0?4:2,gleamEdge);
            }
            railFish(u,ny-65,1,1,trim,amber);
            oval(u,ny,44,44,iron);rim(u,ny,43,43,trim,3);
            rim(u,ny,40,40,gleamEdge);rim(u,ny,32,32,trim,2);
            for(int j=0;j<48;j++){
                float phi=.13089969f*j,c=std::cos(phi),s=std::sin(phi);
                int inner=(j%4)?36:31;
                seg(u+int(c*38),ny+int(s*38),u+int(c*inner),ny+int(s*inner),
                    j%4?dust:amber,(j%4)?1:2);
            }
            for(int j=0;j<2;j++){
                float turn=(j?3.72f:4.99f)+.28f*std::sin(t*.38f+j);
                int dx=int(std::cos(turn)*(j?25:34)),dy=int(std::sin(turn)*(j?25:34));
                seg(u-dx/4,ny-dy/4,u+dx,ny+dy,trim,3);
                seg(u-dx/4,ny-dy/4-1,u+dx,ny+dy-1,pale);
                diamond(r,u+dx,ny+dy,3,lamp);
            }
            rim(u,ny-4,24,24,dust,3,0,4,28);
            pin(u,ny,5,true);star(u,ny,3,pale);
            for(int j=-1;j<2;j++)pin(u+12*j,v-12,3,j!=0||open);
            // The line shaft is driven by the pendulum in the bay below.
            int bob=u+int(29*std::cos(2.3f*t));
            for(int j:{-17,17})duct(u+j,v+7,24,4,dust);
            seg(u,v+21,bob,v+74,iron,6);seg(u,v+21,bob,v+74,trim,3);
            oval(bob,v+72,11,13,iron);rim(bob,v+72,8,10,trim,3);
            diamond(r,bob,v+72,5,gleamEdge);
            wheel(u,v+19,18,t*.23f,dust,8);pin(u,v+19,3,true);
            for(int s:{-1,1})wheel(u+33*s,v+38,17,-t*.23f,dust,8);
        }else{
            int y0=v-45;
            rim(u,y0,57,57,dust,2,0,3,27);
            rim(u,y0,57,57,glassBlue,2,0,30,58);
            for(int j=0;j<26;j++){
                float phi=.24166097f*j+t*.16f;
                int x0=u+int(std::cos(phi)*63),y1=y0+int(std::sin(phi)*63);
                if(j%5==0)star(x0,y1,2,amber);else p(x0,y1,lamp);
            }
            int ny0=y0+21+int(3*std::sin(t*2));
            for(int s:{-1,1}){
                int dx=int(42*std::cos(t*.87f+s*.3f));
                int a=u+s*dx;
                seg(u-s*5,ny0-11,a,ny0+13,glassBlue,2);
                seg(a-5*s,ny0+10,a,ny0+14,lamp,3);
                rim(u+s*14,ny0+12,38,7,glassBlue,1,0,1,31);
            }
            fill(iron,{{u-41,ny0-6},{u+43,ny0-6},{u+27,ny0+11},{u-24,ny0+9}});
            pen(0x3b86a9,{{u-40,ny0-6},{u-24,ny0+7},{u+24,ny0+8},{u+42,ny0-7}},6);
            pen(amber,{{u-44,ny0-11},{u-24,ny0-3},{u+20,ny0-3},{u+43,ny0-11}},2);
            seg(u-3,ny0-4,u-3,ny0-69,glassBlue,3);
            int x0=u+32+int(4*std::sin(t*.83f));
            fill(0x29617b,{{u,ny0-61},{x0,ny0-31},{x0-4,ny0-14},{u,ny0-16}});
            pen(0xa0e9da,{{u,ny0-61},{x0,ny0-31},{x0-4,ny0-14},{u,ny0-16}});
            fill(glassBlue,{{u-8,ny0-53},{u-35,ny0-19},{u-10,ny0-14}});
            seg(u-8,ny0-53,u-36,ny0-19,lamp);
            light(u+31,ny0-5,13,true);
            for(int j=0;j<3;j++){
                int e=v+31+j*47;
                int nx=u+int(std::cos(t*.75f+j)*26);
                railFish(nx,e,-1,1,glassBlue,amber);gleam(nx,e,39,lamp,.17f);
            }
        }
    }
