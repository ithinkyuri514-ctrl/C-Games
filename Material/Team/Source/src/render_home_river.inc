struct HomeSet:Shipyard {
    using Shipyard::Shipyard;
    void boards(int x0,int x1,int v){
        for(int postX=x0;postX<x1;postX+=21){
            int h=int(hash(postX,6)%3);
            b(postX,v-8+h,20,12,night);b(postX,v-7+h,20,6,heart);
            b(postX,v-8+h,19,1,sawn);b(postX+5,v-5+h,14,1,bark);
        }
        for(int j=0;j<2;j++)seg(x0,v+6+j*5,x1,v+6+j*5,j?0x18132c:cut,3);
        for(int postX=x0+14;postX<x1;postX+=52){
            seg(postX,v,postX,v-54,night,5);b(postX-4,v-50,9,4,heart);
            b(postX-4,v-55,9,1,sawn);
            seg(postX,v-43,std::min(postX+52,x1),v-45,bark,4);
            seg(postX,v-45,std::min(postX+52,x1),v-47,cut);
        }
    }
    #include "render_rescue.inc"
    void below(bool haul,bool sovereign,bool closing=false){
        for(int j=0;j<218;j++){
            b(0,j,480,1,mix(0x1e697b,0x090e26,std::min(1.f,j/171.f)));
        }
        for(int i=0;i<114;i++){
            int a=int(hash(i,101)%543)-22,v=11+int(hash(113,i)%23),l=int(hash(i,711)%62);
            seg(a,v,a+l,v-1,i%3?0x3a9caa:0x90c8c1,2);
        }
        for(int i=0;i<15;i++){
            int u=i*43-20,w=3+int(hash(52,i)%19);
            for(int j=0;j<156;j++)r.blend((u-j/2+int(4*std::sin(t+i)))*2,53+j*2,2*(w+j/16),2,fog,(1.f-j/156.f)*.124f);
        }
        tower(138,217,21,71,0x13314a,0x246676,0x448d91,true);
        tower(34,206,23,65,0x122841,0x336474,0x3c8484);
        tower(438,211,33,62,0x122136,0x336474,fog,true);
        if(sovereign){
            int sink=closing?int(std::min(t*t*4,90.f)):0;
            for(int i=0;i<9;i++){
                int u=128+i*29,dx=(4-i)*7,v=70+std::abs(i-4)*10+sink;
                seg(u,v,u+dx,226,night,7);seg(u-2,v,u+dx-2,226,cut,2);
                pen(heart,{{u-10,v+16},{u,v-30},{u+10,v+16}},6);
                pen(gold,{{u-10,v+17},{u,v-26},{u+10,v+14}});
                gleam(u,v,21,fire,closing?.04f:.35f);
            }
            int center=113+sink;
            oval(244,center,47,47,night);
            for(int j=0;j<24;j++){
                float angle=j*.261799f+t*(closing?.05f:.21f);
                int u=int(47*std::cos(angle)),v=int(47*std::sin(angle));
                seg(244+u,center+v,244+u*7/6,center+v*7/6,heart,7);
                b(243+u,center+v,3,3,cut);
            }
            for(int w:{45,38,28,19,12}){oval(244,center,w,w,w%2?sawn:heart);oval(244,center,w-2,w-2,night);}
            if(!closing||t<1.f){oval(244,center,7,10,fire);gleam(244,center,37,fire,.48f);}
        }
        for(int j=0;j<(haul?2:sovereign?5:0);j++){
            int slack=closing?int(std::min(t*23.f,75.f)):0;
            for(int a=0;a<480;a++){
                int vv=39+j*16+a/(j%2?-6:8)+int((23+slack)*std::sin(a*.009f+j*.52f+t*.2f));
                b(a,vv,1,6,night);p(a,vv+2,a%5?heart:sawn);
            }
        }
        if(!sovereign&&!haul)sinking();
        if(haul){
            int x1=247+int(10*std::sin(t*1.7f)),y1=104;
            timber(380,218,454,33,13);timber(402,31,452,62,10);
            seg(252,105,451,72,heart,8);
            for(int j=0;j<4;j++)seg(270+j*24,97-j*4,288+j*24,97-j*4,cut,2);
            pen(bark,{{x1,y1-5},{x1+7,y1-26},{x1-2,y1-35},{x1-7,y1-27},{x1,y1-5}},4);
            Carving{{r,2*x1,2*y1,4,1}}.token(true,false);
        }
        for(int j=0;j<82;j++){
            int u=23+int(hash(8,j)%438)+int(6*std::cos(t+j)),v=212-(int(hash(j,6)%215)+int(t*(9+j%12)))%215;
            if(!sovereign&&!haul&&u>156&&u<294&&v>34&&v<166)continue;
            int a=j%4?1:3;
            if(a>1)oval(u,v,a,a,0x296578);
            p(u-a,v-1,fog);p(u,v-a,aqua);
        }
        rushes(209,night,0x258296,66);
    }
    // He feels the slack before he can see who is holding the other end.
    void looseEnd(){
        using namespace acting;
        float follow=ease(t,.85f,4.38f);
        float lift=hold(t,.09f,1.17f,2.18f,3.71f);
        int u=146+px(153*follow);
        StageActor smith(r,u,288,3,-1,t,StageActor::Smith,true);
        smith.travel(follow*153,hold(t,.8f,1.45f,3.65f,4.44f));
        smith.palm=arc(smith.palm,{-31,-55},lift,7);
        smith.wrist=lift>.4f?2:0;
        smith.up=int(t<1.28f);
        smith.gaze=t<1.35f?1:-1;
        smith.head.v+=px(6*lift-2*follow);
        smith.head.u-=px(5*lift);
        smith.brow=int(t>1.22f&&t<2.02f);
        smith.mouth=int(t>1.45f&&t<2.29f);
        smith.wind=.45f;
        smith.paint();
        StageActor tang(r,590,288,3,1,t,StageActor::Tang,true);
        tang.head.v+=px(2*beat(t,3.5f,4.12f,5.f));
        tang.head.u+=px(2*(1-follow));
        tang.gaze=t<2?1:-1;tang.smile=int(t>3.6f);
        tang.palm=move(tang.palm,{-17,-48},ease(t,2.5f,4.14f));
        tang.paint();
        int a=smith.tx(smith.palm.u+3),h=smith.ty(smith.palm.v);
        int tip=tang.tx(tang.palm.u-2),top=tang.ty(tang.palm.v);
        int x1=a,y1=h;
        float slip=ease(t,1.7f,3.87f);
        for(int j=1;j<=105;j++){
            float f=j/105.f;
            int x2=between(a,tip,f);
            int y2=between(h,top,f)+px(std::sin(f*3.141593f)*(18+13*slip+5*std::sin(9*f-2*t)));
            r.line(x1,y1,x2,y2,j%5?0x99ddd1:0xffda92);
            float light=t*33.f-j;
            if(std::abs(light)<6){
                r.rect(x2-1,y2-1,3,3,0xfff2c1);
                r.glow(x2,y2,14,fire,.3f);
            }
            x1=x2;y1=y2;
        }
        r.glow(a,h,16,fire,lift*.49f);
    }
    void beacon(){
        using namespace acting;
        float advance=ease(t,.45f,2.97f);
        float reach=hold(t,.54f,1.75f,2.71f,4.55f);
        float look=ease(t,.38f,1.48f);
        StageActor smith(r,175+px(115*advance),334,4,-1,t,StageActor::Smith);
        smith.travel(115*advance,hold(t,.45f,1.1f,2.21f,3.08f));
        smith.palm=arc(smith.palm,{-32,-55},reach,4);
        smith.wrist=reach>.26f?2:0;
        smith.head.v+=px(4*(1-look)-3*reach);
        smith.head.u-=px(3*reach);
        smith.up=1-px(2*look);smith.gaze=1-px(2*look);
        smith.mouth=int(look>.38f&&look<.91f);smith.brow=px(1.7f*reach);
        smith.paint();
        auto path=[&](float age){
            float f=ease(age,.38f,3.77f);
            return P{336+px(364*f),258-px(f*101+std::sin(f*6.283f)*28+4*std::sin(age*4))};
        };
        for(int j=1;j<=38;j++){
            float delay=j*.041f;
            if(delay>t)break;
            auto q=path(t-delay);
            int v=q.v+px((j%7-3)*delay*2+9*delay*std::sin(t*2.7f+j*.4f));
            r.rect(q.u,v,j<13?3:2,2,j%6?0x87dbc8:0xffe5a4);
            if(j%6==0)r.glow(q.u,v,13,aqua,.28f);
        }
        auto q=path(t);
        r.glow(q.u,q.v,66,aqua,.21f+.07f*std::sin(t*2));
        Carving{{r,q.u,q.v,2,-1}}.token(true,true);
    }
    void road(bool arrival){
        sky(0x0b102a,0x448991,141,307,false);
        tower(54,147,21,68,0x1d2441,0x4d547d,fire);
        tower(104,144,11,55,0x18334a,0x4c6d82,gold,true);
        if(!arrival){
            tower(349,140,26,82,0x1b1f36,0x8b5861,gold);
            tower(391,140,17,56,0x1b2139,0x534361,fire,true);
        }
        water(145,0x346378,night,306,aqua);
        if(arrival){
            dock(30,474,144,137,true,false);
            looseEnd();
            skiff(600,315+int(3*std::sin(t*1.8f)),2,-1,false);
            post(413,184,47,true,false);
        }else{
            dock(-10,222,167,101,true,false);
            beacon();
        }
        seeds(48);rushes(207,night,reed);
    }
    void crosswalk(const bell::State& s){
        auto& a=s.film;
        float dusk=a.fade;
        C sky0=mix(0x171431,0x342137,dusk),haze=mix(0x5dc4bd,0xe58852,dusk);
        pan=std::max(0,int(a.x)-173)/2;
        int sun=273-pan/12;
        sky(sky0,haze,137,273,dusk>.52f);
        tower(72-pan/2,140,20,61,0x1f2d47,0x505379,fire);
        tower(128-pan/2,140,12,49,0x162743,0x755469,fire,true);
        tower(614-pan/2,142,18,67,0x1a2441,0x8d515f,fire);
        water(141,mix(reed,bark,dusk),night,sun,mix(aqua,fire,dusk));
        dock(-29-pan,610-pan,166,130,true,dusk>.5f);
        // The hands approach the same point in world space. Neither
        // actor is attached to the camera when the player walks back.
        int sx=int(a.x)-2*pan;
        float nearBoat=acting::ease(a.x,560.f,699.f);
        float reach=nearBoat*(a.facing==1?1.f:0.f);
        int gap=acting::px((862.f-a.x)*.25f);
        int hand=std::clamp(gap-8,19,36);
        int yMeet=-51+acting::px(2.2f*std::sin(t*1.9f));
        if(dusk<.52f){
            skiff(1061-2*pan,332+int(3*std::sin(2*t)),2,-1,false);
            StageActor tang(r,862-2*pan,330,4,1,t,StageActor::Tang,true);
            tang.smile=int(nearBoat>.5f);tang.brow=int(nearBoat<.41f);
            tang.gaze=nearBoat>.75f?0:1;tang.up=int(acting::beat(nearBoat,.36f,.64f,.98f)>.34f);
            tang.head.u-=acting::px(nearBoat*4);tang.head.v+=2*tang.up;
            tang.chest.u-=acting::px(nearBoat*3);
            tang.palm=acting::arc({-7,-33},{-hand,yMeet},nearBoat,6);
            tang.farPalm=acting::arc({-10,-37},{-22,yMeet+2},nearBoat,8);
            tang.wrist=nearBoat>.52f?1:0;tang.paint();
        }else{
            // Only the bed, the patient's physical body and Apricot
            // remain on the waking bank. The copper glint has not moved.
            int a0=381-pan;
            timber(a0,146,a0+83,146,17);
            for(int k:{-2,83})timber(a0+k,120,a0+k,166,6);
            oval(a0+14,135,16,6,0xffcea0);
            int q=acting::px(1.2f*std::sin(2.3f*t));
            HomeSet patient(r,t);patient.z=1;
            patient.x=tx(a0+14)-150;patient.y=ty(127)-130;
            patient.restingFace(false,q,2);
            fill(heart,{{a0+17,142},{a0+31,120+q},{a0+65,128},{a0+79,144}});
            fill(0xc89468,{{a0+20,140},{a0+31,120+q},{a0+65,128},{a0+74,140}});
            pen(gold,{{a0+21,137},{a0+32,120+q},{a0+58,125}},2);
            lantern(a0+67,95,true);
            StageActor child(r,tx(a0+82),ty(164),3,1,t,StageActor::Baker);
            child.anxiety=.83f;child.head.u-=6;child.head.v+=4;child.chest.u-=6;
            child.up=1;child.palm={-32,-42+q};child.farPalm={-24,-44+q};child.paint();
            pen(night,{{a0+29,132},{a0+47,136+q},{a0+54,132+q}},7);
            seg(a0+34,133,a0+54,133+q,0xffb469,4);
            gleam(a0+54,132,15,fire,.34f);
        }
        StageActor smith(r,sx,330,4,-a.facing,t,StageActor::Smith,dusk<.5f);
        smith.stand(a.step*3.14159265f,a.pace>0);
        if(dusk>.51f){hand=27;reach*=.69f;}
        smith.head.v+=acting::px(reach*2.4f);smith.head.u-=acting::px(reach*2.2f);
        smith.palm=acting::arc(smith.palm,{-hand,yMeet},reach,5);
        smith.farPalm=acting::arc(smith.farPalm,{-16,-43},reach,2);
        smith.wrist=reach>.47f?2:0;smith.brow=int(reach>.5f);
        smith.up=int(reach>.55f&&std::sin(.9f*t)>.1f);
        smith.mouth=nearBoat>.9f&&acting::beat(t,4.4f,5.21f,5.86f)>.4f?1:0;
        smith.paint();
        if(reach>.957f){
            int meet=(862+int(a.x))/2-2*pan;
            r.glow(meet,330+2*yMeet,26,fog,.46f);
            for(int i=0;i<7;i++){
                int d0=(int(t*12)+i*31)%23;
                r.pixel(meet+int(5*std::sin(i*2.f+t)),330+2*yMeet-d0,d0%3?fog:honey);
            }
        }
        seeds(46,dusk>.52f);
        rushes(214,night,reed);
        r.blend(0,0,960,380,0xf8daa1,std::max(0.f,.68f-1.36f*std::abs(.5f-dusk)));
    }
    #include "render_sickroom.inc"
    #include "render_boatyard.inc"
    void launch(bool last,bool leave){
        sky(0x463459,0xffb470,133,287,true);
        tower(28,136,16,63,0x482b46,0x894546,gold);
        tower(93,137,10,46,0x593047,0x944743,fire,true);
        gulls(178,40,heart);
        int drift=int(std::clamp(t,0.f,8.f)*(last?17:26));
        int x0=leave?(last?529:273)+drift:518;
        int y0=(last?245:275)+int(std::sin(t*2)*3);
        int z0=last?1:2;
        if(leave)rig(x0,y0,z0,1);
        if(last)Riverman{r,x0+26,y0+7,1,-1,t}.deckFigure(false,true);
        else{
            float wave=leave?acting::hold(t,.98f,1.67f,3.37f,4.17f):0;
            float heave=leave?0:acting::beat(t,1.14f,2.11f,3.21f);
            StageActor captain(r,x0+(leave?49:-23),y0+22,2,leave?1:-1,t,StageActor::Smith);
            captain.hip.v+=acting::px(heave*6);
            captain.chest.u-=acting::px(8*heave);captain.chest.v+=acting::px(10*heave);
            captain.head.u=captain.chest.u-3;captain.head.v=captain.chest.v-20+acting::px(3*heave);
            captain.up=int(heave>.47f);captain.smile=heave<.24f?1:0;
            captain.farPalm=leave?P{-32,-53}:P{-15,-25};
            captain.palm=acting::arc(leave?P{-17,-34}:P{-26,-40},
                    {-31+acting::px(8*std::sin(t*7.38f)),-81},wave,10);
            if(!leave)captain.palm=acting::move(captain.palm,{-29,-21},heave);
            captain.paint();
        }
        skiff(x0,y0,z0,1,leave,true,true);
        int level=(y0+21*z0)/2;
        water(level,0x78475b,0x1a1e3d,287,0xffdb89);
        for(int n=0;n<6;n++){
            int u=x0/2-58*z0+n*5,v=level-5+n*2;
            pen(0xffcf7f,{{u,v},{u-39,v+5},{u-68,v+6},{u-95,v+12},{u-126,v+7}});
        }
        if(!leave){
            dock(-12,189,137,89,true,true);
            dock(351,540,137,87,false,true);
            for(int j=0;j<14;j++){
                int a=(j<7?21:359)+(j%7)*18;
                FerryFolk person{{r,a*2,274,2,j<7?-1:1}};
                if(j==6)person.apricot(t,false);else person.neighbour(j,t,false);
            }
        }else{
            dock(-67,last?43:109,173,82,true,true);
            post(428,203,66,true,true);
        }
        rushes(209,night,cut);seeds(26,true);
    }
    void ferry(){
        sky(0x101329,0x6d586b,132,362,false,true);
        tower(433,134,22,68,0x201c35,0x493954,gold,true);
        int u=164+int(std::min(t,8.f)*17),v=256+int(std::sin(t)*4);
        for(int j:{1,3,5,7,9,0,2,6,8,4}){
            int rise=(j%2?10:0)-(j==4?3:0);
            FerryFolk a{{r,u-117+25*j,v+14-rise,2,j==4||j%4==1?1:-1}};
            a.neighbour(j,t,true);
        }
        skiff(u,v,2,1,false,false);
        for(int j=-3;j<=3;j++){
            int q=u+33*j;
            r.rect(q-1,v+3,3,14,0x49243c);
            r.rect(q,v+5,1,8,0xdf9058);
        }
        int u2=u+427;
        // Pilot Seven is out ahead of the ferry. She strains on the
        // oar far from the rail, seen by the Warden across the rain.
        {
            float stroke=std::sin(t*3.5f);
            StageActor pilot(r,u2+4,v+30,2,-1,t,StageActor::Tang);
            pilot.hip.v=-21;pilot.resting=true;
            pilot.chest={acting::px(10*stroke),-43};
            pilot.head={pilot.chest.u-4,-63+acting::px(3*stroke)};
            pilot.palm={-18+acting::px(13*stroke),-30+acting::px(2*std::cos(t*3.5f))};
            pilot.farPalm={pilot.palm.u-8,pilot.palm.v-2};
            pilot.brow=-1;pilot.wet=true;
            pilot.paint();
            int x0=pilot.tx(pilot.palm.u),y0=pilot.ty(pilot.palm.v),end=u2-43-acting::px(22*stroke);
            r.line(x0,y0,end,v+46,heart);r.line(x0,y0-1,end,v+45,sawn);
        }
        skiff(u2,v+20,1,1,false,false);
        // The pilot number on a rescue skiff. Neither craft in this
        // memory has the brass nameplates of their unfinished boat.
        r.rect(u2-21,v+23,25,11,0x22253b);
        r.line(u2-14,v+27,u2-5,v+25,honey);
        r.line(u2-11,v+24,u2-11,v+31,honey);
        r.line(u2-11,v+31,u2-5,v+31,honey);
        r.line(u2-5,v+31,u2-5,v+29,honey);
        pen(heart,{{u/2+75,v/2-19},{u/2+110,v/2-3},{u2/2-32,v/2+5}},3);
        pen(fire,{{u/2+75,v/2-20},{u/2+110,v/2-4},{u2/2-32,v/2+4}});
        Carving{{r,u2-77,v+4,1,1}}.token(true,true);
        water(149,0x413546,night,316,0xefad76,1.7f);
        rain(3);post(40,195,81,true,false);
    }
    void closeUp(const Game& g,bool both){
        auto& s=g.investigation;
        auto& shot=harbor::current(g);
        int scene=s.film.watch?100+s.film.watch:s.scene;
        auto voice=g.reducedMotion?acting::Delivery{}:acting::line(harbor::speech(g).zh,t,shot.duration);
        bool tangSpeaks=std::string(shot.voice.zh)=="棠";
        sky(0x231533,0xbe7977,139,both?236:141,true);
        tower(36,145,14,62,0x39213e,0xad5a53,gold);
        tower(413,149,13,50,0x39213e,0xad5a53,gold,true);
        water(145,0x793945,0x17162e,211,fire);
        r.blend(0,0,960,396,night,.26f);
        seeds(25,true);
        int z0=both?3:4;
        int dist=both?165:0;
        int panIn=acting::px(13*acting::ease(t,-1.3f,6.14f));
        if(both){
            Riverman smith{r,480-dist+panIn,73,z0,-1,t+.15f};
            smith.take=acting::portrait(t,scene,false,tangSpeaks?acting::Delivery{}:voice);
            smith.smith();
        }else{
            // Out-of-focus near shoulder.
            fill(night,{{-10,36},{63,24},{72,65},{51,120},{73,144},{129,189},{-10,210}});
            fill(bark,{{-2,134},{47,122},{78,154},{103,173},{36,151}});
        }
        Riverman tang{r,(both?480+dist:515)-panIn,61,z0,1,t};
        tang.take=acting::portrait(t,scene,true,tangSpeaks?voice:acting::Delivery{});
        tang.tang();
        gleam(233,113,71,0xff9362,.14f);
    }
};
