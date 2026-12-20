    // West Bridge. The timber gives after both of Apricot's boots are on
    // stone. Her hand stays on the same post through the change of angle.
    void westBridge(float drop){
        sky(0x09112c,0x53879e,142,162,false,true);
        tower(62,150,18,65,0x1b203c,0x476782,fire,true);
        tower(112,149,12,85,0x21263f,0x465572,gold);
        tower(398,148,25,70,0x202441,0x486682,gold);
        tower(434,147,13,84,0x273052,0x486682,gold,true);
        water(146,0x32516d,night,155,fire,2.7f);
        for(int x0:{51,408}){
            timber(x0,211,x0,139,18);timber(x0,205,x0+(x0>100?-78:78),142,13);
        }
        boards(-8,159,140);boards(284,502,140);
        for(int u:{61,108,331,383,435}){
            seg(u,92,u-21,131,0x18152c,3);seg(u-1,94,u-22,131,0x755164);
            for(int i=1;i<7;i++)seg(u+4+i*6,96,u+4+i*6,132,0x423047,2);
        }
        lantern(84,77,true);lantern(392,69,true);
        // Rails torn off at the seam and a single unbraced deck plank.
        pen(heart,{{141,95},{169,90},{182,92}},5);
        seg(167,88,184,89,sawn);seg(169,91,177,95,cut,2);
        seg(154,96,152,131,bark,4);
        timber(151,137,151+acting::px(122*std::cos(drop)),137+acting::px(122*std::sin(drop)),7);
        for(int j=0;j<9;j++){
            int u=151+acting::px((10+j*13)*std::cos(drop)),v=137+acting::px((10+j*13)*std::sin(drop));
            b(u-1,v-3,2,2,night);p(u,v-3,gold);
            if(j%2)p(u+1,v-1,0x7daebe);
        }
        for(int i=0;i<65;i++){
            int a=int(hash(i,8)%497),stage=(int(hash(i,5)%28)+int(t*45))%28;
            if((a>158&&a<284)||stage>7)continue;
            int h=132-(stage*(8-stage))/5;
            b(a-stage/2,h,1,1,aqua);b(a+stage/3,h+1,1,1,fog);
        }
        rain(4);
    }
    void plunge(float age){
        using acting::px;
        if(age>0&&age<1.52f){
            for(int i=0;i<131;i++){
                int q=int(hash(77,i)%180)-90,u=240+px(q*(age+.13f));
                int v=169+px(age*(160*age-42-int(hash(i,27)%116)));
                if(v<177&&v>24)seg(u,v,u+q/22,v+px((320*age-100)/25),i%3?aqua:0x579dc0,i%6?1:2);
            }
            int radius=px(11+120*age);
            for(int q:{-1,1}){
                int a=240+q*radius;
                pen(aqua,{{a-22,167},{a-4,162},{a+14,164},{a+28,171}},2);
            }
        }
        for(int i=0;i<95;i++){
            int u=(int(t*121)+int(hash(i,277)%560))%560-54;
            int v=163+int(hash(8,i)%51);
            pen(i%2?0x387292:0x4a98a1,{{u,v},{u+16,v-3},{u+32,v}},2);
            if(i%6==0)b(u+9,v-5,11,1,fog);
        }
    }
    void onTheRail(){
        using namespace acting;
        float lean=beat(t,3.39f,4.15f,5.55f);
        float shock=hold(t,3.57f,3.81f,4.28f,5.23f);
        float call=beat(t,3.81f,4.13f,4.56f)+beat(t,4.62f,4.94f,5.39f);
        float loss=ease(t,4.92f,5.77f);
        sky(0x0d1228,0x4d7a96,171,136,false,true);
        tower(106,185,34,91,0x202843,0x3d5979,fire,true);
        tower(26,185,17,106,0x22314c,0x3d5777,fire);
        r.blend(0,0,960,390,night,.27f);
        timber(-10,94,500,81,17);timber(377,12,370,202,27);
        timber(293,196,368,94,19);
        for(int i=0;i<6;i++)seg(356,71+3*i,393,65+3*i,i%2?cut:bark,2);
        lantern(426,57,true);
        rain(4);
        StageActor a(r,664,458,10,1,t,StageActor::Baker);
        a.wet=true;a.air=px(4*std::cos(t*7)-2*lean);
        a.anxiety=.57f+.43f*shock;
        a.hip={4,-24};a.chest={-11-px(6*lean),-45+px(2*lean+loss)};
        a.head={a.chest.u-9-px(3*shock),a.chest.v-17+px(3*lean+2*loss+call)};
        a.up=1+int(lean>.72f);a.gaze=-1+int(loss*2);
        a.blink=std::max(lid(t,3.54f,1.62f),lid(t,4.44f,.91f));
        a.mouth=call>.49f?2:call>.13f||shock>.25f?3:0;
        a.farPalm={15,-60};a.palm={-42-px(12*lean),-33+px(2*lean+3*loss)};
        a.loose=true;a.pointX=-.83f;a.pointY=.54f;
        a.spread=1.35f*lean;a.clasp=loss;
        a.paint();
        // The grip is in front of the timber, while the forearm is behind.
        for(int i=0;i<4;i++){
            int u=358+i*3,v=76+std::abs(i-2);
            seg(u,v,u+2,v+8,night,4);seg(u,v,u+2,v+7,i<2?0xf59b63:0xc95e43,3);
            b(u-1,v,2,2,0xffcd89);
        }
        for(int i=0;i<13;i++){
            float w=std::fmod(t*1.49f+i*.61f,1.f);
            int u=367+int(hash(i,34)%14),v=95+px(73*w*w);
            b(u,v,1,3,0x6b9bad);
        }
        int tip=a.tx(a.head.u-10),chin=a.ty(a.head.v+14);
        int drop=px(144*std::pow(std::fmod(t+.29f,.73f)/.73f,2.f));
        r.rect(tip,chin+drop,4,7,0xb2e3e1);
        gleam(312,80,47,0xff9752,.13f);
        for(int i=0;i<45;i++){
            int u=(int(hash(i,166)%550)+5500-int(t*(68+i%3*19)))%550-28;
            int v=(int(hash(i,23)%283)+int(t*(204+i%3*80)))%283-28;
            seg(u,v,u-5,v+14,i%3?0x3e5678:0x8cc6ce);
        }
    }
    void bridge(){
        using namespace acting;
        if(t>=3.53f){onTheRail();return;}
        float load=beat(t,.02f,.47f,.82f);
        float lift=ease(t,.42f,1.51f),land=ease(t,1.37f,1.87f);
        float lean=beat(t,1.32f,1.82f,2.36f);
        float pull=ease(t,1.85f,2.44f),snap=ease(t,2.47f,2.64f);
        float fall=linear(t,2.47f,3.34f),fall2=fall*fall;
        float recoil=beat(t,2.28f,2.51f,2.68f);
        float tip=1.68f*ease(t,2.45f,3.28f)+.017f*(lean+load)+.03f*recoil;
        westBridge(tip);
        int kid=between(268,305,ease(t,.63f,1.6f)),feet=158-px(lift*32)+px(land*6+load*2);
        int hero=237+px(lift*19+lean*3-pull*11+fall*4);
        int level=132+px((hero-151)*std::sin(tip)*(1-ease(t,2.57f,2.79f))+fall2*188);
        float down=ease(t,2.48f,2.98f);
        StageActor a(r,tx(hero),ty(level),4,-1,t,StageActor::Smith);
        a.wet=true;
        a.hip={4+px(pull*4),-23+px(load*5-lift*9+lean*4+snap*6)};
        a.chest={-11+px(9*lift-9*lean+7*pull-6*snap),a.hip.v-19-px(7*lift)+px(load*3)};
        a.head={a.chest.u-3+px(3*snap),a.chest.v-18+px(2*load+lean+3*recoil)};
        a.toe={-11+px(lift*9+8*fall),-px(fall*6)};
        a.farToe={11+px(lift*5+fall*13),-px(12*fall)};
        a.gaze=lift<.46f?1:0;a.up=load>.2f||recoil>.34f?1:lift>.88f?-1:0;
        a.brow=px(2*lift+snap);a.mouth=snap>.51f?2:load>.5f?4:lean>.42f?1:0;
        a.blink=std::max({lid(t,.49f),lid(t,1.76f),lid(t,2.36f),int(fall>.66f)*2});
        a.air=px(4*std::sin(t*5)-3*pull-7*fall);
        P brace{hero-kid+8,feet-level-27};
        a.palm=arc(brace,{-22,-47},pull,5);
        a.palm=arc(a.palm,{-29,-43},snap,2);
        a.palm=move(a.palm,{-27,-81},ease(t,2.59f,2.97f));
        a.farPalm=move({brace.u-1,brace.v+5},{-17,-36},pull);
        a.farPalm=move(a.farPalm,{32,-72},ease(t,2.47f,2.96f));
        a.loose=snap>.01f;a.pointX=-.78f;a.pointY=-.23f-.42f*fall;a.spread=fall;
        StageActor girl(r,tx(kid),ty(feet),4,t<2.41f?-1:1,t,StageActor::Baker);
        girl.wet=true;girl.anxiety=.34f+down*.66f;
        float push=beat(t,.81f,1.58f,2.23f);
        girl.hip={2,-27+px(4*push+8*down)};
        girl.chest={-6-px(3*push+8*down),girl.hip.v-21+px(down*4)};
        girl.head={girl.chest.u-5,girl.chest.v-18+px(4*push+5*down)};
        girl.gaze=int(t>2.15f&&t<2.41f)*2;girl.up=lift<.44f?-1:down>.4f?2:0;
        girl.blink=std::max(lid(t,.96f),lid(t,2.34f));
        girl.mouth=load>.2f||down>.4f?2:lift>.56f?3:0;
        girl.toe=arc({-3,-2},{-9,0},ease(t,.46f,1.36f),16);
        if(kid>=269)girl.toe.v=std::min(girl.toe.v,132-feet);
        girl.farToe={5+px(10*push),-px(10*push+down)};
        if(t<2.41f){
            girl.palm=arc({-27,-49},{kid-329,95-feet},ease(t,.63f,1.33f),4);
            girl.clasp=ease(t,.85f,1.1f);
            girl.farPalm=arc({-23,-45},{kid-314,96-feet},lift,3);
        }else{
            girl.farPalm={24,-37};girl.palm=arc({-14,-32},{-40,-26},down,2);
            girl.loose=true;girl.pointX=-.8f;girl.pointY=.6f;girl.spread=down;
        }
        girl.paint();
        // The near arm is still carrying the weight when the leading boot lands.
        a.paint();
        if(snap>0)for(int i=0;i<30;i++){
            int u=241+px((int(hash(i,4)%136)-58)*fall);
            int v=132+px(fall*(187*fall-int(hash(i,14)%144)));
            seg(u,v,u+i%7-3,v-i%4,i%3?cut:sawn,2);
        }
        plunge(t-2.86f);
    }
    void sinking(){
        using namespace acting;
        // The rope is never in his hand. His eyes find it first. A beat
        // later his nearer hand closes on the contents of the leather pouch.
        float sink=ease(t,-.39f,5.67f),gasp=beat(t,.18f,.87f,1.51f);
        float look=hold(t,.98f,1.63f,3.44f,4.65f);
        float cold=hold(t,1.31f,1.67f,2.13f,2.55f);
        float pocket=ease(t,.9f,2.03f),curl=ease(t,2.39f,3.87f);
        float end=ease(t,3.52f,4.9f);
        int X=390+px(93*sink+21*gasp),Y=334+px(106*sink+9*std::sin(2.13f*t));
        int ropeX=366+px(63*ease(t,.8f,4.2f));
        P freeEnd{ropeX-78,71-px(36*ease(t,.54f,4.1f))};
        P bend0{ropeX-27,freeEnd.v-3+px(6*std::sin(t))};
        pen(night,{freeEnd,bend0,{ropeX,14},{ropeX+46,-2}},5);
        pen(heart,{freeEnd,bend0,{ropeX,14},{ropeX+46,-2}},3);
        pen(0xcfa86c,{freeEnd,bend0,{ropeX,14}});
        for(int i=0;i<7;i++){
            auto c=move(freeEnd,bend0,i/7.f);
            seg(c.u,c.v-1,c.u+2,c.v+2,bark);
        }
        for(int i=-2;i<=2;i++)seg(freeEnd.u,freeEnd.v,freeEnd.u-9-i,freeEnd.v+i*2,i%2?bark:0xbc8466);
        StageActor a(r,X,Y,6,-1,t,StageActor::Smith);
        a.wet=true;a.air=-5+px(4*std::sin(t*3.14f)+1.7f*std::sin(t*5.f));
        a.hip={8,-32};a.chest={-2-px(gasp*7+curl*2),-57+px(5*curl)};
        a.head={a.chest.u-7-px(6*look),a.chest.v-19+px(7*look+2*curl-3*gasp)};
        a.up=px(look-gasp);a.gaze=px(1.5f*look-gasp);a.brow=px(2*gasp-1*look);
        a.blink=std::max({lid(t,.37f),lid(t,1.19f,.85f),lid(t,2.94f,1.19f),px(end*2)});
        a.mouth=gasp>.54f?2:gasp>.16f||cold>.36f?3:end>.56f?1:0;
        a.toe={11+px(7*std::cos(t*2)), -7+px(6*std::sin(t*2+1))};
        a.farToe={28+px(7*std::sin(t*1.92f)),-19+px(7*std::sin(t*2.36f))};
        a.farPalm=arc({-33,-38},{-27,-32},ease(t,.4f,3.f),3);
        a.farPalm=move(a.farPalm,{-13,-41},curl);
        a.palm=arc({-32,-46},{16,-36},pocket, -5);
        a.palm=arc(a.palm,{-16,-42},curl, -5);
        a.palm=move(a.palm,{-13,-47},end);
        a.clasp=ease(t,2.18f,2.53f);
        a.wrist=pocket<.33f?2:0;
        a.paint();
        // Pocket watch scale. Thumb occludes the flat side, the brass
        // tail stays visible above the fist at every angle.
        if(t>2.15f){
            float shine=ease(t,2.22f,2.72f);
            int handX=a.tx(a.palm.u),handY=a.ty(a.palm.v);
            Carving fish{{r,handX+2,handY-px(shine*5),1,1}};
            fish.token(false,false);
            a.seg(a.palm.u+1,a.palm.v-2,a.palm.u-2,a.palm.v-1,a.half,3);
            a.seg(a.palm.u+1,a.palm.v-3,a.palm.u-2,a.palm.v-2,a.light);
            a.seg(a.palm.u-3,a.palm.v+1,a.palm.u+1,a.palm.v+1,a.skin,2);
            a.seg(a.palm.u-2,a.palm.v,a.palm.u-2,a.palm.v+2,a.half);
            r.glow(handX,handY,60,gold,shine*.49f);
            r.glow(handX-11,handY-8,21,honey,.46f*shine);
            if(t<3.f)a.star(a.palm.u+5,a.palm.v-5,px(4*beat(t,2.43f,2.61f,2.98f)),honey);
        }
        // Expelled air local to the lips, with a thinning trail at the
        // bottom of the breath. No screen-wide glitter on the face.
        r.blend(0,0,960,382,0x064663,.19f);
        for(int j=0;j<30;j++){
            float u=t-(j<14?.23f+j*.062f:2.21f+(j-14)*.15f);
            if(u<0||u>1.28f)continue;
            int bx=a.tx(a.head.u-16)+px(14*u+std::sin(u*6)*(12+j%8));
            int by=a.ty(a.head.v+9)-px(u*(72+(j%6)*26));
            int w=1+j%4+px(u);
            r.rect(bx-w,by-w,w*2,w*2,0x429ca5);
            r.rect(bx-w,by-w,w+1,w,w>=3?aqua:fog);
            if(w>=3)r.rect(bx-1,by-1,w,w,0x26516b);
        }
    }
