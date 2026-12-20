    // The two sisters share an auburn cowlick and a narrow upper lip.
    // Lys has let her hair go white. The grey fringe lies over the linen.
    void lys(bool tending=false){
        int h=down?3:0;
        C cap=0xf3c990,linen=0xc38e70,braid=0x77616b;
        fill(ink,{{-29,-10},{-9,-16},{-13,39},{-24,54},{-43,39},{-41,20}});
        for(int i=0;i<9;i++){
            int u=-26-i+(i%2?3:0)+i*wave/8,v=i*6-6;
            oval(u,v,8,8,ink);oval(u,v,6,7,braid);
            pen(linen,{{u-4,v-3},{u,v-5},{u+5,v-2}},2);
            seg(u-5,v-1,u+3,v+4,0x50435d);
            if(i%3==2)seg(u-6,v-2,u+4,v+3,brass,2);
        }
        coat(0x31647a,0x17364d,0x71c6c0,true);
        pen(0xd29c62,{{-39,50},{-31,44},{-19,48},{-14,55},{-21,61},{-28,57},{-26,49}});
        pearl(-19,46,3,gold);pearl(-22,54,2,sea);
        for(int k=0;k<3;k++){
            int a=-4+k*4;
            pen(bone,{{a,67},{a+7,60},{a+10,63},{a+7,66}},2);
        }
        y+=h;
        oval(-10,-19,26,29,ink);oval(-10,-20,24,26,0x816d7c);
        stitcher();
        // Linen triangles keep her hair clear of an open wound.
        fill(ink,{{-31,10},{-39,-5},{-35,-29},{-23,-44},{-6,-53},
                  {16,-44},{26,-30},{26,-12},{22,-5},{15,-20},{4,-13},
                  {-8,-12},{-15,-6},{-17,-1},{-23,13}});
        fill(0x3d7084,{{-34,3},{-37,-7},{-32,-29},{-20,-43},{-5,-50},{14,-43},
                       {23,-30},{25,-14},{19,-21},{-7,-21},{-21,-7},{-23,9}});
        fill(0x73a5a9,{{-32,-11},{-31,-22},{-17,-40},{-6,-47},{12,-39},{17,-31},{-9,-36}});
        fill(linen,{{-29,-24},{-14,-38},{-8,-41},{13,-37},{22,-26},{25,-14},{16,-23},{-10,-21},{-24,-7}});
        fill(cap,{{-31,-18},{-19,-34},{1,-36},{13,-34},{20,-26},{16,-24},{-6,-23},{-27,-9}});
        pen(white,{{-31,-13},{-19,-24},{-7,-28},{9,-29},{19,-25}},2);
        pen(0x88576b,{{-26,-10},{-12,-20},{7,-24},{17,-22},{22,-16}},3);
        // Temple, flyaway strands and narrow spectacles.
        fill(braid,{{-25,0},{-21,-13},{-7,-22},{10,-23},{16,-16},{5,-18},{-7,-10},{-16,-7},{-13,3},{-18,-6},{-24,1}});
        pen(0xd6b58c,{{-28,4},{-26,-7},{-19,-14},{-6,-21},{8,-22}},3);
        pen(white,{{-22,-13},{-9,-18},{-1,-19},{-11,-11},{-15,-9}});
        pen(0x806277,{{-14,-8},{-16,1},{-11,10+wave},{-14,16+wave}},2);
        pen(linen,{{-22,-4},{-21,4},{-26,10+wave}});
        seg(-18,-3,-8,-2,wood,2);seg(-16,-3,-7,-3,gold);
        ring(-2,-2,8,wood);ring(-2,-2,7,brass);
        ring(14,-3,6,wood);ring(14,-3,5,brass);
        seg(5,-2,9,-3,gold,2);seg(-7,-4,-3,-8,white);
        b(13,-7,3,1,white);p(10,0,white);
        seg(-20,2,-23,17,brass);pearl(-23,19,3,0xd85240);
        // The head pins and the knot in her sister's cuff match.
        seg(-34,-24,-12,-37,gold,2);pearl(-32,-26,3,red);pearl(-23,-31,2,red);
        y-=h;
        if(tending)return;
        int a=30+air-acting::px(4*gesture),v=41+wave-acting::px(9*gesture);
        handNeedle(a,v,false);
        if(home){
            ring(-22,69,7,gold);ring(-8,70,6,gold);
            pen(0xc39262,{{-20,65},{-9,55},{-4,42}},2);
            pen(0xd6e5d4,{{-8,65},{-12,55},{-18,38}},2);
            pearl(-12,55,2,brass);
            seg(a+5,v-6,a+10,v+4,red,2);b(a+8,v+4,3,1,0xff8b53);
        }else{
            for(int k=0;k<88;k++){
                float f=k/87.f;
                int l=a+8-int(f*67),q=v-24+int(41*std::sin(f*2.2f)+12*f+wave*f);
                b(l,q,2,2,red);p(l,q,0xff8760);
            }
        }
    }
    void handNeedle(int a,int v,bool spirit0)const{
        fill(ink,{{a-8,94},{a-14,v+14},{a-7,v+6},{a+1,v-3},{a+5,v-7},{a+10,v-7},{a+11,v+11},{a+4,v+22},{a+11,94}});
        fill(half,{{a-11,v+15},{a-5,v+2},{a+6,v-5},{a+10,v-4},{a+8,v+9},{a-1,v+21}});
        for(int k=2;k>=0;k--){
            int u=a+k*3,l=v+k*4;
            pen(dusk,{{u-6,l+8},{u-1,l},{u+6,l+1}},5);
            pen(skin,{{u-6,l+8},{u-1,l},{u+6,l+1}},3);
            b(u,l,4,1,lit);
        }
        pen(lit,{{a-11,v+12},{a-9,v+4},{a-2,v},{a+4,v-6},{a+7,v-5}},3);
        seg(a+4,v-5,a+8,v-6,brass,4);b(a+4,v-6,4,1,rim);
        seg(a-1,v+6,a+10,v-26,ink,3);
        seg(a-1,v+6,a+10,v-26,spirit0?sky:white);
        oval(a+9,v-25,1,2,brass);p(a+9,v-25,night);star(a+7,v-19,2,white);
        fill(depth,{{a-17,91},{a-16,v+16},{a-8,v+12},{a+6,v+17},{a+12,91}});
        pen(0xcad9b9,{{a-14,v+15},{a-8,v+14},{a+6,v+19}},3);
        for(int k=0;k<4;k++)b(a-11+k*4,v+14+std::abs(k-1),2,2,spirit0?0xef7085:red);
    }
    void iven(){
        int size=world.save.bosses[0]?1:0;
        C steel=0x596682,pale=0xa5b6c2,bronze=0xb27346;
        coat(0x31364b,0x60303b,steel);
        for(int i=0;i<4;i++){
            int a=-35-2*i,h=38+i*10;
            fill(ink,{{a-12,h+3},{a,h-5},{a+16,h},{a+25,h+10},{a+17,h+17},{a-18,h+14}});
            fill(steel,{{a-11,h+4},{a,h-3},{a+13,h},{a+22,h+8},{a+16,h+14},{a-11,h+13}});
            fill(0x343d5c,{{a,h+8},{a+14,h+4},{a+22,h+10},{a+17,h+15},{a-3,h+13}});
            pen(pale,{{a-10,h+3},{a,h-3},{a+11,h}},2);
            pen(bronze,{{a+9,h},{a+17,h+6},{a+17,h+11}},2);
            pearl(a+12,h+5,1,gold);
        }
        // His watch is over, but the bells once pinned to his collar
        // still bear the shaved edges of a rejected repair order.
        for(int i=0;i<3;i++)pearl(31+i*5,37+i*3,2,bronze);
        x-=4;y+=size?0:2;
        bellward();
        x+=4;y-=size?0:2;
        fill(0x76283c,{{-24,21},{4,34},{20,29},{23,35},{14,45},{-7,41},{-31,30}});
        pen(0xd04a44,{{-29,26},{-13,33},{7,37},{23,32}},3);
        fill(ink,{{-17,60},{33,38},{48,84},{0,100}});
        fill(0x9f613f,{{-15,61},{32,41},{44,84},{-3,94}});
        fill(0x263243,{{-11,64},{30,45},{41,83},{-2,93}});
        pen(pale,{{-11,64},{30,45},{37,63}});
        if(home){
            for(int k=0;k<6;k++){
                int a=17+int(8*std::sin(1.047f*k)),h=66+int(8*std::cos(1.047f*k));
                ring(a,h,4,bone);
            }
            oval(17,66,3,3,brass);
        }else for(int j=0;j<3;j++){
            int a=2+j*10,v=68-j*4;
            pen(bone,{{a-3,v},{a-1,v-5},{a+2,v-5},{a+5,v-2},{a-3,v}});
            if(j==2){seg(a-3,v-7,a+6,v,0xf18062,2);seg(a+2,v-8,a-1,v+2,0xf18062,2);}
        }
        // Iven has no voiced line. His fingers finish the chalk mark.
        float sweep=acting::hold(world.dialogueAge,.21f,.62f,2.24f,2.88f);
        if(world.mode!=Mode::Dialogue||world.reducedMotion)sweep=0;
        P chalk=acting::move({-13+air,65+wave},{-8,60},sweep);
        if(sweep>0){
            float progress=acting::ease(world.dialogueAge,.63f,2.18f);
            // Iven loops a mark, then underlines it. The tip of the
            // chalk is always at the most recent point on the slate.
            P last{6,57};
            for(int j=1;j<=acting::px(24*progress);j++){
                P here=j<15?P{10+acting::px(4*std::cos(3.14159f+.421f*j)),59+acting::px(4*std::sin(3.14159f+.421f*j))}
                           :P{6+(j-15)*2,62-(j-15)/3};
                if(sweep>.26f)seg(last.u,last.v,here.u,here.v,bone);
                last=here;
            }
            chalk=acting::move(chalk,{last.u-14,last.v+3},sweep);
        }
        int u=chalk.u,v=chalk.v;
        seg(-30,72,u-4,v+2,ink,16);seg(-30,71,u-4,v+2,0x49536b,13);
        seg(-28,66,u-4,v-3,bronze,2);
        oval(u,v,10,11,ink);oval(u,v,8,9,dusk);
        seg(u-2,v-8,u+14,v-3,white,4);
        for(int i=0;i<3;i++){
            seg(u-6,v-4+i*4,u+6-i,v-8+i*4,ink,5);
            seg(u-6,v-4+i*4,u+6-i,v-8+i*4,skin,3);
            p(u+1,v-7+i*4,lit);
        }
        b(u-4,v-9,3,1,bone);p(u+10,v-8,white);
    }
    void neris(){
        C hair=0x15364b,shine=0x2b8692,ink0=0x202642;
        oval(-7,-10,29,35,ink);
        fill(ink,{{-31,-23},{-40,10},{-45,41},{-14,64},{-1,39},{23,27},{23,-18}});
        fill(hair,{{-29,-31},{-16,-2},{-19,36},{-34,43},{-41,23},{-36,0}});
        for(int i=0;i<4;i++){
            int n=i*5;
            pen(i%2?depth:shine,{{-25+n,-14},{-32+n,2},{-30+n,20},{-38+n+air,28},{-39+n,47}});
        }
        coat(0x277277,0x314363,0xdaa45e,true);
        pen(0x3cb0a7,{{-44,53},{-39,46},{-30,42},{-19,42},{-10,51}},2);
        for(int j=0;j<3;j++){
            int a=-35+j*8,v=46-2*(j%2);
            pen(brass,{{a,v},{a+3,v-3},{a+6,v},{a+3,v+4},{a,v}});
        }
        // Gill-like scars open as she recalls the floodwater.
        for(int j=0;j<3;j++){
            int q=21+j*4;
            pen(0x723144,{{-12,q-1},{-8,q+2},{0,q+1}},2);
            seg(-10,q,-4+breath,q+2,0x7fecce);p(-7,q+2,rim);
        }
        archivist();
        fill(ink,{{-32,17},{-34,-23},{-17,-36},{10,-39},{24,-23},{24,4},{18,-14},
                  {15,-22},{8,-13},{0,-14},{-12,-7},{-15,8},{-17,0},{-23,-4},{-26,15}});
        fill(hair,{{-30,1},{-32,-16},{-25,-28},{-9,-35},{15,-31},{22,-18},{17,-19},{15,-26},
                   {8,-16},{1,-16},{9,-25},{-16,-12},{-20,-5},{-20,-9},{-25,-8},{-28,8}});
        pen(shine,{{-30,-6},{-19,-20},{-6,-27},{1,-28}},2);
        pen(lapis,{{-22,-6},{-15,-14},{2,-23},{4,-27}});
        pen(ink,{{-9,-12},{2,-17},{10,-27},{8,-15},{6,-10}},2);
        seg(-7,-29,-20,-21,sky);
        fill(ink,{{-43,-14},{-35,-22},{-32,-39},{-12,-50},{12,-44},{20,-34},{36,-32},{39,-28},{20,-26},{-26,-13},{-43,-12}});
        fill(0x203e59,{{-41,-15},{-32,-26},{-31,-37},{-11,-47},{11,-42},{19,-32},{37,-29},{-23,-18}});
        fill(shine,{{-31,-32},{-29,-37},{-14,-45},{-3,-44},{-8,-36}});
        pen(0x57c5bb,{{-40,-15},{-25,-24},{14,-34},{31,-32}},2);
        seg(-28,-22,33,-31,brass,2);pearl(-22,-25,4,gold);
        for(int j=0;j<2;j++){
            int a=-24-j*4;
            seg(a,-23,a-1,7+j*5,brass);
            pearl(a-1,8+j*5,2,0x4dc0bc);b(a-2,11+j*5,2,4,sea);
        }
        b(-7,4,1,2,0x98453e);p(-4,4,0x683040);p(-1,5,rust);
        // Returned key on a chain, two pages and the gull quill.
        if(home){
            pen(gold,{{-21,37},{-4,49},{-1,63},{16,43}});
            ring(-1,62,5,gold);seg(-1,67,4,78,gold,3);b(3,73,5,2,bone);
        }
        fill(ink,{{7,60},{37,45},{48,48},{47,95},{9,90}});
        fill(0x976047,{{10,61},{36,47},{44,51},{47,91},{10,91}});
        fill(0xf1ca88,{{16,62},{37,50},{45,53},{46,90},{17,89}});
        for(int j=0;j<5;j++)seg(21,66+4*j,39-j%3*3,59+4*j,0x84453e);
        int k=wave;
        pen(0xa4724d,{{-23,79},{-27,53},{-34+k,36},{-35+k,16}},3);
        fill(bone,{{-30+k,51},{-39+k,43},{-38+k,29},{-45+k,27},{-39+k,11},{-31+k,4},
                    {-33+k,23},{-27+k,18},{-25+k,34}});
        pen(steelBlue,{{-31+k,10},{-36+k,25},{-33+k,39},{-25,70}},2);
        for(int i=0;i<3;i++)seg(-36+k,26+i*6,-42+k,20+i*6,0x699da3);
        for(int j=0;j<=3;j++){
            seg(-36,65+4*j,-21,60+4*j,ink,6);
            seg(-36,65+4*j,-21,60+4*j,skin,4);
            seg(-24,61+4*j,-22,60+4*j,lit,2);
            b(-25,62+4*j,3,2,j==1?brass:ink0);
        }
    }
    static constexpr C steelBlue=0x466e80;
    void orun(){
        C root=0x6c4838,wood0=0xb06c3e,leaf=0x739141,green=0x405c3a,shade=0x273333;
        // A ringed, scarred piece of antler with bark regrowing through it.
        for(int i=0;i<15;i++){
            int u=-48+7*i,h=43-int(hash(i,31)%44);
            seg(u,97,u/2,8,ink,16);seg(u,94,u/2,17,root,13);
            int v=74+air;
            pen(wood0,{{u/2,h},{u-3,v-18},{u+2,v}},3);
            b(u,v-17,1,14,gold);
        }
        for(int j:{-1,1}){
            pen(ink,{{j*17,6},{j*34,-20},{j*38,-51}},11);
            pen(root,{{j*17,6},{j*34,-20},{j*38,-51}},8);
            pen(wood0,{{j*20,6},{j*31,-21},{j*38,-51}},3);
            pen(wood0,{{j*26,-10},{j*42,-21},{j*45,-31}},4);
            pen(wood0,{{j*14,-13},{j*22,-37},{j*18,-56}},7);
            pen(gold,{{j*15,-14},{j*22,-39},{j*18,-55}});
            pen(root,{{j*23,-35},{j*10,-45},{j*6,-52}},5);
        }
        for(int i=0;i<70;i++){
            int u=int(hash(i,32)%86)-43,v=int(hash(i,56)%83)-43;
            if(v>-23&&v<16&&std::abs(u)<31)continue;
            oval(u,v,6,4,shade);oval(u,v-2,5,3,i%3?green:leaf);
            seg(u-4,v-2,u+3,v-3,i%3?leaf:0xbfc869);
            if(home&&i%5==2)blossom(u,v-1);
        }
        oval(0,-1,27,33,ink);oval(0,3,24,31,root);
        for(int j=0;j<11;j++)seg(-21+j*4,-21,-20+j*4,37-j%3*4,wood0,2);
        fill(0x896c55,{{-25,-8},{-19,-22},{-2,-29},{19,-23},{25,-12},{20,9},{10,15},{4,28},{-6,27},{-10,15},{-19,11}});
        fill(0xd6be89,{{-24,-8},{-17,-24},{-1,-31},{18,-25},{24,-13},{19,6},{7,14},{3,26},{-5,23},{-8,14},{-18,7}});
        fill(0xffdfae,{{-19,-17},{-4,-30},{16,-24},{21,-16},{11,-9},{6,-11},{3,18},{-3,21},{-6,-8}});
        for(int j:{-1,1}){
            int a=j*12;
            oval(a,-2,9,10,0x875a45);oval(a,-3,8,9,ink);
            oval(a,-1,5,6,shade);
            if(!blink){oval(a,0,2,4,0xb9f079);p(a,0,white);gleam(a,0,12,0xb0ff75,.4f);}
            else b(a-3,0,6,1,leaf);
            pen(white,{{a-j*6,-10},{a,-15},{a+j*7,-16}},2);
            seg(j*7,13,j*9,8,root);
            b(j*2,13,1,6,root);
        }
        pen(root,{{-3,-30},{-5,-20},{2,-16},{-1,-11},{0,-5}});
        pen(gold,{{-3,-30},{-4,-20},{3,-16},{0,-11},{1,-5}});
        for(int i=0;i<14;i++){
            int a=-26+4*i,v=14+int(20*std::cos(a*.05f));
            pen(ink,{{a,v},{a+wave,v+21},{a-3,v+38}},5);
            pen(i%2?root:wood0,{{a,v},{a+wave,v+21},{a-3,v+38}},3);
        }
        if(!home)for(int i=0;i<3;i++)seg(-23,52+4*i,22,38+5*i,i==2?0xa18260:0xebcf9a,5);
        for(int j=-2;j<=2;j++){
            int a=j*3+wave;
            pen(0xd6e5bb,{{j*6,95},{j*6,65},{a,54},{a+2,44+std::abs(j)*6}},2);
            oval(a+1,53+std::abs(j)*6,5,3,leaf);
        }
        if(home)blossom(wave,42);else oval(wave,44,3,6,0xcdd27d);
    }
    void blossom(int a,int v)const{
        for(int j=0;j<5;j++)oval(a+int(4*std::sin(j*1.257f)),v+int(4*std::cos(j*1.257f)),3,3,j%2?0xe6c8ac:0xfff4c4);
        oval(a,v,2,2,gold);p(a-1,v-1,rust);
    }
    void kiln(){
        C glaze=0xc9c5ae,porcelain=0xffefcc,ceramic=0x8299a1,heat=0xff8a42;
        // Downward gaze, coiled chimney and a collar made of the first
        // order blanks. The cracks have been filled with brass solder.
        for(int side:{-1,1}){
            int a=31*side;
            b(a-7,-26,15,83,ink);
            b(a-5,-26,11,77,0x4e3542);b(a-3,-26,3,77,0xb1704d);
            for(int k=0;k<5;k++){b(a-6,-24+k*14,13,5,0x563240);b(a-6,-23+k*14,13,2,brass);}
        }
        b(-41,32,84,54,ink);
        oval(0,56,39,34,ink);oval(0,55,36,31,ceramic);
        oval(0,53,33,29,glaze);oval(2,55,25,25,wood);
        oval(2,55,22,22,0x722839);
        for(int k=-2;k<=2;k++){
            int u=2+7*k,h=14+int(4*std::sin(t*4+k*1.51f));
            b(u-3,54-h,7,29,heat);b(u-2,61-h,5,19,bone);b(u-4,36,2,38,wood);
        }
        b(-21,52,44,4,wood);b(-20,52,43,1,brass);gleam(0,55,30,heat,.29f);
        pen(ink,{{-23,18},{-3,27},{24,17}},11);pen(brass,{{-22,18},{-2,26},{22,18}},6);
        for(int k=-3;k<=3;k++)pearl(k*7,28-2*std::abs(k),2,gold);
        for(int k=0;k<=2;k++){
            int h=-43+k*5,w=9+k*5;
            b(-w-3,h-2,2*w+5,8,ink);b(-w-1,h,2*w+2,4,ceramic);
            b(-w+2,h,1+w,3,porcelain);b(-w,h+3,2*w,1,gold);
        }
        oval(0,-42,7,7,0x572b3c);oval(-2,-43,4,4,heat);oval(-3,-45,2,2,white);
        oval(0,-7,29,28,ink);oval(0,-7,26,26,ceramic);
        oval(-3,-9,23,23,glaze);oval(-7,-12,17,18,porcelain);
        for(int k:{-1,1}){
            int a=k*25;
            pearl(a,-4,6,0x5f5358);ring(a,-4,4,brass);seg(a-1,-5,a+1,-3,gold);
            oval(k*11,-5,9,10,0xa57054);oval(k*11,-5,8,9,ink);oval(k*11,-5,6,7,depth);
            if(!blink){
                oval(k*11+1,-4,4,5,heat);oval(k*11+1,-4,2,3,bone);
                b(k*11,-6,2,3,porcelain);p(k*11-2,-7,white);
            }else b(k*11-5,-4,11,2,brass);
            seg(k*6,-15,k*16,-17,0x446c8b,2);seg(k*6,6,k*12,4,brass);
        }
        pen(0xb1784e,{{-7,-31},{1,-21},{-2,-16},{2,-11},{-1,3},{-6,12},{-7,17}});
        pen(0x6e6680,{{19,-24},{13,-22},{9,-14},{4,-11}});
        for(int i=-2;i<=2;i++)b(i*3,9,1,4,i==0&&say?heat:wood);
        for(int i=0;i<4;i++){
            int a=-40+i*7,v=43+std::abs(i-2)*3+air;
            b(a-1,v,8,46,ink);
            for(int k=0;k<3;k++){
                int h=v+k*9;
                b(a,h,6,8,ceramic);b(a+1,h+1,4,6,glaze);b(a+1,h+1,2,4,white);
            }
        }
        int h=58+air;
        oval(-28,h+21,17,16,ink);oval(-28,h+20,15,13,ceramic);oval(-28,h+17,14,11,glaze);
        pen(ink,{{-21,h+18},{-12,h+9},{-6,h+7}},10);
        pen(ceramic,{{-21,h+18},{-12,h+9},{-6,h+7}},7);
        if(home){
            seg(-12,h+8,-4,h+5,porcelain,6);
            seg(-10,h+6,-8,h+10,brass,2);b(-6,h+4,3,1,white);
            oval(-4,h,3,5,heat);star(-4,h,2,white);gleam(-4,h,20,heat,.42f);
        }else pen(ink,{{-6,h+2},{-11,h+6},{-7,h+10}},4);
        for(int k=0;k<4;k++){
            int a=29+k*3;
            b(a,35+k*7,11,14,ink);b(a+1,35+k*7,9,11,glaze);b(a+2,36+k*7,4,8,porcelain);
        }
        for(int j=0;j<20;j++){
            int q=(j*37+int(t*(j%7+6)))%94;
            p(-48+int(hash(j,88)%90),76-q,heat);
        }
    }
