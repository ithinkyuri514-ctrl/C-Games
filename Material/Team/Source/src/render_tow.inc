// The same silhouettes appear over a mainland door and at full scale on
// the other side. Coordinates are world pixels after subtracting cx,cy.
struct TowArt:Scrawl {
    const Game& g;
    int cx,cy,k;
    float t;
    bool soul;
    C lamp,iron,gleamEdge,trim,plaster,roof,amber;
    TowArt(Renderer& ink,const Game& game,int district=-1):
        Scrawl{ink},g(game),cx(int(g.cameraX)),cy(int(g.cameraY)),k(district<0?tow::id(g):district),
        t(g.reducedMotion?1.73f:g.time),soul(g.spirit){
        lamp=soul?0x72efe0:tow::place(k).light;
        iron=soul?0x132340:0x221b2b;
        gleamEdge=soul?0x60ccdb:0xe0a56e;
        trim=soul?0x396c8a:0x9d5541;
        plaster=soul?0x263e61:0x58323b;
        roof=soul?0x294f75:0x97503a;
        amber=soul?0xb4fff1:0xffd585;
        if(!soul){
            constexpr C clays[]={0x823838,0x83513c,0x337475,0x60496e,0x426374,0xb46e39,
                                  0x805347,0x974c30,0x587276,0xb04730,0x536846,0x3f4874};
            roof=clays[k];plaster=mix(0x342232,roof,.4f);
        }
    }
    using T=TileKind;
    std::string tr(const char* zh,const char* en)const{return city::tr(g,zh,en);}
    bool on(int u,int marg=172)const{return u>=-marg&&u<=r.width+marg;}
    int ground(int u)const{
        int x0=std::clamp((u+cx)/16,1,g.room().w-2);
        int i=g.room().h-1;
        while(i>1&&g.room().at(x0,i-1)==T::Stone)i--;
        return i*16-cy;
    }
    void pin(int a,int v,int rad,bool lit){
        oval(a,v,rad+1,rad+1,iron);oval(a,v,rad,rad,trim);
        oval(a,v,rad-1,rad-1,lit?lamp:plaster);
        b(a-1,v-rad,3,1,lit?0xfffdcd:gleamEdge);
        if(lit)gleam(a,v,18,lamp,.4f);
    }
    void plank(int a,int v,int u,int e,int w,bool light=false){
        seg(a,v,u,e,iron,w+3);
        seg(a,v,u,e,light?trim:plaster,w);
        int dx=std::abs(e-v)>std::abs(u-a)?-w/2:0,dy=dx?0:-w/2;
        seg(a+dx,v+dy,u+dx,e+dy,light?gleamEdge:trim);
        seg(a-dx/2,v-dy/2,u-dx/2,e-dy/2,mix(iron,plaster,.44f));
        p(a,v,gleamEdge);p(u,e,gleamEdge);
    }
    void rope(int a,int v,int u,int e,int slack,C c,int w=1){
        if(slack<=0){seg(a,v,u,e,c,w);return;}
        int x0=a,y0=v;
        for(int j=1;j<=16;j++){
            int x1=a+(u-a)*j/16,y1=v+(e-v)*j/16+slack*j*(16-j)/64;
            seg(x0,y0,x1,y1,c,w);x0=x1;y0=y1;
        }
    }
    void pennant(int a,int v,int d0,C cloth,int w,bool longTail=false){
        int last=0;
        for(int j=0;j<w;j++){
            int u=a+d0*j;
            int h=longTail?std::max(2,w/3-j/6-(j>w*7/10?j-w*7/10:0)):std::max(1,(w-j)/3);
            int move=int((j*.12f)*std::sin(t*3-j*.19f+a*.3f));
            int e=v+move;
            b(u,e,1,h,mix(cloth,iron,.25f+.25f*std::cos(t*3-j*.19f+a*.3f)));
            b(u,e+(h*2)/3,1,1,mix(cloth,amber,.43f));
            if(j>0&&move!=last)seg(u-d0,v+last,u,e,cloth);
            last=move;
        }
        b(a-1,v-2,3,w/3+4,iron);p(a,v-1,amber);
    }
    void light(int u,int e,int l,bool lit,int size=4){
        int a=u+int(std::sin(t*1.7f+u*.012f)*std::min(4,l/9)),v=e+l;
        seg(u,e,a,v,iron);seg(u+1,e,a+1,v,trim);
        oval(a,v,size+2,size+4,iron);
        oval(a,v,size,size+3,lit?lamp:plaster);
        if(lit){
            oval(a-1,v-1,std::max(1,size/2),size,0xfff8cf);
            gleam(a,v,21+2*size,lamp,.42f+.065f*std::sin(u+t*5));
        }
        b(a-size-1,v-size-2,size*2+3,2,iron);b(a-size,v+size+1,size*2+1,2,iron);
        seg(a+size/2,v-size,a+size/2,v+size,mix(iron,trim,.62f));
        b(a-1,v+size+3,3,2,trim);p(a,v+size+4,lit?amber:trim);
    }
    void wheel(int u,int v,int radius,float spin,C c,int spokes=8,bool buckets=false){
        for(int i=0;i<spokes;i++){
            float a=6.2831853f*i/spokes+spin;
            int x1=int(std::cos(a)*radius),y1=int(std::sin(a)*radius);
            seg(u,v,u+x1,v+y1,iron,radius/14+1);
            seg(u-1,v-1,u+x1-1,v+y1-1,c,std::max(1,radius/24));
            if(buckets){
                int dx=-y1/6,dy=x1/6;
                seg(u+x1-dx,v+y1-dy,u+x1+dx,v+y1+dy,iron,10);
                seg(u+x1-dx,v+y1-dy,u+x1+dx,v+y1+dy,i?trim:0xe44c3a,7);
                seg(u+x1-dx,v+y1-dy-3,u+x1+dx,v+y1+dy-3,gleamEdge);
            }
        }
        for(int j=0;j<(buckets?2:1);j++){
            int rad=radius-j*radius/4;
            int x0=u+rad,y0=v;
            for(int i=1;i<=48;i++){
                float a=6.2831853f*i/48;
                int x1=u+int(std::round(std::cos(a)*rad)),y1=v+int(std::round(std::sin(a)*rad));
                seg(x0,y0,x1,y1,iron,buckets?6:4);
                seg(x0,y0-1,x1,y1-1,c,buckets?3:1);
                if(i%4==0&&rad>25)p(x1,y1-2,gleamEdge);
                x0=x1;y0=y1;
            }
        }
        pin(u,v,std::max(2,radius/6),buckets&&std::abs(spin)>.1f);
    }
    #include "render_tow_distance.inc"
    #include "render_tow_workshops.inc"
    #include "render_tow_grotto.inc"
    #include "render_tow_scene.inc"
    #include "render_tow_rings.inc"
    #include "render_tow_port.inc"
    #include "render_tow_map.inc"
};
#include "render_tow_souvenirs.inc"
