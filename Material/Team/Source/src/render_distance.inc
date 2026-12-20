// A separate silhouette is drawn at each depth. All procedural details are
// keyed by world position, so panning never reshuffles a roof, cloud or leaf.
struct Vista {
    using C=uint32_t;
    Renderer& r;
    const Game& g;
    int biome,cx,cy;
    bool forest;
    C night,haze,glint,bough;
    explicit Vista(Renderer& rr,const Game& gg,int landscape=-1):r(rr),g(gg),
        biome(landscape>=0?landscape:g.rooms.empty()?0:g.biome()),cx(int(g.cameraX)),cy(int(g.cameraY)),
        forest(biome==4||biome==6||biome==10||biome==12){
        constexpr C sky[]={ 0x11142e,0x17162e,0x0a1835,0x161536,0x141e2a,0x201332,0x102531,
            0x131d2e,0x0a1034,0x261527,0x0e1c25,0x172636,0x313852};
        constexpr C mist[]={0x818495,0xb06b64,0x418795,0x9a708b,0x718f71,0xb36069,0x5d9176,
            0x6c8180,0x526894,0xb45d38,0x326675,0x76969a,0xdfa06c};
        constexpr C leaves[]={0x924a3a,0x983f34,0x347374,0x84384b,0x476747,0x773245,0x486e4b,
            0x47524a,0x43506b,0x894239,0x3f735e,0x759378,0xc28542};
        night=sky[std::clamp(biome,0,12)];haze=mist[std::clamp(biome,0,12)];
        glint=0xffb86b;bough=leaves[std::clamp(biome,0,12)];
        if(g.save.endingOutcome==4){night=mix(night,0x7e9ca0,.4f);haze=mix(haze,0xe9c78d,.65f);}
        if(g.spirit){night=0x0c0d27;haze=mix(haze,0x4c52a6,.76f);glint=0x8cdce1;bough=0x42628a;}
    }
    void px(int x,int y,C c){r.pixel(x,y,c);}
    void box(int x,int y,int w,int h,C c){r.rect(x,y,w,h,c);}
    void ln(int x,int y,int a,int b,C c){r.line(x,y,a,b,c);}
    float wobble(int x,int w,int seed){
        int i=(x+16384)/w;
        float f=float((x+16384)%w)/w;
        return (hash(i,seed)%1024*(1-f)+hash(i+1,seed)%1024*f)/512.f-1;
    }
#include "render_veil.inc"
    void sky(){
        int yL=134-(cy>=0?cy/4:int(cy*.074f));
        int xL=706-cx/23;
        for(int j=0;j<ScreenH;j++){
            float f=std::clamp((j+cy*.3f+20)/400.f,0.f,1.f);
            C c=mix(night,haze,f*f*(3.f-2.f*f));
            box(0,j,ScreenW,1,c);
        }
        C star=g.spirit?0xafdee6:0xffefc9;
        for(int n=0;n<255;n++){
            unsigned h=hash(n,43);
            int x=int(h%1072)-cx/12;while(x<-16)x+=1072;
            int y=int((h>>16)%276)-cy/8;
            C c=mix(night,star,.28f+.52f*(h%18)/18.f+.08f*std::sin(g.time*1.2f+n));
            px(x,y,c);
            if((h>>17)%23==1){
                for(int d:{-1,1}){px(x+d,y,mix(night,c,.53f));px(x,y+2*d,mix(night,c,.39f));px(x,y+d,mix(night,c,.74f));}
                r.glow(x,y,9,c,.15f);
            }
        }
        r.glow(xL,yL,156,haze,.24f);r.glow(xL,yL,96,star,.115f);
        int rad=biome==12?47:34;
        for(int y=-rad;y<=rad;y++){
            int w=int(std::sqrt(float(rad*rad-y*y)));
            for(int x=-w;x<=w;x++){
                int l=x-10,m=y+9;
                bool dark=(g.save.endingOutcome!=4&&biome!=12&&l*l+m*m<(rad-2)*(rad-2));
                int v=hash((x+70)/5,(y+70)/4)%12;
                C c=dark?mix(night,haze,.34f+v*.003f):mix(star,haze,.13f+.018f*v);
                if(!dark&&(x==w||x==-w))c=star;
                px(xL+x,yL+y,c);
            }
        }
        if(g.spirit)eclipse(xL,yL);
        // Windswept veils of dust above the valley.
        for(int n=-2;n<11;n++){
            int idx=n+cx/1300;
            unsigned s=hash(idx,9);
            int left=n*130-(cx/10)%130-60;
            int y0=87+int(s%153)-cy/5;
            int len=87+int((s>>10)%202);
            C c=mix(haze,night,.53f);
            for(int i=0;i<len;i++){
                int h=int((1.f-std::abs(float(i*2-len)/len))*(8+8*wobble(i,35,idx)+4*wobble(i,10,idx+7)));
                int y=y0-i/19+int(3*wobble(i,37,idx+7));
                r.blend(left+i,y-h,1,h,c,.37f);
                if(h>2)r.blend(left+i,y-h-1,1,1,mix(haze,star,.17f),.32f);
                if(h>3&&i%43>11)r.blend(left+i+6,y+3,1,1,haze,.24f);
            }
        }
    }
    void pinnacle(int x,int base,int w,int h,int seed,C stone,C rim){
        int y=base-h;
        if(y>ScreenH||x<-2*w||x>ScreenW+2*w)return;
        C shadow=mix(stone,night,.31f);
        box(x-w,y,w*2,h,stone);box(x+1,y,w-1,h,shadow);
        box(x-w,y,1,h,rim);
        box(x-w-2,y-3,2*w+4,4,stone);box(x-w-2,y-3,2*w+4,1,rim);
        int spire=10+int(hash(seed,7)%unsigned(w*4));
        for(int j=0;j<spire;j++){
            int t=(w+3)*(spire-j)*(2*spire-j)/(2*spire*spire);
            box(x-t,y-4-j,t+1,1,stone);box(x+1,y-4-j,t,1,shadow);
            if(t>0)px(x-t,y-4-j,rim);
        }
        box(x,y-spire-13,1,16,stone);
        if(hash(seed,4)%3==1){
            for(int j=1;j<16;j++)box(x+j,y-spire-10+j/5,1,5-j/3,stone);
        }
        for(int level=0;level+16<h;level+=21){
            int v=y+7+level;
            box(x-w,v+11,2*w,1,shadow);
            for(int j=-w+3;j<=w-3;j+=6){
                unsigned a=hash(seed+j,level);
                C color=a%4?mix(shadow,night,.23f):mix(stone,glint,.31f+(a%6)*.026f);
                box(x+j,v,2,6,color);px(x+j,v-1,color);
            }
        }
    }
    void pine(int x,int y,int h,C c,int seed){
        box(x-1,y-h,2,h,c);
        for(int i=5;i<h*4/5;i+=4){
            unsigned n=hash(seed,i);
            int span=1+i/5+int(n%3);
            int v=y-h+i;
            for(int d:{-1,1}){
                for(int k=1;k<=span;k++){
                    int a=v+k*2/3-int(hash(seed+k*d,i)%4);
                    box(x+k*d,a,1,2+(span-k)/2,c);
                }
            }
        }
    }
    void ranges(){
        for(int k=0;k<3;k++){
            int scroll=int(cx*(.12f+.17f*k));
            int y0=239+73*k-int(cy*(.21f+k*.22f));
            C dark=mix(night,haze,.48f-.186f*k);
            C light=mix(dark,haze,.23f);
            for(int x=0;x<ScreenW;x++){
                int a=scroll+x;
                int y=y0+int(wobble(a,170,91+k)*49+wobble(a,46,11+k)*24+wobble(a,11,3+k)*5+wobble(a,4,k)*3);
                C rock=mix(dark,night,.15f*wobble(a,50,k+33));
                box(x,y,1,ScreenH-y,rock);
                int stripe=int(5+3*wobble(a,10,11)+3*wobble(a,3,7));
                box(x,y,1,stripe,mix(rock,light,.27f));
                if(k==0&&a%3==1)box(x,y+9,1,int(hash(a,k)%17),mix(rock,light,.14f));
                if(k>0&&a%9==0){
                    C pineColor=mix(rock,night,float(hash(a,k)%18)/140.f);
                    pine(x,y+6,12+int(hash(a,k)%unsigned(14+k*13)),pineColor,a);
                }
            }
            if(k==0||(!forest&&k==1)){
                // Whole keeps with a steep central spire, flanking sentry towers,
                // narrow curtain walls and a hamlet below.
                int spacing=k==0?468:373;
                for(int idx=scroll/spacing-1;idx<(scroll+ScreenW)/spacing+2;idx++){
                    int seed=idx+5*k;
                    int mid=idx*spacing+int(hash(seed,7)%154)+104-scroll;
                    int y=y0+62-int(hash(seed,45)%34);
                    C stone=mix(dark,night,.17f);
                    if(k==0&&(!forest||idx%3==0)){
                        int ht=62+int(hash(seed,23)%41);
                        pinnacle(mid,y+44,17,ht+41,seed,stone,light);
                        pinnacle(mid+29,y+20,8,ht+18,seed+7,stone,light);
                        pinnacle(mid-36,y+25,12,ht+3,seed+13,stone,light);
                        for(int i=-3;i<=3;i++){
                            int off=i*25+6;
                            pinnacle(mid+off,y+52,14,53+int(hash(seed,i+73)%27),seed+i,stone,light);
                        }
                        box(mid-116,y-5,241,72,stone);
                        for(int i=-114;i<=123;i+=7)box(mid+i,y-8,4,4,stone);
                        for(int d:{-1,1})pinnacle(mid+d*109,y+38,8,68,seed+d,stone,light);
                    }else if(!forest){
                        for(int i=-5;i<=4;i++){
                            int off=i*31;
                            int h=32+int(hash(seed,i*17)%49);
                            pinnacle(mid+off,y+36,16,h,seed+i,stone,light);
                        }
                    }
                }
            }
            if(k<2)for(int j=0;j<69;j+=3)r.blend(0,y0+24+j,ScreenW,3,haze,.23f*(1.f-std::abs(34.f-j)/35.f));
        }
    }

