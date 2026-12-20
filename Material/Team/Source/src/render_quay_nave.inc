    // The archive was a pilot school. Its plotting arm swings towards
    // an elevated star in the other layer. The arm is a prop, never ground.
    void planet(int u,int v){
        int m=v-43;
        if(!soul){
            C brass=0x977346;
            int a=u-4,l=m+3;
            rim(a,l,64,61,iron,5,0,30,61);
            rim(a,l,64,61,brass,3,0,30,61);
            rim(a,l-1,64,61,0xe3c18d,1,0,30,61);
            for(int j=0;j<14;j++){
                float phi=(32+j*2)*.09817477f;
                int dx=int(std::cos(phi)*64),dy=int(std::sin(phi)*61);
                seg(a+dx,l+dy,a+dx*9/8,l+dy*9/8,brass,2);
                if(j%3==0)star(a+dx,l+dy,2,amber);
            }
            int ny=m-17+int(16*std::sin(t*.25f));
            seg(u+14,m-2,u+80,ny-28,iron,14);
            seg(u+13,m-3,u+80,ny-29,brass,11);
            seg(u+14,m-4,u+80,ny-30,gleamEdge,2);
            for(int j:{0,1,6}){
                int x0=u+81-8*j,y0=ny-29+(m-ny+26)*j/8;
                seg(x0-5,y0-9,x0+5,y0+9,iron,6);
                seg(x0-5,y0-9,x0+5,y0+9,trim,4);
            }
            rim(u+84,ny-30,5,10,glassBlue,2,-3);pin(u+86,ny-32,4,true);
            wheel(u-5,m+31,22,.1f*t,trim,14);pin(u-5,m+31,6,false);
        }else{
            for(int j=0;j<5;j++){
                int a=u+9-23*j%61;
                int top0=v+15+43*j;
                int nx=a+int(27*std::sin(t*.6f+j*3.1f));
                rim(nx,top0,23,8,glassBlue,1,7);
                rim(nx,top0,12,22,trim,1,-7);
                pin(nx,top0,4,true);
            }
        }
    }
    void campanile(int u,int v,bool west){
        if(!soul){
            int h=west?83:45;
            int l=u+(west?-8:8);
            wall(l,v,31,h,43,true);
            for(int j=-1;j<=1;j++)glass(l+19*j,v-9,6,h-20,j==0,true);
            band(l,v-h,35,gleamEdge);
            tiles(l,v-h,31,west?68:41,0x692736);
            for(int j:{-1,1}){
                int nx=u+j*(west?44:47);
                int tip=v-42;
                wall(nx,v+6,11,46,j+3,true);band(nx,tip,15,trim);
                glass(nx,v-7,4,22,j==1);
                tiles(nx,tip,13,j==1?30:57,0x334865);
                if(west==bool(j>0))light(nx+10*j,tip+7,20,true,3);
                band(nx,v,14,gleamEdge);
            }
            band(u,v,west?59:65,trim);
            for(int s:{-1,1}){
                int nx=u+s*(west?49:56);
                int bottom=grade(nx);
                pen(iron,{{nx,v+12},{nx+5*s,bottom-89},{nx+s*20,bottom}},7);
                pen(dust,{{nx,v+12},{nx+5*s,bottom-89},{nx+s*20,bottom}},4);
                for(int j=0;j<3;j++)band(nx+s*j*2,v+j*96+6,9,trim);
                if(s<0)light(nx+6,v+109,31,true);
            }
        }else{
            for(int n=-2;n<3;n++){
                int a=u+21*n,high=27+(2-std::abs(n))*22;
                int ny=v-high+int(6*std::cos(t*1.7f+float(n)));
                seg(a,v,a,ny,glassBlue);
                // The echo of the bells opens like the seedpods in the vault.
                int lean=int((west?-1:1)*std::sin(t*1.7f+n)*12);
                int nx=a+lean;
                pen(0x3585a2,{{a,ny+11},{nx-8,ny-3},{nx,ny-29},{nx+9,ny-3},{a,ny+12}},5);
                pen(lamp,{{a,ny+11},{nx-8,ny-3},{nx,ny-29},{nx+9,ny-3},{a,ny+12}});
                pin(nx,ny-8,3,true);star(nx,ny-33,2,amber);
            }
        }
    }
    void windowShip(int u,int v){
        // A lit processional mosaic. One panel for the black wave, a
        // second for the skiff. In the Veil all 27 lamps cross the water.
        for(int pass=0;pass<2;pass++){
            int m=v+45+96*pass;
            C lead=soul?0x466a8d:0x794552;
            oval(u,m,44,43,iron);rim(u,m,41,41,lead,3);rim(u,m,38,38,gleamEdge);
            int w=35;
            for(int j=-w;j<=w;j++){
                int range=int(std::sqrt(float(w*w-j*j)));
                int h=m+j;
                for(int i=-range;i<=range;i++){
                    int bank=int(3*std::sin(i*.15f+pass));
                    int idx=j<bank+2?(i<4?0:1):(j<bank+15?2:3);
                    constexpr C day[]={0x9b3a55,0xde7c46,0x387c8c,0x224577};
                    constexpr C veil[]={0x254574,0x357893,0x2a7887,0x4aa9bc};
                    C tint=soul?veil[idx]:day[idx];
                    if((i+3*j+155)%14==0||(i*3-2*j+288)%23==0)tint=iron;
                    p(u+i,h,mix(iron,tint,.9f-(i*i+j*j)*.00023f));
                }
            }
            for(int s:{-1,1}){
                for(int j=0;j<4;j++){
                    int e=m-34+j*20;
                    int nx=u+s*(37+int(std::sqrt(50.f*std::min(j,3-j))));
                    diamond(r,nx,e,5,iron);diamond(r,nx,e,3,trim);
                }
                rim(u+5*s,m+18,19,8,iron,2,s*6,30,54);
                rim(u+3*s,m+20,19,8,soul?lamp:0x7dd8ca,1,s*6,30,54);
            }
            if(!pass){
                oval(u-11,m-12,13,13,iron);
                oval(u-11,m-12,11,11,soul?0x59e9da:0xe88947);
                oval(u-7,m-15,9,9,lead);
                star(u+12,m-16,6,amber);
                pen(iron,{{u-31,m+7},{u-24,m+9},{u-3,m+7},{u+13,m-4},{u+26,m+9}},5);
                pen(soul?lamp:amber,{{u-31,m+6},{u-24,m+8},{u-3,m+6},{u+13,m-5},{u+26,m+8}});
            }else{
                pen(iron,{{u-25,m-1},{u-14,m+10},{u+16,m+10},{u+25,m-1}},6);
                seg(u-25,m-2,u+25,m-2,amber,2);seg(u,m,u,m-28,iron,3);
                fill(soul?lamp:0xffba66,{{u-4,m-25},{u-4,m-6},{u-20,m-7}});
                fill(amber,{{u+3,m-26},{u+3,m-7},{u+18,m-9}});
            }
            if(soul)for(int j=0;j<(pass?14:13);j++){
                float a=j*.435f+.21f*t;
                int nx=u+int(30*std::cos(a)),e=m+int(30*std::sin(a));
                oval(nx,e,2,2,iron);p(nx,e-1,pale);p(nx,e,amber);p(nx,e+1,lamp);
            }
            gleam(u,m,54,soul?lamp:0xe36236,.17f);
        }
    }
