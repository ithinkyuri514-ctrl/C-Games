// Three cuts through the spine of the mainland. All coordinates are derived
// from the actual treads. Sparks trace which input reached which ratchet.
struct LockArt {
    using C=uint32_t;
    Renderer& r;
    const Game& g;
    const relay::Track& s;
    int id=0,x=0,y;
    float time;
    C rim,beam,shade,iron;
    static constexpr C night=0x0b101c;
    LockArt(Renderer& rr,const Game& gg):
        r(rr),g(gg),s(g.echoTrack),y(relay::base*Tile-int(g.cameraY)),
        time(g.reducedMotion?0.f:g.time),rim(g.spirit?0x638595:0xa17152),
        beam(g.spirit?0x334758:0x544044),shade(g.spirit?0x172538:0x231f29),
        iron(g.spirit?0x224051:0x392b32){}
    static C signal(bool spirit){return spirit?0x65f3d4:0xffbe58;}
    int at(int col)const{return x+col*Tile+8;}
    bool running()const{return s.id==id&&relay::landed(s);}
    bool down(int k)const{return relay::unlocked(g,id)||(s.id==id&&
        (s.loaded||(running()&&k==s.held)||relay::onPad(g,id)==k));}
    void gear(int u,int h,int a,int n,float angle,C c){
        r.circle(u,h,a+1,night);r.circle(u,h,a,beam);r.circle(u,h,a-2,c);
        r.circle(u,h,a-3,iron);r.circle(u,h,a-5,night);
        for(int j=0;j<n;j++){
            float ph=angle+6.2831853f*j/n;
            int dx=int(std::cos(ph)*a),dy=int(std::sin(ph)*a);
            if(!(j&1)){
                r.line(u,h,u+dx,h+dy,beam);
                r.line(u,h-1,u+dx,h+dy-1,beam);
            }
            r.rect(u+dx-2,h+dy-2,5,5,beam);r.rect(u+dx-1,h+dy-2,3,1,rim);
        }
        r.circle(u,h,5,beam);r.circle(u,h,3,night);r.circle(u,h,2,c);
    }
    void pipe(int l,int t,int b,C c){
        r.rect(l-5,t,10,b-t,night);r.rect(l-4,t,8,b-t,iron);
        r.rect(l-2,t,4,b-t,beam);r.rect(l-2,t,1,b-t,c);
        for(int h=b-13;h>t;h-=31){
            r.rect(l-6,h,12,5,night);r.rect(l-6,h,12,3,beam);r.rect(l-4,h,8,1,rim);
        }
    }
    void behind(){
        int a=at(58),b=at(87),u=at(72);
        C brick=g.spirit?0x162237:id==0?0x251f29:id==1?0x172631:0x2b2028;
        for(int j=0;j<4;j++){
            int l=a+29+j*110,d=l+106;
            // Recesses with stepped masonry arches, curved iron bands and
            // individual pipes passing behind each diagonal brace.
            r.rect(l,y-128,107,128,brick);
            r.circle(l+53,y-100,55,brick);
            r.circle(l+53,y-100,48,night);
            r.rect(l+5,y-96,97,96,night);
            for(int k=-52;k<=52;k++){
                int h=int(std::sqrt(52.f*52-k*k));
                r.pixel(l+53+k,y-100-h,beam);
                if(!(k%7))r.line(l+53+k,y-100-h,l+53+k-k/12,y-100-h+h/11,shade);
            }
            for(int v:{l+3,d-2})pipe(v,y-128,y,beam);
            for(int k=0;k<4;k++){
                int v=l+13+21*k,h=y-131+int(hash(j*7,k*id+2)%34);
                r.rect(v,h,7,y-h,shade);r.rect(v,h,1,y-h,iron);
                for(int m=h+8;m<y-4;m+=26)r.rect(v-1,m,9,3,iron);
            }
            for(int k:{0,1}){
                r.line(l+7,y-29+k,d-8,y-98+k,iron);r.line(l+7,y-98+k,d-8,y-29+k,iron);
            }
            int lamp=l+53;
            if((j+id)%2==0){
                r.line(lamp,y-154,lamp,y-121,beam);
                r.circle(lamp,y-119,6,iron);r.rect(lamp-2,y-120,5,5,rim);
                r.glow(lamp,y-118,37,signal(g.spirit),.17f);
            }
        }
        if(id==0){
            gear(u-11,y-73,39,20,time*.18f,rim);
            gear(u+54,y-64,20,10,-time*.36f,rim);
            for(int v=0;v<9;v++){
                int h=y-97+(v%3)*3;
                r.rect(u+99+v*5,h,3,y-h-17,v%2?beam:iron);
                r.rect(u+99+v*5,h,3,2,rim);
            }
        }else if(id==1){
            bool dry=relay::unlocked(g,id)||(s.id==1&&s.dry);
            for(int v:{u-48,u+76})pipe(v,y-141,y+46,rim);
            int h=y-67;
            r.circle(u,h,39,night);r.circle(u,h,37,beam);r.circle(u,h,34,0x101e2a);
            for(int j=0;j<=16;j++){
                float ph=3.14f+j*.19635f;
                r.line(u+int(27*std::cos(ph)),h+int(27*std::sin(ph)),u+int(32*std::cos(ph)),h+int(32*std::sin(ph)),j<4?0x84c4c5:rim);
            }
            r.line(u,h,u+(dry?-20:20),h-18,dry?Teal:Gold);
            r.circle(u,h,5,beam);r.circle(u,h,2,White);
            for(int j=0;j<5;j++)r.rect(u-16+7*j,h+14,4,6,dry?iron:0x417796);
            if(dry)for(int z=1;z<5;z++){
                r.line(u-68,y+z*8,u+87,y+z*8,iron);
                r.line(u-68,y+z*8-1,u+87,y+z*8-1,z==2?rim:beam);
            }
        }else{
            gear(u,y-80,44,22,(s.id==2&&s.loaded?.8f:0.f)+time*.04f,rim);
            for(int d:{-1,1}){
                int j=u+d*(s.id==2&&s.loaded?22:55);
                for(int k=-2;k<=2;k++)r.line(u+d*72+k,y-133,j+k,y-54,k==-2?rim:beam);
                r.circle(j,y-54,6,iron);r.circle(j,y-54,3,Gold);
            }
        }
        // Split transmission bus. Only a connected tread carries light.
        for(int k=0;k<2;k++){
            auto t=relay::pad(id,k);int v=at(t.col),h=y-110-9*k,end=y+(t.row-relay::base)*Tile;
            C c=down(k)?signal(t.shade):mix(signal(t.shade),night,.66f);
            r.rect(v-1,h-1,4,end-h+2,night);r.rect(v-1,h-1,b-v-46,4,night);
            r.line(v,h,v,end,c);r.line(v,h,at(83)+6,h,c);
            for(int m=v+8;m<at(83);m+=18)r.rect(m,h-2,2,5,beam);
            if(down(k)){
                int p=v+int(time*63)%32;
                for(;p<at(83);p+=32)r.rect(p,h-1,4,3,mix(c,White,.57f));
            }
            r.circle(v,h,4,beam);r.circle(v,h,2,c);
        }
    }
    void tread(int k){
        auto a=relay::pad(id,k);
        int u=at(a.col),h=y+(a.row-relay::base)*Tile;
        C c=signal(a.shade);
        bool on=down(k),real=g.spirit==a.shade;
        if(!real&&!on){
            for(int l=-21;l<21;l+=6)r.rect(u+l,h-2,3,1,mix(c,night,.35f));
            diamond(r,u,h-9,4,mix(c,night,.4f));diamond(r,u,h-9,3,night);
            return;
        }
        for(int d:{-1,1}){
            int v=u+d*18;
            r.rect(v-3,h-7,6,10,night);r.rect(v-2,h-6,4,8,beam);
            r.rect(v-2,h-6,4,1,rim);r.circle(v,h-2,1,on?White:c);
        }
        int z=h-(on?1:4);
        r.rect(u-17,z-1,35,h-z+4,night);r.rect(u-16,z,33,3,on?c:beam);
        r.rect(u-15,z,31,1,c);
        for(int l=-12;l<=12;l+=4)r.pixel(u+l,z+2,rim);
        if(real)r.glow(u,h,30,c,on?.32f:.15f);
        if(!on){
            int h1=h-13-int(std::sin(time*2)*2);
            if(a.shade){diamond(r,u,h1,5,Ink);diamond(r,u,h1,3,c);diamond(r,u,h1,1,night);}
            else{r.rect(u-4,h1-4,9,9,night);r.rect(u-3,h1-3,7,7,c);r.rect(u-2,h1-2,5,5,night);}
        }
    }
    void puppet(){
        if(s.id!=id||s.held<0||!s.n)return;
        auto p=relay::position(s);int d=p.dir>=0?1:-1;
        int u=int(p.x)-int(g.cameraX),h=int(p.y)-int(g.cameraY);
        bool still=relay::landed(s);
        C c=signal(relay::pad(id,s.held).shade);
        int gait=still?2:int(std::sin(s.age*16)*4),head=h-(still?16:22);
        r.glow(u,head,29,c,.23f);
        for(int k:{-1,1}){
            int f=u+k*(gait+3);
            int z=h-(still?0:int(k*gait>0?2:0));
            r.line(u,head+4,u+5*k,h-6,rim);r.line(u+5*k,h-6,f,z-2,c);
            r.circle(u+5*k,h-6,2,rim);
            r.rect(f-3,z-2,6,2,rim);
            r.line(u,head+1,u+8*k,head+2-k*gait,c);
            r.line(u+8*k,head+2-k*gait,u+11*k,head+8,rim);
        }
        r.circle(u,head,7,night);r.circle(u,head,6,rim);r.circle(u,head,5,iron);
        r.circle(u,head,3,c);r.circle(u,head,1,White);
        r.line(u,head-6,u-3*d,head-11,rim);r.rect(u-d*3-2,head-12,6,2,c);
        if(!still){
            for(int j=1;j<6;j++){
                auto a=s.play[std::max(0,int(s.age*30)-j*2)];
                r.circle(int(a.x)-int(g.cameraX),int(a.y)-int(g.cameraY)-11,1,mix(c,night,.15f*j));
            }
        }
    }
    void front(){
        bool open=relay::unlocked(g,id);
        int u=at(relay::wall)+8,h=y-114;
        int top=open?int(100*(1-(s.id==id?s.opening:0))):0;
        for(int k:{-1,1}){
            pipe(u+k*18,h-15,y,beam);
            r.rect(u+k*18-7,h+10,15,4,rim);
            for(int j=0;j<5;j++)r.rect(u+k*18-5,y-6-j*15,11,3,shade);
        }
        if(top<100){
            r.rect(u-16,h,32,114-top,night);
            for(int v=-14;v<16;v+=6){
                r.rect(u+v,h,4,114-top,iron);r.rect(u+v,h,1,114-top,rim);
            }
            for(int j=y-9-top;j>=h;j-=21){
                r.rect(u-15,j,30,7,shade);r.rect(u-15,j,30,2,beam);
                for(int k:{-11,11})r.rect(u+k,j+2,2,2,rim);
            }
        }
        gear(u,h+2,20,12,float(top)*.021f,rim);
        for(int k=0;k<2;k++){
            int v=u-9+18*k;
            C c=open?Teal:signal(relay::pad(id,k).shade);
            r.circle(v,h+22,7,night);r.circle(v,h+22,5,beam);
            r.circle(v,h+22,4,down(k)?c:night);r.circle(v,h+22,2,c);
            if(down(k))r.glow(v,h+22,17,c,.31f);
        }
        if(open){
            for(int j=0;j<3;j++)for(int k:{-1,1})r.line(u-8+j*7,y-48+k*4,u-4+j*7,y-48,mix(Teal,night,.22f*j));
        }
        for(int k=0;k<2;k++)tread(k);
        if(id==2){
            int v=at(72);
            for(int j=-25;j<=19;j+=9){
                r.rect(v+j,y-1,8,4,0x617478);r.rect(v+j,y-1,8,2,0xeadcc3);
            }
            if(s.id==id&&s.loaded&&!open){
                r.glow(v,y,39,White,.46f);
                diamond(r,v,y-11,6,White);diamond(r,v,y-11,4,night);diamond(r,v,y-11,2,Gold);
            }
        }
        puppet();
    }
    void draw(bool foreground){
        if(g.roomId||y<-55||y>ScreenH+160)return;
        for(id=0;id<relay::count;id++){
            x=relay::first(id)*Tile-int(g.cameraX);
            if(at(88)<-40||at(57)>ScreenW+40)continue;
            if(foreground)front();else behind();
        }
    }
    void plaque(int u,int h,int n){
        C light=relay::unlocked(g,n)?Teal:Gold;
        for(int d:{-5,5}){
            r.rect(u+d-1,h-17,4,17,night);r.rect(u+d,h-16,2,16,rim);
            r.rect(u+d-2,h-3,7,3,beam);
        }
        r.rect(u-13,h-28,27,19,night);r.rect(u-12,h-27,25,17,rim);
        r.rect(u-11,h-26,23,15,iron);
        for(int j=-n;j<=n;j+=2)r.rect(u+j*3,h-23,2,9,light);
        for(int d:{-9,9})r.pixel(u+d,h-24,White);
        r.glow(u,h-17,22,light,.14f);
    }
};
