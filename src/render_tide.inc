// A moving skeleton and its living echo share one vertebral curve. Neither
// crosses the foreground collision rim. Scale is in pixels, time in seconds.
struct WhaleArt {
    Renderer& r;
    using C=uint32_t;
    float time;
    bool echo;
    C ink=0x0f1a2d,shine=0x86d8c7,bone=0x9e8970;
    WhaleArt(Renderer& paint,float t,bool soul):r(paint),time(t),echo(soul){}
    void band(int x,int y,int u,int v,int w,C high,C low){
        bool vertical=std::abs(x-u)<std::abs(y-v);
        for(int j=-w;j<=w;j++){
            int a=vertical?j:0,b=vertical?0:j;
            r.line(x+a,y+b,u+a,v+b,j==-w?high:j==w?ink:low);
        }
    }
    // The skull, jaw, eyes, flippers, lumbar spine and lobes of the fluke
    // have independent silhouettes. Smaller drift keeps the head readable.
    void draw(int nose,int level,int length,bool freed){
        if(nose+length+150<0||nose>ScreenW+40||level<-175||level>ScreenH+155)return;
        float scale=length/350.f,t=time*.87f;
        auto x=[&](int i){return nose+int(i*scale);};
        auto y=[&](int i){
            float u=i/350.f;
            return level+int(scale*(-14*std::sin(u*2.9f)+u*u*39*std::sin(t-u*3.8f)+6*std::sin(.51f*t)));
        };
        auto top=[&](int i){
            float f=std::clamp(i/350.f,0.f,1.f);
            float k=std::clamp(i/126.f,.0f,1.f);
            return scale*(std::sqrt(k*(2-k))*54.f*(1-f*f)-1.9f);
        };
        auto bottom=[&](int i){
            float f=i/350.f;
            return scale*(3+35*std::sqrt(std::clamp(i/74.f,0.f,1.f))*(1-f*f)*(1-f*.5f));
        };
        C pearl=freed?0xffdea0:echo?0x96ebd7:0xc39876;
        C line=echo?0x44899d:0x796d61,gloom=echo?0x244968:0x48404a;
        if(echo)r.glow(x(175),level,int(201*scale),0x61cfe5,.17f);
        int tailX=x(344),tailY=y(344);
        for(int dir:{-1,1}){
            int lastX=tailX,lastY=tailY;
            float angle=.64f*std::sin(t-3);
            for(int i=0;i<83;i++){
                float a=i/82.f;
                int u=tailX+int((i*(dir<0?.53f:.93f)+17*std::sin(a*3.14159f))*scale);
                int v=tailY+int((dir*(i*.77f+.24f*i*std::cos(a*3))+i*angle*.3f)*scale);
                int w=std::max(1,int((4*(1-a)+10*std::sin(a*3.14159f))*scale));
                if(echo)band(lastX,lastY,u,v,w,line,i>63?0x376482:gloom);
                else if(i%12!=0)band(lastX,lastY,u,v,2,bone,0x4c4346);
                if(echo&&(i+9)%8==0)r.line(u,v-w/2,u+w*dir,v+dir*w/3,0x68b5bc);
                lastX=u;lastY=v;
            }
        }
        for(int i=2;i<=350;i++){
            int xx=x(i),a=y(i)-int(top(i)),b=y(i)+int(bottom(i));
            int w=std::max(1,x(i+1)-xx+1);
            int split=y(i)+int(bottom(i)*.25f);
            if(echo){
                float f=i/350.f;
                C c=mix(0x23354f,0x31657c,.44f+.46f*std::sin(f*5.6f));
                if(i>=222&&i<=265){
                    int crest=int((1-std::abs(i-250)/28.f)*std::max(0,26-std::abs(i-251))*scale);
                    r.rect(xx,a-crest,w,crest+4,0x2a5274);r.pixel(xx,a-crest,line);
                }
                r.rect(xx,a,w,b-a+1,ink);r.rect(xx,a,w,split-a,c);
                r.rect(xx,a,w,2,line);
                if(split>a+8)r.rect(xx,a+2,w,4,mix(c,line,.5f));
                r.rect(xx,split,w,b-split,mix(line,0x345171,.25f+f*.47f));
                if(i<=213)for(int k=1;k<=4;k++){
                    int v=y(i)+int(bottom(i)*k*.214f+2*std::sin(i*.045f));
                    r.rect(xx,v,w,1,k==1?ink:k==4?0x76aaa6:0x345574);
                }
                for(int j=0;j<3;j++){
                    unsigned h=hash(i,j+32);
                    int v=a+4+int((h>>7)%std::max(2,split-a-5));
                    if(h%3==1)r.rect(xx,v,w+(h%4==1),1,mix(c,line,.67f));
                    if(h%17==2)r.pixel(xx,v,shine);
                }
                if(i%5==0)r.pixel(xx,a-1,pearl);
            }else if(i<111){
                int cleft=int(7*scale*std::sin(i*.023f));
                int mid=y(i)+cleft;
                C shade=mix(0x48404a,0x745e50,.6f+.23f*std::sin(i*.52f));
                r.rect(xx,a,w,mid-a,shade);
                r.rect(xx,a,w,3,bone);
                r.rect(xx,a+3,w,4,mix(bone,shade,.46f));
                r.rect(xx,b-6,w,6,shade);r.rect(xx,b-7,w,2,bone);
                if(i%3==1&&i<79)r.rect(xx,mid,w,std::max(0,(b-mid-6)*2/3),0x7e6758);
                if(hash(i,22)%11==0)r.rect(xx,a+5,1,7,0x9e8170);
            }
        }
        // Spine and the descending pleural ribs. In the other realm the
        // bones turn into the faint moving bands of a living humpback.
        if(!echo)for(int i=96;i<=345;i+=9){
            int v=y(i)-int(top(i)*.66f);
            int w=std::max(2,int((7-i*.011f)*scale)),u=x(i);
            r.circle(u,v,w+1,ink);r.circle(u,v,w,gloom);r.circle(u-1,v-2,w-1,0x716256);
            r.line(u-w,v-w+1,u+w-2,v-w+1,bone);
            if(i%18==6)band(u,v-2,u+3,v-w-8,1,bone,0x695955);
        }
        for(int i=0;i<14;i++){
            int base=108+11*i;
            int u=x(base),v=y(base)-int(top(base)*.65f);
            int h=int((top(base)*.56f+bottom(base))*(1-i*.019f));
            int last=u,lastY=v;
            for(int k=0;k<=h;k++){
                float a=k/float(std::max(1,h));
                int bend=int((22*a-22*std::sin(a*3.14f))*scale);
                int xx=u+bend;
                if(!echo)band(last,lastY,xx,v+k,std::max(1,3-k/21),bone,0x675853);
                else if(k%8==1&&a<.6f)r.rect(xx,v+k,2,1,0x528e9f);
                last=xx;lastY=v+k;
            }
            if(!echo&&i%3==0){
                int z=11+int(hash(i,3)%26);
                r.line(last,lastY,last,lastY+z,0x7b6150);diamond(r,last,lastY+z,3,0xc3865d);
                r.glow(last,lastY+z,19,0xefaa6f,.21f);
            }
        }
        for(int i=0;i<=104;i++){
            float a=i/104.f;
            int u=x(128+i),v=y(128)+int((7+i*.43f+19*std::sin(a*2.f)+a*a*20*std::sin(t-1))*scale);
            int w=int((3+17*std::sin(a*3.14159f))*(1-a*.43f)*scale);
            if(echo){
                r.rect(u,v-w,2,2*w+1,ink);r.rect(u,v-w,2,w*2,gloom);
                r.pixel(u,v-w,line);r.pixel(u,v+w-1,0x64bac1);
                if((i+1)%7==0)r.line(u-5,v-2,u+3,v+w/2,line);
            }else if(i<67)r.rect(u,v,2,4,i%9==0?gloom:bone);
        }
        int eyeX=x(82),eyeY=y(82)-int(6*scale);
        r.circle(eyeX,eyeY,9,ink);r.circle(eyeX,eyeY,7,gloom);
        r.circle(eyeX-1,eyeY,5,ink);
        if(echo||freed){
            r.glow(eyeX,eyeY,29,pearl,.39f);r.circle(eyeX-1,eyeY,3,pearl);
            r.pixel(eyeX-2,eyeY-1,White);r.rect(eyeX,eyeY-2,1,4,ink);
            for(int j=0;j<7;j++){
                int u=x(89+j*35),v=y(89+j*35)-int(top(89+j*35)*.66f);
                diamond(r,u,v,3,ink);diamond(r,u,v,2,pearl);r.glow(u,v,15,pearl,.29f);
            }
        }
        if(echo)for(int i=0;i<7;i++){
            float a=std::fmod(time*.30f+i*.157f,1.f);
            int u=x(62)+int(25*std::sin(i+time*.38f)),v=y(62)-44-int(a*55);
            r.circle(u,v,2,0x244969);r.pixel(u-1,v-2,shine);
        }
    }
};
struct TideArt {
    using C=uint32_t;
    Renderer& r;
    const Game& g;
    int cx,cy;
    float t;
    TideArt(Renderer& rr,const Game& gg):r(rr),g(gg),cx(int(g.cameraX)),cy(int(g.cameraY)),t(g.reducedMotion?.3f:g.time){}
    bool near()const{return g.roomId==0&&g.room().h==tide::mainlandDepth&&cy+ScreenH>1190;}
    void bubbles(int x,int y,int h,int seed,int count){
        for(int j=0;j<count;j++){
            unsigned v=hash(seed,j);
            int u=x+int(v%65)-32+int(6*std::sin(t+j));
            int z=y-((int((v>>10)%h)+int(t*(7+v%37)))%h);
            r.pixel(u,z,0x689693);r.pixel(u+1,z-1,0x94dfd9);
            if(v%4==0){r.pixel(u,z+1,0x407693);r.pixel(u+2,z+1,0x789baa);r.pixel(u+1,z+2,0x345271);}
        }
    }
    void deep(){
        if(!near())return;
        constexpr C tides[]={0x16555f,0x5a434b,0x203c68,0x52385d,0x743734,0x34273e,0x465c43};
        for(int d=std::max(0,cx/1280);d<std::min(7,(cx+ScreenW)/1280+1);d++){
            int origin=d*1280-cx;
            bool live=g.spirit;
            int floor=1660-cy;
            C haze=live?mix(tides[d],0x254888,.5f):tides[d];
            C moon=live?0x5fceb9:0xe5b276;
            int start=std::max(0,origin),end=std::min(origin+1280,ScreenW);
            int head=1350-cy;
            for(int i=std::max(0,head);i<std::min(ScreenH,floor+185);i++){
                float band=.72f-.0025f*std::abs((head+195)-i);
                r.blend(start,i,end-start,1,haze,std::max(.17f,band));
            }
            underGlass(r,g,d,haze);
            for(int j=0;j<20;j++){
                unsigned z=hash(j,d*12+5);
                int ix=origin+((int(z%1250)-int(t*(j%3+7)))%1250+1250)%1250;
                int iy=floor-32-int((z>>7)%97)+int(3*std::sin(j+t*1.7f));
                int span=4+j%4;
                for(int k=-span;k<=span;k++){
                    int w=(span-std::abs(k))/2;
                    r.rect(ix+k,iy-w,1,2*w+1,mix(0x132337,moon,.23f));
                }
                r.pixel(ix-span+2,iy,moon);
                r.line(ix+span,iy,ix+span+3,iy+2,moon);r.line(ix+span,iy,ix+span+3,iy-2,moon);
            }
            bubbles(origin+296,1612-cy,366,d,42);
        }
    }
    void links(){
        if(!near())return;
        for(int d=std::max(0,cx/1280);d<std::min(7,(cx+ScreenW)/1280+1);d++){
            int origin=1280*d-cx,u=origin+296,v=1280-cy;
            if(v>-52&&v<ScreenH+24){
                if(g.room().at(d*80+18,80)==TileKind::Stone){
                    C pearl=g.spirit?0x98ffff:0xffdfa3;
                    r.glow(u,v-7,56,pearl,.21f);
                    for(int j=-4;j<=4;j++){
                        int x=u+5*j,y=v-16+std::abs(j)*2;
                        for(int i=-2;i<=2;i++)r.line(u,v+7,x+i,y+std::abs(i),mix(pearl,Ink,.23f+std::abs(i)*.21f));
                        r.pixel(x,y,White);
                    }
                    r.circle(u,v,6,0x354457);r.circle(u,v-2,4,pearl);r.circle(u-1,v-3,2,White);
                    for(int i=-3;i<=3;i++)r.line(u+7*i,v+1,u+6*i,v+6,pearl);
                    for(int k=0;k<3;k++){
                        int y=v-21-(k*6);
                        r.line(u-4,y,u,y+4,pearl);r.line(u+4,y,u,y+4,pearl);
                    }
                }else bubbles(u,v+74,116,d,23);
            }
            int lamps=tide::lamps(d),x[7]{},y[7]{};
            for(const auto& a:g.room().objects)if(a.kind==ObjectKind::BellShell&&a.id/8==d){
                x[a.id%8]=int(a.x)-cx;y[a.id%8]=int(a.y)-cy-39;
            }
            if(tide::solved(g.save.song,d))continue;
            for(int i=0;i<lamps;i++){
                int toggle=tide::chord(d,i,g.spirit);
                for(int j=i+1;j<lamps;j++)if(toggle&(1<<j)){
                    C c=g.spirit?0x7de2e7:0xf6b470;
                    int w=x[j]-x[i],amp=25+11*(j-i);
                    if(w<=0)continue;
                    for(int k=0;k<=w;k++){
                        float f=k/float(w);
                        int waveY=y[i]+int((y[j]-y[i])*f-amp*4*f*(1-f));
                        int a=x[i]+k;
                        r.pixel(a,waveY+1,Ink);r.pixel(a,waveY,mix(c,Ink,.29f));
                        if((k+int(t*31))%42==4)diamond(r,a,waveY,2,c);
                        if((k+int(t*31))%42>=38)r.pixel(a,waveY-1,c);
                    }
                }
            }
        }
    }
    void relic(const Object& a,int x,int y){
        bool lamp=a.kind==ObjectKind::BellShell;
        int d=lamp?a.id/8:a.id;
        bool freed=tide::solved(g.save.song,d);
        C metal=0xb18357,pearl=g.spirit?0x9fd3ea:0xf5d491;
        if(lamp){
            int i=a.id%8;
            bool on=tide::lights(g.save.song,d)&(1<<i);
            C c=on?0xffde8b:0x678196;
            for(int k=-14;k<=14;k++){
                int h=4+(14-std::abs(k))/3;
                r.rect(x+k,y-h,1,h,0x1a2635);r.pixel(x+k,y-h,metal);
            }
            for(int dir:{-1,1}){
                for(int k=0;k<33;k++){
                    int u=x+dir*int(9-3*std::sin(k*.18f));
                    r.rect(u-2,y-k-7,4,1,Ink);r.rect(u-1,y-k-7,2,1,k%6?metal:pearl);
                    if(k%9==2)r.line(u,y-k-8,u+dir*5,y-k-12,0xa5906c);
                }
            }
            r.rect(x-2,y-29,5,25,0x3b4248);r.rect(x,y-25,1,18,c);
            for(int j=12;j>0;j--){
                r.circle(x,y-38,j,j>=10?Ink:j==9?metal:j==8?Ink:on?0xc27338:0x29334a);
            }
            if(on)r.glow(x,y-38,46,c,.45f);
            diamond(r,x,y-39,6,c);diamond(r,x,y-39,3,on?White:Ink);
            diamond(r,x,y-56,4,Ink);diamond(r,x,y-56,2,on?c:0x566078);
            if(on)for(int k=0;k<8;k++)r.pixel(x+int(10*std::sin(k*9+t)),y-40-(k*43+int(t*11))%36,pearl);
            r.text(x-2,y-24,std::to_string(i+1),on?White:Muted);
        }else if(a.kind==ObjectKind::TideReader){
            // The ferryman's unclaimed boat, a patched sail and her signal bell.
            // The boat is hauled out on sleepers above the strand. Only the
            // pennant moves in the wind. The keel stays seated on the skid.
            for(int dir:{-1,1}){
                int u=x+dir*26;
                r.rect(u-4,y-5,8,6,0x513c40);r.line(u-3,y-4,u+2,y-4,metal);
                for(int k=-2;k<=3;k++)r.line(u-dir*11,y-2+k,u+dir*5,y-15+k,k==0?0xd09d61:k==-2?0x211b2e:0x674534);
                r.rect(u-3,y-7,7,3,0x3d3338);r.pixel(u,y-6,0xde965f);
            }
            r.rect(x-34,y-3,68,3,0x47333e);r.rect(x-31,y-4,62,2,metal);
            int bollard=x-45;
            r.rect(bollard-4,y-26,8,26,0x422d32);r.rect(bollard-3,y-24,2,23,0xa77451);
            r.rect(bollard-6,y-26,12,3,metal);
            for(int k=0;k<3;k++)r.line(bollard-4,y-18+k*2,bollard+4,y-20+k*2,0xe0b778);
            r.line(bollard,y-17,x-28,y-19,0xf0c88e);
            y-=4;
            r.rect(x-19,y-67,3,65,0x633f33);
            for(int k=0;k<21;k++){
                int v=y-67+int(2*std::sin(k*.22f-t*2));
                r.rect(x-16+k,v,1,7-k/3,g.spirit?0x589a9e:0xae4a41);
                r.pixel(x-16+k,v,g.spirit?pearl:Gold);
            }
            r.line(x-18,y-70,x-18,y-60,metal);
            for(int k=0;k<39;k++){
                int w=int(std::sqrt(float(k+1))*4);
                int u=x-23+int(std::sin(k*.081f+t*.31f)*2);
                r.rect(u-w,y-64+k,w,1,k%12==0?0xa25641:k<7?0xd8865e:0xd5ae7c);
                r.pixel(u-w,y-64+k,0x775944);
            }
            r.line(x-18,y-67,x+25,y-12,0x896c58);
            for(int k=0;k<13;k++){
                int w=34-k-k*k/15;
                r.rect(x-w,y-13+k,2*w,1,k%4==0?0x98734e:0x533333);
                r.pixel(x-w,y-14+k,metal);
            }
            for(int dir:{-1,1}){
                for(int k=0;k<9;k++)r.rect(x+dir*(29+k),y-13-k*k/10,3,5,0x956343);
            }
            auto& song=g.save.song;
            bool here=song.port==d;
            if(song.reply==5){
                for(int i=0;i<7;i++){
                    int u=x-14+i*5,v=y-62+i*6;
                    r.line(u-2,v,u,v+4,i==d?Gold:pearl);
                    r.line(u+2,v,u,v+4,i==d?Gold:pearl);
                    r.rect(u-1,v,3,3,i==d?Gold:0x55978c);
                }
            }
            // One long stroke, then the pair. The clapper leads the rim.
            float phase=std::fmod(t,3.2f);
            int beat=phase<.54f||std::abs(phase-.96f)<.12f||std::abs(phase-1.28f)<.12f;
            auto shipbell=[&](int x0,int y0,bool swinging){
                int dir=swinging?(beat?1:-1):0;
                int v=y0-11;
                int a=x0-dir*2;
                r.line(a,v-7,a,v,0x77503d);r.line(a+1,v-7,a+1,v,0xffdc96);
                r.circle(a,v-2,2,0xd99b55);r.pixel(a,v-2,0x58343a);
                for(int k=0;k<10;k++){
                    int u=a+dir*k/4,w=k<2?2+k:k<6?4:k-1;
                    r.rect(u-w-1,v+k,2*w+3,1,0x251b30);
                    r.rect(u-w,v+k,2*w+1,1,k==1||k==7?0xfad385:k==9?0xa0593a:0xbd6e36);
                    r.rect(u-w+1,v+k,w/2,1,k==7?0xfff6be:0xefab57);
                    if(k>=3&&k!=7)r.rect(u+w-2,v+k,2,1,0x88433a);
                }
                r.circle(x0-dir*3,y0,2,0x612e30);r.pixel(x0-dir*3,y0-1,Gold);
                r.line(x0-8,y0-3,x0+8,y0-3,0xffde97);
                if(swinging&&beat){
                    for(int side:{-1,1}){
                        r.line(x0+side*8,v+4,x0+side*10,v+2,pearl);
                        r.line(x0+side*11,v+6,x0+side*13,v+6,pearl);
                    }
                    r.glow(x0,y0-4,20,g.spirit?pearl:Gold,.35f);
                }
            };
            if(here&&!g.spirit){
                Figure old{r,x+11,y-11,1,-1};
                old.person(1,t,false,false);
                // Tarred cap, a grey beard, patched oilskin, a work lamp.
                old.bead(0,31,7,3,0x392637);
                old.bead(0,32,6,2,0x93443c);old.patch(-6,30,15,2,0x62332b);
                old.patch(0,30,9,1,Gold);old.patch(-6,23,2,6,0xbcb2a5);
                for(int i=-5;i<=5;i++)old.patch(i,17+std::abs(i)/2,1,6-std::abs(i)/2,i%2?0xdac69f:0xb0a297);
                old.patch(3,22,4,2,0xa76e58);old.pin(4,25,Ink);
                old.patch(-7,12,3,4,0xcd7739);old.pin(-6,14,Gold);
                old.thread(-11,0,-14,30,0x956549);
                old.patch(-15,23,3,5,0xefa744);old.patch(-14,24,2,3,White);
                r.glow(x+25,y-36,27,0xf38c53,.26f);
                old.thread(3,11,10,13,0xdaad76);
                old.bead(10,13,2,2,0xf0b27a);
                shipbell(x-2,y-16,song.reply!=5);
                if(song.reply==5){
                    r.line(x-18,y-46,x-9,y-46,metal);
                    r.line(x-9,y-46,x-9,y-42,metal);
                    r.rect(x-13,y-42,9,12,0x512d35);
                    r.rect(x-12,y-40,7,7,0xde793b);
                    r.rect(x-11,y-39,4,5,0xffedb1);
                    r.line(x-13,y-33,x-5,y-33,Gold);
                    r.glow(x-9,y-37,37,Gold,.41f);
                }
                return;
            }
            if(!g.spirit){
                r.rect(x+19,y-41,4,29,0x593438);r.rect(x+20,y-40,1,25,metal);
                r.rect(x+3,y-40,23,3,0x875239);r.line(x+12,y-37,x+19,y-30,metal);
                r.line(x+7,y-38,x+7,y-31,Gold);
                shipbell(x+7,y-16,!freed);
                r.glow(x+7,y-20,24,Gold,.33f);return;
            }
            if(song.port>=0&&!here){
                r.glow(x+7,y-30,32,Teal,.35f);
                for(int i=0;i<8;i++)r.rect(x+7-i,y-22-i,1+2*i,1,i<3?0x55958c:0x9ddbc5);
                r.line(x+7,y-30,x+7,y-39,0x6d9787);
                for(int i=0;i<8;i++)r.rect(x+8,y-32-i,8-i,1,0xe0e9c3);
                return;
            }
            r.glow(x+10,y-26,42,Teal,.23f);
            int u=x+10;
            for(int k=0;k<7;k++){
                int v=(int(t*9)+k*7)%39;
                r.pixel(u+int(std::sin(k*1.8f+t)*15),y-13-v,v>28?0x85cfdf:0x3196a2);
            }
            r.circle(u,y-34,9,Ink);r.circle(u,y-34,7,0x283140);
            for(int k=0;k<15;k++)r.rect(u-k/2-2,y-26+k,6+k,1,k%6?0xa14338:0xf5aa68);
            r.rect(u-4,y-34,10,7,0xa6ddd3);r.rect(u-3,y-33,2,3,Ink);r.rect(u+3,y-33,2,3,Ink);
            r.rect(u-8,y-38,16,2,0xa83c36);
            r.circle(u-8,y-34,3,0xe69463);r.circle(u+8,y-34,3,0xe69463);
            r.line(u+3,y-22,u+12,y-32,pearl);
            shipbell(u+14,y-16,song.reply!=5);
            if(freed)r.glow(x,y-24,43,pearl,.23f);
            if(here&&song.reply==5)for(int i=0;i<3;i++){
                int u0=u+13+i*5,v=y-34-(int(t*9)+i*8)%25;
                r.rect(u0,v,2,2,pearl);r.line(u0+2,v,u0+2,v-5,pearl);
                r.pixel(u0+3,v-4,Gold);
            }
        }else{
            bubbles(x,y,182,a.id,53);
            for(int dir:{-1,1})for(int k=0;k<79;k++){
                int u=x+int(dir*(15+5*std::cos(.07f*k)));
                int w=std::max(1,6-k/16);
                r.rect(u-w,y-k,2*w+1,1,0x304758);r.pixel(u-w,y-k,0x98beac);
                if(k%11==0)r.line(u,y-k,u+dir*6,y-k-8,pearl);
            }
            for(int k=0;k<3;k++){
                int v=y-30-k*13-int(2*std::sin(t*1.7f));
                r.line(x-6,v,x,v-6,Teal);r.line(x+6,v,x,v-6,Teal);
            }
            r.glow(x,y-51,58,Teal,.3f);
        }
    }
};
