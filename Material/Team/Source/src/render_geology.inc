// Seamless field of fractured rock. Warped Voronoi distances describe the
// fractures, lit northern facets and dark undersides. No tile borders are baked.
struct Lithograph {
    struct Sample {uint8_t rock,slate;int8_t fold;};
    std::vector<Sample> ore;
    Lithograph():ore(512*512){
        constexpr double t=6.283185307179586/512.;
        for(int y=0;y<512;y++)for(int x=0;x<512;x++){
            int ax=x+64+int(7*std::sin(t*(3*y+2*x))+1.5*std::sin(t*(15*y-2*x)));
            int ay=y+64+int(11*std::sin(t*(x*2-y))+3*std::sin(t*(x*7+y*5))+1.23*std::cos(t*(x*17-y*11)));
            int col=ax/32,row=ay/16,dy=0,dx=0,v1=99999,v2=v1;
            unsigned cell=0;
            for(int j=row-1;j<=row+1;j++)for(int i=col-1;i<=col+1;i++){
                unsigned n=hash(i&15,(j&31)+231);
                int a=ax-(i*32+4+int(n%24)),b=ay-(j*16+2+int((n>>6)%12));
                int v=std::max(std::abs(a)*4,std::abs(b)*7)+std::abs(a-b*2)+std::abs(a+b*2);
                if(v<v1){v2=v1;v1=v;cell=n;dy=b;dx=a;}
                else if(v<v2)v2=v;
            }
            unsigned grain=hash(x,y);
            int d=v2-v1;
            int light=24+int(cell%17)+(dy<-2?4:dy>3?-6:0)+int(grain%4);
            if(d<7)light-=15;
            else if(d<18&&(dy<-1||dx<-4))light+=7+int((cell>>6)%14);
            else if(v1>68&&dy>=2)light-=6;
            if(grain%35==1)light+=7;
            if((cell>>11)%23==0&&d<34&&d>5)light+=22;
            // Bent sediment bands, mineral faults and seams in a toroidal
            // texture. Rock faces can cross an arbitrary number of map cells.
            int bend=int(13*std::sin(t*(x*2+y))+6*std::cos(t*(y*3-x*3))+3*std::sin(t*(x*8-y*5)));
            int line=(ay+bend/2+int((grain>>6)%3))&31;
            int bedding=27+int(hash(ax/10,(ay+bend/2)>>3)%8)+int(grain%6);
            if(line<2||line==7||line==18)bedding-=11;
            if(line==3||line==9||line==23)bedding+=8;
            if(grain%177==0)bedding+=25;
            int stratum=int(7*std::sin(t*(x*4-y*2))+10*std::cos(t*(x*2+y*3))+7*std::sin(t*(x+y*6)));
            int fraction=std::clamp((stratum+6)*3,0,32);
            int l=(light*(32-fraction)+bedding*fraction)/32;
            if(v2-v1<6&&fraction>20&&grain%7<3)l-=4;
            l+=int(4*std::cos(t*(3*y+x))+4*std::sin(t*(x*2-y)));
            ore[y*512+x]={uint8_t(std::clamp(l,0,94)),uint8_t(fraction),int8_t(bend)};
        }
    }
    Sample at(int x,int y)const{return ore[((y&511)<<9)+(x&511)];}
};

