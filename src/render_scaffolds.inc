// Timber frames of the older mine. One-way landings are drawn with their host terrain.
void drawHoists(Renderer& r,const Game& g){
    const auto& m=g.room();
    int cx=int(g.cameraX),cy=int(g.cameraY);
    for(const auto& a:m.supports){
        int x=a.x*16+8-cx,top=(a.top+1)*16-cy-8,y=a.foot*16-cy+10;
        if(x<-50||x>ScreenW+50||top>ScreenH||y<0)continue;
        bool wood=a.top<59;
        uint32_t face=wood?0x453239:0x26334a;
        uint32_t rim=wood?0x735345:0x3b4d60;
        uint32_t shadow=wood?0x221d2b:0x191d32;
        for(int d:{-1,1}){
            for(int j=0;j<7;j++)r.line(x,top+42-j,x+d*38,top-j,j?shadow:rim);
            r.line(x,top+34,x+d*37,top-8,face);
        }
        int w=wood?5:9;
        r.rect(x-w-2,top,w*2+5,y-top,shadow);r.rect(x-w,top,w+2,y-top,face);
        r.rect(x-w,top,1,y-top,rim);
        for(int j=top+11;j<y;j+=wood?43:17){
            r.rect(x-w-2,j,w*2+5,4,shadow);r.rect(x-w-2,j,w*2+5,1,rim);
            if(wood)r.pixel(x-2,j+2,0x967960);
        }
        r.rect(x-w-9,top,2*w+19,11,shadow);r.rect(x-w-7,top,2*w+15,8,face);
        r.rect(x-w-6,y-22,2*w+13,23,shadow);r.rect(x-w-6,y-22,2*w+13,3,rim);
    }
}

