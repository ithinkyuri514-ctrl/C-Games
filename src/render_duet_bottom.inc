    // The deposits at the third level predate the guilds above. A different
    // silhouette on each floor doubles as a landmark for the return shafts.
    void abyss(){
        int u=sx(k==5?30:54),v=gy(k==2?81:79+(4+k)%2);
        if(!on(u,475))return;
        int j0=sx(k==5?30:41);
        if(k==0){
            // A boat shed that collapsed before the ship could be unhooked.
            int a=j0,e=gy(78)-26;
            for(int side:{-1,1}){
                int q=a+side*69;
                plank(q,e+52,q-side*9,e-135,7);
                plank(q,e-69,a,e-126,4);
                thread(q-side*32,e-111,36,dust,side+2);
                light(q+side*10,e-108,23+side*7,true);
            }
            plank(a-93,e-125,a+98,e-125,7);
            int rise=soul?-27:8;
            for(int s:{-1,1}){
                int px=a+s*49;
                wheel(px,e-124,8,t*.24f,trim);
                seg(px,e-121,px,e+rise,trim,2);
                seg(px+2,e-110,px+2,e+rise,iron);
            }
            Shipyard boat(r,t);
            boat.skiff(a,e+rise,1,-1,soul,false);
            if(soul)gleam(a,e-32,72,0x8bc3d0,.27f);
            // Ribs of the spare hull laid out on a drying rack.
            for(int j=-3;j<=3;j++){
                int x1=u+j*21;
                int h=94-std::abs(j)*13;
                pen(iron,{{x1,v},{x1-7,v-h/2},{x1-2,v-h+4},{x1+17,v-h-9}},7);
                pen(trim,{{x1,v},{x1-7,v-h/2},{x1-2,v-h+4},{x1+17,v-h-9}},4);
                seg(x1-6,v-h/2,x1,v-h+5,gleamEdge);
            }
            plank(u-68,v-32,u+78,v-32,5,true);
            light(u-15,v-97,33,true);
        }else if(k==1){
            int rest=gy(75);
            for(int i=0;i<7;i++){
                int a=j0-106+32*i;
                int high=46+int(hash(i,8)%96);
                quartz(a,rest+45,high,-12-4*i,i%2?0x88639c:0x6560a1,soul);
            }
            wall(u,v+16,71,73,41,true);
            for(int j=-2;j<=2;j++){
                int a=u+j*28,h=75+(2-std::abs(j))*28;
                quartz(a,v-52,h-46,j*18,soul?0x9ceeee:0xb780bb,soul||open);
                glass(a,v-13,9,28,(j%2==0)==soul,true);
            }
            band(u,v-58,78,trim);
            for(int i:{-1,1})light(u+i*68,v-54,22,true);
        }else if(k==2){
            // Brass bathysphere anchored to a real cistern. Its passenger
            // compartment lights up like the eye of a fish in Spirit.
            int a=j0-65,e=gy(76)-44;
            for(int i:{-1,1}){
                int x1=a+i*49;
                duct(x1,gy(61),e-gy(61)+82,4,dust);
                wheel(x1,e-27,15,t*.47f,trim,7);
                seg(x1,e-44,a,e-47,iron,3);
                light(x1+i*11,e-31,28,true);
            }
            duct(a,gy(61),e-gy(61),6,trim);band(a,e-45,19,trim);
            oval(a,e,47,45,iron);oval(a,e,44,43,trim);
            rim(a,e,43,41,gleamEdge,2,0,35,54);
            rim(a,e,29,41,dust,4);
            band(a,e-3,46,dust);oval(a,e,28,28,iron);oval(a,e,24,24,gleamEdge);
            oval(a,e,21,21,dust);oval(a,e,20,20,soul?lamp:0x326171);
            rim(a,e,15,15,amber,2,0,36,48);pin(a+11,e+7,3,soul);
            if(soul){gleam(a,e,61,lamp,.44f);rim(a,e,17,12,glassBlue);}
            band(a,e+41,21,trim);
            wall(u,v,57,106,42,true);
            for(int j=-1;j<2;j++)glass(u+j*31,v-26,11,55,j==1||soul,true);
            rim(u,v-102,58,37,trim,4,0,32,64);wheel(u,v-108,22,-t*.31f,gleamEdge,9);
        }else if(k==3){
            // Leather bellows in pleats. Above, a circular rose window.
            for(int i=-1;i<=1;i++){
                int a=j0+i*61;
                int foot=gy(78)-14*i;
                int h=67+int(std::sin(2.24f*t+i)*21);
                for(int n=0;n<8;n++){
                    int y1=foot-h*n/8;
                    fill(n%2?dust:plaster,{{a-24,y1},{a-29,y1-h/16},{a-24,y1-h/8},{a+24,y1-h/8},{a+29,y1-h/16},{a+24,y1}});
                    seg(a-27,y1-h/16,a+27,y1-h/16,trim,2);
                }
                band(a,foot-h,32,trim);duct(a,gy(63),foot-h-gy(63),5,dust);
            }
            int a=u+8,e=v-90;
            wall(a,v+15,67,117,34,true);
            oval(a,e,69,69,iron);
            for(int i=0;i<12;i++){
                float phi=.523599f*i;
                int dx=int(42*std::cos(phi)),dy=int(42*std::sin(phi));
                C c=soul?i%2?0x60b4a1:0x5367ce:i%2?0xb53539:0xe48c42;
                oval(a+dx,e+dy,15,15,c);rim(a+dx,e+dy,12,12,amber);
                seg(a+dx/2,e+dy/2,a+dx,e+dy,iron,2);
                star(a+dx,e+dy,3,pale);
            }
            rim(a,e,62,62,trim,5);rim(a,e,66,66,gleamEdge);
            wheel(a,e,26,0,trim,12);pin(a,e,8,true);
            for(int i:{-1,1})light(a+i*68,e+8,35,true);
        }else if(k==4){
            int a=j0-71;
            duct(a-24,v-138,134,6,trim);
            duct(a-24,v-138,181,8,trim,false);
            for(int i=0;i<2;i++){
                int x1=a-26+i*143;
                int e=v-73+int(std::cos(t*1.8f+i*3)*16);
                duct(x1,v-138,e-v+140,5,dust);
                fill(iron,{{x1-31,e},{x1+32,e},{x1+18,e+33},{x1-19,e+33}});
                oval(x1,e,30,9,dust);
                oval(x1,e,27,6,soul?lamp:0xffad36);
                band(x1,e+14,26,trim);band(x1,e+26,20,trim);
                if(soul||open){
                    b(x1+27,e,3,v-e,soul?lamp:0xff973f);
                    gleam(x1+26,v-5,31,lamp,.52f);
                }
                gleam(x1,e,35,lamp,.39f);
            }
            hammer(u,v-12,false);
            gears(u+17,v-127,81,3,.63f);
        }else if(k==5){
            int a=u-8,e=gy(79);
            // A shattered arc of the old sky lying in front of the wall.
            for(int i=0;i<7;i++){
                int x1=a-121+i*43;
                int h=127-int(hash(k,i)%87);
                wall(x1,e+8,17,h,78+i,true);
                thread(x1,e-h,38,trim,i);
                light(x1,e-h-6,16,i%3==0);
            }
            rim(a,e,133,134,dust,9,0,32,64);
            rim(a,e,133,134,gleamEdge,1,0,32,64);
            if(soul)stars(a,e-95,55);
            else{
                rim(a,e,98,93,trim,5,18,42,64);
                rim(a,e+11,106,82,gleamEdge,1,7,30,45);
                wheel(a+19,e-31,48,t*.04f,trim,8);
            }
            for(int n=-3;n<=3;n++)quartz(a+n*21,e+16,35+std::abs(n)*15,n*11,0x7271b3,soul);
        }else{
            // The old mother root, supported by an iron espalier. The pond
            // beneath it collects the drops from the slanted rain chains.
            int a=u-27;
            for(int s:{-1,1}){
                int nx=a+s*60;
                duct(nx,v-199,206,5,dust);
                for(int j=0;j<4;j++)thread(nx-14*j*s,v-175,57+j*27,0x477355,j);
            }
            for(int i=0;i<19;i++){
                float phase=i*.331f;
                int x1=a+int(std::sin(phase)*109),y1=v-160+int(std::cos(phase)*49);
                int bend=int(std::sin(i*1.63f)*29);
                pen(iron,{{a,v+5},{a+bend,v-67},{a+bend/2,v-112},{x1,y1}},9);
                pen(dust,{{a-3,v+5},{a+bend-3,v-67},{a+bend/2-4,v-112},{x1,y1}},5);
                if(soul||open||i%5==0){
                    C c=soul?0x378482:0x566632;
                    oval(x1,y1,33,14,c);
                    for(int j=0;j<10;j++){
                        int mx=x1+int(hash(j,44*i)%49)-24,my=y1+int(hash(j,7*i)%20)-10;
                        oval(mx,my,7,5,mix(c,amber,.16f));p(mx,my-4,amber);
                        if(j%3==2)oval(mx,my+5,3,3,j%2?lamp:0xf7936e);
                    }
                }
            }
            for(int j=0;j<10;j++)bloom(a+j*21-92,v-7,33+int(hash(101,j)%38),j%2?0xf9b36d:0xd88bd6,j);
            for(int i=0;i<4;i++){
                int x1=j0-25-15*i;
                thread(x1,gy(63),86+12*i,glassBlue,i);
                b(x1,gy(78)-(int(t*123)+i*32)%80,1,6,lamp);
            }
        }
    }
