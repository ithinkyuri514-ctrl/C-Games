// A water column is bounded by the generated basin and clipped to the
// viewport. Reflections sample the actual architecture above that surface.
// There is no screen-space plane that could persist when the sluice drains.
struct BasinArt {
    using C=uint32_t;
    Renderer& r;
    const Game& g;
    const Room& m;
    const int cx,cy;
    float tick;
    C surface,clear,deep,silt;
    BasinArt(Renderer& image,const Game& game):r(image),g(game),m(g.room()),
        cx(int(g.cameraX)),cy(int(g.cameraY)),tick(g.reducedMotion?1.5f:g.time){
        surface=g.spirit?0xbacadf:0x83e0d1;
        clear=g.spirit?0x4d507e:0x185366;
        deep=g.spirit?0x221c4a:0x0a243d;
        silt=g.spirit?0x7e729f:0x618886;
    }
    bool water(int tx,int ty)const{
        return tx>=0&&tx<m.w&&ty>=0&&ty<m.h&&m.at(tx,ty)==TileKind::Water;
    }
    void bank(int tx,int ty,int x,int top,int bottom){
        const int floor=bottom-1;
        unsigned n=hash(tx,ty);
        if(bottom<0||top>=r.height)return;
        // A soft shelf of gravel rises to meet the sides of every pool.
        int size=bottom-top;
        for(int k=0;k<16;k++){
            int wx=tx*16+k;
            int h=2+int(std::sin(wx*.12f)+std::sin(wx*.29f))+int(hash(wx/3,ty)%4);
            if(!water(tx-1,(floor+cy)/16))h+=std::max(0,11-k);
            if(!water(tx+1,(floor+cy)/16))h+=std::max(0,k-4);
            h=std::clamp(h,1,std::min(size-4,14));
            C rim=mix(silt,deep,.39f+.16f*(hash(wx/2,5)%3));
            r.rect(x+k,bottom-h,1,h,mix(0x13172a,deep,.2f+float(n%7)*.06f));
            r.pixel(x+k,bottom-h,rim);
            if(k%4==0)r.pixel(x+k,bottom-h+1,mix(rim,deep,.35f));
        }
        for(int j=0;j<3;j++){
            unsigned a=hash(tx*4+j,ty);
            int u=x+int(a%16),radius=1+int((a>>8)%4);
            int v=floor-radius-1-int(a%3);
            r.circle(u,v,radius,mix(deep,Ink,.44f));
            r.line(u-radius/2,v-radius+1,u+radius/2,v-radius+1,mix(silt,deep,.53f));
        }
        if(n%4==0){
            int length=std::min(size-5,14+int((n>>6)%28));
            for(int j=-2;j<=2;j++){
                int high=length*(6-std::abs(j))/6;
                for(int i=2;i<high;i++){
                    int u=x+7+j*2+i*j/7+int(1.8f*std::sin(tick+j+i*.15f));
                    int v=floor-i;
                    if(!water((u+cx)/16,(v+cy)/16))continue;
                    C leaf=mix(deep,g.spirit?0x998dd1:0x55b292,.22f+.48f*i/float(length));
                    r.pixel(u,v,leaf);
                    if(i%7==j+3&&i>5)r.line(u,v,u+(j<0?-2:2),v-1,leaf);
                    if(g.spirit&&i==high-1)r.pixel(u,v,surface);
                }
            }
        }
    }
    void minnow(int x,int y,int dir,int k)const{
        if(x< -12||x>r.width+12||y<0||y>r.height)return;
        C body=g.spirit?0x817eae:0x0e2c3d;
        C fin=g.spirit?0xada6eb:0x49706e;
        int swing=int(1.9f*std::sin(tick*6+k));
        for(int j=-4;j<=4;j++){
            int h=std::abs(j)>2?0:1;
            r.rect(x+dir*j,y-h,1,2*h+1,body);
            if(j>=0)r.pixel(x+dir*j,y-h,fin);
        }
        r.pixel(x+dir*2,y,Gold);
        r.line(x-dir*4,y,x-dir*7,y-2+swing,fin);
        r.line(x-dir*4,y,x-dir*7,y+1+swing,fin);
        if(g.spirit){
            for(int i=-2;i<=1;i++)r.pixel(x+i*2,y,Teal);
            r.glow(x,y,9,Teal,.15f);
        }
    }
    void draw(int from,int to,int above,int below){
        struct Column { int tx,t,top,base; };
        std::vector<Column> details;
        int a=std::max(0,from),b=std::min(to,m.w);
        for(int tx=a;tx<b;tx++){
            int x=tx*16-cx;
            for(int ty=std::max(0,above);ty<m.h&&ty<below;ty++){
                if(!water(tx,ty))continue;
                int t=ty;
                while(water(tx,t-1))--t;
                while(water(tx,ty+1))++ty;
                int top=t*16-cy,base=(ty+1)*16-cy;
                if(base<0||top>=r.height)continue;
                bool open=t>0&&m.at(tx,t-1)!=TileKind::Stone;
                for(int v=std::max(0,top);v<std::min(r.height,base);v++){
                    int d=v-top;
                    C waterTint=mix(clear,deep,std::min(.91f,d/104.f));
                    int reflected=top-1-int(d*1.37f);
                    float strength=.14f+std::max(0.f,.51f-.007f*d);
                    int drift=int(3.5f*std::sin(d*.33f+tick*2)+1.7f*std::sin(d*.83f-tick*3));
                    bool mirror=open&&reflected>=0&&d<92;
                    for(int u=std::max(0,x);u<std::min(r.width,x+16);u++){
                        auto& p=r.pixels[v*r.width+u];
                        C scenery=p;
                        if(mirror){
                            int src=std::clamp(u+drift,0,r.width-1);
                            scenery=mix(scenery,r.pixels[reflected*r.width+src],strength);
                        }
                        p=mix(scenery,waterTint,mirror?.61f:.69f);
                        if((u+cx+d*2+drift)%61==0&&d>6&&d<53)p=mix(p,surface,.14f);
                    }
                }
                if(open)for(int k=0;k<16;k++){
                    int wx=tx*16+k;
                    float dist=std::abs(g.player.x-wx);
                    bool near=dist<43&&std::abs(g.player.y-(top+cy))<32;
                    float small=near?std::min(1.f,(std::abs(g.player.vx)+std::abs(g.player.vy))/107.f):0;
                    float splash=small*std::sin(dist*.38f-tick*12)*(1-dist/43.f);
                    int dy=1+int(1.15f*std::sin(tick*2.5f+wx*.097f)+splash*2);
                    int y=top+std::max(0,dy);
                    C c=mix(surface,clear,.21f+.14f*std::sin(wx*.04f+tick));
                    r.pixel(x+k,y,c);r.pixel(x+k,y+1,mix(clear,c,.39f));
                    if((wx+int(tick*21))%37<9)r.pixel(x+k,y+3,mix(clear,c,.46f));
                    if(near&&small>.29f&&int(dist+tick*13)%21<4){
                        r.pixel(x+k,y-1,0xcffff2);
                        r.pixel(x+k,y-3-int(2*small),surface);
                    }
                }
                details.push_back({tx,t,top,base});
            }
        }
        for(auto [tx,t,top,base]:details){
            int x=tx*16-cx;
            bank(tx,t,x,top,base);
            unsigned h=hash(tx,t);
            if(h%3==0){
                int rise=int(tick*11+float(h%128))%(base-top-4);
                int u=x+7+int(std::sin(rise*.23f)*3);
                r.pixel(u,base-3-rise,surface);
                if(rise%10<5)r.pixel(u-1,base-4-rise,mix(clear,surface,.38f));
            }
            if(tx%7==2&&base-top>=32&&water(tx-1,t)&&water(tx+1,t)){
                int sign=(h&4)?1:-1;
                for(int j=0;j<(h%3==1?3:1);j++){
                    float swim=tick*.54f+tx*.87f+j*.83f;
                    int u=x+8+sign*int(std::sin(swim)*43);
                    int v=top+13+j*6+int(2*std::sin(2*swim));
                    if(water((cx+u-8)/16,(cy+v)/16)&&water((cx+u+8)/16,(cy+v)/16))
                        minnow(u,v,std::cos(swim)>0?sign:-sign,j);
                }
            }
        }
    }
};
