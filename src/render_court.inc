// The twelve offices. Local coordinates point towards the victim and up
// from the floor. Only the coloured torso is solid: tools, banners, spirits
// and head-dresses are free to anticipate a strike outside that volume.
struct OfficeArt {
    using C=uint32_t;
    Renderer& r;
    const Enemy& e;
    int x,y,f,id;
    float t;
    bool wind,cut,spent;
    int h,b,beat;
    C light,edge,plate,shadow,velvet,flash;
    static constexpr C bone=0xf5d6ad,gilt=0xebb365,soot=0x1b1324;
    OfficeArt(Renderer& r,const Enemy& e,int x,int y,float t):
        r(r),e(e),x(x),y(y),f(e.facing<0?-1:1),id(std::clamp(e.kind-13,0,11)),t(t),
        wind(e.phase==1||(e.rite.active&&e.rite.elapsed<1.24f)),
        cut(e.phase==2||(e.rite.active&&!wind)),spent(e.phase==3),
        h((spent?31:wind?43:cut?37:40)+int(2*std::sin(t*3+id))),
        b(spent?5:wind?-4:cut?6:0),beat(int(std::sin(t*8)*((std::abs(e.vx)>10)?5:1))){
        constexpr C palette[]={0xffca68,0x78ece2,0xff627b,0x9bbafa,0xff7752,0xff9531,
                               0x91dfff,0xc59af7,0xb9db76,0x67e4de,0xf5c751,0xfa6084};
        light=palette[id];
        edge=mix(light,bone,.43f);plate=mix(light,0x514864,.61f);
        shadow=mix(light,0x170f27,.84f);velvet=mix(light,0x372236,.55f);
        if(e.hitFlash>0){plate=bone;velvet=mix(velvet,bone,.67f);shadow=mix(shadow,edge,.4f);}
        flash=e.enraged?0xff435e:light;
    }
    void p(int a,int v,C c){r.pixel(x+a*f,y-v,c);}
    void bar(int a,int v,int w,int hh,C c){r.rect(x+(f>0?a:-a-w+1),y-v-hh+1,w,hh,c);}
    void l(int a,int v,int i,int j,C c){r.line(x+a*f,y-v,x+i*f,y-j,c);}
    void ball(int a,int v,int z,C c){r.circle(x+a*f,y-v,z,c);}
    void gem(int a,int v,int z,C c){diamond(r,x+a*f,y-v,z,c);}
    void shine(int a,int v,int z,C c,float value){r.glow(x+a*f,y-v,z,c,value);}
    // A faceted stroke and an illuminated trailing edge.
    void rod(int a,int v,int i,int j,int w,C c,C lit){
        bool up=std::abs(i-a)<std::abs(j-v);
        for(int n=-w;n<=w;n++){
            int dx=up?n:0,dy=up?0:n;
            l(a+dx,v+dy,i+dx,j+dy,std::abs(n)==w?Ink:n==w-1?lit:c);
        }
    }
    void ring(int a,int v,int z,C c,int marks=0){
        int count=z*6+8;
        for(int n=0;n<count;n++){
            float q=6.283185f*n/count;
            int i=a+int(z*std::cos(q)),j=v+int(z*std::sin(q));
            p(i,j,c);if(marks&&!(n%marks))gem(i,j,1,edge);
        }
    }
    void glowEye(int a,int v,int z){
        gem(a,v,z+2,Ink);gem(a,v,z,flash);gem(a+1,v+1,std::max(0,z-2),White);
        shine(a,v,wind?24:12,flash,wind?.49f:.27f);
    }
    void flame(int a,int v,int height,C colour){
        for(int i=0;i<height;i++){
            int u=a+int(std::sin(t*8+i*.37f+a)*i*.2f);
            int w=std::max(0,(height-i)/4);
            bar(u-w,v+i,2*w+1,1,mix(colour,0xeb394a,float(i)/height));
            if(i<height*2/3)bar(u-w/2,v+i,w+1,1,mix(White,colour,.28f));
        }
        shine(a,v+4,16,colour,.32f);
    }
    void link(int a,int v,int endX,int endY,int sag,C c){
        int n=std::max(std::abs(endX-a),std::abs(endY-v));
        for(int j=0;j<=n&&n>0;j++){
            int i=a+(endX-a)*j/n,u=v+(endY-v)*j/n-4*sag*j*(n-j)/(n*n);
            p(i,u,c);if(j%4==0){p(i,u+1,edge);p(i,u-1,shadow);}
        }
    }
    void mask(int a,int v,int z,C c){
        ball(a,v,z+1,Ink);ball(a,v,z,c);
        for(int j=0;j<z+2;j++){
            int w=std::max(1,z-j/2);
            bar(a-w,v-j,w*2+1,1,c);p(a-w,v-j,velvet);p(a-w+1,v-j,plate);
        }
        for(int d:{-1,1}){
            int i=a+d*(z/2);
            l(i-d,v,i+d,v+1,Ink);p(i,v-1,Ink);p(i,v,flash);
        }
        l(a,v-z/2-1,a,v-z,shadow);
    }
    void boots(int width=6){
        for(int d:{-1,1}){
            int a=d*(9+beat),v=(beat*d<0?-beat*d:0);
            rod(d*7,19,a,4+v,width,shadow,plate);
            bar(a-width,v+1,width*2+3,5,Ink);
            bar(a-width+1,v+2,width*2+1,3,plate);
            l(a-width,v+2,a-1,v+4,edge);
            for(int i=0;i<3;i++)l(a-width+1,7+v+i*3,a+width-1,6+v+i*3,plate);
        }
    }
    // A hem with a row of torn gold embroidery. Wind pulls it up and back.
    void gown(int hem,int top,int low,int train,C c){
        for(int v=low;v<=h-4;v++){
            float u=float(v-low)/(h-4-low);
            int w=hem+int((top-hem)*u),a=int(u*b-(1-u)*(train+(wind?6:0)));
            a+=int(3*std::sin(t*5+v*.29f)*(1-u));
            for(int i=-w;i<=w;i++){
                int drape=int(2*std::sin(i*.44f+t)+2);
                if(v<low+drape)continue;
                C col=mix(shadow,c,.36f+.22f*std::sin(i*.65f+v*.17f));
                if(std::abs(i)>=w-1)col=i>0?plate:Ink;
                if(v==low+drape+1)col=(i%3)?plate:edge;
                p(a+i,v,col);
            }
        }
    }
    void arm(int a,int v){
        rod(b+9,h-8,b+15,h-16,4,shadow,plate);
        rod(b+15,h-16,a,v,4,velvet,edge);
        ball(a,v,5,Ink);ball(a,v,4,plate);l(a-2,v+2,a+3,v+2,edge);
    }
    void stitchmouth(){
        // A reliquary full of bobbins pays out the red thread of testimony.
        int u=b-14,v=h+1;
        ring(u,v,18,velvet,8);ring(u,v,21,gilt);
        for(int i=0;i<7;i++){
            float q=t*.56f+i*.8976f;
            gem(u+int(20*std::cos(q)),v+int(20*std::sin(q)),2,light);
        }
        for(int i=0;i<4;i++){
            int a=b-29+i*4,j=h-2+i*3;
            rod(a,15,a+4,j,2,0x9a3846,gilt);
            bar(a+1,j,7,2,bone);bar(a-3,13,7,2,gilt);
        }
        boots(4);gown(22,10,1,4,0x7a3542);
        for(int d:{-1,1}){
            rod(b+7*d,h-4,d*10,6,3,0x952642,gilt);
            for(int i=0;i<5;i++)gem(d*10,10+4*i,1,edge);
            for(int i=0;i<4;i++)l(b+d*5,h-8-i*2,b+d*19,h-5-i*3,i?plate:edge);
        }
        for(int i=0;i<18;i++){
            int w=9-i/3;
            bar(b-w,h+4+i,w*2+1,1,(i<4)?gilt:shadow);
            p(b-w,h+4+i,edge);p(b+w,h+4+i,plate);p(b,h+4+i,gilt);
        }
        gem(b,h+18,4,velvet);gem(b,h+18,2,bone);
        mask(b,h,8,bone);
        bar(b-6,h-6,13,2,0x642839);
        for(int i=-5;i<6;i+=3)l(b+i,h-7,b+i+2,h-3,0xb04e46);
        int a=b+(cut?30:18),j=wind?36:22;
        int tx=a+(cut?29:wind?-12:8),ty=cut?18:j+32;
        link(b-26,h-1,a-3,j-12,17,0xff5057);
        rod(a-4,j-11,tx,ty,2,plate,edge);ring(a-4,j-11,3,Gold);
        link(b+4,h-6,a-4,j-11,5+beat,0xff6063);arm(a,j);
        gem(tx,ty,2,White);
        if(wind)shine(tx,ty,31,flash,.45f);
    }
    void diver(){
        // Twin pressure hoses and barnacle-encrusted ballast shoes.
        for(int i=0;i<2;i++){
            int a=b-26+10*i;
            ball(a,h+3,5,Ink);bar(a-5,13,11,h-10,Ink);bar(a-4,14,9,h-10,velvet);
            bar(a-2,15,2,h-12,plate);bar(a-4,24,9,3,gilt);bar(a-4,34,9,2,gilt);
            for(int n=0;n<4;n++){
                int v=int(std::fmod(t*14+n*7+i*4,28.f));
                ring(a+int(std::sin(v*.27f)*3),h+7+v,1+n%2,n==3?plate:edge);
            }
        }
        boots(7);
        for(int j=0;j<4;j++){
            int a=b-20-j%2*6,prev=a,u=h-4;
            for(int i=0;i<35;i++){
                int v=std::max(1,h-4-i+int(3*std::sin(t*3+i*.14f+j*1.8f)));
                int n=a-i*(j+2)/7+int(7*std::sin(i*.23f+j+t*2));
                l(prev,u,n,v,Ink);ball(n,v,std::max(0,4-i/9),i%4?shadow:plate);
                if(i%5==2)gem(n,v,1,light);
                prev=n;u=v;
            }
        }
        ball(b,h-13,19,Ink);ball(b,h-13,17,plate);
        for(int i=0;i<5;i++)rod(b-15,h-8-i*4,b+12,h-10-i*4,2,velvet,plate);
        ball(b+2,h+1,16,Ink);ball(b+2,h+1,14,0x80664f);
        ring(b+2,h+1,13,Gold,10);ball(b+4,h+1,11,0x0c2534);
        ball(b+5,h,8,0x23666c);ball(b+7,h+1,5,light);ball(b+8,h+2,3,White);
        for(int i=-1;i<=1;i++){
            rod(b+i*5+3,h+10,b+i*5+5,h-8,1,shadow,plate);
            l(b-4,h+i*4,b+13,h+i*4,velvet);
        }
        shine(b+8,h,20,flash,.4f);
        int a=b+(cut?30:17),v=wind?h:23;
        link(b-18,h-7,a,v,19,edge);arm(a,v);
        rod(a-1,v-16,a+4,v+19,3,shadow,gilt);
        ring(a+4,v+17,5,edge);
        for(int d:{-1,1}){
            rod(a,v-15,a+11*d,v-9,3,plate,edge);
            l(a+11*d,v-10,a+13*d,v-2,bone);gem(a+13*d,v-2,2,light);
        }
    }
    void rose(int a,int v,int size){
        for(int n=0;n<2;n++){
            for(int i=0;i<5;i++){
                float phi=i*1.2566f+n*.65f+.10f*std::sin(t*3);
                int d=(size-n*2)/2,j=a+int(d*std::cos(phi)),k=v+int(d*std::sin(phi));
                ball(j,k,d+1,0x541d3d);ball(j,k,d,0xa63052);
                l(j-d+1,k+1,j,k+d,0xff91a0);p(j+1,k,0xe35972);
            }
        }
        gem(a,v,2,soot);p(a,v+1,Gold);p(a+2,v,gilt);
    }
    void headsman(){
        for(int j=0;j<4;j++){
            int q=b-6,u=h-14;
            for(int i=0;i<=26;i++){
                float phi=.10f*i+j*.49f;
                int a=b-6-int((i+4)*std::sin(phi))-j*4;
                int v=h-14+i+int(j*6+4*std::sin(phi*2+t*2));
                rod(q,u,a,v,2,0x314040,0x90a65b);
                if(i%6==1)l(a,v,a-5,v+5,0xb8c078);
                q=a;u=v;
            }
            rose(q,u,j==3?8:6);
        }
        boots(6);gown(19,14,5,4,0x923449);
        for(int i=-1;i<=1;i++)rod(b-14,h-4+i*5,10,13+i*4,2,0x453341,0x8b5d55);
        for(int d:{-1,1})rose(b+15*d,h-6,9);
        for(int j=0;j<21;j++){
            int w=std::min(10,std::min(2+j,22-j));
            bar(b-w,h-9+j,w*2+1,1,0x2f142b);p(b-w,h-9+j,0x962f51);p(b+w,h-9+j,0xea667b);
        }
        rose(b-6,h+9,6);rose(b+6,h+7,4);
        for(int d:{1,-1})l(b+2*d,h,b+6*d,h+2,bone);
        l(b,h,b-2,h-8,plate);
        int ax=b+(cut?29:15),v=wind?37:21;
        int q=wind?-5:cut?46:24,u=wind?63:cut?17:47;
        rod(ax-(q-ax)/2,v-(u-v)/2,q,u,3,0x724138,gilt);
        for(int j=-13;j<=13;j++){
            int w=7+(169-j*j)/24;
            int a=q+w+3;
            l(q-3,u+j/2,a,u+j,shadow);l(q,u+j/2,a-2,u+j,plate);
            l(q+w,u+j,q+w+2,u+j,edge);
            if(j%4==2)p(a-1,u+j,0xce374c);
        }
        l(q+1,u,q+17,u,White);rose(q,u,6);arm(ax,v);
    }
    void typebearer(){
        for(int d:{-1,1}){
            for(int j=0;j<6;j++){
                int u=b+d*11,v=h-17+j*5;
                int a=b+d*(34+j*3),n=v-16+j*8+int(5*std::sin(t*2+j*.24f));
                rod(u,v,a,n,4,shadow,plate);
                for(int k=-2;k<=2;k++){
                    C c=(k==2?bone:mix(plate,bone,.35f));
                    l(u+d*5,v+k,a-d*2,n+k,c);
                    if(k%2==0)for(int m=0;m<5;m++){
                        int i=6+m*4,z=u+d*i,w=v+k+i*(n-v)/std::abs(a-u);
                        if(m%3!=0)l(z,w,z+d*2,w,velvet);
                    }
                }
                l(a,n+3,a-d*3,n-4,edge);
            }
        }
        for(int j=0;j<4;j++){
            int i=int(t*15+j*13)%52,a=b-12-i/2+int(4*std::cos(t*3+j));
            bar(a,h+18-i,6,7,plate);bar(a,h+19-i,5,5,bone);l(a+1,h+20-i,a+4,h+21-i,shadow);
        }
        gown(15,10,3,6,0x676a9e);
        for(int i=0;i<5;i++)l(b-11,h-8-i*2,b+9,h-16-i*2,plate);
        bar(b-9,h+4,18,9,shadow);bar(b-13,h+5,27,3,plate);
        l(b-15,h+8,b+13,h+8,bone);l(b-12,h+7,b-15,h-3,gilt);
        mask(b,h-2,7,bone);
        bar(b-8,h-3,17,3,soot);p(b+3,h-2,light);
        int v=h-(wind?6:cut?16:21),a=b+(cut?25:13);
        arm(a,v-3);
        for(int d:{-1,1})for(int i=0;i<18;i++){
            int j=v+i/4+(i<6?0:1);
            bar(a+d*i,j,1,11,shadow);bar(a+d*i,j+2,1,8,bone);
            if(i>2&&i<16&&i%5)for(int z:{4,6,8})p(a+d*i,j+z,plate);
        }
        glowEye(a,v+9,3);
    }
    void marshal(){
        // Three decaying military standards flank an entirely empty gorget.
        for(int i=0;i<3;i++){
            int a=b-25+i*7,v=h+8+i*5;
            rod(a,7,a-3,v,2,0x773e30,gilt);gem(a-3,v+3,4,gilt);
            for(int j=0;j<19+i*3;j++){
                int u=a-j-4,n=v-2+int(3*std::sin(t*5+j*.27f));
                int ht=14-j/5-int(hash(i,j)%5);
                bar(u,n-ht,1,ht,i%2?0x6d2632:0x9c3434);p(u,n-1,gilt);
                if(j%8<2)l(u,n-3,u,n-8,plate);
            }
        }
        boots();gown(16,17,9,2,0x943842);
        for(int d:{-1,1}){
            for(int i=0;i<4;i++){
                int a=b+d*16,v=h-1-i*3;
                bar(a-8,v-3,17,4,shadow);
                l(a-7,v-1,a+7,v+1,i?plate:gilt);
            }
            rod(b+7*d,h-2,b+12*d,h+7,2,plate,gilt);
        }
        for(int i=0;i<5;i++)l(b-12,h-i*3-7,b+10,h-i*3-10,plate);
        ball(b,h,9,Ink);bar(b-9,h-3,19,2,velvet);bar(b-11,h-5,23,2,gilt);
        for(int i=0;i<8;i++)gem(b-7+(i*9)%15,h-1+int(t*13+i*7)%19,1,i%2?flash:plate);
        int a=b+(cut?23:13),v=wind?32:23;
        int dx=cut?1:wind?12:27;
        int q=a+35-dx/2,u=v+dx;
        rod(a-26,v-dx/2,q,u,2,0x723933,gilt);
        for(int i=-4;i<=4;i++)l(q,u+i,q+14,u+dx/3,i>1?bone:plate);
        arm(a,v);
        int side=b+(wind?14:-4);
        for(int j=-17;j<=17;j++){
            int w=std::min(14,std::min(4+(17+j),19-j/2));
            bar(side-w,21+j,2*w+1,1,Ink);bar(side-w+1,21+j,2*w-1,1,0x872737);
            for(int d:{-1,1})p(side+d*(w-2),21+j,gilt);
        }
        mask(side,24,7,0xcf967a);glowEye(side,12,2);
    }
    void stoker(){
        for(int i=0;i<3;i++){
            int a=b-23+i*10,v=h+9+(i%2)*10;
            bar(a-5,16,11,v-15,Ink);bar(a-4,17,9,v-16,shadow);
            bar(a+1,17,2,v-16,velvet);
            for(int j:{2,8,24})bar(a-6,v-j,13,2,plate);
            flame(a,v,10+i*3+int(3*std::sin(t*5+i)),light);
        }
        boots(8);ball(b,h-14,20,Ink);ball(b,h-14,18,velvet);
        ball(b+1,h-15,14,0x471c27);ball(b+1,h-15,12,0xf35a20);
        for(int i=-2;i<=2;i++)flame(b+i*3,h-23,12+i*i,gilt);
        for(int i=-2;i<=2;i++)rod(b+i*4,h-5,b+i*4+3,h-25,2,0x512e31,plate);
        ring(b+1,h-15,14,plate,8);
        mask(b+4,h+2,7,0xc8b095);
        bar(b-2,h+1,14,3,0x451e2a);glowEye(b+6,h+2,2);
        for(int d:{-1,1}){
            int a=b+18*d,v=h-6;
            ball(a,v,11,Ink);ball(a,v,9,shadow);
            for(int i=0;i<4;i++)l(a-7,v+5-i*3,a+8,v+3-i*3,i==0?edge:velvet);
            int u=a+d*(cut?17:6),j=wind?41:cut?16:11;
            rod(a,v-3,u,j,8,0x463541,plate);
            ball(u,j,11,Ink);ball(u,j,9,shadow);
            for(int i=-1;i<=1;i++){
                bar(u+i*5-2,j-7,4,13,velvet);bar(u+i*5-1,j,2,6,light);
                bar(u+i*5-1,j-5,2,3,0xe15922);
            }
            shine(u,j,22,light,.38f);
        }
    }
    void pilot(){
        // The sails are a working astrolabe. Their angular speed advertises
        // the wind-up while the holes in the wheel stay transparent.
        int a=b-8,v=h-7;
        ring(a,v,31,plate,14);ring(a,v,34,velvet);
        for(int i=0;i<8;i++){
            float angle=i*.785398f+t*(wind?1.85f:.65f);
            float co=std::cos(angle),si=std::sin(angle);
            int u=a+int(37*co),j=v+int(37*si);
            int q=a+int(24*co-11*si),n=v+int(24*si+11*co);
            for(int m=0;m<26;m++){
                int k=a+int((9+m)*co),z=v+int((9+m)*si);
                l(k,z,q,n,m%6?mix(velvet,plate,m/25.f):edge);
            }
            l(q,n,u,j,edge);l(a,v,u,j,Gold);gem(u,j,2,light);p(u,j,White);
            if(i%2==0)link(u,j,u-9,j-7,5,edge);
        }
        gown(11,10,3,6,0x4c7d97);
        for(int j=0;j<4;j++)l(b-9,h-9-j*4,b+8,h-13-j*4,gilt);
        mask(b,h,7,bone);bar(b-9,h+4,19,4,shadow);
        for(int i=-2;i<=2;i++)gem(b+i*4,h+8+6-std::abs(i)*3,4-std::abs(i),plate);
        ring(b+3,h,5,0x8a5b43);glowEye(b+3,h,3);
        int q=b+(cut?29:18),j=h+(wind?5:-17);
        arm(q,j-6);
        ring(q,j,9,Gold,8);ring(q,j,5,light);
        for(int d:{-1,1}){l(q,j,q+12*d,j,edge);l(q,j,q,j+12*d,edge);}
        glowEye(q,j,3);
    }
    void duke(){
        for(int d:{-1,1}){
            int a=b+d*(wind?30:cut?14:23);
            for(int j=0;j<51;j++){
                int i=a+d*j/7,v=h-35+j,w=std::min(11,std::min(6+j/6,54-j));
                bar(i-w,v,2*w+1,1,Ink);bar(i+1-w,v,2*w-1,1,0x49273d);
                for(int s:{-1,1}){
                    p(i+(w-1)*s,v,plate);p(i+(w-3)*s,v,velvet);
                    if(j%11==4)gem(i+(w-2)*s,v,1,gilt);
                }
            }
            rod(a+d*4,h-23,a+d*6,h+9,2,0x865c4b,gilt);
            rod(a+d*5-7,h-1,a+d*5+7,h,2,0x865c4b,Gold);
            int v=h+9+int(4*std::sin(t*2+d*2));
            mask(a+5*d,v,6,edge);
            link(a+d*4,v-8,b,h-12,18,Gold);
        }
        gown(19,9,1,0,0x643b82);
        for(int i=0;i<6;i++)link(b-13,h-6-i,b+13,h-6-i,6+i*3,i%2?plate:gilt);
        mask(b,h,9,0xd8bce5);
        for(int d:{-1,1})l(b+d,h-1,b+d*6,h+1,Ink);
        for(int i=-2;i<=2;i++){
            bar(b+i*4-1,h+6,3,7+i*i,0x7d5277);gem(b+i*4,h+13+i*i,2,edge);
        }
        bar(b-10,h+6,21,2,gilt);glowEye(b,h+9,2);
        for(int d:{-1,1}){
            int i=b+d*(cut?24:5),v=h-(wind?7:18);
            rod(b+d*11,h-7,b+d*14,h-23,4,shadow,plate);
            rod(b+d*14,h-23,i,v,3,plate,bone);
            for(int n=0;n<4;n++)l(i+n*d,v,i+(n-2)*d,v+6-n,bone);
        }
    }
    void huntress(){
        // An ivory bow, two antlers and the back half of a hind.
        for(int j=0;j<4;j++){
            int a=j<2?-23:6,d=j%2?1:-1;
            int u=a+(j<2?-6:4)+d*beat,v=3+(d*beat>0?d*beat:0);
            rod(a,18,u+6,10,3,plate,edge);rod(u+6,10,u,v,2,velvet,plate);
            bar(u-1,v-2,5,3,soot);l(u,v+1,u+3,v,gilt);
        }
        ball(-20,21,11,Ink);ball(-20,21,9,velvet);
        for(int j=0;j<14;j++)l(-22,14+j,6,13+j,j>10?plate:velvet);
        for(int i=0;i<13;i++)p(-27+i*2,18+int(hash(i,12)%8),bone);
        for(int j=0;j<5;j++)l(-27,21+j,-42+int(3*std::sin(t*4+j*.4f)),30+j*2,plate);
        for(int d:{-1,1}){
            int u=b+d*5,v=h+4;
            for(int i=0;i<5;i++){
                int a=u+d*(7-i),j=v+1+i*2;
                rod(u,v,a,j,i<3?2:1,plate,edge);
                if(i!=4){
                    l(a,j,a+d*(i-1),j+10,edge);
                    l(a+d*(i-1),j+10,a+d*(i+2),j+13,bone);
                    gem(a+d*2,j+8,2,light);
                }
                u=a;v=j;
            }
            gem(b+d*11,h+6,5,velvet);
        }
        gown(12,7,16,0,0x45603f);mask(b,h,8,bone);
        for(int i=0;i<9;i++)l(b-3,h-8+i,b-25-i,h-11+i*2,i%2?0x484942:0x70744d);
        bar(b-8,h-1,17,3,shadow);
        for(int d:{-1,1})gem(b+4*d,h,1,flash);
        glowEye(b,h+5,2);
        int a=b+(cut?31:23),v=h-11;
        arm(a,v);int pull=wind?b-9:a-12;
        for(int d:{-1,1}){
            rod(a,v,a-3,v+d*13,2,0x81684a,gilt);
            rod(a-3,v+d*13,a-12,v+d*26,2,plate,bone);
            l(a-12,v+26*d,pull,v,edge);
        }
        l(pull-3,v,a+15,v,gilt);gem(a+15,v,3,edge);l(a+12,v,a+18,v,White);
        if(wind)shine(a+15,v,23,flash,.52f);
    }
    void ferryman(){
        // His shadow takes the second oar and rows a half-beat later.
        int u=b-15,v=h+int(4*std::sin(t*3));
        rod(u,v-4,u-4,12,10,0x1e3549,plate);mask(u,v,6,plate);
        rod(u+3,v+13,-36+beat,4,2,0x49415b,plate);
        for(int i=0;i<11;i++)l(u-15+i*3,v+4,u+i-5,v+13,velvet);
        gown(17,9,4,0,0x286076);mask(b,h-1,7,bone);
        for(int i=-18;i<=18;i++){
            int w=13-std::abs(i)*3/5;
            bar(b+i,h+4,1,w,i%3?velvet:plate);p(b+i,h+w+4,edge);
        }
        bar(b-19,h+3,39,2,shadow);
        for(int i=-16;i<=14;i+=7)link(b+i,h+3,b+i-3,h-9+int(hash(i,9)%6),0,gilt);
        bar(b-6,h-1,13,3,Ink);glowEye(b+3,h,2);
        for(int i=0;i<3;i++)link(b-9,h-8-i*4,b+10,h-8-i*4,5,plate);
        for(int i=-39;i<=39;i++){
            int q=i*i/117;
            if(q<12)bar(i,2+q/2,1,10+q/2,shadow);
            p(i,11+q,Gold);p(i,10+q,plate);
            if(i%3==0)p(i,2+q/2,light);
            p(i,1+int(2*std::sin(t*3+i*.28f)),plate);
        }
        for(int a:{-32,32}){
            bar(a-1,20,3,11,0x885845);bar(a-3,27,7,7,velvet);
            gem(a,30,3,light);shine(a,30,17,flash,.4f);
        }
        int a=b+(cut?25:16),j=wind?36:24;
        rod(a-13,j+29,a+9,8,2,0x635347,edge);
        rod(a+7,14,a+12,3,4,0x553e40,gilt);arm(a,j);
    }
    void auditor(){
        for(int d:{-1,1}){
            int a=b+d*32,v=h+13+d*(wind?8:cut?-7:int(5*std::sin(t*2)));
            rod(b,h+13,a,v,2,0x714436,gilt);
            for(int s:{-1,1})link(a,v,a+s*10,v-28,3,Gold);
            gem(a,v,3,light);
            for(int i=-12;i<=12;i++){
                int u=v-33+i*i/25;
                bar(a+i,u,1,3,velvet);p(a+i,u+3,gilt);
                if(std::abs(i)<7)bar(a+i,u+4,1,6-(std::abs(i)/3),plate);
            }
            ball(a,v-24,5,0x956138);ring(a,v-24,5,edge);bar(a-1,v-26,3,5,gilt);
            int coin=int(t*26+(d==1?13:0))%23;
            gem(a-d*(coin/6),v-35-coin,2,gilt);
        }
        boots(5);rod(b,10,b,h+16,6,plate,Gold);gem(b,h+18,4,gilt);
        ball(b,23,16,Ink);ball(b,23,15,0x86523b);
        ring(b,23,14,edge,7);ball(b,23,11,shadow);
        for(int j=0;j<12;j++){
            float q=j*.523599f;gem(b+int(10*std::cos(q)),23+int(10*std::sin(q)),1,gilt);
        }
        l(b,23,b+int(std::sin(t*4)*8),23+int(std::cos(t*4)*8),bone);
        l(b,23,b-4,28,gilt);glowEye(b,23,2);
        ball(b,h+1,11,Ink);ball(b,h+1,9,plate);
        for(int d:{-1,1}){
            ball(b+4*d,h+2,4,shadow);ring(b+4*d,h+2,4,gilt);
            gem(b+4*d,h+2,1,light);
        }
        bar(b-6,h-5,13,3,Ink);bar(b-2,h-9,5,6,0xc07b3a);gem(b,h-9,2,Gold);
    }
    void proxy(){
        int v=h-11;
        ring(b,h+2,26,velvet,11);ring(b,h+2,22,gilt);
        for(int d:{-1,1}){
            for(int j=0;j<3;j++){
                C c=d==1?0xffbf5f:Teal;
                int a=b+d*(wind?32+j*6:cut&&j==1?47:25+j*7);
                int n=v+20-j*20+int(std::sin(t*4+j)*3);
                if(cut&&j==0)n-=12;
                rod(b+d*8,v,a-9*d,n-9,4,0x452241,plate);
                rod(a-9*d,n-9,a,n,4,shadow,c);
                ball(a,n,6,soot);ball(a,n,4,plate);
                for(int k=-2;k<=1;k++)bar(a+k*3,n,2,5+(k&1)*2,c);
                if(j==0){
                    rod(a-4*d,n-6,a+6*d,n+13,2,velvet,edge);
                    bar(a+6*d-9,n+9,19,11,soot);bar(a+6*d-8,n+10,17,9,plate);
                    for(int s:{1,-1})bar(a+6*d+s*6,n+9,2,11,gilt);
                    gem(a+6*d,n+14,3,c);
                }else if(j==1)flame(a,n+4,wind?19:13,c);
                else link(a,n,b,h-8,9,c);
            }
        }
        boots(6);gown(20,13,2,0,0x722442);
        for(int d:{-1,1}){
            C c=d==1?gilt:Teal;
            for(int j=0;j<6;j++){
                int i=b+d*(7+j),n=h-8-j*4;
                rod(b+d*2,n-5,i,n,2,velvet,c);
            }
            for(int j=0;j<15;j++){
                int a=b+d*(6+j/2),n=h+j;
                bar(a-2,n,5,1,j%3?gilt:plate);p(a-2*d,n,c);
            }
            flame(b+13*d,h+12,11,d==1?light:Teal);
        }
        mask(b,h,9,bone);bar(b-8,h-2,17,4,Ink);
        for(int i=0;i<2;i++)gem(b-4+8*i,h,2,i==1?light:Teal);
        l(b-3,h-8,b+2,h+10,soot);l(b-2,h-8,b+3,h+10,light);
        glowEye(b,h-15,5);
    }
    void draw(){
        switch(id){
        case 0:stitchmouth();break; case 1:diver();break; case 2:headsman();break;
        case 3:typebearer();break; case 4:marshal();break; case 5:stoker();break;
        case 6:pilot();break; case 7:duke();break; case 8:huntress();break;
        case 9:ferryman();break; case 10:auditor();break; case 11:proxy();break;
        }
        if(wind||e.enraged)shine(b,h,30,flash,wind?.3f:.14f);
        if(spent)shine(b,h-13,29,Gold,.25f);
    }
};
void custodian(Renderer&r,int x,int y,const Enemy&e,float time){
    OfficeArt(r,e,x,y,time).draw();
}
