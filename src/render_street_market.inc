    void trader(){
        int h=-30+breath;
        if(shade){
            // Gui keeps one arm free for the bell, the other under her
            // apron. The tie in her hair is a doubled brass hinge pin.
            C sage=0x538987,cream=0xd1e9c1;
            shine();
            fill(ink,{{-12,-5},{-11,-18},{-5,-24},{4,-25},{9,-19},{6,-12},{10,-6},{2,-3},{-5,-7}});
            fill(0x28546a,{{-10,-7},{-9,-17},{-5,-23},{4,-23},{7,-19},{4,-12},{7,-6},{3,-5},{-5,-9}});
            for(int k=-1;k<2;k++){seg(4*k,-16,7*k+air,-7,lake);p(6*k,-6,sea);}
            pen(sage,{{-7,-22},{3,-16},{6,-20}},3);
            seg(-7,-22,4,-16,sea);seg(-6,-15,5,-22,glass);
            oval(-6,h-6,6,5,ink);oval(-6,h-6,5,4,sage);
            oval(0,h,9,10,ink);oval(0,h,7,8,lake);oval(2,h+1,6,7,0x79baa9);
            pen(sage,{{-8,h+2},{-6,h-6},{0,h-8},{8,h-3}},3);
            pen(cream,{{-8,h+1},{-4,h-6},{1,h-7},{7,h-3}});
            seg(-11,h-8,1,h-9,gold);b(-10,h-9,2,2,glass);
            for(int k:{0,6}){
                oval(k,h+1,3,3,navy);oval(k,h+1,2,2,sea);
                oval(k,h+1,1,1,low);p(k,h+1,blink?low:glass);
                seg(k-2,h-2,k+1,h-3,cream);
            }
            seg(2,h+5,6,h+5,deep);p(-5,h+4,gold);
            int u=10+air;
            sleeve(-7,-19,-8,-13,u-3,-17,deep,sea,0x79baa9);
            pen(gold,{{u,-17},{u+1,-19},{u+3,-18},{u+2,-13}});
            b(u-1,-14,6,5,wood);b(u,-13,4,5,gold);p(u+1,-12,white);
            b(u-2,-9,8,2,rust);b(u+1,-7,2,1,bone);
            if(home)gleam(u,-12,12,gold,.5f);
            return;
        }
        C curl=0x402034,claret=0xa03044,skin=0xd47750;
        shoes(4,plum);
        fill(ink,{{-9,-5},{-9,-20},{-5,-25},{5,-24},{9,-19},{6,-15},{10,-6},{3,-7},{1,-4}});
        fill(claret,{{-8,-7},{-7,-21},{-4,-23},{4,-23},{7,-20},{4,-15},{8,-8},{2,-10},{1,-6}});
        pen(gold,{{-6,-23},{2,-18},{6,-23}});seg(6,-22,-8,-11,rust,2);
        for(int k=0;k<5;k++){
            int u=-6-k%2,q=h-4+k*4;
            oval(u,q,5,5,ink);oval(u,q,4,4,curl);
            seg(u-3,q,u-1,q-2,wood);
        }
        oval(0,h-2,9,9,ink);
        fill(ink,{{-5,h-6},{6,h-7},{10,h-2},{7,h+5},{3,h+8},{-4,h+5}});
        fill(wood,{{-5,h-6},{5,h-6},{8,h-1},{6,h+4},{3,h+7},{-3,h+4}});
        fill(skin,{{-2,h-4},{6,h-4},{8,h-1},{5,h+4},{2,h+5},{-3,h+1}});
        for(int k:{1,6}){
            seg(k-2,h-3,k+1,h-2,ink);b(k-1,h-1,3,1,low);
            if(!blink){p(k,h,white);p(k+1,h,ink);}
        }
        p(4,h+1,bone);p(0,h+2,bark);p(-2,h+1,bark);
        seg(2,h+3,5,h+3,ink);b(3,h+3,2,1,linen);
        oval(-5,h+3,2,2,gold);p(-5,h+3,plum);
        pen(curl,{{-7,h+1},{-4,h-5},{0,h-8},{5,h-5},{8,h-6}},4);
        pen(claret,{{-11+air,h+11},{-9,h-1},{-5,h-6},{3,h-10},{8,h-8}},3);
        pen(rust,{{-10,h+3},{-8,h-3},{0,h-9},{7,h-9}});
        b(-9,h-5,4,3,gold);p(-8,h-4,bone);
        int u=-1,v=-18+nod;
        b(u-1,v-1,14,11,ink);b(u,v,12,9,wood);
        for(int i=0;i<4;i++){
            int a=u+i*3+1,l=v+1+(i>1&&home?3:i%2);
            b(a,v,1,8,ink);b(a-1,l,3,2,rust);b(a-1,l+3,3,2,gold);p(a,l+3,bone);
        }
        sleeve(-8,-21,-8,-14,1+air,v+7,claret,rust,skin);
    }
