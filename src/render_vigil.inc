// Behind the grafts. These facades and machines are set into the profile
// of the approach. They do not create another layer of invisible collision.
struct VigilArt : Town {
    const Game& g;
    const wake::Memorial& m;
    int id,focus,base;
    bool other,free,quiet;
    C hot,cool,wall,shade,lit,bone;
    float t;
    explicit VigilArt(Renderer& rr,const Game& gg):
        Town(rr,gg),g(gg),m(gg.save.funerals),id(m.current),focus(wake::court(id)*16+8-cx),
        base(wake::ledge(id)*16-cy),other(g.spirit),free(m.fallen[id]&wake::rulerBit),
        quiet(m.solved&wake::mark(id)){
        palette(id==2?S::Aqueduct:id==6?S::Cathedral:id==0||id==5?S::Foundry:S::Observatory);
        hot=other?0x6be9e5:wake::path(id).color;
        cool=other?0x9271df:0x6d829f;
        wall=other?0x242240:id==5||id==0?0x372536:id==2?0x172d42:0x222739;
        shade=mix(wall,Ink,.64f);lit=mix(wall,hot,.42f);
        bone=other?0x94bbc7:0xc79971;t=g.reducedMotion?4:g.time;
    }
    void orb(int x,int y,int a,int b,C c){
        for(int j=std::max(-b,-y);j<=std::min(b,ScreenH-y);j++){
            int d=int(a*std::sqrt(std::max(0.f,1.f-j*j/float(b*b+1))));
            box(x-d,y+j,2*d+1,1,c);
        }
    }
    void stroke(int x,int y,int a,int b,int rad,C color){
        int n=std::max(1,int(std::hypot(float(x-a),float(y-b))/std::max(1.f,rad*.65f)));
        for(int k=0;k<=n;k++)dot(x+(a-x)*k/n,y+(b-y)*k/n,rad,color);
    }
    void hoop(int x,int y,int a,int b,C color,float twist=0){
        float ca=std::cos(twist),sa=std::sin(twist);
        int u=x+int(a*ca),v=y+int(a*sa),n=std::max(24,(a+b)*2);
        for(int k=1;k<=n;k++){
            float l=k*6.283185f/n;
            int xx=x+int(a*std::cos(l)*ca-b*std::sin(l)*sa);
            int yy=y+int(a*std::cos(l)*sa+b*std::sin(l)*ca);
            ln(u,v,xx,yy,color);u=xx;v=yy;
        }
    }
    void chainCurve(int x,int y,int a,int b,int slack,int lights){
        int n=std::max(2,std::abs(x-a)/4);
        for(int i=0;i<=n;i++){
            int u=x+(a-x)*i/n,v=y+(b-y)*i/n+slack*i*4*(n-i)/(n*n);
            box(u-3,v-1,6,3,shade);box(u-2,v,4,1,i%2?lit:trim);
            if(lights&&i%lights==lights/2){
                int h=15+int(hash(u+cx,y+cy)%26);lantern(u,v,h,.84f);
            }
        }
    }
    void mason(int x,int y,int w,int h,unsigned seed){
        if(x>ScreenW||x+w<0||y+h<0||y>ScreenH)return;
        box(x,y,w,h,shade);
        for(int j=0;j<h;j+=11){
            for(int k=j%2?-11:0;k<w;k+=22){
                int l=std::max(k,0),width=std::min(w-1,k+21)-l;
                unsigned a=hash(k+seed,j);
                int z=std::min(10,h-j);
                C c=mix(wall,trim,(a%21)/160.f);
                box(x+l,y+j,width,z,c);
                if(a%4==0)box(x+l+2,y+j+3,7,1,mix(c,lit,.21f));
                if(a%3==0)px(x+l+3,y+j+2,trim);
                if(a%7==1)ln(x+l+3,y+j,x+l+8,y+j+z,shade);
            }
        }
    }
    void pier(int x,int floor,int h,int w=12){
        mason(x-w,floor-h,w*2,h,x+cx);
        for(int d:{-1,1}){
            box(x+d*w,floor-h,2,h,shade);
            box(x+d*(w-4),floor-h,1,h,mix(trim,shade,.51f));
            box(x+d*(w-6),floor-h,1,h,shade);
        }
        for(int k:{0,7,25,h-17,h-9}){
            int v=floor-h+k;
            timber(x-w-5,v,w*2+11,7,wall);ln(x-w-4,v,x+w+4,v,lit);
            if(k==25||k==7)diamond(r,x,v+4,2,brass);
        }
    }
    void curved(int x,int y,int rad,int thick,C c,C rim){
        for(int k=-rad-thick;k<=rad+thick;k++){
            auto v=[&](int h){return int(std::sqrt(float(std::max(0,h*h-k*k))));};
            int a=v(rad+thick),b=v(rad);
            box(x+k,y-a,1,a-b+1,c);px(x+k,y-a,rim);px(x+k,y-b,shade);
        }
        int parts=std::max(9,rad/6);
        for(int k=0;k<=parts;k++){
            float a=k*3.141593f/parts;
            int u=int(rad*std::cos(a)),v=int(rad*std::sin(a));
            ln(x+u,y-v,x+u+int(thick*std::cos(a)),y-v-int(thick*std::sin(a)),shade);
        }
    }
    void lampPost(int x,int ground,int h,int f){
        timber(x-4,ground-h,9,h+16,plank);timber(x-15,ground-h,31,6,plank);
        ln(x,ground-h+22,x+15*f,ground-h+5,trim);lantern(x+12*f,ground-h+6,21,.88f);
        vane(x,ground-h,23,loom,f==1);
    }
    void glass(int x,int y,int w,int h){
        box(x-w,y-h,w*2+1,h,shade);
        for(int j=-w;j<=w;j++){
            int cap=int(std::sqrt(float(w*w-j*j)));
            C c=mix(wall,hot,.19f+.12f*std::cos(j*.37f+h));
            box(x+j,y-h-cap,1,h+cap-2,c);
            for(int l=0;l<h+cap;l++){
                if((l+j+192)%21==0||(l-j+192)%21==0)px(x+j,y-l,mix(wall,shade,.54f));
            }
        }
        curved(x,y-h,w,5,wall,trim);
        for(int a:{-w,-w/3,w/3,w})box(x+a-1,y-h-int(std::sqrt(float(w*w-a*a))),3,h+int(std::sqrt(float(w*w-a*a))),shade);
        for(int v=0;v<h;v+=32)box(x-w,y-v,2*w+1,2,wall);
        timber(x-w-6,y,2*w+13,6,slate);
        halo(x,y-h/2,h/2+4,hot,.08f);
    }
    void cog(int x,int y,int radius,float a,bool filigree=true){
        int n=radius/2+5;
        for(int k=0;k<n;k++){
            float phi=a+k*6.283185f/n;
            int u=x+int((radius+2)*std::cos(phi)),v=y+int((radius+2)*std::sin(phi));
            box(u-3,v-3,6,6,shade);box(u-2,v-2,4,4,trim);
        }
        dot(x,y,radius+1,shade);dot(x,y,radius,trim);
        dot(x,y,radius-2,wall);dot(x,y,radius-5,shade);
        for(int k=0;k<8;k++){
            float phi=a+k*.785398f;
            int u=x+int((radius-4)*std::cos(phi)),v=y+int((radius-4)*std::sin(phi));
            stroke(x,y,u,v,3,wall);ln(x,y,u,v,lit);
            if(filigree)diamond(r,u,v,2,hot);
        }
        dot(x,y,9,shade);dot(x,y,7,brass);dot(x,y,6,wall);dot(x,y,2,hot);
    }
#include "render_storerooms.inc"
    void farHall(){
        // The underground sites have no moon or skyline. A distant gallery
        // and a row of arches scroll more slowly than the passable floor.
        int ground=350-cy/3;
        C mist=mix(wall,hot,other?.17f:.12f);
        for(int y=0;y<ScreenH;y++)
            box(0,y,ScreenW,1,mix(shade,mist,std::clamp(1-std::abs(y-ground)*.0024f,0.f,1.f)));
        int origin=cx/3;
        for(int k=origin/152-1;k<=origin/152+7;k++){
            int u=k*152-origin;
            int ht=216+int(hash(k,id)%65);
            for(int j=-1;j<=1;j++){
                int a=u+74+j*35;
                box(a-12,ground-ht,25,ht,mix(wall,mist,.38f));
                for(int l=-11;l<=11;l++){
                    int v=21-std::abs(l)*2;
                    box(a+l,ground-ht-v,1,v,mix(wall,mist,.38f));
                    if(l%8==0)box(a+l,ground-ht,1,ht,wall);
                }
                if((k+j)%3!=1)halo(a,ground-ht+44,42,hot,.06f);
            }
            curved(u+76,ground-143,65,14,wall,lit);
            box(u-10,0,21,ScreenH,wall);box(u-9,0,4,ScreenH,shade);
            for(int y=ground-350;y<ScreenH;y+=67)box(u-14,y,29,8,shade);
            box(u+7,ground-147,138,2,wall);
            if(k%2==0)chainCurve(u,ground-197,u+152,ground-204,48,0);
            fittings(u,ground,k);
        }
        for(int a=0;ground+a<ScreenH;a++)box(0,ground+a,ScreenW,1,mix(wall,Ink,.75f*std::min(1.f,a/123.f)));
        for(int u=-origin%116;u<ScreenW+116;u+=116){
            curved(u+58,ground+88,51,10,shade,mix(wall,brass,.18f));
            box(u-8,ground,17,ScreenH,shade);
            box(u-7,ground,2,ScreenH,wall);
            box(u-10,ground+11,21,5,wall);
            if(id==2||id==6)box(u+20,ground+32,6,4,lit);
        }
        for(int i=0;i<70;i++){
            int a=hash(i,id)%1077-int(cx*.69f);a=(a%1077+1077)%1077;
            int v=ground+97-(int(hash(i+8,id)%493)+int(t*(4+i%12)))%493;
            px(a,v,mix(lit,hot,.34f+.19f*std::sin(t+i)));
        }
    }
    void bakery(int x,int y){
        // The lower firing mouth, balance and ration weights.
        int centre=y-52;
        for(int d:{-1,1}){
            int a=x+197*d;
            mason(a-45,y-296,91,323,56+d);pier(a+45*d,y+28,356);
            for(int j=0;j<4;j++){
                timber(a-53,y-78-j*52,108,8,plank);
                for(int k=-2;k<=2;k++){
                    int u=a+k*18,v=y-80-j*52;
                    if(hash(k+j,j+d)%5==2)cask(u,v,27);
                    else sacks(u,v,k+j);
                }
            }
            banner(a+36*d,y-215,103,27);
            chainCurve(x+56*d,y-232,a+47*d,y-262,62,11);
        }
        for(int a=-136;a<=136;a++){
            int height=157+int(std::sqrt(float(136*136-a*a))*.51f);
            box(x+a,y-height,1,height+13,mix(wall,0x874839,std::abs(a)*.002f));
        }
        for(int k=-4;k<=4;k++){
            int a=x+24*k;
            mason(a-11,y-216+2*k*k,23,167,58+k);timber(a-10,y-142,21,6,lit);
            if(k%2==0)glass(a,y-122,6,41);
        }
        curved(x,centre,109,24,wall,lit);curved(x,centre,99,9,lit,brass);
        orb(x,centre,97,97,Ink);box(x-97,centre,194,85,Ink);
        curved(x,centre,92,6,weldColor(),brass);
        for(int d:{-1,1}){
            pier(x+113*d,y+40,91,17);lampPost(x+155*d,y,119,d);
            for(int k=0;k<3;k++)cask(x+(136+20*k)*d,y+14,30-k*3);
        }
        if(!free||other){
            for(int j=-81;j<=81;j++){
                int height=int((69.f+(other?21:0)-std::abs(j)*.58f)*
                    (.78f+.11f*std::sin(t*4+j*.16f)+.15f*std::cos(j*.34f+t*6)));
                int lo=y-6-height;
                for(int v=0;v<height;v++){
                    C a=other?0x165963:0x7d3636;
                    int xoff=int(5*std::sin(v*.12f+j*.05f+t*4));
                    px(x+j+xoff,lo+v,mix(a,hot,float(v)/height*.77f));
                }
            }
            halo(x,y-53,117,hot,.24f);
        }
        for(int j=-7;j<=7;j++){
            int height=46+int(std::sqrt(float(91*91-j*j*144)));
            timber(x+j*12-2,y-height,5,height+7,shade);
        }
        timber(x-97,centre+11,195,8,shade);
        for(int d:{-1,1}){
            int u=x+d*82;
            int v=y-228+int(d*std::sin(t*.6f)*6);
            stroke(x,y-237,u,v,3,plank);ln(x,y-239,u,v-2,brass);
            for(int f:{-1,1})ln(u,v,u+f*29,v+62,lit);
            for(int j=-28;j<=28;j++){
                int h=14-j*j/58;
                box(u+j,v+62,1,h,brass);box(u+j,v+62,1,h-3,weldColor());
            }
            for(int k=0;k<(other?5:d>0?2:5);k++)orb(u+k*8-14,v+57-k%2*4,8,5,d>0?0xe6ae5d:0x967044);
            ln(u-31,v+61,u+31,v+61,Gold);
        }
        chain(x,0,std::max(0,y-241));cog(x,y-235,28,0);
        diamond(r,x,y-235,12,wall);diamond(r,x,y-235,9,quiet?Teal:hot);diamond(r,x,y-235,6,shade);
    }
    C weldColor(){return mix(trim,wall,.73f);}
    void sacks(int a,int v,int n){
        C c=n%2==0?0x775441:0x8d694e;
        orb(a,v-10,9,11,shade);orb(a,v-11,8,10,c);orb(a-3,v-15,3,4,mix(c,Gold,.3f));
        box(a-4,v-23,9,4,plank);ln(a-6,v-19,a+6,v-20,brass);
        diamond(r,a+2,v-10,3,plank);ln(a-6,v-5,a-2,v-3,lit);
    }
    void hunt(int x,int y){
        const C antler=other?0x8fcacb:0xe0c9a2;
        for(int d:{-1,1}){
            int u=x+d*190;
            timber(u-10,y-196,21,223,plank);
            for(int j=0;j<4;j++)box(u-8,y-169+j*5,18,3,j%2?trim:shade);
            for(int k=0;k<5;k++){
                stroke(u,y-48,u+d*(18+19*k),y+22,6,plank);
                ln(u,y-55,u+d*(21+19*k),y,lit);
            }
            banner(u-16*d,y-172,101,26);
            vane(u,y-202,62,loom,d<0);
            chainCurve(u,y-186,x,y-146,31,13);
            for(int j=0;j<4;j++){
                int n=u+(35+j*13)*d,v=y-51-(j*13)%29;
                timber(n-6,v,12,y-v+33,woodTone());
                for(int f=0;f<10;f++)box(n-f/2,v-10+f,f+1,1,plank);
            }
            lantern(u,y-87,21);
        }
        // Old antlers were fitted around the bell as a warning, long before
        // the watch began sending the wooden hunt after its own deserters.
        for(int d:{-1,1}){
            for(int j=0;j<2;j++){
                int u=x+22*d,v=y-145;
                for(int k=0;k<119;k++){
                    int a=x+d*(22+k),h=v;
                    int w=std::max(1,8-k/16);
                    int z=y-146-int(k*.19f+k*k*(j?.005f:.009f))+j*12;
                    stroke(u,h,a,z,w,shade);dot(a,z,w-1,j?lit:bone);
                    px(a,z-w+1,antler);
                    if(k%24==11){
                        int span=32+int(hash(k,d)%44);
                        for(int r0=0;r0<span;r0++){
                            int b=a+d*(r0*r0/120-r0/3);
                            int width=std::max(1,5-r0*5/span);
                            dot(b,z-r0,width,j?lit:bone);px(b+width,z-r0,antler);
                            if(r0==span/2)ln(b,z-r0,b+13*d,z-r0-29,antler);
                        }
                        if(!j&&k%48==11){
                            chain(a,z,31);bell(a,z+31,12);box(a-4,z+42,7,14,loom);
                        }
                    }
                    u=a;v=z;
                }
            }
        }
        // Sun-bleached muzzle with a high nasal ridge and a split jaw.
        for(int j=0;j<=104;j++){
            int v=y-172+j;
            int w=j<15?10+j:j<37?25+(j-15)/3:j<49?32-(j-37)/2:
                j<65?26-(j-49):j<93?10-(j-65)/10:std::max(1,8-(j-93)/2);
            box(x-w-2,v,w*2+5,1,shade);
            for(int u=-w;u<=w;u++){
                int z=std::abs(u);
                float scour=.07f+.38f*float(z)/w+(hash(j/4,u/3)%17)*.008f;
                if(z<3&&j>28)scour=.065f;
                if(j>51&&z>w/2+1)scour+=.22f;
                if(j<60&&z>3&&j%7==0&&hash(u,j)%4==1)scour+=.1f;
                px(x+u,v,mix(antler,shade,scour));
            }
        }
        for(int d:{-1,1}){
            int a=x+d*21,v=y-134;
            stroke(x+11*d,v-10,x+32*d,v-5,5,bone);
            ln(x+10*d,v-14,x+32*d,v-9,antler);
            for(int j=-9;j<=8;j++){
                int w=int(std::sqrt(float(91-j*j))*.73f),b=a+d*j,z=v+int(j*.32f)+4;
                box(b,z-w,1,2*w+1,shade);px(b,z+w,antler);
            }
            ln(x+27*d,y-121,x+9*d,y-103,antler);
            ln(x+24*d,y-121,x+9*d,y-116,shade);
            ln(x+24*d,y-122,x+9*d,y-117,bone);
            for(int j=0;j<12;j++)box(x+d*(j/4+2)-1,y-90+j,3,1,shade);
            for(int j=0;j<10;j++){
                ln(x+36*d+j*5*d,y-144-j*2,x+34*d+j*5*d,y-154-j*3,j%3?woodTone():trim);
                if(j%2==0)ln(x+12*d,y-158+j,x+6*d,y-151+j,antler);
            }
            if(other){dot(a,y-129,3,hot);halo(a,y-129,35,hot,.42f);}
        }
        gemAt(x,y-155,8,loom,Gold);ln(x,y-145,x-2,y-136,shade);
        ln(x-2,y-136,x+2,y-130,shade);
        ln(x+2,y-130,x+1,y-117,shade);
        for(int i=0;i<49;i++){
            int a=x+(int(hash(i,2)%478+t*(4+i%8))%478)-239;
            int v=y-(int(hash(i,3)%302)-int(t*12)%302+302)%302;
            box(a,v,4,1,other?Teal:0xb97247);px(a+1,v-1,Gold);
        }
    }
    C woodTone(){return mix(plank,shade,.42f);}
    void gemAt(int u,int v,int radius,C a,C c){
        diamond(r,u,v,radius+1,Ink);diamond(r,u,v,radius,c);
        diamond(r,u,v,std::max(1,radius-2),a);
        if(radius>=5)diamond(r,u,v,2,c);else px(u,v,White);
    }
    void quay(int x,int y){
        // The list of the hull straightens and the main sail fills in Spirit.
        int deck=y-(other?81:46),mast=x+37;
        for(int d:{-1,1}){
            int a=x+d*209;
            pier(a,y+36,337,15);
            for(int u:{a-4,a+4})chain(u,y-327,213);
            cog(a,y-113,26,t*.22f*d);chainCurve(a,y-289,mast,y-233,56,0);
            orb(a,y-47,20,14,wall);cask(a-4,y+9,42);
        }
        for(int j=-176;j<=176;j++){
            int curve=(j*j)/534,uk=x+j;
            int high=deck-curve+(other?0:j/6);
            int low=deck+69-j*j/498;
            if(low<high)low=high+19;
            box(uk,high,1,low-high,0x221e2c);
            for(int k=0;k<low-high;k++){
                C c=mix(plank,shade,(k%9)/12.f);
                px(uk,high+k,k%10==0?shade:c);
            }
            box(uk,high,1,3,brass);
            if(j%18==0){
                timber(uk-2,high-16,5,21,plank);
                orb(uk,high+15,6,7,brass);orb(uk,high+15,5,5,other?hot:shade);
            }
        }
        int cap=deck-(other?184:154);
        timber(mast-6,cap,13,deck-cap+4,plank);
        for(int a:{mast-59,mast+52})ln(mast,cap,a,cap+37,trim);
        timber(mast-69,cap+30,125,6,brass);
        for(int k=-56;k<=49;k++){
            int span=other?90-k*k/210:60-k*k/166+int(hash(k/4,2)%22);
            if(!other&&(k%31==4||k%29==8||std::abs(k+29)<4))span/=4;
            C c=other?0x62939e:0x6f5952;
            for(int j=0;j<span;j++){
                int a=mast+k+int(9*std::sin(j*.029f+t*.65f+k*.012f));
                int v=cap+36+j;
                bool sigil=std::abs(k*k+(j-34)*(j-34)-361)<65||((std::abs(k)<3||std::abs(k)+std::abs(j-57)<6)&&j<61);
                px(a,v,sigil?bone:k%13==0?wall:mix(c,wall,.22f*(1+std::sin(k*.25f+t*.51f))));
            }
        }
        vane(mast,cap,38,loom,true);
        for(int d:{-1,1}){
            chainCurve(mast,cap+21,x+d*146,deck-52,24,16);
            chainCurve(mast,cap+34,x+d*175,deck-36,18,0);
        }
        int water=y-(other?25:9);
        // The recollection of a high tide is behind the quay, with light
        // from the portholes broken up by the wake.
        for(int w=0;w<45;w++){
            int span=257+int(std::sin(t+w*.28f)*4);
            box(x-span,water+w,span*2,1,mix(other?0x26505f:0x263c4a,shade,w/56.f));
            if(w<3)box(x-span,water+w,span*2,1,lit);
            for(int j=0;j<12;j++){
                int u=x+(j-6)*38+int(9*std::sin(t*2.4f+w*1.35f+j));
                int length=1+std::max(0,int(6*std::sin(t*2+w*.7f-j)));
                box(u,water+w,length,1,mix(hot,wall,w*.011f+.49f));
            }
        }
        for(int f:{-1,1})for(int j=0;j<4;j++){
            int u=x+f*(195+19*j);
            timber(u-5,y-46+(j&1)*5,11,72,woodTone());
            timber(u-7,y-45+(j&1)*5,15,6,trim);
            if(j>0)chainCurve(u,water-8,u-19*f,water-11,5,0);
        }
        int a=x-76;
        chain(a,0,y-165);
        hoop(a,y-166,17,17,brass);hoop(a,y-166,14,14,lit);
        for(int d:{-1,1}){
            stroke(a,y-155,a,y-73,6,shade);ln(a+d*5,y-155,a+d*5,y-73,brass);
            stroke(a,y-129,a+32*d,y-117,4,plank);
            stroke(a,y-73,a+30*d,y-91,6,shade);
            stroke(a+d*30,y-91,a+d*34,y-110,4,lit);
            ln(a,y-73,a+d*30,y-91,brass);
        }
        gemAt(a,y-119,10,wall,hot);
        for(int k=0;k<50;k++){
            int moteX=x-185+int(hash(k,12)%377);
            int v=y-(int(t*27)+k*71)%217;
            hoop(moteX,v,k%4+1,k%4+1,k%3?lit:cool);
        }
    }
    void orrery(int x,int y,bool final){
        int mid=y-(final?182:164);
        for(int d:{-1,1}){
            int a=x+d*174;
            pier(a,y+10,212,13);
            spire(a,y-201,26,50,5,final);
            chainCurve(a,y-190,x+d*107,mid,28,5);
            if(final)banner(a+23*d,y-184,114,27);
            else telescope(a+5,y-200);
            int q=x+d*206;
            mason(q-19,y-161,38,186,q+cx);
            curved(q,y-152,16,5,lit,brass);
            glass(q,y-76,13,82);
            for(int v:{76,71,27})timber(q-20,y-v,41,4,plank);
            for(int f:{-1,1})timber(q+f*14-2,y-76,5,89,plank);
            if(!final)lantern(q,y-70,15,.65f);
        }
        if(final){
            for(int j=-3;j<=3;j++){
                int a=x+j*38,v=y-172+j*j*6;
                glass(a,y-16,15,119+22-j*j*6);
                ln(a,v+84,a,v+125,brass);
            }
            curved(x,mid+33,152,13,shade,lit);
        }
        for(int d:{-1,1}){
            int root=x+98*d;
            stroke(root,y+7,x+51*d,mid+56,7,wall);
            ln(root,y,x+51*d,mid+56,trim);
            cog(x+51*d,mid+56,17,t*.3f*d,false);
        }
        float a=free?0:t*.061f;
        halo(x,mid,142,hot,.11f);
        hoop(x,mid,111,111,brass);hoop(x,mid,110,110,lit);hoop(x,mid,107,107,wall);
        hoop(x,mid,101,101,brass);
        for(int j=0;j<96;j++){
            float l=j*.06544985f+a;
            int u=int(110*std::cos(l)),v=int(110*std::sin(l));
            float len=j%8?.958f:.9f;
            ln(x+u,mid+v,x+int(u*len),mid+int(v*len),j%8?lit:bone);
        }
        for(int j=0;j<(final?7:12);j++){
            float l=j*6.283185f/(final?7:12)+a;
            int u=int(std::cos(l)*94),v=int(std::sin(l)*94);
            if(final){
                C q=(m.fallen[j]&wake::rulerBit)?wake::path(j).color:lit;
                orb(x+u,mid+v,13,13,shade);hoop(x+u,mid+v,12,12,q);
                sigil(r,x+u,mid+v,j,q,8);
                if(m.fallen[j]&wake::rulerBit)halo(x+u,mid+v,24,q,.43f);
            }else{
                gemAt(x+u,mid+v,5,wall,bone);ln(x+u,mid+v,x+u/3,mid+v/3,lit);
            }
        }
        for(int j=-1;j<=1;j++){
            float u=j*1.047f+a*3;
            hoop(x,mid,101,42,lit,u);hoop(x,mid,100,41,wall,u);
            hoop(x,mid,99,40,other?Teal:brass,u);
            int px0=x+int(100*std::cos(u)),py=mid+int(100*std::sin(u));
            dot(px0,py,6,shade);dot(px0,py,5,brass);dot(px0,py,3,hot);halo(px0,py,23,hot,.36f);
        }
        dot(x,mid,44,shade);dot(x,mid,42,lit);dot(x,mid,39,wall);
        C sun=other?0xbdfceb:final?0xffca69:0x93cae7;
        for(int k=-34;k<=34;k++){
            int w=int(std::sqrt(float(34*34-k*k)));
            box(x-w,mid+k,w*2+1,1,mix(sun,bone,.13f+.16f*std::sin(k*.75f)));
        }
        if(other&&!final){
            for(int j=-33;j<=33;j++){
                int d=int(std::sqrt(float(33*33-j*j)));
                for(int u=-d;u<=d;u++)if((j+1)*(j+1)+(u-14)*(u-14)<33*33)px(x+u,mid+j,wall);
            }
        }
        if(final){
            orb(x,mid,31,31,shade);sigil(r,x,mid,6,sun,25);
            diamond(r,x,mid,8,sun);diamond(r,x,mid,4,shade);
        }
        halo(x,mid,68,hot,.29f);
    }
    void tree(int x,int floor){
        int root=floor-28;
        for(int a=-78;a<=78;a++){
            int h=std::abs(a)<30?172:20+int(121*std::exp((30-std::abs(a))*.072f));
            for(int j=0;j<h+40;j++){
                int u=a+int(7*std::sin(j*.049f));
                C c=mix(0x281b2b,0x5a3933,(a+91)%7/8.f);
                px(x+u,root-j+40,j>21?c:shade);
            }
        }
        C green=other?0x458c86:0x5c763e;
        for(int d:{-1,1})for(int j=0;j<4;j++){
            int a=x,b=root-42-j*21;
            for(int k=0;k<96;k++){
                int u=x+d*k*(5-j)/2,v=root-52-j*30-k/2-k*k/187+int(11*std::sin(j+k*.1f));
                int thick=std::max(1,18-k/6);
                stroke(a,b,u,v,thick+2,shade);
                stroke(a,b-1,u,v-1,thick,0x422a30);
                ln(a,b-thick,u,v-thick,woodTone());
                if(k>43&&k%3==0){
                    unsigned s=hash(k+j*17,d);
                    int crownX=u+int(s%39)-19,n=v-9-int(s%36);
                    stroke(u,v,crownX,n+10,3,woodTone());
                    dot(crownX,n,18,0x1c2e2b);dot(crownX-3,n-7,14,mix(green,wall,.47f));
                    for(int q=0;q<53;q++){
                        unsigned z=hash(q,k+j*19);
                        int tx=crownX+int(z%35)-17,ty=n-19+int((z>>7)%24);
                        box(tx,ty,2+int((z>>5)%5),1+int(z%3),q%4?green:mix(0x339175,wall,.46f));
                        if(q%9==3||other){
                            px(tx,ty-1,q%3?0xf4cdaa:hot);
                            if(q%3)px(tx+2,ty,other?White:0xeea694);
                        }
                    }
                }
                if((k==58||k==83)&&j==0){
                    int height=52+int(hash(u+cx,v+cy)%39);
                    for(int f:{-1,1})ln(u+f*6,v,u+f*20,v+height,0xbdb698);
                    for(int n=-19;n<=19;n++){
                        int drop=15-n*n/28;
                        box(u+n,v+height,1,drop,n%3?plank:trim);
                        px(u+n,v+height-drop/3,bone);
                    }
                    if(other){orb(u,v+height-4,10,4,hot);halo(u,v+height,46,Teal,.32f);}
                }
                if(k==41&&j==0)lantern(u,v,56);
                a=u;b=v;
            }
        }
        orb(x,root-75,25,44,shade);hoop(x,root-75,25,44,bone);
        orb(x,root-71,20,38,wall);gemAt(x,root-79,17,0x28423d,hot);
        halo(x,root-78,84,hot,.21f);
        for(int j=0;j<49;j++){
            int u=x+(j*23)%445-222+int(9*std::sin(t+j));
            int v=floor-244+(int(t*17)+j*17)%220;
            box(u,v,3,2,j%2?0xe2a597:0xffe5c4);px(u+2,v+2,hot);
        }
    }
    void boiler(int x,int y){
        int pivot=y-144;
        for(int d:{-1,1}){
            mason(x+202*d-35,y-317,70,353,d);
            for(int j=0;j<4;j++){
                int a=x+d*(116+j*38),v=pivot-69+j*34;
                C patina=mix(0x98523a,wall,j*.08f);
                box(a-12,-3,25,y+24,shade);box(a-10,-3,21,v+8,patina);
                box(a-8,-3,3,v+7,trim);
                for(int b=v;b>0;b-=47)timber(a-16,b,32,9,plank);
                int root=d<0?a:x;
                timber(root,v,std::abs(a-x),13,plank);
                ln(root,v+2,d<0?x:a,v+2,patina);
                cog(a,v,15,-t*(1-j*.08f),false);
            }
            for(int j=0;j<3;j++)cog(x+d*(138+j*41),y-72-j%2*40,29+j*5,(j%2?1:-1)*t*.39f*d);
            int shift=int(18*std::sin(2.4f*t+d));
            int col=x+89*d;
            timber(col-10,0,21,y+27,trim);
            timber(col-17,y-153+shift,35,141,wall);
            for(int j=0;j<8;j++){
                int v=y-148+j*15+shift;
                box(col-12,v,25,7,shade);box(col-10,v+2,21,3,quiet?Teal:hot);
                halo(col,v+1,19,hot,.16f);
            }
            lantern(col,y-215,22);
            for(int j=0;j<16;j++){
                int z=(j*7+int(t*28))%142;
                int a=col+d*16+int(std::sin(.017f*z+j)*z*.17f);
                orb(a,y-170-z+shift,6+z/13,3+z/26,mix(shade,wall,(j%9)*.1f));
            }
        }
        cog(x,pivot,80,t*.16f);
        dot(x,pivot,46,shade);dot(x,pivot,43,brass);dot(x,pivot,39,0xbca084);
        for(int j=0;j<23;j++){
            float a=j*.176f-3.48f;
            int u=int(35*std::cos(a)),v=int(35*std::sin(a));
            ln(x+u,pivot+v,x+8*u/10,pivot+8*v/10,j<17?wall:0xab3631);
        }
        float a=quiet?-2.84f:-.65f+.31f*std::sin(t*1.5f);
        stroke(x,pivot,x+int(31*std::cos(a)),pivot+int(31*std::sin(a)),1,0x963634);
        dot(x,pivot,5,wall);box(x-25,pivot+12,51,13,wall);
        for(int j=-1;j<=1;j++)box(x+j*13-4,pivot+15,9,7,j==1?0xa54536:lit);
        for(int k=-4;k<=4;k++){
            int h=27+int(6*std::sin(t*4+k));
            timber(x-6+k*14,y-h-21,10,h+58,shade);box(x-4+k*14,y-h-16,5,h+17,hot);
        }
        halo(x,y-25,100,hot,.19f);
    }
    void cloister(int x,int y){
        for(int j=-3;j<=3;j++){
            int u=x+j*68;int h=242-j*j*12;
            pier(u-34,y+36,h+33,8);glass(u,y-63,22,h-79);
            if(j%2)bookshelf(u-36,y-20,72,5,j+8);
            curved(u,y-h+9,25,10,shade,lit);
            for(int q=0;q<4;q++){
                int a=u-31+q*14,v=y-56-(q*11)%17;
                box(a-2,v,4,y-v,0x92826c);dot(a,v-3,2,lamp);
                halo(a,v-3,17,hot,.29f);
            }
        }
        for(int d:{-1,1}){
            chainCurve(x+d*241,y-184,x,y-248,73,14);
            int u=x+d*132;
            for(int j=0;j<25;j++){
                int a=u+int(9*std::sin(j*.28f+t*.54f)),v=y-189+j*6;
                box(a-11,v,23,7,mix(wall,bone,.55f));
                for(int h=0;h<6;h++)box(a-8+3*h,v+2,1,2+(int(hash(j,h)%4)),shade);
            }
        }
        int v=y-165;
        dot(x,v,93,shade);hoop(x,v,92,92,trim);hoop(x,v,88,88,lit);
        for(int j=0;j<16;j++){
            float a=j*.3926991f;
            int u=int(53*std::cos(a)),b=int(53*std::sin(a));
            for(int k=-11;k<=11;k++){
                int w=26-std::abs(k)*2;
                float l=a+k*.015f;
                ln(x+int((53-w)*std::cos(l)),v+int((53-w)*std::sin(l)),
                   x+int((53+w)*std::cos(l)),v+int((53+w)*std::sin(l)),
                   std::abs(k)>9?brass:mix(j%2?cool:hot,wall,.4f+std::abs(k)*.03f));
            }
            hoop(x+u,v+b,26,10,trim,a);orb(x+u,v+b,5,5,wall);dot(x+u,v+b,2,bone);
        }
        hoop(x,v,82,82,brass);roundel(x,v,29,id);halo(x,v,97,hot,.13f);
    }
#include "render_relics.inc"
#include "render_workshop.inc"
    void vista(){
        if(!wake::active(g))return;
        if(id==0||id==2||id==5||id==6)farHall();
        workshop();
        cable(wake::shaft(id));cable(wake::mouth(id));
        if(focus>=-340&&focus<=ScreenW+340){
            switch(id){
                case 0:bakery(focus,base);break;
                case 1:hunt(focus,base);break;
                case 2:quay(focus,base);break;
                case 3:orrery(focus,base,false);break;
                case 4:tree(focus,base);break;
                case 5:boiler(focus,base);break;
                case 6:cloister(focus,base);break;
                case 7:orrery(focus,base,true);break;
            }
        }
    }
};

