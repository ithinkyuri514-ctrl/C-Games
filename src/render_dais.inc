// The last hearing of each ward has a machine-sized cross-section. Coordinates
// are relative to the neighbourhood seal, with positive height above its floor.
// A pitched roof, rope or wheel is scenery. Riveted balconies are real landings.
struct DaisArt {
    using C=uint32_t;
    Renderer& r;
    const Game& g;
    const city::Site& s;
    Town town;
    int x,h,id;
    bool shade,free;
    float t,gear;
    C iron,trim,light,grey,under,tint,sky,bright;
    static constexpr C night=0x0c0c1e;
    static constexpr float circle=6.2831853f;
    DaisArt(Renderer& rr,const Game& gg,const city::Site& site):
        r(rr),g(gg),s(site),town(rr,gg),
        x(int(s.tasks.front().x)-int(g.cameraX)),h(int(s.tasks.front().y)-int(g.cameraY)),
        id(g.save.city.current/city::casesPerDistrict),shade(g.spirit),
        free(g.save.city.page().sites.back().dead&1),t(g.reducedMotion?0:g.time),gear(free?0:t){
        static constexpr C stains[]={
            0xba614f,0x2da3ad,0x65ab7b,0x8d76ac,0xc34244,0xd16235,
            0x5c99c7,0x936895,0x94ad58,0x398696,0xd9a153,0xc6516b
        };
        tint=shade?mix(stains[id],0x3dd2cb,.62f):stains[id];
        iron=mix(tint,0x252136,.73f);
        under=mix(iron,night,.57f);trim=shade?0x559198:0x936546;
        grey=shade?0x424568:0x584960;
        light=shade?0x66e8ce:free?0xffd787:0xf3a04c;
        sky=shade?0x173355:0x241e35;
        bright=shade?0xabcdd6:0xc09162;
        town.palette(shade?Structure::Observatory:Structure::Cathedral);
    }
    void box(int u,int z,int w,int height,C c){r.rect(x+u,h-z-height+1,w,height,c);}
    void ln(int u,int z,int v,int w,C c){r.line(x+u,h-z,x+v,h-w,c);}
    void pt(int u,int z,C c){r.pixel(x+u,h-z,c);}
    void ball(int u,int z,int size,C c){r.circle(x+u,h-z,size,c);}
    void gem(int u,int z,int size,C c){diamond(r,x+u,h-z,size,c);}
    void glow(int u,int z,int size,C c,float strength){r.glow(x+u,h-z,size,c,strength);}
    void slab(int u,int z,int w,int l,C c){town.stoneWall(x+u,h-z-l+1,w,l,c,id*15+u);}
    void rail(int u,int z,int v,int w,int size,C c,C rim){
        int a=std::abs(u-v)<std::abs(z-w),b=1-a;
        for(int i=-size-1;i<=size+1;i++){
            C q=std::abs(i)>size?night:i==-size?rim:i==size?under:c;
            ln(u+i*a,z-i*b,v+i*a,w-i*b,q);
        }
    }
    void bar(int u,int z,int v,int w,int size){rail(u,z,v,w,size,iron,trim);}
    void pin(int u,int z,int a=3){
        ball(u,z,a+1,night);ball(u,z,a,trim);ball(u,z,a-1,under);
        ln(u-a/2,z-a/2,u+a/2,z+a/2,bright);
    }
    void bend(int u,int z,int v,int w,int dip,C c){
        int px=u,py=z;
        for(int i=1;i<=38;i++){
            int a=u+(v-u)*i/38,b=z+(w-z)*i/38-dip*i*(38-i)/361;
            ln(px,py,a,b,night);ln(px,py+1,a,b+1,c);
            if(i%3==2)pt(a,b+1,bright);
            px=a;py=b;
        }
    }
    void drum(int u,int z,int a,int teeth,float ph,bool paddles=false){
        for(int k=-a-2;k<=a+2;k++){
            // Cut out the hub. Flood water and old masonry remain visible
            // through moving spokes, including at the lowest water height.
            auto reach=[&](int v){return int(std::sqrt(float(std::max(0,v*v-k*k))));};
            int outside=reach(a+2),inside=reach(a-7);
            for(int j=inside;j<=outside;j++){
                int q=j*j+k*k;
                C col=q>a*a?night:q>(a-2)*(a-2)?trim:q>(a-5)*(a-5)?iron:under;
                for(int d:{-1,1})pt(u+k,z+j*d,col);
            }
        }
        int staves=teeth>16?teeth/2:teeth;
        for(int i=0;i<teeth;i++){
            float ang=i*circle/teeth+ph;
            float du=std::cos(ang),dv=std::sin(ang);
            int k=u+int(du*(a-3)),b=z+int(dv*(a-3));
            if(i%(teeth/staves)==0){
                rail(u,z,k,b,a>=38?3:1,iron,mix(trim,iron,.53f));pin(k,b,2);
            }
            int length=paddles?12:5;
            rail(k,b,u+int((a+length)*du),z+int((a+length)*dv),paddles?4:2,paddles?grey:trim,paddles?trim:bright);
            if(paddles){
                int ju=u+int((a+12)*du),jz=z+int((a+12)*dv);
                rail(ju-int(7*dv),jz+int(7*du),ju+int(6*dv),jz-int(6*du),2,iron,bright);
            }
        }
        ball(u,z,a/4+2,under);ball(u,z,a/4,trim);ball(u,z,a/4-2,iron);pin(u,z,4);
    }
    void pilaster(int u,int high,int size){
        slab(u-size,0,size*2,high,under);
        for(int d:{-1,1}){
            box(u+d*size-2,0,5,high,iron);
            ln(u+d*size,0,u+d*size,high,grey);
        }
        for(int j=34;j<high;j+=62){
            box(u-size-3,j,size*2+7,5,night);
            ln(u-size-2,j+3,u+size+2,j+3,trim);pin(u,j,2);
        }
        for(int j=0;j<4;j++){
            int w=size+2*j;
            box(u-w,high+j*4,2*w+1,4,j%2?grey:iron);
        }
        gem(u,high+13,size/2+4,under);gem(u,high+13,size/2+1,trim);gem(u,high+13,3,light);
    }
    void arch(int u,int foot,int half,int up,int rad,int size,C c){
        for(int d:{-1,1})rail(u+d*half,foot,u+d*half,up,size,c,trim);
        int a=u+half,b=up;
        for(int i=1;i<=42;i++){
            float ph=i*circle/84;
            int k=u+int(half*std::cos(ph)),j=up+int(rad*std::sin(ph));
            rail(a,b,k,j,size,c,i%3?grey:trim);
            a=k;b=j;
        }
    }
    void hanging(int u,int high,int w,int len,C color,int strip){
        bar(u-w/2-4,high,u+w/2+4,high,2);
        for(int j=1;j<len;j++){
            int dx=int(j*std::sin(1.2f*t+u+j*.05f)*.06f);
            int side=w/2-std::max(0,j-len+w/2);
            for(int i=-side;i<=side;i++){
                if(j>len-14&&hash(i,strip)%18<unsigned(j-(len-14)))continue;
                C c=(std::abs(i)==side-2)?trim:mix(color,night,.3f+.16f*std::sin((i+j*.07f)*.47f));
                pt(u+i+dx,high-j,c);
            }
        }
        int m=high-20;
        gem(u,m,9,under);gem(u,m,7,tint);gem(u,m,5,iron);
        for(int j=-1;j<=1;j++)ln(u+j*3,m-3,u+j*3,m+2+int((strip>>std::abs(j))&1),bright);
    }
    void spark(int u,int z,C c,int radius,int k){
        glow(u,z,radius,c,.21f+.04f*std::sin(t+k));
        gem(u,z,4,c);gem(u,z,2,shade?0xb1eee5:0xffd485);
    }
    void glass(int u,int foot,int w,int length,int col){
        for(int j=-w;j<=w;j++){
            int rise=length-(j*j)/(w+1);
            box(u+j,foot,1,rise,under);
            if(std::abs(j)>=w-2)continue;
            for(int i=3;i<rise-3;i++){
                int f=((j+w+i)/11+(i+w-j)/11+col)%6;
                C c=(i+w+j)%11==0||(i+w-j)%11==0?night:
                    mix(sky,f==2?bright:tint,(f+1)*.066f);
                pt(u+j,foot+i,c);
            }
        }
        ln(u,foot,u,foot+length,night);
    }
    // Catwalks are surfaced after the mechanism, before the actors.
    void steps(){
        for(auto& a:s.walks){
            int u=a.col*Tile-int(s.tasks.front().x),z=int(s.tasks.front().y)-a.row*Tile;
            int w=a.width*Tile;
            // The cable towers, wooden cradle and high stern carry these
            // on ropes and brackets rather than the walls of a building.
            if(id==6||id==9||id==10||id==2||id==8){
                int pole=id==6?(u<0?-114:142):id==9?(u<0?-118:155):id==8?(u<0?-161:161):u<0?-151:151;
                int upper=id==6? (u<0?240:284):id==9? (u<0?221:212):id==8?249:id==10?218:177;
                if(id==9){
                    rail(pole,0,pole,upper,3,iron,grey);
                    bar(pole,upper,pole<0?-103:153,upper-34,3);
                }
                bend(pole,upper,u+(u<0?w-9:9),z,2,grey);
                int q=u+(u<0?5:w-5);
                rail(q,z-4,pole,z-25,2,iron,grey);
            }
            for(int d:{-1,1}){
                int k=u+w/2+d*(w/2-7);
                rail(k,z-6,k-16*d,z-22,2,iron,grey);
                rail(k-16*d,z-22,k-16*d,z-6,1,grey,trim);
                pin(k,z-5,2);
            }
            if(id==2||id==8){
                for(int j=0;j<w;j++){
                    int v=5+int(hash(j/4,z)%6)+int(std::sin(j*.14f)*3);
                    box(u+j,z-v,1,v,0x222332);
                    if(j%3==2)box(u+j,z-v,1,v/2,iron);
                    if(j%9==2)ln(u+j,z,u+j-3,z+4+int(hash(u,j)%6),tint);
                }
            }
            box(u,z-7,w,8,night);box(u+2,z-4,w-4,3,iron);
            ln(u,z,u+w-1,z,mix(bright,0xffedbb,.47f));
            ln(u,z-1,u+w-1,z-1,trim);
            for(int i=3;i<w-2;i+=12){
                pt(u+i,z-3,bright);pt(u+i+1,z-3,under);
                ln(u+i+4,z-6,u+i+10,z-6,grey);
            }
        }
    }
    void horn(int u,int z,int d,int sz){
        for(int j=0;j<sz;j++){
            int w=4+int(j*j*j*.42f/(sz*sz));
            box(u+j*d,z-w,1,2*w+1,under);box(u+j*d,z,1,w,iron);
            box(u+j*d,z-w/3,1,2+w/5,trim);
            if(j%27<2)box(u+j*d,z-w,1,2*w+1,grey);
            pt(u+j*d,z+w,bright);
        }
        int a=sz*2/5;
        for(int i=-a;i<=a;i++){
            int w=int(std::sqrt(float(a*a-i*i))*.49f);
            int m=u+sz*d;
            box(m-w,z+i,w*2+1,1,trim);if(w>=2)box(m-w+2,z+i,2*w-3,1,night);
            if(w>4)pt(m-d*(w-4),z+i,iron);
        }
    }
    // I. The recorder stole the end of a test. Both tracks are visible
    // against the old wood in Spirit. Only one is wired at the public desk.
    void relay(){
        for(int d:{-1,1}){
            pilaster(128*d,194,16);
            bar(145*d,219,0,294,6);
            hanging(170*d,186,24,95,0x913449,3);
            for(int j=0;j<5;j++){
                int u=d*(72+j*10),a=161-j*11;
                rail(u,0,u,a,4,iron,bright);pin(u,a,4);
                rail(u,a,d*42,a,3,iron,trim);
            }
            for(int j=0;j<3;j++)glass(d*(18+j*32),29,14,105,j+id);
            horn(d*24,228,d,69);
        }
        arch(0,3,70,182,81,5,iron);
        for(int i=0;i<7;i++){
            int u=-58+i*19;
            box(u,79,17,80,under);box(u+3,79,11,77,iron);
            for(int j=0;j<9;j++)ln(u+1,83+8*j,u+14,83+8*j,grey);
        }
        for(int d:{-1,1}){
            int z=shade?153+d*8:151;int u=d*36;
            ball(u,z,36,night);ball(u,z,34,trim);ball(u,z,32,under);
            for(int k=0;k<12;k++){
                float a=k*circle/12+gear*d*.36f;
                int q=u+int(27*std::cos(a)),v=z+int(27*std::sin(a));
                bar(u,z,q,v,2);
                if(k==4||k==5)gem(q,v,3,shade?light:0xcb4931);
            }
            for(int i=0;i<4;i++){ball(u,z,14-i*2,i%2?iron:trim);}
            pin(u,z,6);bar(u,224,u,z+32,3);
            if(shade||d==1)bend(u,z-34,d*140,84,22,light);
            else bend(u,z-34,-57,88,18,0x927058);
        }
        bar(-151,206,151,206,5);
        town.bell(x,h-284,40);
        if(shade){
            int n=int(t*2.5f)%7;
            for(int u=-66;u<66;u+=2){
                int a=(std::abs(u-2*n)%46<6)?16:int(hash(u,6)%6);
                ln(u,72-a,u,72+a,0x2b757c);
            }
        }
        glow(0,158,94,light,.085f);
    }
    // II. The blocked return. Removing the wall reveals the old spillway.
    void outfall(){
        for(int d:{-1,1}){
            pilaster(113*d,205,13);
            for(int j=0;j<3;j++){
                int u=d*(99+j*19);
                rail(u,8,u,204+j*6,6,iron,trim);
                pin(u,202+j*6,7);bar(u,205+j*6,d*217,229+8*j,4);
            }
            town.chain(x+154*d,h-229,219);
        }
        arch(0,0,99,112,114,13,under);
        if(!shade){
            for(int j=0;j<24;j++){
                int w=j<12?90:int(std::sqrt(float(144-(j-12)*(j-12)))*7.5f);
                slab(-w,j*8,2*w,8,0x302c3a);
            }
            for(int d:{-1,1})bar(d*82,24,-d*82,179,5);
        }else{
            for(int j=-68;j<69;j++){
                int u=j+int(std::sin(t*1.7f+j)*2),top=185-j*j/64;
                C c=mix(sky,0x73e3da,float(hash(j,3)%21)*.019f);
                ln(u,0,u,top,c);
                int p=int((hash(j,4)%200)+t*65)%200;
                if(p<top-12)ln(u,top-p,u,top-p-9,mix(c,light,.38f));
            }
        }
        drum(0,113,76,24,gear*(shade?-.28f:.06f),true);
        for(int d:{-1,1}){bar(0,113,115*d,2,7);pin(69*d,47,4);}
        drum(0,113,27,12,-gear*.16f);
        for(int i=-3;i<=3;i++){
            town.chain(x+45*i,h-256,35-2*std::abs(i));
            gem(45*i,221+2*std::abs(i),4,trim);
        }
        bar(-156,253,156,253,6);
        glow(0,112,86,0x237faa,.11f);
    }
    void sprig(int u,int z,int v,int w,int d,C c){
        int a=u,b=z;
        for(int j=1;j<=14;j++){
            int i=u+(v-u)*j/14+int(std::sin(j*.224f)*d),k=z+(w-z)*j/14;
            rail(a,b,i,k,std::max(1,5-j/3),mix(c,night,.63f),mix(c,grey,.66f));a=i;b=k;
            if(j>=3&&j%2==0){
                int orient=(j%4?-1:1);
                for(int m=0;m<23;m++){
                    int height=std::min(m,22-m)/2;
                    int l=i+orient*m;
                    box(l,k+m/2-height,1,1+height*2,mix(c,night,.32f));
                    pt(l,k+m/2,mix(c,bright,.36f));
                    if(m>6)pt(l,k+m/2+height,c);
                }
            }
        }
    }
    // III. A rose grows through the clinic roof; the ward survived behind it.
    void orchard(){
        int a=151;
        for(int u=-a;u<=a;u++){
            int up=134+int(std::sqrt(float(a*a-u*u))*.87f);
            int k=std::clamp((u+a)/24,0,12);
            r.blend(x+u,h-up,1,up,shade?0x153352:k%3?0x163733:0x254a44,.74f);
            if((u+a)%24==1)ln(u,0,u,up,iron);
            if((u+a)%24==2)ln(u,0,u,up,mix(trim,tint,.54f));
            for(int v=17;v<up;v+=12){
                int j=(v/12+k)%2?u%24:23-u%24;
                if(j<12&&v+j<up)pt(u,v+j,0x415759);
            }
        }
        arch(0,0,151,134,132,5,iron);bar(-160,135,160,135,3);
        town.vane(x,h-277,18,trim,false);
        if(!shade){
            for(int d:{-1,1}){
                sprig(0,0,130*d,201,d*22,tint);
                sprig(14*d,59,-70*d,168,41*d,tint);sprig(141*d,0,83*d,127,-17*d,tint);
            }
            sprig(0,1,0,185,-17,0x549680);
            for(int j=0;j<42;j++){
                float p=j*2.4f+std::sin(t*.6f)*.042f;
                int a0=47-j,b=13-j/5;
                int u=int(std::cos(p)*a0),z=173+int(std::sin(p)*a0);
                ball(u,z,b+1,under);ball(u,z,b,mix(0x7f254c,0xe48865,j*.017f));
                ball(u+2,z-2,b-3,mix(0x542040,0xdc5c59,j*.012f));
            }
            spark(0,173,light,79,id);
        }else{
            glass(0,77,45,165,4);
            for(int i=-2;i<=2;i++){
                int u=i*47;
                bend(u,219-std::abs(i)*17,u-6,122,6,grey);
                box(u-12,99,25,24,iron);box(u-11,100,23,22,0x8ba9ad);
                ln(u-8,119,u+6,119,night);
                std::string label=std::to_string(17+i);
                r.text(x+u-r.textWidth(label)/2,h-114,label,night);
            }
            bar(-113,80,113,80,3);
            for(int j:{-75,-32,11,54}){
                box(j,82,37,11,grey);box(j+1,84,33,5,bright);box(j+2,89,8,4,bright);
            }
            glow(0,111,83,light,.23f);
        }
    }

