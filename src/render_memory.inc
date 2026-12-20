    // A tree from the neighbouring night. Each end is a hand-drawn group
    // of leaves. Wicks all swing from a fixed fork, never in empty space.
    void flameTree(int x,int y,int height,int salt,bool full){
        float time=game.reducedMotion?0.f:game.time;
        C bark=0x282843,rim=0x765884,teal=full?0x93edd8:0xb7a9ed;
        auto twig=[&](auto&& self,int x,int y,float angle,int length,int depth,int seed)->void{
            float wind=.07f*std::sin(time*.66f+seed%37);
            int last=x,v=y,base=std::max(1,depth*depth*height/244);
            int n=std::max(5,length);
            float drift=(hash(seed,13)%2?1.f:-1.f)*.19f;
            for(int j=1;j<=n;j++){
                float a=float(j)/n;
                float turn=angle+drift*std::sin(5*a)+(depth<=1?wind:0);
                int u=x+int(j*std::cos(turn)),h=y+int(j*std::sin(turn));
                int w=int((1-.42f*a)*base);
                if(depth>=4)w+=int((1-a)*(1-a)*5);
                int near=std::max(0,w);
                for(int b=-near;b<=near;b++)ln(last+b,v,u+b,h,b==-near?rim:b==near?0x15172e:
                    b==1&&depth>=2?0x453352:b<-near/3?0x403355:bark);
                if(depth>=3&&j%4)px(u+int(std::sin(.17f*j)*w*.65f),h,0x625273);
                last=u;v=h;
            }
            unsigned tag=hash(seed,salt);
            if(depth<=1){
                int radius=5+int(tag%6);
                int span=radius+4;
                C shade=full?0x20434f:0x24294b;
                C green=full?0x518886:0x585292;
                for(int a=-span;a<=span;a++){
                    float h=std::sqrt(std::max(0.f,1-float(a*a)/(span*span)));
                    int t=int(h*radius)+int(hash(a/3,seed)%4);
                    box(last+a,v-t,1,t+int(h*6),shade);
                    if(a%7!=3)box(last+a,v-t,1,3,mix(green,teal,((tag>>8)%12)*.026f));
                }
                for(int i=0;i<29;i++){
                    int a=last+int(hash(seed,i)%25)-12,b=v+int(hash(i,seed)%14)-10;
                    C leaf=(i%5==1)?teal:i%2==1?green:mix(green,shade,.5f);
                    ln(a,b,a-3,b+1,leaf);px(a-2,b+2,shade);
                }
                if(tag%3==1){
                    int h=13+int((tag>>5)%52),u=last+int(4*std::sin(time+tag%17));
                    ln(last,v,u,v+h,green);
                    for(int k=4;k<h;k+=6)px(last+(u-last)*k/h,v+k,teal);
                    diamond(r,u,v+h,5,0x2e385b);diamond(r,u,v+h,4,teal);diamond(r,u,v+h,2,0xedffe5);
                    halo(u,v+h,23,teal,.27f);
                    ln(u,v+h+3,u+1,v+h+10,green);
                }
                return;
            }
            float a=angle+((tag%7)-3.f)*.055f;
            self(self,last,v,a-.46f,n*75/100,depth-1,seed*3+1);
            self(self,last,v,a+.49f,n*72/100,depth-1,seed*3+2);
            if(depth>=3)self(self,last,v,a-.04f,n*82/100,depth-1,seed*3+3);
        };
        twig(twig,x,y,-1.65f,height*41/100,4,salt%197);
        for(int dir:{-1,1}){
            twig(twig,x,y-height/4,-1.57f+.76f*dir,height*34/100,3,(salt%371)+dir);
            int last=x,v=y-28;
            for(int i=0;i<height*2/3;i++){
                int u=x+dir*i,h=y-int(26*std::exp(-i*.044f))+int(std::sin(i*.23f)*1.5f);
                int w=std::max(1,10-i/6);
                for(int k=0;k<w;k++)ln(last,v-k,u,h-k,k==w-1?rim:bark);
                last=u;v=h;
            }
        }
        for(int j=0;j<31;j++){
            int a=x+int(hash(salt,j)%201)-100+int(7*std::sin(time*1.26f+j));
            int b=y-int((int(time*14)+int(hash(j,7)%height))%height);
            if(j%6==0){diamond(r,a,b,1,teal);halo(a,b,11,teal,.20f);}
            else px(a,b,0x99aba9);
        }
    }
    void astrarium(int x,int y,int radius,unsigned seed){
        float t=game.reducedMotion?.14f:game.time*.24f;
        C gold=0xd9be82,water=0x7ae6d3;
        for(int ring=0;ring<4;ring++){
            float angle=ring*1.25f+.3f*std::sin(t+ring+std::sin(float(seed%523)));
            int w=radius-5*ring;
            for(int i=0;i<366;i++){
                float a=i*.017453292f;
                float px0=w*std::cos(a),py0=(ring==0?1.f:.43f)*w*std::sin(a);
                int u=x+int(px0*std::cos(angle)-py0*std::sin(angle));
                int v=y+int(px0*std::sin(angle)+py0*std::cos(angle));
                C c=(i+ring)%47<5?gold:(ring==2?0x89acc4:0x56697c);
                px(u,v,c);
                if(!ring&&i%9==1)ln(u,v,u+(u-x)*4/radius,v+(v-y)*4/radius,c);
            }
            float a=t*(ring+1)*.8f+ring*3;
            float p=w*std::cos(a),q=(ring==0?1.f:.43f)*w*std::sin(a);
            int u=x+int(p*std::cos(angle)-q*std::sin(angle));
            int v=y+int(p*std::sin(angle)+q*std::cos(angle));
            dot(u,v,6,0x242636);dot(u,v,4,ring%2?gold:water);dot(u+1,v-1,3,0x354258);
            halo(u,v,16,water,.22f);
        }
        diamond(r,x,y,14,0x35647b);diamond(r,x,y,9,water);diamond(r,x,y,5,0xeef6d9);
        halo(x,y,57,water,.33f);
    }
    void pages(int l,int y,int w,unsigned seed){
        float t=game.reducedMotion?5.f:game.time;
        for(int j=0;j<28;j++){
            unsigned z=hash(j,seed);
            float f=std::fmod(t*(8+z%9)+int((z>>11)%182),182.f)/182.f;
            int x=l+8+int((w-16)*j/28.f)+int(28*std::sin(t*.51f+j*.3f+f*4));
            int v=y-int(f*182);
            int bend=int(5*std::sin(t*2.8f+j));
            C c=mix(0x446e80,0xc5d8bb,.42f+.28f*std::cos(j+t));
            int n=2+int((z>>4)%4);
            if(f<.45f){
                for(int i=-n;i<=n;i++)box(x+i,v+int(i*bend*.21f),1,2*n,c);
                if(n>=4)ln(x-n+2,v+n-bend/2,x+n-2,v+n+bend/2,0x437779);
            }else{
                for(int d:{-1,1})for(int i=1;i<=n*2;i++){
                    int h=v+i*bend/n+int(std::sin(i*.7f));
                    box(x+d*i,h,1,1+n-i/2,c);
                }
                diamond(r,x,v,2,lamp);px(x,v+1,Ink);
            }
        }
    }
    bool openTop(const Building& b)const{
        return game.spirit&&!b.buried&&b.style!=S::Aqueduct&&b.style!=S::Gallery;
    }
    // In memory the shell of a building has gone. Original stair and floor
    // heights are preserved. Furniture, people and rooflines tell a past life.
    void memoryHouse(const Building& b,int l,int floor,int w,int top){
        int mid=l+w/2;
        S s=b.style;
        bool plant=s==S::Inn||s==S::Conservatory||s==S::Cottage;
        bool comet=s==S::Observatory||s==S::Belfry;
        bool iron=s==S::Foundry||s==S::Fortress||s==S::Barracks;
        C teal=0x72c7c4,base=0x24304c;
        for(int k=0;k<b.levels;k++){
            int y=floor-96*k;
            if(y<-8||y>ScreenH+110)continue;
            if(k==0&&(s==S::Inn||s==S::Cottage||s==S::Foundry||s==S::Library)){
                hall(b,l,y,w,k);
                continue;
            }
            r.blend(l+2,y-96,w-4,93,0x0b132d,.52f);
            arcade(l+3,y-96,w-6,96,comet?1:std::max(1,w/85),base);
            for(int dir:{-1,1}){
                int x=mid+dir*(w/2-12);
                lantern(x,y-86,15+int(hash(x+cx,k)%23),.73f);
                ln(x-2,y-4,x-1,y-72,0x507a8f);
                diamond(r,x-1,y-55,3,teal);
            }
            if(iron){
                for(int j=0;j<3;j++)weapons(l+27+(w-41)*j/3,y-5);
            }
            if(s==S::Library)bookshelf(mid-21,y-3,48,3,b.seed);
            if(s==S::Cathedral||s==S::Crypt)roundel(mid,y-52,34,b.seed);
            if(s==S::Belfry&&k==0)bell(mid,y-92,33);
            if(s==S::Inn||s==S::Cottage){
                table(mid-41,y,82);
                for(int j=-3;j<=3;j++){
                    box(mid+j*11-3,y-22,7,3,0xcfa373);
                    box(mid+j*11-4,y-23,9,1,0xf5da99);
                }
            }
            stair(l,y,w,k%2!=0,true);
            timber(l-3,y-96,w+6,6,base);
            ln(l,y-95,l+w,y-95,teal);
        }
        if(localRoof(game,b)&&b.x!=509){ /* Upper works are suspended in the Veil. */ }
        else if(plant)flameTree(mid,top,std::clamp(w*2/3,97,170),b.seed,true);
        else if(comet){
            int rad=std::clamp(w/2-5,31,68);
            astrarium(mid,top-std::max(2,std::min((top-54)/2,rad-7)),rad,b.seed);
            for(int dir:{-1,1})spire(mid+dir*(w/2-8),top+6,13,41,1,true);
        }else if(s==S::Library)pages(l,top+55,w,b.seed);
        else if(iron){
            for(int j=0;j<3;j++){
                int h=38+int(hash(b.seed,j)%49);
                int x=l+17+j*(w-32)/2;
                spire(x,top,14,h,1);
                diamond(r,x,top-h-11,6,teal);diamond(r,x,top-h-11,4,0xe3f2ee);
                halo(x,top-h-11,24,teal,.25f);
                vane(x,top-h,28,0x42878b,j%2);
            }
        }else{
            if(s==S::Cathedral){
                for(int d:{-1,1}){
                    turret(mid+d*(w/2-14),top,17,50,b.seed,false);
                    branch(r,mid+d*13,top,-1.57f+d*.66f,41,5,0x638d96);
                }
            }
            astrarium(mid,top-23,std::min(61,w/3),b.seed);
        }
        for(int j=0;j<w;j++){
            int h=int(3*std::sin(j*.12f)+hash(j/4,b.seed)%4);
            if(j%11==0)ln(l+j,top+1,l+j+1,top-5-h,0x476677);
            if(j%37==0)plants(l+j,top,13,b.seed+j);
        }
        for(int x=mid-w/3;x<l+w;x+=47){
            if(x>mid+w/2-4)break;
            int y=top+19+int(hash(x+cx,b.seed)%21);
            chain(x,top,y-top);diamond(r,x,y,4,0x447789);diamond(r,x,y,2,0x8ce6db);
        }
    }
