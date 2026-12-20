// In a folded paper boat, thirteen years fit in the crease. These memories
// take place in Matter. A turn of the paper reveals the other bank.
struct LastWatch:Shipyard {
    const ferry::Journey& a;
    int row,n;
    LastWatch(Renderer& surface,const Game& g):
        Shipyard(surface,g.reducedMotion?1.f:g.investigation.trip.pageTime),
        a(g.investigation.trip),row(a.queued/7),n(a.queued%7){}
    void clerk(int u,int v,bool bright){
        // The hospital apron and the white coil distinguish Lys from Tang.
        Scrawl m{r,u*2,v*2,3,-1};
        m.fill(night,{{-7,-31},{3,-32},{8,-18},{11,-3},{-12,-3},{-9,-18}});
        m.fill(0x53667c,{{-5,-29},{3,-31},{6,-17},{9,-6},{-10,-4}});
        m.fill(bright?0xedc798:0x7c8193,{{-5,-28},{0,-26},{1,-17},{-1,-6},{-8,-7}});
        m.b(-4,-20,12,2,0x6a3540);m.b(-2,-20,4,2,gold);
        m.b(-5,-3,4,3,night);m.b(6,-4,4,4,night);
        m.oval(-1,-35,7,7,night);m.oval(5,-39,5,5,0x9b8d93);
        m.oval(6,-40,3,3,0xd7c6b6);m.oval(-1,-36,6,6,0xb3a7a3);
        m.fill(bright?0xffb975:0xb27062,{{-7,-37},{-5,-39},{1,-35},{-1,-30},{-5,-30},{-8,-34}});
        m.b(-7,-35,2,1,night);m.pen(0xded5ba,{{-6,-40},{0,-37},{3,-32}},2);
        m.pen(night,{{1,-27},{-1,-21},{-12,-24}},5);
        m.pen(bright?0x92abaf:0x667687,{{1,-28},{-1,-22},{-11,-25}},3);
        m.b(-14,-26,4,4,0xe89059);
        m.pen(0xb99567,{{-17,-20},{-14,-26},{-12,-26},{-10,-20}});
        m.b(-18,-21,9,11,night);m.b(-17,-19,7,7,bright?cut:slateBlue());
        if(bright){
            m.oval(-14,-15,2,4,fire);m.oval(-14,-14,1,3,honey);
            m.gleam(-14,-15,28,fire,.6f);
        }
    }
    C slateBlue()const{return 0x30405a;}
    void sleeping(int u,int v){
        Scrawl f{r,u*2,v*2,3,1};
        int h=int(std::sin(t*2));
        f.pen(0x101123,{{-8,-4},{2,-3},{13,-17},{21,-4},{25,-3}},9);
        f.pen(0x41405a,{{-8,-4},{2,-4},{13,-18},{20,-4}},6);
        f.seg(11,-17,18,-7,0x595773,2);f.seg(18,-4,25,-2,0x28182b,4);
        f.fill(0x1c1730,{{-11,0},{-14,-21},{-9,-30+h},{1,-32+h},{14,-27+h},{8,-15},{-1,-4}});
        f.fill(0x543044,{{-10,-3},{-12,-21},{-7,-29+h},{2,-30+h},{9,-26+h},{5,-16}});
        f.pen(cut,{{-10,-25},{-6,-24},{-6,-11},{-12,-2}},2);
        f.pen(0x26223b,{{-7,-20},{-5,-12},{7,-15},{14,-17}},7);
        f.pen(0x68455c,{{-7,-24},{-5,-15},{7,-16},{14,-18}},5);
        f.oval(15,-17,4,3,0x95878b);f.seg(12,-18,15,-15,0xd6b38e,2);
        f.oval(11,-25+h,8,8,0x211731);f.oval(14,-24+h,6,5,0xc27c5c);
        f.fill(0x2a1d32,{{3,-24+h},{2,-31+h},{7,-34+h},{15,-33+h},{22,-28+h},
            {17,-21+h},{16,-25+h},{12,-20+h},{11,-24+h},{8,-22+h}});
        f.pen(0x8e4a42,{{2,-30+h},{7,-33+h},{12,-32+h},{16,-31+h}});
        f.seg(16,-22+h,19,-24+h,0x421e30);
        f.seg(-9,-22,0,-26,heart,3);
    }
    void watch(){
        bool last=n==6,lit=n<3,returning=a.turned&&last;
        sky(0x070f26,0x255067,130,360,false,true);
        for(int j=0;j<8;j++){
            int u=28+64*j,h=94-int(hash(j,6)%24);
            tower(u,133,38,134-h,0x12283a,0x315567,0x81564a,j%2);
        }
        water(130,0x174151,night,350,0x5bcac8,.44f);
        if(n!=6)rain(.6f);
        for(int j:{27,424,461})post(j,157,j==27?128:70,false,false);
        dock(-10,289,161,79,false,false);
        for(int j=0;j<5;j++)timber(1,153+j*6,264,153+j*6,4);
        if(n==2){
            for(int j=0;j<8;j++){
                int u=j*19-3;
                b(u,68,18,83,night);b(u+1,70,16,79,deep);
                b(u+1,68,16,3,reed);
                for(int i=0;i<9;i++)if(j!=6||i!=4)b(u+5,80+i*7,3+(i*j+5)%9,2,0x557073);
                else b(u+3,79+i*7,12,5,0x916456);
            }
        }
        if(n==0||returning){
            float p=n==0?1:std::clamp(a.litTime*1.32f,0.f,1.f);
            clerk(72+int(51*p),153,n==0||a.litTime>.28f);
        }
        sleeping(185,153);
        int x0=249,y0=131;
        chainOfGlass(x0,y0,lit);
        if(lit){
            lantern(x0,y0,true);gleam(x0,y0,73,fire,.37f);
        }else for(int j=0;j<16;j++){
            int age=(int(t*17)+j*3)%47;
            b(x0-age/3+int(3*std::sin(age*.25f+t)),y0-3-age,3,1,mix(0x9bacad,0x20384e,age/48.f));
        }
        if(returning&&a.litTime>.26f){
            float warm=std::clamp((a.litTime-.26f)*2,0.f,1.f);
            gleam(145,126,125,0xff9551,warm*.46f);
            for(int j=0;j<7;j++)b(137+j*6,149+int(hash(37,j)%9),8,1,cut);
        }
    }
    void chainOfGlass(int u,int v,bool lit){
        b(u-7,v-6,15,22,night);b(u-5,v-4,11,16,lit?fire:slateBlue());
        b(u-3,v-3,2,11,lit?gold:0x53627b);
        seg(u-8,v-6,u+8,v-6,0xab6744,3);b(u-10,v+15,20,4,heart);b(u-9,v+15,18,1,cut);
        pen(0x86645c,{{u-6,v-7},{u-3,v-12},{u+3,v-12},{u+6,v-7}});
    }
    void apprentice(){
        sky(0x151731,0x7d3f50,141,307,false,true);
        for(int j=0;j<8;j++)tower(14+j*69,142,42,98,deep,cut,gold,false);
        water(141,0x19304a,night,133,fire);
        if(!row){
            b(0,0,218,156,night);b(57,17,130,123,bark);b(65,24,114,102,cut);
            b(67,26,110,98,0xef8850);
            for(int j=0;j<4;j++)timber(68+35*j,23,68+35*j,132,5);
            timber(52,53,202,53,6);
            if(n!=6){
                Riverman(r,237,260,3,1,t).deckFigure(true,true);
                b(20,126,212,29,bark);timber(24,126,218,126,7);
                int k=87+int(5*std::sin(t*2)),h=88+int(7*std::cos(t*2));
                fill(0xffdda0,{{k-6,h},{k,h+4},{k+7,h},{k+15,h+14},{k+9,h+18},
                                  {k+7,h+14},{k+5,h+31},{k-12,h+31},{k-10,h+15},{k-17,h+17},{k-20,h+14}});
                seg(k-7,h+12,k-10,h+28,0xd79b69,2);
                gleam(120,67,79,0xffa653,.18f);
            }
            int m=320+int(9*std::sin(t*.6f));
            skiff(m*2,275+int(3*std::cos(t*2)),2,1,n==6,true);
            if(n!=6)Riverman(r,m*2,272,2,1,t).deckFigure(false,n>=2);
            if(n==3||n==5)lantern(409,57,true);
        }else{
            for(int u:{67,382})timber(u,1,u,162,15);
            timber(0,39,464,39,12);lantern(86,61,true);
            dock(0,480,172,87,false,false);
            skiff(482,289,3,1,false,true);
            if(n>=4){
                Riverman(r,437,291,3,-1,t).deckFigure(false,n==6);
                Riverman(r,528,291,3,1,t).deckFigure(true,n==6);
                if(n==6)Carving{{r,483,222,1,1}}.token();
            }else{
                seg(170,80,256,143,bark,7);seg(170,80,256,143,fire,2);
                seg(161,75,184,90,cut,10);
                if(n==2||n==3){
                    fill(0xdab486,{{198,81},{286,72},{292,127},{201,132}});
                    pen(heart,{{215,114},{231,123},{269,119},{281,106},{218,108},{231,115}},2);
                    seg(247,90,249,109,bark,2);
                    pen(cut,{{248,88},{222,100},{248,103}});
                }
            }
        }
    }
    void paint(){
        if(row==2)watch();else apprentice();
        for(int j=0;j<15;j++){
            r.blend(j*5,0,5,365,night,.87f-j*.055f);
            r.blend(955-j*5,0,5,365,night,.87f-j*.055f);
            r.blend(0,288+j*6,960,6,night,j*.067f);
        }
    }
};
