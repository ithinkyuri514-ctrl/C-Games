    // Five visitors carried on the far side of a living host's address.
    void antea(){
        C indigo=0x345275,light0=0x81d9ce,ribbon=0xff7880;
        int h=-30+breath+nod;
        fill(ink,{{-8,-3},{-9,-21},{-5,-26},{5,-24},{9,-16},{6,-12},{9,-4},{3,-7},{-1,-2},{-5,-6}});
        fill(indigo,{{-7,-6},{-7,-21},{-3,-24},{4,-22},{7,-16},{4,-13},{7,-6},{2,-8},{-1,-4}});
        pen(lake,{{-6,-9},{-6,-20},{2,-17},{4,-13},{4+air,-8}},3);
        pen(sea,{{-6,-23},{2,-16},{-5,-9}},2);
        seg(-5,-13,6,-22,light0);
        oval(-6,h-7,6,6,ink);oval(-6,h-7,5,5,indigo);
        seg(-10,h-8,-6,h-11,lake,2);
        fill(ink,{{-8,h-6},{-3,h-10},{3,h-9},{8,h-5},{8,h+3},{5,h+9},{1,h+9},{-6,h+5},{-10,h+8}});
        fill(lake,{{-6,h-5},{2,h-7},{7,h-4},{7,h+2},{4,h+8},{0,h+7},{-4,h+2}});
        fill(light0,{{-3,h-2},{4,h-5},{6,h-1},{6,h+4},{3,h+7},{0,h+4}});
        seg(6,h,7,h+2,glass);
        seg(0,h-1,4,h,ink);p(6,h,low);p(0,h+3,deep);
        if(!blink&&nearby){b(2,h,2,2,low);p(2,h+1,glass);}
        b(3,h+4,3,1,lake);
        pen(indigo,{{-8+air,h+10},{-7,h-3},{-2,h-8},{4,h-7},{7,h-5}},4);
        pen(lake,{{-7,h+4},{-4,h-2},{2,h-5},{6,h-5}},2);
        seg(-9,h-3,0,h-8,bone);b(-10,h-4,2,2,ribbon);p(-6,h-5,ribbon);
        b(-4,h+2,1,3,glass);
        int u=8+air,v=-15+nod;
        sleeve(-6,-21,-9,-13,1,-13,slate,sea,light0);
        sleeve(6,-20,10,-13,u,v,indigo,lake,light0);
        seg(u,v,u+3,v-6,glass);
        // Both loops of the cuff must be visible even from far away.
        b(-6,-16,6,6,0x97bdb8);
        for(int j:{-5,-2}){oval(j,-13,1,1,ribbon);p(j,-13,low);}
        if(!home)pen(ribbon,{{-2,-13},{1,-7},{7,-7+air},{u+3,v-6}});
        else b(-4,-10,4,1,ribbon);
    }
    void loan(){
        C mail=0x4e658a,rim=0xa2bed8,crest=0xb47998;
        int h=-29+breath;
        pen(ink,{{-7,-7},{-5,-22},{5,-22},{7,-7}},6);
        pen(mail,{{-7,-7},{-5,-22},{5,-22},{7,-7}},4);
        for(int k=0;k<4;k++){
            int v=-23+k*4;
            pen(ink,{{-10,v},{0,v+3},{9,v-1}},6);
            pen(mail,{{-9,v},{0,v+3},{8,v-1}},4);
            pen(rim,{{-10,v},{0,v+2},{8,v-2}});
        }
        pen(crest,{{-6,-22},{1,-19},{8,-23}},3);
        oval(0,h,9,9,ink);oval(1,h,7,7,mail);oval(2,h+1,6,6,rim);
        for(int u:{0,6}){
            seg(u-2,h-1,u+1,h-1,ink);
            if(!blink){b(u,h,2,2,low);p(u+1,h,glass);}
            p(u-1,h+3,mail);p(u-2,h+2,mail);
        }
        p(4,h+2,glass);seg(2,h+4,6,h+4-home,deep);
        for(int k=0;k<4;k++){
            int q=h-3+3*k;
            b(-10,q,6,4,ink);b(-9,q,4,3,mail);p(-7,q,rim);
        }
        fill(ink,{{-13,h-1},{-10,h-6},{-6,h-10},{3,h-11},{8,h-8},{12,h-3},{14,h-1},{3,h-3}});
        fill(mail,{{-11,h-3},{-6,h-9},{2,h-10},{7,h-7},{10,h-4},{2,h-5}});
        pen(rim,{{-12,h-3},{-3,h-5},{7,h-5},{13,h-3}},2);
        pen(crest,{{-3,h-9},{-6,h-13},{-10+air,h-13},{-15+air,h-9}},3);p(-3,h-9,gold);
        seg(11,-4,14,-37,ink,3);seg(11,-4,14,-37,rim);
        pen(glass,{{12,-34},{14,-40},{16,-34},{14,-31},{12,-34}});
        sleeve(7,-21,9,-15,12,-19,mail,rim,rim);
        sleeve(-8,-19,-9,-13,-4,-14,mail,rim,rim);
        if(home){star(-4,-17,2,bone);p(-4,-17,gold);}
        else {b(-6,-17,5,6,deep);seg(-5,-16,-2,-16,sea);b(-3,-15,1,3,gold);}
    }
    void sami(){
        int h=-31+breath;
        C sage=0x608a79,cloak=0x2b5460,light0=0xa1d3ad;
        fill(ink,{{-15,-4},{-11,-16},{-11,h+1},{-8,h-6},{0,h-12},{8,h-7},
                  {10,h+1},{9,-18},{12,-8},{8,-4},{1,-7},{-4,-2}});
        fill(cloak,{{-13,-6},{-9,-15},{-10,h-1},{-6,h-6},{0,h-11},{7,h-5},
                    {9,h+1},{6,-18},{10,-8},{6,-7},{0,-9},{-5,-4}});
        pen(sage,{{-11+air,-6},{-5,-13},{-6,-19},{2,-12},{4,-10}},2);
        pen(light0,{{-7,-21},{-2,-15},{5,-19}});
        b(-4,-12,7,1,sea);
        fill(ink,{{-7,h+1},{-2,h-8},{4,h-6},{8,h+1},{6,h+8},{-1,h+9},{-7,h+5}});
        fill(sage,{{-5,h-1},{1,h-7},{6,h-1},{6,h+6},{3,h+8},{-2,h+6}});
        fill(light0,{{-3,h},{2,h-5},{5,h},{5,h+5},{2,h+7},{-1,h+5}});
        seg(-3,h,1,h+1,ink,2);b(4,h,2,1,ink);seg(3,h+1,4,h+3,glass);
        if(!blink){p(0,h+1,gold);p(5,h+1,gold);}
        b(1,h+5,4,1,low);seg(-4,h,-1,h+5,glass);
        pen(ink,{{-12,-9},{-7,h+2},{-5,h-5},{0,h-9},{6,h-5},{9,h+4},{9+air,-16}},4);
        pen(sage,{{-12,-9},{-7,h+2},{-5,h-5},{0,h-9},{6,h-5},{9,h+4},{9+air,-16}},2);
        pen(light0,{{-12,-9},{-8,h+2},{-6,h-5},{0,h-10},{5,h-7}});
        int u=10+air,v=-22+nod;
        sleeve(6,-20,9,-12,u-1,v+7,cloak,sage,light0);
        C key=home?slate:gold;
        oval(u,v,4,4,ink);oval(u,v,3,3,key);oval(u,v,1,1,navy);
        b(u-1,v+3,3,11,ink);b(u,v+3,1,10,key);
        b(u,v+9,3,1,key);b(u,v+12,4,1,key);
        if(!home){p(u+2,v-2,white);gleam(u,v,11,gold,.22f);}
    }
    void doctor(){
        // This physician grew into the pear tree. His coat, the beard
        // and the stethoscope tube are held by the same root.
        C bark0=0x325865,sage=0x78aaa3,cream=0xbadcc0;
        int h=-29+breath;
        for(int k=-2;k<=2;k++){
            int u=6*k;
            pen(ink,{{u+k,-3},{u-air,-17},{u+k,h-5},{u-3,h-10}},5);
            pen(bark0,{{u+k,-3},{u-air,-17},{u+k,h-5},{u-3,h-10}},3);
            pen(sage,{{u+k,-3},{u-air,-17},{u+k,h-5}});
            oval(u-3,h-10,3,1,sage);p(u-2,h-11,glass);
        }
        oval(0,-16,10,9,ink);oval(0,-16,9,8,bark0);
        pen(cream,{{-8,-20},{0,-12},{8,-22}},2);
        oval(-1,h-1,9,10,ink);oval(0,h,7,8,sage);
        fill(cream,{{0,h-8},{5,h-4},{6,h+1},{8,h+3},{3,h+6},{-4,h+2}});
        for(int k=-2;k<3;k++){
            oval(3*k-1,h-7+std::abs(k),3,3,ink);oval(3*k-1,h-7+std::abs(k),2,2,cream);
        }
        seg(-7,h-5,1,h-7,glass,2);
        b(-7,h-1,14,2,deep);seg(4,h,7,h+3,glass);
        oval(0,h,4,4,ink);oval(0,h,3,3,glass);oval(0,h,2,2,lake);
        b(-1,h,3,1,ink);if(!blink){p(1,h-1,white);p(6,h,glass);}
        pen(ink,{{-5,h+2},{1,h+7},{4,-18},{-1,-11}},5);
        pen(sage,{{-5,h+2},{1,h+7},{4,-18},{-1,-11}},3);
        seg(-5,h+2,1,h+8,glass);seg(2,-19,-1,-12,glass);
        pen(cream,{{-2,h+5},{3,h+4},{7,h+6}},2);
        pen(cream,{{7,-22},{10,-16},{8,-10}});
        oval(8,-10,3,3,navy);oval(8,-10,2,2,gold);p(8,-10,wood);
        for(int j=0;j<4;j++){
            int q=home?(j*9+int(t*5))%37:5+j*8;
            int a=(j%2?12:-12)+air;
            if(!home)star(a,-q,2,cream);
            b(a,-q,2,1,home?white:gold);
        }
    }
    void wen(){
        C leather=0x6e3945,bronze=0xd97849,skin=0xf09162,cap=0x36334c;
        int h=-30+breath;
        fill(ink,{{-12,-7},{-11,-20},{-6,-26},{8,-26},{12,-21},{11,-5},{6,-6},{1,-3},{-6,-6}});
        fill(cap,{{-10,-8},{-10,-20},{-4,-24},{7,-24},{10,-19},{9,-7},{1,-5}});
        b(-7,-20,15,14,ink);b(-6,-19,13,12,leather);
        for(int k:{-5,5}){b(k,-23,2,6,wood);p(k,-18,gold);}
        pen(bronze,{{-6,-14},{-6,-8},{6,-8},{6,-13}});b(-4,-12,8,1,bark);
        oval(0,h,10,10,ink);oval(1,h,8,8,leather);oval(2,h+1,7,7,bronze);
        oval(3,h+1,6,6,skin);p(-6,h+2,gold);
        for(int k:{-1,6}){
            seg(k-2,h-2,k+1,h-2,plum,2);
            b(k-1,h,3,1,ink);if(!blink&&!home)p(k+1,h+1,white);
        }
        b(2,h+1,3,2,rust);p(3,h+1,white);
        pen(ink,{{-1,h+3},{2,h+5},{5,h+5},{7,h+3}},2);b(1,h+4,5,1,bone);p(4,h+4,ink);
        fill(ink,{{-11,h-1},{-9,h-8},{-3,h-12},{5,h-11},{9,h-6},{13,h-5},{12,h-3},{1,h-3}});
        fill(cap,{{-10,h-2},{-8,h-7},{-2,h-11},{4,h-10},{9,h-5},{4,h-4}});
        seg(-10,h-3,12,h-5,bronze);
        for(int k:{-4,4}){
            int q=h-7-int(k>0);
            oval(k,q,4,4,ink);oval(k,q,3,3,bronze);oval(k,q,2,2,low);
            seg(k-2,q,k,q-2,glass);p(k+1,q+1,rose);
        }
        int u=12+air,v=-19+nod;
        sleeve(-9,-20,-11,-13,0,-13,slate,bronze,skin);
        sleeve(9,-21,10,-14,5,-12,slate,bronze,skin);
        pen(ink,{{-1,-13},{u,v},{u-1,v-3}},3);
        pen(ink,{{4,-10},{u-3,v+2},{u-4,v-3}},3);
        pen(0xe69977,{{-1,-13},{u,v},{u-1,v-3}});
        pen(0xe69977,{{4,-10},{u-3,v+2},{u-4,v-3}});
        if(!home){oval(u-2,v-3,2,2,gold);p(u-2,v-4,white);gleam(u-2,v-3,14,bronze,.59f);}
        for(int k=0;k<6;k++){int j=(k*11+int(t*11))%22;p(-13+4*k+air,-5-j,k%2?bronze:gold);}
    }
