    // Across the pillow. The close view is drawn at its own pixel scale.
    // Neither the foreground hand nor the nearer shoulder can cross an eye.
    void answerAtDawn(const Game& g,bool awake){
        using namespace acting;
        auto& s=g.investigation;
        bool pleading=s.scene==22;
        if(pleading&&t<1.11f){
            shutters(false);
            r.blend(0,0,960,420,night,.7f);
            float twitch=beat(t,.21f,.46f,.81f)+.75f*beat(t,.65f,.83f,1.13f);
            Carving hands{{r,-18,54+px(5*twitch),3,1}};
            hands.open(3+px(9*twitch),true,true);
            hands.tracing(147+px(4*twitch),64-px(3*twitch),true);
            return;
        }
        const auto& shot=harbor::current(g);
        auto voice=g.reducedMotion?Delivery{}:acting::line(harbor::speech(g).zh,t,shot.duration);
        if(!pleading&&!awake&&t>3.92f){
            sickbed(g,false,false);return;
        }
        shutters(awake);
        r.blend(0,0,960,420,night,.37f);
        float relief=awake?ease(t,.79f,3.37f):0.f;
        float attention=pleading?beat(t,1.28f,2.76f,4.67f):0;
        float atHand=pleading?1-ease(t,1.35f,1.75f):
                      awake?hold(t,1.21f,1.42f,2.09f,2.41f):1-ease(t,.87f,1.58f);
        float joy=awake?.28f+.69f*relief:0;
        int pan0=px(17*ease(t,.17f,shot.duration-.14f));
        int u=681-pan0-px(17*attention+12*joy),v=75+px(4*attention-3*joy);
        YoungBaker child(r,u,v,3,t);
        child.portrait(joy,awake?.29f*(1-relief):.94f,atHand,pleading?voice:Delivery{},
                       awake?.62f*beat(t,.53f,.95f,1.54f):.42f*attention);
        // Stitched pillow and its uneven piping.
        fill(0x4e2937,{{-20,131},{49,99},{103,127},{136,173},{203,194},{-20,213}});
        fill(0xc4846c,{{-20,140},{49,104},{102,131},{136,179},{193,195},{-20,212}});
        pen(0xf2b573,{{-5,137},{49,107},{104,136}},4);
        for(int k=0;k<12;k++)seg(14+5*k,142+k,22+5*k,163+k,k%2?0x854754:0x97535a,3);
        int up=px((awake?2.f:1.31f)*std::sin(t*2.53f)+1.41f*voice.stress);
        int look=awake?blink(t,.67f):2;
        // A second camera, not a resized still. Mouth and gaze remain
        // attached to the moving head even while the blanket is pulled.
        HomeSet patient(r,t);patient.z=4;
        patient.x=250+pan0-4*150;patient.y=264-4*130;
        patient.restingFace(awake,up,look,awake?voice.mouth:-1);
        int a=178+pan0/2,h=149-up*2;
        fill(0x361d31,{{a-42,h+25},{a-6,h-15},{a+9,h-19},{a+23,h-9},{a+53,h+14},{a+56,201},{a-46,205}});
        fill(0x973540,{{a-41,h+29},{a-5,h-13},{a+7,h-16},{a+45,h+13},{a+45,h+29}});
        pen(0xde563e,{{a-35,h+30},{a-9,h+2},{a+18,h-2}},4);
        for(int j=0;j<7;j++)b(a-23+5*j,h+13-j*3,4,3,gold);
        fill(0x844044,{{143,202},{207,138},{253,145},{361,187},{401,220}});
        fill(0xe49559,{{152,202},{209,141},{251,149},{351,185},{389,198}});
        pen(0xffce82,{{175,178},{208,142},{254,150},{339,184}},4);
        // Wrist braced on the quilt, with a small returned squeeze.
        int height=162+px(1.37f*std::sin(t*1.71f));
        int squeeze=px(4*beat(t,1.63f,2.3f,3.17f)+3*beat(t,3.24f,3.57f,4.17f));
        P start{u/2+50,v/2+98},hand{295,height+2};
        P elbow=bend(start,hand,44,55,-1);
        pen(night,{start,elbow,hand},37);
        pen(0x733856,{start,elbow,hand},32);
        seg(elbow.u,elbow.v-13,hand.u,hand.v-12,0xbb6660,6);
        pen(0x9d5961,{{start.u-4,start.v-12},{start.u+11,start.v-11},{elbow.u+11,elbow.v-7}},4);
        pen(0x492541,{{start.u-13,start.v+3},{start.u+1,start.v+15},{start.u+11,start.v+19}},3);
        seg(start.u,start.v-14,start.u+11,start.v-7,0xffab6e,2);
        for(int j=0;j<19;j++)b(start.u+int(hash(j,49)%22)-11,start.v+int(hash(j,63)%11)-4,1+j%2,1,0xeab483);
        pen(cut,{{299,height-14},{306,height},{293,height+22}},11);
        pen(0xffc587,{{301,height-14},{304,height-2},{293,height+19}},6);
        pen(night,{{143,201},{205,168},{232,height+2},{270,height}},31);
        pen(0x364967,{{143,201},{205,168},{232,height+2},{270,height}},26);
        pen(0x75a3af,{{159,186},{201,height+3},{222,height-7}},4);
        seg(221,height-10,230,height+21,heart,7);seg(220,height-11,228,height+16,fire,3);
        pen(heart,{{230,height+6},{246,height},{262,height-2},{272,height+5}},23);
        pen(0xe18956,{{232,height+4},{248,height-1},{261,height-1},{274,height+3}},19);
        seg(234,height-3,251,height-9,0xffc17a,3);
        for(int j=0;j<5;j++){
            int q=232+3*j;
            seg(q,height-j,q+2,height+5-j,0xb04745,2);
            p(q,height-j,honey);
        }
        oval(280,height,18,12,heart);oval(281,height-2,17,10,0xe18a57);
        for(int j=3;j>=0;j--){
            int q=247+5*j,w=height-6-j*2;
            pen(heart,{{q+10,w+1},{q,w+4},{q+squeeze,w+10+squeeze}},8);
            pen(0xffae6a,{{q+11,w+1},{q,w+4},{q+squeeze,w+9+squeeze}},6);
            seg(q+10,w+1,q+17,w+3,0xf9a45e,7);
            seg(q+5,w+1,q+7,w-1,0xfdd988,2);
            seg(q,w+3,q+4,w+1,0xffda90,2);
        }
        for(int j=0;j<21;j++)b(263+hash(j,3)%29,height-9+hash(j,8)%9,1+j%2,1,honey);
        if(awake)gleam(228,93,124,fire,.18f);
        seeds(23,true);
    }
