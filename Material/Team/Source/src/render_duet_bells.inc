    void chimney(){
        int u=stop.center(k)-cx,v=gy(42),bottom=gy(stop.bed);
        if(!on(u,74))return;
        C ray=soul?0x7ce7ea:0xffd885;
        int high=std::max(-18,v),low=std::min(560,bottom);
        if(high>low)return;
        r.blend(u-22,high,45,low-high,iron,.66f);
        r.blend(u-11,high,23,low-high,open?lamp:ash,open?.09f:.36f);
        for(int s:{-1,1}){
            int w=u+s*23;
            duct(w,v,bottom-v,3,dust);
            for(int j=0;j<6;j++){
                int a=v+29+j*100;
                if(a>=bottom-2||a<-44||a>570)continue;
                int q=w+s*12;
                pen(iron,{{w,a-14},{q,a},{w,a+14}},4);
                pen(trim,{{w,a-16},{q,a-2},{w,a+12}},1);
                pin(q,a,3,open);
            }
        }
        // Two overhung cowls and separately counter-rotating impellers.
        for(int y0:{v,gy(59),bottom-4}){
            if(y0<-90||y0>630)continue;
            int a=y0+28;
            if(y0!=bottom-4){
                for(int s:{-1,1})plank(u+s*21,a+9,u+s*36,y0,4);
                wheel(u,a,15,(open?t*3.5f:0)*(y0==v?1:-1),open?gleamEdge:trim,6);
                pin(u,a,3,open);
            }
            for(int s:{-1,1}){
                fill(iron,{{u+s*16,y0+1},{u+s*27,y0-15},{u+s*44,y0-23},{u+s*27,y0+3}});
                pen(trim,{{u+s*17,y0+1},{u+s*27,y0-15},{u+s*44,y0-23}},2);
                pen(gleamEdge,{{u+s*17,y0},{u+s*27,y0-16},{u+s*39,y0-21}});
                pin(u+s*26,y0-7,3,open);
            }
            if(y0!=bottom-4)band(u,y0,26,open?ray:trim);
        }
        for(int j=0;j<11;j++){
            int e=gy(45+3*j);if(e==gy(57)||e==gy(60)||e< -41||e>550)continue;
            int side=j%2?-1:1;
            int w=u+side*31;
            plank(u+side*23,e+16,w+side*19,e,3);
            pin(u+side*23,e+16,2,false);
        }
        if(!open)return;
        int h=bottom-v+51;
        for(int j=0;j<58;j++){
            int y0=bottom-(int(t*(67+j%3*16))+j*123)%h;
            if(y0<-14||y0>560)continue;
            int a=u+int(std::sin(j*1.9f+t*2)*16);
            int w=3+int(hash(j,k)%14);
            seg(a,y0,a-1,y0+w,mix(ray,iron,.35f+.48f*(j%5)*.25f));
            if(j%4==0){p(a,y0,pale);gleam(a,y0,7,ray,.23f);}
        }
        for(int i=0;i<7;i++){
            int y0=bottom-(int(65*t)+i*97)%h;
            if(y0<-14||y0>560)continue;
            pen(ray,{{u-4,y0+2},{u,y0-1},{u+4,y0+2}});
        }
    }
    void chime(bool shade){
        auto n=stop.bell(shade);
        int u=n.x(k)-cx,v=n.y();
        int foot=g.room().at(k*80+n.col,n.row)==TileKind::Stone?v-cy:v-cy+1;
        if(!on(u,60)||foot<-10||foot>r.height+98)return;
        auto& a=g.refrain;
        bool touched=(a.sounded==k&&a.bloom>0)||(a.ring>0&&((a.hall==k&&a.play.shade==shade)||(a.last.district==k&&a.last.shade==shade)));
        bool playing=shade==soul||touched;
        bool called=shade==soul&&((a.hall==k&&a.answer>0)||(a.play.district==k&&a.waiting));
        bool lift0=open||called||touched;
        int e=foot-62;
        C chimeColor=shade?0x78eee9:0xffc664;
        C accent=shade?0x416fa0:0xbd5a2e;
        C dark=shade?0x192641:0x532032;
        C metal=playing?chimeColor:mix(trim,iron,.2f);
        for(int s:{-1,1}){
            int j=u+s*18;
            plank(j,foot+1,j-s*3,e+2,4,playing);
            band(j,foot-5,6,dust);
            plank(j,e+21,u+s*5,e,2);
            seg(j,e+8,j+s*8,e+1,iron,4);seg(j,e+7,j+s*8,e,metal);
            pin(j,e+13,2,lift0);
        }
        plank(u-25,e,u+25,e,4,playing);
        for(int j=0;j<3;j++){
            int w=33-6*j,l=e-3-j*4;
            pen(iron,{{u-w,l-5},{u-w+7,l},{u+w-7,l},{u+w,l-5}},4);
            pen(j==0?metal:trim,{{u-w,l-7},{u-w+7,l-2},{u+w-7,l-2},{u+w,l-7}},2);
        }
        int side=shade?1:-1;
        if(!playing){
            seg(u,e,u,e+4,dust,2);seg(u,e+4,u+2,e+7,trim);
            thread(u+15*side,e+6,16,dust,k);
            for(int j=0;j<8;j++){
                int q=j<4?j*2:-2*(j-3);
                p(u+q,e+20-std::abs(q),mix(iron,chimeColor,.77f));
            }
            return;
        }
        int shake0=touched?int(std::sin(t*17)*5):int(std::sin(t*1.76f+k)*1.5f);
        int x1=u+shake0,y1=e+14;
        C hot=lift0?pale:chimeColor;
        gleam(u,e+13,43,chimeColor,called?.58f:touched?.49f:.25f);
        pin(u,e-12,4,true);star(u,e-12,2,hot);
        seg(u,e+2,x1,e+10,metal,2);
        oval(x1,y1,9,8,iron);oval(x1,y1,8,7,dark);
        fill(iron,{{x1-9,y1-2},{x1+9,y1-2},{x1+10,y1+6},{x1+14,y1+12},{x1+13,y1+14},{x1-13,y1+14},{x1-14,y1+12},{x1-10,y1+6}});
        for(int i=-6;i<=10;i++){
            int w=7+(i<-4?i+4:i>6?(i-5):0);
            b(x1-w,y1+i,2*w+1,1,mix(accent,dark,i>3?.65f:.28f));
            b(x1-w+1,y1+i,3,1,metal);p(x1-w+3,y1+i,hot);
            p(x1+w,y1+i,accent);
        }
        int dx=x1+shake0/2;
        oval(x1,y1+12,13,3,metal);oval(x1,y1+13,10,2,iron);
        oval(dx,y1+14,3,4,accent);oval(dx-1,y1+15,2,2,hot);
        b(x1-8,y1-1,17,2,metal);b(x1-9,y1+7,19,1,metal);
        progress(x1,y1+3,3,metal);
        thread(u-15*side,e+2,26,metal,k+2);
        if(called||touched){
            for(int j=0;j<3;j++){
                int rad=17+(int(t*28)+j*9)%27;
                for(int s:{-1,1}){
                    int i=s==1?-6:26;
                    rim(x1,y1,rad,rad,metal,1,0,i,i+12);
                }
            }
        }
    }