    // IV. The offset press and its two contradicting impressions.
    void press(){
        arch(0,0,137,229,86,8,iron);
        for(int d:{-1,1}){
            pilaster(d*96,301,13);
            for(int v:{50,116,182,247}){
                town.bookshelf(x+(d<0?-172:119),h-v,56,3,unsigned(v+41*d));
                bar(117*d,v,177*d,v,3);
            }
            for(int k:{0,1,2}){
                int u=d*(28+k*22);
                town.chain(x+u,h-299,60+k*11);
            }
        }
        for(int z:{44,72,254,281})bar(-124,z,124,z,5);
        drum(0,270,39,18,gear*.21f);
        int drop=shade?32:int(16*(1+std::sin(gear*1.72f)));
        bar(0,251,0,217-drop,10);
        for(int i=0;i<6;i++){
            int z=249-i*6-int(gear*9)%6;
            ln(-12,z,12,z+6,trim);ln(-12,z-1,12,z+5,grey);
        }
        bar(-76,206-drop,76,206-drop,9);
        for(int i=-4;i<5;i++)rail(i*16,203-drop,i*16,180-drop,6,under,grey);
        for(int d:{-1,1}){
            int u=d*36;
            box(u-29,88,60,55,under);box(u-28,89,57,54,shade?0x72acae:0xab8664);
            int shift=shade?d*4:0;
            for(int i=0;i<8;i++)ln(u-21,134-i*5,u+19-(i%4)*4,134-i*5,iron);
            gem(u+13+shift,97,6,d==1&&!shade?0x91323c:iron);gem(u+13+shift,97,3,bright);
            if(shade){ln(u-22,113,u+21,127,0xe7b263);ln(u-22,112,u+21,126,0xe7b263);}
        }
        for(int z:{85,61}){bar(-85,z,85,z,5);for(int u:{-75,-61,61,75})pin(u,z,4);}
    }
    // V. The breached stretch of the north wall: the guns never reached
    // a position on the parapet. They were fired level at the breach.
    void wall(){
        for(int d:{-1,1}){
            for(int j=0;j<11;j++){
                int z=18*j,k=(j<4?39:65)+int(hash(j,d)%26);
                if(!shade&&j<7)k=0;
                int u=d==1?k:-178;
                slab(u,z,178-k,18,j%3==0?under:iron);
                box(u,z+17,178-k,1,grey);
                if(j==10)for(int i=0;i<3;i++)slab(d*(100+i*34)-9,197,19,22,iron);
            }
            for(int i=0;i<3;i++){
                int u=d*(103+i*28);
                glass(u,123,7,47,id);
            }
            hanging(d*129,196,31,96,0x95313a,id);
            pilaster(170*d,219,7);
            int u=105*d;
            if(shade){
                for(int i=0;i<9;i++){
                    int k=d*(65+i*8);
                    int z=51+int(std::sin(i+gear)*2);
                    rail(k,z,k-16*d,159,2,iron,grey);gem(k-16*d,160,6,bright);
                }
                glow(d*38,131,137,0xaa593c,.22f);
            }
            rail(u,56,33*d,75,11,grey,trim);rail(36*d,68,39*d,88,4,iron,trim);
            for(int j=49;j<92;j+=20)rail(j*d,58+(92-j)/4,(j+3)*d,78+(92-j)/4,2,iron,bright);
            drum(111*d,40,23,12,.77f);
            if(shade)for(int i=0;i<44;i++){
                int a=int((i*11+t*35))%144,z=a+74;
                int k=d*(20+int(hash(i,id)%31))+int(std::sin(a*.062f+i)*6);
                ln(k,z,k-3*d,z+4,i%3?tint:light);
            }
        }
        if(!shade){
            arch(0,0,55,64,87,5,iron);
            for(int k=-3;k<=3;k++)bar(k*12,1,k*12,124-k*k*3,2);
            for(int d:{-1,1}){
                for(int j=0;j<4;j++){
                    int u=d*(25+13*j);
                    slab(u-7,141+j%2*4,13,13+j*4,iron);
                }
                bar(d*123,204,d*93,240,3);bar(d*96,233,d*51,217,3);
            }
            bend(-93,240,51,217,41,trim);bend(93,240,-38,152,39,grey);
            town.lantern(x-34,h-190,23,.72f);
        }else{bar(66,159,72,275,2);hanging(72,272,27,78,0xbb3e4c,4);}
    }
    void kiln(){
        for(int d:{-1,1}){
            pilaster(d*128,177,17);
            for(int i=0;i<3;i++){
                int u=d*(98+i*19),z=155+i*16;
                rail(u,0,u,z,7,iron,trim);rail(u,z,0,z+31,6,iron,grey);
                for(int j=0;j<3;j++)pin(u,47+j*44,5);
            }
            town.chimney(x+d*100-13,h-188,26,106,unsigned(330+d));
            for(int i=0;i<3;i++)town.chain(x+d*(26+i*26),h-262,119+i*15);
        }
        for(int i=-72;i<=72;i++){
            int high=312-std::abs(i)*3;
            box(i,1,1,high,under);if(i%8==0)ln(i,26,i,high,iron);
            if(i%5==1)ln(i,174,i,high,grey);
        }
        for(int j=4;j<=6;j++)bar(-28,j*46+6,28,j*46+6,4);
        arch(0,0,58,123,54,12,grey);
        auto c=shade?0x78cbd4:free?0xcd7452:0xff5130;
        for(int u=-48;u<=48;u++){
            int v=103+int(std::sin(t*3+u*.14f)*10+std::sin(t+u*.41f)*8);
            for(int z=0;z<v;z+=3)box(u,z,1,3,mix(c,night,.3f+.64f*z/v));
        }
        for(int u=-5;u<=5;u++)bar(u*9,0,u*9,145-u*u,2);
        for(int i:{46,112})bar(-57,i,57,i,4);
        glow(0,68,110,c,.19f);
        if(shade){
            for(int d:{-1,1}){
                rail(154*d,77,64*d,149,6,grey,bright);
                for(int j=0;j<15;j++){
                    int k=int(t*37+j*9)%90;
                    gem(d*(154-k),77+k*4/5,2,light);
                }
            }
            town.roundel(x,h-163,34,427);
        }else drum(0,163,34,19,gear*.28f);
        bar(-142,189,142,189,3);
    }

