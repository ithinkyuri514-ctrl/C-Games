#include "render_bed.inc"
#include "render_palm_water.inc"
struct TouchArt:JournalArt {
    const bell::State& s;
    float t;
    C light;
    TouchArt(Renderer& rr,const Game& game):JournalArt(rr,game),s(g.investigation),t(g.reducedMotion?2.f:s.age),
        light(s.shade?0x8affdf:0xffd57d){}
    void room(){
        HomeSet h(r,t);
        if(s.item<3){
            if(s.scene==3){
                // A change in camera height as the patient begins to hear
                // the girl at his shoulder rather than the distant river.
                h.sickbed(g,false,false);
                r.blend(0,0,960,422,0x130e24,.64f);
                r.glow(475,203,253,0xe27545,.38f);
                YoungBaker(r,572,65,4,t).portrait(s.item!=1?.59f:0.f,s.item==1?.92f:.25f,
                    1-acting::ease(t,.22f,1.61f),acting::line(palm::entry(s.item).reply(s.shade).after.zh,t));
                Scrawl quilt{r};
                quilt.fill(0x4f2330,{{0,279},{111,259},{212,273},{397,317},{503,397},{0,397}});
                quilt.fill(0xa24d34,{{0,290},{105,269},{194,283},{355,319},{464,386},{0,386}});
                quilt.pen(0xffae60,{{0,290},{105,268},{200,284},{333,316}},6);
                for(int j=0;j<5;j++)quilt.pen(0x612939,{{115+j*36,294+j*7},{62+j*36,319+j*7},{115+j*36,356+j*7}},6);
                quilt.gleam(632,213,118,0xffc468,.11f);
                return;
            }
            h.sickbed(g,false,false);
            if(s.item==1){
                // The storm still rattles the shutters. The dry foreground
                // is under the roof along with Apricot.
                for(int j=0;j<94;j++){
                    int v=43+(int(t*131)+int(hash(j,13)%61))%61;
                    int u=310+int(hash(j,5)%366)-v/2;
                    h.seg(u/2,v,u/2-3,v+6,0x5f90ac);
                }
            }else if(s.item==2){
                int e=264+int(std::sin(t*3)*3);
                r.glow(473,e,38,0x66fbff,.53f);
                r.circle(473,e,7,0x22547a);r.circle(473,e,5,0x73cdde);
                r.circle(471,e-3,2,0xc8fff2);
            }
        }else{
            if(s.item==4)h.shed(false,true);
            else {
                h.sky(0x343456,0xffad69,171,238,true);
                for(int i=-2;i<=2;i++){
                    int u=240+53*i;
                    h.b(u,0,5,175,0x362237);h.b(u+5,0,1,171,0xae654a);
                    for(int j=1;j<4;j++){
                        h.seg(u,j*37,u+53,(j+1)*37,0x7f4546);
                        h.seg(u,j*37,u+53,(j-1)*37,0x7f4546);
                    }
                }
                for(int n:{0,368}){
                    h.b(n,0,112,199,0x25182b);
                    for(int a=0;a<5;a++){
                        h.b(n+a*22,0,21,199,0x59343d);
                        h.b(n+a*22,0,1,199,0x87413a);
                    }
                }
                h.b(0,121,480,11,0x39293a);h.b(0,122,480,2,0x9b5a36);
                h.gleam(228,101,134,0xffc865,.31f);
            }
            r.blend(0,0,960,430,0x0d0f1b,.43f);
            Riverman smith(r,302,59,3,-1,t);
            auto& entry=palm::entry(s.item);
            smith.take=acting::portrait(t,0,false,
                    s.scene==3?acting::line(entry.reply(s.shade).after.zh,t):acting::Delivery{});
            smith.take.smile=.84f*acting::ease(t,.52f,1.53f);
            smith.take.nod+=2.56f*acting::beat(t,.83f,1.62f,2.33f);
            smith.smith();
            bool worried=s.item==3&&s.scene==0;
            YoungBaker(r,668,79,3,t).portrait(s.scene==3?.95f:.26f,worried?.75f:.17f,
                    .72f*acting::beat(t,.87f,1.57f,2.66f),
                    s.scene==0?acting::line(entry.calling.zh,t):acting::Delivery{});
            Scrawl table{r,0,0};
            table.b(0,331,960,30,0x331829);table.b(0,331,960,4,0xd98246);
            table.b(0,336,960,2,0xfbb05f);
            for(int j=0;j<8;j++){
                int u=143+int(hash(5,j)%560);
                table.seg(u,340+j,u+75,340+j,0x6b3240);
            }
            h.lantern(414,69,true);
            int e=319;
            if(s.item==4){
                table.oval(513,e+6,29,6,0x2c1f26);
                table.oval(511,e,23,9,0xa84c30);table.oval(511,e-4,23,8,0xffbd42);
                table.oval(511,e-4,14,5,0xdd762d);
                table.b(504,e-5,13,3,0x481f32);table.seg(492,e-8,507,e-10,0xffea9d,2);
            }else{
                table.oval(490,e-7,46,20,0x29172a);table.oval(490,e-12,45,19,0xc96733);
                table.oval(486,e-19,39,16,0xffb84d);
                for(int j=0;j<3;j++)table.seg(460+j*17,e-29,474+j*17,e-15,0xd48137,4);
            }
            table.gleam(562,288,144,0xff8f33,.21f);
        }
    }
    void depth(){
        StillWater(r,t,s.item).pool();
        // A fingertip in the water throws ripples across the darkness.
        DeepWorks art(r,g,2);
        for(int j=0;j<5;j++){
            int rad=(int(t*39)+j*82)%410;
            C tint=mix(0x346576,0x0d203d,rad*.002f);
            art.rim(476,231,rad+6,rad/3+4,tint,1,-rad/18);
            art.rim(476,231,rad+9,rad/3+6,mix(tint,0x0d2353,.38f),1,-rad/18,4,26);
        }
        for(int j=0;j<16;j++){
            int a=146+int(hash(j,61)%688);
            int v=342-int(std::fmod(t*(20+j)+hash(j,42)%346,350.f));
            r.glow(a,v,19,0x45f7e0,.13f);
            art.star(a,v,j%5?1:3,0x9de9eb);
        }
    }
    void ink(){
        auto& path=palm::glyph(s.item,s.shade);
        float length=path.length;
        float pos=s.trace.ink[int(s.shade)];
        int ax=palm::originX,ay=palm::originY,z=palm::scale;
        Carving hand{{r,ax,ay,z,1}};
        if(s.shade){
            depth();
        }else{
            HomeSet(r,t).table(false,false,false,false);
            r.blend(0,0,960,394,0x200f20,.33f);
            hand.open(2+int(2*s.trace.rise),true,true);
        }
        auto tip=path.point(pos);
        auto point=[](palm::Mark q){return Scrawl::P{palm::onScreenX(q.x)+2,palm::onScreenY(q.y)+2};};
        Scrawl f{r};
        auto cursor=point(tip);
        C gold=s.shade?0xcaffff:0xfff4bc;
        C dark=s.shade?0x0a3144:0x792c32;
        float drawn=0;
        for(int j=1;j<path.count;j++){
            auto a=point(path.path[j-1]),b=point(path.path[j]);
            float length0=std::hypot(float(a.u-b.u),float(a.v-b.v))/z;
            auto c=pos>=drawn+length0?b:cursor;
            if(pos>=drawn){
                f.seg(a.u,a.v,c.u,c.v,dark,8);
                f.seg(a.u,a.v,c.u,c.v,light,5);
                f.seg(a.u,a.v,c.u,c.v,gold,2);
            }
            drawn+=length0;
        }
        if(s.scene==1){
            for(float dist=pos+2.1f;dist<length;dist+=2.1f){
                auto pt=point(path.point(dist));
                f.oval(pt.u,pt.v,2,2,dark);
                f.b(pt.u,pt.v,2,2,s.shade?0x55b8c2:0xffb263);
            }
            auto lead=point(path.point(pos+5.f+std::sin(3*t)));
            f.star(lead.u,lead.v,5,gold);
        }
        int lift=s.scene==1?int(14*(1-s.trace.rise)):int(std::clamp(t-.12f,0.f,1.f)*55);
        if(!s.shade)hand.tracing(tip.x+lift/2,tip.y-lift,true);
        else{
            for(int j=1;j<7;j++){
                int v=cursor.v-j*8;
                int u=cursor.u+int(j*1.4f*std::sin(t*4+.48f*j));
                f.oval(u,v,std::max(1,6-j),3,mix(0x78fceb,0x1e4f6e,j/7.f));
            }
        }
        f.gleam(cursor.u,cursor.v,52,light,.32f);
        f.oval(cursor.u,cursor.v,6,6,dark);
        f.star(cursor.u,cursor.v,10,gold);
        if(s.scene==2){
            f.gleam(442,209,156,light,.23f+.12f*std::sin(t*2.87f));
        }
    }
    #include "render_palm_caption.inc"
};
