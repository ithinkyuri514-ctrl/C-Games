// Each descent is a single climbable landmark: a body grows all the way up
// from the cavern floor and the collision shelves are its fruit, fans or ribs.
struct Subsoil {
    Renderer& r;const Game& g;const Room& m;
    using C=uint32_t;
    int cx,cy;
    float time;
    C dark{},stem{},glaze{},edge{},skin{},cap{};
    Subsoil(Renderer& rr,const Game& gg):r(rr),g(gg),m(gg.room()),
        cx(int(gg.cameraX)),cy(int(gg.cameraY)),time(gg.reducedMotion?.1f:gg.time){}
    void palette(int k,int n){
        constexpr C eyes[]={0x8dd1bc,0xeab876,0xe2c591,0xf59367,0xe6a25f,0x71d6d6,0xc7d672};
        constexpr C feet[]={0x385858,0x5f4032,0x65545a,0x6a4649,0x614737,0x3b506e,0x354c44};
        constexpr C hats[]={0x398479,0x869450,0xae8a66,0xb44c39,0x96533e,0x3f7aae,0x6c954e};
        edge=eyes[k];stem=feet[k];skin=hats[k];
        if(g.spirit){
            edge=mix(edge,n%2?0x8adeec:0xc0aafa,.81f);
            stem=mix(stem,0x354571,.63f);skin=mix(skin,0x527bc3,.69f);
        }
        dark=mix(stem,Ink,.73f);glaze=mix(edge,stem,.46f);cap=mix(skin,Ink,.56f);
    }
    void stick(int u,int v,int x,int y,int w){
        bool steep=std::abs(v-y)>std::abs(u-x);
        for(int k=-w;k<=w;k++){
            int a=steep?k:0,b=steep?0:k;
            r.line(u+a,v+b,x+a,y+b,k==w||k==-w?dark:k==-w+1?glaze:k==0?mix(stem,glaze,.42f):stem);
        }
    }
    int axis(int k,int d,int x,int j){
        if(k==4)return x;
        float a=k==3?.024f:k==6?.07f:.037f;
        return x+int(7*std::sin(j*a+d)+3*std::sin(j*.087f-k*.77f));
    }
    void wheel(int x,int y,int radius,int dir){
        for(int i=0;i<18;i++){
            float a=i*.349066f+time*.32f*dir;
            int u=int((radius+2)*std::cos(a)),v=int((radius+2)*std::sin(a));
            r.rect(x+u-2,y+v-2,5,5,stem);
        }
        r.circle(x,y,radius+1,dark);r.circle(x,y,radius,glaze);
        r.circle(x,y,radius-2,stem);r.circle(x,y,radius-4,dark);
        for(int k=0;k<6;k++){
            float a=k*1.0472f+time*.32f*dir;
            int u=x+int((radius-2)*std::cos(a)),v=y+int((radius-2)*std::sin(a));
            r.line(x,y,u,v,stem);r.line(x,y-1,u,v-1,glaze);
        }
        r.circle(x,y,5,stem);r.circle(x,y,3,edge);r.circle(x,y,2,dark);
    }
    void strand(int x,int y,int h,int seed,int size){
        int last=x;
        for(int j=0;j<h;j++){
            int u=x+int((j/float(h))*6*std::sin(j*.12f+time*.51f+seed));
            r.line(last,y+j-1,u,y+j,glaze);last=u;
            if(j%11==4)r.line(u,y+j,u+((j/11)%2?-3:3),y+j+4,cap);
        }
        diamond(r,last,y+h,size+1,dark);diamond(r,last,y+h,size,skin);
        r.pixel(last,y+h-1,edge);
        if(size>1)r.glow(last,y+h,15,edge,.21f);
    }
    void flourish(int x,int y,int d,int length,int seed){
        int last=x,v=y;
        for(int j=0;j<length;j++){
            int a=x+d*j,b=y-int(11*std::sin(2.24f*j/length))-j/5;
            r.line(last,v,a,b,glaze);
            if(j%4==0){
                int h=2+int(hash(seed,j)%6);
                r.line(a,b,a+d*3,b-h,skin);r.line(a+d,b,a+d*4,b-h,cap);
                r.line(a,b,a+d*5,b+h/2,skin);
                r.pixel(a+d*3,b-h,edge);
            }
            last=a;v=b;
        }
    }
    void body(const roots::Run& a){
        int x=a.x()-cx,y=a.lip*16-cy,end=a.bed*16-cy;
        int k=a.genus,d=a.left;
        palette(k,d);
        for(int dir:{-1,1})for(int i=1;i<=3;i++){
            int u=x+dir*(13+i*10),v=end+4;
            stick(x,end-16-i*8,u,v,3+i);
            stick(u,v-3,u+dir*13,v+5,3);
        }
        if(k==4){
            // A rusted continuous chain and counterweight in place of a tree.
            for(int i=0;i<end-y;i+=12){
                int u=x+((i/12)%2?-2:2),v=y+i;
                for(int z:{-7,7}){
                    r.rect(u+z-3,v,7,16,dark);r.rect(u+z-2,v+1,4,14,glaze);
                    r.rect(u+z-1,v+3,2,10,stem);
                }
            }
            wheel(x,y+30,31,-1);wheel(x-20,end-17,25,1);wheel(x+25,end-22,17,-1);
        }else{
            for(int j=end-y+10;j>=0;j--){
                int u=axis(k,d,x,j),v=y+j;
                float f=j/float(end-y);
                int w=std::max(3,4+int(7*f+2*std::sin(j*.11f)))+
                    (k==3?7:0)+std::max(0,(j+y-end+20)/2);
                if(k==2)w=6+int(std::abs((j%13)-6)*1.6f);
                if(k==6)w=4;
                r.rect(u-w,v,2*w+1,1,dark);
                r.rect(u-w+1,v,w*3/2,1,stem);r.pixel(u-w+1,v,glaze);
                for(int n=0;n<4;n++){
                    int t=u-w+n*w/2+int(2*std::sin(j*.087f+n));
                    r.pixel(t,v,n%2?glaze:dark);
                }
                if(k==1||k==6){
                    int t=x+int((w+6)*std::sin(j*.084f+d));
                    r.rect(t-3,v,6,1,dark);r.rect(t-2,v,3,1,cap);
                    r.pixel(t-2,v,skin);
                    if(j%31==3)flourish(t,v,(j/31)%2?1:-1,17,j);
                }
                if(k==2&&j%13==0){
                    stick(u-w,v,u-23,v-10,2);stick(u+w,v,u+21,v-10,2);
                    r.rect(u-w,v,2*w+2,2,glaze);
                }
                if(k==0||k==5){
                    int t=u+int(3*std::cos(j*.17f));
                    r.rect(t,v,2,1,skin);if(j%17==2)diamond(r,t,v,2,edge);
                }
                if(j%33==0&&k==3){
                    r.circle(u-8,v,3,cap);r.circle(u-9,v-1,2,glaze);
                    r.circle(u+4,v-7,2,dark);
                }
            }
            if(k==1||k==6)for(int dir:{-1,1})flourish(x,y+9,dir,15,d);
        }
        for(int level=0;level<a.count();level++){
            int row=a.lip+level*3;
            if(level==0){fan(a,row,-1);fan(a,row,1);}
            else fan(a,row,level%2?1:-1);
        }
    }
    void fan(const roots::Run& a,int row,int dir){
        int k=a.genus;
        int col=a.left+(dir<0?1:6);
        if(m.at(col,row)!=TileKind::Platform)return;
        int lo=col,hi=col;
        auto attached=[&](int x){return roots::natural(m,x,row)&&m.at(x,row)==TileKind::Platform;};
        while(attached(lo-1))--lo;
        while(attached(hi+1))++hi;
        int left=lo*16-cx,width=(hi-lo+1)*16;
        int y=row*16-cy,x=a.x()-cx,mid=left+width/2;
        int below=std::min((a.bed-row)*16-4,k==3?52:38);
        int u=axis(k,a.left,x,(row-a.lip)*16+below),v=y+below;
        if(y>ScreenH||v<-40)return;
        unsigned seed=hash(a.left,row);
        if(k==4){
            stick(u,v,mid,y+5,4);stick(u,y+11,mid+dir*8,y+5,3);
            wheel(mid-dir*5,y+13,11,dir);
            strand(mid+dir*13,y+9,21,int(seed),3);
        }else{
            for(int j=0;j<=below;j++){
                float t=j/float(below);
                int z=u+int((mid-u)*(t*t+(k==2?.23f:0)*std::sin(t*3.14159f)));
                int w=3+int(3*t+4*t*t*t)+std::max(0,6-j);
                if(k==3)w+=4;
                r.rect(z-w,v-j,2*w+1,1,dark);
                r.rect(z-w+2,v-j,w*5/4,1,stem);
                r.pixel(z-w+1,v-j,glaze);r.pixel(z-1,v-j,glaze);
                if(k==2&&j%5==1)r.line(z-w,v-j,z+w+1,v-j+3,glaze);
            }
        }
        for(int i=0;i<width;i++){
            float f=(2*i-width+1)/float(width);
            int x0=left+i;
            int h=int(std::sqrt(std::max(0.f,1.f-f*f))*(k==3?22:k==0?17:k==5?19:12));
            if(k==2)h=std::max(1,h-(i/6)%3);
            if(k==4)h=int(11-6*f*f);
            int top=y+int(f*f*(k==3?6:3))-2;
            h=std::max(2,h);
            r.rect(x0,top,1,h+1,dark);
            r.rect(x0,top,1,h/2+1,skin);
            r.rect(x0,top+h/2,1,std::max(1,h*2/5),k==3?glaze:cap);
            r.pixel(x0,top,edge);
            unsigned bark=hash(i,seed);
            if(k==3){
                if(bark%8==1&&h>11)r.rect(x0,top+2+int(bark%3),3,2,0xecc387);
                if(i%4==0)r.line(x0,top+h/2,x0-int(f*4),top+h-1,stem);
            }else if(k==5||k==0){
                int drop=int((1-f*f)*(.4f+((i/3)%4)*.1f)*h);
                r.rect(x0,top+h-2,1,drop,cap);
                if(i%3==0)r.rect(x0,top+h-3,1,drop,glaze);
                if(i%8==0)r.pixel(x0,top+h-3+drop,edge);
                if(bark%7==2)r.line(x0,top+2,x0-int(f*8),top+h-2,glaze);
            }else if(k==1||k==6){
                if(bark%4==2)r.line(x0,top,x0+int(bark%7)-3,top-2-int(bark%7),skin);
                if(bark%13==5)strand(x0,top+h-2,10+int(bark%29),i,k==6?3:1);
            }else if(k==2){
                if(i%6==2)r.line(x0,top+1,x0-2,top+h-1,glaze);
            }else if(i%9==1)r.rect(x0,top+3,2,2,glaze);
        }
        if(k==1||k==6||k==0)flourish(mid+dir*width/5,y,dir,13+int(seed%11),col);
        r.glow(mid,y-1,33,edge,.116f);
        if(k==3||k==5||k==6){
            for(int j=0;j<6;j++){
                int z=mid+int(hash(j,seed)%width)-width/2;
                int h=int(time*7+hash(row,j)%27)%27;
                r.pixel(z,y-5-h,mix(edge,Ink,h/37.f));
            }
        }
    }
    void draw(){
        if(g.roomId!=0||m.w!=560||cy+ScreenH<639||cy>1305)return;
        for(int d=std::max(0,(cx-158)/1280);d<std::min(7,(cx+ScreenW+158)/1280+1);d++)
            for(int j=0;j<4;j++){
                auto a=roots::get(d,j);
                if(a.x()-cx<-158||a.x()-cx>ScreenW+158||a.lip*16-cy>ScreenH+30||a.bed*16<cy)continue;
                body(a);
            }
    }
};
