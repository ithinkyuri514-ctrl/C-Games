// The hullwright and the soulwright are drawn at three distances. In close
// views the shoulders, hair, gaze and lids run on independent clocks.
struct Riverman:Scrawl {
    static constexpr C black=0x100f22,slate=0x232239,walnut=0x472236,brown=0x673044,
        red=0xa84240,orange=0xe27a45,butter=0xffda88,light=0xffe9ba,
        cyan=0x88f3df,cold=0x459eb2,blue=0x23637c,deep=0x193d59;
    float time;
    Riverman(Renderer& s,int px,int py,int scale,int facing,float t):Scrawl{s,px,py,scale,facing},time(t){}
    void plait(int u,int v,int n,int breeze){
        for(int j=n-1;j>=0;j--){
            int a=u+j*breeze/5+j%2*2, e=v+j*6;
            oval(a,e,6-j/6,6,black);
            fill(walnut,{{a-4,e-2},{a,e-4},{a+4,e-2},{a+5,e+1},{a+1,e+5},{a-4,e+2}});
            pen(0x9e4e44,{{a-4,e-2},{a-2,e-3},{a,e-1}});
            pen(slate,{{a+3,e-1},{a,e+1},{a-1,e+4}});
            p(a+4,e,0x95605a);
            if(j%3==1){seg(a-4,e+1,a+2,e+4,orange);b(a-2,e+2,2,1,butter);}
        }
    }
    // Portrait looking left. Head origin is at the parting. Eye line +40.
    #include "render_close_faces.inc"
    void tang(bool soul=true){
        int startY=y;
        y+=acting::px(z*take.shoulder);
        int wind=acting::px(2.7f*std::sin(time*1.97f)+1.14f*std::sin(time*3.14f-.91f));
        C rim=soul?cyan:butter,delph=soul?0x4ba4b2:orange,neck=0x9b4d49;
        // Fold of the winter coat, linen body, sailmaker's harness.
        fill(black,{{-16,63},{21,54},{36,70},{60,81},{69,117},{-63,117},{-53,89},{-32,79}});
        fill(deep,{{-7,67},{23,60},{32,71},{54,80},{65,113},{-56,113},{-48,88},{-32,84}});
        fill(0x226278,{{19,71},{51,80},{55,88},{39,84},{33,89},{20,113},{-17,113},{-4,98}});
        fill(cold,{{20,76},{39,79},{44,82},{27,82},{12,96},{-7,106}});
        fill(0xc88b55,{{-31,81},{-16,84},{14,77},{-15,116},{-28,116}});
        fill(light,{{-28,85},{-13,91},{-5,86},{-18,105}});
        fill(0x703533,{{20,78},{29,80},{8,113},{-4,114}});
        pen(0xcb7743,{{21,79},{7,100},{0,113}},2);pen(orange,{{27,81},{10,112}});
        for(int u=0;u<6;u++)p(22-3*u,84+5*u,butter);
        fill(0x36677c,{{41,98},{53,83},{62,96},{46,91}});
        pen(delph,{{38,76},{58,81},{64,97},{65,115}},2);
        pen(rim,{{42,76},{54,79},{61,87}});
        seg(-48,85,-54,105,orange,2);
        // Wind lifts the loose ends of the scarf.
        fill(0x67233b,{{14,71},{37,64},{60,70+wind},{89,61+wind*2},{76,75+wind},{65,78},{48,77},{29,74},{11,82}});
        pen(0xd3493b,{{30,69},{51,73+wind},{71,70+wind},{87,62+wind*2}},2);
        for(int j=0;j<3;j++)seg(78-j*5,69+wind*2+j*2,91-j*4,60+wind*2+j*4,orange);
        fill(neck,{{-11,53},{18,47},{13,69},{27,73},{-14,90},{-26,82},{-13,71}});
        fill(0xcc6d52,{{12,49},{13,65},{18,72},{-10,82},{-3,69}});
        fill(0x682536,{{-25,74},{-9,80},{20,65},{28,72},{-12,93},{-35,83}});
        fill(0xb03836,{{-29,74},{-12,80},{21,66},{19,73},{-12,87},{-29,83}});
        pen(0xe77346,{{-31,77},{-19,80},{-10,81},{11,73}},2);
        pen(orange,{{-26,84},{-13,89},{8,79}});
        b(-26,81,3,2,butter);
        plait(27,58,10,wind+3);
        int oldX=x;
        x+=d*acting::px(z*take.lean);y=startY+acting::px(z*take.nod);
        // Layered back hair. The stray locks move separately from the bun.
        fill(black,{{-33,39},{-36,26},{-32,11},{-23,3},{-11,-2},{1,-4},{18,0},{32,8},{38,21},{41,33},{37,48},{42+wind,61},{31,56},{34,65},{22,61},{5,67},{-20,53}});
        oval(35,21,15,16,black);oval(36,20,13,14,walnut);
        pen(0x904544,{{29,8},{38,6},{46,12},{48,20},{42,28}},2);
        pen(slate,{{31,16},{35,11},{42,12},{43,16},{39,19},{37,18}},3);
        pen(delph,{{40,6},{48,11},{50,17},{48,23}},2);
        pen(rim,{{46,9},{49,13},{50,18}});
        fill(0x422132,{{-30,17},{-7,2},{15,0},{28,8},{33,22},{14,41},{7,60},{-24,59}});
        pen(0x272238,{{18,30},{27,38},{27,48},{34+wind,57},{43+wind,59}},3);
        pen(delph,{{32,31},{36,46},{45+wind,53},{49+wind,51}});
        // Nose, chin, throat and reflected light are separate colour masses.
        fill(walnut,{{-25,21},{-5,11},{16,27},{17,48},{-3,65},{-20,72},{-27,70},{-30,59},{-31,54},{-38,51},{-32,44},{-33,34}});
        fill(0xd47954,{{-28,22},{-10,12},{16,27},{10,48},{-4,64},{-20,70},{-25,69},{-29,60},{-29,54},{-36,51},{-31,44},{-31,32}});
        fill(0xf79e67,{{-28,24},{-9,15},{4,33},{2,48},{-5,58},{-18,66},{-26,65},{-30,53},{-35,51},{-29,44},{-30,30}});
        fill(0xffc681,{{-27,23},{-15,22},{-17,30},{-28,36},{-29,40},{-31,37}});
        fill(0xffc981,{{-24,46},{-9,43},{-5,46},{-14,50},{-23,51}});
        fill(0xf1825e,{{-22,49},{-7,47},{-4,50},{-12,54},{-25,53}});
        pen(0xffdf95,{{-30,33},{-31,41},{-30,44},{-35,50},{-32,51}},2);
        b(-30,51,4,1,neck);p(-31,50,light);
        pen(butter,{{-28,60},{-27,64},{-24,68},{-21,68}},2);
        for(int a=0;a<8;a++)p(-20+int(hash(a,2)%12),48+int(hash(2,a)%4),0xc26843);
        eyes(true);lips(true);tear(true);
        // Ear, dangling fish hook and pearl.
        oval(8,44,6,8,0xc96a53);oval(7,44,5,6,0xf19866);
        pen(neck,{{5,44},{8,40},{11,41},{10,46},{7,47}},2);
        seg(8,51,9+wind/3,57,orange);
        b(7,49,3,2,light);b(8+wind/3,55,3,4,butter);p(9+wind/3,59,cyan);
        // Fringe rimmed by the last light over the water.
        fill(black,{{-35,37},{-33,14},{-23,5},{-5,0},{20,5},{33,24},{26,51},{19,57},{17,39},{8,37},{2,47},{3,31},{-8,23},{-11,17},{-15,25},{-28,31},{-21,23}});
        fill(walnut,{{-31,18},{-18,7},{-7,5},{-19,13},{-21,18},{-31,27}});
        fill(0x382135,{{-8,10},{8,7},{21,15},{28,25},{14,21},{19,30},{10,26},{6,35},{-2,24},{7,27}});
        pen(0x934145,{{-7,8},{-3,17},{11,25},{14,34}},2);
        pen(brown,{{-6,6},{8,11},{12,18},{20,21}},2);
        pen(0x824044,{{-13,9},{-17,19},{-27,26}},2);
        pen(orange,{{-34,22},{-31,13},{-24,6},{-10,1},{1,0}},2);
        pen(butter,{{-34,20},{-31,14},{-28,12},{-23,6},{-18,5}});
        pen(0xaa5344,{{-29,15},{-25,13},{-20,8}});
        pen(walnut,{{-28,21},{-35,30},{-38,43},{-37+wind,48}},2);
        pen(black,{{1,26},{3,34},{0,47},{4+wind,58},{10+wind,60}},2);
        pen(delph,{{15,1},{24,6},{28,11},{32,23},{29,34}},2);
        pen(rim,{{18,4},{24,7},{28,12}});
        seg(14,29,48,-1,0xbc6846,2);seg(16,26,48,-2,butter);
        oval(34,11,4,3,orange);star(35,10,2,light);
        for(int j=0;j<3;j++)pen(j==0?butter:orange,{{31+j*3,12-j*2},{35+j*3,23-j*2},{33+wind+j*4,33-j*3}});
        gesture(true);
        x=oldX;y=startY;
    }
    void smith(bool young=false){
        int startY=y;
        y+=acting::px(z*take.shoulder);
        int hair=acting::px(std::sin(time*1.7f)*2+1.12f*std::sin(time*3.1f));
        C shade=0x672d39,warm=0x9a5149,skin=0xcf7856,beam=0xfaab69;
        fill(black,{{-22,62},{18,61},{33,74},{56,87},{69,126},{-65,126},{-55,90},{-40,81}});
        fill(slate,{{8,73},{32,78},{57,91},{65,119},{-49,119},{-52,90},{-22,77}});
        fill(0x334359,{{16,76},{24,74},{44,88},{24,88},{3,107},{-10,108}});
        fill(0x426277,{{26,87},{51,89},{32,96},{21,116},{5,111}});
        pen(blue,{{-54,91},{-41,83},{-29,85},{-43,96},{-49,116}},3);
        pen(0x5c7891,{{52,88},{61,101},{64,113}},2);
        fill(0x683339,{{-7,56},{23,46},{23,73},{36,79},{-7,95},{-20,82}});
        fill(warm,{{3,55},{16,50},{11,76},{-9,82}});
        // Faded neckcloth. Bronze clasps mark the seven joins.
        fill(0x69253a,{{-32,69},{-7,77},{16,68},{31,64},{44,78},{15,89},{-13,108},{-44,78}});
        fill(0x9c333e,{{-39,76},{-11,79},{17,72},{27,66},{37,73},{10,82},{-18,97}});
        pen(0xc84e3e,{{-35,79},{-20,84},{-5,81},{29,69}},3);
        pen(orange,{{-34,76},{-25,79},{-14,79}});
        pen(0x552637,{{-31,82},{-16,88},{-2,89},{19,81}},2);
        for(int j=0;j<7;j++){
            int u=26-j*6,v=80+j*4;
            oval(u,v,2,2,0x753d39);b(u-1,v-1,3,2,orange);p(u-1,v-1,butter);
        }
        fill(0x562938,{{31,81},{44,84},{17,120},{4,120}});
        pen(0xba7153,{{35,84},{13,117}},2);
        int xx=x;
        y=startY+acting::px(z*take.nod);x+=d*acting::px(z*take.lean);
        // His hair is streaked with white on the side facing the steam.
        fill(black,{{-25,44},{-37,34},{-34,27},{-39,15},{-30,16},{-24,6},{-7,2},{-6,-2},{5,0},{22,-3},{19,3},{38,6},{33,12},{42,21},{36,25},{40,39},{34,38},{35,55},{32,51},{27,64},{17,69},{-6,53}});
        fill(shade,{{-31,22},{-6,12},{16,19},{17,46},{14,55},{-6,70},{-23,74},{-30,70},{-32,56},{-39,51},{-32,40}});
        fill(skin,{{-30,21},{-5,14},{17,24},{4,51},{-5,59},{-22,69},{-29,64},{-32,55},{-38,51},{-30,42}});
        fill(warm,{{-17,32},{4,22},{16,26},{6,48},{-5,53},{-14,54},{-10,46},{-5,43}});
        fill(beam,{{-29,23},{-14,18},{-23,33},{-31,37}});
        fill(0xed955e,{{-17,44},{-4,41},{2,47},{-9,50},{-19,50}});
        pen(butter,{{-32,33},{-31,42},{-37,50},{-34,51}},2);
        seg(-34,52,-29,52,shade,2);
        eyes(false);
        if(!young){
            fill(0x522934,{{-31,56},{-22,53},{-6,58},{8,39},{1,63},{-15,76},{-28,76},{-32,69}});
            fill(0x713939,{{-27,67},{-17,64},{-4,58},{-8,67},{-21,71}});
            for(int j=0;j<32;j++){
                int u=-25+int(hash(j,61)%24),v=65+int(hash(j,8)%6)-(u+22)/4;
                seg(u,v,u-1,v+2,j%4?shade:0xaa6854);
            }
            pen(0xd2875f,{{-29,64},{-30,67},{-28,71},{-25,73}},2);
        }
        lips(false);tear(false);
        oval(11,42,6,8,warm);oval(11,42,5,6,skin);
        pen(shade,{{7,42},{10,38},{13,39},{12,44},{9,45}},2);
        b(12,48,2,2,orange);
        fill(black,{{-40,23},{-32,16},{-28,10},{-12,6},{15,7},{23,34},{10,31},{4,44},{-4,29},{-8,34},{-11,21},{-17,27},{-16,19},{-28,29},{-24,20}});
        fill(0x30243a,{{-33,16},{-16,6},{1,5},{-20,17},{-15,10}});
        fill(0x28253b,{{-1,5},{14,4},{35,12},{21,12},{35,21},{16,18},{25,27},{8,23}});
        pen(blue,{{23,5},{34,9},{29,11},{40,18}},2);
        pen(cold,{{36,28},{37,36},{33,33},{31,46}});
        pen(0xf19851,{{-37,18},{-29,15},{-23,8},{-12,4},{-6,4}},2);
        pen(butter,{{-31,15},{-26,10},{-18,7}});
        pen(0xb36247,{{-29,21},{-18,13},{-7,12},{-11,16}},2);
        if(!young){
            fill(0x697887,{{-13,11},{-2,7},{18,12},{12,12},{23,22},{10,17},{15,23},{6,20},{-3,10}});
            pen(0xe8c298,{{-13,10},{-5,8},{2,9},{7,12}},2);
            pen(0xbbadb0,{{-3,13},{5,19},{8,24}},2);
            pen(0x798692,{{9,24},{3,31},{4,39}},2);
            for(int j=0;j<4;j++)seg(-6+2*j,22+j*3,-1+2*j,20+j*3,0xa45d4d);
        }
        pen(black,{{-20,12},{-29,18},{-35+hair,26},{-38+hair,26}},2);
        gesture(false);
        x=xx;y=startY;
    }