void renderLegacy(Renderer& r,const Game&g){
    const auto& art=g.vigil;
    if(art.cast<0||(art.shield<=0&&art.display<=0))return;
    VigilArt ink(r,g);
    int ox=int(g.cameraX),oy=int(g.cameraY),f=art.facing;
    int x=int(art.start)-ox,y=int(art.floor)-oy-14;
    int a=int(art.end)-ox,b=int(art.top)-oy-14;
    int u=int(g.player.x)-ox,v=int(g.player.y)-oy-14;
    float t=1-art.display/.53f,life=1-t;
    using C=uint32_t;
    C rim=wake::path(art.cast).color,shadow=mix(rim,Ink,.54f);
    if(art.cast==6&&art.shield>0){
        float angle=g.reducedMotion?0:g.time;
        ink.hoop(u,v,16,23,rim);
        for(int j=0;j<6;j++){
            int xx=u+int(16*std::cos(angle+j*1.0472f)),yy=v+int(23*std::sin(angle+j*1.0472f));
            ink.gemAt(xx,yy,4,shadow,rim);
        }
        ink.halo(u,v,36,rim,.11f);
        if(art.display<=0)return;
    }
    if(g.reducedMotion){r.glow(u,v,34,rim,life*.31f);return;}
    float e=1-life*life;
    if(art.cast<=1){
        int head=x+int((a-x)*std::min(1.f,e*1.5f));
        int tail=x+int((a-x)*std::max(0.f,e*1.5f-.5f));
        for(int n=0;n<29;n++){
            int xx=tail+(head-tail)*n/28,yy=y+(art.cast?int(9*std::cos(n*.31f)):int(std::sin(n+t)*4)+4);
            int z=1+int(4*life*n/28);
            r.circle(xx,yy,z,n%4?rim:White);r.pixel(xx,yy-3-int(hash(n,37)%13),rim);
            if(art.cast)r.line(xx,yy+6,xx-11*f,yy+8,shadow);
        }
        if(art.cast)ink.hoop(head,y,6,19,rim,-f*.41f);
        else {
            ink.cog(head,y,14,t*12*f);
            if(art.reinforced){
                int back=x+int((art.back-g.cameraX-x)*std::min(1.f,e*1.5f));
                int tip=x+int((art.back-g.cameraX-x)*std::max(0.f,e*1.5f-.5f));
                r.line(back,y-1,tip,y-1,rim);
                ink.cog(back,y,12,-t*12*f);r.glow(back,y,23,rim,.35f*life);
            }
        }
        r.glow(head,y,31,rim,.39f*life);
    }else if(art.cast==3){
        int pairs=art.reinforced?2:1;
        for(int j=-pairs;j<=pairs;j++){
            int xx=a+j*54,d=std::max(1,int(life*8));
            r.blend(xx-d,b-150,2*d+1,176,rim,.32f*life);
            r.line(xx,b-150,xx,b+15,mix(White,rim,t));
            ink.hoop(xx,b-130,17,6,rim);
            ink.hoop(xx,b+10,16,4,shadow);
            r.glow(xx,b,29,rim,.32f*life);
            for(int k=0;k<21;k++){
                int side=int(hash(k,j+41)%23)-11;
                r.pixel(xx+side,b+11-int(hash(j+14,k)%96*t),rim);
            }
        }
    }else if(art.cast==4){
        for(int j=-4;j<=4;j++){
            int z=x+j*30,top=int(e*(32+hash(j,17)%31));
            for(int k=0;k<top;k++){
                int xx=z+int((j+1)*k*.066f+5.8f*std::sin(k*.135f+j+e*4));
                int yy=y+17-k;
                r.rect(xx-1,yy,3,1,shadow);r.pixel(xx-1,yy,rim);
                if(k%17==6)ink.orb(xx+2,yy-2,4,2,rim);
            }
        }
    }else if(art.cast==6){
        if(art.shield<=0){
            r.line(x,y,a,b,shadow);r.line(x+2,y-3,a+3,b,rim);
            ink.hoop(a,b,6+int(t*19),6+int(t*19),rim,t);
        }
    }else{
        int radius=int(e*(art.cast==7?74:art.cast==5&&art.reinforced?234:164));
        for(int j=0;j<52;j++){
            float z=j*6.283185f/52+(art.cast==2?1:-1)*e;
            int h=art.cast==7?radius/3:radius;
            int xx=x+int(radius*std::cos(z)),yy=y+int(h*std::sin(z));
            r.line(xx,yy,x+int((radius+4)*std::cos(z+.058f)),y+int((h+4)*std::sin(z+.058f)),j%3?rim:White);
            if(j%4==0)diamond(r,xx,yy,1+int(life*4),rim);
            if(art.cast==5&&j%3==0)r.line(xx,yy,x+int(radius*.85f*std::cos(z)),y+int(h*.85f*std::sin(z)),shadow);
        }
    }
}