    void beacon(int u,int z,bool litNow){
        ball(u,z,12,night);ball(u,z,10,iron);ball(u,z,8,litNow?0x46b089:0x334059);
        bar(u-13,z+9,u+13,z+9,1);bar(u-13,z-9,u+13,z-9,1);
        for(int d:{-1,1})ln(u+8*d,z-8,u+8*d,z+8,trim);
        if(litNow){glow(u,z,55,0x4fe9ae,.35f);ball(u,z,3,0xafffcd);}
    }
    // VII. The sheave has a second, concealed route through the cemetery.
    void hawser(){
        for(int d:{-1,1}){
            int u=d*(d<0?114:142),high=d<0?247:314;
            for(int j:{-1,1})bar(u+j*31,0,u+12*j,high,5);
            for(int k=0;k<high-21;k+=41){
                int v=k%2?1:-1,a=31-k/17;
                bar(u-a,k,u+a,k,3);bar(u+v*a,k,u-v*a,k+41,3);
                pin(u-v*a,k,3);
            }
            drum(u,high,23,12,d*gear*.33f);
            bar(u+23*d,high,u+d*97,high-25,3);
        }
        bend(-113,267,142,337,56,trim);bend(-113,239,142,301,68,grey);
        bend(-113,239,-245,151,36,iron);
        int u=free?20:int(std::sin(gear*.32f)*55),z=188+u/7+u*u/225;
        if(shade){
            bend(-114,244,106,82,12,0x599899);
            u=-69;z=205;
        }
        drum(u,z+17,12,8,t);
        for(int d:{-1,1}){
            bend(u,z+9,u+46*d,z-71,0,trim);
            bend(u+4*d,z,u+28*d,z-102,0,iron);
        }
        for(int j=0;j<35;j++){
            int w=33+j/3;
            box(u-w,z-108+j,2*w,1,j%5==3?grey:under);
        }
        for(int j=-3;j<=3;j++)bar(u+j*11,z-107,u+j*14,z-73,1);
        bar(u-47,z-71,u+47,z-71,3);bar(u-35,z-107,u+35,z-107,2);
        int beat=int(t*3)%10;
        if(shade){
            box(u-29,z-66,37,25,iron);box(u-28,z-65,35,22,0x356264);
            for(int k=0;k<10;k++)ln(u-27+k*3,z-44,u-23+k*3,z-40-int(hash(id,k)%10),bright);
            ln(-113,147,31,241,0x4d947e);ln(31,241,147,185,0x76c5ac);
            glow(31,241,32,0x59f9bc,.24f);
        }
        beacon(-113,147,shade&&beat<6&&beat%2==0);
        beacon(146,185,shade&&beat<6&&beat%2==0);
        for(int i=0;i<3;i++)beacon(28*i-27,46,shade&&beat>=i*2&&beat<=7);
        town.vane(x+143,h-353,23,trim,true);
    }
    // VIII. Twenty-one named empty niches. The little pipes in the back
    // correspond to the people carried through the cordon still breathing.
    void crypt(){
        for(int u=-103;u<=103;u++)box(u,0,1,264+int(std::sqrt(float(10609-u*u))*.67f),under);
        arch(0,0,101,230,103,8,iron);
        for(int d:{-1,1}){
            pilaster(d*130,291,18);
            town.spire(x+d*130,h-306,24,65,2);
            hanging(d*166,284,19,151,0x75488e,id);
        }
        town.roundel(x,h-264,41,125);
        for(int row=0;row<3;row++)for(int col=-3;col<=3;col++){
            int u=col*26,z=51+row*54+(3-std::abs(col))*4;
            int n=row*7+col+3;
            town.arch(x+u,h-z-30,12,34,grey);
            town.arch(x+u,h-z-30,11,31,night);
            if(shade){
                for(int k=0;k<3;k++)ln(u-6+k*6,z+3,u-6+k*6,z+31,iron);
                glow(u,z+23,16,light,.13f+.06f*std::sin(t+n));
                gem(u,z+18+int(3*std::sin(t+n)),3,n==16?Gold:light);
            }else{
                box(u-8,z,17,27,iron);gem(u,z+26,8,iron);gem(u,z+14,2,trim);
                ln(u-5,z+6,u+5,z+6,grey);
            }
            if(n==16)spark(u,z+37,light,28,n);
            for(int j=0;j<2;j++)pt(u+j*4-2,z+32,bright);
        }
        for(int u=-134;u<=134;u+=7)town.candle(x+u,h-12-int(hash(u,1)%5),int(hash(u,id)%9)+3);
    }
    // IX. The hounds found a track between the thorns. Moss has since
    // covered the little boots on the hooks, but the road has been kept.
    void kennel(){
        for(int d:{-1,1}){
            for(int j=0;j<4;j++){
                int u=d*(69+j*28);
                sprig(u,0,u-63*d,199+int(hash(u,id)%84),d*34,tint);
                sprig(u,53,u+23*d,129,d*19,tint);
            }
            for(int i=0;i<4;i++){
                int u=d*(66+25*i);
                rail(u,0,u+16*d,148,5,under,grey);
                gem(u+17*d,153,7,grey);
                bar(20*d,87,161*d,3,4);bar(41*d,13,129*d,121,3);
            }
            if(!shade){
                bar(81*d,78,51*d,210,9);bar(161*d,245,0,321,8);
                bar(166*d,0,166*d,239,6);pin(166*d,239,6);
            }
            for(int j=0;j<14;j++){
                int u=(27+int(hash(j,d)%142))*d;
                int v=227+int(hash(u,id)%48);
                int size=17+int(hash(j,d+9)%28);
                for(int k=0;k<27;k++){
                    float a=k*2.4f;
                    int dd=int(size*k*.036f);
                    int ax=u+int(dd*std::cos(a)),az=v+int(dd*std::sin(a));
                    ball(ax,az,5+int(hash(k,v)%9),mix(under,tint,.06f+.019f*k));pt(ax,az+7,tint);
                }
            }
            bend(0,301,d*147,188,59,trim);
            town.lantern(x+d*91,h-176,25,.72f);
        }
        if(shade){
            // The old mountain pass. Show empty leather shoes and a trail,
            // never a live hound on the opposite bank.
            for(int i=0;i<2;i++)for(int j=0;j<19;j++){
                int u=int(std::sin(.27f*j)*29)+15*i-8,v=j*9+37+3*i;
                if(j%5==0)glow(u,v,10,light,.25f);
                gem(u,v,2,light);for(int k=-1;k<=1;k++)pt(u+2*k,v+3,light);
            }
        }else{
            for(int i=-2;i<=2;i++){
                int u=i*23;
                bar(u-15,98,u,123,3);bar(u,123,u+15,98,3);
                box(u-9,53,19,42,iron);town.arch(x+u,h-82,6,30,night);
            }
            for(int k=-1;k<3;k++){
                int u=k*16-9;
                town.chain(x+u,h-179,17);
                box(u-6,150,9,12,trim);box(u-5,147,13,5,iron);
                ln(u-5,147,u+8,147,bright);
            }
            bar(-72,180,72,180,3);
        }
    }
    // X. A second mirror under the awning. The old light reaches a different
    // receiver from the present day repair.
    void ship(){
        for(int i=-4;i<=4;i++){
            int u=34*i;
            bar(u,0,u,39+3*i*i,4);
            for(int d:{-1,1}){
                bar(u,6,u+d*16,34+i*i,2);
                pin(u,9,3);
            }
            slab(u-8,0,16,6+std::abs(i),under);
        }
        rail(-146,16,146,16,3,under,grey);
        for(int i=-178;i<=178;i++){
            int rise=(i*i)/650;
            int z=19+rise;
            for(int j=0;j<69;j++){
                int v=z+j;
                if(std::abs(i)>124+j)continue;
                C c=j%11==0?night:j%11==1?grey:under;
                pt(i,v,c);if(j==66||j==55)pt(i,v,trim);
            }
            if(i%23==0){pin(i,z+53,2);ln(i-7,z+19,i-1,z+36,grey);}
        }
        for(int j=-4;j<=4;j++){
            int u=j*30,z=67+j*j;
            ball(u,z,9,night);ball(u,z,7,trim);ball(u,z,6,iron);
            if((j&1)||free){ball(u,z,4,light);glow(u,z,17,light,.16f);}
        }
        int top=shade?310:263;
        bar(-31,88,2,top,5);bar(-151,97,-106,234,4);
        bar(-139,top-47,116,top-86,4);
        bar(137,113,185,175,5);
        bend(-157,94,-3,top,31,trim);bend(-106,236,2,top,34,grey);bend(2,top,172,157,35,trim);
        bend(-106,236,-24,103,15,grey);
        for(int i=0;i<206;i++){
            int u=i-114,z=top-54-i*39/255;
            int depth=int((shade?106:74)*std::sin(3.14159f*i/207))+18;
            if(!shade&&i>117)depth-=std::min(43,(i-117)*3);
            if(!shade&&i%37>23)depth-=int(hash(i,4)%19);
            for(int j=0;j<depth;j++){
                int drift=int(j*.16f+std::sin(t+i*.04f)*j*.046f);
                C c=i%39==1?grey:mix(iron,tint,.12f+.08f*std::sin(i*.16f));
                if(std::abs(i-102)+std::abs(j-46)<25)c=trim;
                pt(u+drift,z-j,c);
            }
            if(depth>0)pt(u+int(depth*.16f),z-depth,trim);
        }
        for(int k=-2;k<=2;k++)bend(-114,top-54,78+k*29,90,29,iron);
        int u=70,z=152;
        for(int d:{-1,1})bar(u+26*d,z-20,u,z,5);
        ball(u,z,19,night);ball(u,z,17,trim);ball(u,z,15,under);
        rail(u-10,z-(shade?12:-12),u+10,z+(shade?12:-12),3,grey,bright);
        beacon(-138,123,shade);
        if(shade){
            ln(-138,121,u,z,0x429e83);ln(u,z,159,229,0x7accab);
            ln(u,z,12,82,0x478ba3);glow(u,z,38,light,.33f);
        }else{town.lantern(x+158,h-142,34,.86f);}
    }
    // XI. A hidden forty-first drawer and the same weight twice.
    void scales(){
        for(int d:{-1,1}){
            pilaster(d*152,225,19);
            bar(d*157,225,0,295,7);
            for(int j=0;j<20;j++){
                int u=d*(16+(j%5)*25),z=15+20*(j/5);
                box(u-12,z,25,20,night);box(u-11,z+1,23,18,iron);
                ln(u-11,z+17,u+11,z+17,grey);
                box(u-5,z+6,11,5,trim);ln(u-4,z+9,u+4,z+9,under);
            }
        }
        bar(0,81,0,284,9);town.roundel(x,h-245,33,186);
        int lean=(shade||free)?0:21+int(std::sin(gear*.63f)*4);
        bar(-132,214-lean,132,214+lean,4);pin(0,214,10);
        for(int d:{-1,1}){
            int u=103*d,z=214+d*lean*103/132;
            pin(u,z,5);
            for(int k:{-1,1})bend(u,z,u+k*40,z-73,4,trim);
            for(int j=-40;j<=40;j++){
                int a=1+(1600-j*j)/106;
                box(u+j,z-73-a,1,a,iron);pt(u+j,z-73-a,trim);
            }
            bar(u-40,z-73,u+40,z-73,2);
            for(int j=0;j<28;j++){
                int a=14-j/4;
                box(u-a,z-70+j,2*a,1,j%9?grey:trim);
            }
            pin(u,z-53,4);
            if(shade&&d==-1){
                box(u-5,z-68,10,21,0x5faaa5);box(u-2,z-45,4,6,bright);
                glow(u,z-61,37,light,.48f);
            }
        }
        if(shade||free){
            box(-24,77,49,27,night);box(-21,79,43,17,iron);
            box(-17,83,34,18,bright);for(int i=0;i<4;i++)ln(-12,87+i*3,10,87+i*3,under);
            spark(14,83,light,28,id);
        }
    }
    // XII. The two steam shafts continue to work independently. Once the
    // Crown is gone its line is dark. The other stops at the street wheel.
#include "render_brake.inc"
    void proxy(){
        arch(0,0,159,167,162,12,under);
        arch(0,0,137,171,135,4,iron);
        for(int d:{-1,1}){
            bool stopped=d<0?g.save.bosses[2]:(g.save.bell.teeth==3||city::achieved(g,city::siteCount-1,0));
            C c=stopped?iron:d>0?0xaa4c44:light;
            pilaster(164*d,285,16);
            for(int j=0;j<4;j++){
                int u=d*(30+29*j);
                glass(u,25,13,195-j*17,id);
                bar(u,0,u,162-j*15,3);
                pin(u,160-j*15,4);
            }
            drum(d*78,141,43,18,stopped?0.f:t*d*.25f,true);
            for(int i=0;i<4;i++)bend(d*(58+6*i),201,d*(130+i*12),277,18,trim);
            for(int j=0;j<5;j++){
                int u=d*(37+j*11),z=185+5*(j%3)+int((stopped?0:std::sin(t*1.9f+j*.3f))*6);
                int v=d*(17+j*10);
                ln(120*d+j*6,283,u,z,grey);
                rail(u,z,v,z+34,4,iron,bright);rail(v,z+34,v-11*d,z+45,4,grey,bright);
                pin(v,z+32,4);pin(u,z,4);
            }
            rail(d*42,189,d*92,195,8,iron,trim);
            for(int i=0;i<3;i++)rail(d*(48+i*12),196,d*(74+i*12),210,3,under,trim);
            for(int j=0;j<6;j++){
                int v=stopped?j*22:int(gear*40+j*22)%132;
                gem(124*d,v+14,3,c);
            }
            glow(d*78,141,47,c,.16f);
        }
        drum(0,112,27,15,free?0:t*.57f);
        town.bell(x,h-321,51);
        if(shade){
            for(int i=0;i<2;i++)bend(64+i*7,109,28+i*5,73,36,0xb55851);
            for(int i:{-1,1})ln(i*2,239,i*2,121,0x739690);
            spark(0,126,light,57,12);
        }else if(!free){
            ln(-93,234,0,260,0xa78a68);ln(0,260,72,222,0xa78a68);
        }
    }
    void draw(){
        if(x< -256||x>ScreenW+256||h<0||h>ScreenH+420)return;
        switch(id){
        case 0:relay();break;case 1:outfall();break;case 2:orchard();break;
        case 3:press();break;case 4:wall();break;case 5:kiln();break;
        case 6:hawser();break;case 7:crypt();break;case 8:kennel();break;
        case 9:ship();break;case 10:scales();break;case 11:proxy();break;
        default:break;
        }
        for(int k=-186;k<186;k+=3){
            int z=61-int(hash(id,k)%13);
            r.blend(x+k,h-z,3,z,0x0c101f,.39f);
        }
        steps();
        if(id==11)serviceNiche();
    }
};
void drawHearingDais(Renderer& r,const Game& g){
    if(!city::isActive(g))return;
    const auto& seat=g.route.sites.back();
    if(seat.trial!=city::Trial::Tribunal||seat.tasks.empty()||seat.walks.empty())return;
    DaisArt(r,g,seat).draw();
}
