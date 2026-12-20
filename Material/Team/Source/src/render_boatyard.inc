    // Shipyard, thirteen years before the bridge. Her hands are in the
    // foreground, below both faces. The same curve reappears on the water.
    void guessAgain(const Game& g,bool towline){
        using namespace acting;
        shed(false,true);
        r.blend(0,0,960,392,night,.46f);
        auto& f=harbor::current(g);
        auto voice=g.reducedMotion?Delivery{}:acting::line(f.words.zh,t,f.duration);
        float answer=beat(t,.32f,1.22f,2.47f);
        float tip=ease(t,1.91f,3.56f);
        float trace=ease(t,1.29f,3.94f);
        float happy=ease(t,2.11f,4.01f);
        int drift=px(14*ease(t,-.2f,5.52f));
        Riverman smith(r,280+drift,64,3,-1,t+.3f);
        smith.take=acting::portrait(t,0,false);
        smith.take.nod+=2.4f+3.1f*answer-3.8f*tip;
        smith.take.lean-=4.5f*answer;smith.take.y=px(2-2*tip);
        smith.take.gaze=2-px(2*tip);
        smith.take.smile=towline?.31f:.23f+.74f*happy;
        smith.take.arch=1.86f*beat(t,2.74f,3.71f,4.59f);
        smith.take.lid=std::max(smith.take.lid,lid(t,2.17f));
        if(!towline&&t>3.74f&&t<4.33f)smith.take.lid=2;
        smith.smith(true);
        Riverman tang(r,669-drift,66,3,1,t);
        tang.take=acting::portrait(t,0,true,voice);
        float glance=hold(t,.85f,1.12f,2.91f,3.29f);
        tang.take.gaze=px(1.7f*glance);
        tang.take.y=px(2*glance);
        tang.take.nod+=3.6f*beat(t,1.12f,2.22f,3.51f);
        tang.take.lean-=4.4f*beat(t,.46f,1.87f,3.68f);
        tang.take.smile=(towline?.52f:.69f)+.28f*happy;
        tang.take.arch+=1.9f*beat(t,.11f,.52f,1.38f);
        tang.take.lid=std::max(tang.take.lid,lid(t,2.94f));
        tang.tang(false);
        // Table edge and two sleeves.
        timber(22,188,448,188,15);
        int u=226+px(3*answer),v=149+px(2*std::sin(t*2.3f));
        pen(night,{{153,181},{171,161},{u-24,v+3}},31);
        pen(0x243249,{{153,182},{171,161},{u-24,v+3}},27);
        pen(0x497082,{{145,178},{167,154},{u-23,v-5}},6);
        seg(u-40,v-6,u-34,v+15,0xd28656,6);
        for(int i=0;i<3;i++)seg(u-39+i*2,v-6,u-34+i*2,v-1,i?gold:honey);
        fill(heart,{{u-32,v-4},{u-13,v-8},{u-7,v-12},{u+5,v-12},{u+2,v-6},{u+24,v-4},
                    {u+27,v+1},{u+22,v+8},{u-3,v+14},{u-26,v+13}});
        fill(0xe38b5f,{{u-31,v-3},{u-12,v-7},{u-8,v-11},{u+3,v-11},{u,v-5},{u+23,v-2},
                    {u+24,v+5},{u+3,v+11},{u-24,v+12}});
        pen(0xffc47b,{{u-31,v-3},{u-13,v-7},{u-7,v-11},{u+2,v-11}},2);
        for(int i=0;i<3;i++){
            seg(u+i*2,v+4+i*3,u+24-i*2,v+i*3,0xbb6142);
            seg(u+11,v+1+i*3,u+23-i*2,v-1+i*3,0xffbf77);
        }
        if(towline){
            pen(bark,{{135,181},{u-35,163},{u+13,v},{u+52,v-10},{323,172}},5);
            pen(sawn,{{135,179},{u-35,161},{u+13,v-2},{u+52,v-12},{323,170}});
            Carving{{r,tx(u+1),ty(v+1),1,1}}.token(true);
        }
        float arc0=trace*5.83f;
        P tip0{u-7+px(14*trace+5*std::sin(arc0)),v+1-px(3*std::cos(arc0))};
        if(towline)tip0={u+12,v-px(2*glance)};
        float lift=towline?ease(t,1.98f,3.67f):1-hold(t,.39f,.85f,3.97f,4.46f);
        int h=tip0.u+px(5*lift),j=tip0.v-px(14*lift);
        P finger{h,j},knuckle{h+15,j-9},wrist{h+32,j-6};
        P shoulder{312,160};
        pen(night,{shoulder,{287,165},wrist},24);
        pen(0x23596d,{shoulder,{287,165},wrist},21);
        pen(0x3f9b9c,{{314,154},{290,157},{wrist.u,wrist.v-8}},4);
        seg(h+36,j-16,h+24,j+5,heart,8);
        seg(h+36,j-16,h+24,j+5,0xea975b,5);
        pen(heart,{{h+27,j+2},{h+31,j-7}},2);
        for(int n=2;n>=0;n--){
            int m=h+15+n*4;
            pen(heart,{{m+2,j-7},{m,j+2},{m-4,j+3}},5);
            pen(0xdb7852,{{m+2,j-6},{m,j+1},{m-3,j+2}},3);
        }
        pen(heart,{finger,knuckle,wrist},7);
        pen(0xf39b62,{finger,knuckle,wrist},5);
        pen(0xffd080,{{h,j-2},{h+15,j-11},{h+30,j-8}},2);
        if(lift<.21f)gleam(h,j,11,fire,.32f);
        gleam(232,123,90,fire,.13f);
    }
    void alone(){
        using namespace acting;
        shed(true,false);
        // A pause in the work. The hand follows the plane, stops over
        // the covered name plate, and does not begin another stroke.
        float work=1-ease(t,1.19f,2.11f);
        float push=beat(t,.2f,1.11f,2.14f);
        float stop=ease(t,2.53f,4.34f);
        float look=hold(t,2.09f,2.73f,3.57f,5.93f);
        int X=624+px(21*work*push),Y=328;
        StageActor a(r,X,Y,4,1,t,StageActor::Smith);
        a.hip={3,-28};
        a.chest={-8-px(6*push),-51+px(4*push)};
        a.head={a.chest.u-7,a.chest.v-19+px(4*(1-look)+2*stop)};
        a.gaze=px(2*stop);a.up=1-int(look>.37f);
        a.blink=std::max({lid(t,2.26f),lid(t,3.73f,.61f),px(2*beat(t,5.42f,5.96f,6.51f))});
        a.brow=px(2*look);a.air=px(2.73f*std::sin(t*2));
        a.toe={-11,0};a.farToe={9,0};
        P grip{-23-px(15*push+8*stop),-36};
        a.palm=arc(grip,{-9,-34},stop,7);
        a.farPalm={-21,-34};a.paint();
        timber(202,136,306,136,8);timber(223,138,216,168,7);timber(282,138,289,169,7);
        int p0=(a.tx(grip.u))/2;
        pen(night,{{p0-13,131},{p0+8,131},{p0+11,124}},5);
        seg(p0-12,130,p0+7,130,cut,3);seg(p0-9,128,p0-6,125,sawn,3);
        b(p0-10,131,17,1,honey);
        for(int i=0;i<14;i++){
            int u=p0-12-int(hash(i,7)%26),v=131-int(hash(i,17)%3);
            seg(u,v,u+2,v-1,i%3?cut:sawn);
        }
        for(int i=0;i<6;i++)seg(99+i*7,188,100+i*7,186,0x734052);
        gleam(267,111,50,fire,.11f);
    }
