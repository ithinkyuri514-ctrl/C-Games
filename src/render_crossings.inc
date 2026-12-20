// Inter-world paths grow as a single silhouette. Cells still provide a
// precise walkable rim, but there are no slab edges between adjacent cells.
struct Crossings {
    using C=uint32_t;
    using K=TileKind;
    Renderer& r;const Game& g;const Room& m;
    int cx,cy;
    Crossings(Renderer& paint,const Game& game):r(paint),g(game),m(g.room()),cx(int(g.cameraX)),cy(int(g.cameraY)){}
    bool framed(int x,int y)const{
        if(roots::natural(m,x,y))return true;
        if(g.roomId==0&&x>=139&&x<472&&(x-139)%160<13&&y>=28&&y<=40&&(y-28)%3==0)return true;
        if(g.roomId==0&&((y==26&&x>=523&&x<=527)||(y==18&&x>=544&&x<548)||(y==21&&x>=542&&x<545)||(y==24&&x>=545&&x<548)))return true;
        if(g.roomId==0&&x>=0&&x<560&&duet::flue(x/80,y)&&std::abs(x%80-duet::house(x/80).pipe)<=1)return true;
        if(g.roomId==0&&x>=0&&x<560&&y>=42&&y<=75&&std::abs(x%80-duet::house(x/80).pipe)<=3
           &&(y==59||y%3==0))return true;
        if(city::isActive(g))for(const auto& a:g.route.sites.back().walks)
            if(y==a.row&&x>=a.col&&x<a.col+a.width)return true;
        for(const auto& a:m.buildings){
            int h=a.floor-y;
            if(x<a.x||x>=a.x+a.width||h<1||h>6*a.levels||(a.buried&&a.levels==1))continue;
            if(h%6==0)return true;
            int stair=(h/6&1)?a.x+a.width-5:a.x+1;
            if(h%6==3&&x>=stair&&x<stair+4)return true;
        }
        if(city::isActive(g))for(const auto& a:g.route.sites)if(a.chamber&&y*16<a.deep){
            if(y*16>=a.upperWest&&std::abs(x*16+8-a.west)<=72)return true;
            if(y*16>=a.upperEast&&std::abs(x*16+8-a.east)<=72)return true;
        }
        return false;
    }
    void foliage(int x,int y,int dir,C green,C edge,int seed){
        int h=4+int(hash(seed,77)%9);
        for(int j=0;j<h;j++){
            int u=x+dir*j;
            int v=y-j+int(j*j/(1.78f*h));
            int w=std::min({j/2,(h-j)/2,3});
            r.rect(u,v-w,1,2*w+1,green);
            if(w)r.pixel(u,v-w,edge);
            if(j>=3&&j<h-2)r.pixel(u,v,mix(green,edge,.51f));
        }
    }
    void trunk(int u,int v,int end,int bend,int base,C bark,C shine,unsigned seed){
        int h=std::max(1,end-v),last=u;
        for(int i=0;i<=h;i++){
            float t=i/float(h);
            int x=u+int(bend*t*(2-t)+std::sin(t*8.f)*2.4f);
            int w=base+int((.5f-std::abs(.5f-t))*(-base*.78f))+int(std::sin(.14f*i)*1.5f);
            w+=std::max(0,6-i/2)+std::max(0,7-(h-i)/2);
            int y=v+i;
            r.rect(std::min(x,last)-w,y,2*w+1+std::abs(x-last),1,mix(bark,Ink,.64f));
            r.rect(x-w+1,y,w*4/3,1,bark);
            r.pixel(x-w+1,y,shine);
            r.pixel(x-w/2+int(2*std::sin(.21f*i)),y,mix(shine,bark,.52f));
            if(i%4)r.pixel(x-1+int(3*std::sin(.23f*i)),y,mix(bark,Ink,.38f));
            if(hash(seed,i)%41==0)r.pixel(x-w+3,y,Gold);
            last=x;
        }
        for(int d:{-1,1}){
            int nx=last;
            for(int j=0;j<24;j++){
                nx+=d;int k=std::max(1,5-j/4),y=end-14+j*3/5;
                r.rect(nx,y,1,k,mix(bark,Ink,.3f));r.pixel(nx,y,shine);
            }
        }
    }
    void horn(int u,int top,int end,bool matter,int tx){
        C core=matter?0x6c433b:0x2b516c,shine=matter?0xffbc5b:0x7ee7e2;
        C band=matter?0xb86c43:0x4591a3;
        int h=end-top,sign=(tx%3)?1:-1;
        int root=end+12,tip=top-3,last=u;
        for(int i=0;i<=root-tip;i++){
            float f=std::min(1.f,i/float(std::max(1,h)));
            int x=u+int(3.5f*std::sin(5*f)+sign*(1-f)*6);
            int w=std::min(13,std::max(1,int(5*std::sqrt(f*3)+9*f*f*f*f)));
            int v=tip+i;
            r.rect(std::min(x,last)-w-1,v,2*w+3+std::abs(x-last),1,Ink);
            r.rect(x-w,v,w*2,1,core);
            r.rect(x-w+1,v,w/2+1,1,band);
            r.pixel(x-w+1,v,shine);
            r.pixel(x+w-1,v,mix(shine,core,.39f));
            if(i%11<=2)r.line(x-w+1,v,x+w-1,v+2,i%11==0?band:core);
            if(i%16==3){diamond(r,x,v,2,band);r.pixel(x,v,shine);}
            if(i%27==21&&v<end-9){
                int d=((i/27)%2?1:-1);
                for(int j=0;j<18;j++){
                    int z=x+d*(w-1+j/2+j*j/36),k=4-j/5;
                    r.rect(z-k,v-j,k*2+1,1,core);r.pixel(z+d*k,v-j,shine);
                }
                r.glow(x,v-7,17,shine,.16f);
            }
            last=x;
        }
        r.glow(u,top+9,22,shine,.21f);
        for(int i=1;i<=9;i++){
            int x=u+int(std::sin(i*.54f)*12);
            int v=top-3-int((i*9+int((g.reducedMotion?0:g.time)*9))%19);
            r.pixel(x,v,shine);
        }
    }
    void support(int first,int count,int row,bool material){
        int d=hash(first,row)%2?1:-1;
        int anchor=first+count/2-d*(count/5);
        int h=row+1;
        while(h<m.h-1&&m.at(anchor,h)!=K::Stone&&m.at(anchor,h)!=K::Platform&&
            m.at(anchor,h)!=K::Water&&h<row+24)h++;
        if(h<=row+1)return;
        int x=anchor*16+8-cx,y=row*16-cy;
        C bark=material?0x69432f:g.spirit?0x323557:row>45?0x29434b:0x47313a;
        C shine=material?0xd88d4f:g.spirit?0x6887ab:row>45?0x597180:0x885348;
        if(m.at(anchor,h)==K::Stone||m.at(anchor,h)==K::Platform){
            int end=16*h-cy+5;
            trunk(x-d*9,y+6,end,d*9,material?6:4,bark,shine,hash(first,row));
            for(int side:{-1,1}){
                int b=x-d*4,u=(first*16-cx)+(side<0?8:count*16-8);
                int extent=std::min(39,(end-y)*2/3);
                for(int k=0;k<extent;k++){
                    float f=k/float(extent);
                    int a=int(b+(u-b)*f*f);
                    int v=y+extent-k;
                    int len=2+int(std::abs(u-b)*(2*f+.1f)/extent);
                    r.rect(a-len,v,len*2+1,1,mix(bark,Ink,.3f));
                    r.pixel(a-len,v,shine);
                }
            }
        }else{
            // A bracket fungus can cantilever out of a side wall.
            for(int n=1;n<17;n++)for(int side:{-1,1}){
                int u=side<0?first-n:first+count+n-1;
                int ty=row+1+n/4;
                if(m.at(u,ty)!=K::Stone)continue;
                for(int i=0;i<7;i++)r.line(x,y+5+i,u*16+8-cx,ty*16+8+i-cy,i?bark:shine);
                return;
            }
            int top=row-1;
            while(top>0&&m.at(anchor,top)!=K::Stone)--top;
            for(int a:{first*16+5-cx,(first+count)*16-6-cx})
                for(int i=std::max(-5,top*16-cy);i<=y+8;i++){
                    int p=a+int(std::sin((cy+i)*.068f)*3);
                    r.rect(p,i,2,1,bark);r.pixel(p,i,shine);
                }
        }
    }
    void footpath(int first,int end,int row,K kind){
        bool spirit=kind==K::Spirit,earth=kind==K::Material;
        int l=first*16-cx,y=row*16-cy,w=(end-first)*16;
        int count=end-first;
        unsigned code=hash(first+1,row+1);
        bool pillar=false;
        if((spirit||earth)&&count==1&&(m.at(first,row+1)==kind||m.at(first,row-1)==kind))pillar=true;
        if((earth&&g.spirit)||(spirit&&!g.spirit)){
            // A few almost invisible loose embers, never the dotted outline of
            // an invisible platform across the landscape.
            if(pillar||y<0)return;
            for(int j=0;j<count;j++){
                int u=l+7+j*16+int(std::sin(g.time+j)*4);
                int v=y-2-int(std::sin(j*1.4f-g.time*2)*4);
                C c=mix(spirit?0x77dcdc:0xffca74,Ink,.43f+.29f*std::sin(g.time*1.4f+j));
                r.pixel(u,v,c);if(j==count/2)r.pixel(u,v-1,c);
            }
            return;
        }
        if(pillar)return;
        bool grows=earth||(kind==K::Platform);
        bool base=m.at(first,row+1)==kind||m.at(end-1,row+1)==kind;
        if(grows&&!base){
            bool anchored=false;
            // Small lateral forks are carried by the next stem, rather than
            // repeatedly sending thick trunks into the floor.
            if(wake::active(g)&&count<=3){
                for(int d:{-1,1})for(int h:{-1,1}){
                    int k=d<0?first-1:end;
                    if(anchored||m.at(k,row+h)!=kind)continue;
                    int v0=k*16+8-cx;
                    int tip=d<0?l+w-3:l+3;
                    for(int x=0;x<=std::abs(tip-v0);x++){
                        int yy=y+4+int((1-x/float(std::abs(tip-v0)))*h*16+9*std::sin(x*3.14f/std::abs(tip-v0)));
                        r.circle(v0-d*x,yy,4,0x392433);
                        r.circle(v0-d*x,yy,2,0x814933);
                        r.pixel(v0-d*x,yy-2,0xdb8d46);
                    }
                    anchored=true;
                }
            }
            if(!anchored)support(first,count,row,earth);
        }
        if(spirit&&wake::active(g)){
            for(int d:{-1,1}){
                int u=d<0?l:l+w-1;
                for(int dy:{-1,1})if(m.at(d<0?first-1:end,row+dy)==kind){
                    for(int j=0;j<17;j++){
                        int xx=u+d*j;
                        r.circle(xx,y+3+j*dy,2,0x2e6570);
                        r.pixel(xx,y+1+j*dy,0x81eadd);
                    }
                }
                for(int j=0;j<w/2;j++){
                    int v=y+6+int(j*(.55f-.58f*j/w)),xx=u-d*j;
                    r.pixel(xx,v,0x3a8899);
                    if(j%13==7)r.line(xx,v,xx+d*5,y+4,0x538693);
                }
            }
        }
        C rim=spirit?0xb7faff:earth?0xffd376:g.spirit?0x9ab9df:row>47?0x79b59b:0xb8b374;
        C bark=spirit?0x345b80:earth?0x885333:g.spirit?0x4b587c:row>47?0x344451:0x583941;
        C tuft=spirit?0x54afc5:earth?0xb87033:g.spirit?0x5c779e:row>47?0x578473:0x697b3f;
        for(int i=0;i<w;i++){
            unsigned s=hash(i+first*16,row);
            int x=l+i;
            int side=std::min(i,w-1-i);
            float f=float(i)/w;
            int bulge=int(f*(1-f)*26);
            int depth=3+bulge+int(std::sin(i*.24f))+int(hash(i/5,row)%3);
            if(spirit)depth=2+int(3*std::sin(f*3.14159f))+int((s>>7)%2);
            int v=y-(s%4==0&&grows);
            if(side<4){v+=2-side/2;depth=std::max(1,depth*side/4);}
            if(grows){
                r.rect(x,v,1,depth+2,mix(bark,Ink,.68f));
                r.rect(x,v+1,1,depth-1,bark);
                for(int a=2;a<depth;a+=4)r.pixel(x,v+a+int(1.4f*std::sin(i*.13f+a)),mix(bark,Ink,.42f));
                r.rect(x,v,1,2+int(s%3),tuft);
                if(s%15==1)foliage(x,v,int(s%2)*2-1,tuft,rim,i);
                if(side>7&&s%21==0){
                    int h=depth+6+int((s>>6)%27);
                    int lean=int(s%3)-1;
                    for(int j=depth;j<h;j++){
                        int u=x+lean*(j-depth)/5+int(std::sin(j*.29f));
                        r.pixel(u,v+j,mix(bark,tuft,.5f));
                        if(j%6==2)r.line(u,v+j,u+int(s%2?3:-3),v+j+3,tuft);
                    }
                }
            }else{
                r.blend(x,v,1,depth+3,0x2f899f,.6f);
                r.pixel(x,v+depth,tuft);
                if(side>6&&i%8==1){
                    int h=5+int((s>>6)%12);
                    for(int j=0;j<h;j++){
                        int u=x+j*j/(h*2),k=y+depth+j;
                        r.rect(u,k,2,1,bark);r.pixel(u,k,tuft);
                    }
                    r.pixel(x+h/2,y+depth+h,rim);
                }
                int up=int(6*std::sin(f*3.14159f)+6*std::sin(g.time*.8f+f*6));
                if(i%2==0)r.pixel(x,y-5-up,mix(tuft,Ink,.28f));
            }
            r.pixel(x,v,mix(rim,tuft,float(s%7)*.064f));
            if(s%23==1)r.pixel(x,v-1,rim);
        }
        if(spirit||earth){
            int a=l+w/2,b=y+4;
            diamond(r,a,b,5,mix(bark,Ink,.4f));diamond(r,a,b,3,rim);diamond(r,a,b,1,bark);
            r.glow(a,b,30,spirit?0x4beaf0:0xffb951,.21f);
            for(int i=0;i<w/11;i++){
                int u=l+int(hash(i,code)%w);
                int v=y+3-(int(g.time*9+hash(i,row)%29)%29);
                r.pixel(u,v,rim);
            }
        }
    }
    void draw(){
        int l=std::max(1,cx/16-44),h=std::min(m.w-1,(cx+r.width)/16+2);
        for(int ty=std::max(1,cy/16-26);ty<std::min(m.h-1,(cy+r.height)/16+6);ty++)for(int tx=l;tx<h;tx++){
            K k=m.at(tx,ty);
            if(k!=K::Platform&&k!=K::Spirit&&k!=K::Material)continue;
            if(k==K::Platform&&framed(tx,ty))continue;
            if(g.roomId==0&&k!=K::Platform&&fathoms::crest(tx,ty,k==K::Spirit))continue;
            if(k!=K::Platform&&m.at(tx,ty+1)==k&&m.at(tx,ty-1)!=k&&
               (k==K::Spirit)==g.spirit){
                int end=ty+1;
                while(end<m.h&&m.at(tx,end)==k)++end;
                bool red=k==K::Material;
                if(g.roomId==0&&ty>83)horn(tx*16+7-cx,ty*16-cy+2,end*16-cy,red,tx);
                else trunk(tx*16+7-cx,ty*16-cy+2,end*16-cy,0,7,red?0x784736:0x376078,red?0xde9b52:0x71d8db,hash(tx,ty));
            }
            if(m.at(tx-1,ty)==k&&!(k==K::Platform&&framed(tx-1,ty)))continue;
            int end=tx+1;
            while(end<m.w&&m.at(end,ty)==k&&!(k==K::Platform&&framed(end,ty)))++end;
            if(end*16-cx>=-24)footpath(tx,end,ty,k);
        }
    }
};
