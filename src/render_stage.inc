// Mid-distance dramatic actors. Face, two hands, shoulders, pelvis and
// heels have independent marks. All joints are re-solved at draw time.
// Origin at the feet. The local view faces left, like the larger portraits.
struct StageActor:Scrawl {
    enum Cast {Smith,Tang,Baker};
    static constexpr C ink=0x100e21,shadow=0x23162e,plum=0x502339,scar=0x853541,
        brown=0x914035,bronze=0xd48143,amber=0xffbd62,bone=0xffe6a3,
        red=0xb72c3d,lip=0x923240,pink=0xee6b55,
        navy=0x20213c,slate=0x324363,blue=0x4f7287,
        ice=0xcdffde,mist=0x77d4cf,lake=0x2b8396;
    Cast role;
    float t;
    bool woman,girl,spectral=false,wet=false,resting=false;
    C dark,cloth,edge,skin,light,half,glint;
    P hip,chest,head,palm,farPalm,toe,farToe;
    int blink=0,gaze=0,up=0,mouth=0,brow=0,air=0,wrist=0,heelLift=0,smile=0;
    float anxiety=0.f,wind=1.f,clasp=0.f,spread=0.f;
    bool loose=false;
    float pointX=0,pointY=0;
    StageActor(Renderer& rr,int X,int Y,int scale,int facing,float clock,Cast actor,bool ghost=false):
        Scrawl{rr,X,Y,scale,facing,2},role(actor),t(clock),woman(role==Tang),girl(role==Baker),spectral(ghost){
        cloth=woman?0x226778:girl?0x824562:slate;
        edge=woman?0x4aa6a4:girl?0xce755d:0x6686a4;
        dark=woman?0x162e49:girl?0x482643:navy;
        skin=woman?0xffa56d:girl?0xffb16d:0xe08a54;
        light=woman?0xffcf8b:girl?0xffce8e:0xffb76c;
        half=woman?0xc95542:girl?0xd26043:0x9e4540;
        glint=spectral?ice:bone;
        stand(0);
    }
    void stand(float phase,bool stride=false){
        using acting::px;
        // Support leg moves back at floor speed. The swing foot lifts
        // after toe off, then the heel leads into the next contact.
        float breath=std::sin(t*2.47f+int(role)*1.09f);
        float weight=std::sin(phase),swing=stride?weight:0.f;
        int step=stride?px(2.5f*std::abs(std::cos(phase))):0;
        hip={0,(girl?-29:-34)+step};chest={stride?-3:0,(girl?-51:-61)+step-px(breath)};
        head={chest.u-2,chest.v-20-px(.57f*breath)};
        int reach=girl?10:13;
        farPalm={-8+px(11*swing),chest.v+27-px(6*std::abs(swing))};
        palm={-3-px(reach*swing),chest.v+29-px(6*std::abs(swing))};
        toe={-7,0};farToe={7,0};
        if(stride){
            auto foot=[&](float q){
                float a=std::fmod(q/(3.14159265f*2)+2.75f,1.f);
                float f=std::min(1.f,2*a);
                if(a<.5f)return P{acting::between(-10,10,f),0};
                float w=acting::ease(a,.5f,1.f);
                return P{acting::between(10,-10,w),-px(7*std::sin((a-.5f)*6.28318531f))};
            };
            toe=foot(phase);farToe=foot(phase+3.14159265f);
        }
        air=px((3.4f*std::sin(3.8f*t)+1.7f*std::sin(6.4f*t+.5f))*wind);
        blink=acting::blink(t,.77f+int(role)*1.73f);
        gaze=px(acting::hold(std::fmod(t,6.3f),1.14f,1.32f,2.2f,2.49f));
    }
    // Distances are screen pixels. A complete stride moves the figure
    // forty art cells. Blend out both feet as the actor comes to a stop.
    void travel(float distance,float weight){
        if(weight<=0)return;
        const P planted=toe,other=farToe,hand=palm,back=farPalm;
        const P pelvis=hip,torso=chest,face=head;
        stand(distance*6.28318531f/(20*z),true);
        toe=acting::move(planted,toe,weight);farToe=acting::move(other,farToe,weight);
        palm=acting::move(hand,palm,weight);farPalm=acting::move(back,farPalm,weight);
        hip=acting::move(pelvis,hip,weight);chest=acting::move(torso,chest,weight);
        head=acting::move(face,head,weight);
    }
    #include "render_stage_faces.inc"
    #include "render_stage_skin.inc"
    void paint(){
        if(spectral)gleam(chest.u,chest.v,39,mist,.12f);
        leg(farToe,false);
        leg(toe,true);
        arm(farPalm,false);
        clothes();
        // Neck follows the head until the hand or shoulder comes forward.
        seg(chest.u,chest.v,head.u+2,head.v+5,ink,12);
        seg(chest.u,chest.v,head.u+2,head.v+5,half,9);
        scarf();
        int x0=x,y0=y;
        x=tx(head.u);y=ty(head.v);
        if(woman)tang();
        else if(girl)baker();
        else smith();
        x=x0;y=y0;
        arm(palm,true);
        if(spectral){
            for(int i=0;i<6;i++){
                int k=(i*41+int(t*9))%84;
                int a=15+int(hash(i,7)%8);
                p(i%2?a:-a,-k,i%2?mist:lake);
            }
        }
    }
};
