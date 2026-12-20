    void keepsake(){
        Scrawl f{r,218,221,3,1};
        C night=0x1a1325,plum=0x692537,sienna=0xab4831,oak=0xd6763a,light=0xffbe5a,
          sun=pencil?0xc4ffec:0xffefb4,rose=0xdd5943,sea=0x2f5584,sky=0x428ca7,ice=0x77dbdf;
        f.oval(5,26,41,7,0x1f1122);
        switch(k){
        case 0:{
            // Indigo dress tunic, pins, a collar that will not stay down.
            f.fill(night,{{-37,-16},{-19,-28},{16,-28},{36,-16},{42,12},{23,29},{-21,29},{-44,19}});
            f.fill(sea,{{-35,-15},{-18,-27},{14,-27},{33,-17},{37,12},{22,26},{-20,26},{-41,17}});
            f.fill(sky,{{-32,-16},{-17,-24},{-8,-12},{-17,-4},{-21,22},{-37,16}});
            f.pen(ice,{{-40,14},{-34,-15},{-19,-24},{3,-9},{22,-20},{34,-16}},2);
            f.pen(night,{{-28,-11},{-22,-6},{-19,19},{-13,25}},3);
            f.pen(night,{{21,-10},{18,3},{22,24}},3);
            f.pen(light,{{26,-16},{32,-8},{26,-4},{30,1},{25,8}});
            f.oval(0,-25,17,7,night);f.oval(0,-27,17,5,0x26789b);f.oval(0,-26,13,4,night);
            f.fill(0x1c3855,{{-17,-29},{-13,-18},{2,-12},{1,28},{12,28},{8,-12},{17,-18},{16,-30},{10,-24},{0,-20},{-11,-24}});
            f.pen(ice,{{-17,-29},{-14,-18},{3,-12},{4,23}},2);
            f.pen(light,{{-14,-17},{-6,-13},{-18,-9},{-29,-9}});
            f.pen(ice,{{17,-29},{15,-19},{5,-11}});
            for(int j=0;j<4;j++){
                f.b(0,-9+j*10,11,2,night);f.b(-1,-10+j*10,11,1,light);
                f.oval(6,-9+j*10,2,2,oak);f.p(6,-10+j*10,sun);
            }
            f.seg(-14,25,19,25,sky);
            if(pencil)for(int n=0;n<12;n++)f.oval(-24+n,-21+n%7,3,2,0x3ca5cd);
            break;}
        case 1:
            for(int i=0;i<2;i++){
                int a=i*30-21,e=i*7-4;
                f.fill(night,{{a-14,e-31},{a+13,e-30},{a+8,e+2},{a+27,e+13},{a+27,e+21},{a+22,e+25},{a-14,e+26}});
                f.fill(plum,{{a-12,e-26},{a+10,e-26},{a+7,e+3},{a+24,e+14},{a+25,e+19},{a+20,e+21},{a-13,e+21}});
                f.fill(sienna,{{a-9,e-25},{a+5,e-25},{a+2,e+4},{a+17,e+17},{a+3,e+19},{a-10,e+16}});
                f.oval(a,e-29,14,5,oak);f.oval(a,e-30,11,3,night);
                f.pen(oak,{{a-12,e-23},{a+11,e-23},{a+7,e+4},{a+23,e+14}},2);
                f.pen(light,{{a-13,e+20},{a+13,e+22},{a+25,e+20}});
                f.b(a-12,e-9,21,4,night);f.b(a-9,e-10,7,6,light);f.b(a-8,e-9,5,3,plum);
                for(int j=0;j<3;j++)f.seg(a-9,e+3+j*4,a+4,e+1+j*4,plum);
                if(i==int(pencil)){
                    f.fill(sun,{{a-12,e+7},{a-4,e+6},{a+1,e+14},{a-10,e+18}});
                    for(int j=0;j<4;j++)f.b(a-11+j*2,e+8-j/2,1,2,oak);
                }
            }
            break;
        case 2:
            for(int n:{-1,1}){
                f.seg(n*21,-11,n*27,23,night,8);f.seg(n*20,-11,n*27,21,sienna,6);
                f.seg(n*20-1,-11,n*27-1,21,oak,2);
                f.seg(n*3,-8,n*6,30,night,7);f.seg(n*3,-8,n*6,28,sienna,5);
                f.seg(n*5,18,n*25,11,oak,3);f.seg(n*5,17,n*25,10,light);
            }
            f.oval(0,-9,33,13,plum);f.oval(0,-14,33,13,oak);f.oval(0,-15,29,10,light);
            for(int j=0;j<13;j++){
                int a=int(hash(j,31)%31)-21;
                f.seg(a,-21+j,a+11,-22+j,oak);
            }
            f.fill(night,{{19,-8},{26,-12},{24,-6},{29,-4},{19,2}});
            f.pen(sun,{{19,-8},{24,-13},{24,-7}});
            if(pencil){
                f.b(-20,-26,34,17,0xe9d396);f.b(-18,-21,25,1,plum);
                for(int j=0;j<5;j++)f.b(-17+j*5,-17,3,1,plum);
                f.seg(5,-10,22,-34,sky,2);
            }
            break;
        case 3:
            f.oval(13,8,26,13,sienna);f.oval(11,5,26,13,oak);f.oval(10,3,24,12,light);
            for(int j=0;j<4;j++)f.pen(oak,{{1+j*8,11},{-7+j*8,2},{-4+j*8,-6}},3);
            f.oval(-11,6,23,20,sea);f.oval(-13,6,22,16,sky);
            f.oval(-11,-3,25,13,sun);f.oval(-11,-3,23,11,sienna);f.oval(-11,-1,21,8,oak);
            for(int j=0;j<9;j++){
                int a=int(hash(5,j)%31)-15,v=int(hash(j,6)%9)-2;
                f.b(a-11,v,4,2,j%2?0x565331:light);
            }
            f.seg(-8,4,17,-19,plum,4);f.seg(-8,2,19,-19,light,3);
            f.oval(-9,2,6,3,oak);
            for(int j=0;j<3;j++)for(int n=0;n<17;n++){
                int a=-26+9*j+int(4*std::sin(t*2+.27f*n+j));
                if((n+int(t*7)+j)%10<7)f.b(a,-11-n,1,2,pencil?ice:0xffc378);
            }
            break;
        default:objects(f,night,plum,sienna,oak,light,sun,rose,sea,sky,ice);
        }
        if(pencil){
            for(int j=0;j<27;j++){
                int x0=int(hash(j,k)%80)-40;
                int y0=36-((int(t*16)+int(hash(k,j)%76))%76);
                if(std::abs(x0)>20||std::abs(y0)>19)f.star(x0,y0,j%6==0?2:1,ice);
            }
        }
    }
    #include "render_roof_objects.inc"
