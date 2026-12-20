    void skyline(){
        if(cy>=0)return;
        float altitude=std::clamp(-cy/670.f,0.f,1.f);
        C cloud=mix(soul?0x605ead:0x8a6073,soul?0x318ba6:k==6?0xffc777:0xda8071,altitude);
        C high=mix(0x131728,soul?0x082b4a:k==6?0x284056:0x362b53,altitude);
        int stopY=std::min(r.height,-cy+106);
        for(int j=0;j<stopY;j++){
            float sun=std::clamp(j/543.f,0.f,1.f);
            float opacity=std::clamp((-cy-j+126)/370.f,0.f,1.f);
            C bank=mix(high,cloud,sun*sun);
            if(opacity>.98f)b(0,j,r.width,1,bank);
            else r.blend(0,j,r.width,1,bank,opacity);
        }
        // At the very top the fog parts under the player, showing the
        // silhouettes of the other six signal towers between cloud bands.
        if(altitude>.31f){
            C shadow=mix(high,cloud,.49f);
            int floor0=int(590-altitude*143+807.f*std::max(0.f,.71f-altitude));
            int from=cx/598;
            for(int j=from-2;j<=from+8;j++){
                int a=j*172-int(cx*.289f);
                if(!on(a,100))continue;
                int h=39+int(hash(j,14)%108);
                for(int s:{-1,0,1}){
                    int dx=a+s*29,e=floor0-(s?h*3/5:h);
                    C c=mix(shadow,high,(hash(j,19)%5)*.03f);
                    b(dx-11,e,23,floor0-e+24,c);
                    fill(c,{{dx-15,e},{dx,e-(s?30:57)},{dx+16,e}});
                    b(dx-13,e+11,27,2,c);
                    for(int m=0;m<3;m++)b(dx-6+m*5,e+4,2,5,mix(c,amber,.26f));
                    if(s==0){
                        b(dx,e-72,1,21,c);seg(dx-5,e-62,dx+5,e-62,c);
                        p(dx,e-72,pale);
                    }
                    if(j%2==0)b(dx-19,e+33,41,8,c);
                }
                rope(a,floor0-h,a+172,floor0-29,32,shadow);
            }
            // Broad cumulus heads. The round tops are broken with ledges
            // of vapour and thin finite highlights on the sunward side.
            for(int layer=0;layer<3;layer++){
                int y0=floor0+layer*38;
                int scroll=int(cx*(.21f+.17f*layer)+t*(2.3f+layer));
                int seed=scroll/84;
                C air=mix(cloud,high,.27f+layer*.12f);
                for(int i=seed-2;i<seed+15;i++){
                    int a=i*84-scroll;
                    int islet=y0-int(hash(i,layer+9)%34);
                    int tall=16+int(hash(i+16,layer+8)%23);
                    for(int j=0;j<4;j++){
                        int u=a+j*26,q=islet+int(hash(i*5+j,35)%17);
                        int radius=tall+j%3*6;
                        oval(u,q,radius*3/2,radius-5,mix(air,amber,layer==0?.18f:.11f));
                        oval(u-4,q+3,radius*3/2,radius-4,air);
                        b(u-26,q,56,71,air);
                        b(u+11,q+12+(i&1)*8,11+j*4,1,mix(air,cloud,.32f));
                    }
                }
            }
        }
        for(int j=0;j<165;j++){
            unsigned seed=hash(j,51);
            int a=(int(seed%1017)-cx/13+1017)%1017-21;
            int e=int((seed>>10)%354)-88-cy/9;
            if(e<0||e> -cy-18)continue;
            C starColor=mix(high,pale,.2f+.39f*std::abs(std::sin(t*.8f+j)));
            if(seed%18==3)star(a,e,1+int(seed%2),starColor);else p(a,e,starColor);
        }
        if(altitude>.51f){
            int u=706-cx/23,v=134-int(cy*.074f);
            int radius=47+int(15.f*std::clamp((cx-6448)/1312.f,0.f,1.f));
            C moon=soul?0x97ffe0:0xffddb3;
            gleam(u,v,radius+96,moon,std::min(.18f,.6f*(altitude-.51f)));
            float a=std::clamp((altitude-.51f)*2.25f,0.f,.86f);
            for(int j=-radius;j<=radius;j++){
                int w=int(std::sqrt(float(radius*radius-j*j)));
                C lit=mix(moon,cloud,.05f+.109f*std::abs(j)/float(radius));
                r.blend(u-w,v+j,2*w+1,1,lit,a);
                for(int n=-w;n<w;n+=4){
                    unsigned m=hash((n+64)/8,(j+63)/7);
                    if((m&7)>4)r.blend(u+n,v+j,std::min(4,w-n),1,cloud,(m%14)*a*.011f);
                }
                if(j%9==3&&w>14)r.blend(u-w+1,v+j,4+w/3,1,pale,.35f*a);
            }
            if(soul){
                rim(u,v,98,34,mix(high,moon,std::min(.57f,a)),1,-19);
                rim(u,v,109,32,mix(high,moon,std::min(.37f,a)),1,-21);
                for(int j=-1;j<=1;j++)star(u+j*91,v-19*j,3,mix(high,moon,a));
                for(int m=0;m<7;m++)if(loft::received(g,m)){
                    float angle=t*.083f+6.2831853f*m/7;
                    int nx=u+int(99*std::cos(angle)),ny=v+int(34*std::sin(angle))-19*(nx-u)/99;
                    diamond(r,nx,ny,5,iron);diamond(r,nx,ny,3,0xffcb66);star(nx,ny,2,pale);
                    gleam(nx,ny,15,amber,.22f);
                }
            }
        }
        if(!soul){
            // Slivers of birds wheeling over the bastions.
            int height0=107-cy/16;
            for(int i=0;i<14;i++){
                int a=((314+i*21+int(t*21)-cx/6)%1187+1187)%1187-78;
                int e=height0+int(hash(i,22)%35)+i*3;
                if(e> -cy-10)continue;
                int wave=int(std::sin(t*4+i*2.16f)*4);
                pen(0x201a31,{{a-7,e+wave},{a-3,e-2},{a,e},{a+3,e-3},{a+7,e+wave-1}});
            }
        }else{
            // In the other world the sea ran across the rooftops. The
            // stranded ships have their water back and the fish swim above.
            for(int j=0;j<4;j++){
                int a=(int(t*17)+j*337-cx/3+3381)%1127-70;
                int e=242+int(std::sin(t*.63f+j*2)*22)+j*25-cy/9;
                if(e< -cy+37)airship(a,e,1,0x222749,0x405184,0x86c7dc);
            }
            for(int j=0;j<6;j++){
                int a=int(hash(j,97)%771)-cx/7;
                int e=37+j*25-cy/17;
                if(e> -cy)continue;
                for(int i=0;i<120;i++){
                    int nx=(a+i+1071)%1048;
                    int ny=e+int(std::cos(t*.69f+(nx+cx/7)*.093f+j)*6)+i/7;
                    r.blend(nx,ny,1,1,0x97f7e2,std::min(i,119-i)*.009f);
                }
            }
        }
        // Seal the high road just as on the pavement. A physical gate is
        // visible well before the kite reaches it, even at the top boundary.
        for(int col:{158,318,442,478}){
            int u=col*16-cx;
            if(!on(u,40)||!g.tileSolid(g.room().at(col,0),soul))continue;
            int len=std::min(566,18-cy);
            if(len<=0)continue;
            r.blend(u-2,0,36,len,iron,.63f);
            for(int i=-cy%51-53;i<len;i+=51){
                pen(dust,{{u,i},{u+31,i+23},{u,i+51}},3);
                pen(trim,{{u+31,i},{u,i+23},{u+31,i+51}},2);
                diamond(r,u+16,i+12,4,iron);diamond(r,u+16,i+12,2,amber);
            }
        }
    }
