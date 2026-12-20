    // A stream is represented by many short, widening tails. The inverse
    // world leaves only a dashed rim, a small glint and the paired colour.
    void airstream(const loft::Thermal& a,int serial){
        int u=sx(a.col),v=gy(a.low),e=gy(a.high),h=v-e;
        if(!on(u,177)||e>r.height+16||v< -36)return;
        bool live=a.in(soul),lifted=g.kite.unfolded&&g.kite.vent==serial&&loft::district(g.player.x)==k;
        C color=a.wind==loft::Common?(soul?0x97eced:0xf4cc77):a.wind==loft::Moon?0x68f0db:0xffbc56;
        // Light after the chimneys only, not along the whole screen.
        if(serial!=0){
            int w=live?21:15;
            int floor0=v-18;
            if(live){
                gleam(u,floor0,37,color,.18f);
                for(int s:{-1,1}){
                    pen(iron,{{u+s*27,v-13},{u+s*15,v-1},{u,v+3}},4);
                    pen(color,{{u+s*27,v-14},{u+s*15,v-2},{u,v+2}},1);
                }
                for(int i=0;i<3;i++)rim(u,floor0-4-i*7,w-i*3,4,mix(color,iron,.14f+i*.21f));
            }else rim(u,floor0,w,3,color);
            // These are anchored rotary wind tellers, not surfaces to land on.
            float spin0=live?t*3.63f:.7f;
            for(int i=0;i<3;i++){
                float phi=i*2.094395f+spin0;
                int a1=u+int(std::sin(phi)*w),b1=floor0+int(std::cos(phi)*8);
                seg(u,floor0,a1,b1,iron,3);seg(u,floor0,a1,b1,color);
                oval(a1,b1,2,2,color);
            }
            pin(u,floor0,3,live);
        }
        int width=a.radius()-15;
        for(int j=0;j<(live?48:12);j++){
            int rise=(int(t*(live?103+int(hash(j,k)%36):27))+int(hash(j,serial+13)%h))%h;
            int yy=v-rise;
            if(yy< -21||yy>r.height+18)continue;
            int center=a.x(k,yy+cy)-cx;
            int dx=int(hash(j,28+serial)%(width*2))-width;
            int x0=center+dx+int(7*std::sin(t*1.3f+rise*.04f+j));
            int w=live?(j%13==2?26:5+int(hash(j,52)%15)):4;
            float light0=live?(lifted?.71f:.52f):.32f;
            if(!serial&&cy> -10)light0*=.74f;
            for(int i=0;i<w;i++){
                int ny=yy+i,nx=x0+int(i*.17f*std::cos(j+t*.88f))-i*a.twist/(a.low-a.high);
                r.blend(nx,ny,1,1,color,light0*(1-i/float(w)));
            }
            if(j%7==3&&live)star(x0,yy,1,color);
        }
        int pitch=h>296?89:64;
        for(int y0=e+9;y0<v-23;y0+=pitch){
            if(y0< -48||y0>r.height+40)continue;
            int nx=a.x(k,y0+cy)-cx;
            if(live){
                for(int j=0;j<2;j++){
                    int ny=y0+int(2*std::sin(t*2))+j*6;
                    pen(iron,{{nx-5,ny+3},{nx,ny-1},{nx+5,ny+3}},3);
                    pen(j?mix(color,trim,.29f):color,{{nx-5,ny+3},{nx,ny-1},{nx+5,ny+3}});
                }
                gleam(nx,y0,18,color,lifted?.33f:.13f);
            }else{
                for(int s:{-1,1}){
                    int a0=nx+s*(width-4);
                    r.blend(a0,y0,1,8,color,.39f);r.blend(a0,y0+10,1,1,color,.54f);
                }
            }
        }
        int peak=a.x(k,a.high*16)-cx;
        if(e> -43&&e<r.height+25){
            for(int s:{-1,1}){
                pen(iron,{{peak+s*8,e-9},{peak+s*24,e-7},{peak+s*33,e-17}},3);
                pen(color,{{peak+s*8,e-9},{peak+s*24,e-7},{peak+s*33,e-17}});
            }
            if(serial<4){
                int dir=(serial==3?path.nest.col:path.air[serial+1].col)<a.col+a.twist?-1:1;
                C next=serial==3||path.air[serial+1].wind==loft::Sun?0xffbc59:0x75e7d2;
                int dx=peak+dir*21;
                seg(dx-dir*5,e-25,dx+dir*8,e-25,iron,3);
                pen(iron,{{dx+dir*3,e-30},{dx+dir*9,e-25},{dx+dir*3,e-20}},3);
                pen(next,{{dx+dir*3,e-30},{dx+dir*9,e-25},{dx+dir*3,e-20}});
                seg(dx-dir*6,e-25,dx+dir*8,e-25,next);
            }
        }
    }
