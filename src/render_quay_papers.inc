    void pages(int a,int end,int u,int v){
        int i=arc::Folio;
        if(!soul){
            for(int s:{-1,1}){
                int col=u+s*79;
                int y0=walk(i,col);
                wall(col,gy(22),11,gy(22)-y0,94+s,true);
                band(col,y0+32,15,trim);
                glass(col,gy(22)-12,5,std::max(12,gy(22)-y0-45),true);
                tiles(col,y0-25,18,27,glassBlue,true);
                wall(col,y0,13,25,61+s,true);
                pin(col,y0-12,5,true);
                plank(col,y0+32,col-36*s,walk(i,col-36*s),5);
                plank(col,y0+32,col+31*s,walk(i,col+31*s),5);
            }
            handline(i,a,end,28,26,true);
            cable(i,a,end,10,dust,9);
            cable(i,a,end,13,glassBlue,2);
            for(int m=-2;m<=2;m++){
                int nx=u+m*24;
                light(nx,walk(i,nx)+15,m%2?24:14,true);
            }
            // A reading cage under the suspended bridge carries the
            // actual handwheel, not a second decorative valve.
            plank(u-49,v+5,u-25,gy(22),5);
            plank(u+49,v+12,u+25,gy(22),5);
        }else{
            // Each step here is a loose bifolium. Its inner fold is fixed
            // to the walk while the outer corner lifts with the air.
            for(int j=0;j<13;j++){
                int a0=a+20*j,e=walk(i,a0);
                int a1=std::min(a0+20,end),e1=walk(i,a1);
                int lift=14+int(5*std::sin(j+t*2.6f));
                fill(j%2?0x447498:0x517d95,{{a0,e},{a1,e1},{a1+4,e1+lift},{a0+6,e+lift+4}});
                for(int q=0;q<3;q++)seg(a0+6,e+7+q*4,a1,e1+6+q*4,dust);
                seg(a1,e1,a1+4,e1+lift,0x7caeca);
                if(j%3==1)star(a0+5,e+lift+2,2,lamp);
            }
            books(u,v+3,14);
            for(int n=0;n<5;n++){
                int nx=a+32+int(hash(n,13)%190),e=walk(i,nx);
                seg(nx,e,nx-8,gy(22),0x285277);
                light(nx,e+17,20,true,3);
            }
        }
    }
    void rosette(int a,int end,int u,int v){
        int i=arc::Choir;
        if(!soul){
            // The older vaulted lead skin gives the cathedral a high,
            // asymmetric silhouette over the newer central gable.
            C plum=0x572c42,oxide=0x754346;
            for(int nx=a;nx<=end;nx++){
                int height0=walk(i,nx),h=std::abs(nx-u);
                int base=gy(10);
                for(int j=height0;j<base;j++){
                    int delta=j-height0;
                    float shade=.22f+.13f*std::cos((nx-u)*.044f)+.18f*(j-height0)/std::max(1,base-height0);
                    C c=mix(h%32<3?oxide:plum,iron,shade);
                    if(delta%6==3)c=iron;
                    if(delta%6==4)c=mix(c,trim,.17f);
                    if((h+(delta/6%2)*6)%12==0)c=ash;
                    if(j-base>-9)c=iron;
                    p(nx,j,c);
                }
            }
            for(int j=-4;j<=4;j++){
                int nx=u+j*37,h=walk(i,nx),high=gy(10)-h;
                if(high>42){
                    duct(nx,h,high,4,dust);
                    if(high>60)glass(nx+16,h+high-19,6,high-43,true,true);
                    int e=h-13-(4-std::abs(j))*6;
                    plank(nx,h+3,nx,e,4);
                    pin(nx,e-2,2,true);
                    seg(nx-6,e+6,nx+6,e+6,trim,2);
                }
            }
            cable(i,a,end,14,trim,4);cable(i,a,end,21,gleamEdge);
            // Flanking clusters of wind pipes, one end visibly stopped.
            for(int s:{-1,1})for(int n=0;n<4;n++){
                int nx=u+s*(118+12*n),e=walk(i,nx);
                duct(nx,e-16-n*9,gy(10)-e+27+n*9,6,dust);
                oval(nx,e-17-n*9,6,3,iron);
                band(nx,e-14-n*9,7,trim);
                if(n!=3)pin(nx,e-17-n*9,2,true);
            }
            rim(u,v+56,61,54,dust,4);
            rim(u,v+56,58,51,trim,2);
        }else{
            // The bells once cast into the organ hang freely above it.
            C malachite=0x5fa2a6;
            for(int n=-5;n<=5;n++){
                int nx=u+n*31;
                int h=walk(i,nx);
                int size=10+(5-std::abs(n))*2;
                int e=h-34-size*3+int(6*std::sin(t*1.6f+.5f*n));
                int slip0=int(std::sin(t*2.3f+n)*7);
                seg(nx,h,nx+slip0,e,trim,2);
                pin(nx+slip0,e,3,true);
                int dx=nx+slip0;
                for(int j=0;j<size*2;j++){
                    int w=size/2+(j<7?j/3:0)+j*j/(size*8);
                    b(dx-w,e+3+j,2*w,1,mix(malachite,iron,.17f+.21f*std::cos(j*.38f)));
                    p(dx-w+1,e+3+j,0x95e6e5);
                }
                band(dx,e+size*2,size,lamp);
                stud(dx,e+size*2+7,4,lamp);
                int y0=e+size*2+8;
                if(n%2==0)gleam(dx,y0,33,lamp,.26f);
                if((n+5)==int(t*2)%11){
                    rim(dx,y0,size*2+2,6,lamp);
                    rim(dx,y0+7,size*2+10,8,glassBlue);
                }
            }
            for(int j=0;j<3;j++)cable(i,a,end,11+j*6,j==0?glassBlue:trim);
        }
    }