struct Earth {
    Renderer& r;
    const Game& g;
    const Room& m;
    const Lithograph& field;
    using C=uint32_t;
    C stone,edge,grass,root;
    int cx,cy;
    struct Stratum {C swatch[96];};
    Stratum shades[5],silts[5];
    static const Lithograph& plate(){static const Lithograph baked;return baked;}
    Earth(Renderer& r,const Game& g,C ground,C rim,C moss,int biome)
        :r(r),g(g),m(g.room()),field(plate()),stone(ground),edge(rim),grass(moss),
         root(mix(0x734239,ground,.32f)),cx(int(g.cameraX)),cy(int(g.cameraY)){

        if(!g.spirit){
            if(biome==0){grass=0x739957;stone=0x433b45;edge=0xb7b665;}
            if(biome==1){grass=0xbd7441;stone=0x47353d;edge=0xcfa669;}
            if(biome==2){grass=0x5eaa8c;stone=0x224553;edge=0x89d0af;}
            if(biome==3||biome==5){grass=0x99617b;stone=0x41354a;edge=0xc8877e;}
            if(biome==4||biome==6||biome==12){grass=0x78a54f;stone=0x334640;edge=0xbdcb75;}
            if(biome==9){grass=0xa55740;stone=0x4e3338;edge=0xe19b53;}
        }else {grass=0x687ca3;stone=0x393255;edge=0xac97c8;}
        for(int k=0;k<5;k++){
            C mid=k==4?mix(stone,0x4d294c,.70f):k==1?mix(stone,0x613d36,.46f):k==2?mix(stone,0x234857,.56f):k==3?mix(stone,0x274161,.55f):stone;
            constexpr C silt[]={0x593939,0x5c3934,0x205752,0x45436c,0x6c3947};
            C light=k==4?0xd2ae84:k==0?0xaf9275:k==1?0xd49867:k==2?0x6db4a1:0x6988be;
            for(int i=0;i<96;i++){
                C paint=i<48?mix(0x0c101e,mid,i/48.f):mix(mid,light,(i-48)*.011f);
                shades[k].swatch[i]=paint;
                C layer=mix(mid,silt[k],g.spirit?.32f:.55f);
                silts[k].swatch[i]=i<50?mix(0x0b0c1a,layer,i/50.f):mix(layer,light,(i-50)*.012f);
            }
        }
    }
    static int layerAt(int y){return y<545?0:y<755?1:y<1015?2:y<1330?3:4;}
    C strata(Lithograph::Sample a,int y,int lux)const{
        int k=layerAt(y+a.fold*2);
        return (a.slate>20?silts[k]:shades[k]).swatch[std::clamp(lux,0,95)];
    }
    void rock(int tx,int ty){
        int xx=tx*Tile,yy=ty*Tile,l=xx-cx,t=yy-cy;
        bool top=m.at(tx,ty-1)==TileKind::Air;
        bool bot=m.at(tx,ty+1)==TileKind::Air;
        bool left=m.at(tx-1,ty)==TileKind::Air,right=m.at(tx+1,ty)==TileKind::Air;
        int layer=layerAt(yy);
        bool nearFloor=top||m.at(tx,ty-2)==TileKind::Air;
        const auto& base=shades[layer].swatch;
        Grade ramp=stoneGrade(m,tx,ty);
        bool high=ty<33;
        if(!top&&!left&&!right&&!bot){
            int bias=nearFloor?1:-7;
            if(!nearFloor&&m.at(tx-1,ty)==TileKind::Stone&&m.at(tx+1,ty)==TileKind::Stone
                &&m.at(tx,ty+2)==TileKind::Stone&&m.at(tx,ty-3)==TileKind::Stone)bias-=4;
            for(int j=std::max(0,-t);j<std::min(16,r.height-t);j++){
                for(int i=std::max(0,-l);i<std::min(16,r.width-l);i++){
                    auto a=field.at(xx+i,yy+j);
                    r.pixels[(t+j)*r.width+l+i]=strata(a,yy+j,a.rock+bias);
                }
            }
            return;
        }
        for(int i=0;i<16;i++){
            int wx=xx+i,u=l+i;
            if(u<0||u>=r.width)continue;
            unsigned v=hash(wx,ty);
            int wave=int(hash(wx/3,ty)%3);
            int topCut=ramp.angled()?int(ramp.at(i+.5f)+.5f):0;
            if(top&&!ramp.angled()){
                int d=std::min(left?i:16,right?15-i:16);
                if(d<=5)topCut+=(6-d)*(6-d)/7;
            }
            int floor=16;
            if(bot){
                int d=std::min(left?i:16,right?15-i:16);
                if(d<=7)floor-=(8-d)*(8-d)/9;
                floor-=int(hash(wx/4,ty)%3)+(v&1);
            }
            for(int j=topCut;j<floor;j++){
                int wy=yy+j;
                int profile=1+int(hash(wy/4,tx)%3)+int(hash(wy,tx)%2);
                int dx=std::min(left?i:99,right?15-i:99);
                // The cut face of a cliff. Do not erode the end of a ramp.
                if(!ramp.angled()&&dx<profile-1)continue;
                auto a=field.at(wx,wy);int lux=a.rock;
                int lit=std::min(top?j-topCut:99,dx-profile+1);
                if(lit<=1)lux+=18;
                else if(lit<=6)lux+=5;
                else lux-=3;
                if(bot&&j>floor-4)lux-=13;
                if(right&&i>=12)lux-=7;
                C tint=strata(a,wy,lux);
                if(top&&j-topCut<(6+wave+int(v%3))&&high)tint=mix(tint,root,.55f);
                if((j<4&&m.at(tx,ty-1)==TileKind::Water)||(i<4&&m.at(tx-1,ty)==TileKind::Water)||
                   (i>11&&m.at(tx+1,ty)==TileKind::Water))tint=mix(tint,0x67b5a1,.11f+float(v%9)*.014f);
                if(left&&i==profile-1)tint=mix(tint,edge,.33f);
                r.pixel(u,t+j,tint);
            }
            if(top){
                int start=t+topCut;
                if(!ramp.angled()&&((left&&i<2)||(right&&i>13)))continue;
                C turf=layer==4?0x966074:high?grass:layer==1?0x896148:layer==2?0x4d8678:0x526289;
                C rim=layer==4?0xe29c88:high?edge:layer==1?0xca9767:layer==2?0x6fbda2:0x859fba;
                int fringe=high?3+wave+int((v>>8)%3):2+wave;
                int offset=high?int(v%2)+wave/2:0;
                for(int j=-offset;j<fringe;j++){
                    C c=mix(turf,base[31],.12f*(j+1)+float(hash(wx,j)%8)*.021f);
                    if(j==-offset)c=mix(turf,rim,.4f+float((v>>4)%6)*.11f);
                    r.pixel(u,start+j,c);
                }
                if(high&&v%4==1){
                    int h=2+int(v%7),dir=v%3==0?-1:1;
                    r.line(u,start-1,u+dir*h/3,start-h,mix(grass,rim,.32f));
                    if(v%9==0)r.pixel(u+dir*(h/3),start-h-1,rim);
                }
            }
        }
    }
    void roots(int x,int y,int len,int dir,int n,unsigned seed,C bark){
        int a=x,b=y;
        for(int i=0;i<len;i++){
            a+=int(hash(seed,i/3)%3)-1;
            if(i%3==0)a+=dir;
            b++;
            r.line(x,y,a,b,bark);
            if(n>=2)r.pixel(a-1,b,mix(bark,0xc08654,.26f));
            if(i==len/3&&n>0)roots(a,b,len*3/4,-dir,n-1,seed+9,mix(bark,Ink,.15f));
            x=a;y=b;
        }
    }
    void frond(int x,int y,int h,int d,C c){
        int a=x,b=y;
        for(int j=0;j<h;j++){
            int u=x+d*(j*j)/(h*2),v=y-j;
            r.line(a,b,u,v,c);a=u;b=v;
            if(j>=h/4&&j%3==0){
                for(int s:{-1,1}){
                    int len=(h-j)*6/h+1;
                    r.line(u,v,u+s*len,v-3,mix(c,edge,.145f));
                    r.line(u,v+1,u+s*len,v-2,c);
                }
            }
        }
    }
    void mushroom(int x,int y,int h,int w,C cap){
        int d=h%2?-1:1;
        r.line(x,y,x-d,y-h/2,0x9a8277);r.line(x-d,y-h/2,x+d,y-h,0xaa9a84);
        r.line(x+1,y,x+1+d,y-h,0x544457);
        for(int j=-w;j<=w;j++){
            int k=(w*w-j*j)/(w+1)*2/3;
            r.rect(x+d+j,y-h-k,1,k+2,mix(cap,Ink,j>1?.33f:.02f));
            r.pixel(x+d+j,y-h-k,mix(cap,White,.35f));
            if(hash(j,h)%5==0)r.pixel(x+d+j,y-h,0xf5b46a);
        }
    }
    void cluster(int x,int y,int radius,C color,unsigned s){
        for(int j=-radius;j<=radius;j++)for(int i=-radius;i<=radius;i++){
            unsigned k=hash(i+x+cx,j+y+cy+s);
            if(i*i+j*j*2>radius*radius-int(k%unsigned(5*radius)))continue;
            C c=mix(color,Ink,.2f+.18f*float(j)/radius);
            if((k>>6)%5==0)c=mix(c,grass,.4f);
            if(j<0&&k%7==1)c=mix(c,edge,.21f);
            r.pixel(x+i,y+j,c);
        }
    }
    void lode(int tx,int ty){
        int id=pack::mineral(g,tx,ty);
        if(id<0)return;
        int x=tx*16-cx,y=ty*16-cy;
        unsigned s=hash(tx,ty+101);
        int u=x+5+int(s%7),v=y+5+int((s>>15)%7);
        bool glow=g.kit.lamp>0||g.save.city.familiar==5;
        C tint=pack::item(id).color;
        C lit=mix(tint,White,.31f),base=mix(tint,Ink,glow?.16f:.40f);
        C shadow=mix(base,Ink,.59f);
        float light=g.reducedMotion?.58f:.5f+.5f*std::sin(g.time*2+(tx+ty)*.68f);
        for(auto pt:{std::pair<int,int>(tx+1,ty),{tx,ty+1}}){
            if(pack::mineral(g,pt.first,pt.second)!=id)continue;
            unsigned k=hash(pt.first,pt.second+101);
            int a=pt.first*16-cx+5+int(k%7),b=pt.second*16-cy+5+int((k>>15)%7);
            int i=(a+u)/2+int(k%5)-2,j=(b+v)/2+int(s%7)-3;
            r.line(u,v+1,i,j+1,shadow);r.line(i,j+1,a,b+1,shadow);
            r.line(u,v,i,j,base);r.line(i,j,a,b,base);
            r.pixel(i,j,lit);
        }
        for(int i=0;i<5;i++){
            unsigned k=hash(s,i);
            int a=i?x+2+int(k%12):u,b=i?y+3+int((k>>9)%11):v;
            int h=(i?1+int(k%2):3);
            if(g.spirit){
                diamond(r,a,b,h+1,shadow);
                diamond(r,a,b-1,h,base);
                r.line(a-h+1,b-1,a,b-h,mix(tint,lit,light));
                r.pixel(a-1,b,tint);
            }else{
                r.line(a-h-1,b+1,a+h,b-h+1,shadow);
                r.line(a-h,b,a+h,b-h,base);
                r.line(a-h,b-1,a+h-1,b-h-1,tint);
                r.pixel(a-1,b-2,lit);
            }
        }
        if(glow||g.spirit)r.glow(u,v,glow?21:13,tint,glow?.34f:.12f);
        if(light>.95f){r.pixel(u,v-4,White);r.pixel(u+1,v-4,tint);r.pixel(u,v-5,tint);}
    }
    void decorate(int tx,int ty){
        if(m.at(tx,ty)!=TileKind::Stone)return;
        int xx=tx*16,yy=ty*16;
        unsigned s=hash(tx+393,ty*3);
        int u=xx-cx+4+(s%9),v=yy-cy;
        if(m.at(tx,ty-1)==TileKind::Air){
            int offset=int(stoneGrade(m,tx,ty).at(float(u+cx-xx)));
            v+=offset;
            if(s%6==0)roots(u,v+3,15+int(s%23),s%5?1:-1,2,s,mix(root,edge,.21f));
            for(const auto& a:m.buildings){
                if(ty==a.floor&&tx>=a.x&&tx<a.x+a.width)return;
            }
            if(ty<34){
                if(s%3!=1){
                    frond(u,v,9+int(s%12),-1,mix(grass,Ink,.31f));
                    frond(u+1,v,7+int((s>>8)%15),1,mix(grass,Ink,.15f));
                }
                if(s%7==2||s%11==1){
                    for(int a=-2;a<3;a++){
                        int h=7+int(hash(a,tx)%14);
                        int p=u+3*a;
                        r.line(u,v,p,v-h,grass);
                        diamond(r,p,v-h,1,g.spirit?0x9ccef4:a%2?0xe89357:0xffcb77);
                        r.pixel(p,v-h-1,0xfbd7a5);
                    }
                }
                if(s%6==3)cluster(u,v-3,10,mix(grass,Ink,.27f),s);
            }else if(s%4==2){
                C cap=ty>83?0xc775a1:ty<48?0xc86545:ty<70?0x4fb09c:0x748fc6;
                for(int j=-1;j<=1;j++)mushroom(u+j*8,v,5+int(hash(j,tx)%13),4+int(hash(ty,j)%4),cap);
                if(ty>48)r.glow(u,v-9,29,cap,.17f);
            }else if(s%5==1){
                frond(u,v,12+int(s%11),-1,0x4f7774);frond(u+1,v,15,+1,0x3e5a61);
            }else if(s%5==3){
                C crystal=ty>83?0xd27865:ty<50?0xb26c55:ty<68?0x528e85:0x5e6daa;
                for(int a=-1;a<=1;a++){
                    int h=11+int(hash(a,tx)%22);
                    int w=3+int(hash(ty,a)%3);
                    for(int j=0;j<h;j++){
                        int d=(j*2<h)?w:std::min(w,(h-j)/2);
                        int x=u+a*(5+j/4);
                        r.rect(x-d,v-j,d+1,1,mix(crystal,White,.19f));
                        r.rect(x+1,v-j,d,1,mix(crystal,Ink,.34f));
                        r.pixel(x-d,v-j,mix(crystal,White,.48f));
                    }
                }
                r.glow(u,v-18,34,crystal,.20f);
            }
        }
        if(m.at(tx,ty+1)==TileKind::Air){
            int base=yy+11-cy;
            if(s%3==0){
                int len=14+int((s>>7)%41);
                for(int i=-5;i<=5;i+=5){
                    int n=len-int(hash(i,ty)%13);
                    int last=u+i;
                    for(int k=0;k<n;k++){
                        if(m.at((u+cx+i)/16,(base+cy+k)/16)==TileKind::Stone&&k>6)break;
                        int a=u+i+int(std::sin(.22f*k+tx+i)*2);
                        C c=ty>62?0x3c6870:0x4e664e;
                        r.line(last,base+k-1,a,base+k,c);last=a;
                        if(k%4==0){int d=k%8?-1:1;r.line(a,base+k,a+3*d,base+k+2,mix(c,grass,.53f));}
                    }
                }
            }else if(s%4!=0){
                for(int i=-1;i<=1;i++){
                    int ht=8+int(hash(tx,i+ty)%28);
                    int width=2+int(hash(tx,i*3)%6);
                    for(int j=0;j<ht;j++){
                        int d=width*(ht-j)*(ht-j)/(ht*ht);
                        int x=u+6*i+j*i/12;
                        C c=shades[ty>54?3:1].swatch[19+(i+1)*4];
                        r.rect(x-d,base+j,2*d+1,1,c);
                        r.pixel(x-d,base+j,mix(c,edge,.17f));
                    }
                }
            }
        }
    }
};
