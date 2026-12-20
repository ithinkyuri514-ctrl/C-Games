    void lys(){
        // Small, rounded silhouette, high wrapped cap. The gaze lifts from
        // the thread when the smith walks into speaking range.
        C weave=0x23455c,sash=0x29778b,skin=0xee956c;
        b(-8,-16,13,3,bark);b(-7,-13,2,13,wood);b(3,-12,2,12,wood);
        fill(ink,{{-11,-4},{-8,-14},{-10,-20},{-5,-26},{4,-27},{7,-23},{8,-15},
                  {13,-12},{14,-4},{17,-1},{10,-1},{7,-3},{1,-1},{-11,-1}});
        fill(weave,{{-9,-5},{-7,-16},{-8,-21},{-4,-24},{5,-23},{6,-14},
                    {11,-11},{12,-3},{8,-5},{3,-3},{-9,-2}});
        pen(sash,{{-8,-3},{-6,-16},{-6,-22},{3,-17},{5,-14},{8,-5}},3);
        pen(sea,{{-8,-11},{1,-17},{6,-22}});pen(gold,{{-6,-21},{0,-18},{4,-14}});
        b(-5,-8,11,6,slate);b(-4,-8,8,4,0x70979e);b(-5,-4,10,1,linen);
        int h=-31+breath+nod;
        oval(-1,h-1,9,9,ink);
        for(int k=0;k<4;k++){
            int a=-8-k/2,v=h+5+3*k;
            oval(a,v,3,3,ink);oval(a,v,2,2,0x8b6870);seg(a-1,v,a+1,v-1,linen);
        }
        b(-12,h+15,5,2,rose);p(-11,h+15,bone);
        oval(1,h+1,7,7,ink);oval(1,h+1,6,6,bark);oval(3,h+1,5,5,skin);
        p(6,h+2,bone);b(4,h+4,2,1,plum);p(1,h+4,wood);
        for(int u:{2,7}){
            oval(u,h,2,2,plum);b(u-1,h-1,3,3,skin);b(u-1,h,2,1,ink);
            if(!blink){p(u,h-1,ink);p(u+1,h-1,white);}
            p(u-1,h-1,bone);
        }
        seg(-5,h-1,0,h,plum);
        fill(0x65526a,{{-8,h+5},{-7,h-6},{5,h-7},{9,h-1},{4,h-4},{-2,h-2},{-5,h+4}});
        pen(linen,{{-7,h+2},{-4,h-3},{1,h-4}});
        fill(ink,{{-10,h+2},{-10,h-5},{-8,h-10},{-4,h-13},{2,h-13},{7,h-9},
                  {10,h-4},{10,h-1},{4,h-4},{-3,h-2},{-8,h+4}});
        fill(sash,{{-9,h+2},{-9,h-6},{-4,h-11},{2,h-11},{7,h-8},{8,h-4},{1,h-5},{-7,h+1}});
        pen(0xd49864,{{-7,h-3},{-2,h-8},{3,h-8},{7,h-5}},4);
        pen(linen,{{-7,h-2},{-4,h-5},{2,h-7},{7,h-5}},2);
        pen(bone,{{-8,h-3},{-4,h-7},{2,h-8},{7,h-6}});
        oval(-7,h-6,2,2,plum);b(-8,h-7,3,3,rose);p(-7,h-7,white);p(-4,h-8,rose);
        int hand=nearby?-17:-14+air;
        sleeve(-6,-21,-5,-13,3,-14,weave,sash,skin);
        sleeve(7,-22,9,-15,11,hand,weave,sea,skin);
        if(!home){
            seg(11,hand+1,15,hand-10,ink,2);seg(11,hand,15,hand-10,linen);
            pen(rose,{{15,hand-10},{16,hand-8},{17,-12},{13,-10},{4,-15},{-7,-13},{-13,-7}});
            star(15,hand-10,1,white);
        }else{
            oval(9,hand,2,2,gold);p(9,hand,ink);
            oval(13,hand,2,2,rust);p(13,hand,ink);
            seg(9,hand,15-air/2,hand-9,linen);
            seg(13,hand,9+air/2,hand-7,white);p(11,hand-4,gold);
            b(2,-14,5,1,rose);
        }
        // Basket at her feet with the last spool still inside.
        pen(wood,{{-18,-5},{-16,-9},{-11,-9},{-8,-5}},2);
        b(-18,-6,10,6,ink);b(-17,-5,8,4,wood);b(-18,-6,10,1,gold);
        for(int j=-17;j<-9;j+=2)b(j,-5,1,3,bark);
        b(-16,-7,3,2,home?linen:rose);p(-11,-7,white);
    }
    void iven(){
        C metal=0x5e7195,light0=0xabbacc,skin=0xc56a4b,claret=0x993449;
        shoes(5,slate);
        fill(ink,{{-9,-5},{-10,-21},{-8,-25},{-5,-29},{6,-28},{9,-26},{12,-18},
                  {9,-7},{5,-6},{3,-11},{-1,-5}});
        fill(plum,{{-8,-6},{-7,-21},{8,-22},{8,-8},{4,-10},{2,-13},{-2,-7}});
        for(int a=-6;a<=6;a+=4){b(a,-14,3,5,0x3b3146);p(a+1,-10,rust);}
        b(-7,-16,16,3,ink);b(-6,-15,15,1,wood);b(0,-17,4,4,rust);p(2,-16,bone);
        fill(slate,{{-8,-26},{5,-28},{10,-23},{8,-18},{-6,-16}});
        for(int j=0;j<3;j++){
            int v=-25+3*j;
            pen(ink,{{-6,v},{3,v+2},{7,v}},3);pen(metal,{{-7,v},{3,v+1},{7,v-1}});
        }
        for(int k:{-1,1})for(int j=0;j<3;j++){
            int u=9*k,v=-25+3*j;
            oval(u,v,5,3,ink);oval(u,v,4,2,metal);
            pen(light0,{{u-4,v},{u-1,v-2},{u+2,v-2},{u+4,v}});p(u+2,v,gold);
        }
        int h=-34+breath+nod;
        fill(ink,{{-8,h-3},{-5,h-9},{3,h-10},{9,h-6},{9,h+2},{7,h+9},
                  {-1,h+9},{-6,h+6},{-9,h+1}});
        fill(0x382235,{{-7,h-3},{-4,h-8},{3,h-8},{8,h-5},{7,h+6},{3,h+8},{-3,h+7},{-7,h+3}});
        fill(wood,{{-5,h-3},{-3,h-6},{4,h-5},{7,h-4},{7,h+3},{-3,h+3}});
        fill(skin,{{-3,h-4},{3,h-5},{7,h-4},{7,h+3},{-1,h+2},{-4,h}});
        pen(rust,{{-5,h-4},{-2,h-2},{1,h-4},{4,h-2},{6,h-4}});
        seg(-2,h-1,1,h,ink,2);b(5,h-1,3,1,ink);
        b(-2,h,4,2,plum);b(5,h,3,2,plum);
        if(!blink){p(0,h+1,bone);p(6,h+1,bone);}
        seg(3,h-1,4,h+2,rust);p(3,h+2,gold);
        b(2,h+4,4,1,bark);p(-5,h+3,gold);p(-6,h+1,skin);
        for(int i=-2;i<7;i+=2)b(i,h+5+int(i%3==0),1,2,wood);
        pen(ink,{{-7,h+5},{0,h+9},{8,h+8},{10,h+7}},5);
        pen(claret,{{-7,h+5},{0,h+9},{8,h+8},{10,h+7}},3);
        seg(-7,h+4,0,h+7,rose);
        // Iven is mute. He raises a slate, and the hand draws with chalk.
        int a=nearby?3:1,q=nearby?-21:-18+breath;
        b(a-2,q-2,16,13,ink);b(a-1,q-1,14,11,rust);b(a,q,12,9,navy);
        if(home){
            for(int j=0;j<5;j++){
                float w=j*1.257f;
                int u=a+6+int(std::lround(2.7f*std::cos(w))),v=q+4+int(std::lround(2.7f*std::sin(w)));
                oval(u,v,1,1,linen);p(u,v,navy);
            }
            b(a+5,q+3,2,2,gold);
        }else for(int j=0;j<3;j++){
            int u=a+2+3*j;
            b(u,q+5-j,2,2,linen);p(u,q+4-j,gold);
        }
        sleeve(-10,-20,-9,-14,a-3,q+6-air,slate,light0,skin);
        seg(a-2,q+4-air,a+2,q+2-air,white,2);
        b(a+11,q+7,3,2,skin);p(a+11,q+7,gold);
    }
    void neris(){
        C robe=0x234257,trim=0x35858c,skin=0xe58c64;
        shoes(3,navy);
        fill(ink,{{-12,-4},{-9,-9},{-9,-22},{-4,-27},{6,-26},{8,-21},{5,-13},{10,-4},{7,-2},{1,-4},{-5,-2}});
        fill(robe,{{-10,-4},{-7,-11},{-7,-21},{-3,-25},{6,-24},{4,-12},{8,-5},{-1,-6}});
        for(int j=-1;j<=1;j++){
            int a=j*6;
            seg(a/2,-17,a,-5,trim,2);p(a,-6,rust);p(a-1,-4,gold);
        }
        pen(gold,{{-8,-22},{0,-17},{6,-22}},2);
        b(-8,-13,14,2,wood);b(-5,-14,3,4,gold);p(-4,-13,ink);
        // Gill marks slowly open under a narrow, three-quarter face.
        int h=-32+breath+nod;
        oval(-1,h-1,8,9,ink);
        fill(ink,{{-5,h-6},{6,h-8},{8,h+1},{10,h+2},{8,h+3},{6,h+8},
                  {1,h+8},{-6,h+5},{-9,h+14},{-11+air,h+15},{-9,h}});
        fill(wood,{{-4,h-3},{6,h-5},{7,h},{9,h+2},{7,h+3},{6,h+7},{1,h+6},{-4,h+3}});
        fill(skin,{{-4,h-4},{5,h-4},{7,h+2},{5,h+6},{2,h+5},{-2,h+2}});
        b(0,h,6,1,plum);seg(-1,h-2,4,h-1,ink);
        if(!blink){b(2,h,3,2,linen);b(4,h,2,2,ink);p(4,h+1,sea);}
        p(7,h+1,bone);b(5,h+4,2,1,plum);
        for(int j=0;j<3;j++)seg(-3,h+4+j*2,0,h+5+j*2,(air>=0||home)?sea:0xba6560);
        pen(lake,{{-7,h-3},{-7,h+6},{-10+air,h+11},{-10+air,h+15}});
        b(-4,h+1,1,3,gold);p(-4,h+3,glass);
        fill(ink,{{-12,h-1},{-9,h-5},{-7,h-10},{-3,h-12},{4,h-12},{8,h-8},{15,h-6},{12,h-5},{1,h-4}});
        fill(lake,{{-11,h-2},{-7,h-8},{-3,h-11},{4,h-10},{9,h-7},{1,h-6}});
        pen(trim,{{-11,h-2},{-4,h-6},{7,h-8},{13,h-6}},2);
        seg(-6,h-4,12,h-6,gold);b(-8,h-5,3,3,rust);p(-8,h-5,white);
        seg(-8,h-3,-11,h+5,gold);b(-12,h+4,2,4,sea);
        // Her open ledger rests on her forearm. The key moves onto it
        // only after the player tells her where the keeper dropped it.
        int a=-2,v=-17+breath;
        b(a-1,v-3,19,12,ink);b(a,v-2,17,10,wood);
        for(int j=0;j<2;j++){
            int e=a+j*8;
            b(e+1,v-2,7,9,j==1?linen:0xceac83);
            for(int k=0;k<3;k++)b(e+2,v+k*2,3+(k+j)%3,1,k?bark:plum);
        }
        if(home){oval(a+12,v,2,2,rust);p(a+12,v,wood);b(a+12,v+2,1,4,rust);p(a+13,v+5,rust);}
        else b(a+13,v+4,1,6,rose);
        int u=1+air;
        sleeve(-7,-20,-9,-13,u,v+3,lake,trim,skin);
        seg(u-6,v-7,u+4,v+3,gold);
        pen(white,{{u-8,v-9},{u-7,v-5},{u-3,v-4},{u-1,v-2}},2);
    }