void drawMines(Renderer& r,const Game& g){
    if(!city::isActive(g))return;
    int cx=int(g.cameraX),cy=int(g.cameraY);
    for(int i=0;i<city::siteCount;i++){
        auto& s=g.route.sites[i];if(!s.chamber)continue;
        bool required=s.buriedTask>=0&&!city::achieved(g,i,s.buriedTask);
        bool treasure=s.vaultChamber&&!(g.save.city.page().found&(1<<i));
        uint32_t guide=required?0x88e1cb:treasure?0xf6c878:0xb7978e;
        uint32_t pole=s.theme%3==0?0x374151:0x54373a;
        uint32_t rim=s.theme%3==0?0x847879:0x966446;
        constexpr uint32_t line=0x171624;
        for(int side:{0,1}){
            int x=(side?s.east:s.west)-cx;
            int y=(side?s.upperEast:s.upperWest)-cy;
            int bottom=s.deep-cy;
            if(x<-184||x>ScreenW+184||y>ScreenH+110||bottom<-4)continue;
            bool garden=s.theme==1||s.theme==6;
            bool iron=s.theme==2||s.theme==0;
            if(g.spirit){pole=0x313557;rim=0x657fb0;}
            else if(garden){pole=0x514132;rim=0x979057;}
            if(s.theme==2&&!g.spirit){pole=0x4f3433;rim=0xbb6a43;}
            using C=uint32_t;
            // Back wall behind the cut. Its opacity is determined by world
            // depth, so moonlight never leaks through an open shaft.
            C shadow=g.spirit?0x16162e:iron?0x171725:garden?0x16232d:0x201a29;
            C seam=g.spirit?0x373863:iron?0x363242:garden?0x283c3b:0x3e2c32;
            int drop=std::max(1,bottom-y);
            for(int dx=-175;dx<=175;dx++){
                int h=std::max(0,std::abs(dx)-68);
                int reach=std::min(drop-15,65+drop/3)+int(12*std::sin((dx+side*20)*.096f))-(h*h/74);
                if(reach<=0)continue;
                int u=x+dx;
                C body=mix(shadow,seam,std::min(.72f,.12f+std::abs(dx)/210.f));
                r.rect(u,y,1,reach,body);
                for(int bottomEdge=0;bottomEdge<24;bottomEdge++)
                    r.blend(u,y+reach+bottomEdge,1,1,body,(24-bottomEdge)/24.f);
                for(int v=0;v<reach;v+=17){
                    int col=(dx+400+(v/17%2)*15)/31;
                    int a=(dx+400+(v/17%2)*15)%31;
                    unsigned bits=hash(col+int(s.seed),v);
                    C face=mix(shadow,seam,.14f+.28f*(bits%11)*.1f);
                    if(a>1&&reach-v>=16){
                        r.rect(u,y+v,1,16,face);
                        r.pixel(u,y+v,mix(face,seam,.29f));
                        if(a==28)r.rect(u,y+v+2,1,14,mix(face,Ink,.22f));
                        if((bits%5)==1&&a>5&&a<25)r.pixel(u,y+v+(a+2)/5,seam);
                    }
                }
            }
            for(int j=-2;j<=2;j++){
                int u=x+j*23,begin=y+int(hash(j,side)%31),end=y+std::min(drop/2,145);
                int old=u;
                for(int v=begin;v<end;v++){
                    int b=u+int(7*std::sin((v-y)*.051f+j));
                    C hue=garden?0x385041:iron?0x49323a:0x473346;
                    r.rect(b,v,2,1,hue);r.pixel(old,v,shadow);
                    if(v%17==0)r.line(b,v,b+5,v+4,hue);
                    old=b;
                }
            }
            if(iron){
                int a=x+(side?22:-22),b=y+52;
                float phase=g.time*(side?-.2f:.2f)+i;
                C metal=mix(seam,rim,.27f);
                for(int p=0;p<45;p++){
                    float t=p*.139626f;
                    for(int h=33;h<39;h++)
                        r.line(a+int(h*std::cos(t)),b+int(h*std::sin(t)),a+int(h*std::cos(t+.141f)),b+int(h*std::sin(t+.141f)),h==38?metal:seam);
                    if(p%2==0)r.rect(a-3+int(40*std::cos(t+phase)),b-3+int(40*std::sin(t+phase)),6,6,seam);
                    if(p%5==0)for(int h=-1;h<2;h++)
                        r.line(a+h,b,a+h+int(33*std::cos(t+phase)),b+int(33*std::sin(t+phase)),metal);
                }
                r.circle(a,b,9,seam);r.circle(a,b,5,shadow);r.circle(a,b,3,metal);
            }
            auto plank=[&](int l,int top,int w,int h){
                r.rect(l-1,top-1,w+2,h+2,line);r.rect(l,top,w,h,pole);
                r.rect(l,top,w,1,rim);r.rect(l,top,1,h,rim);
                if(w>h)r.rect(l,top+h-2,w,2,mix(line,pole,.36f));
                else r.rect(l+w-2,top,2,h,mix(line,pole,.36f));
            };
            auto cable=[&](int a,int top,int end){
                r.rect(a-1,top,3,end-top,line);
                r.rect(a,top,1,end-top,0x82654d);
                for(int j=top;j<end;j+=4)r.pixel(a,j,0xbd9861);
            };
            int ceiling=y-51;
            // Bent iron frame and the two load cables are visible past the lip.
            for(int d:{-1,1}){
                int a=x+d*66;
                plank(a-4,ceiling,9,bottom-ceiling);
                for(int b=ceiling+21;b<bottom;b+=48){
                    plank(a-6,b,13,5);r.pixel(a,b+2,Gold);
                    if(b+33<bottom)for(int k=0;k<5;k++)
                        r.line(a,b+23+k,a-d*23,b+k,k==0?rim:pole);
                }
                cable(x+d*48,ceiling+8,bottom-2);
                for(int j=0;j<4;j++)r.line(a,y-20-j,x+d*37,ceiling+6-j,j==3?rim:pole);
            }
            // The profile of the hoist tells the workshops apart at a distance.
            plank(x-77,ceiling,155,7);
            for(int j=-75;j<=75;j++){
                int h=int((1.f-j*j/5625.f)*(iron?39:garden?19:27));
                int a=x+j,b=ceiling-h;
                if(!garden){
                    r.rect(a,b,1,4,line);r.pixel(a,b,rim);r.pixel(a,b+1,pole);
                    if(j%13==0){r.rect(a,b+3,2,h-2,pole);r.pixel(a,ceiling+2,Gold);}
                    if(iron&&j%4==0)r.pixel(a,b-2,rim);
                }else{
                    int z=int(2*std::sin(j*.16f));
                    int depth=6+int(hash(j,side)%5);
                    r.rect(a,b+z,1,depth,pole);r.rect(a,b+z-2,1,3,0x647155);
                    r.pixel(a,b+z-2,rim);
                    if(j%17==0)r.line(a,b+z+depth,a+3,ceiling+11,0x566b51);
                }
            }
            if(iron){
                r.circle(x,ceiling-23,12,line);r.circle(x,ceiling-23,10,rim);r.circle(x,ceiling-23,8,pole);
                diamond(r,x,ceiling-23,5,guide);diamond(r,x,ceiling-23,3,line);
            }
            if(garden)for(int d:{-1,1})for(int j=0;j<81;j++){
                int u=x+d*68+int(6*std::sin(j*.12f)),v=ceiling+j;
                r.rect(u-1,v,3,1,0x465440);if(j%6==0){
                    r.line(u,v,u-6*d,v-5,0x95a45f);r.line(u,v+1,u-5*d,v-2,0x71764e);
                    if(j%3==0&&j%5==2)diamond(r,u,v,2,guide);
                }
            }
            for(int dx=-72;dx<72;dx++){
                int u=x+dx;
                int h=5+int(std::abs(dx)/22)+int(hash((dx+72)/8,side)%3);
                r.rect(u,y,1,h+1,line);r.rect(u,y,1,h,dx%9?pole:line);
                r.rect(u,y,1,2,mix(rim,guide,(dx%9)*.02f+.13f));
                if(dx%9==2)r.pixel(u,y+4,rim);
            }
            for(int k=0,v=y+48;v<bottom;k++,v+=48){
                int d=(k+s.theme+side)%2?1:-1;
                int a=x+d*39;
                // Four tiles attach to the upright. A scalloped underside,
                // pins and a climbing line keep the tips easy to judge.
                a=x+d*40;
                for(int j=-32;j<32;j++){
                    int t=(d*j)+32;
                    int h=2+t*t/432+int(hash(j/7,k)%3);
                    r.rect(a+j,v,1,h+2,line);
                    r.rect(a+j,v,1,h,pole);
                    r.pixel(a+j,v,mix(rim,guide,t%8*.044f+.26f));
                    if(j%8==0)r.pixel(a+j,v+2,rim);
                    if(garden&&t%18==0){
                        int w=6+int(hash(k,t)%13);
                        r.rect(a+j,v+h,1,w,0x58704e);r.line(a+j,v+h+w,a+j+4,v+h+w-3,0x81905d);
                    }
                }
                for(int j=0;j<5;j++)
                    r.line(x+d*64,v+27-j,x+d*39,v+5-j,j==4?rim:pole);
                for(int p:{-1,1}){
                    int b=a+p*24;plank(b-1,v-9,3,12);r.pixel(b,v+3,Gold);
                }
                for(int j=-24;j<=24;j++)r.pixel(a+j,v-4-j*j/124,0x997653);
            }
            int a=x+(side?-1:1)*46;
            for(int d:{-1,1}){
                int b=x+d*48;
                r.circle(b,ceiling+6,8,line);r.circle(b,ceiling+6,6,rim);
                r.circle(b,ceiling+6,4,pole);r.circle(b,ceiling+6,2,Gold);
                r.rect(b-2,ceiling-8,5,5,pole);
            }
            plank(a-4,y-24,9,24);
            r.circle(a,y-19,12,line);r.circle(a,y-19,10,0x99623c);
            r.circle(a,y-19,8,line);
            for(int j=0;j<6;j++){
                float t=j*1.047f;
                r.line(a,y-19,a+int(10*std::cos(t)),y-19+int(10*std::sin(t)),rim);
            }
            r.circle(a,y-19,3,Gold);
            // One hanging plate identifies a required descent or a cache.
            cable(x,ceiling+8,ceiling+17);
            int sign=y-30;
            diamond(r,x,sign,10,line);diamond(r,x,sign,9,rim);
            diamond(r,x,sign,8,0x192531);
            if(treasure){diamond(r,x,sign,4,guide);diamond(r,x,sign,2,line);}
            else {
                for(int j=0;j<2;j++){
                    r.line(x-4,sign-2+j,x,sign+2+j,guide);
                    r.line(x+4,sign-2+j,x,sign+2+j,guide);
                }
            }
            r.glow(x,sign,25,guide,.18f);
            for(int v=y+18;v<bottom;v+=144){
                int p=x-57+(side?114:0);
                r.rect(p-4,v,9,16,line);r.rect(p-2,v+2,5,11,guide);
                r.rect(p,v+2,1,11,White);r.rect(p-5,v-1,11,3,rim);r.rect(p-5,v+13,11,3,rim);
                r.glow(p,v+7,38,guide,.23f);
            }
        }
    }
}
