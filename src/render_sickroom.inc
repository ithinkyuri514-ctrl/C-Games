    // Everything at the bedside is anchored to the same coordinates in
    // both films. A flame is a little shorter by the time the smith wakes.
    void shutters(bool dawn){
        const C sill=0x49273d,shade=0x151229,linen=0xd89665;
        sky(dawn?0x413151:0x0c1630,dawn?0xff9e58:0x457483,152,221,dawn);
        for(int j=0;j<15;j++){
            int a=126+14*j,h=71+hash(j,7)%29;
            b(a,h,18,38,0x171c35);
            fill(shade,{{a-4,h},{a+6,h-11},{a+21,h+1}});
            for(int k=0;k<3;k++)b(a+2+k*4,h+4,2,4,hash(j,k)%4?0x404764:sawn);
        }
        for(int u:{0,344}){
            b(u,0,141,195,night);
            for(int j=0;j<8;j++){
                int a=u+j*18;
                b(a,8,17,173,j%3?sill:0x321b34);
                for(int k=0;k<7;k++){
                    int v=15+hash(j,k)%87;
                    b(a+2+hash(k,j)%14,v,1,3+hash(k,12)%24,k%2?0x341829:0x53283a);
                }
            }
        }
        timber(133,114,352,114,11);
        timber(133,116,133,8,12);timber(341,114,341,4,13);
        for(int u=141;u<=335;u+=32){
            timber(u,22,u,116,3);
            for(int i=0;i<3;i++){
                int v=21+i*29;
                if(u>141)seg(u-32,v,u,v+29,0x66364b);
                if(u>141)seg(u-32,v+29,u,v,0x66364b);
                b(u-1,v,3,3,night);p(u,v,cut);
            }
        }
        timber(135,22,346,22,11);timber(133,51,347,51,3);
        timber(131,109,349,109,6);
        if(dawn){
            gleam(209,78,117,fire,.46f);
            for(int j=0;j<17;j++)seg(150+j*8,29,120+j*8,81,0x80575b);
        }else{
            for(int j=0;j<92;j++){
                int v=24+(int(t*(19+hash(j,1)%33))+int(hash(j,7)%79))%78;
                int a=164+int(hash(4,j)%169)-v/5;
                seg(a,v,a-1,v+3,hash(j,0)%3?0x45637a:0x7193a2);
            }
        }
        for(int k:{0,1}){
            int a=k?343:132,side=k?1:-1;
            Scrawl drape{r,tx(a),ty(0),z,side};
            drape.fill(night,{{-53,12},{24,11},{21,134},{-9,143},{-3,86},{-26,73},{-41,51}});
            drape.fill(0x62293f,{{-49,17},{22,15},{15,121},{-6,132},{1,80},{-20,73},{-37,50}});
            for(int j=0;j<5;j++){
                drape.pen(j%2?0x893946:0x39182e,{{-41+13*j,12},{-24+9*j,51},{-2+3*j,77},{-5+5*j,118}},4);
            }
            drape.pen(0xb35b49,{{-49,18},{-38,47},{-21,67},{-4,77}});
            drape.seg(-3,78,20,75,heart,6);drape.seg(-5,76,20,74,linen,2);
            drape.seg(-1,76,-10,87,cut);drape.oval(-10,88,2,3,linen);
        }
        // Hanging bunches, an ointment jar, labelled vials of different
        // heights, one empty drawer. Iron catches anchor the two shelves.
        timber(369,28,473,28,5);
        for(int j=0;j<6;j++){
            int a=373+j*14,v=29+int(hash(2,j)%14);
            seg(a,28,a,v+5,cut);
            for(int k=0;k<9;k++){
                int u=a+int(hash(k,j)%9)-4,h=v+3+int(hash(j,k)%13);
                seg(a,v,u,h,k%2?0x394042:0x58604a);
                oval(u,h,1,2,k%2?0xa37a48:0x796343);
            }
            b(a-3,v+3,6,2,heart);p(a+2,v+3,sawn);
        }
        for(int j=0;j<3;j++){
            int v=83+25*j;
            timber(385,v,479,v,5);
            for(int k=0;k<5;k++){
                int a=390+k*18,h=7+hash(k,j)%10;
                C c=mix(0x226174,0xb54a32,(hash(j,k)%7)/6.f);
                if((k+j)%4==0){
                    b(a-1,v-9,16,7,night);b(a+1,v-8,12,5,heart);
                    b(a-1,v-9,15,1,cut);b(a+5,v-7,3,1,sawn);
                    continue;
                }
                oval(a+5,v-h+1,6,4,night);b(a-1,v-h,13,h-2,night);
                b(a,v-h,10,h-3,c);b(a+1,v-h,1,h-5,0xa6957e);
                b(a+2,v-h-6,6,7,night);b(a+3,v-h-4,4,5,c);
                b(a+4,v-h-6,3,3,cut);b(a+3,v-h/2-3,6,4,linen);p(a+4,v-h/2-2,heart);
            }
        }
        timber(0,106,49,106,6);lantern(30,68,true);lantern(369,84,true);
        // A pulse and a candle are the only clocks in the room.
        int flame=dawn?103:93;
        b(161,104,23,3,bark);b(164,103,17,2,cut);
        b(170,flame,6,105-flame,linen);b(170,flame,2,105-flame,honey);
        b(172,flame-3,1,4,bark);
        int f=int(1.8f*std::sin(6*t));
        oval(172,flame-5,3,4,sawn);seg(172,flame-5,172+f,flame-10,fire,2);
        oval(172,flame-4,1,3,honey);gleam(172,flame-4,30,fire,.34f+.04f*f);
    }
    void restingFace(bool awake,int lift,int eyelid,int speaking=-1){
        // Profile on the pillow. The eye opens before the head rises.
        C ink=0x130f20,hair=0x211829,shade=0x77303b,skin=0xd27852,lit=0xf5ac6b;
        Scrawl q{r,tx(150),ty(130-lift),z,1};
        q.fill(ink,{{-34,11},{-40,3},{-37,-10},{-29,-20},{-14,-25},{-2,-23},{6,-18},
                    {13,-21},{17,-25},{20,-25},{22,-23},{22,-19},{28,-18},{29,-15},{35,-11},
                    {36,-3},{40,6},{54,8},{43,25},{-19,24}});
        q.fill(shade,{{-31,5},{-27,-16},{-11,-22},{-2,-20},{7,-16},{17,-21},{20,-23},
                    {22,-18},{26,-16},{25,-14},{33,-10},{34,-3},{43,9},{52,12},{33,20},{1,21}});
        q.fill(0xa24c41,{{-20,-8},{-9,-19},{14,-16},{21,-19},{24,-15},{23,-11},{31,-10},
                  {33,-3},{27,7},{21,12},{13,7},{6,12},{-14,4}});
        q.fill(skin,{{-20,-12},{-12,-21},{-1,-20},{7,-16},{15,-19},{19,-23},{21,-17},
                    {26,-16},{24,-13},{31,-10},{30,-2},{23,5},{16,8},{8,3},{4,8},{-12,-4}});
        q.pen(lit,{{-16,-18},{-6,-21},{0,-20},{7,-16},{12,-17},{18,-22}},2);
        q.pen(0xffcf83,{{-8,-21},{-1,-20},{4,-18}});q.b(18,-23,2,2,honey);
        q.pen(0xd98b5c,{{11,-9},{16,-10},{23,-5}},3);
        q.pen(shade,{{20,-19},{18,-15},{19,-13},{22,-13}});
        q.pen(ink,{{0,-16},{-2,-10},{0,-4},{3,-1}},2);
        q.pen(shade,{{5,-7},{8,-4},{9,-1}});
        if(eyelid==2){
            q.pen(ink,{{9,-15},{8,-12},{8,-9},{4,-5}},2);
            q.seg(7,-11,11,-8,shade);q.seg(5,-8,8,-5,shade);
        }else{
            q.fill(honey,{{8,-16},{12,-14},{11,-10},{6,-6},{4,-10}});
            int gaze=speaking>=0?1:acting::px(acting::ease(t,2.21f,2.72f));
            q.oval(9+gaze,-13+gaze,eyelid?1:2,3,0x39354b);
            q.b(9+gaze,-15+gaze,2,3,ink);q.p(9+gaze,-15+gaze,0xffefab);
            q.b(9+gaze,-11+gaze,1,2,0x649294);
            q.pen(ink,{{9,-16},{6+eyelid,-14},{4+2*eyelid,-9},{5,-6}},2);
            q.seg(5,-7,8,-8,shade);q.b(10,-8,1,2,lit);
        }
        int gape=awake?acting::px(3*acting::beat(t,.55f,.81f,1.23f)+2*acting::beat(t,1.24f,1.44f,1.79f)):0;
        if(speaking>=0)gape=speaking==2?3:speaking==3?2:speaking?1:0;
        q.pen(ink,{{27,-16},{26,-12},{22,speaking>=0?-8:-9}},2);
        if(gape){
            q.oval(26,-13,gape,3,ink);
            if(speaking==2||speaking==4)q.b(25,-14,1,3,honey);
            q.p(26+gape,-12,0xad4542);
        }
        q.seg(26+gape,-10,30+gape,-8,lit);
        for(int j=0;j<15;j++){int a=14+hash(j,34)%17;q.seg(a,6-j%6,a+1,4-j%6,shade);}
        q.fill(ink,{{-35,15},{-43,11},{-35,7},{-42,4},{-38,-3},{-40,-13},{-36,-10},
                    {-35,-22},{-29,-20},{-20,-29},{-19,-25},{-7,-26},{-15,-17},{-10,-15},
                    {-17,-8},{-9,-5},{-16,1},{-9,6},{0,11},{-7,15},{9,19},{-1,25},{-28,22}});
        q.fill(0x39243b,{{-35,8},{-34,-12},{-30,-11},{-30,-19},{-24,-17},{-18,-22},
                          {-11,-24},{-24,-10},{-21,-4},{-12,-3},{-18,2},{-7,9},{-12,17},{-24,9}});
        q.pen(0x744558,{{-31,-5},{-25,-16},{-17,-21}});
        q.pen(0x81596a,{{-28,-2},{-18,-12},{-15,-18},{-7,-19},{-4,-25}},3);
        q.fill(0x9e7a78,{{-29,-3},{-25,2},{-17,-4},{-13,-2},{-18,3},{-5,4},{-12,9},{-26,13},{-19,6}});
        q.pen(0xd1a185,{{-26,3},{-22,5},{-17,4},{-8,3}},2);
        q.pen(lit,{{-32,-13},{-25,-19},{-17,-24},{-11,-23}});
        q.pen(0x473048,{{-14,-16},{-10,-16},{-8,-11},{-10,-6},{-5,-4}},2);
        q.oval(-3,11,8,6,ink);q.oval(-3,11,7,5,skin);
        q.pen(shade,{{-8,12},{-6,8},{-1,10},{2,10}},2);
        q.pen(lit,{{-10,11},{-7,7},{-4,7}});q.b(1,11,2,2,lit);
        q.oval(4,16,3,3,gold);q.oval(4,16,2,2,shade);q.p(2,14,honey);
        q.pen(hair,{{-15,12},{-4,18},{8,14},{14,9},{25,8},{30,2}},4);
        q.pen(shade,{{0,16},{12,12},{23,9}});
        if(awake)q.gleam(14,-8,26,gold,.14f);
    }
    void sickbed(const Game& g,bool dawn,bool pulse=false){
        using acting::ease;using acting::beat;using acting::px;
        bool bedside=g.investigation.page==bell::Page::Opening;
        bool opening=bedside&&g.investigation.item==harbor::River;
        bool waking=dawn;
        float first=waking?beat(t,.51f,.8f,1.31f):0,second=waking?beat(t,1.23f,1.44f,1.88f):0;
        float cough=first+.6f*second;
        float catchBreath=waking?beat(t,1.65f,2.36f,3.53f):0;
        float breath=(.5f+.5f*std::sin(t*2.24f-.6f))*(dawn?2.3f:1.3f)+4*catchBreath;
        if(pulse)breath+=4*beat(t,3.74f,4.87f,6.18f);
        int lift=px(9*cough+breath*.53f+(dawn?5*ease(t,2.37f,3.61f):0.f));
        int eyes=dawn?(waking&&(t<.43f||cough>.12f)?2:waking&&(t<.55f||t<2.3f)?1:acting::lid(t,3.15f)):2;
        shutters(dawn);
        b(0,160,480,45,night);
        for(int a:{41,399}){
            timber(a,121,a,190,13);oval(a,119,8,7,night);oval(a,119,6,5,cut);
            seg(a-4,118,a,115,fire);
        }
        b(46,150,359,38,bark);b(47,152,356,5,cut);
        // Brocade pillow and three ties. The position of the cheek on
        // the pillow changes when he contracts his abdomen and coughs.
        fill(0x682e40,{{93,145},{106,126},{156,127},{192,144},{186,162},{90,162}});
        fill(0xe4a26c,{{95,145},{111,129},{149,133},{185,143},{182,159},{96,160}});
        for(int k=0;k<6;k++)pen(0xb46e59,{{105+k*13,156},{108+k*13,154},{110+k*13,156}});
        // Lys leans over, checks his breathing, then eases her shoulders.
        float urgency=opening&&!pulse?beat(t,.1f,1.2f,2.83f):0;
        float release=dawn?ease(t,1.66f,3.49f):0.f;
        int lean=px(5*urgency-7*release+2*cough),n=px(1.6f*std::sin(2*t));
        int left=80+lean,eyeLine=79+lean+n;
        Sitter healer(r,g,0,t,false,false);
        healer.x=tx(left);healer.y=ty(eyeLine);healer.z=z;
        healer.down=release<.7f;healer.smile=release>.86f;
        auto instruction=opening&&!pulse&&!g.reducedMotion&&g.investigation.scene==5?
            acting::line(harbor::current(g).words.zh,t,harbor::current(g).duration):acting::Delivery{};
        healer.mouth=instruction.mouth;healer.say=healer.mouth!=0;
        healer.lift=px(1.4f*urgency+2*cough+instruction.stress);
        healer.look=px(acting::hold(t,.71f,.91f,2.f,2.28f)*2)-1;
        healer.lid=std::max(acting::blink(t,1.4f),acting::lid(t,2.1f));
        healer.blink=healer.lid==2;
        healer.lys(true);
        // The ochre shoulder goes behind the patient's face. The hand
        // on the brow is lifted in a short arc at the first cough.
        float drawBack=dawn?ease(t,.55f,1.32f):0.f;
        int touch=px(12*drawBack-2*release);
        int angle=px(10*drawBack);
        int handX=134-angle,forehead=110-touch-lift;
        pen(night,{{left+12,117+lean},{99,129},{handX-21,forehead+8}},17);
        pen(0x1a3c55,{{left+12,117+lean},{99,129},{handX-21,forehead+8}},13);
        seg(97,124,handX-22,forehead+3,0x376680,4);
        seg(handX-28,forehead+3,handX-18,forehead+14,0x76b99b,4);
        seg(handX-26,forehead+2,handX-16,forehead+11,0xf6b970,2);
        restingFace(dawn,lift,eyes);
        pen(night,{{handX-21,forehead+7},{handX-10,forehead},{handX+5,forehead}},9);
        pen(0xcd6b50,{{handX-21,forehead+7},{handX-10,forehead},{handX+5,forehead}},6);
        for(int i=0;i<3;i++){
            int bend=px(drawBack*(i*2-1));
            pen(0xf39d69,{{handX-16,forehead+3*i},{handX-7,forehead-4+3*i},{handX+8-i*4,forehead-4+i*3+bend}},2);
            b(handX+5-i*4,forehead-5+i*3+bend,3,1,honey);
        }
        seg(handX-14,forehead+6,handX-4,forehead+7,0xda7855,3);
        seg(handX-9,forehead+6,handX-3,forehead+6,0xe8985d);
        // The blanket and old red kerchief rise only over the ribcage.
        int top=118-px(breath+5*cough);
        fill(night,{{167,151-lift},{181,top},{205,top-5},{231,top-4},{254,top+2},
                     {320,130},{388,136},{402,164},{377,178},{151,177}});
        fill(0x69303a,{{169,149-lift},{184,top},{210,top-2},{231,top},{276,130},{395,147},{392,168},{159,170}});
        fill(0x802038,{{177,144-lift},{182,121-lift},{200,top-3},{201,top+14},{182,152}});
        pen(0xf0583e,{{174,146-lift},{184,125-lift},{196,top-2}},3);
        for(int k=0;k<7;k++)seg(176+3*k,144-lift-k*4,179+3*k,146-lift-k*4,gold);
        fill(0xcf7c51,{{177,152-lift},{193,top+4},{210,top-1},{233,top},{279,128},{370,137},{389,151},{361,145},{316,158},{252,152},{190,164}});
        pen(0xffc97a,{{179,149-lift},{195,top+4},{214,top},{232,top+1},{281,130}},3);
        for(int j=0;j<4;j++){
            int u=225+j*41,v=top+6+j*4;
            pen(j%2?0x8d4242:0xac5e47,{{u,v},{u-19,149+j},{u+7,143+j},{u+16,155}},4);
            seg(u-21,149+j,u-10,147+j,0xffae67);
        }
        // White porcelain of the First Kiln with its offset copper wick.
        int hx=206,hy=top+9;
        oval(hx,hy,11,8,bark);oval(hx,hy,9,6,0xbe8666);oval(hx,hy-1,8,5,0xffdf91);
        oval(hx,hy-1,5,4,0x6e3540);oval(hx,hy-2,3,3,dawn?cut:fog);
        star(hx,hy-2,2,dawn?gold:aqua);
        float firelight=pulse?beat(t,.21f,1.34f,3.31f):.2f;
        gleam(hx,hy-2,15+px(firelight*18),dawn?gold:fog,.26f+.51f*firelight);
        // The smith's forearm leads into Apricot's hands.
        int palm=147-lift/3;
        pen(night,{{176,168},{198,157-lift/2},{225,palm+4},{244,palm}},21);
        pen(0x25304c,{{176,168},{198,157-lift/2},{225,palm+4},{244,palm}},17);
        pen(0x485876,{{176,161},{205,149-lift/2},{223,palm-2}},5);
        seg(209,palm-2,215,palm+14,fire,3);
        seg(205,palm,211,palm+15,night,2);
        pen(0x9e5046,{{217,palm+6},{235,palm+2},{249,palm}},14);
        pen(0xe48756,{{218,palm+3},{234,palm},{248,palm-2}},11);
        pen(0xffbf79,{{214,palm-1},{232,palm-5},{243,palm-7}},2);
        for(int j=0;j<7;j++){
            int a=216+3*j,v=palm+1-j;
            float lit=pulse?ease(t,.73f+j*.37f,1.09f+j*.37f):0;
            C c=mix(0x954447,aqua,lit);
            seg(a,v,a+2,v+6,c,2);p(a+1,v,mix(honey,aqua,lit));
            if(lit>0)gleam(a,v+2,10,fog,.36f*lit);
        }
        Carving{{r,tx(248),ty(palm-2),1,1}}.token(false,pulse&&t>3);
        // The same sleeve and fingertips stay in contact while both
        // shoulders react to his cough. Elbows turn around the grip.
        aid(opening,dawn,pulse,top,palm,cough,release,left,lean);
        if(waking)for(int j=0;j<9;j++){
            float age=t-.68f-j*.032f;
            if(age<0||age>.45f)continue;
            int a=179+px(age*(41+j*5)),q=113-lift+px(age*(188*age-73-j*3));
            seg(a,q,a+1,q+1,aqua);
        }
        if(pulse)oldSeam(t);
        if(dawn)gleam(199,85,117,fire,.18f);
        seeds(21,true);
    }
    #include "render_bed_answer.inc"
    void aid(bool opening,bool dawn,bool pulse,int top,int palm,
             float cough,float release,int left,int lean){
        using acting::px;using acting::bend;using acting::beat;using acting::ease;
        // Two different kinds of attention. Lys watches the chest, while
        // Apricot first looks at the patient's hand and then at his face.
        int recoil=px(cough*7),worry=opening?px(3*beat(t,.52f,1.7f,4.1f)):0;
        int u=330+recoil-worry-px(8*release);
        int v=48-recoil+worry-px(4*release);
        float atHand=opening?acting::hold(t,.61f,.76f,2.32f,2.59f):
                      pulse?1-ease(t,3.82f,4.29f):.42f;
        float gasp=std::max(cough,pulse?beat(t,3.85f,4.69f,5.47f):0.f);
        float joy=dawn?.79f*ease(t,2.78f,4.53f):0.f;
        YoungBaker(r,tx(u),ty(v),z,t).portrait(joy,1-release,atHand,{},gasp);
        // The baker's right arm is on the far side of the copper fish.
        P shoulder{u-22,v+88},wrist{264,palm-9};
        P elbow=bend(shoulder,wrist,32,28,-1);
        pen(night,{shoulder,elbow,wrist},16);
        pen(0x663b51,{shoulder,elbow,wrist},13);
        pen(0x99475a,{{shoulder.u,shoulder.v-5},{elbow.u,elbow.v-5},{wrist.u,wrist.v-5}},4);
        b(259,palm-15,10,14,0xbe7760);seg(267,palm-15,264,palm-1,0xfec780,2);
        int hold=px(3*(opening?ease(t,1.1f,2.3f):.6f)+cough);
        oval(258,palm-8,9,7,heart);oval(259,palm-8,7,5,0xfab274);
        for(int k=0;k<3;k++){
            int a=246+k*4,w=palm-5-k*2;
            pen(heart,{{259,w},{a,w-3},{a-1,w+hold}},5);
            pen(0xffbd79,{{259,w},{a,w-3},{a-1,w+hold}},3);
            p(a-1,w,honey);
        }
        P nearArm{u+30,v+89},hand{272,palm+9};
        elbow=bend(nearArm,hand,52,51,-1);
        // Warm purple sleeve curves around the grasp, rolled to the elbow.
        pen(night,{nearArm,elbow,hand},25);
        pen(0x573250,{nearArm,elbow,hand},21);
        pen(0x754159,{{nearArm.u+2,nearArm.v},{elbow.u,elbow.v-2},{hand.u,hand.v-2}},15);
        pen(0x3c2238,{{elbow.u+1,elbow.v+2},{elbow.u+5,elbow.v-5},{elbow.u+10,elbow.v-9}},2);
        pen(0xbf7374,{{elbow.u+7,elbow.v+1},{elbow.u+11,elbow.v-6},{elbow.u+14,elbow.v-8}});
        pen(0x9b5064,{{nearArm.u-2,nearArm.v-8},{elbow.u,elbow.v-9},{hand.u,hand.v-9}},4);
        seg(nearArm.u+5,nearArm.v-7,nearArm.u-2,nearArm.v-11,0xef9268,3);
        pen(0x421f39,{{286,palm+3},{282,palm+12},{285,palm+19}},9);
        seg(282,palm+2,279,palm+19,0xcb8864,7);
        seg(282,palm,280,palm+17,honey,2);
        for(int j=0;j<14;j++){
            int a=288+hash(j,7)%19,l=palm+5+hash(j,19)%9;
            b(a,l,1+j%2,1,0xffd697);
        }
        pen(night,{{275,palm+10},{258,palm+11},{239,palm+6}},13);
        pen(0xd97a54,{{275,palm+10},{258,palm+11},{239,palm+6}},10);
        for(int j=0;j<4;j++){
            int a=235+j*2,w=palm+3+3*j;
            pen(0x844043,{{264,w+2},{a+8,w+1},{a,w-hold}},5);
            pen(0xffb36d,{{264,w+2},{a+8,w+1},{a,w-hold}},3);
            b(a-1,w-hold-1,4,1,0xffe7b0);
        }
        seg(247,palm+4,259,palm+3,0xffd78c,5);
        for(int j=0;j<13;j++)p(233+hash(j,51)%24,palm+4+hash(3,j)%8,honey);
        // One hand stays on the brow. The other settles around the
        // porcelain when its light travels to the scar on the wrist.
        float settle=pulse?ease(t,.08f,.94f):dawn?1.f:opening?0.f:1.f;
        int end=px(182+18*settle+2*std::sin(t*1.3f));
        int press=top+14+px((1-settle)*10);
        P arm{left-20,130+lean},sleeve{end-31,press+14};
        P mid=bend(arm,sleeve,64,56,1);
        pen(night,{arm,mid,sleeve},26);
        pen(0x14324b,{arm,mid,sleeve},21);
        pen(0x266078,{{arm.u,arm.v-5},{mid.u,mid.v-3},{sleeve.u,sleeve.v-4}},12);
        pen(0x5394a0,{{arm.u-6,arm.v-10},{mid.u-2,mid.v-10},{sleeve.u,sleeve.v-10}},3);
        pen(0x10405c,{{mid.u-4,mid.v-10},{mid.u,mid.v+1},{mid.u+9,mid.v-6}},3);
        pen(0x5999a2,{{mid.u-6,mid.v-8},{mid.u-3,mid.v-2},{mid.u+2,mid.v+3}});
        pen(0x133852,{{arm.u-10,arm.v+4},{arm.u-5,arm.v},{arm.u+4,arm.v-5}},2);
        int e=sleeve.u,f=sleeve.v;
        seg(e-5,f-9,e+1,f+8,honey,4);seg(e-8,f-9,e-2,f+8,reed,3);
        pen(bark,{{e+1,f},{end-16,press+6},{end-5,press}},13);
        pen(0xc67650,{{e+2,f-1},{end-16,press+5},{end-5,press-1}},10);
        for(int j=0;j<4;j++){
            int h=press-6+j*3;
            seg(end-14,h+6,end-j*2,h,heart,5);
            seg(end-14,h+5,end-j*2,h,0xf69a66,3);
            b(end-j*2-3,h-1,3,1,honey);
        }
        // Foreground bowl cuts across the bottom of the quilt.
        oval(67,177,32,8,bark);oval(67,172,35,9,night);oval(67,172,32,7,cut);
        oval(67,172,28,5,0x345363);seg(46,171,69,170,0x78aabb,1);
        oval(384,174,33,5,night);b(369,146,28,26,bark);
        b(370,148,25,21,0x6d4652);b(372,149,4,19,0xc37e5a);
        seg(368,148,395,148,fire,2);seg(368,166,395,166,cut,2);
        for(int k=0;k<4;k++)seg(376+k*4,151,369+k*8,123+k*3,0x6a7a78,2);
    }
    void oldSeam(float age){
        // A hand appears in first person, then the line of light reaches
        // the same seven stitches as the one on the bed. No time passes
        // in the room while the echo takes its first independent breath.
        using acting::ease;using acting::px;
        float amount=ease(age,2.5f,4.23f);
        if(amount<=0)return;
        r.blend(0,0,960,400,0x041831,.44f*amount);
        int a=px(52*amount),v=px(251-163*amount+4*std::sin(age*2));
        Scrawl ghost{r,tx(a),ty(v),2,1};
        ghost.fill(0x102039,{{-32,121},{24,33},{32,14},{36,12},{44,21},{49,16},{58,-5},
                   {63,-8},{66,-2},{65,9},{83,-14},{89,-13},{91,-7},{109,-14},{114,-10},
                   {113,-4},{120,-6},{123,-1},{117,6},{96,23},{110,23},{114,27},
                   {106,33},{69,47},{52,54},{24,118}});
        ghost.fill(0x245269,{{-30,117},{26,35},{33,17},{37,17},{44,26},{54,12},{59,-3},
                   {64,-5},{62,16},{85,-12},{89,-10},{80,9},{108,-12},{112,-9},
                   {92,13},{118,-4},{120,0},{89,27},{108,25},{110,28},{70,44},{49,54},{20,111}});
        ghost.pen(fog,{{-24,109},{26,35},{33,17},{36,15},{41,21}});
        ghost.pen(aqua,{{46,23},{53,13},{60,-3},{63,-4},{62,8}});
        ghost.pen(fog,{{62,15},{85,-11},{88,-10},{80,5}});
        ghost.pen(aqua,{{75,14},{109,-11},{110,-9},{93,10}});
        ghost.pen(fog,{{89,16},{118,-4},{121,0},{90,27},{110,25}});
        ghost.pen(0x448498,{{43,23},{51,35},{68,31},{78,19}},2);
        ghost.seg(58,44,74,36,fog);
        for(int j=0;j<7;j++){
            int u=21+j*4,h=40+j*2;
            float glow=ease(age,3.58f+.24f*j,3.99f+.24f*j);
            ghost.seg(u,h,u-5,h+8,mix(0x436581,aqua,glow),2);
            if(glow>0){
                ghost.star(u,h,1,aqua);
                ghost.gleam(u,h,10,fog,.39f*glow);
            }
        }
        float reveal=ease(age,4.37f,6.31f);
        int end=px(100*reveal);
        for(int j=0;j<end;j++){
            float u=j/100.f;
            int q=px(221+(a+65-221)*u),h=px(145+(v+23-145)*u-60*std::sin(u*3.14159f));
            b(q,h,2,1,j%3?fog:aqua);
            if(j==end-1){star(q,h,3,honey);gleam(q,h,17,fog,.38f);}
        }
    }
