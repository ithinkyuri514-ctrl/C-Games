    void mint(int u,int v,int high){
        for(int j=-1;j<=1;j++){
            int a=u+j*3;
            int nx=a+4*j+int(std::sin(t*1.57f+j)*2),tip=v-high+j*4;
            seg(a,v-5,nx,tip,0x457862,2);
            for(int i=0;i<3;i++){
                int s=i%2?-1:1;
                fill(i==2?0x335550:0x418469,{{nx,tip+5*i},{nx+3*s,tip+5*i-4},{nx+10*s,tip+5*i-5},{nx+6*s,tip+5*i}});
                seg(nx,tip+5*i,nx+7*s,tip+5*i-3,0x96c273);
                if(j==1&&dusk)p(nx,tip-1,honey);
            }
        }
        fill(line,{{u-12,v-14},{u+12,v-14},{u+9,v},{u-7,v}});
        fill(clay,{{u-10,v-11},{u+9,v-11},{u+6,v-1},{u-6,v-1}});
        b(u-11,v-13,23,4,red);b(u-10,v-13,20,1,peach);
        seg(u-7,v-9,u-5,v-3,orange,2);p(u-6,v-9,honey);
        seg(u+6,v-8,u+5,v-2,wood,2);
    }
    void picture(){
        C sea=dusk?0xe77852:today?0x56809c:0x356585;
        b(318,31,145,103,line);
        for(int i=0;i<83;i++)b(324,34+i,130,1,mix(dusk?0x593357:0x19204b,sea,i/83.f));
        int u=dusk?361:408;
        oval(u,67,19,19,dusk?0xffc86c:0xf0e5cc);
        if(!dusk)oval(u-5,63,17,16,today?0x314669:0x294367);
        Scrawl::gleam(u,65,29,dusk?orange:0x9fcfef,.36f);
        for(int j=0;j<37;j++)p(324+int(hash(j,13)%130),36+int(hash(73,j)%32),j%6?0x9b9bef:honey);
        for(int j=0;j<13;j++){
            int a=324+10*j,h=91-int(hash(j+22,71)%16);
            b(a,h,10,102-h,dark);
            fill(plank,{{a-2,h},{a+5,h-11},{a+11,h}});
            if(j==3||j==6||j==10){
                rail(a,h-15,9,15,dark);b(a+2,h-13,3,6,edge);
                fill(line,{{a-2,h-15},{a+4,h-39},{a+11,h-15}});
                seg(a+5,h-39,a+11,h-15,dusk?peach:0x759bc3);
                b(a+5,h-41,1,5,gleam);
                if(!today)b(a+6,h-42,4,2,red);
            }
            for(int n=0;n<2;n++)if(hash(n,j)%4)b(a+6*n,h+2,2,4,j%3==0?edge:gleam);
        }
        for(int j=0;j<13;j++)b(324,98+j,130,1,j%3?mix(sea,dark,.53f):plank);
        for(int j=0;j<16;j++)b(u+int(std::sin(t+j*2)*9)-7,98+j%12,3+j%9,1,j%4?sea:edge);
        for(int j=0;j<4;j++){
            int x0=325+j*43;
            rail(x0,31,5,84,plank);b(x0+4,32,1,79,dusk?0xff8450:0x77b2c6);
            if(j<3){
                pen(dark,{{x0,61},{x0+25,37},{x0+42,61}},2);
                pen(gleam,{{x0,60},{x0+24,36},{x0+43,61}});
            }
        }
        for(int j:{31,59,87,112})rail(323,j,137,4,plank);
        rail(311,114,158,9,dark);rail(316,114,149,3,trim);
        for(int j=0;j<3;j++){
            int a=323+j*59;
            rail(a,124,8,13,plank);seg(a+3,137,a+13,124,dark,4);nail(a+3,126);
        }
        if(today){
            for(int j=0;j<3;j++)mint(364+34*j,113,22+j*3);
        }else{
            b(405,112,22,2,wood);
            pen(peach,{{406,112},{406,109},{413,108},{416,111},{426,111}});
            p(409,110,honey);
        }
        // Tucked drapes with separately animated tails.
        for(int s:{-1,1}){
            int a=s<0?319:458;
            int drift=int(std::sin(t*1.52f+s)*3.f);
            for(int j=0;j<26;j++){
                int nx=a+s*(j-18);
                int h=73-j+int(3*std::cos(j*.63f));
                seg(nx,26,a+s*(j/2+5),h,mix(today?0x7a445a:0x85333c,dark,.49f+.43f*std::cos(j*.63f)),2);
            }
            for(int j=0;j<13;j++){
                int end=143+int(std::cos(j*.8f+t)*4);
                int x0=a+s*(3+j);
                seg(x0,63,x0+s*j+drift,end,j%3?dark:plank,3);
                p(x0+s*j+drift,end,edge);
            }
            seg(a+s*3,68,a+s*17,66,gleam,4);seg(a+s*2,67,a+s*16,65,edge);
        }
        rail(306,23,169,6,plank);
        if(!dusk)for(int j=0;j<35;j++){
            int nx=328+int(hash(j,27)%122),ny=34+int(std::fmod(t*(41+j%26)+hash(j,7)%78,72.f));
            seg(nx,ny,nx-1,ny+4,j%5==1?0x8093b0:0x475a83);
        }
    }
    void cabinet(){
        for(int j=0;j<2;j++){
            int v=63+j*26;
            for(int i=0;i<5;i++){
                int u=223+i*16,h=7+int(hash(i,j)%7);
                C glaze=i%2?0x3d535f:wood;
                oval(u,v-8,7,7,dark);oval(u,v-8,6,6,glaze);
                b(u-4,v-h-5,8,h+3,glaze);
                b(u-5,v-h-5,10,2,gleam);
                b(u-4,v-10,9,1,trim);b(u-4,v-9,2,5,gleam);
                p(u-3,v-11,edge);
            }
            rail(212,v,84,6,plank);nail(219,v+3);nail(287,v+3);
        }
        // Chimney, arch over the grate and the little copper kettle.
        b(134,28,66,123,dark);
        for(int j=0;j<16;j++)for(int i=0;i<3;i++){
            int nx=137+i*20+(j%2)*8,ny=32+j*7;
            b(nx,ny,17,6,mix(wood,dark,(hash(j,i)%5)*.19f));
            b(nx,ny,16,1,j%3?trim:plank);
        }
        for(int j=0;j<3;j++)rail(129+j*2,65+6*j,81-4*j,6,dark);
        oval(167,119,26,31,line);b(141,118,53,34,line);
        rail(131,150,74,6,plank);rail(140,127,53,5,trim);
        kettle(166,125,1);
        if(!today||dusk)fire(166,147);
    }
