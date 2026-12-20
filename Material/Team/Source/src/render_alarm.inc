// Native 960 x 540 prologue. The five tableaux are lit and animated using
// world-space pixels. Captions stay at the game's usual independent UI scale.
struct AlarmArt {
    using C=uint32_t;
    Renderer& r;const Game& g;const bell::State& s;
    float t;
    static constexpr C shadow=0x0b0f1b,mid=0x352539,iron=0x4e4150,ash=0x8b6871,
        copper=0x995030,red=0xe57539,sun=0xffc675,hot=0xffe2a0,sea=0x3aa0a9;
    AlarmArt(Renderer& renderer,const Game& game):r(renderer),g(game),s(g.investigation),t(g.reducedMotion?2.2f:s.age){}
    void sky(bool west){
        Vista v(r,g,0);v.night=west?0x060f28:0x0c112a;v.haze=west?0x416888:0x775370;
        v.cx=(west?4700:1230)+int(t*6);v.cy=0;v.sky();v.ranges();
        for(int i=-1;i<22;i++){
            int x=i*52+int(hash(i,2)%12)-int(t*3),y=250+int(hash(i,3)%92);
            int h=116+int(hash(i,4)%36),w=40+int(hash(i,1)%20);
            C wall=mix(0x1b233c,0x2f3656,int(hash(i,5)%8)*.1f);
            r.rect(x,y,w,h,wall);
            for(int j=0;j<w+16;j++){
                int rise=6+std::min(j,w+15-j)*(i%3?1:2);
                r.rect(x-8+j,y-rise,1,rise+1,mix(wall,0x0f182c,.42f));
                r.pixel(x-8+j,y-rise,j>w/2?0x4a5374:ash);
            }
            for(int k=0;k<3;k++)for(int j=0;j<4;j++){
                int u=x+7+k*12,b=y+9+j*19;
                bool lit=hash(i*3+k,j)%5==0;
                r.rect(u,b,5,10,lit?0xc38161:0x161a31);
                if(lit){r.rect(u,b+5,4,4,0xe4a06e);r.glow(u,b+6,13,0xec6d39,.16f);}
            }
        }
        Town a(r,g);a.cx=0;a.cy=0;
        auto add=[&](int x,int y,int w,int n,Structure kind,int id){
            Building b{kind,0,0,w/16,n,unsigned(id),false};a.palette(kind);
            for(int j=0;j<n;j++)a.hall(b,x,y-j*96,w,j);
            a.rooftop(b,x,y-n*96,w);
        };
        int dx=int(t*5);
        add(343-dx,437,116,3,Structure::Belfry,12);
        add(541-dx,445,195,2,Structure::Library,42);
        add(148-dx,457,199,2,Structure::Inn,80);
        add(710-dx,468,146,3,Structure::Fortress,77);
        add(-87-dx,472,254,3,Structure::Cathedral,39);
        r.blend(0,0,960,540,0x181331,.45f);
        r.glow(west?410:717,260,280,west?0x42b8df:0xee7347,.21f);
    }
    void flakes(bool embers=false){
        for(int k=0;k<243;k++){
            float speed=9.f+float(hash(k,9)%28);
            int x=(int(hash(k,2)%1000)+int(t*speed*.84f+6*std::sin(k+t)))%1000-20;
            int y=int(hash(k,1)%480+int(speed*t))%480;if(embers)y=470-y;
            C c=embers?(k%2?red:hot):(k%3?0x808c9b:0xceced3);
            if(k%8==0){r.glow(x,y,5,c,.18f);r.line(x,y,x+1,y+(embers?-2:1),c);}else r.pixel(x,y,c);
        }
    }
    void beam(int x,int y,int w,int h,C dark,C light){
        r.rect(x-3,y-3,w+6,h+6,shadow);r.rect(x,y,w,h,dark);
        r.rect(x,y,w,3,light);r.rect(x+2,y+4,3,h-5,light);
        for(int i=0;i<w*h/172;i++){
            int u=x+int(hash(i,h)%(w-6)),v=y+4+int(hash(i,w)%(h-5));
            if(w>h)r.rect(u,v,std::min(7+int(hash(w,i)%28),x+w-u),1,mix(light,dark,.4f));
            else r.rect(u,v,1,std::min(7+int(hash(w,i)%28),y+h-v),mix(light,dark,.4f));
        }
        for(int u:{x+8,x+w-9})for(int v:{y+8,y+h-8}){
            r.circle(u,v,4,shadow);r.circle(u,v-1,3,light);r.pixel(u-1,v-2,sun);
        }
    }
    void chain(int x,int top,int length,int swing=0){
        for(int i=0;i<length;i++){
            int y=top+i*13,u=x+int(swing*i/float(length)),d=i%2?2:5;
            r.rect(u-d-1,y-1,d*2+3,18,shadow);
            r.rect(u-d,y,d*2+1,15,iron);
            if(d>2)r.rect(u-2,y+2,5,11,shadow);
            r.line(u-d+1,y,u-d+1,y+11,ash);
            r.line(u-d+2,y,u+d-1,y,copper);
        }
    }
    void alarm(){
        sky(false);
        // Viewed from inside a second belfry with an oversized, offset clapper.
        beam(-5,37,965,30,0x211828,0x553342);beam(-12,20,43,386,0x171429,iron);
        beam(896,18,65,425,0x201b27,0x5a3035);
        for(int i=0;i<31;i++){
            r.line(29+i,69,146+i,69,0x241929);
            r.line(32,156+i,164,59+i,0x221726);
            r.line(895,190+i,768,56+i,0x201728);
        }
        chain(68,35,17);chain(122,0,28,10);chain(847,38,35,-8);chain(447,19,10,5);
        int swing=int(22*std::sin(t*4.2f)*std::exp(-t*.64f));
        int x=643+swing;
        beam(514,61,249,33,0x321f2b,0x77483c);
        for(int k=-1;k<=1;k++)for(int j=0;j<5;j++)
            r.line(x+34*k+j,80,x+20*k+swing+j,126,j<2?ash:0x553333);
        for(int j=0;j<210;j++){
            int u=x+int(swing*j/182.f),y=100+j;
            float f=j/209.f;
            int w=int(94*std::sqrt(std::min(1.f,j/63.f))+23*f+29*f*f*f*f+(j>=184?12:0));
            for(int i=-w;i<=w;i++){
                float a=i/float(w);
                C c=a<-.89f?0xc97e46:a<-.73f?0x99522f:a<-.38f?0x713e2a:a<.03f?0x4d2d2c:a<.46f?0x392331:a<.9f?0x241a2a:0x171524;
                if(j<13||(j>=52&&j<58)||(j>=65&&j<68)||(j>=158&&j<163)||(j>=171&&j<175)||j>185)c=mix(c,copper,j%5==0?.38f:.19f);
                if(j==52||j==65||j==158||j==171||j==185||j==202)c=mix(c,sun,.52f-a*.36f);
                if(hash(i/2,j/4)%37==0)c=mix(c,shadow,.23f);
                if(i==-w||i==-w+1)c=sun;
                r.pixel(u+i,y+int(a*a*7),c);
            }
        }
        x+=swing;
        for(int i=-147;i<=147;i++){
            int h=int(17.f*std::sqrt(std::max(0.f,1.f-i*i/(148.f*148.f))));
            r.rect(x+i,312-h,1,h*2+1,0x100f19);
            r.pixel(x+i,312+h,0xb26343);r.pixel(x+i,311-h,copper);
        }
        int end=x-5*swing-38;
        for(int j=-5;j<=5;j++)r.line(x+j,301,end+j,351,iron);
        r.circle(end,356,23,shadow);r.circle(end-2,353,19,0x442a2b);
        r.circle(end-7,350,11,0x744039);r.circle(end-12,348,3,0xe49855);
        for(int n=-100;n<=100;n+=25){
            int a=x+n,b=279+std::abs(n)/21;
            for(int d=0;d<3;d++)diamond(r,a,b,6+d,n<0?0xa45737:0x62362b);
            diamond(r,a,b,3,0x3e252b);
        }
        for(int i:{33,30,21,18})diamond(r,x-23,211,i,i%2?copper:0x502d29);
        for(int j=-1;j<=1;j++)r.rect(x-26+9*j,196+std::abs(j)*7,4,31-std::abs(j)*14,0xe7a45c);
        r.glow(x-101,260,126,0xf77d2e,.22f);
        for(int j=0;j<32;j++){
            int u=322+j*3,v=142+j;
            r.line(u,v,u+43,v+58+j,0x251b30);
        }
        beam(-10,395,986,27,0x211628,0x72423b);flakes();
    }
    void window(){
        sky(true);flakes();
        for(int x:{0,107,216,343,473,613,749,905})beam(x,22,18,383,0x251827,0x663538);
        for(int y:{174,333})beam(0,y,966,24,0x261c29,0x5d3335);
        for(int i=0;i<6;i++){
            int x=16+i*193;
            for(int d:{-1,1})for(int j=0;j<7;j++){
                r.line(x+j,51,x+187+j,260,0x251d2b);
                r.line(x+j,260,x+187+j,51,0x251d2b);
                r.line(x+j,173,x+187+j,390,0x251d2b);
                if(d==1)r.line(x+j,390,x+187+j,173,0x251d2b);
            }
        }
        r.blend(0,0,960,430,0x0e1427,.45f);
        for(int k=-1;k<=1;k++)beam(0,376+33*k,965,33,0x4b2a32,0x864137);
        for(int k=0;k<12;k++){
            int x=11+int(hash(k,107)%945),y=268+int(hash(k,54)%112);
            r.rect(x-5,y,12,392-y,0x633436);r.rect(x-4,y,7,384-y,0xea9d5c);
            r.rect(x-4,y,3,30,hot);r.line(x,y,x,y-6,0x552a2e);
            for(int i=0;i<19;i++){
                int u=x+int(std::sin(k+t*3)*i/5.f);
                r.rect(u-i/4,y-24+i,2+i/2,1,i<12?red:hot);
            }
            r.glow(x,y-12,53,0xf0763f,.41f);
        }
    }
    void recorder(){
        window();r.glow(442,260,271,0xe05929,.25f);
        // Copper horn widening from the groove near the centre.
        for(int j=0;j<308;j++){
            int x=462+j,cy=236-int(88*std::sin(j/327.f*1.53f));
            int h=14+int(107*std::pow(j/307.f,3.35f));
            for(int y=-h;y<=h;y++){
                float f=y/float(h);
                C c=f<-.95f?sun:f<-.76f?copper:f<-.3f?red:f<-.23f?sun:f<.3f?0x9c512b:f<.54f?0x672f2b:0x3b2530;
                if(j%64<2)c=mix(c,0xffd38a,.45f);
                r.pixel(x,cy+y,c);
            }
        }
        for(int j=-124;j<=124;j++){
            int half=int(57*std::sqrt(1.f-j*j/15400.f));
            r.rect(768-half,150+j,2*half+1,1,sun);
            if(half>6){r.rect(774-half,150+j,2*half-10,1,copper);r.rect(773-half+9,150+j,2*half-16,1,0x482333);}
            if(half>36)r.rect(784-half,150+j,2*half-48,1,shadow);
        }
        beam(174,354,506,42,0x4e2931,0xab6444);
        for(int x:{201,587})beam(x,265,56,103,0x724232,sun);
        Relief plate(r,g,435,263,9,0,false);plate.recorder();
        for(int i=0;i<3;i++){
            int x=212+i*50,y=351;
            r.circle(x,y,17,shadow);r.circle(x,y-2,14,copper);r.circle(x-3,y-5,8,sun);r.circle(x-3,y-2,6,0xaa5131);
        }
        float beat=std::fmod(t*.48f,1.f);
        int k=int(40*beat);
        for(int i=0;i<4;i++){
            int x=838+i*23;
            int dy=bell::shotLength(1,k)*3;
            for(int v=-50-dy;v<=50+dy;v++)if(std::abs(v)%6<3)r.rect(x-v*v/380,161+v,2,1,i%2?sun:ash);
        }
        r.glow(753,167,106,0xff6d30,.24f+bell::shotLength(1,k)*.014f);
    }
    // Large profile, assembled in local two-pixel steps. Warm lantern light
    // catches a cheek and an eye. The marshal wears a closed brass gorget.
    void profile(int ox,int oy,bool marshal){
        struct P {int x,y;};
        auto shape=[&](std::initializer_list<P> points,C shade){
            int top=400,bottom=-400;
            for(auto pt:points){top=std::min(top,pt.y);bottom=std::max(bottom,pt.y);}
            for(int v=top;v<bottom;v++){
                std::array<int,32> cuts{};int n=0;P a=*(points.end()-1);
                for(auto b:points){
                    if((a.y<=v&&v<b.y)||(b.y<=v&&v<a.y))cuts[n++]=a.x+(b.x-a.x)*(v-a.y)/(b.y-a.y);
                    a=b;
                }
                std::sort(cuts.begin(),cuts.begin()+n);
                for(int i=0;i+1<n;i+=2)r.rect(ox+cuts[i]*2,oy+2*v,(1+cuts[i+1]-cuts[i])*2,2,shade);
            }
        };
        auto ln=[&](int x1,int y1,int x2,int y2,C c){r.line(ox+2*x1,oy+2*y1,ox+2*x2,oy+2*y2,c);};
        C deep=marshal?0x232136:0x391d30;
        C cloth=marshal?0x4a3b4b:0x64303e;
        C edge=marshal?0xb26a49:0xa34442;
        C face=marshal?0xa5593b:0xc56540;
        C band=marshal?0xe07d49:0xf59658;
        shape({{-28,-73},{10,-75},{49,-64},{71,-28},{66,24},{42,50},{61,71},{144,109},{179,172},{-108,172},{-98,98},{-21,59},{-26,35},{-54,34},{-59,28},{-57,16},{-66,10},{-54,-12},{-52,-43}},shadow);
        shape({{-28,-59},{9,-62},{48,-40},{48,28},{20,56},{39,77},{-16,99},{-21,38},{-5,21},{-32,32},{-54,32},{-57,27},{-54,16},{-64,10},{-51,-8},{-49,-40}},0x84413a);
        shape({{-48,-42},{-17,-51},{0,-20},{-7,1},{-25,18},{-52,31},{-56,27},{-54,14},{-63,10},{-50,-9}},face);
        shape({{-47,-41},{-22,-43},{-35,-30},{-37,-25},{-48,-22},{-49,-9},{-57,5},{-50,10},{-63,10},{-52,-10}},band);
        shape({{-39,-12},{-23,-9},{-16,-1},{-35,12},{-45,12},{-48,8}},band);
        shape({{-46,-18},{-25,-24},{-13,-18},{-33,-20},{-47,-14}},deep);
        bool blink=std::sin(t*2.1f+.6f)>.986f;
        shape({{-45,-11},{-36,-15},{-27,-12},{-37,blink?-13:-8}},shadow);
        if(!blink){
            ln(-42,-11,-35,-11,0xffcf92);ln(-36,-11,-33,-12,hot);
            r.rect(ox-83,oy-26,6,5,shadow);r.rect(ox-81,oy-26,2,2,0xffedbd);
        }
        ln(-38,-6,-26,-9,copper);ln(-27,-10,-23,-11,copper);
        ln(-41,-5,-30,-4,face);ln(-56,9,-52,10,deep);
        ln(-56,17,-45,17,deep);ln(-47,17,-44,16,deep);ln(-55,19,-50,19,band);
        ln(-56,27,-53,29,band);ln(-45,15,-42,19,copper);
        shape({{-54,-38},{-41,-64},{-14,-74},{20,-68},{48,-47},{59,-14},{52,31},{19,53},{4,24},{8,-3},{0,-19},{-23,-35},{-32,-41}},deep);
        shape({{-35,-40},{-25,-49},{-5,-50},{20,-27},{34,4},{22,28},{17,6},{10,0},{6,-18},{-15,-35}},cloth);
        for(int i=0;i<9;i++){
            int x=7+i*4,y=-31+i*2;
            ln(x-33,y-22,x-3,y,i%3?iron:ash);ln(x-3,y,x+11,y+18,iron);
            ln(x+11,y+18,x+8,y+39,i%3?iron:ash);
        }
        shape({{-41,40},{-16,46},{9,43},{43,25},{56,48},{101,76},{145,91},{173,152},{-107,152},{-94,96},{-57,71}},deep);
        shape({{-41,42},{-17,55},{19,46},{49,34},{42,64},{8,85},{-29,95}},cloth);
        shape({{-94,100},{-37,61},{-28,83},{-65,89},{-36,89},{-23,104},{-99,140}},cloth);
        shape({{17,83},{57,45},{115,87},{151,134},{96,109},{73,106},{54,96},{83,98},{52,81}},cloth);

        if(marshal){
            // Low brow, broken nose, scar tissue and a broad squared jaw.
            shape({{-52,-26},{-19,-29},{-9,-17},{-32,-15},{-47,-5},{-51,-10}},0x673335);
            shape({{-49,-22},{-35,-25},{-20,-24},{-29,-20},{-51,-15}},0x4d2d30);
            shape({{-50,-15},{-42,-13},{-28,-17},{-21,-14},{-32,-10},{-46,-7}},deep);
            ln(-45,-11,-31,-14,0xd1906c);ln(-44,-11,-35,-12,0xe0a27c);
            r.rect(ox-86,oy-25,8,6,shadow);r.rect(ox-86,oy-24,2,2,0xaad5d1);
            shape({{-51,-21},{-47,-17},{-47,-6},{-58,5},{-50,12},{-62,13},{-69,11},{-68,6},{-56,-8}},0x904632);
            shape({{-52,-18},{-50,-16},{-53,-7},{-64,6},{-57,8},{-67,10},{-67,6},{-55,-8}},0xf19b58);
            shape({{-63,12},{-45,8},{-50,14},{-55,15}},0x54252b);
            shape({{-66,21},{-54,10},{-32,17},{-16,14},{-23,32},{-38,46},{-50,49},{-59,42},{-63,31}},0x532e30);
            ln(-62,20,-45,18,0xf59160);ln(-62,21,-43,19,shadow);ln(-62,23,-47,22,0xa9644b);
            ln(-46,-5,-33,-7,0x793939);ln(-42,-4,-31,-5,0x854033);
            ln(-24,-22,-36,3,0xf39a69);ln(-23,-22,-35,4,0x88323a);
            ln(-27,-19,-23,-18,0xe18050);ln(-33,-6,-28,-4,0x743036);
            shape({{-46,14},{-42,4},{-16,-1},{7,-19},{-1,12},{-11,29},{-46,54},{-55,24},{-43,28},{-34,20}},iron);
            shape({{-65,25},{-44,30},{-14,14},{-6,2},{-10,20},{-29,46},{-53,56},{-61,48}},0x575263);
            shape({{-65,25},{-56,26},{-49,32},{-26,24},{-55,49},{-61,47}},0x887276);
            for(int k=0;k<5;k++)ln(-63+k*4,30+k%4,-60+k*4,46+(k%2)*5,k%2?ash:iron);
            for(int i=0;i<7;i++)ln(-38+i*5,24-i*3,-46+i*4,47-i*3,i%2?shadow:mid);
            shape({{-57,-34},{-48,-62},{-26,-78},{4,-83},{38,-76},{61,-53},{67,-18},{59,16},{17,34},{12,-18},{-30,-39}},0x151b30);
            shape({{-56,-38},{-42,-62},{-20,-76},{4,-77},{32,-73},{-4,-62},{-21,-32}},0x3c374a);
            for(int i=0;i<3;i++){
                ln(-56,-34+i,-26,-39+i,sun);ln(-26,-39+i,16,-22+i,copper);ln(16,-22+i,23,25+i,copper);
                ln(23,25+i,57,9+i,edge);ln(-46,54+i,-24,81+i,copper);ln(-24,81+i,56,42+i,sun);
            }
            for(int i=0;i<4;i++)ln(-12+i,-78,-33+i,-38,ash);
            for(int j=0;j<5;j++){
                ln(-27+j,-41,3+j,-78,0x8a6963);
                ln(3+j,-78,42+j,-68,0x754d46);
                ln(42+j,-68,64+j,-49,iron);
                ln(64+j,-49,63+j,-13,mid);
            }
            for(int k=0;k<5;k++){
                ln(-13+k,-42,7+k,-56,k%2==0?iron:ash);
                ln(7+k,-56,19+k,-44,k%2?copper:ash);
                ln(19+k,-44,29+k,-49,iron);
            }
            for(int i=0;i<5;i++){
                r.circle(ox+41+i*15,oy+36-i*6,5,shadow);
                r.circle(ox+40+i*15,oy+34-i*6,3,edge);
                r.circle(ox+40+i*15,oy+33-i*6,1,sun);
            }
            for(int i=1;i<=7;i++){
                ln(49+i*5,61+i*3,32+i*5,80+i*3,i%2?ash:iron);
                ln(32+i*5,80+i*3,50+i*5,116+i*3,i%2?iron:edge);
            }
        }else{
            shape({{-62,-28},{-53,-52},{-30,-72},{-1,-81},{37,-74},{64,-61},{78,-33},{97,26},{83,34},{105,68},{70,59},{49,70},{31,42},{24,-21},{4,-44},{-25,-50}},0x52243a);
            shape({{-62,-30},{-48,-59},{-12,-79},{28,-75},{62,-59},{77,-23},{84,23},{70,31},{62,-4},{45,-25},{31,-28},{13,-48},{-17,-52}},0x8f3542);
            shape({{-62,-28},{-51,-56},{-15,-76},{16,-75},{46,-65},{26,-66},{5,-62},{31,-48},{-17,-56}},0xbe5046);
            for(int j=0;j<6;j++){
                ln(-58,-32-j,-21,-48-j,j==5?sun:edge);ln(-21,-48-j,7,-42-j,j==5?sun:edge);
                ln(7,-42-j,29,-20-j,j==5?copper:edge);
                ln(29+j,-20,39+j,32,j==1?sun:copper);
            }
            for(int i=0;i<8;i++){
                ln(51+i*2,-20,63+i*3,16,i%2?cloth:mid);ln(63+i*3,16,60+i*3,25,i%2?cloth:mid);
            }
            for(int i=0;i<8;i++)ln(-51+i,-35,-36+i,-44,i%2?ash:sun);
            ln(18,2,12,23,hot);diamond(r,ox+23,oy+52,8,sun);diamond(r,ox+23,oy+52,4,0x716671);
            ln(-46,-19,-33,-27,mid);ln(-32,-27,-18,-19,mid);
            ln(-39,-5,-32,-6,0xffab74);
            r.rect(ox-85,oy-15,4,3,hot);
            if(t>1.4f){
                int y=oy-12+int(32*std::min(1.f,(t-1.4f)/2.7f));
                r.line(ox-81,oy-12,ox-80,y,0xeeb08b);
                r.rect(ox-81,y,4,5,0xffdeaf);
            }
            ln(-42,43,-31,78,red);ln(-40,45,-31,70,hot);
            for(int i=0;i<3;i++)ln(-91+i,99,-42+i,67,i?sun:edge);
            ln(-21,108,22,83,sun);ln(22,83,51,53,copper);
            ln(-21,110,22,85,edge);ln(22,85,51,55,edge);
        }
        r.circle(ox-48,oy+167,18,shadow);r.circle(ox-48,oy+167,15,edge);
        r.circle(ox-48,oy+167,12,mid);diamond(r,ox-48,oy+167,8,sun);
    }
    void mother(){
        window();
        r.blend(0,0,960,410,0x150f1b,.27f);
        Relief record(r,g,288,328,6,0,false);record.recorder();
        beam(-8,39,96,390,0x24192a,0x492137);
        chain(121,0,14);
        profile(633,211,false);
        r.glow(473,218,165,0xff662e,.27f);
        // Hinge of the listening trumpet, then the hand gripping its switch.
        for(int j=0;j<7;j++)r.line(261+j,242,427+j,242,j<3?copper:sun);
        for(int j=0;j<65;j++){
            int w=int(5+42*std::pow(j/65.f,2));
            r.rect(421+j,244-w,1,2*w,0x723234);r.rect(421+j,244-w,1,4,sun);
            r.pixel(421+j,245+w,red);
        }
        for(int j=0;j<5;j++){
            int x=374+12*j,y=251+int(4*std::sin(j));
            r.rect(x-1,y-1,16,46,mid);r.rect(x,y,13,39,copper);
            r.rect(x,y,7,33,0xc26541);r.rect(x,y,12,7,sun);
            r.line(x,y+16,x+8,y+14,mid);
        }
        for(int k=0;k<137;k++){
            int u=370+int(k*.54f),w=65+k*2/9;
            r.rect(u,284+k,w,1,0x331c30);
            r.rect(u,284+k,4,1,0x9c423c);
            r.rect(u+4,284+k,9+k/21,1,0x712c3b);
            if(k<13||k==17||k==20)r.rect(u-6,284+k,w+14,1,k%6==0?sun:0x874039);
        }
        r.glow(422,270,83,0xe76328,.2f);
    }
    void underground(){
        for(int y=0;y<442;y++)r.rect(0,y,960,1,mix(0x0d1225,0x164251,y/418.f));
        for(int k=0;k<28;k++){
            int x=k*38-46;
            for(int y=35;y<357;y+=36){
                C c=hash(k,y)%2?0x151f32:0x17283b;
                r.rect(x+(y/36%2)*18,y,36,34,c);
                if(hash(k,y)%5==1)r.line(x,y,x+11,y+25,shadow);
            }
        }
        r.glow(567,134,260,0x146688,.41f);
        for(int x=421;x<776;x+=28){
            r.rect(x,27,11,313,0x183547);r.rect(x,30,4,314,0x467485);
            for(int i=0;i<8;i++)r.rect(x+16,32+(int(hash(x,i)%308)+int(t*(124+i*19)))%306,2,13,0x4f9da5);
        }
        for(int i=0;i<7;i++)beam(392,12+31*i,367,29,0x122031,0x314656);
        for(int x:{401,566,716})beam(x,5,32,260,0x112032,0x346179);
        r.rect(540,109,85,94,shadow);r.rect(544,113,77,86,iron);r.rect(547,116,71,80,mid);
        for(int a:{564,588}){
            r.rect(a,129,14,53,sun);r.rect(a+4,131,9,50,copper);r.line(a+2,130,a+2,180,hot);
        }
        for(int x:{57,326,762,895})beam(x,13,56,368,0x171a2e,0x344052);
        chain(216,0,20);chain(863,0,29);chain(81,0,21);
        for(int j=0;j<32;j++){
            int y=333+j*3;
            r.rect(0,y,960,3,mix(0x296374,0x112032,j/29.f));
            for(int u=0;u<36;u++){
                int x=int(hash(u,j)%998)+int(10*std::sin(t*2+u+j))-26;
                r.rect(x,y,3+int(hash(j,u)%33),1,(u+j)%3?0x41818c:0x0b3047);
            }
        }
        beam(7,311,407,23,0x332032,copper);beam(374,321,412,25,0x152332,0x44738a);
        Relief wheel(r,g,319,225,7,109,false);wheel.toothwheel(0,0,15,18,.3f);wheel.nut(0,0);
        for(int j=0;j<6;j++)r.line(278,130+j,410,264+j,j<2?sun:copper);
        r.glow(515,275,126,0x4ddedc,.4f);
        // A living sluicewright in the present, bent against the wooden wedge.
        SluiceFigure(r,443,315,4,-1,t).draw(false);
        for(int i=0;i<49;i++){
            int x=int(hash(i,11)%318)+418,y=217+int(hash(i,8)%114+int(t*93))%114;
            if(y>214)r.rect(x,y,2,6,0x88c9c5);
        }
        r.glow(449,229,102,0xff883a,.36f);
    }
    void marshal(){
        sky(true);flakes();
        beam(12,340,960,102,0x181a2b,0x5b4a50);
        for(int i=0;i<18;i++)beam(11+57*i,310,36,51,0x231d2c,0x6c4945);
        for(int u:{125,275,791}){
            r.rect(u,33,7,311,0x412131);r.rect(u,36,2,285,copper);
            for(int j=0;j<89;j++){
                int b=54+int(7*std::sin(t*2+j*.051f)),h=112-j/3+(j%9);
                r.rect(u-j,b,1,h,j>65?0x52213d:0x78273b);r.pixel(u-j,b+h-8,sun);
            }
            diamond(r,u-39,100,23,copper);diamond(r,u-39,100,17,0x782738);
        }
        profile(573,211,true);r.glow(450,204,178,0xf18f59,.2f);
        for(int j=0;j<40;j++)r.line(203+j,443,328+j,293,j<4?iron:0x25182a);
        beam(313,264,105,47,0x503039,copper);
        for(int j=0;j<7;j++)r.rect(327+j*12,270,6,34,shadow);
        r.glow(357,281,57,0xe78639,.22f);
    }
    void scene(){
        r.clear(0x090e19);
        switch(s.scene){case 0:alarm();break;case 1:recorder();break;case 2:mother();break;case 3:underground();break;default:marshal();break;}
        r.rect(0,0,960,40,0x060a12);
        for(int y=0;y<106;y++)r.blend(0,305+y,960,1,0x070c16,y/106.f);
        r.rect(0,411,960,129,0x070c16);
        if(!g.reducedMotion&&s.age<.22f)r.blend(0,0,960,540,0x070c16,(.22f-s.age)*3.9f);
    }
    void caption(){
        const auto& f=bell::frame(s.scene);bool zh=g.language==Language::Chinese;
        r.text(31,8,zh?"暮临城    /    第三声钟":"VESPER    /    THE THIRD BELL",0xd69c63);
        for(int i=0;i<bell::cuts;i++){
            int x=477+i*26;r.rect(x,12,22,2,0x394554);
            r.rect(x,12,i<s.scene?22:i==s.scene?int(22*std::clamp(s.age/f.seconds,0.f,1.f)):0,2,Gold);
        }
        auto voice=f.voice.get(g.language);r.text(44,252,voice,Gold);
        int start=52+r.textWidth(voice);
        r.rect(start,258,592-start,1,0x53413e);diamond(r,593,258,2,copper);
        auto lines=wrapped(r,543,f.speech.get(g.language));
        int y=275;
        for(auto& l:lines){r.text(44,y,l,0xffe5bb);y+=16;}
        r.rect(31,321,575,1,0x272839);
        r.text(40,333,zh?"E   下一幕":"E   NEXT",Muted);
        r.centered(333,s.paused?(zh?"空格   继续":"SPACE   PLAY"):(zh?"空格   暂停":"SPACE   PAUSE"),s.paused?Gold:Muted);
        r.text(535,333,zh?"ESC   跳过":"ESC   SKIP",Muted);
    }
};
