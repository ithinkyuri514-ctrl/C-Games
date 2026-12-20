// Copper plates. The animation is sampled from the selected mechanical
// instant. Switching the source or pausing never advances the mechanism.
struct PlateArt:JournalArt {
    AlarmArt set;
    const bell::State& s;
    const bell::Exposure& a;
    int k;
    bool echo;
    static constexpr C voidInk=0x080d1b,iron=0x4c485c,tan=0xaa693e,
        brass=0xe39f53,lit=0xffdea0,verdigris=0x22888e,bright=0x87fad2;
    C key,mat,edge,ink;
    float time;
    PlateArt(Renderer& surface,const Game& game):JournalArt(surface,game),set(surface,game),
        s(game.investigation),a(bell::plate(s.item)),k(s.scene),echo(s.shade),
        key(echo?bright:lit),mat(echo?0x315468:0x744436),edge(echo?0x52a8b2:brass),ink(echo?0x13253b:0x241a2b),
        time(game.reducedMotion?1.f:s.age){set.t=.34f*k+.08f*std::sin(time*.6f);}
    void bar(int x,int y,int u,int v,int width,C col,C rim){
        const bool tall=std::abs(u-x)<std::abs(v-y);
        for(int j=-width-1;j<=width+1;j++){
            int dx=tall?j:0,dy=tall?0:j;
            ln(x+dx,y+dy,u+dx,v+dy,std::abs(j)>width?voidInk:j==-width?rim:j==width?ink:col);
        }
    }
    void cord(int x,int y,int u,int v,int w,C col){
        bar(x,y,u,v,w,col,mix(col,lit,.58f));
        int l=std::max(std::abs(x-u),std::abs(y-v));
        bool up=std::abs(y-v)>std::abs(x-u);
        for(int j=3;j<l-2;j+=w+2){
            int b=x+(u-x)*j/l,c=y+(v-y)*j/l;
            int h=up?w:w/2,p=up?w/2:w;
            ln(b-h,c+p,b+h,c-p,0x482939);
            ln(b-h,c+p-1,b+h,c-p-1,mix(col,lit,.48f));
        }
    }
    void stud(int x,int y,int n){
        r.circle(x,y,n+1,voidInk);r.circle(x,y,n,edge);r.circle(x+1,y+1,n-1,mat);
        ln(x-n/2,y+n/2,x+n/2,y-n/2,ink);ln(x-n/2,y+n/2-1,x+n/2,y-n/2-1,key);
    }
    void cogs(int x,int y,int rad,int teeth,float phase,int nick=-1){
        float d=6.2831853f/teeth;
        r.circle(x,y,rad,voidInk);r.circle(x,y,rad-3,mat);
        for(int i=0;i<teeth;i++){
            float f=phase+i*d;int limit=i==nick?rad-7:rad+rad/6;
            for(int j=-10;j<=10;j++){
                float w=f+j*d*.027f;
                int a0=int((rad-8)*std::cos(w)),b=int((rad-8)*std::sin(w));
                int a1=int(limit*std::cos(w)),e=int(limit*std::sin(w));
                ln(x+a0,y+b,x+a1,y+e,i==nick?0xff7440:j<0?edge:mat);
            }
            if(i==nick){
                int ux=x+int(std::cos(f)*rad),uy=y+int(std::sin(f)*rad);
                r.circle(ux,uy,6,0xd25c3c);r.circle(ux,uy,4,0x562c2a);
                r.glow(ux,uy,23,0xff4f21,.35f);
            }
            if(!(i%2)){
                int u=x+int((rad-14)*std::cos(f)),v=y+int((rad-14)*std::sin(f));
                stud(u,v,3);
            }
        }
        r.circle(x,y,rad*7/10,edge);r.circle(x,y,rad*7/10-4,ink);
        for(int j=0;j<6;j++){
            float f=j*1.0472f+phase;
            bar(x,y,x+int(.65f*rad*std::cos(f)),y+int(.65f*rad*std::sin(f)),rad/13,mat,edge);
        }
        r.circle(x,y,rad/4,voidInk);r.circle(x,y,rad/5,edge);stud(x,y,rad/7);
    }
    void burst(int x,int y,C c,int height=38){
        r.glow(x,y,72,c,.55f);r.glow(x,y,23,White,.72f);
        for(int i=0;i<29;i++){
            float a0=float(i)*2.4f;
            int len=5+int(hash(i,x)%height),u=int(std::cos(a0)*len),v=int(std::sin(a0)*len);
            ln(x+u,y+v,x+u*2/3,y+v*2/3,i%3?c:lit);r.pixel(x+u,y+v,White);
        }
        gem(x,y,10,White);
    }
    void shop(){
        for(int j=0;j<14;j++)for(int i=-1;i<=15;i++){
            int u=i*72+(j%2)*36;
            C c=mix(ink,voidInk,float(hash(i,j)%9)*.077f);
            box(u,38+j*25,71,24,c);box(u+2,39+j*25,62,1,mix(iron,c,.73f));
        }
        for(int i=0;i<5;i++){
            int y=85+i*43,x=45+int(hash(i,4)%720);
            bar(0,y,960,y,7,mix(mat,ink,.73f),iron);
            box(x-3,y-11,14,23,ink);box(x,y-10,4,21,iron);
        }
        for(int i:{22,318,607,905})set.beam(i,46,38,293,ink,iron);
        set.chain(85,43,12);set.chain(885,53,20,32);
        set.beam(0,266,960,48,0x1f1924,mat);
        r.blend(0,0,960,350,0x070916,.31f);
    }
    void tide(int y){
        for(int j=0;j<350-y;j++){
            box(0,y+j,960,1,mix(0x345163,0x0d1a30,std::min(j/75.f,1.f)));
            for(int i=0;i<7;i++){
                int w=int(hash(i,j)%39),x=int(hash(j,i)%1000)+int(std::sin(j*.26f+i+time*2)*9)-24;
                box(x,y+j,w,1,j%9==0?edge:((i+j)%3?0x284358:0x47798a));
            }
        }
        ln(0,y,959,y,edge);
    }
    void pipe(){
        shop();
        // An elliptical flared horn, riveted test bed and split tuning fork.
        for(int j=0;j<156;j++){
            int v=11+(j*j*j)/57420;
            box(282-j,175-v,1,v*2,0x532e2c);
            box(282-j,175-v,1,v,mat);box(282-j,176-v,1,std::max(1,v/3),tan);
            box(282-j,178-v,1,std::max(1,v/9),brass);
            if(j%39<=4)box(282-j,175-v,1,v*2,j%39?mat:edge);
        }
        for(int i=-76;i<=76;i++){
            int w=int(40*std::sqrt(1-i*i/5776.f));
            box(127-w,175+i,2*w+1,1,lit);box(129-w,175+i,2*w,1,tan);
            if(std::abs(i)<71)box(132-w,175+i,2*w-5,1,mix(voidInk,0x883c25,std::abs(i)/102.f));
        }
        bar(253,174,280,260,9,mat,brass);bar(270,175,390,175,8,mat,brass);
        bar(390,175,390,256,7,tan,lit);
        for(int i=0;i<3;i++){
            int v=145+i*30,len=(i+k)%3*6;ln(112-len,v,98-len,v-3+i*3,key);
            ln(105-len,v+1,99-len,v+1-3+i*3,key);
        }
        cogs(329,225,39,15,k*.36f);
        box(399,245,157,22,ink);box(403,244,149,7,edge);
        int foot=k<2?216+k*11:k==3?237:242;
        for(int side:{-1,1}){
            int x=477+side*31;
            bar(x,foot-141,x,foot-64,7,iron,key);
            bar(x,foot-64,477,foot-44,7,iron,key);
            if(side==1)ln(x-7,foot-127,x+7,foot-122,voidInk);
        }
        bar(477,foot-44,477,foot,6,iron,key);
        if(k==2||k==4)burst(477,244,lit,k==2?18:10);
        bool shortKnock=echo&&(k==2||k==3),longKnock=echo&&k==5;
        int pull=longKnock?42:shortKnock?14:0;
        bar(587,122,851,122,12,tan,brass);
        bar(587,122,587,267,14,mat,brass);
        bar(841,122,841,267,14,mat,brass);
        for(int j:{606,712,824}){
            box(j,102,17,41,ink);box(j+1,103,13,40,mat);box(j+2,104,4,39,key);stud(j+7,122,4);
        }
        set.chain(636,56,12);
        int v=210-pull;
        cord(722,133,722,v,4,tan);
        bar(656,210,722,v,6,iron,lit);bar(722,v,795,210,6,iron,lit);
        for(int x:{656,795})stud(x,210,9);
        stud(722,v,10);
        for(int i=0;i<17;i++){
            int u=729+i,y=v+9+i;
            ln(u,y,u+27+pull/3,y+40-pull,i<4?0xf3724b:i<11?0xcb3931:0x771e32);
        }
        if(pull)r.glow(730,v,46,0xff7a3b,.44f);
        if(longKnock){burst(722,151,bright,20);bar(727,v+8,816,v+9,5,0xd94430,0xff9e59);}
    }
    void glove(int x,int y,int f,bool open,C shell){
        // Forearm recedes through the cuff; knuckle plates overlap on the grip.
        bar(x+f*31,y+12,x+f*205,y+71,31,shell,edge);
        for(int j=3;j>=0;j--){
            int u=x+f*(j*22+45),v=y+11+j*6;
            bar(u+f*19,v-31,u,v+33,10,mat,edge);stud(u+f*11,v,4);
        }
        for(int j=0;j<60;j++){
            int u=x+f*(21-j),v=std::abs(j-23);
            box(u,y-31+v/3,1,67-v/2,voidInk);box(u,y-27+v/3,1,59-v/2,shell);
        }
        for(int i=0;i<4;i++){
            int v=y-21+15*i,p=open?37-3*i:0;
            bar(x+7*f,v,x-(38+p)*f,v+(open?i*3:1),7,shell,edge);
            bar(x-(38+p)*f,v,x-(open?48+p:40)*f,v+(open?7:10),5,mat,key);
            stud(x-24*f,v+1,3);
        }
        bar(x+14*f,y-19,x-19*f,y-35,10,shell,edge);
        bar(x-19*f,y-35,x-35*f,y-23,7,shell,key);
    }
    void belfry(){
        set.sky(!echo);set.flakes();
        set.beam(31,39,897,39,ink,mat);
        set.beam(-3,48,61,336,ink,mat);
        set.beam(890,48,78,336,ink,mat);
        set.chain(80,55,18);set.chain(674,54,17,9);set.chain(322,69,13,-7);
        cogs(189,105,46,15,.16f*k);
        int twist=k<3?k*4:12;
        int x=470+twist;
        set.chain(x,0,11);
        for(int y=0;y<156;y++){
            int w=29+int(41*std::sqrt(std::min(y/35.f,1.f)))+y/7+y*y*y/130000;
            int mid=x+k/2+y/21;
            box(mid-w-2,100+y,w*2+5,1,voidInk);box(mid-w,100+y,w*2+1,1,ink);
            box(mid-w,100+y,w,1,mat);box(mid-w,100+y,w*4/9,1,tan);box(mid-w+3,100+y,w/6,1,edge);
            if(y%99<4||y==16||y>146)box(mid-w,100+y,w*2,1,y%2?brass:tan);
            r.pixel(mid-w,100+y,lit);
        }
        for(int i:{51,43,33,28})gem(x,161,i,i%2?edge:ink);
        for(int i:{-1,0,1})box(x-3+i*12,141+4*std::abs(i),6,32-8*std::abs(i),brass);
        for(int i=-3;i<=3;i++)gem(x+i*28,221,7,edge);
        for(int j=-107;j<=107;j++){
            int h=int(14*std::sqrt(1-j*j/11449.f));
            box(x+j,251-h,1,2*h+1,voidInk);r.pixel(x+j,251+h,edge);
        }
        int hammer=x-68+9*std::min(3,k)-(k>3?(k-3)*9:0);
        bar(x,245,hammer,276,7,iron,edge);r.circle(hammer,275,15,voidInk);stud(hammer,272,12);
        int gap=k<4?0:(k-3)*18;
        if(gap){
            cord(169,129,164-gap/2,181-gap,7,brass);
            cord(160+gap,181+gap,258,288,7,tan);
            for(int i=-7;i<9;i+=3){
                ln(164-gap/2+i,180-gap,164-gap/2+2*i,190-gap+std::abs(i),key);
                ln(160+gap+i,181+gap,160+gap+2*i,169+gap+std::abs(i),tan);
            }
        }else cord(169,131,194,287,8,tan);
        // Pull rope circles the sheave. Blade crosses the first strand at mark IV.
        cord(218,78,757,148,6,tan);cord(757,148,800,274,6,tan);
        glove(783,191,1,false,iron);
        constexpr int tips[]={318,271,221,161,361,632,744};
        constexpr int paths[]={35,62,110,177,33,59,184};
        int end=tips[k],h=paths[k];
        int hand=k<4?551+(k-3)*34:551-25*(k-3);
        bar(hand,252,hand+94,267,8,iron,edge);
        bar(hand-12,216,hand-25,279,5,mat,brass);
        for(int j=-12;j<=12;j++){
            ln(end,h,hand-18,248+j,j<0?0x787c94:j==0?White:j>9?lit:0x363f5d);
        }
        ln(end,h,hand-21,236,White);glove(hand+37,255,1,false,0x484053);
        if(k==3)burst(179,183,lit);
        // A wall relief ends in a blind corner. The reflection in the
        // bridge water looks back through it, showing the second arm.
        if(!echo){
            set.beam(692,48,277,274,0x161525,0x493242);
            for(int i=0;i<7;i++)for(int j=0;j<4;j++){
                int u=718+81*j-i%2*41,v=58+i*35;
                box(u,v,80,34,0x221b2b);
                box(u+2,v+2,72,2,0x4b3342);
            }
            for(int i=0;i<50;i++)ln(602+i,60,704,164-i,0x261c27);
            for(int w:{677,883})set.beam(w,40,32,290,0x271a27,tan);
            set.chain(654,49,20,10);
            r.glow(799,111,66,0xeb8937,.31f);
            for(int j:{0,1,2})bar(772+22*j,130-std::abs(1-j)*8,772+22*j,238,6,mat,brass);
            box(747,191,94,13,mat);box(747,190,94,2,edge);stud(794,191,10);
            if(k==6)r.glow(674,177,74,brass,.33f);
        }else{
            tide(280);
            for(int u:{254,609,881})bar(u,49,u,334,7,0x163546,edge);
            for(int j=0;j<63;j++){
                int u=82+int(hash(k,j)%824),v=74+int(hash(j,k+17)%212);
                r.blend(u,v,6+int(hash(4,j)%37),1,0xa2dee4,.24f);
                if(j%5==1)ln(u,v+3,u+6,v+3,0x618891);
            }
            set.chain(853,45,13,-27);stud(828,206,9);
            if(k==6)burst(743,181,0xff9752);
            r.glow(168,176,76,Teal,.23f);
        }
    }
    void sickbed(){
        set.sky(true);r.blend(0,0,960,352,0x0a1d32,.5f);
        tide(265);
        for(int j=0;j<4;j++){
            int x=104+236*j;
            set.beam(x,205,58,168,ink,mat);
            set.beam(x-13,199,83,22,iron,edge);
            for(int d:{-1,1})bar(x+30,284,x+29+d*69,224,6,mat,edge);
        }
        set.beam(-5,223,977,24,ink,mat);
        int x=150+26*(echo?k:std::min(k,4)),y=187;
        for(int side:{-1,1}){
            int u=x+side*114+105;
            r.circle(u,203,22,voidInk);r.circle(u,203,19,iron);r.circle(u,203,14,ink);
            for(int j=0;j<4;j++){
                float angle=.785398f*j+x*.028f;
                int v=int(std::sin(angle)*14),b=int(std::cos(angle)*14);
                ln(u-b,203-v,u+b,203+v,edge);
            }
            stud(u,203,6);bar(u-17,183,u,199,4,mat,brass);
            bar(u,155,u,186,4,iron,key);
        }
        bar(x-36,y,x+253,y,6,iron,edge);
        for(int i=-13;i<24;i++)ln(x+i*6,y-6,x+i*6+4,y-16,0x263048);
        for(int i=-10;i<235;i++){
            int top=125-int(31*std::sin(i*.0099f))+i*i/1860;
            if(i<30)top=119+(i-12)*(i-12)/23;
            C cover=i<31?0xdeb888:i<62?0x889da1:i<159?0x28495e:0x35677b;
            box(x+i,top,1,y-top-8,cover);
            box(x+i,top,1,4,i<62?lit:0x79b3ae);
            if(i>49&&i%41<6)box(x+i,top+12,1,y-top-21,0x1a384b);
        }
        for(int i=0;i<28;i++)ln(x+11-i,117+i/6,x+12-i,135+i/7,0x30202b);
        ln(x+16,124,x+22,123,ink);
        bar(x+33,143,x+237,143,4,iron,brass);
        bar(x+239,143,x+253,157,4,iron,key);
        bar(x+253,157,x+253,y,4,iron,brass);
        box(x+248,150,12,16,0xe4993a);
        for(int j=0;j<3;j++)ln(x+248,152+j*4,x+259,153+j*4,lit);
        int v=echo?249:124;
        bar(518,v,518,279,10,mat,brass);
        bar(510,v,870,v,8,iron,edge);
        for(int j=0;j<5;j++)bar(555+70*j,v+2,555+70*j,272,5,mat,edge);
        set.chain(830,48,echo?15:6);
        cogs(779,218,35,15,echo?1.4f:.32f);stud(518,237,15);
        if(!echo&&k==4)burst(505,158,0xffc258);
        if(!echo&&k>4){box(507,155,7,17,0xffc258);ln(504,167,514,176,lit);}
        if(echo&&k>=4)r.glow(x+254,y-42,61,bright,.32f);
    }

