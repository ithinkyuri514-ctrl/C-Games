    void colossus(int u,int v){
        tower(u,v+41,33,13);
        for(int s:{-1,1}){
            int a=u+s*72;
            plank(a,v+2,u+s*27,v+76,9);
            pennons(a,v,s,soul?glassBlue:roof,109,s+7);
            light(a-s*5,v+70,24,true,3);
        }
        C bone=soul?0x5082a7:0x998782;
        C gleam0=soul?0x87f7ea:0xf4c189;
        // A blind royal colossus. A broken finger of the upturned
        // hand follows each of the five meridians in the observatory.
        for(int h=-2;h<=2;h++){
            int a=u+h*21,e=v-138-((h+3)%4)*18;
            if(soul)e-=int(8*std::sin(t+h*2));
            int end0=a+h*13;
            pen(iron,{{u+h*9,v-7},{a,v-49},{end0,v-129},{a+h*7,e}},20);
            pen(bone,{{u+h*9,v-8},{a,v-49},{end0,v-129},{a+h*7,e}},16);
            pen(gleam0,{{u+h*9-6,v-8},{a-7,v-49},{end0-5,v-129},{a+h*7-5,e}},2);
            for(int j=0;j<3;j++){
                int dx=end0+(a+h*7-end0)*j/3,dy=v-129+(e-v+129)*j/3;
                band(dx,dy,10,trim);
            }
            pin(a+h*7,e,8,true);
        }
        for(int j=0;j<=31;j++){
            int w=49-j/2;
            b(u-w,v-26+j,2*w,1,mix(bone,iron,j*.019f));
            if(j==15)band(u,v-11,47,gleam0);
        }
        stars(u,v-104,59);
        if(soul){
            for(int j=0;j<17;j++){
                float spin=t*.31f+j*.98f;
                int a=u+int(117*std::cos(spin)),e=v-96+int(53*std::sin(spin))-int(27*std::cos(spin));
                star(a,e,j%4==0?4:2,pale);
                if(j%3==0)gleam(a,e,17,lamp,.39f);
            }
        }else{
            for(int j=-3;j<=3;j++){
                diamond(r,u+j*11,v-12,4,iron);diamond(r,u+j*11,v-12,2,gleam0);
            }
        }
        wheel(u,v+32,25,-t*.53f,trim,8);
        for(int j=0;j<3;j++)band(u,v+4+4*j,87-16*j,dust);
    }
    void orchard(int u,int v){
        // Espalier orchard grafted around a dismantled lateen sail.
        int end=gy(28);
        for(int n=-2;n<=2;n++){
            int last=u+n*9,old=v-11;
            for(int j=v+3;j<=end+22;j+=29){
                int a=u+n*(19+(j-v)/35)+int(15*std::sin((j-v)*.018f+n));
                if(j> -42&&j<r.height+69){
                    seg(last,old,a,j,iron,16);
                    seg(last-1,old,a-1,j,n%2?dust:plaster,13);
                    seg(last-5,old,a-5,j,trim,1);
                    if((j-v+26)%87==0){
                        int tail=n>0?22:-22;
                        seg(a,j,a+tail,j-24,dust,5);
                        for(int h=0;h<11;h++){
                            int x1=a+tail+int(hash(h,n)%19)-9,y1=j-19-int(hash(n,h)%15);
                            oval(x1,y1,5,3,soul?glassBlue:roof);
                        }
                    }
                }
                last=a;old=j;
            }
        }
        if(v< -123)return;
        plank(u-13,v,u-13,v-215,6);
        pennant(u-15,v-219,1,roof,72,true);
        for(int s:{-1,1}){
            int a=u+s*105;
            plank(u,v-13,a,v-35,6);
            rope(u-13,v-199,a,v-35,12,dust,2);
            for(int j=0;j<158;j++){
                int w=(105+s*13)*j/158;
                int e=v-192+j;
                if(!w)continue;
                int start=u-13+s*int(6*std::sin(t*1.5f+j*.023f));
                C fabric=mix(soul?0x83f3df:0xf9c379,dust,.2f+.16f*std::cos(j*.29f));
                if((j+17)%34<2||j>151)fabric=trim;
                b(s<0?start-w:start,e,w,1,fabric);
                p(start+w*s,e,gleamEdge);
            }
            for(int i=0;i<4;i++){
                int nx=u+s*(45+24*i),ny=v-162+i*31;
                pen(iron,{{u,v+37},{u+s*19,v-6},{nx-s*15,ny+41},{nx,ny}},10);
                pen(dust,{{u,v+37},{u+s*19,v-6},{nx-s*15,ny+41},{nx,ny}},7);
                light(nx,ny+5,36,true,3);
                for(int j=0;j<57;j++){
                    int dx=int(hash(i,j)%71)-35;
                    int dy=int(hash(j,i)%33)-16+dx*dx/116;
                    int x1=nx+dx,y1=ny+dy;
                    C leaf=mix(soul?0x456e98:0x4d6d43,iron,.21f+.011f*dy);
                    oval(x1,y1,10,6,leaf);
                    b(x1-6,y1-3,6,2,mix(leaf,soul?0xbbe6ff:0xedcf62,.44f));
                    if(j%5==0){
                        oval(x1,y1,3,3,soul?0xadeced:0xff803b);
                        if(soul)star(x1,y1,4,pale);else p(x1-1,y1-2,pale);
                    }
                }
            }
            plank(a,v-37,a,v,4);
            plank(a,v,u,v+65,7);
        }
        for(int j=0;j<53;j++){
            int a=u-97+(int(hash(j,84)%147)+int(37*std::sin(j+t*.8f)));
            int e=(int(t*37)+int(hash(j,21)%173))%173;
            b(a+e/2,v+(soul?-e:e-164),j%2+2,2,soul?lamp:0xfcb879);
        }
        for(int j=0;j<3;j++)band(u,v+5+j*4,107-13*j,dust);
    }
    void station(int u,int v){
        switch(k){
            case 0:
                for(int s:{-1,1}){
                    int a=u+s*73,e=gy(12);
                    if(e<0)break;
                    int mid=v+45+(e-v-45)/2;
                    int swing=int(13*std::sin(t*.67f))+s*39;
                    pen(iron,{{a,v+45},{a+swing,mid},{a-s*18,e}},3);
                    pen(trim,{{a,v+45},{a+swing,mid},{a-s*18,e}});
                    for(int n=0;n<6;n++){
                        int y0=mid+(e-mid)*n/6;
                        int x0=a+swing-(s*18+swing)*n/6;
                        if(y0< -42||y0>r.height+12)continue;
                        light(x0,y0,13,soul||n%3==0,3);
                    }
                }
                if(v> -116)frigate(u,v);
                break;
            case 1:rookery(u,v);break;
            case 2:library(u,v);break;
            case 3:belfry(u,v);break;
            case 4:copper(u,v);break;
            case 5:colossus(u,v);break;
            default:orchard(u,v);
        }
        int w=path.nest.radius*16+8;
        if(v>=-19&&v<r.height+8){
            for(int s:{-1,1}){
                int a=u+(w-6)*s;
                b(a-2,v-16,5,16,iron);pin(a,v-16,3,true);
            }
            band(u,v,w,pale);
            for(int j=-w+4;j<w;j+=13)b(u+j,v+2,2,2,amber);
        }
    }
