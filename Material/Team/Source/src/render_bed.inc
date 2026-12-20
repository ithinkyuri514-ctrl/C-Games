// The bed stands in a small lean-to at the west wall of the inn. Seen
// from the other side, only the crease, brass fish and pulse remain.
struct InnCot:Scrawl {
    const Game& g;
    float t;
    bool soul,woke;
    C iron,oak,rim,glint,night,quilt,lining;
    InnCot(Renderer& rr,const Game& game,int u,int v):
      Scrawl{rr,u,v,1,1},g(game),t(game.reducedMotion?1.3f:game.time),soul(g.spirit),woke(game.save.bosses[2]){
        iron=soul?0x121839:0x201627;
        oak=soul?0x304d71:0x60303a;
        rim=soul?0x629fc6:0xce734c;
        glint=soul?0x8ff8df:0xffce7e;
        night=soul?0x101933:0x281725;
        quilt=soul?0x33527a:0x923631;
        lining=soul?0x6dddde:0xe89656;
    }
    void linePost(int location){
        int n=palm::choice(g.save,location);
        float pulse=.5f+.5f*std::cos(t*2.7f);
        if(palm::hidden(g,location))return;
        for(int j=-1;j<=1;j+=2){
            seg(13*j,0,10*j,-23,iron,5);seg(13*j-1,-1,10*j-1,-21,rim,2);
            seg(13*j,-4,0,-14,oak,3);
            b(12*j-3,-5,7,3,iron);b(12*j-2,-4,4,2,rim);
        }
        b(-10,-24,21,19,iron);
        b(-12,-28,25,6,oak);b(-12,-28,25,1,rim);
        oval(0,-20,12,12,oak);oval(0,-20,10,10,rim);
        oval(0,-20,9,9,iron);
        for(int i=0;i<=24;i++){
            int y1=int(4*std::sin(2.1f*t+i*.56f));
            p(i-12,-18+y1,glint);
        }
        pen(iron,{{-8,-28},{-4,-37},{3,-36},{7,-29}},4);
        pen(rim,{{-8,-29},{-4,-37},{3,-36},{7,-29}});
        seg(-3,-37,-3,-56,iron,3);seg(-2,-37,-2,-56,rim);
        seg(-7,-50,5,-50,glint);
        oval(-3,-56,3,3,iron);oval(-3,-56,1,1,glint);
        Carving{{r,x+1,y-41-int(2*pulse),1,1}}.token(true,soul);
        gleam(0,-41,24,glint,n?.08f:.22f+.18f*pulse);
        if(!n)star(0,-66+int(3*pulse),3,glint);
    }
    void atInn(){
        x-=6; // Leave a little floor between the cot and the downstairs counter.
        b(-34,-79,61,79,night);
        for(int j=-77;j<-8;j+=6){
            b(-34,j,58,5,j%4?mix(iron,oak,.45f):oak);
            for(int n=0;n<5;n++)b(-33+int(hash(j,n)%49),j+2,5,1,iron);
        }
        for(int s:{-1,1}){
            int u=-4+s*25;
            b(u-2,-80,5,78,iron);b(u-2,-80,1,65,rim);
        }
        // A small stained window over the shelf of remedies.
        oval(-12,-59,14,13,iron);b(-26,-58,29,19,iron);
        oval(-12,-58,11,10,soul?0x1e5c81:0x674455);b(-23,-58,23,13,soul?0x1e5c81:0x674455);
        pen(rim,{{-25,-45},{-25,-58},{-22,-65},{-13,-71},{-5,-69},{0,-60},{0,-45}});
        b(-13,-68,2,26,iron);b(-24,-56,25,2,iron);
        for(int j=-22;j<=-4;j+=6){
            b(j,-49,4,7,iron);b(j,-48,3,5,j%4?rim:0x259582);b(j+1,-51,2,3,lining);
            p(j+1,-47,glint);
        }
        b(-30,-43,35,4,iron);b(-30,-43,35,1,rim);
        for(int j=0;j<4;j++){
            int u=19-j*4;
            int hang=24+int(8*std::sin(j*.7f+.25f*t));
            b(u-3,-82,6,hang,quilt);
            b(u-2,-82,1,hang,rim);b(u-2,-84+hang,5,1,glint);
        }
        b(-34,-79,60,5,iron);b(-34,-80,60,1,rim);
        b(5,-72,1,24,rim);b(1,-63,10,7,iron);b(3,-62,6,5,glint);
        gleam(6,-60,31,glint,.27f+.04f*std::sin(5*t));
        int h=int(.94f*std::sin(2.4f*t)+.6f);
        if(!soul)FerryFolk{{r,x+19,y-2,1,1}}.apricot(t,!woke);
        for(int s:{-1,1}){
            int u=-6+s*21;
            b(u-2,-21,5,21,iron);b(u-1,-21,2,19,oak);p(u,-20,glint);
        }
        b(-27,-17,43,9,0xcd9160);
        b(-28,-17,44,2,glint);b(-28,-14,44,1,oak);
        oval(-18,-18,8,3,lining);
        if(!soul&&!woke){
            // The smith still has his shirt, ash-grey sideburn and brass ring.
            int base=y;y+=h;
            fill(iron,{{-27,-20},{-28,-25},{-24,-25},{-26,-29},{-17,-28},{-14,-26},
                       {-11,-29},{-10,-26},{-7,-24},{-5,-20},{-11,-16},{-23,-16}});
            fill(0x763139,{{-22,-24},{-17,-26},{-13,-25},{-11,-27},{-9,-23},{-7,-21},
                         {-12,-17},{-19,-18}});
            fill(0xe08b55,{{-20,-25},{-16,-26},{-13,-24},{-11,-27},{-10,-24},{-8,-22},
                         {-11,-20},{-15,-21},{-20,-19}});
            seg(-11,-27,-13,-25,glint);seg(-10,-24,-11,-23,0x5c2335);
            seg(-15,-24,-16,-22,iron);p(-17,-22,iron);p(-16,-21,0xf5af66);
            pen(0x3b2a43,{{-26,-23},{-23,-27},{-18,-28},{-20,-24},{-23,-20}},3);
            seg(-25,-26,-21,-27,0xc39175);seg(-24,-25,-19,-26,0x86768c);
            oval(-20,-20,2,2,0xb25543);p(-21,-21,0xf1ac6a);p(-18,-18,glint);
            seg(-15,-19,-9,-20,0x402436,2);p(-10,-21,rim);
            seg(-10,-17,-8,-23,0x672439,3);seg(-9,-18,-7,-22,0xea4946);
            y=base;
        }
        if(!woke&&!soul){
            fill(quilt,{{-12,-17},{-7,-24+h},{-2,-23+h},{9,-19},{15,-18},{15,-8},{-13,-8}});
            pen(lining,{{-12,-17},{-7,-24+h},{-2,-23+h},{9,-19}});
            seg(-4,-21+h,6,-17,0xffcf7a,2);oval(5,-17,2,1,0xffd997);
            for(int j=0;j<5;j++)seg(-7+j*4,-12,-5+j*4,-15,j%2?0x531934:0xbf6241);
            p(4,-17,0xffffbe);p(6,-17,oak);
            oval(-4,-22+h,3,3,iron);oval(-4,-22+h,2,2,0xf2b559);
            p(-4,-23+h,0x8ff5de);p(-4,-22+h,night);p(-5,-22+h,0xfff3c7);
            gleam(-4,-22+h,6,0x8ffff0,.24f+.13f*std::sin(4*t));
        }else{
            b(1,-22,13,8,quilt);b(1,-22,13,1,lining);b(3,-19,12,1,rim);
            seg(-19,-16,-8,-15,oak);seg(-8,-15,-6,-17,oak);
        }
        b(-30,-10,49,5,iron);b(-29,-10,47,2,rim);b(-22,-9,27,1,glint);
        if(soul&&!woke){
            gleam(-4,-24,28,glint,.27f);
            pen(glint,{{-21,-24},{-14,-24},{-9,-25},{-6,-32-h*3},{-4,-21},{0,-25},{5,-24}});
        }
        if(!woke&&soul)Carving{{r,x-3,y-35-h,1,1}}.token(true,soul);
        if(!palm::choice(g.save,palm::chapter(g,0))){
            star(-9,-53+h,3,glint);gleam(-9,-53+h,13,glint,.2f);
        }
    }
};
