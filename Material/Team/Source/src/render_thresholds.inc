// Cross sections of the three gatehouses. The visible actor, the walkable
// masonry, the ladders and every moving portcullis use the simulation's graph.
struct InterlockArt:JournalArt {
    const wake::Memorial& m;
    const wake::Visit& v;
    const wake::Gallery& a;
    const int i,side,pos,other;
    const bool resolved;
    const float t;
    const C sun,dawn,panel,rock,lip,iron,water;
    InterlockArt(Renderer& rr,const Game& gg):JournalArt(rr,gg),m(gg.save.funerals),v(gg.vigil),
        a(wake::gallery(v.cursor)),i(v.cursor),side(int(g.spirit)),pos(wake::anchor(m,i,side)),
        other(wake::anchor(m,i,!side)),resolved(wake::unlocked(m,i)),t(g.reducedMotion?2:g.time),
        sun(side?0x8befdb:0xffd685),dawn(side?0x336ea1:i==0?0xc46552:i==1?0x88507b:0x6b849d),
        panel(side?0x131833:0x201924),rock(side?0x334467:i==0?0x633d3d:i==1?0x4c414f:0x3b485e),
        lip(side?0x88aac3:i==2?0xacb4be:0xbe8460),iron(side?0x1e2948:0x2b2536),
        water(side?0x184158:0x37233a){}
    int X(int n)const{return wake::gateX(n);}
    int Y(int n)const{return wake::gateY(n);}
    C hue(int n)const{
        constexpr C keys[]={0xfda951,0x6ee7dc,0xdf8ada,0xa7df7a,0xafbcff};
        return keys[n%5];
    }
    void seal(int x,int y,int k,bool on){
        C c=hue(k);
        gem(x,y,12,Ink);gem(x,y,10,c);gem(x,y,9,on?c:0x121328);
        if(on)r.glow(x,y,22,c,.24f);
        centre(x,y-3,std::to_string(k+1),on?Ink:c);
        for(int d:{-1,1})if(on)box(x+d*10,y,3,1,White);
    }
    void arch(int x,int roof,int w,int depth){
        C border=mix(rock,dawn,.33f);
        for(int j=-w;j<=w;j++){
            int y=roof+int((w-std::sqrt(float(w*w-j*j)))*.89f);
            box(x+j,y-7,1,8,iron);box(x+j,y-6,1,2,border);r.pixel(x+j,y,lip);
            if(j%8==0)box(x+j,y-6,1,6,panel);
        }
        for(int d:{-1,1}){
            int u=x+(w+3)*d;
            box(u-5,roof+w-7,11,depth,iron);
            box(u-3,roof+w-7,7,depth,rock);
            ln(u-d*3,roof+w-6,u-d*3,roof+w+depth-8,lip);
            for(int y=roof+w-8;y<235;y+=45){
                box(u-7,y,15,6,panel);box(u-7,y+1,14,3,border);
                gem(u,y+2,3,iron);gem(u,y+2,1,lip);
            }
        }
        gem(x,roof-4,7,Ink);gem(x,roof-4,5,border);gem(x,roof-4,2,sun);
    }
    void horizon(){
        r.clear(panel);
        for(int y=33;y<253;y+=3)box(0,y,640,3,mix(side?0x0e1331:0x241c37,dawn,(y-42)/161.f));
        int mx=i==0?316:i==2?231:403;
        r.glow(mx,108,99,dawn,.52f);
        r.circle(mx,106,36,mix(dawn,sun,.83f));r.circle(mx+(side?0:13),side?106:96,side?30:33,mix(iron,dawn,.34f));
        if(side){gem(mx,106,14,sun);gem(mx,106,10,iron);gem(mx,106,5,White);}
        for(int j=0;j<64;j++){
            int x=int(hash(81,j)%640),y=int(hash(j,61)%155)+47;
            int n=2+int(hash(21,j)%51);
            if(j%3==2)r.pixel(x,y,sun);
            else r.blend(x,y,n,1,side?0x7dd6e4:0xffca97,.19f);
        }
        for(int k=0;k<3;k++)for(int j=-1;j<25;j++){
            int x=j*29+5*k,h=125+k*30+int(hash(27*k,j)%36);
            int roof=12+int(hash(k*4+2,j)%53);
            C c=mix(dawn,iron,.53f+.21f*k);
            box(x-13,h,27,116,c);box(x-10,h-6,21,7,c);
            for(int tier=0;tier<roof;tier++){
                int w=(roof-tier)*(roof-tier)*12/(roof*roof);
                box(x-w,h-tier-5,2*w+1,1,c);
                if(w>0&&tier%6==0)r.pixel(x-w,h-tier-5,mix(c,sun,.2f));
            }
            for(int v2=0;v2<5;v2++)if(hash(j,k+v2*4)%6<2)box(x-6+v2%3*6,h+4+10*(v2/3),2,5,mix(c,sun,.49f));
        }
    }
    void drawbridge(){
        for(int x:{60,177,461,578})arch(x,75,55,120);
        for(int x:{121,519}){
            box(x-6,33,13,196,iron);box(x,33,4,196,rock);
            for(int j=0;j<18;j++)box(x-6,45+j*10,13,1,panel);
        }
        for(int j=-207;j<=207;j++){
            int height=(207-std::abs(j)),y=60+height*(414-height)/584;
            int x=320+j;
            box(x,y,1,5,panel);r.pixel(x,y,lip);
            if(j%13==0){
                ln(x,y+2,x,221,iron);
                if(j%4==0)ln(x+1,y+4,x+1,221,rock);
                gem(x,y+2,3,iron);r.pixel(x,y+2,lip);
            }
        }
        for(int x:{122,519}){
            for(int radius:{34,29,23,13})r.circle(x,76,radius,radius%2?rock:iron);
            r.circle(x,76,21,panel);
            for(int j=0;j<12;j++){
                float phi=j*.523598f;
                int u=int(29*std::sin(phi)),y=int(29*std::cos(phi));
                ln(x,76,x+u,76+y,rock);gem(x+u,76+y,2,lip);
            }
            r.circle(x,76,8,iron);r.circle(x,76,5,lip);gem(x,76,3,Ink);
            for(int j=0;j<19;j++){
                int u=x+(x<320?-27:27),y=79+6*j;
                box(u-2,y,5,7,Ink);box(u-1,y,3,6,rock);r.pixel(u-1,y+2,lip);
            }
        }
        for(int x:{190,450}){
            int y=89;
            ln(x,39,x,y,panel);ln(x+1,39,x+1,y,lip);
            for(int k=0;k<32;k++){
                int d=6+k/5+(k>22?(k-22)*(k-22)/11:0);
                box(x-d,y+k,2*d+1,1,iron);box(x-d+2,y+k,2*d-4,1,mix(rock,lip,.33f));
                r.pixel(x-d+4,y+k,lip);
            }
            for(int k:{3,25,31})box(x-(k==31?18:12),y+k,k==31?37:25,2,lip);
            r.circle(x,y+34,5,iron);gem(x,y+34,3,lip);gem(x,y+13,4,rock);
            if(side)r.glow(x,y+28,31,Teal,.27f);
        }
        if(side)for(int k=0;k<21;k++){
            int x=31*k,y=142+int(std::sin(k*.86f+t)*5);
            ln(x,y,x+14,y-3,0x64aea6);ln(x+14,y-3,x+29,y,0x89eacf);
        }
    }
    void pipes(){
        for(int x:{113,320,527}){
            for(int k=-6;k<=6;k++){
                int u=x+k*12,y=48+(7-std::abs(k))*8+((k+12)%2)*12;
                int z=202-y;
                box(u-6,y,11,z,Ink);box(u-4,y+2,8,z-3,rock);
                box(u-3,y+4,2,z-6,mix(lip,rock,.56f));box(u+3,y+3,1,z-3,iron);
                for(int h:{y+4,y+25,182}){
                    box(u-6,h,11,4,iron);box(u-5,h+1,9,1,lip);
                }
                box(u-3,y+16,6,6,panel);
                box(u-3,y+16,6,1,mix(lip,sun,.47f));
                if(side&&k%2==0)r.glow(u,y+12,19,Teal,.22f);
            }
            arch(x,30,88,140);
            int cy=x==320?100:117;
            r.circle(x,cy,45,iron);r.circle(x,cy,42,lip);r.circle(x,cy,41,panel);
            for(int j=0;j<16;j++){
                float phi=j*.392699f;
                int u=int(31*std::cos(phi)),b=int(31*std::sin(phi));
                r.circle(x+u,cy+b,6,j%2?dawn:rock);
                ln(x,cy,x+u,cy+b,lip);
                gem(x+u,cy+b,3,j%3?dawn:sun);
            }
            r.circle(x,cy,20,iron);r.circle(x,cy,18,dawn);gem(x,cy,16,panel);gem(x,cy,9,sun);
            r.glow(x,cy,55,dawn,.28f);
        }
        if(side)for(int j=0;j<27;j++){
            int x=10+24*j,y=200-int(std::fmod(j*34.f+t*14.f,145.f));
            box(x,y,4,2,Violet);ln(x+3,y,x+3,y-6,Teal);r.pixel(x+5,y-6,White);
        }
    }
    void palace(){
        for(int x:{58,188,319,450,580})arch(x,39,61,151);
        for(int d:{-1,1}){
            int u=d<0?4:630;
            for(int j=0;j<70;j++){
                int h=162-j-3*int(std::sin(j*.3f));
                C c=side?0x312653:0x6e2539;
                box(u+j*d,25,1,h,mix(c,Ink,.16f+.14f*std::cos(j*.45f)));
                r.pixel(u+j*d,21+h,lip);r.pixel(u+j*d,24+h,lip);
            }
        }
        for(int x:{124,516}){
            int w=36;
            for(int j=0;j<33;j++){
                box(x-w,195+j,2*w,2,iron);
                if(j%4==0){box(x-w,195+j,2*w,1,rock);w+=7;}
            }
        }
        for(int j=0;j<116;j++){
            int x=(int(hash(j,15)%640)+int(9*std::sin(t+float(j)))+640)%640;
            int y=36+(int(hash(6,j)%225)+int((side?-1:1)*std::fmod(t*(10+j%25),225.f))+225)%225;
            if(j%8==0)box(x-1,y,3,1,lip);
            r.pixel(x,y,side?Teal:White);
        }
    }
    void curtain(){
        horizon();
        if(i==0)drawbridge();
        if(i==1)pipes();
        if(i==2)palace();
        r.blend(0,38,640,221,Ink,i==2?.38f:.29f);
        if(side){
            for(int j=0;j<58;j++){
                int x=hash(232,j)%640,y=235-(int(t*12)+j*79)%190;
                r.pixel(x,y,j%3?Violet:Teal);
                if(j%5==0)r.glow(x,y,9,Teal,.44f);
            }
        }
        if(i!=2){
            box(0,234,640,31,water);
            for(int j=0;j<95;j++){
                int x=int(hash(61,j)%640)+int(9*std::sin(t*1.8f+j)),y=234+int(hash(j,11)%29);
                box(x,y,1+hash(51,j)%25,1,mix(water,sun,.21f+.08f*(j%4)));
            }
        }
    }
    void platform(int left,int right){
        int u=X(left)-30,b=X(right)+30,y=Y(left),w=b-u;
        box(u-2,y,5+w,12,Ink);box(u,y+1,w+1,9,rock);
        if(!i){
            for(int z=u;z<=b;z+=11){
                box(z,y+1,2,6,iron);r.pixel(z+2,y+4,lip);
            }
            for(int k=left;k<=right;k++)for(int f:{-1,1}){
                int x=X(k);ln(x,y+24,x+f*26,y+7,iron);ln(x,y+25,x+f*26,y+8,lip);
                box(x-3,y+9,7,32,iron);box(x-3,y+9,2,34,rock);gem(x,y+12,3,lip);
            }
        }else{
            for(int z=u;z<=b-10;z+=17){
                box(z,y+3,1,6,panel);
                box(z+1,y+7,11,1,mix(rock,Ink,.4f));r.pixel(z+5,y+4,lip);
                if(i==2&&hash(z,y)%3){
                    int h=hash(z,8)%8;
                    for(int k=0;k<=h;k++)box(z+2,y+11+k,(h-k)/3+1,1,mix(0xaaaecd,iron,k*.08f));
                }
            }
            for(int d:{-1,1}){
                int x=d<0?u:b;
                for(int k=0;k<23;k++){
                    int n=std::max(1,23-k*2);
                    box(d<0?x:x-n,y+7+k,n,1,k<5?rock:iron);
                }
                for(int k=y+9;k<249;k+=5){
                    box(x-1,k,3,4,Ink);box(x,k,1,3,rock);
                }
                gem(x,y+6,4,Ink);gem(x,y+6,2,lip);
            }
            if(left<9)for(int k=left;k<=right;k++){
                int x=X(k);box(x-14,y+12,29,29,iron);box(x-10,y+12,20,29,rock);
                box(x-8,y+12,16,29,iron);box(x-15,y+12,31,3,rock);
            }
        }
        box(u,y,w,2,i==2?0xd2dce7:lip);
        box(u,y+8,w,1,mix(lip,Ink,.22f));
        for(int k=left;k<=right;k++){
            int x=X(k);box(x-12,y+2,25,1,brassTone());gem(x,y+5,2,Ink);
            r.pixel(x,y+4,sun);
        }
    }
    C brassTone()const{return side?0x6bcecf:0xe2b175;}
    void braces(int left,int right){
        if(!i||left<9)return;
        int y=Y(left)+10;
        for(int n=left;n<=right;n++){
            int mx=X(n);
            for(int dx=-33;dx<=33;dx++){
                int h=std::abs(dx);
                int rise=33-int(std::sqrt(float(1089-dx*dx)));
                if(h>30)rise=54;
                box(mx+dx,y,1,rise+4,iron);
                if(h<31){
                    box(mx+dx,y,1,rise+1,mix(rock,panel,.22f));
                    if(h%8==0)ln(mx+dx,y,mx+dx-(dx/10),y+rise,iron);
                    r.pixel(mx+dx,y+rise+2,lip);
                }else if(h==31)box(mx+dx,y+24,1,29,rock);
            }
            gem(mx,y+3,4,rock);gem(mx,y+2,2,lip);
            if(n<right){
                int x=mx+33;
                box(x-6,y+24,12,5,rock);box(x-6,y+25,12,1,lip);gem(x,y+28,3,iron);
                box(x-5,y+45,10,10,rock);box(x-6,y+46,12,2,iron);
            }
        }
    }
    void scaffold(){
        for(int j=0;j<3;j++){
            int row=a.deck[side][j];
            for(int u=0;u<9;u++)if(row&(1<<u)){
                int end=u;
                while(end<8&&(row&(1<<(end+1))))end++;
                braces(j*9+u,j*9+end);
                platform(j*9+u,j*9+end);
                u=end;
            }
            if(!j)continue;
            for(int b=0;b<9;b++)if(a.ladder[side][j-1]&(1<<b)){
                int x=X(b),y=Y(j*9+b);
                for(int d:{-1,1}){
                    int u=x+9*d;
                    box(u-2,y,5,61,Ink);box(u-1,y+2,3,58,lip);
                    box(u,y,1,61,rock);gem(u,y+1,3,sun);
                }
                for(int k=0;k<8;k++){
                    box(x-8,y+2+k*7,17,4,Ink);box(x-8,y+2+k*7,17,2,brassTone());
                }
                box(x-9,y+61,19,1,lip);
            }
        }
        // Matching numbers identify the gate and its counterweight. There
        // is no second actor painted over this side of the crossing.
        for(int k=0;k<a.count;k++){
            auto b=a.bars[k];
            if(b.realm==side){
                int x=X(b.edge)+33,y=Y(b.edge);
                bool raised=other==b.plate||resolved;
                C c=hue(k);
                for(int d:{-1,1}){
                    box(x+d*11-1,y-46,3,46,Ink);
                    box(x+d*11,y-42,1,41,mix(c,iron,raised?.84f:.56f));
                }
                box(x-14,y-48,29,7,Ink);box(x-12,y-48,25,2,c);
                for(int j=-2;j<=2;j++){
                    int u=x+4*j,depth=raised?6:(40-j%2);
                    box(u-1,y-42,3,depth,Ink);box(u,y-42,1,depth,mix(c,lip,.15f));
                    gem(u,y-43+depth,2,c);
                }
                if(!raised){
                    ln(x-10,y-38,x+10,y-5,c);ln(x+10,y-38,x-10,y-5,c);
                }else{
                    ln(x-8,y-9,x+8,y-9,Teal);gem(x,y-9,2,White);
                }
                seal(x,raised?y-40:y-22,k,raised);
            }else{
                int x=X(b.plate),y=Y(b.plate);bool on=pos==b.plate;
                C c=hue(k);
                box(x-17,y-2,35,6,Ink);box(x-15,y-(on?1:4),31,4,c);
                box(x-13,y-(on?1:4),27,1,White);
                if(!on)r.glow(x,y-1,19,c,.35f);
                if(on)for(int d:{-1,1})for(int l=0;l<4;l++){
                    int h=(int(t*23)+l*8)%34;
                    r.pixel(x+d*(12+h/5),y-4-h,c);
                }
                seal(x,y+13,k,on);
            }
        }
    }
    void doorway(){
        int goal=a.exit[side],x=X(goal),y=Y(goal);
        C c=pos==goal?Teal:Gold;
        for(int j=-22;j<=22;j++){
            int h=28+int(std::sqrt(float(22*22-j*j))*.76f);
            int z=std::abs(j);
            box(x+j,y-h,1,h,z==22?Ink:z>=18?rock:Ink);
            if(z<=16){
                int d=h-8;
                box(x+j,y-d,1,d,mix(panel,c,.07f+.12f*(16-z)/16.f));
            }
            r.pixel(x+j,y-h+1,lip);
            if(z%4==0)r.pixel(x+j,y-h+4,c);
        }
        r.glow(x,y-15,32,c,.26f);
        for(int d:{-1,1}){
            box(x+18*d,y-33,2,33,c);box(x+17*d-3,y-27,7,8,Ink);
            box(x+17*d-2,y-26,5,6,c);box(x+17*d,y-26,1,6,White);
            r.glow(x+17*d,y-24,11,c,.42f);
        }
        if(pos!=goal){
            for(int l:{-1,1})for(int j=0;j<7;j++){
                int at=side?j-3:3-j;box(x+at-1,y-20+j*l,3,1,c);
            }
            box(x-7,y-21,15,2,c);
        }
        gem(x,y-41,6,Ink);gem(x,y-41,4,c);
        if(pos==goal)gem(x,y-41,1,White);
    }
    void walker(){
        float drift=g.reducedMotion?0.f:std::clamp(v.stride/.14f,0.f,1.f);
        int x=X(pos)+int((X(v.stepFrom)-X(pos))*drift);
        int y=Y(pos)+int((Y(v.stepFrom)-Y(pos))*drift)-int(std::sin(drift*3.141593f)*3);
        int f=drift&&pos<v.stepFrom?-1:1;
        r.glow(x,y-16,37,sun,.18f);
        if(side)faded(r,x,y,36+i,t);
        else if(i==2)r.playerSprite(x,y,g.player.body,f,t,drift>0,false);
        else bridgeGuest(r,x,y,i,t,f);
        if(resolved)return;
        int h=y-49-int(std::sin(t*3)*2);
        gem(x,h,5,Ink);gem(x,h,3,sun);gem(x,h,1,White);
        if(v.gateHint&&v.gateHint!=wake::changeSide){
            int target=pos+v.gateHint;
            int hx=X(target),hy=Y(target)-18;
            for(int d:{-1,1}){
                ln(hx+d*10,hy-9,hx+d*13,hy-9,White);
                ln(hx+d*13,hy-9,hx+d*13,hy+9,White);
                ln(hx+d*10,hy+9,hx+d*13,hy+9,White);
            }
            r.glow(hx,hy,25,Teal,.32f);
            gem(hx,hy,5,Teal);gem(hx,hy,3,White);
        }
    }
    std::string status(){
        if(v.gateHint){
            switch(v.gateHint){
                case 1:return tr("向右走一步","One step right");
                case -1:return tr("向左走一步","One step left");
                case 9:return tr("向上爬","Climb up");
                case -9:return tr("沿梯子下去","Climb down");
                default:return tr("原地换界  Q","Shift here  Q");
            }
        }
        if(v.notice>=10)return std::to_string(v.notice-9)+tr(" 号门已开  ·  Q 换界"," open  /  Q to cross");
        if(v.notice>=1&&v.notice<=5)return tr("另一界需踩住踏板 ","Other side must hold ")+std::to_string(v.notice);
        if(v.notice==6)return tr("前面没有路，找找梯子","No path here. Try a ladder.");
        if(v.notice==8)return tr("门外有阻挡","Blocked outside");
        if(pos==a.exit[side])return tr("已抵达  ·  Q 去另一界","Arrived  /  Q to shift");
        return tr("两人各自走到亮门处","Reach both lit doors");
    }
    void draw(){
        curtain();doorway();scaffold();walker();
        if(!g.reducedMotion&&v.arrival>0)r.blend(0,39,640,218,Ink,.74f*v.arrival/.27f);
        box(0,0,640,41,Ink);box(0,40,640,1,rock);
        uiButton(21,11,133,26,side?tr("Q   灵魂界","Q   Spirit"):tr("Q   物质界","Q   Matter"),true);
        centre(320,zh?17:20,w(a.name),sun);
        for(int d:{-1,1}){
            int k=d<0?0:1,x=320+d*130;
            gem(x,23,7,k?Teal:Gold);gem(x,23,5,Ink);
            if(wake::anchor(m,i,k)==a.exit[k])gem(x,23,3,White);
            ln(x+d*8,23,x+d*27,23,rock);
        }
        if(!resolved)uiButton(479,12,93,27,tr("F  提示","F  Hint"),v.gateHint!=0);
        uiButton(583,12,36,27,"X",false);
        box(0,257,640,103,Ink);box(0,257,640,1,lip);
        box(19,267,3,39,sun);txt(30,265,w(a.guest[side]),sun);
        std::string info=resolved?tr("两扇门都已打开","Both doors open"):status();
        txt(612-r.textWidth(info),265,info,v.notice||v.gateHint?Gold:Teal);
        wrapLines(r,30,284,582,wake::crossingLine(g,i),White,3,13);
        if(resolved){
            txt(30,330,w(a.gift),Teal);
            uiButton(442,324,177,27,tr("E    离开城门","E    Leave"),true);
        }else{
            ln(24,322,616,322,rock);
            txt(27,333,tr("方向键  移动    Q  换界","Arrows move    Q  Shift"),Muted);
            std::string prompt=tr("踩住踏板，另一界同号门会升起。","Hold a plate to lift the matching gate across the Veil.");
            txt(614-r.textWidth(prompt),333,prompt,0xc2bf9d);
        }
    }
};
