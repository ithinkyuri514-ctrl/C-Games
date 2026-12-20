    void fire(int u,int v){
        for(int j=0;j<3;j++){
            int x0=u-18+11*j;
            seg(x0,v-1,x0+12,v-3,red,5);
            seg(x0,v-4,x0+11,v-5,orange,1);
        }
        for(int j=-4;j<=4;j++){
            int a0=u+j*4;
            int h=17-int(std::abs(j)*2.2f)+int(std::sin(t*4+j*2)*3);
            int x1=a0+int(3*std::cos(t*5+j*1.3f));
            fill(j%2?clay:orange,{{a0-4,v-3},{x1,v-h},{a0+3,v-2}});
            fill(gold,{{a0-2,v-3},{a0,v-h/2-2},{a0+3,v-3}});
        }
        gleamFire(u,v-13);
    }
    void gleamFire(int u,int v){
        Scrawl::gleam(u,v,49,0xff6530,.44f+.065f*std::sin(t*3.7f));
        Scrawl::gleam(u,v+8,24,gold,.21f);
    }
    void steam(int u,int v,float clock,C c,float strength=1.f){
        for(int j=0;j<3;j++){
            for(int i=0;i<int(24*strength);i++){
                int q=(int(clock*16)+i+j*13)%31;
                if(q>=23)continue;
                int x0=u+(j-1)*4+int(std::sin(q*.23f+j+clock*1.7f)*(2+.09f*q));
                r.blend(tx(x0),ty(v-q),z+q*z/11,z,c,(1-q/23.f)*.46f);
            }
        }
    }
    void kettle(int u,int v,int size){
        Scrawl f{r,tx(u),ty(v),size*z,1};
        f.pen(line,{{-12,-19},{-10,-31},{-7,-34},{5,-34},{11,-29},{12,-16}},3);
        f.pen(gleam,{{-11,-18},{-10,-30},{-7,-33},{6,-33},{11,-29},{12,-15}});
        f.pen(line,{{9,-8},{17,-13},{21,-22},{26,-24}},5);
        f.pen(clay,{{9,-8},{17,-13},{21,-22},{26,-24}},3);
        f.pen(peach,{{11,-10},{16,-14},{20,-23},{26,-25}});
        f.oval(0,-12,16,12,line);f.oval(0,-11,14,10,wood);
        f.oval(-2,-13,11,7,clay);f.oval(-5,-15,6,5,orange);
        f.oval(-8,-15,2,2,honey);f.b(-12,-4,23,2,trim);f.b(-12,-3,15,1,edge);
        f.b(-11,-22,22,3,red);f.b(-10,-22,19,1,gold);f.oval(0,-24,3,2,trim);f.p(0,-25,honey);
        if(!today||dusk)steam(u+26*size,v-25*size,t,0xffecd4);
    }
    void cup(int u,int v,int dir,bool hot){
        Scrawl f{r,tx(u),ty(v),3,dir,2};
        f.pen(line,{{6,-8},{11,-9},{14,-8},{13,-4},{10,-2},{6,-3}},3);
        f.pen(0x80aaaa,{{6,-8},{11,-9},{14,-8},{13,-4},{10,-2},{6,-3}});
        f.fill(line,{{-10,-12},{10,-12},{8,-3},{6,1},{-7,1},{-9,-5}});
        f.fill(0x547287,{{-9,-11},{9,-11},{6,-2},{-6,-1}});
        f.fill(0x87aaa5,{{-9,-10},{0,-10},{-1,-1},{-6,-1}});
        f.b(-8,-5,15,2,0x295065);f.b(-6,-8,2,5,0xffdfaa);
        f.oval(0,-11,10,3,line);f.oval(0,-11,9,2,0xecc489);
        f.oval(0,-11,8,1,0x502437);f.b(-5,-11,6,1,orange);f.p(3,-11,honey);
        if(hot)steam(u,v-10,t,0xffe7c5,.71f);
    }
    void passCup(float phase,bool again){
        palette(false,false);
        b(0,0,480,225,0x1c1121);
        for(int j=0;j<29;j++){
            int u=j*18,v=47+int(hash(j,28)%61);
            b(u,v-44,16,90,j%4?wood:plank);
            b(u,v-44,2,90,trim);
            Scrawl::gleam(u,v-38,24,j%2?clay:red,.23f);
        }
        for(int j=0;j<8;j++){
            int v=85+j*16;rail(-8,v,500,15,j%2?plank:wood);
            for(int i=0;i<31;i++)b(int(hash(i,j)%480),v+int(hash(j,i)%14),5+int(hash(i,39)%33),1,trim);
        }
        // Bowl and hands are animated on different arcs. A single bead
        // falls from the lip twice, in exactly the same place.
        // The sound cues in harbor::input fall at 1.36 and 4.73. The
        // hands settle back to the same pose as the preceding shot, even
        // at the seam of the loop. Never teleport a hot cup across the frame.
        float clock=std::fmod(phase,3.37f);
        float smooth=again?.68f+.32f*acting::hold(clock,0,.89f,1.64f,3.37f):
                           .68f*acting::ease(phase,.08f,3.99f);
        float drop=acting::linear(clock,1.05f,1.36f);
        float hot=again?acting::hold(clock,1.36f,1.54f,2.07f,3.37f):0;
        int u=312-int(79*smooth),v=116-int(18*std::sin(3.1415f*smooth));
        int dx=-int(58*hot)-int(57*(1.f-smooth));
        oval(u+13,145,70,8,dark);
        Carving hand{{r,tx(-33+dx),ty(90+int(14*hot)),2,1}};
        hand.open(1+int(8*hot),true,false);
        Scrawl tang{r,tx(u+40),ty(v-30),2,1};
        constexpr C chestnut=0x713141,apricot=0xdb7053,firelight=0xffc87c;
        // Her far fingers go through the eye of the handle. The near
        // knuckles, thumbnail and wrist are in front of the porcelain.
        tang.fill(0x391832,{{5,-25},{24,-25},{44,-19},{89,-37},{95,15},{52,17},{44,23},{12,22},{1,17}});
        tang.fill(0xcf6548,{{7,-23},{26,-22},{43,-17},{75,-22},{80,9},{39,19},{12,20},{3,11}});
        tang.fill(line,{{48,-26},{251,-84},{269,48},{104,23},{64,29}});
        tang.fill(0x19344b,{{51,-23},{250,-78},{271,42},{97,17},{67,25}});
        tang.fill(0x285474,{{60,-20},{250,-78},{222,-38},{153,4},{82,17}});
        tang.pen(0x457485,{{60,-21},{161,-52},{204,-64}},4);
        tang.seg(103,3,212,-30,0x254460,4);
        for(int j=0;j<4;j++){
            int x1=57+j*6;
            tang.seg(x1,-25-j,x1+15,26-j,0x111933,6);
            tang.seg(x1,-24-j,x1+15,26-j,j%2?0x38878c:0x844142,4);
            tang.seg(x1-2,-24-j,x1+11,16-j,j%2?0x77c8b1:peach,2);
        }
        tang.oval(92,-7,7,7,line);tang.oval(92,-7,5,5,clay);tang.oval(91,-9,4,3,edge);
        // A smooth oval lip, two bands of slip and an imperfect fish
        // painted around the belly. The tea line catches the west window.
        Scrawl bowl{r,tx(u),ty(v),2,1};
        for(int i=0;i<4;i++){
            int w=63-9*i;
            C glaze=i==0?line:i==1?0x426482:i==2?0xacbdac:line;
            for(int j=-23;j<23;j++){
                float q=j/23.f;
                int x1=34+int(std::sqrt(1-q*q)*(w-32));
                bowl.b(34,j-28,x1-31,1,glaze);
            }
        }
        bowl.oval(0,-3,32,7,line);bowl.oval(0,-5,30,6,0x53708b);
        for(int i=0;i<51;i++){
            float q=i/51.f;
            int w=46-int(q*q*15),ny=i-53;
            bowl.b(-w-1,ny,2*w+3,1,line);
            for(int j=-w+2;j<w-1;j++){
                float lum=std::clamp(.1f+.74f*std::cos((j+11)*.037f)-q*.16f,0.f,.98f);
                C glaze=mix(0x1e3652,0xd4dbb2,lum);
                if(i==10||i==12||i==41||i==43)glaze=mix(0x182944,0x297081,lum);
                if(j==w-4)glaze=0x56868d;
                if(j==-w+5&&i<38)glaze=0xffcd80;
                bowl.p(j,ny,glaze);
            }
        }
        for(int n=0;n<3;n++){
            int w=n==0?48:n==1?46:41;
            bowl.oval(0,-54,w,11-n*2,n==0?line:n==1?0xeec589:0x612538);
        }
        bowl.oval(0,-53,38,5,0x8e3733);
        bowl.b(-29,-54,24,2,peach);bowl.b(-3,-53,6,2,honey);
        bowl.pen(0x315268,{{-18,-26},{-11,-34},{-4,-34},{6,-28},{16,-31},{12,-26},{15,-21},{6,-24},{-4,-18},{-11,-18},{-18,-26}},2);
        bowl.oval(-10,-27,2,2,0x304a64);bowl.p(-11,-28,honey);
        for(int j=0;j<3;j++)bowl.seg(-4+4*j,-31+j*2,-7+4*j,-23,0x49606e);
        bowl.b(-36,-44,4,10,honey);bowl.b(-33,-33,2,4,peach);
        steam(u-7,v-63,t,0xffe7c5);steam(u+9,v-64,t+.6f,0xffe7c5);
        for(int j=3;j>=0;j--){
            int ny=-8+j*8;
            int start=11+(j==3?7:j>0?3:0);
            tang.pen(0x471a2a,{{40,ny-1},{27,ny+1},{start,ny-1},{start-1,ny-3}},10);
            tang.pen(j==3?0xbe5342:apricot,{{41,ny-1},{28,ny+1},{start,ny-1},{start,ny-3}},7);
            tang.pen(firelight,{{33,ny-2},{22,ny-3},{start,ny-5}},2);
            tang.seg(start-1,ny-2,start+3,ny-1,0xffae72,4);
            tang.seg(26,ny-3,26,ny+1,chestnut);
        }
        tang.pen(chestnut,{{39,-11},{21,-17},{1,-21},{-4,-20}},12);
        tang.pen(apricot,{{42,-12},{21,-19},{-2,-22}},9);
        tang.pen(firelight,{{40,-16},{21,-23},{-1,-26}},3);
        tang.seg(-3,-23,2,-22,0xffbe8a,6);tang.seg(-2,-25,3,-24,honey);
        tang.pen(chestnut,{{14,-22},{12,-20},{12,-17}});
        if(again&&clock>=.95f&&clock<=1.36f){
            int nx=u-48-int(drop*7),ny=v-53+int(drop*drop*56);
            oval(nx,ny,3,4,clay);oval(nx,ny-1,2,2,orange);p(nx-1,ny-3,honey);
        }
        if(clock<1.56f&&hot>0&&hot<.97f)for(int j=0;j<6;j++){
            float phi=3.14f+j*.55f;
            int nx=179+int(22*std::cos(phi)*hot);
            int ny=119+int(12*std::sin(phi)*hot);
            b(nx,ny,2,2,edge);
        }
        Scrawl::gleam(222,89,117,0xff7736,.2f);
    }