    // Supporting figures in the ferry album and aboard the skiffs.
    void deckFigure(bool woman,bool reach){
        if(z==1&&!woman){
            Wayfarer(r,x,y,Body::Vessel,-d,time,false,false,nullptr).paint();return;
        }
        StageActor a(r,x,y,z,d,time,woman?StageActor::Tang:StageActor::Smith);
        float amount=reach?acting::ease(time,.26f,1.54f):0.f;
        int lift=acting::px(3*std::sin(time*2.6f));
        a.palm=acting::move(a.palm,{-31,-56+lift},amount);
        a.farPalm=acting::move(a.farPalm,{-24,-44+lift/2},amount);
        a.head.v+=acting::px(amount*3);a.head.u-=acting::px(amount*4);
        a.wrist=amount>.6f?2:0;
        a.paint();
    }
};

// There is no borrowed coat or hairpin on the baker. Her apron, braid,
// flour and patched shoes distinguish her at either distance.
struct FerryFolk:Scrawl {
    static constexpr C ink=0x141326,black=0x211529,cloth=0xebbc85,white=0xffe6b6,
        dough=0xffbf8b,cheek=0xe78b61,brun=0x683136;
    void apricot(float t,bool bedside){
        using namespace acting;
        if(z>1){
            StageActor a(r,x,y,z,d,t,StageActor::Baker);
            if(bedside){
                a.head.u-=5;a.head.v+=4;a.chest.u-=5;
                a.palm={-32,-31};a.farPalm={-30,-34};a.up=1;
                a.anxiety=.61f;
            }else{
                float wave=hold(t,.71f,1.52f,4.27f,5.13f);
                a.palm=arc({-12,-39},{-27+px(std::sin(t*8)*7),-70},wave,6);
                a.farPalm={-11,-37};a.smile=1;
                a.mouth=wave>.7f&&std::sin(5.47f*t)>.3f?4:0;
                a.head.v+=px(2*beat(t,.7f,1.04f,1.66f));
            }
            a.paint();return;
        }
        // At street scale the head is nineteen pixels wide. Hand-place
        // the eye and the flour streak so neither falls between samples.
        float phase=std::fmod(t+.41f,6.74f);
        float listen=bedside?hold(phase,2.33f,2.85f,4.26f,4.81f):0;
        float breathe=std::sin(2.1f*t);
        int lean=bedside?-2+px(2*listen):0;
        int move=px(.84f*breathe);
        int h=-31+move+(bedside?1:0)-px(2*listen);
        for(int j:{-1,1}){
            int u=j*4;
            seg(u,-13,u,-2,ink,6);seg(u,-11,u,-3,0x714060,4);
            b(u-4,-3,7,4,ink);b(u-3,-3,5,2,brun);b(u-2,-6,4,1,dough);
            b(u-4,-2,3,1,cloth);
        }
        fill(ink,{{lean-7,h+8},{lean+4,h+5},{8,-17},{10,-6},{-8,-6},{-8,-16}});
        fill(0x803958,{{lean-6,h+9},{lean+4,h+7},{6,-17},{8,-8},{-6,-8},{-7,-16}});
        pen(0xd6775f,{{3,h+8},{6,-17},{7,-10}});
        fill(0xc47351,{{lean-5,h+9},{lean+2,h+10},{4,-16},{6,-8},{-6,-8},{-7,-13}});
        fill(cloth,{{lean-6,h+9},{lean+1,h+11},{0,-16},{3,-9},{-5,-9},{-6,-15}});
        pen(white,{{lean-5,h+9},{-3,h+11},{0,h+10},{1,h+7}});
        b(-4,-14,6,4,0xb1674c);b(-4,-13,5,2,dough);p(-2,-13,white);
        pen(brun,{{lean-4,h+7},{lean,h+10},{5,h+5}},3);
        seg(lean-3,h+8,0,h+9,0xf66248);
        int oldX=x,oldY=y;
        x=tx(lean);y=ty(h);
        for(int j=5;j>=0;j--){
            int u=5+j/2+j%2+px(j*.14f*std::sin(t*3-j*.31f)),b0=1+j*2;
            oval(u,b0,3,3,ink);oval(u,b0,2,2,0x91394a);
            seg(u-1,b0-1,u+1,b0,0xe58350);p(u-1,b0-1,dough);
        }
        b(6,10,6,2,0xbf3046);p(7,10,0xffb15c);p(10,10,0xf45c44);
        fill(ink,{{-9,-2},{-7,-8},{5,-7},{9,0},{5,5},{-1,9},{-6,8},{-8,4},{-10,3}});
        fill(cheek,{{-8,-2},{-5,-5},{4,-4},{6,0},{1,6},{-5,7},{-8,2}});
        fill(dough,{{-8,-2},{-6,-4},{-1,-4},{-2,1},{-5,6},{-7,4},{-9,3}});
        b(-9,2,2,1,white);b(-3,2,4,2,0xef7552);
        pen(white,{{-3,4},{-1,4},{0,3}});p(-3,3,brun);p(-5,3,brun);
        int eye=-5+int(bedside&&listen<.44f),q=int(bedside&&listen<.62f);
        seg(-7,-3-q,-3,-3,brun);p(-2,-2,brun);
        int shut=blink(t,.57f);
        if(shut==2)pen(ink,{{-7,0},{-5,1},{-3,0}});
        else{
            b(-7,-1,5,3,white);b(eye-1,-1+shut,3,3-shut,ink);
            p(eye,q,white);p(eye-1,1,0xb0593e);
            pen(ink,{{-8,-1+shut},{-6,-2+shut},{-3,-2+shut},{-2,-1+shut},{-1,-2+shut}});
        }
        seg(-7,5,-4,bedside?5:4,brun);b(-6,6,2,1,cloth);
        fill(0x662b39,{{-9,-4},{-6,-7},{6,-7},{9,-1},{8,4},{5,3},{4,-2},{1,1},
                      {-1,-4},{-4,-3},{-3,-5},{-8,-3}});
        pen(0xe48753,{{-6,-6},{-2,-6},{1,-4},{2,-1}});
        oval(4,2,2,2,cheek);b(3,1,2,1,dough);p(4,4,white);
        fill(ink,{{-10,-3},{-11,-6},{-8,-10},{-2,-12},{6,-11},{10,-7},{11,-3},{8,2},{3,-4},{-2,-6}});
        fill(0xb36951,{{-10,-4},{-9,-7},{-5,-10},{4,-10},{9,-7},{10,-3},{8,1},{3,-5},{0,-6}});
        fill(cloth,{{-9,-5},{-8,-8},{-3,-11},{4,-9},{8,-7},{9,-4},{4,-6},{0,-7}});
        pen(white,{{-9,-6},{-6,-9},{-2,-10},{2,-10}});
        for(int j=0;j<3;j++)seg(2+j*2,-7+j,3+j*2,-8+j,0xbc4144);
        x=oldX;y=oldY;
        P hand=bedside?P{-15,-16+move}:P{-6,-14+move};
        P elbow=bedside?P{-6,-16}:P{5,-14};
        pen(ink,{{lean+1,h+11},elbow,hand},6);
        pen(0x90425e,{{lean+1,h+11},elbow,hand},4);
        seg(lean,h+10,elbow.u,elbow.v-2,0xdc7a61);
        seg(hand.u+3,hand.v-1,hand.u+3,hand.v+1,cloth,2);
        b(hand.u-2,hand.v-1,5,3,cheek);b(hand.u-2,hand.v-1,4,1,cloth);
        p(hand.u,hand.v,white);
    }
    #include "render_river_crowd.inc"
};
