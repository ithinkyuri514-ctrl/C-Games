    void objects(Scrawl& f,C night,C plum,C sienna,C oak,C light,C sun,C rose,C sea,C sky,C ice){
        switch(k){
        case 4:{
            for(int j=0;j<3;j++){
                int a=-33+6*j,e=14-10*j;
                f.seg(a,e,a+41,e-9,night,11);f.seg(a,e-1,a+41,e-10,j?oak:sienna,8);
                f.seg(a,e-3,a+41,e-12,light,1);f.b(a+4,e-5,2,7,plum);f.b(a+31,e-11,2,7,plum);
                f.oval(a+40,e-10,4,5,light);
                f.seg(a+41,e-10,a+53,e-13,sea,4);f.seg(a+41,e-11,a+53,e-14,ice);
            }
            f.fill(night,{{-37,19},{10,7},{31,4},{39,11},{20,21},{-28,32}});
            f.fill(oak,{{-37,18},{-2,10},{2,22},{-32,29}});
            f.seg(-33,19,-1,11,light,2);
            f.fill(sky,{{1,10},{31,5},{39,10},{29,16},{3,21}});
            f.pen(sun,{{39,10},{25,16},{3,20}},2);
            for(int n=0;n<3;n++)f.seg(-8+n*3,10,-5+n*3,22,n%2?sun:sea,2);
            f.pen(plum,{{-26,20},{-22,19},{-17,22},{-23,23},{-25,21}});
            f.seg(-22,16,-20,25,plum);
            if(pencil)f.star(34,13,4,sun);
            break;}
        case 5:
            for(int j=0;j<=int(pencil);j++){
                int a=-j*12,e=-j*21+9;
                for(int s:{-1,1})for(int n:{-1,1}){
                    int x0=a+26*s+7*n,v=e+n*7;
                    f.b(x0-2,v-15,5,28,night);f.b(x0-1,v-15,3,25,oak);f.oval(x0,v-16,3,3,light);
                }
                f.fill(plum,{{a-35,e-10},{a+21,e-10},{a+34,e+6},{a+33,e+11},{a-22,e+11},{a-35,e-4}});
                f.fill(sun,{{a-35,e-9},{a+21,e-10},{a+35,e+6},{a-22,e+7}});
                f.fill(j?sea:sky,{{a-16,e-10},{a+20,e-10},{a+33,e+6},{a+33,e+12},{a-5,e+12},{a-5,e+6}});
                f.oval(a-20,e-4,8,4,0xffd69a);f.oval(a-21,e-5,7,3,sun);
                f.pen(ice,{{a-9,e-9},{a+3,e+6},{a+3,e+10}});
                f.seg(a+1,e+6,a+29,e+6,sea);
                f.seg(a-20,e+10,a+34,e+10,oak,2);
            }
            break;
        case 6:
            f.fill(plum,{{-25,-25},{10,-31},{4,-14},{15,2},{11,17},{6,25},{-29,23},{-35,9},{-28,-8},{-17,-16}});
            f.oval(-12,4,23,19,rose);f.oval(-17,7,16,13,sienna);
            f.fill(rose,{{-16,-6},{-26,-28},{6,-30},{0,-5}});
            f.seg(-19,-14,1,-16,light,5);f.seg(-18,-14,4,-15,sienna);f.oval(-11,-27,16,4,night);
            f.pen(light,{{3,-16},{14,-12},{13,-6},{7,-6},{6,-14},{10,-5},{24,9}},2);
            for(int j=0;j<8;j++){
                int a=-11+int(hash(k,j)%43),e=9+int(hash(j,k)%18);
                f.oval(a,e,7,4,plum);f.oval(a,e-2,7,4,light);f.oval(a,e-2,4,2,oak);
                f.p(a-3,e-5,sun);
            }
            f.fill(oak,{{16,-20},{23,-14},{34,-19},{41,-10},{34,-5},{24,-6},{15,-1}});
            f.fill(light,{{16,-23},{23,-16},{34,-20},{40,-13},{34,-8},{24,-8},{15,-4}});
            f.oval(33,-14,2,2,night);
            break;
        default:{
            float roll=std::sin(t*1.3f)*(pencil?.03f:.12f);
            int dy=int(roll*52);
            f.seg(-37,-1-dy,37,-10+dy,night,14);
            f.seg(-37,-4-dy,37,-13+dy,oak,10);
            f.seg(-37,-7-dy,37,-16+dy,light,2);
            for(int s:{-1,1}){
                int off=5*s;
                int a=off-11,e=-9+2*s;
                if(!pencil&&s>0)continue;
                if(s>0){a=20;e=-14+dy;}
                C skin=s>0?light:oak;
                f.pen(plum,{{a-8,34},{a-6,e+16},{a-7,e+1},{a+8,e-2},{a+10,e+14},{a+6,33}},7);
                f.pen(skin,{{a-7,33},{a-5,e+17},{a-5,e+3},{a+6,e},{a+8,e+16},{a+4,30}},6);
                f.oval(a+1,e+11,11,10,skin);
                for(int i=-2;i<2;i++){
                    f.seg(a+5*i+2,e+5,a+5*i,e-6+std::abs(i),plum,6);
                    f.seg(a+5*i+2,e+4,a+5*i,e-6+std::abs(i),skin,4);
                    f.b(a+5*i-1,e-6+std::abs(i),3,2,sun);
                }
                f.seg(a+9,e+14,a+13,e+4,plum,6);
                f.seg(a+8,e+14,a+12,e+5,skin,4);
                f.fill(s>0?sea:plum,{{a-13,e+19},{a+9,e+16},{a+13,34},{a-18,34}});
                f.seg(a-12,e+20,a+9,e+17,s>0?ice:rose,3);
            }
        }}
    }
