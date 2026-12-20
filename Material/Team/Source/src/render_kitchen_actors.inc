    // The table is in the same art grid as the 4x stage actors. Draw the
    // front sleeve again over the tabletop so the fingers can take a cup.
    void seated(StageActor& a,int height){
        a.resting=true;a.wind=.12f;a.air=0;
        a.hip={0,-height-4};
        a.chest={-3,a.hip.v-(a.girl?21:26)-acting::px(.8f*std::sin(t*2.2f))};
        a.head={-6,a.chest.v-20};
        a.toe={-13,-1};a.farToe={-23,0};
        a.farPalm={-22,-45};a.palm={-23,-48};
    }
    void holdCup(StageActor& person,int u,int v,int dir,bool hot){
        int hand=u+10*dir;
        // The ear is on the near side. Keep the thumb above the glaze
        // and the forefinger just visible through the handle.
        person.arm(person.palm,true);
        cup(u,v,dir,hot);
        seg(hand-dir*2,v-8,hand+dir*2,v-7,line,4);
        seg(hand-dir*2,v-8,hand+dir*2,v-7,person.skin,2);
        p(hand-dir*2,v-9,person.light);
        b(hand-1,v-5,3,1,person.half);
    }
    void yesterday(){
        using namespace acting;
        // He stops beside the stove. She slides his cup clear of the
        // other one and lifts it toward the hand in the following shot.
        float walk=ease(t,.45f,3.24f),invite=ease(t,2.76f,4.37f);
        float offer=ease(t,4.45f,6.88f);
        int u=115+px(71*walk),v=315-px(21*walk);
        int cu=271-px(13*offer),cv=125-px(14*offer);
        StageActor tang(r,tx(v),ty(162),4,1,t,StageActor::Tang);
        tang.wind=.19f;tang.travel(walk*42,hold(t,.38f,1.42f,2.53f,3.29f));
        tang.head.u-=px(3*invite+2*offer);
        tang.head.v+=px(4*beat(t,2.89f,4.16f,5.71f));
        tang.chest.u-=px(5*offer);
        tang.gaze=t<3.3f||t>5.17f?-1:1;
        tang.up=int(t>3.05f&&t<5.28f);tang.smile=px(2*invite);
        tang.blink=std::max(tang.blink,lid(t,3.01f));
        tang.palm=arc(tang.palm,{cu+10-v,cv-168},invite,8);
        tang.farPalm=move(tang.farPalm,{-27,-47},invite);
        tang.clasp=invite;tang.air=px(std::sin(t*2));
        tang.paint();
        StageActor smith(r,tx(u),ty(166),4,-1,t,StageActor::Smith);
        smith.wind=.17f;smith.travel(walk*142,hold(t,.4f,1.03f,2.72f,3.36f));
        smith.air=px(2*std::sin(t*1.8f));
        float warm=hold(t,2.05f,3.25f,4.04f,5.7f);
        smith.palm=arc(smith.palm,{-14,-55},warm,2);
        smith.palm=arc(smith.palm,{-29,-48},offer,5);
        smith.farPalm=move(smith.farPalm,{-19,-51},warm);
        smith.up=int(t>2.4f&&t<3.67f);smith.wrist=offer>.4f?2:0;
        smith.head.v+=px(4*warm);smith.head.u-=px(3*offer);
        smith.smile=px(2*offer);smith.brow=px(warm);
        smith.paint();
        supper(true);
        cup(222,125,-1,true);
        if(invite>.9f)holdCup(tang,cu,cv,1,true);
        else cup(cu,cv,1,true);
        // A foreground door swings out of view, revealing the room.
        float shut=1-ease(t,.06f,1.5f);
        if(shut>0){
            int edgeX=px(shut*408);
            for(int j=0;j<9;j++){
                int a=px(edgeX*j/9.f),q=px(edgeX*(j+1)/9.f);
                b(a,17,q-a,180,j%3?dark:plank);
                b(q-1,17,1,180,line);
            }
            b(edgeX-8,17,8,180,line);b(edgeX-6,17,3,180,trim);
            if(edgeX>43){
                b(edgeX-33,76,16,64,line);
                b(edgeX-32,77,13,61,wood);
                oval(edgeX-26,103,9,10,line);oval(edgeX-26,103,8,8,clay);
                oval(edgeX-28,100,4,4,orange);b(edgeX-30,99,3,2,honey);
            }
            Scrawl::gleam(edgeX+3,112,72,peach,.23f*shut);
        }
    }
    void measure(){
        using namespace acting;
        // The toes lift just as the chalk touches the door. The boots
        // stay planted at the front. The old marks are left intact.
        float arm=hold(t,.22f,1.11f,2.49f,3.33f);
        float stretch=hold(t,.84f,1.42f,2.25f,2.78f);
        float lineDone=ease(t,1.51f,2.16f);
        int h=px(5*stretch);
        StageActor child(r,tx(144),ty(162),4,1,t,StageActor::Baker);
        child.air=0;child.toe={-9,0};child.farToe={5,0};
        child.heelLift=h;child.hip.v-=h;child.chest.v-=h;child.head.v-=h;
        child.head.u-=px(3*arm);
        child.up=-int(arm>.45f);child.gaze=px(2*(1-arm))-1;
        child.smile=px(2*ease(t,2.54f,3.24f));
        child.farPalm=arc(child.farPalm,{-28+px(6*lineDone),-83-h},arm,7);
        child.palm=move(child.palm,{-30,-44-h},arm);
        child.clasp=arm;
        child.mouth=acting::line("才没有，我站得可直啦。",t-2.89f,2.63f,true).mouth;
        child.head.v+=px(2*beat(t,3.86f,4.17f,4.8f));
        if(lineDone>0)b(105,68,1+px(7*lineDone),2,0xffebb2);
        child.paint();
        int u=144+child.farPalm.u,v=162+child.farPalm.v;
        seg(u-2,v-1,u-10,v-6,line,4);seg(u-2,v-1,u-10,v-6,0xffe8b4,2);
        if(stretch>.85f)for(int j=0;j<4;j++)
            p(109+j%2,69+(int(t*27)+j*7)%21,peach);
    }
    void baker(bool soup){
        using namespace acting;
        float settle=ease(t,.43f,1.48f);
        float slide=soup?ease(t,.79f,2.91f):0;
        int u=167+px(52*slide);
        stool(u,168);
        StageActor child(r,tx(u),ty(168),4,-1,t,StageActor::Baker);
        seated(child,27);
        float boast=beat(t,1.4f,2.2f,2.93f),oops=beat(t,3.16f,3.64f,4.86f);
        float laugh=hold(t,4.31f,4.73f,5.53f,6.19f);
        child.chest.u-=px(3*boast-3*oops);
        child.head.u-=px(5*boast-4*oops);
        child.head.v+=px(3*oops+3*(1-settle)+2*std::sin(12*t)*laugh);
        child.smile=px(2*ease(t,3.64f,4.46f));
        child.gaze=oops>.4f?1:-1;child.up=oops>.45f?1:0;
        child.blink=std::max(child.blink,lid(t,4.77f,.5f));
        child.brow=px(2*oops);
        child.mouth=acting::line(soup?"大娘，往这边坐。葱借来啦。":"师傅让我撒面粉。我一拍，连眉毛都白了！",
                                t-1.27f,4.37f,true).mouth;
        child.palm=arc(child.palm,{-32,-60},boast,5);
        child.palm=arc(child.palm,{-20,-71},oops,7);
        child.wrist=boast>.6f?2:0;
        child.farPalm=move(child.farPalm,{-19,-64},laugh);
        child.toe.u+=px(4*std::sin(5*t));child.toe.v-=px(5*std::abs(std::sin(2.5f*t)));
        if(soup){
            // The stems stay below her cheek. Keep the root in the far
            // hand, where the onion follows her as she makes room.
            child.farPalm={-31,-48};
            child.palm=move({-16,-46},{-29,-49},ease(t,2.72f,3.68f));
            int a=u+31;
            seg(a,119,a+14,106,0x2f573e,3);seg(a+1,119,a+21,110,0x6a9c56,3);
            seg(a-1,117,a+12,105,0xb4c87a);oval(a,120,4,5,0xfbe09e);
        }
        child.paint();
    }
    void neighbourSoup(){
        using namespace acting;
        float arrive=ease(t,.37f,3.18f);
        int u=65+px(88*arrive);
        FerryFolk{{r,tx(u),ty(164),4,-1}}.neighbour(8,t,false,true);
        u+=24;
        fill(line,{{u-17,108},{u+17,108},{u+12,120},{u+7,122},{u-8,122},{u-13,119}});
        fill(0x446782,{{u-15,109},{u+15,109},{u+10,118},{u+5,120},{u-9,120}});
        oval(u,108,18,5,line);oval(u,108,17,4,0xcbe3cd);oval(u,108,14,3,clay);
        for(int j=-2;j<=2;j++)b(u+j*4,107+(j%2),3,2,j%2?0x94b562:peach);
        steam(u,102,t,0xffe7c5,.81f);
        b(u-6,121,8,2,peach);
    }
    void evening(){
        using namespace acting;
        int corner=std::clamp(g.save.bell.home.corner,0,2);
        if(corner==0)measure();
        else baker(corner==2);
        if(corner==2)neighbourSoup();
        const int u=313,v=168;
        stool(u+3,v);
        StageActor smith(r,tx(u),ty(v),4,1,t,StageActor::Smith);
        seated(smith,27);
        float listen=hold(t,.72f,2.04f,4.8f,5.94f);
        float laugh=hold(t,3.87f,4.38f,5.06f,5.98f);
        float grasp=ease(t,5.01f,5.88f);
        float sip=hold(t,5.85f,6.65f,7.06f,7.92f);
        float realize=ease(t,6.82f,7.53f);
        int cu=278+px(16*sip),cv=125-px(12*sip);
        smith.head.v+=px(3*listen+3*std::sin(11*t)*laugh+4*realize-3*sip);
        smith.head.u-=px(4*listen+2*sip);
        smith.chest.u-=px(3*listen+2*sip);
        smith.blink=std::max(smith.blink,lid(t,4.6f,.53f));
        smith.gaze=t<5.77f?-1:1;smith.up=int(t>5.08f);
        smith.brow=px(2*beat(t,6.72f,7.13f,7.64f));
        smith.smile=px(2*std::max(laugh,realize));
        smith.mouth=corner==0?acting::line("脚跟。你脚跟呢？",t-1.76f,1.79f,true).mouth:0;
        if(laugh>.7f)smith.mouth=4;
        smith.palm=arc({-18,-46},{cu+10-u,cv-6-v},grasp,6);
        smith.farPalm=move(smith.farPalm,{-27,-57},sip);
        smith.clasp=grasp;
        smith.paint();supper(true);
        if(corner!=2)cup(212,125,-1,false);
        if(grasp>.88f)holdCup(smith,cu,cv,1,false);else cup(cu,cv,1,false);
        if(realize>.18f){
            // Warm window light along the rim. No vapour above this cup.
            b(cu-4,cv-9,px(6*realize),1,0xfff8de);
        }
    }
