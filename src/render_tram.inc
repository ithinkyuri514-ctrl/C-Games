// The post marks and the ticket punch reappear at different scales in the
// street, the glass plates, the departure board and the player's album.
void ticketStamp(Renderer& r,int x,int y,int id,bool clear,int s=1){
    auto col=tram::at(id).ticket.color;
    uint32_t light=clear?mix(col,0xffdfb0,.36f):0x546166;
    uint32_t shadow=clear?mix(col,0x241932,.54f):0x2a3742;
    auto patch=[&](int i,int v,int w,int h,uint32_t ink){r.rect(x+i*s,y+v*s,w*s,h*s,ink);};
    for(int j=-7;j<=7;j++){
        int gap=std::abs(j)>5?std::abs(j)-5:std::max(0,2-std::abs(j));
        patch(-12+gap,j,25-gap*2,1,shadow);
        patch(-11+gap,j,23-gap*2,1,light);
    }
    for(int d:{-1,1})patch(-10,5*d,21,1,shadow);
    for(int i=-6;i<7;i+=2)patch(5,i,1,1,shadow);
    for(int i=0;i<3;i++)if((id+1)&(1<<i))patch(8,i*3-4,2,2,Ink);
    patch(-8,-4,10,9,shadow);sigil(r,x-3*s,y,id,light,4*s);
}
// Hazel's cap, old station coat, scarf, greying braid and brass punch.
void conductor(Renderer& r,int x,int y,int s,int f,bool ghost,float t){
    Figure a{r,x,y,s,f};
    uint32_t wool=ghost?0x2a4e69:0x313449,lapel=ghost?0x5d99a9:0x535473;
    uint32_t brass=ghost?0x9ff6df:Gold,skin=ghost?0xb5d9de:0xedb383;
    uint32_t hair=ghost?0x84a9c0:0x887382,red=ghost?0x427a93:0xb44243;
    for(int d:{1,-1}){
        a.patch(d*3-2,0,4,9,Ink);a.patch(d*3-1,1,3,6,wool);
        a.patch(d*3-2,0,6,2,0x2f2229);a.patch(d*3-2,2,4,1,brass);
    }
    for(int j=0;j<16;j++){
        int w=j<7?8-j/3:6;
        a.patch(-w,5+j,w*2,1,Ink);a.patch(-w+1,5+j,w*2-2,1,wool);
        a.pin(-w+1,5+j,lapel);a.pin(2,5+j,lapel);if(j%3==0)a.pin(1,5+j,brass);
        if(j==1)a.patch(-w+1,5+j,w*2-2,1,brass);
    }
    for(int i=0;i<5;i++){
        int d=int(std::sin(t*3+i*.4f));
        a.bead(-6-i/3+d,23-i*3,2,2,Ink);a.bead(-6-i/3+d,24-i*3,1,2,hair);
        a.pin(-6-i/3+d,25-i*3,White);
    }
    a.thread(-5,18,5,10,0x905042);a.patch(1,8,7,6,Ink);
    a.patch(2,9,5,4,0x774335);a.patch(2,12,5,1,brass);a.pin(4,11,Gold);
    a.bead(0,25,7,7,Ink);a.bead(0,25,6,6,hair);a.bead(2,24,4,5,skin);
    a.bead(-2,26,2,2,hair);
    a.patch(0,24,2,2,Ink);a.patch(5,24,1,2,Ink);a.pin(0,25,White);
    a.thread(2,21,4,21,0x875049);a.patch(-1,22,2,1,0xd47366);
    a.patch(-7,29,15,5,Ink);a.patch(-7,31,14,3,wool);a.patch(-5,34,10,1,lapel);
    a.patch(-6,30,13,1,brass);a.patch(-2,28,12,2,Ink);a.patch(-2,29,11,1,lapel);
    a.jewel(2,32,brass);a.patch(-5,18,11,3,red);a.patch(-3,19,8,1,mix(red,brass,.4f));
    for(int i=0;i<12;i++)a.patch(-5-i,17+i/6+int(1.6f*std::sin(t*3+i*.5f)),1,3,i%4?red:brass);
    a.patch(-6,13,4,6,wool);a.patch(-5,12,3,2,skin);
    a.patch(5,15,5,3,lapel);a.patch(7,17,4,2,skin);
    a.patch(9,18,4,5,brass);a.pin(10,21,Ink);a.pin(12,19,Ink);
}
struct TramArt:JournalArt {
    const tram::Visit& ride;
    const tram::Album& album;
    TramArt(Renderer& rr,const Game& gg):JournalArt(rr,gg),ride(gg.tramRide),album(gg.save.album){}
    void arch(int x,int y,int w,int h,C c){
        for(int i=-h;i<=h;i++){
            int d=int(w*std::sqrt(std::max(0.f,1.f-i*i/float(h*h+1))));
            box(x-d,y+i,d*2+1,1,c);
        }
    }
    void cog(int x,int y,int radius,C c,float angle=0){
        int n=radius*7;
        for(int i=0;i<n;i++){
            float a=i*6.283185f/n+angle;
            int w=radius+((i*16/n)%2);
            r.pixel(x+int(std::cos(a)*w),y+int(std::sin(a)*w),c);
        }
        for(int i=0;i<6;i++){
            float a=i*1.047198f+angle;
            ln(x,y,x+int(radius*std::cos(a)),y+int(radius*std::sin(a)),c);
        }
        r.circle(x,y,2,Ink);gem(x,y,1,c);
    }
    void station(int x,int y,int id){
        bool built=tram::lit(album,id),pale=g.spirit;
        C metal=pale?0x729aa0:0xbe8650;
        C light=(built||pale)?(pale?Teal:tram::at(id).ticket.color):0xffce8a;
        C dark=pale?0x242241:0x36202a;
        // Counter, timber braces, overhead sign, missing brickwork.
        for(int i:{-1,1}){
            int a=x+i*34;
            box(a-3,y-57,6,56,Ink);box(a-2,y-55,4,54,dark);
            box(a+1,y-52,1,50,metal);
            ln(a,y-34,x+18*i,y-52,metal);ln(a,y-37,x+19*i,y-53,dark);
            box(a-4,y-6,9,6,dark);box(a-4,y-6,9,1,metal);
            if(built||pale){
                box(a-3,y-35,7,13,Ink);box(a-2,y-33,5,9,light);box(a,y-34,1,11,metal);
                r.glow(a,y-27,23,light,.31f);
            }
        }
        box(x-38,y-56,77,4,Ink);box(x-39,y-56,79,1,metal);
        if(built||pale){
            for(int i=-37;i<38;i++){
                int j=(i+37)%8,d=std::abs(j-4),len=7+(4-d)/2;
                int h=y-61+int(5*std::abs(i)/37.f);
                C c=pale?((i+37)%16<8?0x4c7095:0x86cdbf):((i+37)%16<8?0x953743:0xe1a46b);
                box(x+i,h,1,len,c);r.pixel(x+i,h+len,Gold);
            }
            if(!pale)conductor(r,x+8,y,1,g.player.x<int(g.cameraX)+x?-1:1,false,g.time);
            else{
                // A forgotten ticket passes through a clockwork punch.
                box(x+2,y-25,14,22,0x2e3d5b);box(x+3,y-26,12,2,metal);
                cog(x+9,y-18,5,metal,g.time);
                box(x+4,y-9,10,3,Ink);int k=2+int(3+2*std::sin(g.time*2));
                box(x+6,y-8,6,k,0xcfb988);box(x+7,y-6,4,1,0x9f4551);
            }
        }else{
            for(int j=0;j<6;j++){
                int v=y-49+j*5;
                ln(x-29,v,x-10,v+6,0x513a32);ln(x+10,v+8,x+26,v,0x774d3c);
            }
            box(x-22,y-37,22,17,0x734235);box(x-20,y-35,18,13,0xc7a376);
            box(x-19,y-34,16,11,0x463249);gem(x-11,y-30,3,light);
            r.glow(x-11,y-31,23,light,.32f);
            if(int(g.time*2)%3)gem(x-19,y-36,2,White);
        }
        box(x-29,y-16,58,16,Ink);box(x-27,y-14,54,13,dark);
        for(int i=0;i<7;i++){
            int a=x-25+i*8;box(a,y-13,6,11,0x503335);
            ln(a+1,y-12,a+1,y-4,0x8c5638);r.pixel(a+3,y-10,Gold);
        }
        box(x-31,y-17,63,3,metal);box(x-30,y-16,61,1,dark);
        cog(x-20,y-18,8,metal,built?g.time:0);
        if(built)box(x+14,y-23,13,6,0xcf9557);
        r.circle(x,y-56,11,Ink);r.circle(x,y-56,10,metal);r.circle(x,y-56,9,dark);
        if(built){
            ln(x,y-56,x+int(7*std::sin(g.time)),y-56-int(7*std::cos(g.time)),light);
            ln(x,y-56,x-3,y-61,light);gem(x,y-56,1,White);
        }else{sigil(r,x,y-56,id,light,7);gem(x,y-56,2,White);}
        r.glow(x,y-56,27,light,.17f);
        if(!built||pale){
            int v=y-76+int(2*std::sin(g.time*2.8f+id));
            ticketStamp(r,x,v,id,true);
            r.glow(x,v,24,light,.19f);
        }
    }
    void carriage(int x,int y,int id,bool shadow,bool crowded){
        // A suspended wooden coach with a curved steel chassis, clerestory
        // and stained-glass wheel housings. x,y is the bottom-centre.
        C trim=shadow?0x6ba8b2:0xc58650,wood=shadow?0x3b3f68:0x772b37;
        C light=shadow?0x9afade:tram::at(id).ticket.color;
        for(int d:{-1,1}){
            int a=x+43*d;
            ln(a,y-72,a+d*10,y-88,trim);ln(a+1,y-72,a+1+d*10,y-88,Ink);
            cog(a+d*10,y-89,5,trim,shadow?0:g.time*2);
            box(a-8,y-11,16,6,Ink);r.circle(a,y-10,9,Ink);cog(a,y-10,7,trim,g.time*2);
        }
        for(int i=-79;i<=79;i++){
            int h=i*i/870;
            box(x+i,y-66+h,1,54-h*2,Ink);
            box(x+i,y-63+h,1,48-h*2,wood);
            if(i%5==0)box(x+i,y-59+h,1,40-h*2,mix(wood,Ink,.29f));
            r.pixel(x+i,y-15-h,trim);r.pixel(x+i,y-17-h,trim);
            box(x+i,y-73+h,1,8,0x1b1e30);r.pixel(x+i,y-74+h,trim);
            r.pixel(x+i,y-67+h,trim);if(i%4==0)box(x+i,y-71+h,1,3,0x505262);
        }
        box(x-46,y-79,92,7,Ink);box(x-48,y-80,96,2,trim);
        for(int j=-4;j<=4;j++)box(x+j*10-3,y-77,7,4,mix(light,Ink,.3f));
        for(int j=-3;j<=3;j++){
            int a=x+j*21;
            arch(a,y-49,9,9,Ink);box(a-9,y-50,19,21,Ink);
            arch(a,y-49,7,7,light);
            for(int k=0;k<18;k++)box(a-7,y-49+k,15,1,mix(light,0x4c243a,k*.034f));
            if(crowded||j%3==0){
                int v=y-43+int(hash(j,id)%5);
                r.circle(a-2,v,4,0x312539);arch(a,v+9,6,6,0x312539);
                box(a-6,v+1,10,1,trim);r.pixel(a+1,v,Gold);
            }
            box(a-8,y-49,17,2,trim);box(a-8,y-32,17,2,trim);
            box(a,y-56,1,7,wood);
            if(j%2==0)r.glow(a,y-44,16,light,.23f);
        }
        ln(x-74,y-28,x+74,y-28,trim);ln(x-67,y-26,x+67,y-26,Ink);
        for(int d:{-1,1}){
            box(x+d*77-3,y-36,7,12,Ink);box(x+d*77-2,y-35,5,8,Gold);
            r.glow(x+d*77,y-31,28,light,.41f);
            gem(x+d*33,y-22,2,trim);ln(x+d*37,y-22,x+d*58,y-22,trim);
        }
        r.circle(x,y-22,7,Ink);r.circle(x,y-22,6,trim);sigil(r,x,y-22,id,Ink,5);
    }
    void lineService(){
        if(g.roomId!=0||g.cameraY>170||tram::restored(album)<2)return;
        int first=0,last=tram::stops-1;
        while(!tram::lit(album,first))first++;
        while(!tram::lit(album,last))last--;
        int start=tram::at(first).col*16+8,finish=tram::at(last).col*16+8;
        int cx=int(g.cameraX),cy=int(g.cameraY);
        int left=std::max(start,cx),right=std::min(finish,cx+r.width);
        if(left>=right)return;
        C rail=g.spirit?0x6495af:0x68505a;
        auto cable=[&](int x){
            float a=(x-start)*3.14159f/(finish-start);
            return 35-cy+int(std::sin(a)*32+std::sin(x*.004f)*8);
        };
        for(int x=left;x<=right;x++){
            int y=cable(x);
            r.pixel(x-cx,y,0x131627);r.pixel(x-cx,y-1,rail);
            r.pixel(x-cx,y-5,mix(rail,Ink,.4f));
            if(!(x%86)){
                ln(x-cx,y-7,x-cx,y+7,rail);gem(x-cx,y+8,2,Gold);
            }
        }
        for(int i=first;i<=last;i++)if(tram::lit(album,i)){
            int a=tram::at(i).col*16+8,v=cable(a),h=tram::at(i).row*16-cy;
            if(a<cx-62||a>cx+r.width+62)continue;
            box(a-4-cx,v-12,9,h-v,Ink);box(a-2-cx,v-11,5,h-v,0x382e3a);
            box(a+1-cx,v-10,1,h-v,rail);
            ln(a-28-cx,v-2,a-cx,v+24,rail);ln(a+28-cx,v-2,a-cx,v+24,rail);
            cog(a-cx,v-2,11,rail,g.time);gem(a-cx,v-15,3,Gold);
            r.glow(a-cx,v-15,18,Gold,.24f);
        }
        float phase=g.reducedMotion?.3f:std::fmod(g.time*145.f/(finish-start),2.f);
        int x=start+int((1.f-std::abs(1.f-phase))*(finish-start));
        if(x>=left-90&&x<right+90){
            carriage(x-cx,cable(x)+89,first,g.spirit,album.ending==1||(album.ending==2&&g.spirit));
            for(int u=0;u<16;u++){
                int b=x+(phase<1?-1:1)*(77+u*4);
                r.pixel(b-cx,cable(x)+73-int(hash(u,int(g.time*5))%17),u%2?Gold:rail);
            }
        }
    }
    void glass(int x,int y,int w,int h,C tint){
        arch(x,y+h/6,w/2,h/3,0x151625);
        box(x-w/2,y+h/6,w,h-h/6,0x151625);
        for(int i=-w/2+4;i<w/2-3;i++){
            float f=float(i*2)/w;
            int j=y+h/6-int(std::sqrt(1.f-f*f)*(h/3-4));
            C c=mix(tint,0x28223c,.24f+.12f*std::sin(i*.26f));
            box(x+i,j,1,y+h-3-j,c);
            int tower=int(hash((i+w/2)/9,x)%20)+6;
            box(x+i,y+h-tower,1,tower-1,mix(tint,Ink,.72f));
            if(i%5==0)box(x+i,y+h-tower+3,1,3,Gold);
            if(i%17==0)box(x+i,j,2,y+h-j,0x332537);
        }
        for(int i=1;i<3;i++)box(x-w/2,y+i*h/3,w,2,0x221e2d);
        box(x-w/2-3,y+h,w+5,3,0x65414a);box(x-w/2-4,y+h,w+7,1,0xad765b);
    }
    void plateBackground(int id,bool ghost){
        C tint=ghost?0x58a6c3:tram::at(id).ticket.color;
        C trim=ghost?0x4b8a9b:0xad704a;
        C wood=ghost?0x24374b:0x482732;
        for(int j=86;j<242;j++){
            C c=mix(wood,Ink,.13f+.24f*std::cos(j*.031f));
            box(68,j,504,1,j%15<2?mix(c,Ink,.42f):c);
            if(j%15==2)box(68,j,504,1,mix(c,trim,.22f));
            for(int i=68+(j/15%2)*17;i<572;i+=36)r.pixel(i,j,Ink);
        }
        // Paired plates share exactly the same still life. Only the three
        // registered objects differ. Their positions never depend on a timer.
        for(int k=0;k<3;k++)glass(176+144*k,111,116,79,tint);
        for(int k=0;k<4;k++){
            int x=103+144*k;
            box(x-10,86,20,107,Ink);box(x-8,86,16,106,wood);
            box(x-7,87,2,104,trim);box(x+5,86,1,105,trim);
            for(int j=0;j<7;j++){
                box(x-9,94+j*14,18,3,0x211c2c);r.pixel(x-5,94+j*14,Gold);
            }
            box(x-14,89,28,4,wood);box(x-14,90,28,1,trim);
        }
        // Below the windows: a many-drawered writing desk.
        for(int k=0;k<7;k++){
            int x=68+k*72;
            box(x,193,72,49,Ink);box(x+2,195,68,46,wood);
            box(x+4,197,64,1,trim);box(x+6,201,60,38,mix(wood,Ink,.52f));
            for(int j=0;j<2;j++){
                box(x+7,204+j*19,58,16,wood);
                box(x+9,204+j*19,54,1,mix(wood,trim,.5f));
                box(x+21,207+j*19,30,10,0x211925);
                box(x+23,208+j*19,26,6,trim);box(x+26,210+j*19,20,2,wood);
                box(x+31,214+j*19,10,2,Gold);
            }
        }
        for(int k=0;k<6;k++){
            int x=140+k*72;
            ln(x,87,x,125,Ink);ln(x+1,87,x+1,126,trim);
            gem(x,124,4,Ink);gem(x,124,2,tint);
            if((k+id)%2==0){
                arch(x,130,6,9,Ink);arch(x,130,4,7,tint);
                box(x-5,130,12,2,trim);box(x,122,1,15,trim);
                r.glow(x,129,23,tint,.26f);
            }
        }
        for(int i=0;i<4;i++){
            int x=73+i*125;
            for(int j=0;j<114;j++){
                int y=90+int(std::sin(j*.02756f)*17);
                r.pixel(x+j,y,trim);
                if(j%13==0)gem(x+j,y+3,2,0xcf9d63);
            }
        }
        // Local clutter defines the profession even without the captions.
        for(int k=0;k<7;k++){
            int x=104+k*72;
            for(int j=0;j<3;j++){
                int a=x-27+9*j,h=10+int(hash(k+j,id)%9);
                C c=mix(wood,tint,((j+k)%4+1)*.14f);
                if((id+k)%3==0){
                    box(a,189-h,8,h,Ink);box(a+1,190-h,6,h-2,c);
                    for(int d:{3,h-4})box(a+1,189-h+d,6,1,Gold);
                }else if((id+k)%3==1){
                    arch(a+3,184,4,6,c);box(a+2,188-h,3,h-5,c);
                    box(a+1,188-h,5,2,Gold);ln(a+1,181,a+1,186,White);
                }else{
                    arch(a+2,185,4,4,k%2?0xa54a39:0xa27736);
                    ln(a+2,182,a+4,178,0x6fac80);
                }
            }
            if(id==4||id==5||id==1)cog(x+20,176,11-k%3,trim);
            if(id==6||id==3){
                for(int j=-3;j<=3;j++)ln(x+17,174,x+17+j*4,146+std::abs(j)*6,0x7e9b67);
                box(x+8,174,18,14,0x944739);box(x+6,173,22,4,0xac7858);
                gem(x+17,146,3,0xffbe84);
            }
        }
        box(68,189,504,5,wood);box(68,189,504,1,Gold);box(68,191,504,1,trim);
        for(int k=0;k<7;k++){
            int n=(k+id)%7;
            int x=104+k*72;
            bool has=tram::subject(id,k)<0;
            if(has){
                if(n==2||n==4){
                    cog(x,114,12,trim);cog(x-12,104,6,Gold);
                }else{
                    int len=9+n*2;
                    box(x-1,88,2,14,trim);
                    for(int i=0;i<len;i++){
                        int a=x+int(std::sin(i*.24f)*2.5f);
                        box(a-6,102+i,13,1,i%9==0?trim:mix(wood,0xad3845,.47f));
                        r.pixel(a+5,102+i,Gold);
                    }
                    gem(x+1,111,3,Gold);gem(x+1,111,1,wood);
                }
            }
            if(tram::subject(id,k+14)<0&&(k+id)%2==0){
                for(int i=-4;i<=4;i++){
                    int a=x+i*5,h=int(hash(a,id)%15)+13;
                    box(a,232-h,4,h,i%2?trim:0x69605c);
                    box(a,234-h,4,1,Gold);
                }
                box(x-24,233,49,3,wood);box(x-24,233,49,1,trim);
            }
        }
    }
#include "render_stills.inc"
    void lostObject(int id,int n,int x,int y,bool present){
        C dark=0x211726,paper=0xf1cf93,red=0xb44447,blue=0x64bcca;
        if(n==0){ln(x,88,x,y-12,Gold);gem(x,y-14,2,Gold);}
        if(n==1){
            box(x-18,y+19,38,5,0x472232);box(x-18,y+19,38,1,0xd0975d);
            box(x-15,y+17,31,2,0x352334);
        }
        if(n==2){
            box(x-26,y+15,52,5,0x362638);box(x-26,y+14,52,2,0xad7444);
            box(x-21,y+16,42,1,Gold);
        }
        if(!present)return;
        if(n==1)y+=5;
        if(n==2)y-=1;
        switch(3*id+n){
        case 0: // iron tongs beside the oven
            for(int d:{1,-1}) {
                ln(x,y-14,x+d*3,y-11,Gold);
                for(int i=0;i<3;i++){
                    ln(x+d*(3+i),y-11,x-d*(7+i),y+11,i==1?0xa0a5ae:dark);
                    ln(x-d*(7+i),y+11,x-d*(4+i),y+15,i==1?Gold:dark);
                }
            }
            r.circle(x,y-3,3,dark);r.circle(x,y-3,2,Gold);break;
        case 1: // red freight glass with a brass carrying loop
            r.circle(x,y-13,5,Gold);r.circle(x,y-13,3,dark);
            for(int j=0;j<23;j++){
                int a=std::min(13,9+j/3);
                box(x-a-1,y-10+j,2*a+3,1,dark);
                box(x-a+1,y-10+j,2*a-1,1,j%6==1?0xee5541:0x9e192a);
                box(x-a+4,y-10+j,3,1,j<15?0xf5854a:0xbe303a);
            }
            for(int i:{-10,8,12})box(x-14,y+i,29,2,Gold);
            ln(x-3,y,x+5,y-6,0xffdb94);break;
        case 2:
            arch(x,y+4,20,10,0x612d26);arch(x-1,y+2,18,9,0xdb853a);
            for(int i=-1;i<2;i++){
                ln(x+i*9-2,y+2,x+i*9+3,y-5,0x8d3824);
                ln(x+i*9-3,y+2,x+i*9+2,y-6,paper);
            }break;
        case 3: // swallow and wax seal
            for(int j=0;j<17;j++){
                ln(x-j,y-9+j/2,x+4,y+2,dark);
                ln(x-j,y+4+j/2,x+5,y,dark);
            }
            arch(x+2,y,10,5,0x101524);arch(x+7,y+2,5,2,White);
            ln(x+8,y,x+16,y-1,Gold);r.pixel(x+8,y-1,White);
            ln(x-5,y,x-18,y+6,dark);ln(x-5,y,x-14,y+11,dark);break;
        case 4:
            box(x-17,y-10,35,23,0x765244);box(x-16,y-9,33,21,paper);
            for(int d:{-1,1}){ln(x+d*15,y-8,x,y+3,0x8a5941);ln(x+d*15,y+11,x+5*d,y,0xb68059);}
            r.circle(x,y+2,4,red);gem(x,y+2,2,Gold);break;
        case 5:
            arch(x,y,22,12,0x653731);arch(x,y-2,22,10,dark);
            box(x-8,y-5,17,7,0xe2a457);arch(x,y+6,12,9,0x9c4931);box(x-6,y,13,2,Gold);
            gem(x,y+6,4,Gold);gem(x,y+6,1,dark);break;
        case 6:
            r.circle(x,y,13,paper);r.circle(x+5,y-3,11,0x1c3347);
            gem(x+5,y-3,3,White);break;
        case 7:
            arch(x,y+1,15,13,0x36556f);arch(x,y+1,13,10,0x51949f);
            box(x-4,y-17,9,9,blue);box(x-6,y-18,13,3,0x925f32);
            arch(x+3,y+2,7,4,White);r.pixel(x+6,y+1,dark);
            for(int i=-4;i<=4;i++)ln(x-9,y+1+i,x-2,y+2,0xabdaea);
            ln(x-12,y-4,x-7,y-8,White);break;
        case 8:
            box(x-9,y-14,16,27,0x662f32);arch(x+4,y+7,14,6,0x954737);
            box(x-11,y-14,20,5,Gold);box(x-9,y+11,26,4,dark);
            for(int i=0;i<4;i++)box(x-3,y-7+i*3,9,1,paper);
            gem(x+20,y+10,3,blue);break;
        case 9:
            for(int i=0;i<17;i++){
                int a=7+i*i/32;box(x-a,y-13+i,a*2+1,1,i%5==0?paper:0xb57030);
            }
            arch(x,y+5,17,4,Gold);arch(x,y+6,15,3,dark);
            box(x-1,y+6,3,8,paper);r.circle(x,y+14,4,Gold);break;
        case 10:
            r.circle(x,y-2,15,0x241421);r.circle(x,y-2,13,red);
            for(int i=0;i<3;i++)ln(x+2,y-13+i,x+10,y-8+i,0xeb8254);
            r.circle(x,y-2,5,0xe79458);gem(x,y-2,2,dark);break;
        case 11:
            for(int j=0;j<4;j++)box(x-9+j*5,y-11+(j-1)*(j-1),4,14,0xd9955d);
            box(x-9,y,20,12,0xb46640);ln(x-9,y+9,x-16,y-3,paper);ln(x-8,y+8,x-15,y-3,paper);
            box(x-9,y+10,21,5,Gold);gem(x,y+4,3,red);break;
        case 12:
            for(int i=-1;i<=1;i++){
                arch(x+i*3,y+i*10,6,9,dark);arch(x+i*3,y+i*10,5,8,0xba9768);
                arch(x+i*3,y+i*10,3,6,0x352637);r.pixel(x+i*3-4,y+i*10,White);
            }
            break;
        case 13:
            for(int j=-3;j<=3;j++)ln(x-13+j,y+8,x+10+j,y-8,j>1?0x71979a:0xb4c5bb);
            r.circle(x-14,y+8,6,0x9eb4af);r.circle(x-14,y+8,3,dark);
            r.circle(x+10,y-8,9,0xb6c1b6);r.circle(x+13,y-11,6,dark);break;
        case 14:
            box(x-17,y-9,34,22,0x71352c);box(x-16,y-8,32,16,0xbb5133);box(x-16,y-9,32,3,0xef905e);
            ln(x-3,y-9,x+4,y-2,dark);ln(x+4,y-2,x-2,y+7,dark);ln(x-2,y+7,x+2,y+11,Gold);break;
        case 15:
            for(int j=-2;j<=2;j++){
                int a=x+j*7;for(int k=0;k<11;k++)ln(a-5+k,y-4,a,y+15-std::abs(j)*3,Gold);
                gem(a,y+15-std::abs(j)*3,2,paper);
            }
            box(x-15,y-9,31,7,0xac5c31);box(x-16,y-10,33,3,Gold);
            gem(x,y-5,4,red);break;
        case 16:
            for(int j=0;j<26;j++){
                int a=std::min(13,17-j/2);
                box(x-a,y-14+j,a*2+1,1,paper);box(x-a,y-14+j,4,1,0xbc9075);
            }
            for(int d:{1,-1}){
                arch(x+5*d,y-3,4,3,dark);ln(x+6*d,y-1,x+5*d,y+5,0x88474a);
            }
            box(x-3,y+8,7,1,dark);break;
        case 17:
            box(x-3,y-16,7,9,red);r.circle(x,y+2,13,0x935a28);r.circle(x,y+1,12,Gold);
            r.circle(x,y+1,9,0x653633);sigil(r,x,y+1,4,White,7);break;
        case 18:
            for(int i=0;i<26;i++){
                int d=int(std::sin(i*.24f)*3);
                box(x-8+d,y-11+i,10,1,i%8==0?Gold:0xb93942);
                box(x+d,y-8+i,9,1,i%6==0?Gold:0x973542);
            }
            arch(x,y-8,9,5,red);ln(x-7,y-9,x+6,y-7,Gold);break;
        case 19:
            box(x-13,y+8,27,4,0x82422b);box(x-12,y+7,25,2,Gold);
            ln(x,y+6,x+1,y-10,0xa8dc80);
            for(int d:{1,-1}){
                arch(x+d*7,y-4,8,4,0x69ac69);ln(x,y-2,x+d*14,y-6,0xd5e689);
            }
            gem(x+1,y-11,5,0xcbeb79);gem(x+1,y-11,2,White);break;
        case 20:
            for(int k=0;k<4;k++){
                C c=k%2?0xd68b59:0x9d4d51;
                box(x-16+k,y+8-k*6,34,6,c);box(x-14+k,y+8-k*6,30,1,paper);
                box(x+3+k,y+8-k*6,5,6,0x552c36);
            }
            break;
        }
    }
    void photo(){
        const int id=ride.stop;
        auto& s=tram::at(id);
        unsigned found=album.found[id];
        int count=int(found&1)+int(found>>1&1)+int(found>>2&1);
        txt(68,66,tr("对照两界，找出三处变化","Compare the two views. Find three changes."),White);
        uiButton(430,61,142,20,ride.ghost?tr("Q   灵界旧照","Q   Then"):tr("Q   物界旧照","Q   Now"),ride.ghost);
        box(66,84,508,160,0x8a6040);
        plateBackground(id,ride.ghost);tableau(id,ride.ghost);
        for(int i=0;i<3;i++){
            int cell=s.lost[i].square;
            int x=104+72*(cell%7),y=112+52*(cell/7);
            lostObject(id,i,x,y,ride.ghost==((i+id)%2==0));
            if(found&(1u<<i)){
                gem(x+25,y-14,6,Ink);gem(x+25,y-14,4,Teal);
                ln(x+23,y-14,x+25,y-12,Ink);ln(x+25,y-12,x+28,y-16,Ink);
            }
        }
        auto reticle=[&](int cell,C col){
            int x=104+72*(cell%7),y=112+52*(cell/7);
            for(int d:{-1,1})for(int j:{-1,1}){
                for(int n=0;n<2;n++){
                    int a=x+d*(32-n),b=y+j*(23-n);
                    ln(a,b,a-d*8,b,n?col:Ink);ln(a,b,a,b-j*9,n?col:Ink);
                }
            }
        };
        reticle(ride.cursor,ride.last==-2&&ride.note>0?0xf05d56:White);
        if(ride.hint>=0&&ride.note>0)reticle(s.lost[ride.hint].square,Gold);
        wrapLines(r,68,251,502,w(g.save.album.lit&(1u<<id)?s.memory:s.lead),0xd4c4ab,2,14);
        uiButton(66,288,112,26,count==3?tr("已找全","All found"):tr("1   提示","1   Clue"),false);
        uiButton(439,288,133,26,count==3?tr("E   翻到背面","E   Reverse"):tr("E   指认","E   Mark"),true);
        std::string status=std::to_string(count)+" / 3    "+tr("方向键或点击物件","Arrows or point at an object");
        if(ride.note>0){
            if(ride.hint>=0)status=w(s.lost[ride.hint].item);
            else if(ride.last>=0)status=tr("找到了   ","Found   ")+w(s.lost[ride.last].item);
            else if(ride.last==-2)status=tr("两张照片里都一样","No change here");
        }
        centre(310,zh?295:298,status,found==7?Teal:Gold);
    }
    void scenery(bool night){
        C horizon=night?0x297385:0xdc9767;
        for(int i=0;i<107;i++)box(53,62+i,534,1,mix(0x12172b,horizon,i/104.f));
        for(int i=0;i<50;i++){
            auto q=hash(i,ride.stop);
            int x=60+int(q%519),y=67+int((q>>10)%71);
            gem(x,y,i%8==0?1:0,i%2?White:Gold);
        }
        r.circle(506,103,22,night?0xb9efe5:0xffdd9e);r.glow(506,103,58,horizon,.44f);
        if(night)r.circle(515,96,21,0x265267);
        for(int j=0;j<2;j++){
            for(int i=0;i<530;i++){
                int v=111+25*j+int(std::sin(i*.022f+j)*11+std::sin(i*.059f)*3);
                int k=(i+9*j)%37;
                int roof=std::max(0,16-std::abs(k-18)*2);
                if(hash((i+j*9)/37,j)%3==0)roof+=std::max(0,23-std::abs(k-18)*4);
                int y=v-roof;C c=j?0x131926:mix(horizon,Ink,.60f);
                box(55+i,y,1,169-y,c);
                if(k%7==2)box(55+i,v+8,1,3,j?0xddaa78:trimColor(night));
            }
        }
        for(int j=0;j<3;j++)ln(54,68+j*3,585,68+j*3,0x291e29);
        carriage(320,161,ride.stop,night,album.ending==1||(night&&album.ending==2));
        for(int i=0;i<5;i++)box(54,164+i,532,1,i==1?0x775441:0x272034);
    }
    C trimColor(bool night){return night?0x64b6b0:0xbd8058;}
    void repair(){
        int id=ride.stop;
        auto& s=tram::at(id);
        C paper=0xd4ad77;
        for(int j=0;j<204;j++){
            box(64,66+j,249,1,mix(0x262235,0x512838,j/220.f));
            if(j%9==0)ln(64,66+j,312,66+j,0x302230);
        }
        glass(185,94,138,108,0xc69268);
        box(70,243,236,19,Ink);box(69,242,238,2,0x875338);
        r.glow(181,154,95,s.ticket.color,.15f);
        if(g.spirit)imprint(r,171,242,4,true,g.time);else conductor(r,171,242,4,1,false,g.time);
        ticketStamp(r,263,215,id,true,2);
        txt(75,zh?246:249,g.spirit?tr("旧验票机  /  留声","Ticket punch  /  Echo"):tr("槐枝  /  末班车售票员","Hazel  /  Night conductor"),paper);
        txt(337,74,tr("相纸背后的字","On the back of the print"),Gold);
        wrapLines(r,337,96,239,w(s.memory),White,6,14);
        bool built=tram::lit(album,id);
        ln(336,187,571,187,0x73503d);
        if(!built){
            txt(337,194,tr("修站材料  /  点击追踪","Repairs   /   Click to track"),Muted);
            for(int i=0;i<2;i++){
                int y=218+i*23;
                auto c=s.cost[i];
                auto have=g.save.bag.stock[c.id];
                C hue=have<c.amount?0xff9784:Teal;
                box(335,y-2,235,20,0x192633);
                gem(343,y+7,3,pack::item(c.id).color);
                txt(355,y+2,pack::name(g,pack::Group::Goods,c.id),hue);
                auto str=std::to_string(have)+" / "+std::to_string(c.amount);
                txt(561-r.textWidth(str),y+2,str,hue);
            }
        }else{
            txt(337,194,pack::name(g,pack::Group::Tickets,id),Teal);
            wrapLines(r,337,216,234,pack::detail(g,pack::Group::Tickets,id),White,4,13);
        }
        uiButton(62,283,120,26,tr("Q   看正面","Q   Photo"),false);
        uiButton(355,283,215,26,built?tr("E   时刻表","E   Timetable"):tram::missing(g,id)>=0?
            tr("F / E   寻找缺料","F / E   Track missing"):
            tr("E   交材料修站","E   Spend and restore"),true);
    }
    void schedule(){
        scenery(g.spirit);
        for(int i=0;i<tram::stops;i++){
            int a=68+72*i;bool on=tram::lit(album,i),chosen=i==ride.target;
            C c=on?tram::at(i).ticket.color:0x65707c;
            box(a,176,65,61,chosen?0x544037:0x16202c);box(a,176,65,1,c);
            ticketStamp(r,a+32,195,i,on,2);
            centre(a+32,217,i==ride.stop?tr("本站","Here"):on?"0"+std::to_string(i+1):tr("未通","Closed"),c);
        }
        int k=ride.note>0&&ride.last>=0?ride.last:ride.target;
        std::string detail=w(tram::at(k).place);
        if(ride.note>0&&ride.last<0)detail=tr("取得车票    ","New ticket    ")+pack::name(g,pack::Group::Tickets,ride.stop);
        centre(320,245,detail,Gold);
        centre(320,264,tr("左右选择已修复的站点   /   B 背包装备车票","Choose a restored stop   /   Equip a ticket in the pack"),Muted);
        uiButton(64,286,120,26,tr("Q   旧照","Q   Photo"),false);
        if(tram::restored(album)==tram::stops)uiButton(197,286,125,26,tr("V   终点","V   Terminus"),false);
        uiButton(364,286,206,26,ride.stop==ride.target?tr("E   下车","E   Leave"):
            tr("E   前往   ","E  To   ")+w(tram::at(ride.target).name),true);
    }
    void terminus(bool home){
        scenery(home?album.ending==2:true);
        if(g.spirit)imprint(r,87,260,2,true,g.time);else conductor(r,87,260,2,1,false,g.time);
        r.glow(95,215,45,Gold,.12f);
        txt(140,186,g.spirit?tr("检票口  /  槐枝的留言","Ticket gate  /  Hazel's note"):tr("槐枝  /  第八位乘客","Hazel  /  The eighth passenger"),Gold);
        std::string message;
        if(!home)message=g.spirit?
            tr("旧验票机吐出一张没剪过的票。背面有槐枝的笔迹。「那夜收了七件外套，车上就只剩我一个活人。车修好以后，替我选一条路吧。」",
               "The punch spits out an unused ticket. Hazel wrote on it. 'Seven coats, and I was the only one alive on board. When the tram runs again, pick a route for me.'"):
            tr("「那夜七件外套占了七个座，我站着把车开回来的。」槐枝把剪票钳放在你手里。「还有一张票。往后，咱们接谁回家？」",
               "'Seven coats on seven seats. I stood all the way home.' Hazel gives you the punch. 'One ticket left. Who do we carry home now?'");
        else if(album.ending==1)message=tr("你替槐枝打了第一张票。天快亮了，菜贩和上学的孩子挤上车来。有人在后座上给她腾了个位子。",
            "You punch Hazel's ticket first. In the thin morning light, greengrocers and schoolchildren fill the car. Someone makes room for her in the back.");
        else message=tr("你把空票送进验票机。灵界的车厢里，那七个座位终于有了乘客。物质界的槐枝看不见他们，只听见车铃轻轻响了七下。",
            "You feed in the blank ticket. Seven seats fill on the spirit side. Across the Veil Hazel sees an empty car. Then the bell rings seven times.");
        wrapLines(r,140,209,425,message,White,4,14);
        if(home)uiButton(192,282,256,25,tr("E   回到时刻表","E   Timetable"),true);
        else for(int i=0;i<2;i++)uiButton(73+i*257,276,234,26,i?tr("让灵界的旅客上车","Carry the missing"):tr("为活人开一班早车","Take the living to work"),ride.target==i);
    }
    void show(){
        using tram::Page;
        std::string header=tr("末班车   /   ","Last tram   /   ")+w(tram::at(ride.stop).name);
        frame(header,tr("通车  ","Restored  ")+std::to_string(tram::restored(album))+" / 7");
        switch(ride.page){
        case Page::Photo:photo();break;
        case Page::Repair:repair();break;
        case Page::Timetable:schedule();break;
        case Page::Depart:case Page::Home:terminus(ride.page==Page::Home);break;
        default:break;
        }
    }
};
