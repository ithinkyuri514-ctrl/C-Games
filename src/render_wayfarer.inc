// Full-resolution street figure. Foot is the origin, gaze is local +x.
// All poses use the live movement state. Talking portraits, the bedside
// memories and this sprite share the burnt sideburn and red neckerchief.
struct Wayfarer:Scrawl {
    static constexpr C ink=0x0d0c1a,ash=0x373044,seal=0x69243c,
        coal=0x1c192b,slate=0x353448,iron=0x576983,denim=0x427492,
        rust=0x914737,bark=0x502636,saddle=0xb36742,brass=0xef994c,
        gold=0xffda7d,chalk=0xffeed3,glass=0x9cfff2,lagoon=0x45c5c3;
    Body form;
    float t;
    const Game* game;
    bool shade,run,fall,dash,water,blade,hanging,bell,returned,launch,injured;
    int sway,lean,tilt;
    float step,push,phase=0,progress=1,drive=0,casting=0,stun=0,land=0,vertical=0;
    bool reverse=false;
    Weapon tool=Weapon::Shardblade;
    C light,flesh,clay,low,edge,silk;
    Wayfarer(Renderer& rr,int u,int v,Body b0,int dir,float time0,bool move,bool soul,const Game* state):
        Scrawl{rr,u,v,1,dir<0?-1:1},form(b0),t(time0),game(state),shade(soul),run(move){
        bell=game&&game->dive.riding();
        fall=game&&!game->player.grounded&&!bell;
        dash=game&&game->player.dashTime>0;
        water=game&&game->player.inWater&&!bell;
        blade=game&&game->player.attackAnim>0;
        hanging=game&&(game->line.cast.hooked>=0||game->kite.unfolded);
        returned=game&&game->save.bell.home.returned;
        launch=game&&game->save.bell.home.launched;
        injured=game&&game->player.hp*4<game->player.maxHp;
        if(game){
            const auto& m=game->actorMotion;
            run=run&&!water&&!bell&&!dash&&std::abs(game->player.vx)>9;
            phase=m.stride/44.f;
            tool=blade?m.weapon:game->player.weapon;
            if(m.swing>0&&blade)progress=std::clamp(1-game->player.attackAnim/m.swing,0.f,1.f);
            reverse=m.combo==0;
            drive=(1-acting::ease(progress,.23f,1.f));
            casting=acting::ease(m.cast,0,.22f);
            stun=acting::ease(m.hit,.02f,.19f);
            land=acting::ease(m.land,0,.14f);
            if(fall)vertical=std::clamp(game->player.vy/223.f,-1.f,1.f);
        }else phase=std::fmod(t*2.35f,1.f);
        step=run?std::cos(phase*6.2831853f):water?std::sin(t*7):0;
        push=run?std::sin(phase*6.2831853f):water?std::cos(t*7):0;
        sway=run?-acting::px(2.1f*std::abs(push)):bell?2:water?acting::px(2*push):int(std::sin(2.3f*t)>.36f);
        sway+=acting::px(land*3+stun*1.6f+vertical);
        lean=dash?6:hanging?-2:acting::px((run?2.f:0.f)+drive*3+casting*2-4*stun);
        tilt=dash?4:acting::px((injured?2.f:run?1.f:0.f)+land+stun*2+vertical);
        const bool cold=shade||form==Body::Revenant;
        flesh=cold?0x86b8bb:0xe38b5b;
        clay=cold?0x546087:0xad4c44;
        light=cold?0xccffdc:0xffc47d;
        low=cold?0x1b2f51:0x25243c;edge=cold?0x5ec9d6:0x7295ab;
        silk=cold?0xad3a69:0xc8293d;
    }
    C fire()const{return shade||form==Body::Revenant?glass:gold;}
    void leg(int side)const{
        int a=2*side,v=-12+sway;
        int ankle=3*side,lift=0;
        if(run){
            float q=std::fmod(phase+(side<0?.5f:0.f),1.f);
            // Eighteen pixels of ground contact. While planted, the boot
            // travels backwards by exactly the player's forward distance.
            constexpr float contact=18.f/44.f;
            if(q<contact)ankle=9-acting::px(44*q);
            else{
                float u=(q-contact)/(1-contact);
                ankle=acting::between(-9,9,acting::ease(u,0,1));
                lift=acting::px(7*std::sin(u*3.14159265f));
            }
        }
        if(fall){
            float q=acting::ease(vertical,-.82f,.76f);
            ankle=side>0?acting::between(6,1,q):acting::between(-10,-5,q);
            lift=side>0?acting::between(6,0,q):acting::between(2,5,q);
        }
        if(dash){ankle=side==1?5:-13;lift=side==1?2:5;}
        if(water){ankle=-6+side*int(6*step);lift=3+int(2*push*side);}
        if(bell){ankle=side*5;lift=1;}
        int knee=(a+ankle)/2+lift/2+1,h=(v-lift)/2-1;
        if(blade&&!fall&&!run)ankle+=side*acting::px(3*drive);
        C sleeve=side<0?0x373046:0x4f4b61;
        pen(ink,{{a,v},{knee,h},{ankle,-3-lift}},6);
        pen(sleeve,{{a,v},{knee,h},{ankle,-4-lift}},4);
        seg(knee+1,h,knee+1,h-2,side==1?iron:ash,2);
        b(ankle-3,-5-lift,6,6,ink);b(ankle-2,-5-lift,4,4,bark);
        b(ankle-2,-6-lift,5,2,side<0?0x693440:rust);
        b(ankle-1,-5-lift,3,1,saddle);p(ankle+1,-5-lift,brass);
        b(ankle,-3-lift,5,4,ink);b(ankle-1,-2-lift,5,2,side==1?rust:bark);
        b(ankle+2,-2-lift,2,1,side==1?brass:saddle);
        if(form==Body::Lynx||form==Body::Drake)for(int k=0;k<2;k++)b(ankle+k*2+2,-1-lift,1,2,gold);
    }
    void hem()const{
        int tail=int(2*std::sin(t*3.6f))-(run?3:0);
        if(dash)tail=-10;
        fill(ink,{{-6,-26},{5,-25},{9,-9},{5,-5},{-5,-7},{-9,-5},{-14+tail,-6},{-10,-14}});
        fill(low,{{-5,-24},{4,-22},{7,-10},{4,-7},{-4,-10},{-9,-7},{-12+tail,-7},{-8,-14}});
        fill(0x294359,{{-6,-18},{-1,-17},{-5,-10},{-11+tail,-7}});
        pen(edge,{{-6,-18},{-9,-12},{-12+tail,-8},{-9+tail,-8}});
        pen(0x98594e,{{-11+tail,-7},{-7,-8},{-5,-10},{-1,-8}});
        b(-7,-10,3,1,brass);
    }
    void jacket()const{
        // Tarred shoulder yoke, the gate-shop apron and the small hand
        // plane from his boat shed. The seventh rivet is by the heart.
        fill(ink,{{-8,-26},{5,-27},{9,-18},{7,-8},{3,-8},{-7,-12}});
        fill(low,{{-7,-25},{4,-25},{7,-17},{5,-10},{-5,-12}});
        fill(denim,{{-4,-25},{3,-25},{6,-19},{6,-14},{1,-12}});
        pen(edge,{{-6,-23},{-2,-21},{1,-17},{5,-18}});
        fill(bark,{{-2,-23},{3,-23},{6,-21},{7,-9},{4,-6},{-3,-8},{-2,-13}});
        fill(0x884533,{{0,-20},{4,-21},{5,-17},{5,-9},{-1,-9}});
        b(1,-19,4,2,saddle);b(-1,-10,7,1,saddle);
        p(2,-17,brass);p(4,-17,brass);
        pen(ink,{{-5,-25},{0,-18},{6,-14}},4);
        pen(0xac6744,{{-5,-25},{0,-18},{6,-14}},2);
        for(int i=0;i<7;i++)p(-5+int(1.6f*i),-25+int(1.78f*i),shade?glass:gold);
        b(-6,-14,14,4,ink);b(-5,-13,12,2,bark);
        b(2,-14,4,4,brass);b(3,-13,2,2,bark);b(4,-13,2,1,gold);
        b(-9,-14,7,7,ink);b(-8,-13,5,5,rust);b(-8,-13,5,2,saddle);
        p(-6,-11,gold);
        b(-10,-17,2,9,saddle);b(-10,-17,1,5,brass);
        b(-11,-18,5,2,iron);b(-11,-18,4,1,shade?glass:chalk);
        if(form==Body::Vessel){
            pen(ink,{{-9,-13},{-12,-21},{-10,-28}},3);
            b(-12,-27,5,6,rust);b(-12,-26,4,4,0x664033);
            b(-11,-27,2,6,brass);
        }
    }
    #include "render_hand_tools.inc"
    #include "render_wayfarer_face.inc"
    #include "render_wayfarer_grafts.inc"
    void paint(){
        if(shade)gleam(0,-22,30,0x6bfbec,.138f);
        if(!bell)wake();
        leg(-1);leg(1);
        int u=x,v=y;
        y+=sway;
        if(!bell)hem();
        x+=d*(lean/2);
        jacket();
        action();
        x=u+d*lean;y+=tilt;
        scarf(false);head();
        if(!bell)crest();
        scarf(true);
        x=u;y=v;
    }
};
