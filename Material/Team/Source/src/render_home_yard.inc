struct Shipyard:Waterline {
    using Waterline::Waterline;
    static constexpr C bark=0x402033,heart=0x76333b,cut=0xad5240,sawn=0xf09054,fire=0xffac54;
    // Gunwale at zero, floor +21. Flared bow and two strakes pinned
    // through bent ribs. The stronger end of the boat faces upstream.
    void rig(int u,int v,int zoom,int facing){
        Scrawl f{r,u,v,zoom,facing};
            f.b(7,-92,3,99,bark);
            f.seg(-54,-40,10,-89,heart,3);
            f.seg(8,-91,74,-8,bark);
            f.fill(0xb55945,{{4,-84},{-15,-77},{-29,-61},{-48,-41},{-53,-14},{-20,-9},{3,-22}});
            f.fill(0xffb565,{{4,-84},{-10,-77},{-26,-60},{-44,-39},{-50,-22},{-31,-27},{-14,-20},{2,-27}});
            f.fill(0xffdd87,{{3,-79},{-17,-64},{-30,-48},{-42,-29},{-30,-35},{-13,-28},{-2,-36}});
            for(int i=0;i<3;i++)f.seg(-7,-70+14*i,-24-9*i,-57+14*i,0xe88d4f);
            f.pen(honey,{{-47,-30},{-31,-52},{-17,-68},{2,-83}},2);
            f.pen(0xd9603a,{{8,-89},{-7,-92},{-21,-88+int(3*std::sin(t*3))}},4);
            f.seg(9,-82,18,-11,cut,2);
    }
    void skiff(int u,int v,int zoom,int facing,bool sail,bool detail=true,bool rigged=false){
        Scrawl f{r,u,v,zoom,facing};
        if(sail&&!rigged)rig(u,v,zoom,facing);
        f.fill(night,{{-79,-9},{-51,-4},{-21,0},{37,-2},{61,-6},{81,-17},{70,5},{47,19},{27,23},{-41,21},{-63,14}});
        f.fill(bark,{{-77,-8},{-47,-3},{25,1},{56,-5},{77,-14},{68,4},{44,17},{16,21},{-37,20},{-61,12}});
        f.fill(heart,{{-76,-8},{-57,-2},{-10,1},{30,1},{56,-3},{72,-10},{66,-1},{42,10},{-7,15},{-52,10}});
        for(int n=0;n<3;n++){
            int w=8*n,v1=n*6;
            f.pen(n?cut:sawn,{{-77+w,-8+v1},{-52+w,-2+v1},{-20,1+v1},{23,1+v1},{56-w,-4+v1},{76-w,-13+v1}});
            if(!n)f.seg(36,-2,56,-5,gold);
        }
        for(int n=-4;n<5;n++){
            int a=n*13,ee=2-n*n/3;
            f.seg(a,ee,a-n,ee+12,bark,2);
            f.b(a-1,ee-1,3,1,sawn);f.p(a,ee+5,fire);
        }
        f.pen(0xe47643,{{68,2},{75,-6},{82,-22},{80,-27},{75,-28},{74,-24}},2);
        f.seg(75,-8,82,-24,gold);
        if(detail){
            // The name boards must remain legible from either bank.
            Scrawl label{r,u+(facing<0?20*zoom:0),v,zoom,1};
            label.b(-32,1,44,12,night);label.b(-31,2,42,9,bark);
            label.seg(-29,2,8,2,sawn);
            // A pair of tiny hand-painted name boards: 明 / 早.
            label.b(-25,4,4,6,gold);label.b(-24,5,2,1,bark);label.b(-24,7,2,2,bark);
            label.b(-19,4,5,6,gold);label.b(-18,5,3,1,bark);label.b(-18,7,3,1,bark);label.b(-18,9,3,1,bark);
            label.b(-5,4,7,4,gold);label.seg(-4,5,0,5,bark);label.p(-2,8,gold);label.seg(-7,9,3,9,gold);label.p(-2,10,gold);
        }
        if(!sail){
            for(int i=0;i<4;i++){
                int a=-59+i*26;
                f.seg(a,1,a+8,-5,night,3);f.seg(a+7,-5,a+16,1,heart,3);
            }
        }
    }
    void timber(int u,int v,int a,int e,int w){
        seg(u,v,a,e,night,w+4);
        seg(u-1,v-1,a-1,e-1,bark,w);
        seg(u-w/4,v-2,a-w/4,e-2,heart,std::max(1,w/4));
        seg(u-w/2,v-w/2,a-w/2,e-w/2,cut);
        for(int i=0;i<6;i++){
            int f=int(hash(i,u)%81),xx=u+(a-u)*f/100,yy=v+(e-v)*f/100;
            seg(xx,yy,xx+(a-u)/6,yy+(e-v)/6,i%3?night:heart);
        }
    }
    void lantern(int u,int v,bool warm){
        C m=warm?fire:fog;
        seg(u,0,u,v-9,bark,2);
        oval(u,v,9,14,bark);oval(u,v-1,7,11,warm?cut:reed);
        b(u-5,v-6,11,14,m);b(u-2,v-3,5,10,honey);
        b(u-8,v-10,17,2,heart);b(u-7,v-8,15,1,gold);
        for(int a:{u-5,u+5})b(a,v-8,1,18,bark);
        b(u-9,v+8,19,3,heart);b(u-7,v+11,15,2,night);
        gleam(u,v,45,m,.45f+.07f*std::cos(t*3));
        gleam(u,v,24,m,.31f);
    }
    void shed(bool dry,bool morning){
        sky(morning?0x484567:0x171d43,morning?0xffbf78:0xa55364,143,331,morning);
        tower(117,145,16,52,0x4e3449,0x926164,fire);
        water(143,0x392d45,0x132136,331,gold);
        timber(42,213,42,0,32);timber(123,4,42,126,14);
        timber(440,213,440,-11,23);timber(432,104,367,6,17);
        timber(-18,33,500,12,23);
        for(int k:{65,395}){
            b(k,14,1,64,heart);b(k+4,28,2,50,bark);
            oval(k+2,78,7,8,bark);oval(k+2,78,5,5,heart);oval(k+2,78,3,3,night);
            pen(bark,{{k-4,78},{k-4,124},{k+4,151}},2);
        }
        lantern(89,71,morning);
        lantern(373,52,morning);
        for(int j=0;j<44;j++)b(0,161+j,480,1,j%9==4?night:j%9==0?cut:bark);
        for(int i=0;i<98;i++){
            int a=int(hash(i,4)%471),v=161+int(hash(4,i)%45);
            b(a,v,3+int(hash(9,i)%30),1,i%2?heart:night);
        }
        if(dry){
            for(int a:{150,326}){
                timber(a-32,192,a+16,138,9);timber(a+23,185,a-18,146,8);
            }
            skiff(469,237,4,1,false);
            pen(0x655061,{{121,118},{145,108},{182,115},{215,121},{218,155},{167,149},{134,161}},5);
            fill(0x32415a,{{118,117},{150,109},{188,114},{210,119},{221,137},{205,148},{193,159},{144,149},{134,160}});
            pen(0x688091,{{122,117},{150,110},{186,117},{196,122},{212,119}},3);
            for(int i=0;i<4;i++)seg(140+i*13,126,134+i*14,151-i,0x22344e,2);
        }
        for(int j=0;j<2;j++){
            int u=28+j*416;
            for(int i=0;i<4;i++)timber(u-42+i*2,187-i*7,u+19+i*8,184-i*7,5);
        }
        seeds(40,morning);
    }
    void table(bool draw,bool young,bool chisel,bool loaf,bool close=false){
        // Staggered joins, gouges and curls from the plane.
        b(0,0,480,270,night);
        for(int j=0;j<8;j++){
            int y0=12+j*27;
            b(0,y0,480,26,j%3?0x472236:0x331e31);
            b(0,y0,480,1,cut);b(0,y0+1,480,2,heart);
            for(int i=0;i<100;i++){
                int a=int(hash(j,i)%479),v=y0+int(hash(i,j)%25);
                b(a,v,2+int(hash(i,51)%36),1,i%4?bark:heart);
            }
        }
        gleam(263,81,176,0xf88a3e,.26f);
        for(int j=0;j<34;j++){
            int a=j%2?int(hash(j,5)%145):328+int(hash(j,5)%152);
            int v=30+int(hash(17,j)%138);
            pen(j%3?cut:sawn,{{a,v},{a+2,v+4},{a+8,v+3},{a+10,v-2},{a+6,v-3},{a+5,v-1}});
        }
        if(draw){
            Carving hands{{r,-4,15,3,1}};
            hands.touch(std::clamp(t/(close?5.95f:4.8f),0.f,1.f),!young,false);
            return;
        }
        // Brass rule, split cotter pins and a block plane.
        fill(0x261a2d,{{3,16},{17,14},{96,155},{77,165}});
        seg(7,17,88,161,sawn,13);
        for(int i=0;i<23;i++){
            int u=16+3*i,v=28+i*5;
            seg(u-4,v+2,u+(i%4?0:4),v,heart);
        }
        b(54,64,360,100,night);b(56,67,356,92,heart);
        b(63,72,342,77,bark);b(68,75,332,67,0x201a29);
        b(72,84,326,58,0x371c2a);
        b(54,153,360,4,cut);b(54,152,360,1,sawn);
        for(int i=0;i<18;i++){
            int a=77+int(hash(i,5)%314),v=94+int(hash(3,i)%40);
            b(a,v,1+int(hash(i,8)%18),1,0x291929);
        }
        if(chisel){
            b(115,105,250,16,night);b(194,99,166,18,0x546075);
            b(216,98,146,7,0xd88250);b(216,97,146,3,0xf5c070);
            b(350,100,16,16,0xb7c4b6);b(364,98,4,17,honey);
            fill(0x803a39,{{110,95},{195,95},{224,101},{223,115},{194,120},{110,120},{94,114},{94,99}});
            for(int i=0;i<14;i++){
                int u=113+i*6;
                seg(u,95,u-7,118,i%3?0x45617b:0x6d8290,6);
                seg(u,97,u-4,109,0x8fa8a8);
            }
            b(201,96,9,23,cut);b(202,97,8,10,gold);
            seg(116,118,95,136,0x48516e,4);
        }else{
            b(137,99,195,15,0x271827);
            oval(128,106,32,14,0x271827);
            b(102,122,66,1,heart);b(183,115,139,1,heart);
        }
        if(loaf){
            Scrawl f{r,468,209,4,1};
            f.fill(0xde9a65,{{-45,18},{-49,-16},{-33,-34},{-1,-21},{41,-31},{59,-10},{41,26},{1,32}});
            f.fill(0xffd29a,{{-44,15},{-48,-13},{-29,-31},{-8,-19},{34,-24},{47,-11},{38,16},{1,28}});
            f.oval(-3,0,34,19,heart);f.oval(-5,-2,32,18,cut);f.oval(-7,-4,30,15,sawn);
            f.oval(-12,-7,23,11,fire);f.oval(-26,-4,3,2,bark);
            f.pen(heart,{{19,1},{34,-6},{38,-13},{34,-18},{29,-13}},8);
            f.pen(cut,{{21,-1},{33,-7},{37,-13},{32,-18}},4);
            for(int j=0;j<4;j++){
                int a=j*7-16;
                f.seg(a,-13,a-5,-1,heart,3);f.seg(a+1,-13,a-3,-2,gold,2);
                f.seg(a-5,4,a+3,10,cut,2);
            }
        }
    }
};