    void signal(){
        set.sky(true);
        for(int y=0;y<260;y++){
            int w=int(std::sqrt(std::max(0,260*260-y*y))*1.75f);
            for(int u:{-1,1})ln(480+u*w,293-y,480+u*480,293-y,0x1c1a2d);
        }
        set.chain(657,48,8);set.chain(870,48,11);set.chain(75,60,17,10);
        set.beam(2,277,957,26,ink,mat);
        cord(362,151,900,90,4,mat);
        // Three pulses at marks II, IV, VI. The display carries the old
        // receiver and the triggered cargo-shutter on separate readings.
        bool flash=k==1||k==3||k==5;
        int caught=echo?(k+1)/2:0;
        int x=191,y=206;
        bar(144,275,144,128,10,mat,edge);bar(144,135,203,135,6,mat,brass);
        r.circle(x,155,17,ink);r.circle(x,155,13,tan);r.circle(x,155,10,ink);
        for(int i=-28;i<29;i++){
            int h=36-i*i/62;
            box(x+i,y-h,1,2*h,flash?0x6ae6b0:0x31575a);
            if(std::abs(i)>20)box(x+i,y-h,1,2*h,mat);
        }
        for(int i:{-40,-35,35,40})bar(x-31,y+i,x+31,y+i,3,mat,lit);
        bar(x,y+42,x,y+70,5,mat,brass);
        if(flash){r.glow(x,y,111,0x4efa7d,.46f);r.circle(x,y,11,lit);r.glow(x,y,33,bright,.74f);}
        // Twin angled silver leaves and a hinge on a brass arc.
        cogs(468,214,62,19,.58f);
        bar(470,225,490,290,8,iron,brass);
        int tilt=echo?58:-45;
        bar(422,206-tilt,528,206+tilt,9,iron,edge);
        bar(423,203-tilt,529,203+tilt,3,0xa5dfdf,White);
        for(int d:{-1,1})stud(475+d*53,206+d*tilt,8);
        bar(449,163,518,121,6,iron,lit);
        set.beam(680,109,184,156,ink,mat);
        box(693,127,156,121,voidInk);box(706,136,127,104,iron);
        for(int i=0;i<3;i++){
            int u=728+i*41;
            bool litNow=i<caught;
            box(u-17,146,35,88,ink);box(u-14,149,29,82,litNow?0x2f9781:0x563138);
            int drop=litNow?43:0;
            bar(u,156+drop,u,190+drop,8,mat,lit);stud(u,181+drop,4);
            if(litNow){gem(u,170,8,bright);r.glow(u,169,32,bright,.38f);}
        }
        for(int j=0;j<3;j++)ln(688,107+j,852,107+j,key);
        if(flash){
            int dx=echo?711:591,dy=echo?187:45;
            for(int j=-2;j<=2;j++){
                C c=j==0?White:j>0?0x228565:bright;
                ln(217,y+j,476,y+j,c);ln(476,y+j,dx,dy+j,c);
            }
            r.glow(479,y,49,bright,.45f);
            if(caught==3)burst(809,176,bright);
        }else if(caught==3)bar(715,133,825,92,6,tan,lit);
        set.flakes();
    }
    void automaton(){
        shop();
        int q=193,cy=187;
        // A cut-down tooth becomes visible above the housing on mark III.
        float angle=(k-2)*.523599f;
        cogs(q,cy,79,12,angle,k>=2&&echo?0:-1);
        set.beam(53,224,268,60,ink,mat);
        set.beam(66,82,249,35,mat,edge);
        stud(q,cy,25);
        for(int j=0;j<7;j++){
            int x=92+29*j;
            box(x,236,23,32,voidInk);box(x+2,238,19,28,j==k?edge:iron);
            if(k==j){box(x+9,236,4,32,key);r.glow(x+10,254,25,key,.42f);}
        }
        int drop=k<3?0:k<5?34:echo?34:0;
        int v=156+drop;
        bar(398,277,398,115,9,mat,edge);bar(563,277,563,115,9,mat,edge);
        for(int j=0;j<8;j++){
            int y0=183+drop+j*(9-drop/9);
            bar(456,y0,498,y0+4,2,iron,key);
        }
        bar(275,187,475,v+12,9,mat,brass);
        bar(475,166,475,v+1,14,iron,lit);
        bar(418,v,637,v+6,13,mat,edge);
        stud(475,v,16);stud(615,v+6,10);stud(326,v+10,8);
        bar(632,v+6,764,v+6,7,0x8b342f,0xffb36a);
        if(k==2&&echo)burst(q+76,cy,0xffb263);
        int level=k<2?102:k<3?144:k<5?191:113;
        glove(724,level,1,k<2||k>=5,echo?0x8c8e99:0x60403d);
        if(echo){
            for(int i=0;i<4;i++)ln(720+i*16,level-12,754+i*14,54,0xc5e3df);
            for(int j=0;j<4;j++)gem(731,level+j*15-23,3,lit);
            cogs(874,140,32,15,angle);
        }else{
            for(int i=0;i<3;i++)bar(774+i*8,level-21,751+i*8,level+43,3,0xb49e75,lit);
        }
        if(k>=5)r.glow(493,v-18,62,echo?0xd55426:bright,.31f);
    }
    void lastFerry(){
        set.sky(!echo);
        r.blend(0,0,960,347,0x101125,.3f);
        // Boat rail travels left as the gate descends behind its stern.
        int x=431-76*k;
        int y=190+(k%2)*3;
        for(int i=0;i<87;i++){
            int w=290-i*i/74;
            box(x-w,y+i,w*2,1,i%12?0x503035:0x1f1a2d);
            if(i%12==2)box(x-w,y+i,w*2,1,tan);
            if(i<7)box(x-w,y+i,w*2,1,brass);
        }
        for(int j=-7;j<=7;j++)bar(x+36*j,y-42,x+36*j,y,3,mat,edge);
        bar(x-270,y-43,x+270,y-43,4,tan,lit);
        for(int i=-4;i<=3;i++){
            int u=x+56*i,v=y-52-i%3*5;
            r.circle(u,v-9,16,ink);r.circle(u+3,v-6,10,0x925340);
            for(int j=0;j<32;j++)box(u-13-j/3,v+j,26+2*j/3,1,mat);
        }
        // The smallest passenger, wrapped in the baker's striped apron.
        for(int j=-27;j<=27;j++){
            int h=int(std::sqrt(std::max(0,729-j*j))*.56f);
            box(x+228+j,y-15-h,1,h*2,j%9==0?0xce5136:lit);
        }
        r.circle(x+242,y-24,9,0xb77250);r.pixel(x+245,y-26,voidInk);
        r.glow(x+230,y-25,48,lit,.22f);
        if(k>=4){
            bar(x+170,y-41,x+224,y-82,7,iron,brass);
            bar(x+224,y-82,x+292,y-71,6,0xae6947,lit);
            for(int i=-2;i<3;i++)ln(x+291,y-71+i,x+311-std::abs(i)*3,y-70+i*4,lit);
        }
        tide(250);
        cord(-11,255,227,210+k*5,6,0xa76e46);
        stud(204,225+k*4,11);
        int floor=k==6?196:87+k*2;
        for(int j=0;j<7;j++){
            int u=289+j*95;
            bar(u,46,u,floor-22,11,iron,edge);
            for(int i=0;i<27;i++)ln(u-27+i,floor-30,u,floor+12,mat);
            for(int i=0;i<27;i++)ln(u+i,floor-30,u,floor+12,iron);
            ln(u-26,floor-30,u,floor+12,key);stud(u,floor-22,6);
        }
        set.beam(244,floor-58,716,28,ink,mat);
        set.chain(891,48,16,-6);
        cogs(771,196,70,19,k*.12f);
        if(!echo){
            // The copper camera is lashed to the last boat, facing the
            // quay. The wheel catches only a silhouette through the rain.
            set.beam(596,52,57,306,ink,mat);
            bar(617,134,770,292,12,mat,brass);
            r.blend(566,48,394,276,0x0f192b,.49f);
            bar(445,92,445,317,8,mat,tan);
            glove(457,200,1,false,ink);
            for(int j=0;j<32;j++){
                int u=365+int(hash(k,j)%529),v=78+int(hash(j+7,k)%211);
                ln(u,v,u-13,v+23,0x546076);
            }
            set.beam(352,215,701,88,0x211c2c,iron);
            for(int i=0;i<7;i++){
                int u=388+88*i;
                bar(u,210,u,307,12,0x312839,iron);
                stud(u,224,6);stud(u,268,6);
            }
            bar(x+245,211,x+284,153,10,tan,lit);
            if(k>=4){
                int u=x+297,v=y-62;
                for(int j=0;j<4;j++)bar(u,v+j*4,u+26-j*3,v+j*5-8,2,0xc47850,lit);
                r.glow(u,v,42,0xe79a54,.23f);
            }
            if(k==6)burst(293,201,0x7bc8cf,13);
            set.flakes();
            return;
        }
        r.blend(0,52,380,238,0x0b1d33,.38f);
        set.chain(567,52,11,-26);
        bar(442,63,442,333,10,mat,edge);cord(435,19,437,337,6,tan);
        glove(452,201,1,false,echo?0x726563:iron);
        for(int loop=0;loop<(k>4?2:1);loop++){
            int u=461+loop*23;C c=loop?0xee5838:0xc8382d;
            cord(u+28,161,u,232,6,c);cord(u,232,u+8,241,3,c);
        }
        cord(503,227,709,278,5,0xb12a2c);
        if(k==6)r.glow(492,190,67,0xff8748,.51f);
        set.flakes();
    }

