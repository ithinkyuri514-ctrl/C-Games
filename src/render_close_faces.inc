    acting::Reading take;
    // Mid-blink draws the lashes over a shortened iris. Moving a whole
    // head down is not a substitute for a character looking at a hand.
    void eyes(bool her){
        using acting::px;
        const auto& a=take;
        int ar=px(a.arch),pain=px(3*a.ache),sm=px(2*a.smile);
        C brow=her?0x743333:0x3c1f30;
        C crease=her?0xc4614b:0x994037;
        C shade=her?0x8c4745:0x6b3636;
        C lash=her?0x481c31:0x31172a;
        int u=her?-19:-20,v=her?40:41;
        int l=her?-24:-25,h=(her?32:31)-ar;
        int i=h+1-pain-take.y/2;
        int tail=h+2+pain/2+sm/2;
        pen(crease,{{l,35},{-19,34-ar/2},{-13,34-ar/2},{-8,36}});
        pen(brow,{{l,i},{-18,h-1-pain/3},{-12,h},{-6,tail}},her?2:3);
        pen(shade,{{l+3,i-1},{-18,h-2-pain/3},{-11,h-1}});
        if(pain>=2){
            seg(l-2,31-pain,l,30-pain,crease);
            seg(-28,35,-27,31,her?0xffb36a:0xf58e55);
        }
        if(her){
            pen(0x86423e,{{-31,i+1},{-29,i},{-27,i+1}});
            seg(-31,39+a.y,-28,40+a.y,walnut,2);
        }
        int lid=a.lid;
        int top=v-3+lid*3+int(a.y>0)-int(a.arch>1.31f);
        int low=v+4-sm/2;
        int centre=std::clamp(u+a.gaze,-21,-15);
        if(lid==2){
            pen(crease,{{l+1,v-2},{l+6,v-1},{-12,v-2}});
            pen(lash,{{l,v+1-sm},{-20,v+3-sm},{-14,v+3-sm},{-9,v+1-sm}},2);
            seg(-13,v+3-sm,-7,v-sm,lash);
            pen(her?0xffcb7e:0xee935f,{{l+2,v+5-sm},{-18,v+6-sm},{-14,v+5-sm}});
        }else{
            int eye=v+std::clamp(a.y,-1,2);
            // Clip iris and reflections against the lid at every gaze.
            for(int row=top;row<low;row++){
                int edgeR=-11-std::max(0,row-top-3);
                int edgeL=l+1+std::max(0,top+2-row)+std::max(0,row-low+2);
                b(edgeL,row,edgeR-edgeL+1,1,row==top?0xe6aa76:her?0xffeab8:0xffdd9d);
                for(int q=edgeL;q<=edgeR;q++){
                    int f=q-centre,j=row-eye;
                    if(16*f*f+9*j*j>159)continue;
                    C tone=deep;
                    if(j>=1)tone=her?0x206676:0x445872;
                    if(std::abs(f)<2&&j<2)tone=black;
                    if(j==2&&std::abs(f)<2)tone=her?cyan:0x69a8b9;
                    if((f==-1||f==0)&&(j==-2||j==-1))tone=0xfff4c8;
                    if(f==2&&j==1)tone=butter;
                    p(q,row,tone);
                }
            }
            pen(lash,{{l,top+2},{l+4,top},{-15,top},{-11,top+1},{-8,top-1}},2);
            seg(-12,top+1,-8,top+2,lash);
            if(her){
                seg(-11,top+1,-7,top,lash);
                p(-30,40,light);
            }
            pen(crease,{{l+1,low-1},{l+4,low},{-16,low},{-12,low-1}});
            pen(her?0xffdaa1:0xffaa70,{{l+4,low+1},{-16,low+1},{-14,low}});
        }
        if(!her){
            pen(0x9b5148,{{-10,43},{-5,42},{-3,40}});
            seg(-11,45,-7,46,0xed8c5b);
            pen(0x943f3f,{{-6,36},{-5,40},{0,47},{3,48}});
            seg(-2,43,1,46,0xf3a16d);
            p(-26,41,0xffcf83);
        }else if(a.smile>.51f)seg(-9,43,-6,42,0xfe9466);
    }
    void tear(bool her){
        auto& a=take;
        if(a.wet<.24f)return;
        int v=her?44:45;
        int depth=acting::px((her?18.f:20.f)*a.roll);
        int u=her?-17:-15;
        if(a.roll<.87f){
            b(u-3,v,acting::px(a.wet*5),1,0x8d989f);
            b(u-1,v,acting::px(a.wet*3),1,light);
            p(u-2,v+1,cyan);
        }
        if(depth==0)return;
        // The cheek is convex. Leave only flecks of reflected light
        // on the trail. His beard absorbs the end of the drop.
        auto follow=[&](int j){return u+(her?1:-1)*acting::px(2.6f*std::sin(j*.17f))-j*j/90;};
        for(int j=0;j<depth;j++){
            if(j<depth-5&&j%5!=1)continue;
            int at=follow(j);
            p(at,v+j,j+4<depth?(her?0xffb573:0xc78261):(her?0xffd48b:0xf2a575));
            if(j+2==depth)p(at-1,v+j,0x8cb3b1);
        }
        int tip=follow(depth);
        if(!her&&a.roll>.91f){p(tip,v+depth-1,butter);return;}
        b(tip-1,v+depth-1,2,3,0xf2c094);
        p(tip-1,v+depth-1,0xe4ffeb);p(tip,v+depth+1,0x69a9b3);
    }
    void lips(bool her){
        using acting::px;
        auto& a=take;
        int x0=her?-29:-31,y0=her?57:59;
        int bend=px((her?3.2f:2.8f)*a.smile-1.78f*a.ache);
        int w=(her?11:13)+px(a.smile*1.7f)-int(a.ache>.72f);
        int h=0;
        if(a.mouth==1)h=1+px(1.3f*a.voice.jaw);
        if(a.mouth==2)h=3+px(1.96f*a.voice.jaw);
        if(a.mouth==3){w=7;h=2+px(2.16f*a.voice.jaw);x0--;}
        if(a.mouth==4)h=2;
        C edge=her?0x943039:0x4d2434;
        C bottom=her?0xff9671:0xd07154;
        C halo=her?0xffd38b:0xf4aa6b;
        if(!her){
            fill(0xcf7856,{{-31,57},{-25,55},{-16,58-bend},{-21,63+h/2},{-30,63+h/2}});
            seg(-30,56,-25,55,0x542537);
            seg(-23,55,-18,57-bend,0x592836);
            pen(0x482335,{{-31,66+h/3},{-29,71+h/3},{-25,74+h/3},{-18,74+h/3}});
        }
        if(h){
            fill(0x511931,{{x0,y0},{x0+4,y0-1},{x0+w,y0-bend},
                         {x0+w-3,y0+h-1},{x0+3,y0+h},{x0+1,y0+2}});
            if(a.mouth==4||a.mouth==2){
                seg(x0+1,y0,x0+w-3,y0-bend/2,light);
                if(h>=4)b(x0+2,y0+1,4,1,0xffd8aa);
            }
            if(h>2)b(x0+3,y0+h-1,std::max(2,w/3),1,0xcf5360);
        }
        pen(edge,{{x0,y0},{x0+3,y0-1},{x0+w/2,y0},{x0+w,y0-bend}});
        pen(bottom,{{x0+2,y0+h},{x0+5,y0+h+1},{x0+w-3,y0+h}});
        b(x0+3,y0+h+2,her?4:3,1,halo);
        if(a.smile>.62f){
            seg(x0+w,y0-bend,x0+w+1,y0-bend-1,edge);
            seg(x0+w+2,y0-bend-2,x0+w+3,y0-bend,her?0xd77852:0xa15148);
        }
    }
    // Foreground cuff and knuckles. The hand closes into the scarf when he
    // falters. Tang turns the back of her sleeve to the cheek before wiping.
    void gesture(bool her){
        using namespace acting;
        auto& a=take;
        float q=std::max({a.neck,a.cuff,a.cover,a.point});
        if(q<.035f)return;
        bool wipes=a.cuff>.01f,hides=a.cover>.01f,points=a.point>.01f;
        P to=wipes?move({-21,52},{-8,50},a.wipe):hides?P{-21,72}:points?P{-50,78}:P{-12,85};
        P wrist=arc({-36,138},to,q,wipes?15.f:6.f);
        int u=wrist.u,v=wrist.v;
        C seam=her?0x268398:0x456784,fold=her?0x194059:0x293859;
        C skin=her?0xfcaa70:0xcd7754,half=her?0xc75d49:0x944347;
        int dx=wipes?32:hides?22:16;
        // Fingers are farther away than the facing side of the sleeve.
        if(wipes||hides){
            // The hand is tucked up inside her sleeve.
            pen(black,{{u-10,v+2},{u-10,v-3},{u-6,v-7},{u,v-8},{u+4,v-5}},4);
            pen(half,{{u-9,v+2},{u-9,v-3},{u-5,v-6},{u,v-6}},3);
            seg(u-7,v-4,u-3,v-6,skin,2);
        }else{
        fill(black,{{u-12,v-7},{u-7,v-12},{u-1,v-12},{u+5,v-6},{u+6,v+7},{u-8,v+8},{u-13,v+2}});
        fill(half,{{u-11,v-6},{u-7,v-11},{u-2,v-11},{u+4,v-6},{u+5,v+5},{u-8,v+7},{u-11,v+2}});
        for(int j=0;j<4;j++){
            int f=u-9+j*3,g=v-8+(j==0?2:j==3?1:0);
            int length=points&&j==0?18:j==1?7:5;
            seg(f,g,f-length,g+(points?3:-2),walnut,4);
            seg(f,g-1,f-length,g+(points?2:-3),skin,3);
            seg(f,g-2,f-length/2,g-2+(points?2:-2),her?light:butter);
            seg(f,g,f+1,g+3,half,2);
        }
        seg(u-11,v+2,u-8,v-5,skin,3);seg(u-11,v,u-9,v-5,butter);
        }
        fill(black,{{u-11,v},{u-1,v-7},{u+9,v-8},{u+dx+11,v+33},
                    {u+dx+26,138},{u+1,137},{u-13,v+9}});
        fill(fold,{{u-10,v+1},{u,v-5},{u+8,v-6},{u+dx+8,v+34},
                    {u+dx+21,135},{u+3,134},{u-11,v+9}});
        fill(seam,{{u-8,v+4},{u+6,v-4},{u+dx,v+28},{u+4,v+30},{u-1,v+18}});
        pen(her?cyan:cold,{{u-10,v+2},{u-9,v+9},{u+3,v+30}});
        pen(deep,{{u+4,v+22},{u+8,v+25},{u+dx,v+26}},3);
        pen(deep,{{u-5,v+15},{u+8,v+12},{u+11,v+7}},2);
        pen(her?cold:0x667e91,{{u-4,v+16},{u+10,v+13},{u+13,v+9}});
        pen(deep,{{u+5,v+28},{u+18,v+32},{u+25,v+30}},2);
        seg(u+9,v+5,u+dx,v+24,her?0x305872:deep,2);
        // Turned linen cuff and two loose white stitches.
        fill(walnut,{{u-13,v+1},{u-1,v-8},{u+10,v-10},{u+14,v-1},{u+2,v+5},{u-10,v+12}});
        fill(her?0xfab97a:0x864741,{{u-12,v+2},{u,v-7},{u+9,v-9},{u+13,v-2},{u+2,v+3},{u-9,v+10}});
        pen(her?light:orange,{{u-12,v+3},{u,v-5},{u+9,v-7}},2);
        seg(u-6,v+5,u-3,v+3,butter);seg(u,v+1,u+3,v-1,butter);
        oval(u+7,v-3,2,2,brown);b(u+6,v-4,2,2,butter);
    }
