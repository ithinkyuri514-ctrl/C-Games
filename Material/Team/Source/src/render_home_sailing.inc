// The view on the first trip is from the stern. The two post lights
// converge with distance. The course has the bend of Tang's brass fish.
struct MorningChannel:Waterline {
    const Game& g;
    const harbor::Play& a;
    bool spirit;
    int horizon,boat;
    MorningChannel(Renderer& surface,const Game& game,float time):
        Waterline(surface,time),g(game),a(g.investigation.film),spirit(g.investigation.shade),
        horizon(91),boat(240+int(a.helm*54)){}
    int depth(float dist){
        return std::clamp(int(18.f/(dist+.14f)),12,225);
    }
    int lane(float where,int near){
        return 240+int((harbor::channel(where)*105.f-51.f*a.helm)*near/124.f);
    }
    void beacons(int j,float where){
        float distance=where-a.run;
        if(distance< -.046f||distance>.89f)return;
        int near=depth(distance),v=horizon+near;
        int x0=lane(where,near);
        bool passed=(a.chimes&(1<<j))!=0;
        C color=passed?0x7dffcc:spirit?fog:gold;
        for(int side:{-1,1}){
            int u=x0+side*(near*47/124+4);
            int span=near/13;
            int e=v-5*span-4;
            oval(u,v,span*2+3,span/2+1,night);
            oval(u,v-1,span*2+1,span/2+1,side<0?0xa63e42:0x247382);
            b(u-span/2,v-4*span-6,span+1,4*span+6,night);
            b(u-1,v-3*span-6,std::max(1,span/4),4*span,spirit?reed:0xb6583e);
            oval(u,e,span/2+2,span+1,night);
            oval(u,e,span/2+1,span,color);b(u,e-span,1,span+2,0xffffdc);
            gleam(u,e,8+3*span,color,.63f);
            for(int m=0;m<11;m++){
                int y0=v+2+m;
                b(u-span/2+int(2*std::sin(t+m)),y0,1+span-m*span/12,1,mix(color,night,.35f+.05f*m));
            }
            if(passed)star(u,e,3+span,0xfff6bc);
        }
    }
    void harbour(){
        pan=int(a.helm*79);
        sky(spirit?0x0a1630:0x573963,spirit?0x549e9f:0xf88657,horizon,249,!spirit);
        for(int side:{-1,1}){
            for(int i=0;i<6;i++){
                int u=240+side*(113+i*27)-pan/5;
                int h=38+int(hash(i,side)%43);
                tower(u,horizon+3,9+i%4,h,spirit?0x172440:0x48243e,spirit?0x285576:0x994037,
                      spirit?fog:gold,spirit&&i%2);
            }
        }
        water(horizon,spirit?0x3a859f:0xaa5f56,spirit?0x112448:0x252044,249-pan/12,spirit?fog:gold);
        C sun=spirit?0x69f9df:0xffdd8c;
        for(int i=0;i<131;i++){
            int near=(int(hash(i,81)%118)+int(a.run*602))%120;
            int u=239+(int(hash(i,kSea)%379)-189)*(22+near)/97-pan/11;
            int v=horizon+near;
            b(u,v,1+int(hash(71,i)%5)+near/18,1,mix(sun,deep,.16f+.29f*std::sin(i*3+t)));
        }
        if(spirit){
            int x0=boat,v0=horizon+130;
            for(int n=0;n<95;n++){
                float where=a.run+.0065f*n;
                int d0=depth(where-a.run),u=lane(where,d0);
                seg(x0,v0,u,horizon+d0,n%6?fog:aqua);
                if(n%8==1)star(u,horizon+d0,1,sun);
                x0=u;v0=horizon+d0;
            }
        }
        for(int j=2;j>=0;j--)beacons(j,(j+1)*.25f);
        if(!spirit)gulls(97+int(a.run*208),59,0x783852);
        if(a.chimes&&g.investigation.pulse>0)gleam(240,76,104,sun,g.investigation.pulse*.21f);
    }
    static constexpr int kSea=149;
    void passenger(int u,int v,int lean){
        using namespace acting;
        Scrawl f{r,u*2,v*2,1,1};
        constexpr C ink=0x151328,blue=0x2b344f,coat=0x384e6b,light=0x779aaa;
        constexpr C skin=0xea9254,leather=0x844135,brass=0xf7b64e;
        float wave=g.reducedMotion?0:hold(a.run,.844f,.891f,.957f,.992f);
        float glance=g.reducedMotion?0:hold(a.run,.827f,.885f,.957f,1.f);
        int h=lean*2,breath=px(1.4f*std::sin(t*2.1f));
        P nape{h-px(5*glance),-49-breath};
        // Right hand keeps the rudder, even when he waves back to the quay.
        P grip{39-px(8*a.lean),-17+px(8*a.turn)};
        f.seg(grip.u,grip.v,36-h,19,ink,6);
        f.seg(grip.u,grip.v,36-h,18,leather,4);
        f.seg(grip.u+1,grip.v,37-h,18,brass);
        for(int side:{1,-1}){
            P from{nape.u+side*14,nape.v+12};
            P hand=side==1?grip:arc({-30,-12},{-50+px(7*std::sin(t*8)),-70},wave,5);
            P joint=bend(from,hand,22.f,23.f,side);
            f.pen(ink,{from,joint,hand},15);f.pen(blue,{from,joint,hand},11);
            f.seg(from.u+4*side,from.v,joint.u+4*side,joint.v,light,2);
            f.seg(joint.u+3*side,joint.v-2,hand.u+3*side,hand.v-2,leather,4);
            f.oval(hand.u,hand.v,6,6,ink);f.oval(hand.u,hand.v,4,4,skin);
            if(side<0&&wave>.32f)for(int j=-2;j<=2;j++){
                int ex=hand.u+3*j,ey=hand.v-px((12-std::abs(j)*2)*wave);
                f.seg(hand.u+2*j,hand.v,ex,ey,ink,4);
                f.seg(hand.u+2*j,hand.v,ex,ey,skin,2);
                f.p(ex,ey,0xffdfa4);
            }
        }
        f.fill(ink,{{-23,7},{-26,-13},{h-21,-42},{h-9,-50},{h+13,-48},{h+25,-39},{24,5}});
        f.fill(coat,{{-20,4},{-23,-12},{h-19,-41},{h-7,-46},{h+11,-46},{h+22,-37},{21,4}});
        f.fill(blue,{{-17,5},{h-12,-33},{h+11,-44},{12,-25},{7,4}});
        f.pen(light,{{-21,-13},{h-18,-39},{h-9,-42},{h+11,-43},{h+21,-37}},2);
        f.seg(h+17,-37,-15,-9,ink,8);f.seg(h+17,-38,-15,-10,leather,5);
        f.seg(h+16,-40,-16,-12,0xd68448);
        f.b(-21,-10,44,8,ink);f.b(-20,-9,42,5,leather);f.b(8,-9,7,6,brass);
        f.b(9,-8,5,4,blue);f.b(-16,-13,12,13,ink);f.b(-15,-12,10,10,0xa85137);f.b(-12,-9,3,2,brass);
        int nx=nape.u,ny=nape.v;
        int k=px(6*glance);
        f.oval(nx,ny-13,17,19,ink);f.oval(nx,ny-14,15,16,0x30223a);
        f.oval(nx-12-k/2,ny-8,4+k/2,7,skin);
        if(k>1){
            f.pen(ink,{{nx-15,ny-20},{nx-16,ny-12},{nx-15-k,ny-8},{nx-16,ny-6},{nx-15,ny-1}},2);
            f.seg(nx-17,ny-12,nx-13,ny-13,ink,2);f.p(nx-16,ny-12,honey);
        }
        f.fill(ink,{{nx-16,ny-8},{nx-19,ny-20},{nx-16,ny-29},{nx-20,ny-33},
                    {nx-6,ny-32},{nx+3,ny-37},{nx+12,ny-31},{nx+18,ny-31},
                    {nx+16,ny-25},{nx+21,ny-20},{nx+17,ny-18},{nx+16,ny-9},
                    {nx+9,ny-1},{nx+5,ny-4},{nx-2,ny+1},{nx-10,ny-4},{nx-8,ny-17}});
        for(int i=-2;i<=2;i++){
            int j=nx+i*5;
            f.pen(0x443042,{{j,ny-27},{j+5,ny-17},{j+2,ny-8}},3);
        }
        f.pen(0x8b6b63,{{nx-16,ny-22},{nx-9,ny-29},{nx+4,ny-32},{nx+13,ny-28},{nx+17,ny-22}},5);
        f.pen(0xffdfab,{{nx-16,ny-21},{nx-9,ny-29},{nx+3,ny-31},{nx+10,ny-29}},3);
        f.pen(0xbcac9b,{{nx-14,ny-20},{nx-6,ny-26},{nx-2,ny-24},{nx+4,ny-19}},3);
        int sw=px(5*std::sin(t*4));
        f.pen(ink,{{nx-13,ny},{nx,ny+6},{nx+17,ny},{27,-32},{42,-31+sw},{50,-25+sw}},11);
        f.pen(0xb02540,{{nx-13,ny},{nx,ny+6},{nx+17,ny},{27,-32},{42,-31+sw},{50,-25+sw}},8);
        f.pen(0xfc6746,{{nx-14,ny-3},{nx,ny+3},{nx+17,ny-3},{29,-34},{42,-34+sw}},2);
    }
    void hull(){
        int u=boat,e=158+int(1.7f*std::sin(t*2));
        int dx=int(a.turn*19);
        // Left and right strakes recede toward the displaced bow.
        for(int side:{-1,1}){
            for(int j=0;j<14;j++){
                int q=(j*5+int(a.run*841))%75;
                int x0=u+side*(23+q/3)-dx*q/46;
                b(x0,e-32+q,2+q/7,1,j%2?honey:0xffefe0);
            }
        }
        int head=u+dx;
        fill(night,{{head,e-56},{u-26,e-39},{u-46,e},{u-37,e+24},{u,e+28},
                    {u+37,e+24},{u+46,e},{u+26,e-39}});
        fill(0x9c4735,{{head,e-53},{u-24,e-37},{u-42,e-1},{u-33,e+13},{u+33,e+13},{u+42,e-1},{u+24,e-37}});
        for(int j=0;j<8;j++){
            int v=e-32+j*6;
            int size=j<6?23+3*j:39-2*(j-6);
            b(u-size,v,2*size,4,j==4?0xee8b46:0x642e31);
            b(u-size,v,2*size,1,0xcc6540);
        }
        for(int side:{-1,1}){
            pen(0xe7703b,{{head,e-55},{u+side*26,e-38},{u+side*44,e-1},{u+side*35,e+16}},3);
            pen(0xffce72,{{head,e-56},{u+side*26,e-40},{u+side*43,e-1}});
        }
        b(head-1,e-93,3,52,night);
        pen(0xc73f37,{{head,e-91},{head+12,e-87},{head+25,e-89+int(3*std::sin(t*3))}},4);
        seg(head,e-89,u-31,e-26,0x75343a);seg(head,e-89,u+32,e-25,0x75343a);
        b(u-35,e+4,71,6,0x54243a);b(u-35,e+4,71,1,0xffac57);
        passenger(u+int(a.lean*15),e+3,int(5*a.turn));
        b(u-34,e+13,69,6,0x9d4937);
        for(int j=0;j<2;j++)b(u-34,e+14-j*4,69,1,0xffb257);
        for(int j=0;j<7;j++)p(u+j*10-30,e+16,gold);
        if(a.wish==0){
            // Loaf in its paper wrapping, tied down ahead of the tiller.
            int a0=u+19,h=e-30;
            fill(night,{{a0-8,h-6},{a0+6,h-7},{a0+10,h-2},{a0+9,h+5},{a0-8,h+4}});
            b(a0-6,h-5,13,8,0xb86a46);b(a0-6,h-5,13,3,0xffbd75);
            seg(a0-8,h-5,a0-5,h-1,0xffcf87,2);
            seg(a0+3,h-6,a0+1,h+3,0x84283c,2);
            seg(a0-7,h+1,a0+8,h,0x84283c);
            pen(honey,{{a0+1,h},{a0-1,h-4},{a0+3,h-4},{a0+1,h}});
        }else if(a.wish==2){
            b(u-23,e-37,13,12,night);b(u-22,e-36,11,10,honey);
            for(int j=0;j<3;j++)b(u-21,e-34+j*2,8-j*2,1,0x965041);
            b(u-18,e-37,2,12,0x963048);
        }
        if(spirit)Carving{{r,(u-17)*2,(e-9)*2,1,-1}}.token(false,true);
        seeds(31,!spirit);
    }
    void draw(){
        harbour();hull();
    }
};