    void draw(){
        box(0,0,ScreenW,ScreenH,voidInk);
        switch(s.item){
        case 0:pipe();break; case 1:belfry();break; case 2:sickbed();break;
        case 3:signal();break;case 4:automaton();break;case 5:lastFerry();break;
        }
        if(echo)r.blend(0,0,960,350,0x043944,.21f);
        for(int i=0;i<62;i++){
            r.blend(i,40,1,307,0x040b17,(62-i)*.011f);
            r.blend(959-i,40,1,307,0x040b17,(62-i)*.011f);
        }
        for(int i=0;i<40;i++)r.blend(0,272+i,960,1,voidInk,i*.019f);
        box(0,331,960,209,voidInk);
    }
    void overlay(){
        bool done=s.answer>=0;
        box(0,0,640,48,voidInk);ln(0,47,639,47,mat);
        txt(22,7,std::to_string(s.item+1)+"   /   "+w(a.name),Gold);
        centre(401,8,w(a.sources[echo]),key);
        uiButton(548,7,82,24,tr("Esc  案卷","Esc   FILE"),false);
        txt(22,26,w(a.search),White);
        for(int j=0;j<3;j++){
            bool active=s.cursor==j;
            int x=40+j*190;
            if(active){
                for(int d:{0,1})for(int f:{0,1}){
                    int b=x+179*d,v=52+136*f;
                    ln(b,v,b+(d?-16:16),v,key);
                    ln(b,v,b,v+(f?-13:13),key);
                    r.pixel(b+3-6*d,v+3-6*f,Gold);
                }
            }
            uiButton(x,193,180,25,std::to_string(j+1)+"     "+w(a.labels[j]),active);
        }
        box(0,218,640,142,voidInk);
        ln(0,218,639,218,mat);
        if(done){
            txt(26,229,tr("复原结果","RECONSTRUCTION"),Gold);
            if(s.returnFile)txt(488,229,tr("碎魂    +32","SHARDS     +32"),Teal);
            wrapLines(r,27,251,580,w(a.proof),White,4,14);
        }else{
            txt(25,223,tr("A D   逐格","A D   SCRUB"),Muted);
            centre(316,223,tr("上下   选物证","UP / DOWN   SUBJECT"),Muted);
            txt(468,223,std::to_string(k+1)+"  /  7    "+tr("比对进度","RECORDS"),
                (s.val[0]&s.val[1]&bell::bit(k))?Teal:Muted);
            for(int j=0;j<bell::stills;j++){
                int x=55+j*76;
                bool selected=k==j;
                for(int bank=0;bank<2;bank++){
                    C c=bank?Teal:Gold;
                    int y=237+bank*16;
                    box(x,y,72,14,bank?0x0e2531:0x211c2b);
                    bool watch=s.val[bank]&bell::bit(j);
                    bool on=selected&&int(echo)==bank;
                    box(x+2,y+2,2,10,watch?c:iron);
                    for(int p=0;p<21;p++){
                        int h=int(hash(p+j*21,s.item+bank*9+3)%5)+1;
                        box(x+7+p*3,y+7-h,2,1+h*2,on?c:watch?mix(c,ink,.52f):0x3b3a50);
                    }
                }
                if(selected){
                    for(int h:{235,268})ln(x-1,h,x+73,h,key);
                    for(int u:{x-1,x+73})ln(u,235,u,268,key);
                }
            }
            std::string note=tr("按 Q 对照同一格的两份记录。看准是哪件东西、哪一刻，再按 E。",
                "Q compares both records at this frame. Pick the object and the moment, then press E.");
            if(s.mark>0){
                if(!s.sequence)note=tr("这格还有一面没看。按 Q 对照。","Check this frame from the other source with Q.");
                if(s.sequence==1)note=tr("时刻对了。看看同一格里的另外两件东西。","Right moment. Check the other two objects in this frame.");
                if(s.sequence==2)note=tr("还没发生。按 D 往后找。","Not yet. Use D to move later.");
                if(s.sequence==3)note=tr("错过了。按 A 倒回去。","It has already happened. Use A to go back.");
            }else if(s.help)note=w(a.tip);
            wrapLines(r,30,277,578,note,s.mark>0?0xffbc82:s.help?Teal:White,2,15);
        }
        uiButton(22,315,138,32,echo?tr("Q   第一份","Q   FIRST"):tr("Q   第二份","Q   SECOND"),echo);
        uiButton(165,315,148,32,done?tr("空格  再看一次","SPACE   REPLAY"):s.paused?tr("空格  播放","SPACE   PLAY"):tr("空格  暂停","SPACE   PAUSE"),!s.paused);
        if(!done)uiButton(359,315,126,32,s.help?tr("R   收起","R   HIDE"):tr("R   提示","R   HINT"),s.help);
        uiButton(496,315,122,32,done?tr("E   收起","E   FILE"):tr("E   确认","E   CHECK"),true);
    }
};
