    void vey(){
        // Vey conducts with the staves themselves. The reflection at
        // her shoulder keeps missing the downbeat until her solo returns.
        int h=-30+breath;
        C velvet=0x494780,lilac=0xa49ad6;
        for(int k=-2;k<=2;k++){
            int u=k*5;
            pen(ink,{{u,h-1},{u+k,h+7},{u+air,h+14},{u+k,h+19},{u*2+air,h+22}},4);
            pen(lake,{{u,h-2},{u+k,h+7},{u+air,h+14},{u+k,h+19},{u*2+air,h+22}},2);
        }
        fill(ink,{{-10,-18},{-5,-24},{5,-25},{10,-19},{6,-14},{14+air,-6},
                  {5,-7},{-1,-2},{-5,-6},{-13+air,-5},{-6,-14}});
        fill(velvet,{{-8,-17},{-4,-23},{4,-23},{8,-19},{4,-13},{10+air,-7},
                  {5,-9},{-1,-4},{-5,-8},{-11+air,-6},{-4,-14}});
        for(int k=-2;k<=2;k++){
            int u=k*2;
            seg(u,-21,u,-16-std::abs(k),lilac);
            seg(u,-12,k*4+air,-7+(k%2),0x7c85c8);
        }
        oval(0,h,9,10,ink);
        fill(sea,{{-7,h-4},{0,h-7},{7,h-5},{7,h+2},{2,h+7},{-1,h+7},{-6,h+3}});
        fill(glass,{{-5,h-3},{0,h-6},{6,h-4},{6,h+1},{1,h+6},{-4,h+2}});
        for(int k:{-1,1}){
            int u=k*4;
            seg(u-2*k,h-2,u+k,h-3,deep);
            seg(u-2*k,h,u+2*k,h-2,ink,2);
            if(!blink){
                oval(u,h,1,2,navy);p(u-1,h+1,sea);p(u+1,h-1,White);
            }
            p(u,h+2,lake);
        }
        b(-1,h+4,home?3:2,1,lake);
        pen(deep,{{-8,h+5},{-7,h-4},{-1,h-8},{2,h-4},{5,h-7},{9,h-3}},3);
        pen(sea,{{-8,h+3},{-7,h-4},{-2,h-7},{1,h-5}});
        for(int k=-3;k<=3;k++){
            int v=h-11+std::abs(k);
            seg(k*3,v+3,k*3,v-1,sea);p(k*3,v-1,k%2?0xfe91a1:bone);
        }
        pen(glass,{{-9,h-5},{-3,h-8},{4,h-8},{9,h-5}});
        b(-1,h-9,3,3,lilac);p(0,h-9,white);
        int q=-13+air;
        oval(q,h+4,4,7,ink);oval(q,h+4,3,6,slate);oval(q,h+4,2,5,low);
        bool shut=home?blink:std::fmod(t+.85f*id-.42f,3.7f)<.14f;
        b(q-1,h+4,3,1,sea);if(!shut)b(q,h+3,1,3,white);
        for(int k=0;k<5;k++){
            int a=8*k-15,v=-14+int(3*std::sin(a*.2f+t*1.6f));
            for(int j=-4;j<4;j++){
                int l=-14+int(3*std::sin((a+j)*.2f+t*1.6f));
                for(int z0=-2;z0<=2;z0+=2)p(a+j,l+z0,z0?lake:sea);
            }
            if(home||k%2){b(a-1,v,3,2,glass);b(a+1,v-4,1,5,glass);}
        }
        gleam(0,h,22,sea,.18f);
    }
    void mal(){
        // Oilskin, hooked nose and white whiskers are legible even in
        // silhouette. The pole remains planted while the lamp swings.
        int h=-30+breath;
        C salt=0x9bddc5,oil=0x315466;
        pen(ink,{{-17,-1},{-9,-40}},4);seg(-17,-1,-9,-40,bark,2);seg(-16,-1,-8,-40,gold);
        b(-12,-37,6,1,rust);b(-12,-35,5,1,rust);
        fill(ink,{{-12,-5},{-9,-19},{-8,-25},{2,-28},{7,-22},{10,-13},{7,-7},{8,-3},{0,-7},{-6,-2}});
        fill(oil,{{-11,-6},{-8,-18},{-7,-23},{2,-26},{6,-21},{8,-14},{4,-10},{5,-6},{0,-9},{-5,-5}});
        for(int k=-1;k<=1;k++){
            int a=k*5;
            pen(lake,{{a,-21},{a,-15},{a+air,-11},{a,-7}},2);
        }
        pen(salt,{{-7,-24},{0,-15},{6,-21}});
        sleeve(-8,-23,-10,-17,-14,-20,slate,lake,salt);
        pen(sea,{{-7,-17},{-5,-14},{0,-13},{1,-15},{-4,-17},{-4,-10}});
        oval(-1,h,9,9,ink);oval(0,h,7,7,deep);
        fill(ink,{{5,h-4},{8,h-2},{11,h+2},{10,h+3},{9,h+4},
                  {8,h+7},{4,h+10},{-3,h+10},{-3,h}});
        fill(0x72aaa6,{{-3,h-5},{6,h-4},{7,h-1},{10,h+2},{7,h+3},{5,h+6},{-2,h+3}});
        seg(6,h-2,9,h+2,salt);seg(0,h-1,6,h-2,navy,2);
        if(!blink){b(2,h-1,4,2,ink);p(4,h,glass);}
        p(-5,h+3,gold);
        pen(ink,{{-3,h+2},{2,h+7},{7,h+6},{6,h+11},{1+air,h+14}},4);
        for(int k=-2;k<=2;k++)seg(k+3,h+6,k+air,h+12-k%2,k%2?lake:salt);
        pen(salt,{{1,h+4},{6,h+3},{10,h+6}},2);
        fill(ink,{{-15,h-1},{-9,h-5},{-6,h-11},{4,h-12},{8,h-6},{15,h-3},{12,h-1},{-6,h-2}});
        fill(oil,{{-12,h-3},{-8,h-5},{-5,h-10},{3,h-10},{8,h-5},{11,h-3}});
        seg(-13,h-2,-2,h-5,lake,2);seg(-2,h-5,12,h-3,salt);
        oval(4,h-5,2,2,navy);p(4,h-5,gold);
        int u=(home?16:12)+air,q=home?-20:-15;
        sleeve(8,-20,10,-15,u-2,q-3,slate,sea,salt);
        pen(white,{{u-3,q},{u,q-4},{u+3,q}});
        b(u-4,q,9,10,ink);b(u-3,q+1,7,7,wood);
        b(u-2,q+1,5,7,gold);b(u-1,q+2,3,5,white);
        b(u-3,q+8,7,1,rust);b(u-4,q,9,1,rust);
        gleam(u,q+4,home?23:15,gold,home?.55f:.31f);
    }
    void sera(){
        C veil=0x413967,lilac=0xb7a9ed,mid=0x786da8;
        int h=-30+breath;
        for(int k=-3;k<=3;k++){
            int a=k*4;
            pen(ink,{{a/2,h-4},{a,h+5},{a+air,-11},{a+k,-4+k%2}},6);
            pen(veil,{{a/2,h-4},{a,h+5},{a+air,-11},{a+k,-4+k%2}},4);
            if(k%2)seg(a,h,a+k,-6,mid);
        }
        fill(ink,{{-1,-31},{8,-23},{6,-11},{5,-7},{1,-2},{-4,-6},{-7,-22}});
        fill(veil,{{-1,-30},{6,-22},{5,-8},{1,-4},{-3,-7},{-5,-22}});
        pen(lilac,{{-7,-23},{0,-13},{6,-22}});
        oval(0,-16,3,3,navy);oval(0,-16,2,2,mid);p(0,-16,home?gold:glass);
        fill(ink,{{-8,h-4},{-3,h-10},{4,h-10},{8,h-4},{7,h+4},{1,h+10},{-2,h+10},{-7,h+3}});
        fill(mid,{{-7,h-3},{1,h-9},{7,h-3},{5,h+4},{0,h+8},{-5,h+4}});
        fill(lilac,{{-5,h-4},{2,h-8},{6,h-3},{4,h+1},{1,h+7},{-2,h+5}});
        for(int k:{-1,1}){
            int u=3*k;
            seg(u-k,h,u+2*k,h-2,ink,2);
            if(home&&!blink){p(u,h,glass);p(u-k,h,ink);}
            else{p(u,h+1,deep);p(u,h+2,bone);}
            seg(7*k,h-6,10*k,h+4,mid,2);
        }
        seg(0,h-6,0,h-1,white);b(-1,h+4,3,1,ink);
        for(int j=-3;j<=3;j++){
            int v=h-12+std::abs(j);
            pen(sea,{{j*4-2,v+3},{j*4,v-1},{j*4+2,v+3}});
            b(j*4-1,v+2,3,2,glass);p(j*4,v+3,lilac);
        }
        for(int j=0;j<6;j++){
            for(int k=-2;k<=2;k++){
                if(home&&std::abs(k)<2)continue;
                int a=k*6,q=-22+j*3+int(std::sin(a*.19f+t));
                b(a-1,q,3,1,home?glass:navy);p(a,q-1,mid);
            }
        }
        sleeve(8,-20,10,-13,12,-16,veil,lilac,lilac);
        seg(10,-10,17+air,-27,white,2);seg(17+air,-27,17+air,-30,glass);
        if(home)star(17+air,-30,2,white);
    }
