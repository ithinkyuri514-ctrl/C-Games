    void spout(int a,int end,int u,int v){
        int i=arc::Ladle;
        if(!soul){
            // A double-wall heat pipe: no liquid in mid-air. The seams
            // brighten in sequence when the pressure hammer cycles.
            for(int s:{-1,1}){
                int nx=u+s*38;
                duct(nx,walk(i,nx)+7,grade(nx)-walk(i,nx),7,plaster);
                for(int j:{11,15,61})band(nx,walk(i,nx)+j,9,trim);
            }
            for(int nx=a;nx<=end;nx++){
                int y0=walk(i,nx);
                int x0=nx-a;
                b(nx,y0,1,30,iron);b(nx,y0+8,1,18,plaster);
                b(nx,y0+13,1,9,0x8a352d);
                float f=.5f+.5f*std::cos(-x0*.12f+t*2.5f);
                b(nx,y0+15,1,5,mix(0xd95b29,0xffcd50,f));
                p(nx,y0+20,0xf98623);
                if(x0%18<5){
                    b(nx,y0-2,1,33,mix(0x9a5747,dust,.41f));
                    if(x0%18==3)b(nx,y0,1,31,gleamEdge);
                }
            }
            for(int j=0;j<6;j++){
                int nx=a+6+20*j;
                gleam(nx,walk(i,nx)+17,19,0xff6c36,.2f);
            }
            gearFrame(u,v-33);
        }else{
            // Every extinct flame turns into a flower of cold wire.
            for(int n=-3;n<=3;n++){
                int nx=u+n*17,e=walk(i,nx),bottom=grade(nx);
                int tip=e-(n%2?48:29)+int(5*std::cos(t*1.6f+n));
                int drift=int(6*std::cos(n+t));
                pen(dust,{{nx+12,bottom},{nx-8,bottom-23},{nx,e+13},{nx+drift,tip}},4);
                pen(glassBlue,{{nx+12,bottom},{nx-8,bottom-23},{nx,e+13},{nx+drift,tip}});
                for(int j=0;j<6;j++){
                    float phi=t*.27f+1.047198f*j;
                    int dx=nx+drift+int(9*std::cos(phi)),dy=tip+int(10*std::sin(phi));
                    oval(dx,dy,5,6,glassBlue);seg(dx,dy,nx+drift,tip,lamp);
                }
                pin(nx+drift,tip,5,true);
                plank(nx,e,nx+9,e+52,3);
            }
            cable(i,a,end,15,trim,4);
        }
    }
    void gearFrame(int u,int v){
        b(u-4,v-32,9,72,iron);b(u-1,v-32,3,70,dust);
        wheel(u,v,27,t*.37f,trim,10,true);
        rim(u,v,35,35,iron,4,0,32,64);rim(u,v,36,36,trim,2,0,32,64);
        pin(u,v,6,true);
        for(int j=0;j<9;j++){
            float a=3.14159f+j*.392699f;
            stud(u+int(35*std::cos(a)),v+int(35*std::sin(a)),2,gleamEdge);
        }
    }
    void conveyor(int a,int end,int u){
        constexpr int i=arc::Mill;
        if(!soul){
            int e=gy(6);
            for(int s:{-1,1}){
                int nx=u+s*92,bottom=grade(nx);
                duct(nx,e,bottom-e,9,dust);
                duct(nx+12*s,e,bottom-e,6,trim);
                int base=walk(i,nx);
                for(int j=0;j<3;j++)plank(nx,e+6+j*65,nx+s*41,e+58+j*65,6);
                for(int j=0;j<4;j++)band(nx+4*s,e-2+j*61,17,trim);
                wheel(nx,e+18,23,s*t*.27f,trim,7);
                pin(nx,e+18,5,true);
                wheel(nx,base+48,31,-s*t*.45f,dust,9,true);
            }
            plank(a+6,e-13,end-6,e-13,7);
            plank(a+3,e+6,end-3,e+6,5);
            for(int j=0;j<10;j++)plank(a+10+j*22,e+(j%2?5:-13),a+32+j*22,e+(j%2?-13:5),3);
            int slide=int(std::sin(t*.67f)*41);
            int hookH=e+51+int(std::cos(t*2)*9);
            for(int s:{-1,1})blockAndTackle(u+slide+12*s,e+1,7,hookH);
            band(u+slide,hookH,23,gleamEdge);
            oval(u+slide,hookH+13,11,12,iron);oval(u+slide,hookH+13,8,9,dust);
            oval(u+slide,hookH+12,6,6,0x291725);b(u-8+slide,hookH+9,6,5,0x291725);
            for(int offset0:{-12,18})cable(i,a,end,offset0,dust,3);
            for(int j=0;j<10;j++){
                int nx=a+10+j*24,y0=walk(i,nx);
                seg(nx,y0-14,nx,y0+21,trim,3);
                wheel(nx,y0+13,6,-t*.6f,trim,6);
                if(j%3==2)light(nx,y0+12,23,true,3);
            }
        }else{
            // Uncast ingots become wandering, hollow shields.
            for(int j=0;j<12;j++){
                int nx=a+20*j,e=walk(i,nx),h=21+int(13*std::sin(t*1.67f+j*.4f));
                int ny=walk(i,nx+20);
                fill(mix(0x4386a0,iron,.25f*(j%3)),{{nx,e},{nx+20,ny},{nx+17,ny+h/2},{nx+5,e+h}});
                pen(0x7fd9cf,{{nx+19,ny+3},{nx+17,ny+h/2},{nx+5,e+h}});
                diamond(r,nx+11,e+9,3,mix(lamp,pale,.52f));
                if(j%2==1){
                    int y0=e-46-int(21*std::cos(t+j));
                    rim(nx,y0,18,18,glassBlue);rim(nx,y0,18,5,lamp,1,8);
                    rim(nx,y0,4,18,trim,2,0);
                    star(nx,y0,4,lamp);gleam(nx,y0,28,lamp,.3f);
                }
            }
        }
    }
    #include "render_quay_king.inc"
