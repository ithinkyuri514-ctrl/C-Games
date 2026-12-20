    void antea(){
        C hair=0x345472,ribbon=0xe77b7a;
        d=-d;
        // Clerk's high knot. A second bone pin, cut to match Lys's.
        oval(-22,-31,16,17,ink);oval(-20,-32,15,14,hair);
        for(int j=0;j<4;j++)pen(j%2?sea:depth,{{-34,-21},{-31+j*4,-43},{-16,-43+j*4},{-11,-30}},2);
        oval(-6,-14,26,26,ink);
        d=-d;
        coat(0x225263,0x486a76,0x80dcc8,true);
        clerk();
        d=-d;
        fill(ink,{{-29,24},{-32,-18},{-22,-32},{-5,-43},{11,-38},{22,-30},{26,-12},
                  {20,-13},{15,-22},{7,-18},{-4,-13},{-14,-6},{-21,-5},{-21,13}});
        fill(hair,{{-25,13},{-29,-15},{-20,-30},{-2,-39},{13,-34},{21,-27},{22,-18},
                   {14,-24},{-3,-16},{-14,-10},{-20,-11}});
        pen(0x77b6b4,{{-25,-5},{-19,-20},{-1,-26},{9,-32}},3);
        pen(sea,{{-28,2},{-24,-20},{-15,-28},{2,-36}});
        pen(ink,{{12,-25},{1,-18},{-12,-17},{-14,-9},{-11+air,8},{-13+air,13}},3);
        pen(sky,{{-16,-4},{-13,9},{-16+air,15}});
        seg(-37,-24,-9,-32,bone,2);pearl(-33,-25,3,ribbon);pearl(-26,-27,2,ribbon);
        pearl(-16,6,2,0x76b595);
        d=-d;
        handNeedle(17+air,39+wave,true);
        fill(depth,{{-44,89},{-39,64},{-12,53},{-3,56},{2,75},{-6,91}});
        fill(0x96b2ad,{{-32,59},{-8,49},{0,64},{-28,79}});
        for(int j=0;j<5;j++)seg(-30+j*5,60-j*2,-26+j*5,70-j*2,0x537887);
        ring(-22,65,5,ribbon);ring(-17,60,5,ribbon);
        b(-21,61,4,4,ribbon);p(-21,61,bone);
        if(home){
            for(int k=0;k<12;k++)b(-29+2*k,71-k,1,2,ribbon);
        }else{
            for(int i=0;i<65;i++){
                float a=i/64.f;
                int u=-19+int(a*(45+air)),v=61+int(23*std::sin(a*3.14f)+a*(-47+wave));
                b(u,v,2,2,ribbon);
            }
        }
    }
    void loan(){
        C metal=0x556e94,light0=0x9bb4ce;
        coat(0x374564,0x263758,0x7e95bc);
        oval(5,-13,28,31,ink);
        youngGuard();
        d=-d;
        fill(ink,{{-35,16},{-34,-27},{-20,-40},{-1,-45},{20,-37},{29,-21},{27,-9},
                  {15,-11},{4,-12},{-10,-9},{-18,4},{-16,23},{-29,29}});
        fill(metal,{{-32,9},{-32,-18},{-21,-35},{-4,-42},{13,-36},{25,-22},{24,-13},
                    {9,-16},{-16,-11},{-21,7},{-20,22},{-25,27}});
        for(int k=-2;k<=2;k++){
            int a=k*9;
            pen(k%2?light0:depth,{{a/3-4,-41},{a,-30},{a+1,-13}},2);
        }
        pen(ink,{{-40,-9},{-15,-15},{17,-18},{38,-12}},11);
        pen(metal,{{-40,-10},{-16,-16},{17,-19},{38,-13}},7);
        pen(sky,{{-41,-11},{-16,-18},{17,-21},{38,-15}},2);
        pearl(-5,-34,5,0xe59d74);
        pen(ink,{{-3,-34},{-12,-46},{-17,-49},{-29+wave,-48},{-39,-37}},5);
        pen(0xac7490,{{-2,-37},{-14,-48},{-23,-50},{-35+wave,-44},{-41,-31}},4);
        for(int k=0;k<4;k++){
            int h=-9+10*k;
            seg(-30,h,-16,h+4,depth,2);pearl(-23,h,2,light0);
        }
        d=-d;
        pen(ink,{{-16,-12},{-19,-8},{-19,1},{-22,5},{-23,-6},{-18,-13}},2);
        for(int k=0;k<3;k++){
            int h=49+13*k;
            pen(ink,{{-52,h+2},{-31,h-10},{6,h+4},{33,h-8}},15);
            pen(metal,{{-53,h+1},{-31,h-9},{6,h+4},{34,h-8}},11);
            pen(light0,{{-51,h-3},{-31,h-13},{6,h},{34,h-12}},2);
            seg(2,h+3,11,h+2,sky);
        }
        pen(0x9a5773,{{-14,20},{-5,32},{12,35},{24,25}},9);
        pen(0xe47b75,{{-16,20},{-4,30},{10,32},{26,26}},2);
        seg(37,-15,27,96,ink,8);seg(37,-15,27,96,0x566080,5);seg(39,-15,29,96,sky);
        pearl(-26,59,7,gold);b(-30,58,9,1,ink);b(-28,55,1,6,ink);
        if(home)blossom(-26,59);
    }
    void sami(){
        C sea0=0x498384,haze=0x547777,light0=0xadd5af;
        oval(-7,-10,29,32,ink);
        coat(0x325764,0x426c66,light0);
        fill(0x27475c,{{-46,40},{-29,-30},{-3,-47},{19,-30},{28,5},{41,40},{5,28}});
        librarian();
        pen(ink,{{-37,48},{-23,3},{-24,-13},{-10,-30},{6,-32},{23,-19},{28,-4},{31,17}},15);
        pen(haze,{{-37,48},{-23,3},{-24,-13},{-10,-30},{6,-32},{23,-19},{28,-4},{31,17}},11);
        for(int k=0;k<3;k++)pen(k==0?light0:sea0,{{-37+k*4,44},{-24+k*3,6},{-24+k*3,-13},{-10+k*3,-28},{8,-29}});
        fill(ink,{{-23,-12},{-12,-32},{2,-39},{14,-24},{21,-13},{14,-17},{8,-24},{-4,-17}});
        pen(sky,{{-13,-23},{0,-35},{10,-30}},2);
        for(int j=0;j<3;j++)seg(-10+j*4,-10,-6+j*5,-19,depth);
        pearl(-22,7,3,0x53887f);b(-24,11,3,6,brass);
        b(-11,7,2,1,dusk);p(-8,7,dusk);
        // The last key turns edge-on and becomes a shadow in her palm
        // when its real counterpart is lifted out of the jamb.
        int u=24+wave,v=31+air;
        C a=home?0x4c7280:0xf0b26f;
        pen(ink,{{-21,31},{-3,48},{u,42}},3);pen(brass,{{-21,31},{-3,48},{u,42}});
        oval(u,v,12,12,ink);ring(u,v,10,a);ring(u,v,8,a);
        pearl(u,v+10,3,a);seg(u,v+10,u,v+44,ink,8);seg(u,v+11,u,v+42,a,4);
        seg(u+2,v+36,u+11,v+36,a,5);seg(u+1,v+42,u+9,v+42,a,4);
        if(!home){star(u-6,v-7,3,white);gleam(u-6,v-7,17,gold,.34f);}
        for(int i=0;i<3;i++){
            int l=51+i*6;
            seg(3,l+7,u-1,l,ink,7);seg(3,l+7,u-1,l,skin,4);
            seg(u-7,l+1,u-2,l,lit);
        }
        for(int k=0;k<20;k++){
            int j=(11*k+int(t*9))%27;
            p(-40+int(hash(k,3)%77),49+j,k%2?sea:light0);
        }
    }
    void physician(){
        C sage=0x679896,silver=0xa4d3c2;
        oval(-8,-15,29,29,depth);
        for(int i=-2;i<=2;i++){
            int u=18*i,h=-23-2*std::abs(i);
            pen(ink,{{u+air,95},{u-4,24},{u+7,h},{u-5,-41}},9);
            pen(lapis,{{u+air,95},{u-4,24},{u+7,h},{u-5,-41}},6);
            pen(sage,{{u-2+air,95},{u-6,24},{u+4,h},{u-7,-41}});
            for(int k=0;k<4;k++)oval(u+3*k,h+5*k,6,3,k%2?sage:depth);
        }
        coat(0x315663,0x73928b,silver);
        oldMedic();
        for(int j=0;j<16;j++){
            int u=j-8,e=std::abs(u);
            oval(-6+u*3,-36+e*2,7,5,ink);
            oval(-6+u*3,-35+e*2,6,4,j%3?sage:silver);
        }
        fill(ink,{{-23,-9},{-20,-21},{-9,-32},{14,-31},{20,-23},{21,-13},{13,-18},
                  {7,-21},{-11,-16},{-12,-6},{-17,-11}});
        fill(silver,{{-23,-13},{-20,-27},{-1,-35},{15,-30},{21,-17},{7,-24},{-11,-19},{-15,-10}});
        pen(0x417279,{{-22,-18},{-12,-24},{0,-27},{10,-26}},2);
        pen(sky,{{-21,-21},{-12,-29},{0,-32},{15,-24}},2);
        ring(-2,-4,9,0x3e6572);ring(-2,-4,8,sky);seg(-19,-4,-10,-4,silver);
        for(int i=0;i<8;i++){
            int h=i*3-24;
            seg(-15,h,-20,h+3,silver);
        }
        pen(0x4d8d87,{{-20,-5},{-14,3},{-16,8},{-10,13}},4);
        pen(ink,{{-13,13},{-4,24},{8,29},{-1,66}},14);
        pen(sage,{{-13,13},{-5,25},{8,29},{-1,66}},10);
        pen(silver,{{-14,12},{-6,25},{4,29},{-2,65}},4);
        for(int j=0;j<4;j++)seg(3+j*3,21,4+j*2,38,sky);
        for(int j=-1;j<2;j++){
            int u=-32+j*5+air;
            pen(lapis,{{u,95},{u-4,45},{u+5,12},{u,3}},4);
            seg(u-2,46,u+5,12,silver);
            for(int k=0;k<4;k++){
                int a=u+3-k*2;
                oval(a-7,15+k*9,8,3,sage);oval(a+9,18+k*9,8,4,0x5f8c89);
                if(!home&&k%3==2)blossom(a+7,10+k*9);
            }
        }
        if(home){
            for(int j=0;j<17;j++){
                int u=int(hash(j,0)%84)-43,h=-42+(int(t*14)+j*47)%134;
                oval(u+int(4*std::sin(t+j)),h,2,1,bone);
            }
        }else blossom(-26+wave,4);
        // There is a root in place of his stethoscope tube.
        pen(brass,{{27,29},{32,50},{26,59},{23,66}},3);
        pearl(23,68,9,gold);ring(23,68,6,ink);
        pen(ink,{{17,68},{20,68},{22,65},{24,71},{26,68},{29,68}});
    }
    void foundry(){
        // Amber-white heat against a scorched half apron.
        coat(0x374158,0x653f51,0x8796aa,true);
        oval(-5,-7,26,28,ink);
        smithy();
        C cap=0x3b334b,amber=0xeb905e,soot=0x3b3c50;
        fill(cap,{{-22,-21},{-8,-33},{8,-29},{17,-23},{19,-11},{14,-14},
                  {9,-17},{2,-13},{-3,-18},{-12,-10},{-15,4},{-26,-6}});
        for(int k=0;k<4;k++){
            int a=-24+10*k;
            seg(a,-26,a+3,-14,0x8e6265,2);b(a+3,-19,1,4,amber);
        }
        fill(ink,{{-36,-8},{-30,-18},{-27,-34},{-10,-46},{13,-40},{24,-29},
                  {26,-21},{37,-17},{35,-14},{6,-16},{-28,-6}});
        fill(cap,{{-32,-11},{-27,-16},{-25,-33},{-8,-42},{8,-39},{20,-28},
                  {24,-21},{32,-17},{6,-20},{-25,-10}});
        pen(0x7f5a5e,{{-26,-22},{-9,-31},{17,-33}},4);
        pen(amber,{{-36,-8},{-11,-18},{17,-22},{33,-18}},2);
        for(int j=0;j<2;j++){
            int a=-13+j*21,h=-23-j*4;
            pearl(a,h,9,soot);ring(a,h,7,0xb17b60);oval(a,h,5,5,depth);
            seg(a-4,h+1,a+1,h-4,sky,2);b(a,h+3,4,1,0xd6635b);
        }
        fill(wood,{{-31,94},{-33,41},{-9,38},{25,37},{37,94}});
        pen(amber,{{-31,92},{-32,47},{-28,38},{-1,43},{26,40},{30,81}},2);
        for(int j=0;j<3;j++)pearl(-24+20*j,43,3,gold);
        // The carpenter remembers the missing thumb and leaves its
        // curved patch on the forge tongs until it is handed over.
        pen(ink,{{-33,94},{5,61},{23,49},{26,37}},6);
        pen(0xaf8981,{{-33,94},{5,61},{23,49},{26,37}},3);
        pen(ink,{{-4,94},{5,61},{9,43},{19,34}},6);
        pen(0xceae9b,{{-4,94},{5,61},{9,43},{19,34}},3);
        pearl(5,61,3,gold);
        if(!home){
            pen(0xe2824c,{{14,43},{22,36},{23,25}},8);
            pen(bone,{{14,43},{19,36},{20,25}},5);
            star(24,26,3,white);gleam(18,34,22,amber,.5f);
        }
        for(int j=0;j<17;j++){
            int h=92-(int(t*23)+j*11)%94;
            b(int(hash(j,21)%78)-40,h,1,2,j%2?amber:gold);
        }
    }
    void relic(){
        y-=breath;
        if(id==3){
            // Velvet across the choir glass. The last bar is scratched
            // below the printed staff. Do not draw Vey behind it.
            oval(0,14,41,65,ink);oval(0,14,38,62,brass);oval(0,14,34,59,wood);
            oval(0,14,31,56,0x344e67);
            for(int k=0;k<6;k++){
                int a=-26+10*k;
                seg(a,-14,a+12,43,k%2?0x658c9e:0x436c85,4);
            }
            fill(ink,{{-38,38},{-39,-29},{-22,-44},{1,-49},{30,-36},{40,-17},
                      {25,-1},{9,-8},{-3,1},{-21,22}});
            fill(0x813348,{{-35,31},{-37,-28},{-21,-42},{1,-46},{29,-34},{37,-19},
                          {25,-8},{8,-14},{-6,-3},{-23,19}});
            for(int i=0;i<5;i++){
                int a=-28+i*14,h=-34-4*(2-std::abs(i-2));
                pen(0x4f233c,{{a,h},{a+3,h+15},{a+1,h+27}},5);
            }
            pen(gold,{{-36,32},{-17,9},{-5,-6},{9,-12},{26,-4},{38,-19}},2);
            for(int j=0;j<5;j++)seg(-26,23+j*4,28,12+j*4,bone);
            for(int k=0;k<4;k++){
                int a=k*11-20,h=34-5*k;oval(a,h,3,2,ink);b(a+2,h-13,1,13,ink);
            }
            for(int k=0;k<3;k++){
                int a=-4+10*k,h=49-4*k;
                pen(home?gold:sky,{{a,h},{a+2,h-2},{a+1,h-8}});b(a-2,h,3,2,home?gold:sky);
            }
            if(home)gleam(9,45,23,0xffb85a,.31f);
        }else if(id==6){
            b(-46,43,92,47,depth);
            for(int k=0;k<35;k++){
                int u=int(hash(k,81)%87)-44,v=47+int(hash(k,9)%39);
                b(u+air,v,int(hash(k,17)%16),1,k%2?0x376587:0x599393);
            }
            b(-28,-10,37,99,ink);b(-24,-9,29,97,wood);
            for(int j=0;j<5;j++)b(-21+j*5,-9,2,93,j%2?0x703541:0x9c6247);
            oval(-9,-14,26,9,ink);oval(-9,-15,24,7,rust);oval(-9,-16,20,5,saddle0);
            oval(-8,-16,15,3,wood);oval(-7,-16,12,2,saddle0);
            for(int k=0;k<5;k++){
                int h=2+k*7;
                seg(-40,h+1,24,h+12,ink,8);seg(-40,h,24,h+11,0xb57448,6);
                for(int a=0;a<=9;a++)seg(-37+a*6,h-2+a,-40+6*a,h+2+a,bone,2);
            }
            for(int j=0;j<2;j++){
                int a=15+j*12,h=18+j*15;
                ring(a,h,9,ink);ring(a,h,7,gold);ring(a,h,6,brass);ring(a,h,5,bone);
                seg(a-4,h-8,a+7,h+4,wood,5);seg(a-4,h-8,a+7,h+4,gold,3);
            }
            if(home)gleam(25,30,33,gold,.31f);
        }else{
            fill(ink,{{-39,94},{-33,-21},{-14,-39},{5,-46},{29,-26},{38,88}});
            fill(grey,{{-35,94},{-30,-18},{-12,-37},{4,-43},{26,-23},{35,90}});
            pen(0xbfa37b,{{-32,72},{-30,-17},{-12,-35},{5,-42},{23,-23}},3);
            for(int j=0;j<8;j++){
                int h=j*10-9;
                for(int k=0;k<12;k++){
                    int a=-23+k*4;
                    b(a,h-int(hash(k,j)%4),2,3,0x373046);
                }
                seg(-25,h+4,28,h-2,0x706778);
                for(int i=0;i<4;i++){
                    int a=int(hash(i,j)%40)-20;
                    b(a,h+(int(t*5)+i*3)%7,1,4,0x9bc6c7);
                }
            }
            // Two freshly exposed characters.
            b(-19,2,39,25,0x514559);
            auto inscription=city::tr(world,"自愿","I WILL");
            r.text(tx(-r.textWidth(inscription)/2),ty(9),inscription,home?gold:bone);
            pen(ink,{{-28,90},{20,52},{31,49}},10);
            seg(-31,91,8,62,rust,8);seg(7,64,24,51,0xe3c69f,5);
            b(26,50,5,1,bone);seg(26,50,31,44,0xe3c69f,3);
        }
    }
    static constexpr C saddle0=0xd1834e;
