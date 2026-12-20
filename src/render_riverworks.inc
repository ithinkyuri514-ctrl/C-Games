// The structures on the far quay never carry the player. They have their
// own, shorter parallax, darker edges and no high-contrast walking surface.
struct Riverworks {
    using C=uint32_t;
    Renderer& r;
    const Game& g;
    const bool shade;
    int x=0,y=0;
    float t;
    C black,ink,wall,side,band,copper,brass,flame,teal,glass,vapor,iron,blue;
    Riverworks(Renderer& out,const Game& game):
        r(out),g(game),shade(g.spirit),t(g.reducedMotion?1.32f:g.time){}
    void palette(int index){
        constexpr C dyes[]={0x65575d,0x813f41,0x287185,0x69466d,0x99402a,0x70354c,0x97634c};
        C fog=shade?0x38478e:dyes[index];
        black=mix(0x0e0e20,fog,.17f);
        ink=mix(0x111328,fog,.25f);
        wall=mix(ink,fog,.31f);
        side=mix(wall,shade?0x7a9ad2:0xaf9680,.13f);
        band=mix(wall,shade?0x94d5d6:0xe1af75,.26f);
        brass=shade?0x63b7cb:0xc58a58;copper=mix(brass,wall,.54f);
        flame=shade?0x9efbf1:0xffca77;teal=shade?0x88a7ff:0x81c3ba;
        glass=shade?0x336b92:0x5a6775;
        iron=mix(ink,wall,.62f);
        vapor=mix(wall,shade?0x8995df:0xe8c3ac,.26f);
        blue=shade?0x4087b1:0x395470;
    }
    void pin(int u,int h,C c){r.pixel(u+x,y-h,c);}
    void beam(int u,int h,int a,int v,C c){r.line(u+x,y-h,a+x,y-v,c);}
    void plate(int u,int h,int w,int size,C c){r.rect(x+u,y-h-size+1,w,size,c);}
    void ball(int u,int h,int radius,C c){r.circle(x+u,y-h,radius,c);}
    void shine(int u,int h,int radius,C c,float alpha){r.glow(x+u,y-h,radius,c,alpha);}
    void rim(int a,int h,int radius,C c){
        int u=radius,v=0,err=1-radius;
        while(u>=v){
            for(int d:{-1,1})for(int q:{-1,1}){
                pin(a+d*u,h+q*v,c);pin(a+d*v,h+q*u,c);
            }
            ++v;
            if(err<0)err+=2*v+1;
            else{--u;err+=2*(v-u)+1;}
        }
    }
    void lamp(int a,int h,bool on=true,int size=3){
        ball(a,h,size+1,black);ball(a,h,size,on?brass:side);
        if(on){ball(a,h,size-1,flame);shine(a,h,17,flame,.19f);}
        else pin(a,h,wall);
    }
    void rope(int u,int h,int a,int v,int sag,C c,int knots=0){
        int step=a<u?-1:1,n=std::max(1,std::abs(a-u));
        int prev=h;
        for(int i=1;i<=n;i++){
            float z=float(i)/n;
            int p=h+int(z*(v-h)-sag*4*z*(1-z));
            int px=u+step*i;
            beam(px-step,prev,px,p,c);
            if(knots&&i%knots==0)plate(px-1,p-2,2,4,band);
            prev=p;
        }
    }
    void girder(int a,int h,int u,int v,int w){
        for(int j=-w;j<=w;j++){
            if(std::abs(a-u)>std::abs(v-h))beam(a,h+j,u,v+j,j==w?band:j==-w?black:iron);
            else beam(a+j,h,u+j,v,j==-w?band:j==w?black:iron);
        }
        ball(a,h,w+2,ink);ball(a,h,w,side);pin(a,h,brass);
    }
    void arch(int a,int h,int w,int high,C c){
        for(int j=-w;j<=w;j++){
            float width=std::abs(j)/float(w);
            int cap=int(w*1.58f*std::sqrt(1-width));
            plate(a+j,h,1,cap+high,c);
        }
    }
    void slit(int a,int h,int w,int high,bool on){
        arch(a,h-1,w+2,high,side);arch(a,h,w+1,high,black);
        arch(a,h,w,high,on?copper:iron);
        if(on){
            arch(a,h+1,std::max(1,w-1),high-1,brass);
            plate(a-1,h+2,2,high-1,flame);shine(a,h+high/2,15,flame,.13f);
        }
        if(w>2){plate(a,h,1,high+w,wall);plate(a-w,h+high*2/3,w*2+1,1,wall);}
    }
    void masonry(int a,int base,int w,int high,int seed){
        plate(a,base,w,high,wall);plate(a,base,3,high,side);
        plate(a+w*2/3,base,w/3,high,iron);plate(a+w-2,base,2,high,ink);
        for(int j=7;j<high-5;j+=7){
            int u=a+int(hash(seed,j)%(w-9));
            plate(u,base+j,7,1,(j&1)?ink:side);
            pin(u+6,base+j-1,side);
            if(!(j%35)){plate(a,base+j,w,2,ink);plate(a-1,base+j+2,w+2,1,side);}
        }
        plate(a-2,base+high-2,w+4,3,ink);plate(a-2,base+high,w+4,1,band);
    }
    void cog(int a,int h,int radius,int spokes,float turn,bool lit=false){
        for(int i=0;i<spokes*3;i++){
            float q=turn+6.2831853f*i/(spokes*3);
            int u=int(radius*std::cos(q)),v=int(radius*std::sin(q));
            if(i%3==0){
                girder(a+u,h+v,a,h,radius>45?2:1);
                if(lit)beam(a+u,h+v,a+u/2,h+v/2,brass);
            }
            plate(a+u-2,h+v-2,5,5,side);
        }
        for(int i=0;i<6;i++)rim(a,h,radius-i,i==2?band:i==5?copper:i==0?black:wall);
        ball(a,h,10,ink);ball(a,h,8,side);ball(a,h,6,wall);
        rim(a,h,5,copper);lamp(a,h,lit,2);
    }
    void pennant(int a,int h,int w,bool split=false){
        plate(a,h-w,2,w+5,black);
        ball(a,h+6,2,brass);
        for(int j=0;j<w;j++){
            int z=h+int(std::sin(t*2+j*.19f)*std::min(j/5,4))-(j*5/w);
            int k=std::max(1,w*2/5-j/5);
            if(split&&j>w*2/3)k=std::max(1,k-2*(j%3));
            plate(a-j,z-k,1,k,mix(shade?0x395795:0x792f3b,band,.2f+.18f*std::sin(t*2+j*.19f)));
            pin(a-j,z-1,j%3?copper:side);
        }
    }
    void vaporTrail(int a,int h,int n){
        for(int j=0;j<12;j++){
            float age=std::fmod(t*10+j*4+n*11,48.f);
            int u=a+int(age*.55f+std::sin(j*1.7f+t*.6f)*age*.12f);
            int width=int(age*.16f)+2;
            r.blend(u+x-width,y-(h+int(age))-2,2*width,5,vapor,.18f*(1-age/48.f));
        }
    }
    void ropeway(){
        // The north incline. The lit panes count the workers brought up,
        // while the empty basket retraces the dropped load in the Veil.
        const int rescued=cage::delivered(g);
        auto mast=[&](int a,int base,int z){
            for(int d:{-1,1}){
                girder(a+28*d,base,a+8*d,z,3);
                girder(a+12*d,base,a+8*d,z-12,1);
                girder(a+d*23,z-17,a+10*d,z+9,2);
            }
            for(int i=0;i<7;i++){
                int v=base+(z-base)*i/7,p=base+(z-base)*(i+1)/7;
                int w=26-3*i;
                girder(a-w,v,a+w-3,p,1);girder(a+w,v,a-w+3,p,1);
                plate(a-w,v,w*2,2,ink);
            }
            plate(a-29,z-19,58,5,black);plate(a-26,z-15,52,2,side);
            cog(a,z+1,15,6,shade?-t*.23f:t*.13f,shade);
        };
        mast(120,57,179);
        mast(-42,31,263);
        pennant(-42,319,28);
        for(int d:{-1,1}){
            rope(-278,168+d*7,-42,266+d*7,14,black,29);
            rope(-42,266+d*7,120,179+d*7,5,ink,23);
            rope(120,179+d*7,251,198+d*7,19,black);
        }
        int u=shade?-3+int(29*std::sin(t*.35f)):rescueCab(rescued);
        int h=266-(u+42)*87/162-11;
        for(int d:{-1,1}){
            beam(u+d*15,h-22,u,h,side);ball(u+d*3,h,4,ink);pin(u+d*3,h,copper);
            beam(u+d*17,h-21,u+d*15,h-43,ink);
        }
        plate(u-18,h-25,37,4,ink);plate(u-15,h-49,31,11,iron);
        for(int i=-13;i<16;i+=5)plate(u+i,h-46,2,22,band);
        plate(u-17,h-42,35,3,black);plate(u-15,h-41,32,1,copper);
        lamp(u,h-29,!shade,2);
        if(shade){
            for(int i=0;i<4;i++){
                int v=int(std::fmod(t*23+i*26,104.f)),p=u+v/6;
                plate(p-5,h-v-55,10,6,blue);
                beam(p-3,h-v-51,p+3,h-v-54,teal);
                pin(p,h-v-55,flame);
            }
        }
        // Six wind shields set into the old rescue shed.
        masonry(-84,10,85,162,43);
        for(int j=0;j<21;j++){
            int w=49-2*j;
            plate(-42-w,172+j,2*w,1,j%5?ink:side);
        }
        plate(-52,193,21,3,band);
        for(int j=0;j<6;j++)slit(j*12-72,139,3,15,!shade&&j<rescued);
        arch(-42,10,28,69,ink);
        rope(-42,122,-168,93,16,ink,14);
    }
    int rescueCab(int n)const{return n==6?-10:52-n*10;}
    void cutRope(){
        bool still=g.save.bosses[0],balanced=g.save.bell.fixed(bell::Winch);
        // The high warning bell has a clapper. The neighbouring low one
        // has only an iron lug and the frayed end of its rope.
        auto bell=[&](int a,int v,int w,bool low){
            int sway=low||still?0:int(5*std::sin(t*1.75f));
            for(int d:{-1,1}){
                beam(a+5*d,v+w*2-9,a+7*d,v+w*2+21,ink);
                plate(a+d*w-3,v-126,7,2*w+149,ink);
                plate(a+d*w-2,v-119,2,2*w+140,band);
            }
            plate(a-w-7,v+w*2+19,w*2+15,7,ink);plate(a-w-3,v+w*2+24,w*2+6,2,copper);
            for(int j=0;j<w*2;j++){
                float z=float(j)/(w*2);
                int u=a+int(sway*(1-z)),p=int((w-4)*(1-.49f*std::sin(z*1.65f)));
                if(z>.83f)p-=int((z-.83f)*w*1.9f);
                plate(u-p,v+j,2*p+1,1,iron);
                plate(u-p+2,v+j,std::max(1,p/4),1,copper);
                pin(u-p+1,v+j,band);
                if(j==8||j==12||j==w*2-8)plate(u-p-1,v+j,2*p+3,1,band);
            }
            plate(a+sway-w,v,w*2,6,ink);plate(a+sway-w-1,v+3,w*2+2,2,brass);
            rim(a+sway,v+w,5,band);pin(a+sway,v+w,copper);
            if(!low||shade){
                plate(a+sway-1,v-9,3,10,low?blue:iron);
                ball(a+sway,v-11,5,low?teal:band);
                if(low)shine(a+sway,v-11,34,teal,.36f);
            }else{
                for(int i=0;i<5;i++)beam(a,v-2,a+i-2,v-9-int(hash(i,19)%5),i%2?copper:side);
            }
        };
        masonry(-82,12,160,123,78);
        for(int i=0;i<4;i++)arch(-60+39*i,8,15,72,ink);
        for(int d:{-1,1}){
            masonry(d*71-10,106,21,166,120+d);
            girder(d*72,231,0,291,3);girder(d*72,249,0,309,3);
            rope(72*d,263,175*d,97,22,black,14);
            if(d<0||!shade)pennant(71*d,306,23,true);
            for(int i=0;i<3;i++)slit(71*d,149+i*37,2,14,!still&&i==1);
        }
        bell(-34,186,18,false);bell(24,166,29,true);
        cog(-2,283,20,6,balanced?t*.24f:0,balanced);
        for(int d:{-1,1}){
            int v=balanced?205:d>0?136:238;
            int a=-2+d*20;
            plate(a,v,1,280-v,side);
            plate(a-5,v-8,11,20,ink);plate(a-4,v-7,7,18,wall);
            plate(a-4,v+6,9,2,balanced?brass:band);
        }
        if(shade){
            for(int j=0;j<3;j++){
                int radius=int(std::fmod(t*15+24*j,72.f))+31;
                for(int d:{-1,1})for(int q=-10;q<=10;q++)
                    pin(24+d*(radius-q*q/7),155+q*3,mix(wall,blue,1-radius/142.f));
            }
        }else{
            girder(22,130,57,105,4);
            ball(21,128,8,iron);rim(21,128,7,band);
        }
    }
    void relief(){
        // An upper sluice with a real lintel, vertical rack and masonry
        // all the way down to the water. The temporary hospital fills the
        // dry arches of the nearer aqueduct, above the tide line.
        bool drained=g.save.bell.fixed(bell::Drain),safe=west::has(g,west::Safe);
        int gate=shade?244:drained?173:137;
        for(int d:{-1,1}){
            int u=83*d;
            masonry(u-20,13,41,210,7+d);
            for(int i=0;i<5;i++)slit(u,66+i*32,5,12,!shade&&!safe);
            for(int j=0;j<31;j++){
                int w=int(std::sqrt(float(31*31-j*j)));
                plate(u-w,226+j,w*2,1,glass);
                plate(u-w,226+j,w,1,blue);pin(u-w,226+j,teal);
            }
            plate(u-3,252,7,18,side);lamp(u,272,safe,3);
            girder(u,236,u/3,270,3);
            girder(u,243,u/4,288,2);
            rope(u,236,u*3,174,35,black,23);
        }
        for(int i=0;i<4;i++){
            girder(-72,182+18*i,72,182+18*i,2);
            for(int j=0;j<5;j++)girder(-71+29*j,182+18*i,-42+29*j,199+18*i,1);
        }
        // It is a shutter. No unsupported horizontal pools.
        for(int i=0;i<9;i++){
            int u=i*13-56;
            int h=gate+int(6*std::sin(i*.81f));
            plate(u,h-70,11,69,iron);
            plate(u+1,h-70,1,69,band);
            for(int j=0;j<6;j++)plate(u+3,h-j*12-4,6,2,wall);
            if(!shade&&i%3==0)for(int j=0;j<4;j++){
                int a=u+j*2,v=h-65;
                if(v>25){
                    plate(a,25,2,v-25,j%2?blue:glass);
                    plate(a,v-int(std::fmod(57*t+i*3+j*17,float(v-25))),1,6,teal);
                }
            }
        }
        masonry(-83,20,167,83,23);
        for(int i=-2;i<=2;i++){
            int a=i*32;
            arch(a,19,13,44,band);arch(a,19,11,43,ink);
            if(!shade){
                plate(a-9,29,18,25,wall);
                slit(a-5,35,2,12,!safe);slit(a+5,35,2,12,!safe);
                plate(a-10,53,20,3,copper);
            }
        }
        for(int d:{-1,1}){
            girder(d*15,gate+12,d*15,274,2);
            for(int i=gate+16;i<271;i+=10)pin(d*15+1,i,brass);
        }
        girder(-30,275,30,275,3);
        cog(0,274,32,8,shade?-t*.11f:drained?t*.12f:0,drained);
        plate(-63,gate-4,127,8,wall);plate(-64,gate,129,2,brass);
        for(int j=0;j<12;j++)lamp(-55+10*j,110,shade||!safe,2);
    }
    void windChest(){
        // Three voices, one common resonator. In the echo two of the
        // regular pipes go dark and the hidden bypass draws a third pulse.
        bool separated=g.save.bell.fixed(bell::Choir);
        bool silent=g.save.bosses[1];
        int alt=shade?1:0;
        float beat=t*1.8f;
        masonry(-80,10,160,89,12);
        for(int j=-2;j<=2;j++)arch(j*32,10,12,52,ink);
        for(int d:{-1,1}){
            girder(d*85,39,d*20,244,4);
            girder(d*93,65,0,271,3);
            girder(d*68,171,0,299,1);
            masonry(d*81-11,80,22,129,13+d);
            slit(d*81,160,3,26,!silent);
        }
        for(int i=-6;i<=6;i++){
            bool bypass=i==0;
            int u=12*i;
            int h=243-int(std::abs(i)*19)+int(hash(i,11)%15);
            if(bypass)h=shade?314:166;
            bool sing=(!silent||shade)&&(bypass?shade:!separated||std::abs(i)%2==1);
            float echo=sing?std::max(0.f,std::cos(beat-i*.58f)):0;
            plate(u-6,76,12,h-76,black);
            plate(u-5,80,9,h-80,iron);plate(u-4,81,4,h-81,side);plate(u-2,81,1,h-81,band);
            for(int j=0;j<3;j++){
                int v=h-j*9;
                plate(u-6,v-3,13,4,wall);plate(u-5,v,11,1,j==0?brass:band);
            }
            plate(u-3,h-19,7,7,mix(black,flame,echo));
            if(echo>.3f){
                shine(u,h-16,22,flame,.27f*echo);
                for(int j=0;j<4;j++)pin(u+j%3-1,h+2+int(std::fmod(t*25+8*j+17*i+123,37.f)),brass);
            }
            if(bypass&&shade)lamp(0,h+9,true);
        }
        for(int d:{-1,1}){
            for(int j=0;j<3;j++)rope(d*(76-j*20),92,0,165+j*18,27+j*3,j==alt?copper:ink,10);
            girder(0,145,d*62,94,2);
        }
        ball(0,119,49,ink);rim(0,119,48,copper);rim(0,119,44,band);
        for(int i=0;i<12;i++){
            float a=.523599f*i;
            int u=int(std::sin(a)*27),v=119+int(std::cos(a)*27);
            ball(u,v,10,black);rim(u,v,10,side);
            ball(u,v,6,silent&&!shade?iron:i%3==alt?glass:wall);
            if(i%3==alt)lamp(u,v,!silent||shade,2);
        }
        rim(0,119,15,copper);lamp(0,119,shade,6);
        if(shade){
            for(int j=0;j<3;j++){
                float z=std::fmod(t*.27f+j/3.f,1.f);
                rim(0,119,37+int(z*42),mix(teal,wall,.35f+.65f*z));
            }
        }
    }
    void foundry(){
        bool warm=g.save.bell.fixed(bell::Boiler)||(g.save.endingOutcome==4);
        float turn=shade?-t*.26f:warm?t*.32f:.58f;
        for(int d:{-1,1}){
            int u=d*91;
            int h=d<0?234:289;
            if(shade)h-=d*20;
            for(int i=0;i<h;i++){
                int w=17-i/40;
                plate(u-w,i,2*w,1,iron);plate(u-w+1,i,w,1,i%5?wall:side);
                if(i%40==0)plate(u-w-2,i,2*w+4,3,black);
            }
            plate(u-17,h-8,34,9,black);plate(u-18,h,36,2,band);
            plate(u-14,h+4,28,2,copper);
            vaporTrail(u,h+4,3+d);
            if(!shade&&warm)shine(u,h+4,39,0xff682e,.44f);
            girder(u,h-52,0,127,4);
            rope(u,h-28,0,201,47,ink,15);
            rope(u,h-28,d*179,h-70,35,ink,11);
            masonry(u-19,0,38,78,21+d);
            for(int j=-1;j<=1;j++)slit(u+j*10,36,2,25,warm);
        }
        girder(-77,57,67,186,5);
        girder(77,57,-67,186,5);
        plate(-84,189,167,8,iron);
        for(int i=0;i<9;i++)plate(i*18-73,190,12,1,copper);
        for(int d:{-1,1}){
            girder(d*42,118,d*42,235,4);
            girder(0,209,d*41,239,2);
            girder(d*51,201,d*37,260,2);
            plate(d*42-8,223,17,25,black);
            for(int j=0;j<5;j++)plate(d*42-6,223+j*5,13,2,band);
        }
        girder(-61,239,61,239,4);
        int h=222+int(std::sin(turn)*21);
        plate(-9,164,18,h-163,wall);plate(-6,164,3,h-164,band);
        plate(-19,h-6,38,13,ink);plate(-17,h+3,34,3,copper);
        plate(-22,h+12,44,15,iron);plate(-21,h+12,41,3,band);
        vaporTrail(1,h+26,1);
        cog(0,122,72,12,turn,warm||shade);
        for(int d:{-1,1}){
            int u=int(48*std::cos(turn))*d,v=122+int(48*std::sin(turn))*d;
            girder(u,v,0,h,4);
            lamp(u,v,warm||shade);
        }
        if(shade){
            cog(66,176,22,6,-3*turn,true);
            for(int j=0;j<3;j++)rope(-62,126,58,143,78+j*4,blue,13);
        }else{
            girder(-81,69,-38,93,3);
            cog(-68,76,15,6,.81f,false);
        }
    }
    void crown(){
        const bool off=g.save.bosses[2];
        const bool ready=g.save.bell.fixed(bell::Cam);
        const float a=off?0:t*(shade?-.15f:.115f);
        for(int d:{-1,1}){
            int u=84*d;
            masonry(u-15,0,31,224,18+d);
            for(int j=0;j<74;j++){
                int w=18-j*17/74;
                plate(u-w,226+j,w*2,1,iron);
                pin(u-w,226+j,side);pin(u-w/2,226+j,band);
            }
            pennant(u,325,23,off);
            for(int j=0;j<5;j++)slit(u,76+j*30,3,14,!off);
            rope(u,234,0,273,57,black,14);
            rope(u,231,0,248,63,side,11);
            girder(u,116,0,196,7);
            girder(u,120,153*d,51,4);
        }
        masonry(-70,2,140,129,4);masonry(-52,88,104,92,8);
        for(int j=-3;j<=3;j++){
            int u=j*18;
            int h=150-7*std::abs(j);
            arch(u,20,7,h,ink);slit(u,49,4,64,!off&&std::abs(j)%2==0);
        }
        constexpr int z=213;
        int lift=!shade&&off?-43:0;
        ball(0,z,58,ink);rim(0,z,57,band);rim(0,z,53,copper);
        cog(0,z,48,9,a,!off);
        for(int j=0;j<3;j++){
            int u=int(31*std::cos(a+j*2.0944f)),h=z+int(31*std::sin(a+j*2.0944f));
            cog(u,h,14,4,-a*2,!off&&(j||!ready));
        }
        int center=z+lift;
        // The disconnected drive has fallen on the seat. The copy wheel
        // continues the previous movement in the other layer.
        if(shade){
            for(int j=0;j<12;j++){
                float theta=j*.523599f+a*.25f;
                int u=int(std::cos(theta)*67),v=int(std::sin(theta)*67);
                beam(u,z+v,u+v/10,z+v-u/10,blue);
                lamp(u,z+v,!off,2);
            }
        }
        for(int j=-2;j<=2;j++){
            int u=j*22,h=center+93-12*std::abs(j),p=j*15;
            girder(p,center+25,u,h,4);
            beam(p-1,center+25,u-1,h,brass);
            for(int d:{-1,1}){
                girder(p,center+26,u+9*d,h-28,2);
                beam(u,h+8,u+d*6,h,copper);beam(u+d*6,h,u,h-7,copper);
            }
            lamp(u,h,!off&&(!ready||j!=0));
        }
        girder(-40,center+33,40,center+33,4);
        for(int j=-2;j<=2;j++)plate(j*14-2,center+31,5,5,brass);
    }
    void beacon(){
        int count=std::min(6,(west::has(g,west::Safe)?2:0)+cage::delivered(g)/2+(g.save.city.outcome?1:0));
        auto light=[&](int u,int v){
            for(int j=0;j<v;j++){
                int w=35-j*18/v;
                plate(u-w,j,2*w,1,iron);plate(u-w,j,w/2,1,side);
                if(j%47==0)plate(u-w-1,j,w*2+2,3,band);
            }
            for(int j=0;j<3;j++)slit(u,51+54*j,4,26,!shade);
            plate(u-31,v,62,7,ink);plate(u-29,v+5,58,2,copper);
            for(int d:{-1,1})plate(u+d*20-2,v+6,5,36,iron);
            for(int j=0;j<24;j++){int w=29-j;plate(u-w,v+42+j,2*w,1,j%6?iron:side);}
            pennant(u,v+92,30,true);
            if(!shade){
                int s=int(190*std::sin(t*.64f));
                if(std::abs(s)>1)for(int i=0;i<std::abs(s);i+=2){
                    int w=5+i/12;
                    r.blend(x+u+(s>0?i:-i),y-(v+22+i/10)-w,2,w*2,flame,.105f*(1-i/float(std::abs(s))));
                }
                lamp(u,v+23,true,10);shine(u,v+24,53,flame,.36f);
            }else{
                ball(u,v+23,9,black);rim(u,v+23,10,blue);
                for(int i=0;i<8;i++)pin(u-4+i,v+13+int(26*std::sin(t*.6f+i*1.4f)),teal);
            }
        };
        light(55,208);
        for(int j=0;j<3;j++){
            int u=-108+j*51,v=j==1?180:124+j*17;
            girder(u,23,u,v,2);
            girder(u-20,v*3/4,u+26,v-19,1);
            rope(u,v-1,u-57,12,4,black);rope(u,v-14,u+49,10,5,ink);
            pennant(u,v+22,23);
            if(!shade){
                for(int i=0;i<65;i++){
                    int a=u+int(6*std::sin(t*.55f+.045f*i+j));
                    int w=20+int(std::sin(i*.048f)*6);
                    int h=v-34-i;
                    for(int d=-w;d<w;d++)pin(a+d,h+d/3,d%9?side:band);
                }
                plate(u,26,2,v-27,black);
            }
            lamp(u-9,92,j*2<count&&!shade);lamp(u+14,92,j*2+1<count&&!shade);
        }
    }
    void draw(){
        if(g.roomId!=0||g.rooms.empty()||g.room().districts.size()!=7||g.cameraY>503)return;
        constexpr int banks[]={364,2082,3318,4684,5841,6702,8007};

        for(int i=0;i<7;i++){
            x=ScreenW/2+int((banks[i]-int(g.cameraX)-ScreenW/2)*.91f);
            if(x<-286||x>ScreenW+286)continue;
            y=433-(i==4?28:0)-int(g.cameraY*.91f);
            palette(i);
            switch(i){
                case 0:ropeway();break;
                case 1:cutRope();break;
                case 2:relief();break;
                case 3:windChest();break;
                case 4:foundry();break;
                case 5:crown();break;
                case 6:beacon();break;
            }
        }
    }
};