    void crown(int x,int y,int size,int seed,C leaf){
        C hi=mix(leaf,glint,.29f),lo=mix(leaf,night,.53f);
        for(int j=-size;j<=size;j++){
            for(int i=-size;i<=size;i++){
                unsigned n=hash(seed+i/3,j/3),q=hash(seed+i,j);
                int dis=i*i+2*j*j;
                if(dis>=size*(size-2)+int(n%unsigned(3*size)))continue;
                if(dis>size*size*3/4&&q%7<3)continue;
                C c=(n>>8)%5==1?mix(leaf,lo,.54f):j>size/5?lo:leaf;
                if(j<0&&n%4==1&&q%9>2)c=hi;
                if(n%7==0&&q%4==1)c=mix(leaf,glint,.12f);
                px(x+i,y+j,c);
            }
        }
    }
    void fronds(int x,int y,int radius,int seed,C leaf,C wood){
        // A willow in the marsh, shorter dry seed chains further uphill.
        const bool longFall=forest||biome==2||biome==8;
        const C newLeaf=mix(leaf,glint,g.spirit?.31f:.17f);
        const C oldLeaf=mix(leaf,wood,.38f);
        float t=g.reducedMotion?1.f:g.time;
        for(int j=-2;j<=2;j++){
            unsigned n=hash(seed,j+8);
            int root=x+(radius*j*4)/11;
            int len=(longFall?15:6)+int(n%(longFall?32:14));
            int old=root;
            float wind=std::sin(t*.61f+float(n%43))*.061f;
            for(int i=0;i<len;i++){
                int a=root+int(std::sin(.22f*i+n%17)*1.34f+i*wind);
                int b=y+i;
                ln(old,b-1,a,b,oldLeaf);old=a;
                if(i%4!=0||i<2)continue;
                int d=(i/4+j)%2?-1:1;
                ln(a,b,a+3*d,b+2,leaf);px(a+d,b+2,oldLeaf);
                if((n+unsigned(i))%5<2)px(a+2*d,b+1,newLeaf);
            }
            if(g.spirit&&n%7==1)px(old,y+len,glint);
        }
    }
    void limb(int x,int y,float angle,int h,int depth,int seed,C wood,C leaves){
        int ex=x+int(std::cos(angle)*h),ey=y+int(std::sin(angle)*h);
        int mid=(x+ex)/2+int(hash(seed,5)%9)-4;
        int hm=(y+ey)/2;
        for(int j=-depth;j<=depth;j++){
            C c=j==-depth?mix(wood,bough,.3f):j>=1?mix(wood,Ink,.36f):wood;
            ln(x+j,y,mid+j,hm,c);ln(mid+j,hm,ex+j/2,ey,c);
        }
        if(depth>=3){
            C rim=mix(wood,bough,.39f);
            int d=hash(seed,3)%2?-1:1;
            ln(x-depth+2,y-2,mid-depth+1,hm+4,rim);
            ln(mid+depth/2,hm,ex+depth/3,ey,mix(wood,Ink,.53f));
            for(int j=1;j<=3;j++){
                int a=x+(mid-x)*j/4,b=y+(hm-y)*j/4;
                ln(a+d,b,a+2*d,b-5,wood);px(a-depth,b,rim);
            }
            if(depth==3&&hash(seed,21)%3==0){
                ln(mid,hm,mid+13*d,hm-6,wood);ln(mid+13*d,hm-6,mid+19*d,hm-14,wood);
                crown(mid+18*d,hm-13,9+int(hash(seed,4)%8),seed+33,leaves);
            }
        }
        if(depth<=1){
            unsigned kind=hash(seed,5)%10;
            if(g.spirit&&kind>=6){
                int len=12+int(hash(seed,6)%27);
                int offset=g.reducedMotion?0:int(std::sin(g.time*.63f+seed%37)*len*.1f);
                ln(ex,ey,ex+offset,ey+len,mix(leaves,glint,.28f));
                diamond(r,ex+offset,ey+len,2,glint);r.glow(ex+offset,ey+len,8,glint,.2f);
            }else if(kind!=0){
                int rad=11+int(hash(seed,21)%15);
                C tone=mix(leaves,haze,float(hash(seed,2)%9)*.012f);
                if((forest||g.spirit)&&kind%3==1)fronds(ex,ey,rad,seed,tone,wood);
                crown(ex,ey,rad,seed,tone);
                if(kind==2||kind==5)crown(ex-rad/2,ey-rad/2,rad/2+3,seed+4,mix(tone,haze,.09f));
            }
            if(hash(seed,7)%4==0){
                ln(ex,ey,ex+7,ey-6,wood);
                ln(ex,ey,ex-3,ey-12,wood);
            }
            return;
        }
        int a=h*(65+int(hash(seed,9)%19))/100;
        float fork=.40f+.22f*wobble(seed,5,4);
        int offset=int(hash(seed,26)%21)-10;
        limb(ex,ey,angle-fork,a*(100+offset)/100,depth-1,seed*3+1,wood,leaves);
        limb(ex,ey,angle+.52f+.31f*wobble(seed,6,3),a*(100-offset)/100,depth-1,seed*3+2,wood,leaves);
    }
    void grove(){
        if(g.rooms.empty())return;
        const Room& map=g.room();
        for(int tx=std::max(2,(cx-180)/16);tx<std::min(map.w-2,(cx+ScreenW+180)/16);tx++){
            unsigned seed=hash(tx,45);
            bool close=(tx==21||tx==42||tx==68)&&map.id==0;
            if(!close&&tx%(forest?7:9)!=2)continue;
            bool occupied=false;
            for(const auto& b:map.buildings)if(!b.buried&&b.x<=tx+1&&b.x+b.width>=tx-1)occupied=true;
            if(occupied)continue;
            int y=6;
            while(y<33&&map.at(tx,y)!=TileKind::Stone)y++;
            if(y>=33||map.at(tx,y-1)!=TileKind::Air)continue;
            int x=tx*16+8-cx;
            if(!forest&&!close&&seed%3==0)continue;
            int floor=y*Tile+8-cy;
            C leaf=mix(bough,night,float(26+int(seed%36))*.01f);
            C timber=mix(0x261a2b,night,.53f);
            int h=(forest?64:49)+int(seed%30);
            for(int j=-3;j<=3;j++)
                ln(x+j,floor-h/3,x+5*j,floor,timber);
            limb(x,floor,-1.47f+float(int(seed%5)-2)*.1f,h,5,tx,timber,leaf);
            if(forest)limb(x,floor-24,-1.87f,h-15,4,tx+10,timber,mix(leaf,haze,.16f));
            if(seed%2==0){
                int dir=seed%3?-1:1;
                int u=x+dir*32,v=floor-h-17;
                ln(x,floor-h*2/3,u,v,timber);ln(x,floor-h*2/3+1,u,v+1,timber);
                ln(u,v,u,v+27,timber);
                box(u-2,v+25,5,7,glint);box(u-3,v+23,7,2,timber);box(u-3,v+32,7,2,timber);
                r.glow(u,v+30,24,glint,.29f);
            }
        }
    }
#include "render_depths.inc"
    void draw(){
        if(cy<527){sky();if(g.spirit)shoal();ranges();grove();}
        depths();
        for(int n=0;n<103;n++){
            unsigned s=hash(n,biome+51);
            int x=(int(s%1080)-int(cx*.74f)+int(6*std::sin(n+g.time*.4f)))%1080;if(x<0)x+=1080;
            int y=(int((s>>10)%630)-cy+int(g.time*(3+n%6)))%630;if(y<0)y+=630;
            C c=mix(night,y+cy>=500?0x94eae2:glint,.43f+.26f*std::sin(g.time*1.9f+n));
            px(x,y,c);if(n%9==0)r.glow(x,y,6,c,.17f);
        }
    }
};
