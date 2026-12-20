    void wake()const{
        if(form==Body::Moth||form==Body::Drake){
            bool scaled=form==Body::Drake;
            C wing=scaled?0x9c343d:0x815248,tip=scaled?0xf5853f:0xffce7c;
            C hem0=scaled?0x551d38:0x372746;
            for(int j:{1,-1}){
                int beat=int(std::sin(t*(fall?12.f:4.8f)+j*.36f)*4);
                int w=j==1?(fall?22:13):25;
                int rise=(scaled?11:15)+beat;
                Scrawl a{r,x,y,1,j*d};
                if(scaled){
                    a.fill(ink,{{4,-22},{9,-19-rise},{15,-24-rise},{17,-20-rise},{w+4,-26},
                        {w,-24},{w+3,-9},{w-3,-15},{w-8,-9},{11,-15},{6,-12}});
                    a.fill(wing,{{5,-22},{14,-18-rise},{w+1,-26},{w-2,-23},{w+1,-14},
                        {w-3,-17},{w-8,-12},{10,-16},{5,-14}});
                    a.pen(tip,{{5,-23},{13,-20-rise},{15,-19-rise},{w+1,-27}});
                    a.pen(0xdf5642,{{15,-20-rise},{w-1,-25},{w+1,-16}},2);
                    for(int k=0;k<3;k++)a.seg(14,-19-rise,w-k*6,-15-k%2*2,hem0,2);
                    a.seg(13,-20-rise,15,-24-rise,gold,2);
                    a.p(w+1,-28,chalk);
                }else{
                    int h=-20-rise;
                    for(int k=3;k<w;k++){
                        float f=(k-3.f)/(w-3);
                        int v=-20-int(f*rise),span=std::max(2,int(10*std::sin(2.8f*f)));
                        a.b(k,v-span,1,2*span,ink);
                        a.b(k,v-span+1,1,2*span-2,k%6<2?hem0:wing);
                        a.p(k,v-span+1,tip);
                        if(k%5<2)a.p(k,v+span-3,tip);
                    }
                    a.pen(0x704251,{{4,-20},{w-2,-13},{w-6,-9},{4,-14}},4);
                    a.pen(tip,{{5,-17},{w-7,-8},{w-3,-11}});
                    a.oval(w-6,h+4,5,5,ink);a.oval(w-6,h+4,4,4,brass);
                    a.oval(w-6,h+4,3,3,hem0);a.b(w-8,h+2,2,2,fire());
                    a.p(w-5,h+6,tip);a.p(w-1,h,tip);
                    for(int k=0;k<5;k++){
                        int q=(k*13+int(t*12))%23;
                        a.p(w-k%4+q/4,-22-q,tip);
                    }
                }
            }
        }
        if(form==Body::Lynx||form==Body::Eel){
            bool feline=form==Body::Lynx;
            for(int i=0;i<30;i++){
                int v=-8-int(i*(feline?.44f:.1f)+4*std::sin(t*6-i*.27f));
                int size=feline?3:std::max(1,6-i/5);
                b(-i,v-size-1,1,size*2+2,ink);
                b(-i,v-size,1,size*2,feline?(i%9<=2?0x553244:0xc16e37):0x206481);
                p(-i,v-size,feline?0xefaa5a:0x62d9be);
                if(!feline&&i>20){
                    seg(-i,v,-i-5,v+i-30,0x3a999f);p(-i-5,v+i-30,glass);
                }
            }
        }
        if(form==Body::Revenant){
            for(int i=-2;i<=2;i++){
                int a=5*i;
                int height=(int(t*18)+i*7+53)%27;
                b(a,-8-height,1,11,0x4070ae);p(a,-10-height,glass);
            }
            gleam(0,-18,29,0x707af5,.22f);
        }
    }
    void crest()const{
        if(form==Body::Moth){
            pen(0x975046,{{-3,-39},{-8,-45},{-14,-46}});
            pen(gold,{{-3,-39},{-8,-44},{-14,-46}});
            pen(brass,{{2,-40},{5,-45},{9,-47}});
            b(-14,-47,3,2,fire());p(9,-47,fire());
            b(-3,-27,3,2,gold);
        }
        if(form==Body::Basalt){
            for(int side:{1,-1}){
                for(int i=0;i<3;i++){
                    int u=(7+i)*side,v=-20+i*5;
                    diamond(r,tx(u),ty(v),6,ink);diamond(r,tx(u),ty(v),5,0x53617e);
                    seg(u-2,v-2,u+2,v+2,0xd67c45);seg(u-4,v,u,v-4,0x9cadbd);
                    p(u,v,gold);
                }
                for(int i=0;i<3;i++){
                    int u=side*(3+i*3),v=-38+i;
                    b(u-2,v-4-i,5,7,ink);b(u-1,v-3-i,3,5,iron);p(u,v-3-i,brass);
                }
            }
            pen(0x9caac5,{{-9,-36},{-2,-40},{6,-36}},2);p(4,-31,gold);
        }
        if(form==Body::Rowan||form==Body::Revenant){
            bool oak=form==Body::Rowan;
            C wood=oak?0x935531:0x35739c,bud=oak?0xbae85d:glass;
            for(int j:{-1,1}){
                pen(ink,{{j*5,-36},{j*10,-42},{j*9,-47}},4);
                pen(wood,{{j*5,-36},{j*10,-42},{j*9,-47}},2);
                pen(oak?0xe39b48:0x88cde3,{{j*5,-36},{j*9,-40},{j*13,-42},{j*15,-45}});
                seg(j*10,-42,j*6,-45,bud);
                if(oak){
                    for(int k=0;k<3;k++){
                        int u=j*(9+3*k),v=-46+3*(k%2);
                        oval(u,v,3,2,0x518a50);b(u-2,v-1,3,1,bud);
                    }
                    b(j*8-1,-38,3,4,0xf6d6bd);p(j*8,-36,brass);
                }else{
                    p(j*9,-46,glass);b(j*14,-45,2,2,glass);
                    pen(0x80e9ea,{{-2,-35},{-1,-31},{2,-27}});
                }
            }
            if(oak){
                for(int i=0;i<4;i++)oval(-8-i,-18-i*2,3,2,i%2?0x346556:0x9fb945);
                oval(-10,-24,2,2,0xff7953);p(-10,-24,gold);
            }else{
                b(-9,-21,5,1,glass);b(-8,-18,4,1,lagoon);b(-6,-15,3,1,glass);
                b(1,-35,3,1,glass);p(6,-31,glass);
            }
        }
        if(form==Body::Eel){
            for(int k=0;k<4;k++){
                int a=-32+2*k;
                fill(0x397799,{{-3,a},{-15-k,a-3-k},{-10,a+1},{-3,a+1}});
                seg(-4,a,-15-k,a-3-k,0x5acebd);p(-14-k,a-3-k,glass);
            }
            pen(0x38999e,{{-7,-37},{0,-43},{5,-46},{2,-41},{8,-38}},2);
            p(6,-31,glass);b(1,-30,3,1,lagoon);b(2,-28,2,1,lagoon);
        }
        if(form==Body::Lynx||form==Body::Drake){
            for(int j:{1,-1}){
                int a=j*6;
                if(form==Body::Lynx){
                    fill(ink,{{a-j*4,-39},{a+j*2,-48},{a+j*5,-36},{a,-33}});
                    fill(0x974535,{{a-j*2,-39},{a+j*2,-45},{a+j*3,-35}});
                    seg(a-j*2,-39,a+j*2,-46,brass,2);
                    b(a+j*3,-48,1,3,ink);
                }else{
                    pen(ink,{{a,-36},{a+j*6,-40},{a+j*5,-47}},4);
                    pen(0xe36036,{{a,-36},{a+j*6,-40},{a+j*5,-47}},2);
                    seg(a+j*5,-41,a+j*5,-47,gold);
                    seg(a,-36,a+j*7,-37,brass);
                }
            }
            for(int i=0;i<2;i++)seg(-1,-31+i*2,2,-30+i*2,form==Body::Lynx?0x662738:0xec9235);
        }
    }
