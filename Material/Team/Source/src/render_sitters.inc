// Painted dialogue closeups. Local (0,0) is on the near cheek. The
// study is wider than the window, letting a sleeve or tool go out of shot
// without painting over the dialogue. The light on a face is local to the
// room. A relic in Matter never borrows its owner's likeness.
struct Sitter:Scrawl {
    static constexpr C night=0x100e20,black=0x18152a,grey=0x535067,
        rust=0xad5135,wood=0x56253a,gold=0xf0ac58,bone=0xffdea0,white=0xffeec4,
        sky=0xb4f5e7,sea=0x65caba,lapis=0x39758d,depth=0x203f62,red=0xb83247;
    const Game& world;
    int id;
    float t;
    bool past,home,alt,smile,down,say,blink;
    int air,wave,breath,lid=0,look=0,tilt=0,lift=0,mouth=0;
    float gesture=0;
    C rim,brass,ink,skin,lit,half,dusk,blush,pupil;
    Sitter(Renderer& canvas,const Game& game,int who,float age,bool spirit,bool sitting):
        Scrawl{canvas,54,69},world(game),id(who),t(age),past(spirit),
        home(id==8?market::returned(game)==market::count:(game.save.funerals.relayed&(1<<id))!=0),alt(id<8&&past!=veil::shade(id)){
        smile=home||(!sitting&&game.dialogueNode==6&&id!=2);
        down=(!sitting&&(game.dialogueNode==9||game.dialogueNode==3))||(id==1&&!alt);
        float a=t+id*.37f+int(alt)*.6f;
        air=int(2.6f*std::sin(a*1.88f));wave=int(3.f*std::sin(a*2.17f));
        breath=int(1.5f*std::sin(a*2.6f));
        say=false;
        lid=game.reducedMotion?0:acting::blink(a,.25f);
        blink=lid==2;
        look=int(!game.reducedMotion&&acting::hold(std::fmod(a,7.41f),1.3f,1.46f,2.73f,2.91f)>.5f);
        rim=past?sky:bone;brass=past?0x79bdc2:0xc78749;ink=past?0x141935:night;
        C tones[]={0xf79d72,0xc16d4f,0xe99366,0x7fd7da,0xdc9e60,0xecbd78,0x6ebeb8,0x8cb2ea,0xd37753};
        C spectral[]={0x79d9cf,0x82aacd,0x8dcbac,0x88e4e5,0x9fbbb1,0xe48960,0x72bbb8,0x98a6de,0x79bba8};
        skin=past?spectral[id]:tones[id];lit=mix(skin,past?0xdafff8:0xffde92,.64f);
        dusk=past?mix(skin,0x26163f,.7f):mix(skin,wood,.71f);
        half=mix(skin,dusk,.49f);blush=mix(skin,past?0x784682:0xb9343c,.42f);
        pupil=past?mix(0xf5fffb,skin,.12f):id==0||id==2?0x90ecdb:0xffc479;
    }
    void reply(const std::string& words){
        if(world.reducedMotion)return;
        using namespace acting;
        float age=world.dialogueAge;
        // The Warden signs with his hands. Relics do not borrow voices.
        bool signs=id==1&&!alt;
        bool silent=alt&&(id==3||id==6||id==7);
        auto line0=line(words,age,0,signs);
        if(!silent){
            gesture=beat(age,.17f,.76f,1.69f)+.7f*beat(age,2.05f,2.48f,3.33f);
            tilt=px((down?1:2)*gesture)*(past?-1:1);
            lift=px(1.6f*beat(age,.35f,.72f,1.53f)+line0.stress);
            if(hold(age,.53f,.78f,1.36f,1.56f)>.48f)look=down?-1:1;
            if(down)lid=std::max(lid,acting::lid(age,.93f,.53f));
            blink=lid==2;
        }
        if(signs||silent)return;
        mouth=line0.mouth;say=mouth!=0;
        if(line0.finished)lift=0;
    }
    // A resting lip line is drawn by each portrait. These shapes add
    // the opening, the tongue, and the visible edge of the teeth.
    void speaking(int u,int v,int width,C inner){
        if(!mouth)return;
        int w=mouth==3?std::max(2,width/2):width;
        int h=mouth==2?3:mouth==1?1:2;
        oval(u,v,w,h,inner);
        if(mouth==2||mouth==4)b(u-w+1,v-1,2*w-2,1,bone);
        if(mouth==2)b(u-2,v+2,4,1,blush);
        if(mouth==3)b(u-1,v+1,2,1,half);
    }
    void ring(int a,int e,int radius,C c)const{
        int u=a+radius,v=e;
        for(int j=1;j<=64;j++){
            int h=a+int(std::lround(radius*std::cos(j*.09817477f)));
            int k=e+int(std::lround(radius*std::sin(j*.09817477f)));
            seg(u,v,h,k,c);u=h;v=k;
        }
    }
    void pearl(int a,int e,int n,C c)const{
        oval(a,e,n+1,n+1,ink);oval(a,e,n,n,c);
        b(a-n+1,e-n+1,2,2,rim);p(a+1,e+1,half);
    }
    void coat(C fabric,C collar,C trim,bool crossed=false){
        C hi=mix(fabric,trim,.28f),fold=mix(fabric,ink,.58f);
        fill(ink,{{-55,100},{-53,61},{-45,44},{-26,34},{-21,20},{11,16},
                  {21,31},{40,42},{47,56},{52,93}});
        fill(fabric,{{-52,96},{-50,60},{-43,47},{-25,38},{-18,24},{10,20},
                     {20,33},{37,43},{45,57},{49,91}});
        fill(hi,{{22,38},{36,43},{42,56},{34,51},{28,61},{28,48}});
        fill(fold,{{-49,64},{-39,50},{-22,42},{-13,61},{-20,91},{-53,91}});
        pen(hi,{{-43,65},{-36,55},{-21,50},{-24,61}},3);
        pen(ink,{{-42,85},{-35,73},{-25,64},{-29,85}},3);
        pen(hi,{{-52,62},{-48,52},{-44,46},{-27,36},{-20,27}},3);
        pen(trim,{{-47,51},{-44,46},{-27,36},{-20,27}});
        pen(hi,{{-15,82},{-15,62},{0,55},{6,79}},3);
        fill(dusk,{{-11,4},{13,11},{10,24},{17,33},{5,53},{-10,39},{-17,30}});
        fill(half,{{-10,21},{9,17},{10,26},{14,32},{5,46},{-7,31}});
        fill(skin,{{2,28},{10,24},{15,33},{9,41}});
        if(crossed){
            fill(ink,{{-26,22},{-1,35},{8,43},{23,26},{31,35},{17,52},{-16,78},{-21,69},{-3,48},{-28,37}});
            fill(collar,{{-23,26},{4,42},{9,47},{25,30},{29,35},{16,49},{-17,75},{-19,69},{0,48},{-25,36}});
            pen(trim,{{-23,29},{-15,34},{4,46},{-17,70}},2);
            pen(trim,{{-14,72},{6,57},{22,42},{28,33}},2);
        }else{
            fill(ink,{{-32,27},{-11,28},{7,44},{15,32},{25,26},{31,37},{15,61},{7,76},{-16,45},{-29,39}});
            fill(collar,{{-28,29},{-11,32},{7,49},{16,33},{24,29},{27,37},{12,60},{6,69},{-15,43},{-26,37}});
            pen(trim,{{-29,30},{-23,35},{-14,38},{6,64},{25,37}},2);
            pen(hi,{{-13,33},{1,47},{5,57}});
        }
        if(past)for(int i=0;i<5;i++){
            int u=8*i-16,v=61+4*i;
            b(u,v,6+i,1,mix(skin,fabric,.27f));
        }
    }
    #include "render_portraits_market.inc"
    #include "render_faces_witnesses.inc"
    #include "render_faces_quay.inc"
    #include "render_faces_veil.inc"
    #include "render_portraits_living.inc"
    #include "render_portraits_echo.inc"
    #include "render_portraits_bond.inc"
    void pose(){
        y+=breath+(past?air:0)+acting::px(1.78f*gesture);x+=tilt;
        if(!alt){
            switch(id){
                case 0:lys();break;
                case 1:iven();break;
                case 2:neris();break;
                case 3:vey();break;
                case 4:orun();break;
                case 5:kiln();break;
                case 6:mal();break;
                case 7:sera();break;
                case 8:if(past)gui();else mara();break;
            }
        }else{
            switch(id){
                case 0:antea();break;
                case 1:loan();break;
                case 2:sami();break;
                case 4:physician();break;
                case 5:foundry();break;
                default:relic();break;
            }
        }
    }
};
void sitForInterview(Renderer& canvas,const Game& g,int who,int cx,int bottom,float time,bool spirit,bool sitting,const std::string& words){
    static Renderer canvas0(109,156);
    std::fill(canvas0.pixels.begin(),canvas0.pixels.end(),0u);
    Sitter portrait(canvas0,g,who,time,spirit,sitting);
    if(!sitting)portrait.reply(words);
    portrait.pose();
    for(int v=0;v<154;v++)for(int k=-45;k<=45;k++){
        int u=cx+k,h=bottom-159+v;
        if(h<158-int(std::sqrt(float(2160-k*k))*.86f)||h>=bottom-4)continue;
        uint32_t c=canvas0.pixels[v*109+k+54];
        if(c>>24)canvas.blend(u,h,1,1,c&0xffffff,(c>>24)/255.f);
    }
}
