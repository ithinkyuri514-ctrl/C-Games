    void vey(){
        C fold=0x403a70,lock=0x297193;
        // A handful of pins form a broken conductor's crown. The delayed
        // reflection at the left listens for its own final note.
        oval(0,-7,35,36,ink);
        for(int k=0;k<4;k++){
            int u=-32+k*14;
            pen(ink,{{u,-24},{u-5,-5},{u+wave,17},{u-7,34},{u-16,37+air}},10);
            pen(lock,{{u,-22},{u-5,-4},{u+wave,17},{u-7,34},{u-16,37+air}},6);
            pen(sea,{{u-1,-21},{u-7,-4},{u+wave-2,17},{u-9,33},{u-16,37+air}});
        }
        coat(fold,0x26325f,0x8185bf);
        for(int k=-2;k<=2;k++){
            int u=k*12,h=36+8*(2-std::abs(k));
            seg(u,h-3,u,h+16,lapis,3);b(u,h-3,1,18,sky);
            pearl(u,h+17,2,0xf3bb81);
        }
        cantor();
        fill(ink,{{-30,2},{-32,-21},{-13,-39},{2,-43},{17,-37},{25,-28},{25,-11},
                  {18,-20},{11,-22},{7,-12},{1,-18},{-9,-12},{-13,-2},{-15,-13},{-20,1}});
        fill(0x4276a1,{{-29,-6},{-28,-20},{-11,-36},{2,-40},{12,-35},{23,-26},{24,-16},
                       {18,-23},{11,-25},{6,-16},{2,-21},{-10,-15},{-18,-8},{-14,-17}});
        pen(0x78c6cf,{{-25,-10},{-17,-20},{0,-28},{13,-27},{21,-22}},3);
        pen(ink,{{-13,-13},{-18,3},{-12+air,15},{-14+wave,25},{-26+wave,31}},5);
        pen(lock,{{-13,-13},{-18,3},{-12+air,15},{-14+wave,25},{-26+wave,31}},3);
        pen(sky,{{-12,-13},{-17,3},{-11+air,15}});
        for(int i=-3;i<=3;i++){
            int a=i*9-1,h=-29+std::abs(i)*2,k=h-19+std::abs(i)*3;
            seg(a,h+1,a+i,k,ink,4);seg(a,h+1,a+i,k,brass,2);
            pearl(a+i,k,2,i%2?0xe5889a:0xffcb8c);
        }
        pen(sky,{{-29,-21},{-18,-26},{-3,-27},{10,-27},{23,-23}},2);
        pearl(1,-26,4,0xa0648b);
        for(int j=0;j<4;j++){
            int a=13+j*4;
            pen(0x31526d,{{a,24},{a-5,28},{a-5,32}});
            b(a-4,28,1,6,sea);
        }
        // A silver clef and five falling lines. The arms are memories
        // made of notes, not the missing hands of the old recording.
        int note=home?5:2;
        for(int j=0;j<5;j++){
            int h=53+j*4;
            for(int i=-46;i<=46;i++)p(i,h+int(6*std::sin(i*.061f+t*.77f)),0x81d4d1);
        }
        for(int j=0;j<note;j++){
            int a=-31+16*j,h=58+3*(j%3)+int(6*std::sin(a*.061f+t*.77f));
            oval(a,h,3,2,ink);oval(a,h-1,2,1,rim);seg(a+2,h,a+2,h-10,rim);
        }
        int a=-34;
        int q=(world.save.storyFlags[5]||home)?0:3;
        bool glint=q==0?blink:std::fmod(t+.37f*id-.42f+3.74f,3.74f)<.146f;
        oval(a,8,10,18,ink);oval(a,8,9,17,0x407d90);oval(a,8,7,14,0x213655);
        if(!glint)oval(a+2,10,2,3,pupil);
        seg(a-5,7,a+5,8,glint?sky:lapis);
        if(home){
            b(-4,16,5,1,sky);
            for(int i=-1;i<=1;i++)pearl(-25+i*4,-13-std::abs(i)*4,2,0xfa9abb);
        }
    }
    void mal(){
        C cork=0x517987,denim=0x2b5470,orange=0xffb364;
        coat(denim,0x31435b,cork);
        for(int j=0;j<5;j++){
            int h=33+j*5;
            pen(j%2==1?0x447d89:0x5a98a1,{{-43,h+7},{-27,h},{-14,h+4},{-3,h+13}},4);
            b(-28,h-2,8,1,sky);
        }
        x-=5;y-=3;
        ferryman();
        // A stitched oilskin sou'wester and the brass boat licence.
        fill(ink,{{-41,-15},{-25,-27},{-16,-41},{4,-46},{18,-38},{25,-22},{42,-18},
                  {44,-12},{27,-12},{9,-16},{-20,-7},{-42,-7}});
        fill(denim,{{-40,-12},{-22,-25},{-13,-39},{6,-42},{16,-35},{22,-21},{41,-16},
                     {42,-13},{9,-18},{-21,-11}});
        fill(cork,{{-25,-24},{-13,-38},{2,-40},{-7,-27}});
        pen(0x8dbdb0,{{-40,-12},{-20,-21},{10,-25},{41,-16}},2);
        pen(0xbc8459,{{-25,-26},{-9,-31},{16,-30},{19,-25}},3);
        for(int i=-2;i<=2;i++)b(i*8,-28+std::abs(i),3,1,bone);
        ring(-13,-21,8,ink);ring(-13,-21,7,brass);pearl(-13,-21,3,0xb97958);
        x+=5;y+=3;
        for(int k=0;k<2;k++){
            int u=-24+k*14;
            b(u-3,45,6,46,0x4c6d7b);
            b(u-2,46,1,40,brass);
            for(int j=0;j<6;j++)seg(u-2,47+j*6,u+2,44+j*6,rim);
            if(k==0||home){
                ring(u-3,55,5,ink);ring(u-3,55,4,brass);
                ring(u+3,60,5,ink);ring(u+3,60,4,brass);
            }
        }
        int a=30+air,h=43+wave-(home?9:0);
        pen(ink,{{a-12,h+2},{a-10,h-13},{a,h-23},{a+10,h-14},{a+12,h+2}},4);
        pen(orange,{{a-12,h+2},{a-10,h-13},{a,h-23},{a+10,h-14},{a+12,h+2}});
        b(a-13,h,27,37,ink);b(a-10,h+3,21,28,0xa3473a);b(a-7,h+4,14,26,orange);
        b(a-16,h-3,33,4,0x80534b);b(a-16,h-3,33,1,gold);
        for(int k:{-1,1})seg(a+k*9,h+1,a-k*9,h+32,ink,2);
        oval(a,h+16,4,8,bone);gleam(a,h+16,35,orange,.28f);star(a,h+16,3,White);
        for(int j=0;j<3;j++)b(a+1+j*4,h-27+j,3,9,skin);
    }
    void sera(){
        C violet=0x534577,pallor=0xae9adb;
        fill(ink,{{-48,68},{-39,-25},{-17,-47},{-3,-52},{24,-32},{38,-1},{47,82}});
        fill(violet,{{-41,61},{-36,-26},{-14,-44},{-4,-49},{16,-34},{31,-4},{39,68}});
        coat(0x3a3151,0x593e78,pallor,true);
        signatory();
        fill(0x34254d,{{-44,36},{-36,-19},{-22,-38},{-5,-45},{17,-34},{31,-12},{34,18},{25,41},
                       {22,-8},{18,-19},{3,-29},{-8,-22},{-16,-9},{-11,6},{-21,44}});
        pen(pallor,{{-22,47},{-25,18},{-19,-13},{-10,-26},{3,-32},{23,-19},{28,-1},{27,33}},3);
        for(int k=-3;k<=3;k++){
            int a=k*10,h=-33+std::abs(k)*4;
            pen(brass,{{a-5,h+6},{a,h-7},{a+4,h+6}},2);pearl(a,h+4,2,rim);
        }
        // Letters are dark while erased by the Crown. They return to
        // the ribbon when the missing clause is restored.
        bool open=home||world.save.storyFlags[19];
        for(int j=0;j<14;j++){
            int h=-7+j*5;
            int margin=open?21+j:std::max(1,18-j);
            for(int i=-33;i<36;i+=6){
                if(i+3>=-margin&&i<=margin)continue;
                int q=h+int(3*std::cos(.08f*i+t*.38f));
                b(i,q,4,1,j%3?ink:pallor);b(i+1,q-1,1,3,depth);
                if(j%2)b(i+3,q,1,2,0x8c7dc8);
            }
        }
        ring(0,41,12,ink);ring(0,41,11,brass);pearl(0,41,6,open?0xd17957:violet);
        b(0,51,2,34,brass);
        pen(0xbcabb4,{{10,74},{16,55},{28,43},{32,24},{34,5}},4);
        pen(0xe3d699,{{11,74},{18,54},{30,43},{34,24},{35,9}});
        for(int k=0;k<4;k++){
            seg(20,72-k*5,34,63-k*4,ink,6);seg(20,72-k*5,34,63-k*4,skin,4);
            b(28,65-k*4,5,1,rim);
        }
        if(open)star(35,7,3,white);
    }
