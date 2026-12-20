// Gate Two's three rescue lines use the same track data for travel, drawing,
// clicking and route hints. Nothing on this screen is a second live world.
struct CageArt {
    using C=uint32_t;
    Renderer& r;
    const Game& g;
    const bell::State& s;
    const cage::Cut& cut;
    cage::Cart car;
    float t;
    static constexpr C ink=0x0b1021,slate=0x263148,iron=0x46445a,steel=0x8b8ea1,russet=0x482637,
        wood=0x8f4637,rust=0x68383c,copper=0xd27941,sun=0xffb94f,hot=0xffedb1,
        moss=0x164649,sea=0x33867c,green=0x7ceeb4,ice=0xa0e9eb;
    CageArt(Renderer& rr,const Game& gg):r(rr),g(gg),s(g.investigation),cut(cage::map(s.item)),
        car(cage::Cart::from(g.save.bell.cart)),t(g.reducedMotion?1.6f:g.time){}
    static int X(int p){return 3*cage::u(p)/2;}
    static int Y(int p){return 3*cage::v(p)/2;}
    std::string tr(const char* zh,const char* en)const{return city::tr(g,zh,en);}
    void lamp(int x,int y,int scale,bool lit,C flame=sun){
        int k=scale;
        r.rect(x-k*4,y-k*5,9*k,11*k,ink);
        r.rect(x-k*3,y-k*5,7*k,10*k,lit?copper:iron);
        r.rect(x-2*k,y-k*4,5*k,k*8,lit?flame:slate);
        for(int d:{-1,1})r.rect(x-5*k,y+d*5*k,11*k,2*k,lit?copper:iron);
        r.rect(x-k*3,y-k*7,7*k,2*k,lit?wood:ink);
        r.rect(x-k,y-9*k,3*k,k*2,lit?sun:steel);
        if(lit){
            r.rect(x-k,y-k,3*k,4*k,hot);
            r.glow(x,y,k*22,flame,.42f+.06f*std::sin(t*3+x));
            r.pixel(x+2,y-int(t*13+x)%19,flame);
        }
    }
    void worker(int n,int x,int y,int k,int d,bool waving){
        constexpr C jackets[]={0xb45532,0x4cb6a3,0x7772af,0x99474b,0xa67a43,0x476e97};
        C jacket=jackets[n%6],coat=mix(jacket,ink,.43f),cheek=n%3==0?0xb6664e:0xe89059;
        int b=int(std::sin(n+t*2)>.2f);
        auto box=[&](int a,int h,int w,int z,C c){r.rect(x+(d>0?a:-a-w)*k,y-(h+z)*k,w*k,z*k,c);};
        for(int side:{-1,1}){
            box(side*3-2,0,5,9,ink);box(side*3-1,2,3,5,rust);box(side*3-1,1,4,1,copper);
        }
        for(int i=0;i<12;i++){
            int h=i+6,w=6-i/5;
            box(-w,h,2*w,1,ink);box(-w+1,h,2*w-2,1,coat);box(-2,h,w,1,jacket);box(1,h,1,1,i%3?coat:sun);
        }
        box(-5,9,11,3,ink);box(-5,10,11,1,wood);box(0,9,3,2,copper);
        box(-6,17+b,12,10,ink);box(-5,18+b,10,8,rust);
        box(-1,18+b,6,6,cheek);box(4,19+b,2,2,sun);
        box(2,20+b,2,3,ink);box(2,22+b,1,1,hot);
        box(-6,23+b,13,3,n==5?steel:jacket);box(-4,26+b,9,2,n==5?White:coat);
        box(-3,27+b,6,1,n==5?steel:jacket);
        if(n==3)box(-1,17+b,6,3,iron);
        else if(n==4)box(-3,17+b,7,3,steel);
        else if(n==5){box(-7,21+b,4,5,steel);box(-6,25+b,2,1,White);}
        else {box(-4,24+b,11,1,sun);box(1,25+b,3,2,hot);}
        box(-6,15+b,11,2,n%2?copper:0x5c8790);
        box(-7,10,4,7+b,coat);box(-7,9,3,3,cheek);
        box(3,12,5,4,jacket);box(6,10,3,4,coat);
        if(waving){
            box(6,13,3,6+b,jacket);box(7,19+b,3,3,cheek);
            box(8,21+b,1,3+b,hot);
        }else box(6,9,3,3,copper);
    }
    void fixture(int x,int y,int n){
        bool present=!g.spirit,ring=present&&cage::ready(g);
        C edge=present?copper:0x526779;
        int f=n==0?-1:1;
        if(!n){
            // Only the brass tube remains on the sill across the Veil.
            for(int j=0;j<6;j++)lamp(x-54+j*8,y-12,1,present&&j<cage::delivered(g));
            r.rect(x-55,y-3,50,3,wood);r.rect(x-55,y-3,50,1,edge);
            if(present){
                int u=x-22;
                worker(3,u,y,1,1,false);
                r.rect(u-6,y-17,10,11,0x85313e);r.rect(u-3,y-16,4,9,0xd67747);
                r.rect(u-7,y-28,12,4,0xb03d40);r.line(u-6,y-28,u+4,y-28,Gold);
                r.rect(u-8,y-25,3,10,0x722733);r.pixel(u-5,y-23,sun);
            }
        }
        r.rect(x-6,y-19,13,19,ink);r.rect(x-5,y-18,11,17,moss);
        r.rect(x-8,y-4,17,4,iron);r.rect(x-6,y-3,12,1,edge);
        for(int a=-1;a<=1;a++)r.rect(x+3*a,y-17,2,13,a?edge:sea);
        r.circle(x,y-19,7,ink);r.circle(x,y-19,6,edge);r.circle(x,y-19,4,slate);
        r.circle(x,y-19,2,ring?green:edge);
        r.rect(x-3,y-33,7,12,moss);r.rect(x-2,y-32,2,9,edge);
        for(int j=0;j<13;j++){
            int h=2+j*j/27;
            r.rect(x+f*j,y-33-h,1,h*2,ink);r.rect(x+f*j,y-32-h,1,h*2-2,edge);
            r.rect(x+f*j,y-32,1,h-1,moss);r.pixel(x+f*j,y-32-h,present?sun:steel);
        }
        r.rect(x+f*12,y-40,2,16,edge);
        if(ring){
            r.glow(x,y-26,33,green,.27f);
            int h=y-54-int(2*std::sin(3*t));
            diamond(r,x,h,7,ink);diamond(r,x,h,5,green);diamond(r,x,h,3,moss);r.circle(x,h,1,hot);
            for(int j=0;j<3;j++)r.rect(x+f*(16+j*3),y-32-j*2,1,2+j*3,green);
        }
    }
    void shelter(){
        if(g.roomId||g.spirit||g.cameraX>600||g.cameraY>454)return;
        int n=cage::delivered(g),x=-int(g.cameraX),foot=448-int(g.cameraY);
        if(!n)return;
        // Pairs warm up at the inn door, then work the old warning tower.
        constexpr int cols[]={55,76,485,502,544,563};
        for(int j=0;j<n;j++)worker(j,x+cols[j],foot-(j<2?0:48),1,j%2?-1:1,j==2||j==5);
        r.rect(x+268,foot-60,25,3,wood);r.rect(x+267,foot-60,25,1,copper);
        r.rect(x+290,foot-60,2,15,iron);
        lamp(x+290,foot-37,1,g.save.city.outcome&&n==6);
    }
    void night(){
        C tint=s.item==0?0x2d444c:s.item==1?0x512d3a:0x253753;
        r.clear(ink);
        for(int i=0;i<10;i++)for(int j=0;j<33;j++){
            int x=j*32-27+i%2*16,y=44+i*37;
            C c=mix(ink,tint,.33f+.02f*(hash(i,j)%7));
            r.rect(x,y,31,36,c);r.rect(x+1,y,30,1,mix(c,tint,.12f));
            if(hash(i+8,j)%4==1)r.line(x+8,y,x+23,y+15,ink);
        }
        for(int k=0;k<7;k++){
            int x=X(k);
            r.circle(x,153,56,slate);r.circle(x,153,51,ink);r.rect(x-51,152,103,265,ink);
            for(int j=0;j<4;j++){
                int u=x-34+22*j;
                r.rect(u,122,6,280,mix(tint,ink,.52f));
                r.rect(u,116+(j%2)*15,1,256,mix(tint,ink,.28f));
            }
        }
        if(s.item==1){
            LockArt art(r,g);
            for(int j=0;j<8;j++)art.gear(30+j*136,j%2?270:160,60,26,(j%2?1:-1)*.17f*t,0x715245);
            r.blend(0,60,960,328,ink,.58f);
        }else{
            for(int j=0;j<20;j++)for(int i=0;i<5;i++){
                int x=int(hash(j,i)%963),h=int(t*(i+19)+hash(i,j)%329)%329+52;
                r.line(x,h,x,h+6,int(hash(j,i)%3)==1?0x19415c:slate);
            }
        }
        for(int d=0;d<37;d++){
            int y=376+d+int(std::sin(d*.5f+t)*2);
            r.rect(0,y,960,3,mix(s.item==1?rust:0x225571,ink,d*.029f));
            for(int j=0;j<19;j++){
                int x=int(hash(j,d)%1003)-43+int(13*std::sin(j+t));
                r.rect(x,y,int(hash(d,j)%35)+2,1,d%4?slate:0x35617b);
            }
        }
    }
    static C marker(int k){return k==0?0xf69750:k==1?0x67eac6:0xb8a2ff;}
    void sign(int x,int y,int k){
        C a=marker(k);
        if(k==0){diamond(r,x,y,9,ink);diamond(r,x,y,7,a);diamond(r,x,y,4,ink);}
        else if(k==1){r.circle(x,y,9,ink);r.circle(x,y,7,a);r.circle(x,y,4,ink);}
        else {r.rect(x-8,y-8,17,17,ink);r.rect(x-6,y-6,13,13,a);r.rect(x-4,y-4,9,9,ink);}
    }
    void rail(cage::Rail link){
        bool open=car.connected(link),horizontal=link.a/7==link.b/7;
        int x=X(link.a),y=Y(link.a),a=X(link.b),b=Y(link.b);
        int mid=(x+a)/2,h=(y+b)/2;
        C c=link.gate?marker(std::abs(link.gate)-1):0x89aebd;
        int d=horizontal?0:1,j=1-d;
        for(int m=-7;m<=7;m++){
            C edge=std::abs(m)==7?ink:std::abs(m)==5?iron:slate;
            r.line(x+m*d,y+m*j,a+m*d,b+m*j,edge);
        }
        for(int i=0;i<9;i++){
            int u=x+(a-x)*i/9,v=y+(b-y)*i/9;
            r.line(u-4*d,v-4*j,u+4*d,v+4*j,iron);
        }
        if(open){
            for(int m:{-3,3})r.line(x+m*d,y+m*j,a+m*d,b+m*j,c);
            int n=int(t*31)%24;
            int length=std::abs(a-x)+std::abs(b-y);
            for(;n<length;n+=24)r.rect(x+(a-x)*n/length-1,y+(b-y)*n/length-1,3,3,mix(c,White,.4f));
        }
        if(link.gate){
            if(!open){
                for(int e=-3;e<4;e++)r.line(mid-13*d+e*j,h-13*j+e*d,mid+13*d+e*j,h+13*j+e*d,ink);
                for(int e=-1;e<=1;e++)r.line(mid-12*d+e*j,h-12*j+e*d,mid+12*d+e*j,h+12*j+e*d,0xbd5558);
            }
            sign(mid-17*d,h-17*j,std::abs(link.gate)-1);
        }
    }
    void carriage(int x,int y){
        r.glow(x,y,63,0x69c6c6,.29f);
        r.rect(x-27,y-24,54,51,ink);r.rect(x-23,y-21,46,46,0x1d3441);
        for(int i=0;i<2;i++)if(car.onboard&(1<<i))worker(2*s.item+i,x+(i?10:-10),y+18,1,i?-1:1,false);
        for(int d:{-1,1}){
            int u=x+d*25;
            r.rect(u-2,y-26,5,49,rust);r.rect(u-1,y-22,2,40,copper);
            r.line(x+d*25,y-22,x+d*10,y-31,hot);
            r.circle(x+14*d,y-27,6,ink);r.circle(x+14*d,y-27,5,steel);r.circle(x+14*d,y-27,3,ink);
            r.rect(x-27,y+20*d-2,55,5,copper);r.rect(x-25,y+20*d-2,51,1,sun);
            r.pixel(u,y+20,hot);r.pixel(u,y-20,hot);
        }
        r.rect(x-22,y-19,45,2,ink);
        r.line(x-18,y-30,x+18,y-30,steel);
        r.rect(x-24,y+15,49,2,copper);
        for(int j=-3;j<=3;j++)r.rect(x+j*7,y+10,2,9,wood);
        r.circle(x,y-19,6,ink);diamond(r,x,y-19,5,green);diamond(r,x,y-19,2,moss);
        for(int z=0;z<4;z++){
            auto copy=car;
            if(!cage::move(s.item,copy,cage::Step(z)))continue;
            int dx=(copy.pos%7-car.pos%7),dy=(copy.pos/7-car.pos/7);
            int length=43+int(2*std::sin(t*3));
            int a=x+dx*length,b=y+dy*length;
            for(int e:{-1,1})for(int k=0;k<3;k++)
                r.line(a+k*dx,b+k*dy,a+e*dy*6+(k-6)*dx,b+e*dx*6+(k-6)*dy,k==0?ink:green);
        }
    }
    void board(){
        night();
        bool used[21]{};
        for(auto link:cut.links){
            if(link.a==link.b)break;
            used[link.a]=used[link.b]=true;rail(link);
        }
        for(int i=0;i<21;i++)if(used[i]){
            int x=X(i),y=Y(i);
            r.circle(x,y,13,ink);r.circle(x,y,10,iron);r.circle(x,y,8,slate);
            r.circle(x,y,5,steel);r.circle(x,y,3,ink);
            for(int j=0;j<2;j++)if(i==cut.crew[j]){
                bool aboard=!!(car.onboard&(1<<j));
                int a=x+38;
                if(i%7==4)a=x-37;
                // A landing rests on two corbels and a damp brick pier.
                int bx=a+(i%7==4?-11:11);
                r.rect(bx-3,y+17,10,380-y-17,ink);r.rect(bx,y+17,5,380-y-17,slate);
                for(int band=y+29;band<368;band+=24)r.rect(bx-1,band,8,3,iron);
                r.line(a-16,y+18,bx+2,y+43,steel);r.line(a+16,y+18,bx+2,y+43,iron);
                r.rect(a-18,y+13,39,5,ink);r.rect(a-17,y+14,37,2,copper);
                r.line(a-13,y+17,a,y+29,iron);r.line(a+13,y+17,a,y+29,iron);
                if(!aboard)worker(s.item*2+j,a,y+13,1,-1,true);
                lamp(a,y-25,1,!aboard);
            }
            int k=cage::lever(s.item,i);
            if(k>=0){
                int a=x-36;
                int d=car.points&(1<<k)?1:-1;
                r.rect(a-8,y+6,18,5,iron);r.rect(a-9,y+9,20,2,copper);
                for(int l=-2;l<=2;l++)r.line(a+l,y+6,a+l+d*6,y-8,l==0?hot:copper);
                sign(a+d*6,y-8,k);
            }
        }
        lamp(X(cage::dock)-42,Y(cage::dock),2,true,White);
        r.rect(12,248,66,7,iron);r.rect(12,247,66,2,White);
        r.rect(28,255,7,124,slate);r.rect(60,255,7,124,slate);
        float f=g.reducedMotion?0.f:std::clamp(s.pulse/.18f,0.f,1.f);
        f=f*f*(3-2*f);
        carriage(int(X(car.pos)*(1-f)+X(s.cursor)*f),int(Y(car.pos)*(1-f)+Y(s.cursor)*f));
    }
    void cinema(){
        AlarmArt film(r,g);
        bool mother=(s.group==cage::briefing&&s.item==0&&!s.sequence)||s.group==cage::complete;
        if(s.group==cage::arrival&&!s.sequence){
            film.sky(true);film.flakes();
            r.blend(0,0,960,432,0x0b0f1c,.43f);
            for(int x:{-24,156,763,912})film.beam(x,22,41,405,0x482236,0x904637);
            film.beam(-6,56,971,20,0x321d31,wood);film.beam(-4,374,968,49,russet,wood);
            for(int j=0;j<6;j++){
                int x=191+114*j;
                film.chain(x,64,6+j%2*2);
                lamp(x,155+j%2*25,3,j<cage::delivered(g));
                if(j<cage::delivered(g))LandingFigure{{r,x,376,2,j%2?-1:1},j,t}.draw();
            }
            r.glow(413,236,239,copper,.14f);
        }else if(mother){
            film.t=std::min(1.3f,film.t);
            film.mother();
            film.beam(52,374,360,39,russet,wood);
            for(int i=0;i<6;i++)lamp(90+i*54,354,3,i<cage::delivered(g));
        }else{
            film.underground();
            // The operator and transmitter are in the foreground.
            r.blend(0,0,960,429,0x101932,.42f);
            for(int i=0;i<3;i++){
                int h=277+i*23;
                film.beam(496,h,475,18,0x183239,0x376256);
            }
            SuiAtGate face{r,325,225,g.reducedMotion?1.f:s.age};
            face.draw(s.group==cage::arrival);
            r.glow(423,100,115,sun,.31f);
            for(int j=0;j<147;j++){
                int a=int(hash(j,46)%962),b=50+int(t*(94+hash(j,7)%61)+hash(j,6)%373)%373;
                if(a<151||a>560)r.line(a,b,a-1,b+6,0x54859f);
            }
        }
        for(int i=0;i<96;i++)r.blend(0,349+i,960,1,ink,i/96.f);
    }
    void draw(){if(s.group==cage::control)board();else cinema();}
    void overlay(){
        JournalArt ui(r,g);
        bool zh=g.language==Language::Chinese,playing=s.group==cage::control;
        r.rect(0,0,640,35,0x0a1220);r.rect(0,34,640,1,0x635145);
        r.text(17,zh?11:14,tr("二号闸   /   六盏灯","GATE TWO   /   SIX LAMPS"),Gold);
        ui.centre(314,zh?11:14,cage::header(g,s.item),White);
        for(int k=0;k<6;k++){
            int u=485+16*k;
            diamond(r,u,18,6,k<cage::delivered(g)?Gold:iron);diamond(r,u,18,3,k<cage::delivered(g)?hot:ink);
        }
        ui.uiButton(593,6,34,23,"X",false);
        if(!playing){
            r.rect(0,268,640,92,ink);r.rect(0,268,640,1,0x534550);
            auto who=cage::callout(g);r.blend(18,240,r.textWidth(who)+13,22,ink,.8f);r.text(24,zh?245:247,who,Teal);
            wrapLines(r,24,277,596,cage::caption(g),White,3,14);
            ui.uiButton(428,321,186,26,cage::action(g),true);
            if(s.group==cage::arrival)r.text(24,zh?328:330,tr("上岸   ","HOME   ")+std::to_string(cage::delivered(g))+tr(" / 6    生命上限 +4"," / 6   Max HP +4"),Gold);
            else r.text(24,zh?328:330,tr("Esc   放回听筒","Esc   Hang up"),Muted);
            return;
        }
        r.rect(0,269,640,91,ink);r.rect(0,269,640,1,0x614a44);
        r.text(18,zh?277:279,tr("已上车","ABOARD"),Teal);
        for(int k=0;k<2;k++)diamond(r,31+22*k,301,6,(car.onboard&(1<<k))?sun:iron);
        r.rect(79,277,1,29,iron);
        wrapLines(r,95,zh?278:282,523,cage::caption(g),s.mark>0?0xff9279:White,2,15);
        ui.uiButton(14,317,102,28,tr("R  提示","R  Hint"),s.help);
        ui.centre(275,zh?325:328,s.help?tr("穗    ","SUI    ")+cage::hint(g):
            tr("WASD  移动    或点击相邻节点","WASD   Move   /   Click next stop"),s.help?Gold:Muted);
        auto action=cage::action(g);
        if(!action.empty())ui.uiButton(437,317,190,28,action,true);
        else ui.centre(533,zh?325:328,tr("Esc  稍后继续","Esc  Resume later"),Muted);
    }
};
