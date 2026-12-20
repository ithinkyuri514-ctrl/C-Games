    // From far away the empty arches read as the sockets of a crown.
    // In the other sky the arches are broken; the points orbit the hole.
    void lastKeep(int u,int v,bool east){
        C nightMetal=soul?0x173454:0x32233d;
        C gilding=soul?0x8edadb:0xb08765;
        int n=east?3:2;
        int w=east?62:55;
        int m=v-(east?76:53);
        bool vacant=g.save.bosses[2];
        if(!soul){
            for(int j=-2;j<=2;j++){
                int a=u+j*w/3;
                wall(a,v,13,v-m-6-6*std::abs(j),4+j);
                glass(a,v-9,6,v-m-26-6*std::abs(j),!vacant&&j%2==0,true);
            }
            rim(u,m+7,w-13,32,iron,8,0,32,64);
            rim(u,m+7,w-13,32,gilding,4,0,32,64);
            rim(u,m+7,w-13,32,iron,2,0,32,64);
            oval(u,m+7,25,24,iron);rim(u,m+7,22,21,trim,2);
            for(int j=0;j<7;j++){
                float angle=j*.897598f-1.57079f;
                int dx=int(17*std::cos(angle)),dy=int(17*std::sin(angle));
                diamond(r,u+dx,m+7+dy,4,gilding);p(u+dx,m+7+dy,iron);
            }
            if(!vacant)pin(u,m+7,6,true);
            for(int j=-n;j<=n;j++){
                int nx=u+w*j/n;
                int bottom=v-11;
                int top0=m-(j==0?41:22)-int(21*std::abs(j)/n);
                int radius=j==0?17:10;
                for(int i=0;i<2;i++){
                    int a=radius-4*i;
                    int b0=bottom-5*i;
                    if(j==0)b0=m-15;
                    fill(i?nightMetal:iron,{{nx-a,b0},{nx-a,m-3},{nx+j*3,top0+i*4},{nx+a,m-2},{nx+a,b0}});
                    if(j)seg(nx-a+1,b0,nx-a+1,m-1,gilding);
                }
                pen(gilding,{{nx-radius+2,m-3},{nx+j*3,top0},{nx+radius-2,m-4}},2);
                for(int a:{0,1})band(nx,m-3+6*a,radius+1,trim);
                if(j)diamond(r,nx,m+15,5,gleamEdge);
                int tip=top0-12;
                seg(nx+j*3,top0,nx+j*3,tip,trim,3);
                pin(nx+j*3,tip,3,!vacant);
                if(std::abs(j)==n){
                    int s=j>0?1:-1;
                    pennant(nx+j*3,tip,s,0x6c153b,64,true);
                    pennons(nx,v+4,s,0x4d1f44,east?98:51,s+7);
                    light(nx+s*9,v+5,24,!vacant,3);
                }
            }
            band(u,v-7,w+6,gilding);band(u,v-3,w+3,trim);
        }else{
            int ny=m+8;
            oval(u,ny,36,36,iron);
            rim(u,ny,37,37,glassBlue,2);
            rim(u,ny,30,30,0x4a5c8a);
            for(int j=0;j<7;j++){
                float phi=j*.897598f+t*.31f;
                int a=int(44*std::cos(phi)),h=int(44*std::sin(phi));
                int tip=2+int(7*std::sin(t*1.83f+phi*2));
                int dx=u+a*(14+tip/2)/9,dy=ny+h*(14+tip/2)/9;
                fill(nightMetal,{{u+a+h/4,ny+h-a/4},{dx,dy},{u+a-h/4,ny+h+a/4}});
                pen(gilding,{{u+a+h/4,ny+h-a/4},{dx,dy},{u+a-h/4,ny+h+a/4}});
                if(!vacant)star(dx,dy,3,amber);
            }
            if(!vacant){
                rim(u,ny,25,9,lamp);
                oval(u,ny,7,15,glassBlue);oval(u,ny,3,11,lamp);
                gleam(u,ny,38,lamp,.29f);
            }else{
                railFish(u,ny+int(7*std::sin(t)),1,1,glassBlue,amber);
            }
        }
    }
