    void orchard(int u,int v,int h,bool grows,int seed){
        int sway=int(4*std::sin(t*1.4f+seed*.3f));
        int tip=u+sway;
        int top=v-h;
        if(h>130){
            int depth=548;
            if(depth>v){
                seg(u,v-33,u-17,depth,iron,23);
                seg(u-5,v-18,u-22,depth,plaster,9);
            }
        }
        for(int s:{-1,1}){
            pen(iron,{{u+s*45,v+14},{u+s*8,v-24},{u+s*13,top+h/2},{tip,top+22}},17);
            pen(s<0?trim:plaster,{{u+s*45,v+14},{u+s*8,v-24},{u+s*13,top+h/2},{tip,top+22}},11);
        }
        C leaf=grows?soul?0x2788a4:0x617636:soul?0x27466d:0x703b3d;
        C sheen=grows?soul?0x7fe8c9:0xc4c45b:soul?0x4e8eb7:0xc76734;
        for(int j=-4;j<=4;j++){
            int a=u+(13*j)+sway,e=top+std::abs(j*13)-int(hash(j,seed)%29);
            pen(iron,{{u,top+82},{a-j*4,e+39},{a,e}},7);
            pen(trim,{{u-3,top+83},{a-j*4-3,e+41},{a-3,e}},2);
            for(int i=0;i<(grows?12:4);i++){
                int n=int(hash(j,i+seed)%16);
                int x0=a+(i%2?1:-1)*n;
                int y0=e+int(hash(j+71,i+seed)%31);
                C c=mix(leaf,iron,.47f-.025f*n);
                oval(x0,y0,10+n,8+n/2,c);
                for(int z0=0;z0<12;z0++){
                    int p0=x0+int(hash(n+z0,seed)%24)-12;
                    int q=y0-7+int(hash(z0,n)%11);
                    b(p0,q,3+(z0%4),2,mix(c,sheen,.027f*(23-z0)));
                    if(z0%4==1)p(p0-1,q+2,sheen);
                }
                if(i%4==0&&grows){
                    b(x0,y0,1,10,iron);oval(x0,y0+11,3,4,soul?0x38bdcf:0xd04023);
                    b(x0-2,y0+9,2,2,soul?amber:0xff9c53);
                }
            }
            if(j==2||j==-3)light(a,e+23,27,grows);
        }
        if(grows){
            rope(u-5,top+36,u-64,top+49,12,gleamEdge);
            b(u-41,top+53,2,13,trim);
            Carving{{r,u-41,top+74,1,-1}}.token(false,soul);
        }
    }
    void buoy(int u,int v,int a,bool open){
        int y0=v-48+int(std::sin(t*1.9f+u*.003f)*3);
        C color=a==1?0xe55235:0x438ac2;
        oval(u,y0,47,12,iron);oval(u,y0-3,43,10,color);oval(u,y0-7,39,7,plaster);
        for(int i:{-1,1})plank(u+i*26,y0-4,u+i*9,y0-108,6);
        for(int j=0;j<3;j++){
            int d0=22-j*4;
            plank(u-d0,y0-j*28-29,u+d0,y0-j*28-29,4,true);
        }
        b(u-2,y0-181,4,74,iron);
        light(u,y0-139,14,open,7);
        pennant(u,y0-180,a==2?1:-1,open?lamp:color,43,true);
        for(int i=0;i<=a;i++)b(u-7,y0-104+7*i,14,3,amber);
        for(int i=-1;i<=1;i+=2){
            int endX=u+i*159,endY=y0+(open?110:6);
            rope(u,y0,endX,endY,26,iron,5);
            rope(u,y0-2,endX,endY-2,26,trim);
        }
    }
    void horizonArt(){
        int v=std::clamp(428+((tow::floorAt(k,tow::width(k)/2)*16)-cy-335)/7,296,499);
        if(tow::buried(k))hollow(v);else skyScape(v);
        // Scales and motion separate the far shore from solid foreground.
        int w=g.room().w;
        for(int n=0;n<12;n++){
            int u=247*n-cx*7/10-13;
            if(!on(u,250))continue;
            int j=std::clamp(21*n,6,w-10);
            int v0=tow::floorAt(k,j)*16-cy;
            int y0=std::clamp((v0+v)/2-4,175,563);
            bool repair=g.line.length>.48f;
            switch(k){
            case 0:
                if(n%3==0)wharfHouse(u,y0,41,2,2,!soul);
                else crane(u,y0-20,n%2?1:-1,repair);
                break;
            case 1:{
                int top=std::clamp(y0-207+int(hash(n,41)%139),71,359);
                int base=top+37,n0=(n%3)+1;
                for(int i=-1;i<2;i++){
                    int x0=u+i*57;
                    seg(x0,-12,x0,base,iron,4);seg(x0-1,-12,x0-1,base,trim);
                    if(!i)continue;
                    light(x0,base,22+int(hash(i,n)%24),true);
                }
                wharfHouse(u,base,42,n0,n%2,repair||soul);
                plank(u-66,base,u+66,base,9,true);
                for(int a=0;a<n0;a++)light(u-20+a*22,base,22+6*a,soul||!a);
                break;
            }
            case 2:if(n%3==1)mill(u,y0+70,-1,repair,n);else orchard(u,y0+34,68,true,n);break;
            case 3:prism(u,y0+33,175+int(hash(n,k)%194),soul||repair);break;
            case 4:if(!soul)fossil(u,y0+51,n==1,2);break;
            case 5:
                if(n%2)Shipyard(r,t).skiff(u,v+4+int(3*std::sin(t+n)),2,1,true,false);
                else{trestle(u,y0-8,49);reedStall(u,y0-27,n%3,repair);}
                break;
            case 6:beacon(u,y0+67,161+int(hash(n,k)%122),soul||n%3==2,n%3==0&&!soul);break;
            case 7:lift(u,y0,y0-281,n%2==0,1+n%2);break;
            case 8:wharfHouse(u,y0+85,69,3+n%4,n%2,soul||repair);break;
            case 9:kiln(u,y0+29,soul||repair,n%2);break;
            case 10:orchard(u,y0+63,148+int(hash(n,k)%91),!soul||repair,n);break;
            case 11:if(n%2)buoy(u,y0,n%3,!soul);else wharfHouse(u,y0,43,4,2,soul);break;
            }
        }
        if(k==4&&soul){
            int base=(3300+cx/3-int(t*29)%1650)%1650-320;
            int h0=202+int(std::sin(t*.92f)*21);
            cetacean(base,h0,2);
            cetacean(base+279,h0+56,1,true);
            cetacean(base-1371,h0-77,1,true);
        }
        if(k==6){
            for(int i=0;i<6;i++){
                int shift=157*i+int(20*std::sin(t*.38f+i));
                gleam(shift,280+int(40*std::sin(i)),190,soul?0x7adde7:0xb4a6c3,.13f);
            }
        }
        r.blend(0,0,960,540,k==4&&soul?0x10375f:soul?0x0c2251:0x100e25,k==4?.18f:.37f);
    }
    void machinery(){
        for(int j=0;j<tow::stations(k);j++){
            auto a=g.room().spans[j];
            int u=a.a.x-cx,e=a.a.y-cy;
            int dir=a.a.x<a.b.x?1:-1;
            int w=a.b.x-cx,roofY=a.b.y-cy;
            if(!on(u,330)&&!on(w,280))continue;
            int v0=ground(u);
            int x0=(u+w)/2,y0=ground(x0);
            bool ready=tow::fixed(g,j);
            int order=tow::number(k,j);
            switch(k){
            case 0:
                crane(x0-22*dir,std::min(y0,roofY+154),dir,ready,j==1?2:1);
                if(!ready)Shipyard(r,t).skiff(x0+35,v0-15,1,-1,false,false);
                break;
            case 1:
                for(int i:{-1,1})plank(w+i*54,-21,w+i*54,roofY+6,6);
                wharfHouse(w,roofY,48,1+order,order,ready);
                plank(w-71,roofY,w+72,roofY,11);
                for(int q=0;q<=order;q++)light(w+21*q-10*order,roofY+3,34,ready||soul,6);
                if(ready){
                    for(int k0=0;k0<17;k0++){
                        int rise=(int(t*33)+k0*19)%270;
                        b(w+int(68*std::sin(k0+rise*.037f)),roofY+61-rise,2,3,lamp);
                    }
                }
                break;
            case 2:mill(x0-62*dir,v0-7,dir,ready,j);break;
            case 3:prism(x0,y0,std::max(145,y0-roofY+58),ready);
                if(ready){seg(u,e-30,w,roofY-33,lamp);gleam(x0,(e+roofY)/2-30,46,lamp,.21f);}
                break;
            case 4:
                if(!soul)fossil(x0,v0-40,j==0,1);
                if(soul||ready)for(int z0=0;z0<18;z0++){
                    int dx=(int(t*37)+z0*13)%279;
                    int l0=x0+134-dx,e0=roofY+61+int(40*std::sin(t*1.7f+z0*2.7f+dx*.013f));
                    oval(l0,e0,6,2,ready?amber:lamp);seg(l0+5,e0,l0+9,e0-3,lamp);
                    seg(l0+5,e0,l0+9,e0+3,lamp);p(l0-4,e0,iron);
                }
                break;
            case 5:
                reedStall(x0,y0-20,j==0?2:j==1?1:0,ready);
                Shipyard(r,t).skiff(x0,y0-2,1,dir,false,false);
                break;
            case 6:beacon(x0,y0+20,y0-roofY+18,ready||soul);
                if(ready){
                    for(int q=-63;q<64;q++)r.blend(x0+q*3,roofY-29-std::abs(q)/4,3,16+std::abs(q)/2,lamp,.18f);
                }
                break;
            case 7:lift(x0,y0-22,roofY-54,ready,tow::direction(k,j));break;
            case 8:
                wharfHouse(x0,y0,61,3,j,!soul&&ready);
                Shipyard(r,t).skiff(x0-31,y0-10,1,dir,ready,false);
                for(int r0=-1;r0<=1;r0++)light(x0-16+r0*34,y0-99,22,!ready);
                break;
            case 9:
                if(!j)kiln(x0,y0-9,ready,j);
                else if(j==1)mill(x0-48,y0,1,ready,j);
                else{
                    wharfHouse(x0,y0,54,3,2,ready);wheel(x0,y0-81,59,ready?t*3:.43f,trim,8,true);
                }
                break;
            case 10:
                wharfHouse(w,roofY+126,57,3,3,ready);
                orchard(w,roofY+6,107+j*12,ready,j+2);
                if(ready)canvas(x0,y0-36,52,0x95502f,1,53);
                break;
            case 11:buoy(x0,y0,j,ready);break;
            }
            if(k!=1&&k!=7){
                plank(u-3,v0+18,u-6,e-52,6);
                plank(u-11,e-49,u+27,e-49,4,true);
                if(k==9||k==11||k==5)light(u+23,e-49,23,ready,4);
                pin(u-5,e-49,4,ready);
            }
            if(dir*(w-u)>40){
                // A real fairlead at each end. In Matter one can see the
                // empty pulley and search for its missing catch in Spirit.
                rope(u-3,e-51,w,roofY-58,22,iron,2);
                if(k!=1&&k!=7){
                    int bed=ground(w);
                    if(k==4||k==3){
                        int offset=k==4?dir*32:-dir*24;
                        pen(iron,{{w,roofY-58},{w+offset,roofY-39},{w+offset,bed}},6);
                        pen(trim,{{w,roofY-58},{w+offset-2,roofY-39},{w+offset-2,bed}});
                    }else if(k!=10){
                        plank(w-15*dir,bed+10,w-14*dir,roofY-63,6);
                        plank(w-14*dir,roofY-33,w+12*dir,roofY-58,4);
                        plank(w-22*dir,roofY-58,w+14*dir,roofY-58,3,true);
                    }
                }else{
                    seg(u,e-51,u,-1,iron,2);
                    seg(w,roofY-58,w,-1,iron,2);
                }
                pin(w,roofY-58,5,ready);seg(w,roofY-53,w,roofY-36,trim,2);
                if(!soul)pin(w,roofY-35,3,ready);
            }
        }
    }
    void background(){
        horizonArt();machinery();
        if((k==10&&tow::ready(g))||k==6)Waterline(r,t,cx/2).rain(k==10?1.3f:.52f);
        if(k==7||k==10||k==11){
            for(int i=0;i<60;i++){
                int u=(int(hash(i,k)%1210)+3630+(soul?-1:1)*int(std::cos(t*1.4f+k*.72f)*42.f)-cx)%1210-45;
                int v=(int(hash(k,i)%580)+int(t*12))%580;
                int d0=int(g.line.push*.19f);
                b(u,v,3,2,i%3?trim:lamp);
                seg(u+1,v+1,u-d0,v+3,mix(iron,lamp,.47f));
            }
        }
    }
