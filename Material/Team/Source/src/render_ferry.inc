// Every shaft is a panorama on the same 480x270 scale as the films.
// The upper and lower edges are reserved for the log rail and the helm.
struct Canal:Shipyard {
    using F=ferry::Foe;
    using K=ferry::Key;
    static constexpr int level=ferry::sea;
    static constexpr C ink=0x090f20, foam=0xbaffed, light=0xffeeaf, pearl=0xf5ffed,
        danger=0xfa5352, ice=0x44eace,amber=0xffbb45,purple=0xa279ff;
    const Game& game;
    const ferry::Journey& a;
    const ferry::Reach& c;
    bool ghost;
    int run,slot,focus;
    C roof,wall,brick,iron,trim,mist,shine,lamp,glass,rush;
    Canal(Renderer& inkpot,const Game& g):Shipyard(inkpot,g.reducedMotion?2.3f:g.investigation.trip.time),
        game(g),a(g.investigation.trip),c(ferry::reach(a.id)),ghost(a.ghost),
        run(a.run()),slot(a.slot()),focus(int(a.hand().x/10)){
        constexpr C paint[][8]={
            {0x2a192a,0x492534,0x713f3b,0xa4654c,0xeb8a5a,0xffca72,0xff9429,0x205463},
            {0x181829,0x422431,0x684040,0x945146,0xd96344,0xffb455,0xff6724,0x393349},
            {0x161b2d,0x342d44,0x524059,0x95644f,0xd59a76,0xffd988,0xef9254,0x195464},
            {0x171938,0x192852,0x253f68,0x325887,0x3c96ba,0x8dfaca,0x42d9d7,0x1a5b74},
            {0x17142e,0x231e48,0x3f3061,0x6c528c,0x9a78cf,0xffc5b0,0xa85eed,0x27385a},
            {0x0b1c32,0x102f4a,0x195467,0x2d8684,0x35bab1,0xc8ffcb,0x85ede2,0x0c5a61}
        };
        auto pal=paint[run+3*ghost];
        roof=pal[0];wall=pal[1];brick=pal[2];iron=mix(roof,ink,.6f);
        trim=pal[3];mist=pal[4];shine=pal[5];lamp=pal[6];rush=pal[7];
        glass=mix(lamp,brick,.45f);
    }
    static int sine(float angle,int span){return int(std::lround(span*std::sin(angle)));}
    static int cosine(float angle,int span){return int(std::lround(span*std::cos(angle)));}
    void arc(int u,int v,int w,int h,C color,int wd=1,int start=0,int finish=64,float tilt=0)const{
        int lx=0,ly=0;
        for(int i=start;i<=finish;i++){
            float theta=i*.09817477f+tilt;
            int xx=u+cosine(theta,w),yy=v+sine(theta,h);
            if(i>start)seg(lx,ly,xx,yy,color,wd);
            lx=xx;ly=yy;
        }
    }
    void chain(int u,int v,int last,C color)const{
        seg(u,v,u,last,iron,2);
        for(int j=v;j<last;j+=7){
            seg(u-1,j,u-1,j+3,color);seg(u+1,j,u+1,j+3,color);
            b(u,j+4,1,2,color);
        }
    }
    void link(int u,int v,int xx,int yy,int drop,C color,int wd=1)const{
        int px=u,py=v;
        for(int j=1;j<=24;j++){
            int cx=u+(xx-u)*j/24,cy=v+(yy-v)*j/24+drop*j*(24-j)/144;
            seg(px,py,cx,cy,color,wd);px=cx;py=cy;
        }
    }
    void pearlLamp(int u,int v,bool lit=true,int n=1)const{
        C shade=lit?lamp:brick;
        oval(u,v,4*n,5*n,iron);oval(u,v,3*n,5*n,shade);
        oval(u-n,v,2*n,4*n,lit?shine:trim);seg(u,v-5*n,u,v+5*n,glass);
        for(int i:{-5,4})b(u-3*n,v+i*n,7*n,2*n,roof);
        b(u-3*n,v-5*n,5*n,1,trim);
        if(lit)gleam(u,v,21*n,lamp,.37f+.07f*std::sin(t*4+u));
    }
    void bearing(int u,int v,int radius,float angle,bool gear,bool paddles);
#include "render_canal_houses.inc"
#include "render_canal_works.inc"
#include "render_canal_vault.inc"
#include "render_canal_masks.inc"
#include "render_canal_vessels.inc"
#include "render_canal_guardians.inc"
    void scene(){
        skyhall();architecture();
        water(level,rush,ink,221+slot*14,shine,ghost?.48f:1.25f);
        belowWater();
        structures();
        aimLines();lifeline();
        guardians();
        vessel();
        traces();
        if(a.echo>0&&!game.reducedMotion){
            float blink=a.echo/.43f;
            int u=int(a.hand().x*2),v=int(a.hand().y*2);
            r.glow(u,v,157,ghost?ice:amber,.25f*blink);
            arc(u/2,v/2,11+int(97*(1-blink)),5+int(65*(1-blink)),ghost?ice:amber);
        }
        if(a.hurt>0)for(int i:{0,1})for(int j=0;j<16;j++)
            r.blend(i?928+j*2:30-j*2,0,2,540,danger,a.hurt*(j+1)/6.f);
        float f=std::max(a.cut/.56f,a.crossing/.42f);
        if(f>0)r.blend(0,0,960,540,0x091123,f*.91f);
    }
};
#include "render_canal_wheel.inc"
#include "render_ferry_log.inc"
#include "render_ferry_dock.inc"
