// Pixel workshop. The coordinates used for the floor boards and stairs are the
// same ones used by the collision builder. Only the distant skyline has parallax.
// Houses with a district-specific silhouette are finished in the same
// pass as their elevated walks. Cellars and side rooms keep their own roofs.
bool localRoof(const Game& g,const Building& site){
    if(g.roomId||site.buried||!loft::enabled(g.room()))return false;
    switch(site.x){
        case 29: case 103: case 258: case 299: case 343: case 373: case 423: case 460: case 509:return true;
        default:return false;
    }
}
struct Town {
    Renderer& r;
    const Game& game;
    using C=uint32_t;
    using S=Structure;
    int cx,cy;
    C lamp,brass,slate,trim,tile,shingle,plank,loom;
    explicit Town(Renderer& rr,const Game& gg):r(rr),game(gg),cx(int(gg.cameraX)),cy(int(gg.cameraY)){
        palette(S::Inn);
    }
    void palette(S kind){
        bool hot=kind==S::Foundry||kind==S::Inn||kind==S::Cottage;
        bool glass=kind==S::Conservatory||kind==S::Observatory;
        lamp=game.spirit?0x86eade:glass?0x90ddc1:hot?0xffb658:0xfac87f;
        brass=game.spirit?0x8ba6ad:0xb38150;
        slate=hot?0x413438:glass?0x243e41:0x353849;
        trim=hot?0x8e6650:glass?0x668f81:0x717389;
        tile=kind==S::Cathedral?0x4d304d:hot?0x6b3535:glass?0x225454:0x2f4256;
        shingle=kind==S::Cathedral?0x9c6172:hot?0xb55e40:glass?0x5c9983:0x58687b;
        plank=hot?0x664138:0x493b3d;
        loom=game.spirit?0x356371:kind==S::Library?0x2b6260:kind==S::Fortress?0x752d42:0x743842;
        if(game.spirit){slate=mix(slate,0x292547,.54f);tile=mix(tile,0x243253,.6f);trim=mix(trim,0x7f79aa,.4f);shingle=mix(shingle,0x537e9b,.6f);}
    }
    void px(int x,int y,C c){r.pixel(x,y,c);}
    void box(int x,int y,int w,int h,C c){r.rect(x,y,w,h,c);}
    void ln(int x1,int y1,int x2,int y2,C c){r.line(x1,y1,x2,y2,c);}
    void dot(int x,int y,int rad,C c){r.circle(x,y,rad,c);}
    void halo(int x,int y,int radius,C c,float amount){r.glow(x,y,radius,c,amount);}
    void timber(int x,int y,int w,int h,C color){
        box(x-1,y-1,w+2,h+2,0x100f1a);box(x,y,w,h,color);
        box(x,y,w,1,mix(color,trim,.7f));box(x,y,1,h,mix(color,trim,.46f));
        if(w>h)box(x,y+h-2,w,2,mix(color,Ink,.55f));else box(x+w-2,y,2,h,mix(color,Ink,.55f));
    }
    void arch(int mid,int y,int half,int h,C color){
        box(mid-half,y,2*half+1,h,color);
        for(int i=-half;i<=half;i++){
            int rise=int(std::sqrt(float(half*half-i*i)));
            box(mid+i,y-rise,1,rise+1,color);
        }
    }
    void roundel(int x,int y,int rad,unsigned seed){
        dot(x,y,rad+6,0x101421);dot(x,y,rad+5,trim);dot(x,y,rad+4,slate);dot(x,y,rad+2,brass);
        dot(x,y,rad+1,0x151628);
        for(int j=-rad;j<=rad;j++)for(int i=-rad;i<=rad;i++){
            if(i*i+j*j>rad*rad)continue;
            float a=std::atan2(float(j),float(i));float dis=std::sqrt(float(i*i+j*j))/rad;
            float spoke=std::cos(10*a);
            C glass=dis<.27f?lamp:dis>.87f?0x875464:spoke>.15f?0x447b89:0x3d415d;
            if(std::abs(dis-.60f-.19f*spoke)<.065f)glass=0xb37762;
            if(spoke<-.87f||std::abs(dis-.29f)<.06f||std::abs(dis-.84f)<.045f)glass=0x191728;
            px(x+i,y+j,mix(glass,Ink,float(hash(i+int(seed%99),j)%18)*.01f));
        }
        dot(x,y,rad/6+1,slate);dot(x,y,rad/6,brass);
        halo(x,y,rad*2,lamp,.07f);
    }
    void vane(int x,int y,int size,C color,bool left){
        int dir=left?-1:1;
        int ht=size/3;
        box(x-1,y-11,3,ht+20,0x211e2a);box(x,y-12,1,ht+22,brass);
        diamond(r,x,y-12,2,0xe8c494);
        for(int u=1;u<size;u++){
            int top=y-7+int((std::sin(u*.17f-game.time*2)+std::sin(u*.043f))*u*.085f);
            int h=std::max(1,ht-u*ht/size+(u<4?1:0));
            if(u>size/2)h-=int(hash(u,size)%3);
            box(x+dir*u,top,1,h,mix(color,Ink,.23f+.19f*std::sin(u*.29f-game.time*2)));
            if(h>0)px(x+dir*u,top,mix(color,0xd18a64,.37f));
        }
    }
    void chain(int x,int y,int height){
        for(int i=0;i<height;i+=4){box(x-1,y+i,3,4,0x141521);box(x,y+i,1,3,0x69594e);px(x-1,y+i+1,0x807868);}
    }
    void lantern(int x,int y,int len,float strength=1.f){
        chain(x,y,len);y+=len;
        int dx=int(std::sin(game.time*1.6f+x)*1.3f);
        x+=dx;
        box(x-4,y,9,11,0x1b1921);box(x-5,y,11,2,brass);box(x-3,y-2,7,2,0x735a43);
        box(x-3,y+2,7,7,mix(0xca6325,lamp,.55f));
        box(x-1,y+3,3,5,0xffe3a0);box(x-5,y+10,11,2,0x5e4640);
        px(x,y+12,brass);
        float flicker=std::sin(game.time*4+x)*.035f;
        halo(x,y+5,33,lamp,(.36f+flicker)*strength);halo(x,y+6,68,lamp,.12f*strength);
    }
#include "render_windows.inc"
    void window(int x,int y,int h,int w,int form){
        int base=y+h;
        arch(x,y,w+4,h+2,0x131622);arch(x,y,w+3,h,trim);arch(x,y,w+2,h,slate);
        arch(x,y,w,h,0x0f1524);
        C glass=form==0?0xc77344:form==1?0x417c83:form==2?0x735674:0x362e41;
        if(game.spirit)glass=mix(glass,0x5184ae,.6f);
        for(int a=-w+2;a<=w-2;a++){
            int top=y-int(std::sqrt(float((w-2)*(w-2)-a*a)));
            for(int v=top;v<base-2;v++){
                C color=mix(glass,form==0?lamp:0x7a849b,float(v-top)/(h+w)*.82f);
                if(a==0||(v-y+80)%15==0||((a+v)%11==0&&(form==2||form==1)))color=0x232132;
                if((a==w/2||a==-w/2)&&w>=12)color=0x151927;
                px(x+a,v,color);
            }
        }
        if((form==0||form==1)&&w>=9&&h>=24)pane(x,y,h,w,form==0);
        box(x-w-5,base-1,w*2+11,3,0x131722);box(x-w-5,base-2,w*2+11,2,trim);
        if(form==0)halo(x,y+h/2,43,lamp,.18f);
    }
    void banner(int x,int y,int h,int w){
        box(x-w-4,y-1,2*w+9,3,0x131621);box(x-w-5,y,2*w+11,1,brass);
        for(int a=-w;a<=w;a++){
            int len=h-std::abs(a)*2-int(hash(x+a,29)%4);
            C c=mix(loom,Ink,.19f+.13f*std::sin(a*.56f));
            if(std::abs(a)==w-2)c=mix(brass,loom,.37f);
            box(x+a,y+2,1,len,c);px(x+a,y+len-2,0xa47450);
        }
        diamond(r,x,y+17,6,brass);diamond(r,x,y+17,4,loom);box(x,y+9,1,23,brass);box(x-4,y+13,9,1,brass);
    }
    // Copper scales are laid in staggered courses across a curved silhouette.
    // The ridge is swept up at the ends instead of using a filled triangle.
    void spire(int x,int base,int half,int h,int ridge,bool dome=false){
        if(base<-5||base-h>ScreenH+7)return;
        for(int j=0;j<h;j++){
            float f=(j+.5f)/h;
            float taper=dome?std::sqrt(1.f-f*f):(1.f-f)*(1.f-.38f*f);
            int wide=int(ridge+(half-ridge)*taper);
            int row=(h-j)/5;
            int y=base-j;
            if(y<-1||y>ScreenH)continue;
            for(int d=-wide;d<=wide;d++){
                int u=(d+half+row%2*4);
                int a=(h-j+int((d*d*3)/(wide*wide+1)))%5;
                unsigned s=hash(u/9+17,row+3);
                float patina=std::max(.0f,-float(d)/half)*.31f+float(s%6)*.026f;
                C col=mix(tile,shingle,patina);
                if(d>wide/4)col=mix(col,0x0e1426,.3f);
                if(a==4)col=mix(col,0x101223,.46f);
                if(a==0&&u%9>1)col=mix(col,shingle,.49f);
                if(u%9==0&&a>=2)col=mix(col,0x121521,.4f);
                if(std::abs(d)>=wide-1)col=d<0?mix(shingle,brass,.27f):0x171524;
                if(dome&&(std::abs(d)==wide/2||std::abs(d)==wide*4/5||!d))col=brass;
                px(x+d,y,col);
            }
        }
        timber(x-half,base,2*half+1,5,slate);
        box(x-half-1,base,2*half+3,1,mix(shingle,brass,.43f));
        for(int d=-half+6;d<half;d+=13){box(x+d-2,base+5,6,3,0x181824);box(x+d-1,base+5,2,2,trim);}
        if(ridge>3)timber(x-ridge,base-h-2,ridge*2+1,3,tile);
        else {box(x-1,base-h-9,3,15,0x181b27);box(x,base-h-10,1,15,brass);diamond(r,x,base-h-6,3,brass);px(x-1,base-h-7,lamp);}
    }
    void stoneWall(int x,int y,int w,int h,C base,int seed){
        box(x,y,w,h,mix(base,Ink,.42f));
        for(int j=0;j<h;j+=8){
            int a=0;
            while(a<w){
                unsigned s=hash(a+seed,j);
                int len=std::min(w-a,((j/8)%2&&a==0)?9:14+int(s%18));
                C c=mix(base,Ink,float(s%11)*.024f);
                int size=std::min(7,h-j);
                box(x+a,y+j,len-1,size,c);
                box(x+a+1,y+j,len-2,1,mix(c,trim,.085f));
                if(s%3!=0){
                    box(x+a+len-3,y+j+size-2,2,1,mix(c,Ink,.31f));
                    if(len>10)box(x+a+int((s>>11)%6)+1,y+j+3,3,1,mix(c,trim,.065f));
                }
                a+=len;
            }
        }
    }
    void chimney(int x,int y,int w,int h,unsigned seed){
        stoneWall(x,y-h,w,h,slate,seed);
        box(x,y-h,2,h,mix(trim,slate,.4f));box(x+w-3,y-h,3,h,0x171826);
        timber(x-3,y-h,w+6,5,slate);timber(x-1,y-h+9,w+2,3,slate);
        for(int j=0;j<13;j++){
            float s=std::fmod(j*5.3f+game.time*10+float(seed%55),67.f);
            int wispX=x+w/2+int(s*.55f+std::sin(s*.22f-seed%9)*s*.11f);
            int rad=3+int(s*.12f);
            r.glow(wispX,y-h-4-int(s),rad*2,0xc6b6b2,.105f*(1-s/67.f));
        }
    }
    void turret(int x,int floor,int half,int rise,unsigned seed,bool flag){
        int top=floor-rise;
        stoneWall(x-half,top,half*2+1,rise,slate,int(seed%241));
        for(int d=-half;d<=half;d++){
            float t=float(d)/half;
            if(t>.28f)r.blend(x+d,top,1,rise,0x0b1023,(t-.28f)*.64f);
            if(t<-.7f)r.blend(x+d,top,1,rise,trim,(-.7f-t)*.82f);
        }
        timber(x-half-3,top,2*half+7,6,slate);
        timber(x-half-1,top+8,2*half+3,3,slate);
        for(int y=top+27;y+26<floor;y+=51){
            if(half>19){
                window(x-8,y,17,5,3);window(x+8,y,17,5,(int(seed)+y)%2?0:3);
            }else window(x,y,14,5,0);
            if(y+31<floor)timber(x-half,y+29,2*half+1,3,slate);
        }
        int spireH=half*2+int(seed%32)+14;
        spire(x,top-2,half+7,spireH,1);
        if(flag)vane(x,top-5-spireH,27+int(seed%16),loom,false);
    }
    void gable(int x,int y,int half,int h,bool glass){
        for(int k=0;k<h;++k){
            int w=half*(h-k)/h;
            box(x-w,y-k,2*w+1,1,(k%6==0)?0x231d29:mix(plank,Ink,.37f));
            if(k<h-3){px(x-w+2,y-k,brass);px(x+w-2,y-k,brass);}
        }
        for(int d:{-1,1}){
            for(int i=0;i<5;i++)ln(x+d*(half+4),y+3-i,x,y-h-5-i,i==4?shingle:0x261c29);
            ln(x+d*half,y+2,x,y-h-1,trim);
        }
        timber(x-half-3,y-1,2*half+7,4,plank);
        if(glass)roundel(x,y-h/3-2,std::min(half/3,h/4),x+2000);
        else window(x,y-h/2+3,h/2-6,std::max(4,half/5),0);
    }
    void cornice(int l,int y,int w){
        timber(l-6,y-5,w+12,7,slate);
        for(int a=0;a<w;a+=20){
            box(l+a-2,y-17,13,11,slate);box(l+a-2,y-13,13,1,0x191e2e);
            timber(l+a-3,y-19,15,3,slate);
            box(l+a-2,y-15,2,9,trim);
            box(l+a+6,y+2,5,6,slate);px(l+a+6,y+5,trim);
        }
    }
    void candle(int x,int y,int height){
        box(x-1,y-height,3,height,0xb59768);box(x,y-height,1,height,0xe5c992);
        diamond(r,x,y-height-3,2,lamp);px(x,y-height-3,0xfff7dd);
        halo(x,y-height-3,17,lamp,.32f+.05f*std::sin(game.time*6+x*.3f));
    }
    void bookshelf(int x,int y,int w,int levels,unsigned seed){
        constexpr C bindings[]={0x693d47,0x574463,0x976643,0x5d6d57,0x3c5e66,0x86473d,0x98734e,0x504453};
        int h=levels*16;
        box(x,y-h,w,h,0x151421);
        for(int k=0;k<levels;k++){
            int v=y-k*16;
            timber(x,v-3,w,3,plank);
            for(int u=3;u<w-5;){
                unsigned s=hash(seed+u,k);
                int len=2+int(s%4),ht=6+int((s>>5)%6);
                if((s>>8)%6==0){u+=4;continue;}
                C color=bindings[(s>>12)%8];
                if((s>>6)%8==0&&u+10<w-2){
                    for(int i=0;i<2;i++){
                        box(x+u+i,v-6-i*4,9,3,i?color:0x5b4640);
                        box(x+u+1+i,v-5-i*4,8,1,0xb8a47c);
                    }
                    u+=11;continue;
                }
                box(x+u,v-3-ht,len-1,ht,color);
                box(x+u,v-1-ht,len-1,1,mix(color,brass,.55f));px(x+u,v-6,0x93835d);
                u+=len;
            }
        }
        timber(x-1,y-h,3,h,plank);timber(x+w-2,y-h,3,h,plank);
        timber(x-3,y-h-2,w+6,4,plank);
        candle(x+w/3,y-h-3,5);
    }
    void cask(int x,int y,int h){
        int w=h/3;
        for(int i=0;i<h;i++){
            int d=w-(i<3||i>=h-3?1:0);
            box(x-d,y-h+i,2*d+1,1,plank);
            px(x-2,y-h+i,0x926347);px(x+3,y-h+i,0x302532);
            if(i==3||i==h-4){box(x-w-1,y-h+i,2*w+3,2,0x262837);box(x-w,y-h+i,2*w+1,1,0x737074);}
        }
        box(x-w+1,y-h,w*2-1,1,brass);px(x+1,y-7,0xce8753);
    }
    void table(int x,int y,int w){
        timber(x+3,y-18,4,17,plank);timber(x+w-7,y-18,4,17,plank);
        timber(x,y-19,w,4,plank);box(x+w/3,y-19,w/3,11,loom);
        box(x+w/3,y-10,w/3,1,brass);candle(x+7,y-20,7);
        for(int a=16;a<w-6;a+=11){box(x+a-2,y-24,5,4,0x795449);box(x+a-2,y-25,5,1,0xc8ad74);px(x+a+3,y-23,brass);}
        for(int k:{x-8,x+w+7}){
            timber(k-5,y-11,12,2,plank);box(k+(k<x?-5:5),y-24,2,24,plank);
            box(k-3,y-9,2,9,plank);box(k+4,y-9,2,9,plank);
        }
    }
    void plants(int x,int y,int h,unsigned seed){
        for(int k=-3;k<=3;k++){
            int a=x+k*4,b=y-h+int(hash(k,seed)%15);
            ln(x,y-4,a,b,0x3c6663);
            for(int j=0;j<3;j++){
                int d=j%2?-1:1;
                C c=(k+j)%2?0x598158:0x45615b;
                for(int i=0;i<4;i++)ln(a,b+j*5,a+(6-i)*d,b+j*5-4+i,c);
                px(a+d*3,b+j*5-1,0x889b5e);
            }
            if((k+int(seed))%4==0)diamond(r,a,b-4,2,0xff9b62);
        }
        for(int k=0;k<11;k++)box(x-8+k/4,y-11+k,17-k/4*2,1,k<3?0x8e5444:0x5a3a39);
        box(x-9,y-12,19,1,0xc78450);
    }
    void bell(int x,int y,int scale){
        chain(x,y,14);y+=16;
        box(x-6,y-2,13,6,0x725441);
        for(int j=0;j<scale;j++){
            float f=float(j)/scale;
            int w=int(scale*(.34f*std::sqrt(std::min(1.f,4*f))+.23f*f*f*f));
            box(x-w,y+j,w*2+1,1,mix(0x423232,0xae7142,.6f-.3f*f));
            box(x-w+1,y+j,w/2,1,mix(0x946643,brass,1-f));
            px(x-w+3,y+j,mix(0xe0b363,brass,f));
            box(x+w/2,y+j,w/3,1,0x433338);
            if(j==6||j==scale-4)box(x-w,y+j,w*2+1,1,brass);
        }
        int w=scale*3/5;
        box(x-w,y+scale,w*2+1,3,brass);box(x-w,y+scale+3,w*2+1,2,0x2d2323);
        dot(x,y+scale+6,4,0x715546);px(x-1,y+scale+4,0xdda76f);
        halo(x,y+scale,27,lamp,.10f);
    }
    void organ(int x,int y,int w){
        for(int i=-w/2;i<=w/2;i+=7){
            int h=55+int(std::cos(3.14f*i/(w*.26f))*14);
            box(x+i-3,y-h,6,h,0x413443);box(x+i-2,y-h,3,h,0x836457);
            box(x+i-2,y+4-h,1,h-7,0xb7976d);box(x+i-3,y-h,6,3,0x292233);
            box(x+i-1,y-14,3,4,0x332935);
        }
        timber(x-w/2-2,y-9,w+6,9,plank);
        for(int i=-16;i<16;i+=2)box(x+i,y-12,1,6,0xa68f78);
    }
    void hearth(int x,int y,int w){
        int h=w+7;
        stoneWall(x-w/2,y-h,w,h,mix(slate,Ink,.16f),x);
        arch(x,y-18,w/3+2,18,0x171120);arch(x,y-18,w/3,18,0x914127);
        for(int i=1-w/3;i<w/3;i++){
            float s=game.time*5-i*.69f;
            int l=8+w/4-std::abs(i)/2+int(4*std::sin(s)+2*std::cos(i*5-s*2));
            box(x+i,y-l,1,l,0xe75b23);box(x+i,y-l*2/3,1,l*2/3,lamp);
        }
        timber(x-w/2-3,y-h,w+6,5,slate);
        for(int i=-w/3;i<=w/3;i+=5)box(x+i,y-12,2,12,0x241e28);
        halo(x,y-12,53,0xff7734,.35f);
    }
    void weapons(int x,int y){
        timber(x-16,y-28,33,4,plank);timber(x-15,y-26,4,26,plank);timber(x+11,y-26,4,26,plank);
        for(int i=-12;i<=12;i+=8){
            ln(x+i,y-3,x+i+3,y-40,0xa8794c);
            diamond(r,x+i+3,y-39,3,0x89939d);box(x+i+3,y-44,1,9,0xabbabe);
        }
        for(int i=0;i<20;i++){
            int a=std::min(10,20-i);
            box(x-a,y-22+i,2*a+1,1,brass);if(a>1)box(x-a+1,y-22+i,2*a-1,1,loom);
        }
        diamond(r,x,y-14,5,brass);diamond(r,x,y-14,3,slate);
    }
    void telescope(int x,int y){
        for(int d:{-1,0,1})for(int k=0;k<2;k++)ln(x+k,y-25,x+k+d*17,y-1,plank);
        for(int i=-17;i<=29;i++){
            int w=i>10?7:i>0?5:3;
            int h=y-31-i/2;
            box(x+i,h-w,1,w*2,i%14==0?brass:0x32415a);
            px(x+i,h-w,trim);px(x+i,h+w-2,brass);
        }
        dot(x,y-27,5,brass);dot(x,y-27,3,slate);px(x,y-27,lamp);
    }
    void arcade(int x,int y,int w,int h,int n,C shade){
        // A line of voussoirs around each opening, pierced all the way through.
        for(int k=0;k<n;k++){
            int a=x+w*k/n,b=x+w*(k+1)/n,u=(a+b)/2,d=(b-a)/2-5;
            for(int i=a;i<b;i++){
                int rx=std::abs(i-u);
                int drop=rx<d?int(d-std::sqrt(float(d*d-rx*rx))):h-10;
                drop=std::min(h,drop+10);
                if(rx>=d){
                    box(i,y,1,h,shade);if(rx==d)box(i,y,1,h,mix(trim,shade,.4f));
                }else{
                    box(i,y,1,drop,shade);box(i,y+drop-4,1,3,mix(shade,trim,.35f));
                    px(i,y+drop,0x151726);
                    if(rx%11==0)px(i,y+drop-2,slate);
                }
            }
            timber(a-7,y+d+5,15,4,shade);timber(a-8,y+h-6,17,6,shade);
            timber(u-4,y+3,9,10,shade);
        }
        timber(x+w-7,y+10+(w/n)/2-5,15,4,shade);
        timber(x+w-8,y+h-6,17,6,shade);timber(x-6,y,w+12,5,shade);
    }
    void stair(int l,int y,int w,bool right,bool stone){
        int d=right?-1:1;
        int x=right?l+w-18:l+18;
        C c=stone?slate:plank;
        for(int k=0;k<2;k++){
            int a=stairs::position(l,w,right,float(k*48)),b=stairs::position(l,w,right,float((k+1)*48));
            int fy=y-48*k;
            for(int i=0;i<12;i++){
                int u=stairs::position(l,w,right,float(k*48+4*i)),v=fy-i*4;
                box(u-3,v-3,7,8,mix(c,Ink,.17f));
                box(u-3,v-4,7,1,mix(trim,c,.54f));
                if(i%4==0){
                    box(u,v-21,2,17,mix(c,Ink,.03f));px(u,v-20,brass);
                }
            }
            for(int i=0;i<2;i++)ln(a,fy-22+i,b,fy-70+i,i?0x251f29:mix(trim,c,.55f));
        }
        timber(right?x-62:x,y-48,63,6,c);
        for(int i=0;i<5;i++){
            int a=x+d*(i*13);
            box(a,y-65,2,17,c);px(a,y-66,brass);
        }
        ln(x,y-65,x+d*54,y-65,mix(trim,c,.3f));
    }
    void hall(const Building& b,int l,int y,int w,int k){
        int u=l+w/2,top=y-96;
        bool bridge=b.style==S::Gallery||b.style==S::Aqueduct;
        bool home=b.style==S::Inn||b.style==S::Cottage;
        bool garden=b.style==S::Conservatory;
        bool keep=b.style==S::Barracks||b.style==S::Fortress;
        bool belfry=b.style==S::Belfry;
        bool church=b.style==S::Cathedral;
        C paint=home?plank:slate;
        C wall=mix(paint,Ink,.46f);
        if(bridge||belfry){
            arcade(l+3,top,w-6,96,belfry?1:std::max(1,w/74),slate);
            if(belfry&&k==b.levels-1)bell(u,top+9,36);
            if(bridge){
                if(b.style==S::Aqueduct){
                    int stair=l+16;
                    // The stone service balcony bears on two curved brackets.
                    for(int n:{0,1}){
                        int a=stair+4+n*50;
                        chain(a,top+5,42);
                        for(int j=0;j<19;j++){
                            int inset=22-int(21*std::sqrt(1.f-(j-18)*(j-18)/324.f));
                            box(a-2,y-43+j,inset+3,1,j<2?trim:slate);
                        }
                        box(a-3,y-50,6,9,slate);px(a-2,y-46,brass);
                    }
                    timber(stair-4,y-47,72,5,slate);
                    for(int j=0;j<7;j++)box(stair+j*10,y-61,2,14,slate);
                    timber(stair-1,y-62,64,3,slate);plants(stair+42,y-48,13,b.seed);
                    lantern(u+w/5,top+5,27);return;
                }
                for(int j=l+10;j<l+w-10;j+=9){
                    box(j,y-23,2,23,slate);px(j,y-22,brass);
                }
                timber(l+6,y-24,w-12,3,slate);
            }
        }else{
            stoneWall(l,top,w,96,wall,b.seed+41*k);
            for(int j=1;j<=10;j++){
                r.blend(l+j,top+5,2,90,Ink,(11-j)*.037f);
                r.blend(l+w-j*2,top+5,2,90,Ink,(11-j)*.036f);
                r.blend(l,top+j*2,w,2,Ink,(11-j)*.055f);
            }
            int bays=std::max(1,w/(church?60:53));
            if(home)for(int d:{-1,1}){
                int a=d<0?l+3:l+w-3;
                for(int i=0;i<5;i++)ln(a-d*i,top+31,a-d*43,top+i,mix(plank,Ink,.22f));
            }
            for(int j=0;j<bays;j++){
                int q=l+w*(j*2+1)/(2*bays);
                int kind=(home?0:garden?1:church?2:(b.seed+j+k)%4);
                if(j==1&&bays>=3&&home&&k==0)continue;
                if(church&&k>0&&std::abs(q-u)<45)continue;
                if(keep&&k%2==1&&j%2==0)banner(q,top+8,57,11);
                else if(b.style==S::Crypt){
                    arch(q,top+35,17,48,mix(slate,Ink,.24f));arch(q,top+35,14,47,0x11141f);
                    candle(q-7,y-14,8);candle(q+7,y-14,5);
                    timber(q-18,y-12,36,12,slate);
                }else if(b.style==S::Foundry){
                    box(q-8,top+5,12,79,0x201d2a);box(q-7,top+5,7,79,0x554044);
                    for(int t=11;t<78;t+=23)timber(q-10,top+t,16,4,slate);
                    chain(q+11,top+6,31+j%3*7);
                }else {
                    window(q,top+(home?32:27),home?26:garden?55:39,home?10:garden?17:12,kind);
                    if(home){box(q-15,top+34,3,21,plank);box(q+13,top+34,3,21,plank);}
                }
            }
            if(church&&k>0)roundel(u,top+44,30,b.seed);
        }
        if(!b.buried)stair(l,y,w,k%2!=0,!home&&!garden);
        timber(l-2,top,w+4,6,paint);
        for(int i:{l+1,l+w-9}){
            timber(i,top+3,8,93,paint);
            box(i+2,top+7,1,74,mix(trim,paint,.5f));
            timber(i-3,top+4,14,6,paint);
            timber(i-3,y-9,14,9,paint);
        }
        if(bridge||belfry){if(k==0)lantern(l+w-10,top+6,14);return;}
        int a=(k%2==0)?l+w-41:l+41;
        switch(b.style){
        case S::Inn:
            if(k==0){hearth(u, y,46);cask(l+24,y,23);cask(l+w-24,y,24);cask(l+w-42,y,20);}
            else {table(l+54,y,48);bookshelf(l+w-71,y,49,2,b.seed);plants(u+6,y,33,b.seed);}
            break;
        case S::Cottage: plants(l+19,y,27,b.seed);if(w>116)table(u-12,y,33);cask(l+w-24,y,20);break;
        case S::Foundry:
            if(k==0){hearth(u,y,59);weapons(l+30,y);}
            else {cask(a,y,24);cask(a+15,y,20);chain(u,top+4,31);dot(u,top+36,8,brass);dot(u,top+36,6,wall);}
            break;
        case S::Cathedral:
            if(k==0)organ(u,y,76);
            else {for(int d:{-1,1}){banner(u+d*57,top+6,62,12);candle(u+d*38,y,8);candle(u+d*43,y,14);}}
            break;
        case S::Barracks: case S::Fortress:
            if(k==1)weapons(u,y);
            else {banner(u,top+4,51,9);weapons(a,y);}
            if(w>160)cask(k%2==0?l+24:l+w-24,y,26);
            break;
        case S::Library:
            bookshelf(a-27,y,54,k==0?4:3,int(b.seed));
            if(w>137){bookshelf(u-18,y,37,2,b.seed+u);candle(u+13,y-36,9);}
            if(w>180)bookshelf(k%2?l+w-57:l+16,y,42,3,b.seed+5);
            break;
        case S::Observatory: telescope(u,y); if(k==0)bookshelf(l+15,y,26,3,b.seed);break;
        case S::Conservatory:for(int j=20;j<w-10;j+=23)plants(l+j,y,28+int(hash(j,k)%31),b.seed+j);break;
        default:break;
        }
        if(!b.buried||k==0)lantern(home?u+19:l+17+(k%2)*(w-34),top+4,home?14:20);
        if(w>=158&&k==0)lantern(l+w-15,top+3,15,.7f);
    }
    void rooftop(const Building& b,int l,int y,int w){
        int x=l+w/2;
        if(b.buried||localRoof(game,b))return;
        switch(b.style){
        case S::Gallery: case S::Aqueduct:
            for(int i=l;i<=l+w;i+=13)timber(i,y-19,3,19,slate);
            timber(l-2,y-21,w+5,3,slate);break;
        case S::Fortress: case S::Barracks:
            cornice(l,y,w);
            turret(l+15,y+4,18,35+b.seed%27,b.seed,true);
            turret(l+w-16,y+8,20,54+b.seed%32,b.seed+17,true);
            if(w>125)vane(x+8,y-29,40,loom,false);
            break;
        case S::Belfry:
            spire(x,y-1,w/2+6,105,1);vane(x,y-110,42,loom,false);
            gable(x,y-2,22,29,true);break;
        case S::Conservatory: case S::Observatory:
            spire(x,y-1,w/2+3,std::min(80,w/2),1,true);
            if(b.style==S::Observatory)telescope(x+19,y-51);
            break;
        case S::Foundry:
            for(int k=0;k<3;k++)chimney(l+12+k*(w-32)/3,y,19,42+int((b.seed+13*k)%65),b.seed+k);
            spire(x,y,w/2+3,25,w/3);
            break;
        case S::Crypt:
            cornice(l,y,w);gable(x,y-3,w/3,39,true);break;
        case S::Cathedral:
            spire(x,y,w/2+8,77,w/4);
            turret(l+16,y,20,53,b.seed,false);turret(l+w-16,y,20,53,b.seed+3,false);
            gable(x,y-1,w/4,100,true);
            break;
        default:{
            bool small=b.style==S::Cottage;
            int h=small?43:62;
            if(b.style!=S::Library)chimney(l+w*3/4,y,15,h+18,b.seed);
            spire(x,y-1,w/2+8,h,w/5);
            if(small)gable(x-9,y,20,h-6,false);
            else {
                gable(x-13,y-1,39,h+17,true);
                if(w>150){gable(l+29,y-1,16,30,false);gable(l+w-29,y-1,16,30,false);}
            }
            break;}
        }
    }
    void wake(const Building& b,int l,int floor,int w,int top){
        // A building remembers one small scene when the second sky is open.
        // Translucent figures remain behind floors, pickups and live actors.
        C moon=0x77cfca,robe=0x29506a;
        float now=game.reducedMotion?1.f:game.time;
        for(int level=0;level<b.levels;level++){
            unsigned key=hash(b.x,level);
            if(b.style==S::Aqueduct||int(key%5)==0)continue;
            int x=l+w/2+int(std::sin(now*.37f+b.x)*w*.18f);
            int y=floor-96*level-8-int(3*std::sin(now*1.7f+level));
            int count=1+int(key%3==0);
            for(int n=0;n<count;n++){
                int a=x+n*21,h=n?19:28;
                halo(a,y-h/2,27,moon,.11f);
                for(int k=0;k<h;k++){
                    int span=1+std::min(6,k/3);
                    if(k>h/2)span=std::max(1,span-(k-h/2)/3);
                    int u=a+int(std::sin(k*.18f-now*1.6f)*k*.18f);
                    r.blend(u-span,y-h+k,span*2+1,1,robe,.68f);
                    if((k+level)%5!=2)px(u-span,y-h+k,moon);
                }
                dot(a,y-h,4,robe);dot(a,y-h-1,3,0x7eb0ba);box(a-2,y-h-1,5,2,0x102439);
                px(a+1,y-h-1,moon);ln(a,y-h+8,a+(n?-1:1)*10,y-h+9,moon);
                for(int j=0;j<7;j++){
                    int u=a+int(7*std::cos(j*2.f+now));
                    px(u,y+2-int((j*7+int(now*11))%26),moon);
                }
            }
        }
        if(b.buried)return;
        int mid=l+w/2;
        for(int d:{-1,1}){
            int x=l+(d<0?5:w-6);
            int p=x;
            for(int j=0;j<56;j++){
                int t=x+int((5+6*std::sin(.1f*j+now*.42f))*d);
                if(j)ln(p,top+j-1,t,top+j,0x599cba);
                if(j%11==0)diamond(r,t,top+j,2,moon);
                p=t;
            }
            ln(mid,top,x,top+9,0x5789ad);
        }
    }
#include "render_hydraulics.inc"
#include "render_portals.inc"
#include "render_memory.inc"
    void draw(){
        for(const auto& b:game.room().buildings){
            if(game.roomId==0&&b.buried)continue;
            int l=b.x*Tile-cx,y=b.floor*Tile-cy,w=b.width*Tile,top=y-b.levels*96;
            if(l>ScreenW+50||l+w<-50||y<-7||top>ScreenH+(b.buried?0:235))continue;
            palette(b.style);
            foundations(b,l,y,w);
            if(openTop(b))memoryHouse(b,l,y,w,top);
            else{
                for(int k=0;k<b.levels;k++)if(y-k*96>0&&y-(k+1)*96<ScreenH)hall(b,l,y-96*k,w,k);
                rooftop(b,l,top,w);
            }
            if(game.spirit)wake(b,l,y,w,top);
        }
        if(game.roomId==0)for(int j=std::max(1,cx/16-10);j<std::min(game.room().w,(cx+ScreenW)/16+10);j++){
            auto t=game.room().at(j,0);
            if((t==TileKind::WardenGate||t==TileKind::ChoirGate||t==TileKind::CrownGate)&&game.room().at(j-1,0)!=t)
                border(j,t);
        }
        if(game.roomId==0)for(int j=0;j<wake::gateCount;j++)rebuilt(j);
    }
};
