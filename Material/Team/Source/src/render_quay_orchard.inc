    void blossom(int u,int v,int m,int id){
        int side=id%2?-1:1;
        C green=soul?0x24546d:0x546342;
        C light0=soul?0x59bec6:0xc39e45;
        C wild=soul?0xd0fbf1:id%3?0xf2834b:0xffb466;
        for(int j=0;j<m;j++){
            int a=u+int(hash(j,id)%38)-19,e=v+int(hash(27+j,id)%25)-12;
            int w=3+int(hash(j,69)%7),h=3+int(hash(j,id)%4);
            oval(a,e,w,h,green);
            b(a-w+3,e-h,w-2,2,mix(green,light0,.6f));
            if(j%3==2){
                int drift=int(3*std::cos(t+j)*side);
                int y1=e+2+h;
                seg(a,e,a+drift,y1,dust);
                oval(a+drift,y1,3,4,wild);
                p(a+drift-1,y1-2,pale);
            }
        }
    }
    void hedge(int a,int end,int u,int v){
        int i=arc::Grove;
        C bark=soul?0x214e60:0x583238,heart=soul?0x508dad:0x8b5141;
        int y0=grade(u+40);
        for(int n=-4;n<=4;n++){
            int x0=u+n*31,base=grade(x0);
            int e=walk(i,x0);
            int elbow=u+40+n*11;
            for(int j=0;j<2;j++){
                C c=j?bark:iron;
                pen(c,{{x0,base+13},{elbow,y0-22},{u+39,y0-49},{elbow,v+48+n*6},{x0,e+3}},j?12:16);
            }
            pen(heart,{{x0-5,base+9},{elbow-5,y0-26},{u+35,y0-49},{elbow-4,v+48+n*6},{x0-3,e+4}},2);
            if((n&1)==1){
                int dx=n*11;
                int top0=e-73-int(23*std::cos(n));
                pen(bark,{{x0,e+12},{x0+dx,e-41},{x0+dx-9,top0}},8);
                pen(heart,{{x0-4,e+9},{x0+dx-4,e-41},{x0+dx-10,top0}},2);
                for(int j=1;j<=3;j++){
                    int x1=x0+dx+j*16*(j%2?1:-1);
                    seg(x0+dx,e-41,x1,top0+j*8,bark,4);
                    blossom(x1,top0+j*8,26,4+n*j);
                }
                blossom(x0+dx-9,top0-6,27,n);
                if(n==-1||soul)light(x0+dx,top0-6,39,true,4);
            }else blossom(x0,e+21,11,n+37);
        }
        for(int j=0;j<10;j++){
            int nx=a+j*26,ny=walk(i,nx);
            if(!soul&&j%2)continue;
            light(nx,ny+3,9+int(hash(j,83)%24),true,3);
        }
        cable(i,a,end,9,bark,14);cable(i,a,end,8,heart,3);
        if(soul){
            for(int j=0;j<76;j++){
                int nx=a+int(hash(j,45)%248);
                int dy=int(std::fmod(t*21+j*31.4f,115.f));
                int ny=walk(i,nx)-dy;
                int dx=int(13*std::sin(t+j+dy*.07f));
                b(nx+dx,ny,2,1,j%3?lamp:pale);
            }
        }
    }
    void fishing(int a,int end){
        int i=arc::Strait;
        int post=end+20,base=gy(27),deck=gy(18);
        for(int s:{-1,1}){
            int nx=post+s*17;
            plank(nx,deck-81,nx,base,7);
            plank(nx,deck,nx-s*33,deck+52,5);
            plank(nx,deck+69,nx-s*33,deck+131,5);
            plank(nx,deck+52,nx,base,5,true);
        }
        for(int j=0;j<3;j++)band(post,deck+48*j,25,gleamEdge);
        wall(post,deck,21,61,152,true);glass(post,deck-8,14,39,true,true);
        tiles(post,deck-60,34,38,soul?glassBlue:roof,true);
        pennant(post,deck-107,1,roof,46,true);
        int e=walk(i,a);
        if(!soul){
            // The sail is a stretched net, open over the skiff. Looking
            // through it, the hills of the dawn coast remain visible.
            plank(post-14,deck-27,end-48,deck-74,5,true);
            rope(a,e-38,end-48,deck-74,61,dust,2);
            light(end-48,deck-74,26,true,4);
            int old0=e-39;
            for(int j=0;j<=15;j++){
                int nx=a+j*(end-a)/15,ny=walk(i,nx);
                int h=13+j*(15-j)/3;
                if(j>0)seg(nx-28,old0,nx,ny-h,j%3?dust:trim);
                old0=ny-h;
                plank(nx,ny+4,nx,ny-h,2);
                if(j%3==1)stud(nx,ny-h,2,gleamEdge);
                int ex=std::min(end,nx+28);
                int ey=walk(i,ex);
                pen(dust,{{nx,ny+6},{nx+14,ny+29},{ex,ey+6}},2);
                seg(nx,ny+12,ex,ey+12,trim);
                if(j%3==0&&j>0&&j<15)light(nx,ny+8,19,true,3);
                if(j==15)break;
                for(int q=0;q<=h;q+=7){
                    if(q+7<h)seg(nx,ny-q,nx+28,ey-q-6,dust);
                    if(q>8)seg(nx,ny-q,nx+28,ey-q+7,0x6b5048);
                }
                b(nx-5,ny+3,10,10,iron);wheel(nx,ny+9,4,t+j,trim,5);
            }
        }else{
            for(int j=0;j<3;j++){
                int nx=a+34+j*122;
                int y0=walk(i,nx)+23;
                rope(nx,y0,nx+83,walk(i,nx+83)+22,23,trim);
                for(int h=0;h<5;h++){
                    int x0=nx+14*h;
                    int start=walk(i,x0);
                    int dy=int((h+2)*6+std::sin(t*2+j)*5);
                    pen(glassBlue,{{x0,start},{x0+6,start+dy},{x0-19,start+dy+21}},4);
                    seg(x0,start+5,x0+6,start+dy,0x79cecb);
                }
                pin(nx+31,y0+11,5,true);
            }
            for(int n=0;n<2;n++)cable(i,a,end,n*6+11,glassBlue,3);
            // A luminous wake with seven crests, one for each district.
            for(int j=0;j<7;j++){
                int nx=a+36+55*j;
                int h=walk(i,nx);
                int w=int(9*std::cos(3*t+j));
                pen(lamp,{{nx-12,h-10},{nx+7,h-18},{nx+13,h-32+w},{nx+4,h-41+w},{nx-2,h-37+w}});
                star(nx-2,h-37+w,j%2?2:4,0xe4ffd9);
                gleam(nx+4,h-41+w,28,lamp,.2f);
            }
        }
    }
