    // These rooms have a street door on each bank and a real, open
    // chimney to the buried workshop. They are drawn under the stone.
    void combustion(int u,int v){
        for(int s:{-1,1}){
            int nx=u+s*80;
            int high=gy(23)+2;
            int foot=v-3;
            int left=s<0?nx-74:nx-83;
            for(int x0=left;x0<left+151;x0++){
                int top0=high+std::max(0,std::abs(x0-u+29)-79)/2;
                b(x0,top0,1,v-top0,ash);
            }
            duct(nx-76,foot-12,152,8,trim,false);
            for(int j=0;j<3;j++){
                int a=nx+(j-1)*42;
                int h=foot-31-std::abs(j-1)*5;
                int r0=j==1?18:13;
                C c=soul?0x51acce:0xfe6728;
                duct(a,high,foot-high,7,dust);
                oval(a,h,r0+6,r0+6,iron);
                rim(a,h,r0+4,r0+4,dust,3);
                rim(a,h,r0+1,r0+1,gleamEdge);
                float breath=.5f+.5f*std::sin(1.95f*t+1.7f*j);
                oval(a,h,r0-2,r0-2,mix(ash,c,.49f+.36f*breath));
                for(int q=-8;q<=8;q++){
                    int len=6+int(std::min(14.f,(8-std::abs(q))*.6f+(4*breath+3)*std::sin(.56f*q+4.f*t+j)));
                    b(a+q,h+6-len,1,len,mix(c,amber,.53f));
                }
                for(int q=-2;q<=2;q++){
                    int dx=q*5;
                    int hh=int(std::sqrt(float(r0*r0-dx*dx)));
                    seg(a+dx,h-hh,a+dx,h+hh,iron,3);
                    seg(a+dx-1,h-hh,a+dx-1,h+hh,dust);
                }
                rim(a,h,r0,r0,dust,3);
                gleam(a,h,32,c,.17f+.21f*breath);
                if(soul)star(a,h,3,lamp);
            }
            for(int j=0;j<2;j++){
                int a=nx-18+39*j;
                wheel(a,high+13,11,(open?2.f:.3f)*t*(j==1?s:-s),trim,7);
                pin(a,high+13,3,open);
            }
            int far=nx+68*s;
            wall(far,v,8,62,44);
            light(far-s*9,high+27,15,true,3);
            band(far,v-5,11,trim);
        }
    }
    void soilCellar(int u,int v){
        // The long roots follow the underside of the stepped grove.
        int o=u-80;
        for(int j=-161;j<161;j++){
            int high=101-(j*j)/466;
            b(o+j,v-high,1,high,soul?0x0c1c36:0x18232b);
        }
        for(int j=-5;j<=5;j++){
            int a=o+30*j,high=v-104+std::abs(j)*9;
            int s=j<0?-1:1;
            int base=a+int(std::cos(j*1.34f)*16);
            C bark=soul?0x265674:0x583737;
            pen(iron,{{a,high-16},{base+17*s,high+36},{base,v-20},{base-17*s,v}},12);
            pen(bark,{{a,high-16},{base+17*s,high+36},{base,v-20},{base-17*s,v}},9);
            pen(soul?glassBlue:0x926041,{{a,high-16},{base+15*s,high+36},{base-3,v-19},{base-17*s,v}},2);
            int end=base-20*s,e=high+58+int(6*std::cos(t+.72f*j));
            pen(bark,{{base+17*s,high+36},{base-11*s,high+27},{end,high+43}},4);
            seg(end,high+43,end,e,trim);
            if(j%2==0){
                oval(end,e,8,11,iron);oval(end,e,6,9,soul?0x428699:0xa35f3c);
                oval(end-1,e-2,4,5,lamp);
                rim(end,e,7,10,soul?0x82dacd:0xe19945);
                b(end-2,e+10,5,3,dust);p(end-2,e-4,amber);
                gleam(end,e,32,lamp,.21f);
            }else pin(end,e,3,soul);
            for(int m=0;m<6;m++){
                int dx=int(hash(m,j+16)%29)-14;
                int ny=v-8-int(hash(m+6,j+14)%15);
                pen(soul?0x326188:0x42623c,{{base,v},{base+dx/2,ny+3},{base+dx,ny}},3);
                p(base+dx,ny,gleamEdge);
            }
        }
    }
    void slipway(){
        int u=street(720),v=gy(26);
        if(!on(u,125)||v>r.height+94||v<-76)return;
        for(int s:{-1,1}){
            int a=u+s*31;
            plank(a,v-3,a+s*15,v+48,6);
            plank(a,v+5,a-s*17,v+26,4);
            plank(a-s*18,v+27,a-s*30,v+37,4);
            band(a,v+1,11,dust);
            for(int j=0;j<3;j++)stud(a+s*j*4,v+5+13*j,1,trim);
        }
        rim(u,v+42,39,37,iron,6,0,32,64);
        rim(u,v+42,39,37,trim,3,0,32,64);
        rim(u,v+42,40,38,gleamEdge,1,0,32,64);
        for(int j=0;j<9;j++){
            float phi=3.14159f+j*.3926991f;
            pin(u+int(39*std::cos(phi)),v+42+int(37*std::sin(phi)),2,j==2||j==6);
        }
        plank(u-45,v+2,u+53,v+2,6,true);
        for(int j=-4;j<=5;j++)stud(u+9*j,v+3,1,dust);
    }
    void inlet(){
        int row=duet::lip(k);
        if(row>=42)return;
        int u=stop.center(k)-cx;
        int v=gy(row),end=gy(42);
        if(!on(u,318)||end<-42||v>r.height+133)return;
        if(k==4)combustion(u,v);
        if(k==6){soilCellar(u,v);slipway();}
        C rim0=soul?0x83daca:0xffc276;
        for(int s:{-1,1}){
            int a=u+21*s;
            duct(a,v,end-v,3,dust);
            for(int h=v;h<end-14;h+=48){
                int out=a+13*s;
                plank(a,h+19,out,h-5,3);
                band(a,h,6,trim);pin(a,h+14,2,open);
            }
            if(k==0){
                int l=u+41*s;
                for(int j=0;j<4;j++){
                    int ny=v+17+j*31;
                    b(l-19,ny-17,40,37,iron);
                    wheel(l,ny,18,(j%2?1:-1)*t*.79f,dust,7);
                }
            }
        }
        r.blend(u-16,v+7,32,end-v-7,iron,.24f);
        for(int h=v;h<end-12;h+=48){
            band(u,h,23,open?rim0:trim);
            for(int j=-1;j<=1;j++)p(u+j*7,h+1,amber);
        }
        for(int j=0;j<24;j++){
            int ny=end-((j*19+int((open?85.f:14.f)*t))%(end-v));
            int nx=u+int(14*std::sin(j+ny*.06f));
            if(open&&j%4==0)pen(lamp,{{nx-3,ny+4},{nx,ny+1},{nx+3,ny+4}});
            else p(nx,ny,open?lamp:dust);
        }
        for(int j=-1;j<=1;j++)pen(rim0,{{u-4,v+19+j*6},{u,v+22+j*6},{u+4,v+19+j*6}});
        gleam(u,v+20,33,lamp,.16f);
    }
