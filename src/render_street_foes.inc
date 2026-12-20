// Attack silhouettes for the original nine residents. The route to the
// target is drawn first so a weapon always reads in front of its inlay.
void streetTell(Renderer& r,const Game& g,const Enemy& e,int x,int y,int ax,int ay){
    const int k=e.kind,f=e.facing;
    const uint32_t ink=0x181222,c=e.telegraph<.21f?0xffefb1:0xf59963;
    if(street::light(k)){
        Forewarning{r,g,e,x,y}.lane(x,y-street::muzzle(k),ax,ay-14,e.stampSpirit);
        return;
    }
    auto tick=[&](int u,int h){
        r.rect(u-1,h-1,4,4,ink);r.rect(u,h,2,2,c);
    };
    if(street::blade(k)){
        int w=street::edge(g,e);
        int h=y-street::height(k)/2;
        for(int i=8;i<w;i+=6)tick(x+f*i,y-3);
        int a=x+w*f;
        r.line(a,h-4,a,y-1,ink);r.line(a-f,h-4,a-f,y-1,c);
        r.line(a-f*6,h+1,a-f,h-4,c);
    }else if(k==6||k==8){
        for(int j=1;j<12;j++){
            float u=street::hop(k)*j/11;
            int px=int(e.x+f*street::speed(k)*u),py=int(e.y+u*(350*u-street::lift(k)));
            if(g.blocked({float(px-5),float(py-17),10,14}))break;
            tick(x+px-int(e.x),y+py-int(e.y)-7);
        }
    }else{
        int h=k==2?y-8:y-street::muzzle(k);
        int dx=ax-x,dy=ay-14-h;
        int steps=std::max(1,std::max(std::abs(dx),std::abs(dy))/8);
        for(int i=1;i<=steps;i++)tick(x+dx*i/steps,h+dy*i/steps);
        if(k==2)for(int d:{-1,1})r.line(ax-d*5,ay-17,ax+d*5,ay-11,c);
    }
}
struct StreetFoe:Figure {
    const Enemy& e;
    float t,progress;
    bool spirit,ready,strike,tired;
    int stride,lift,breath;
    static constexpr C ink=0x080d17,smoke=0x17182a,dark=0x202335,steel=0x414559,pale=0xa6b5bf,
        scarlet=0x913039,rust=0x915139,coal=0x543237,rose=0xd86049,bark=0x634333,
        brass=0xc69454,honey=0xffdc8a,bone=0xcebf9e,ivory=0xffefcf,shale=0x6e7788;
    C rim,fire,eye,joint;
    StreetFoe(Renderer& out,int u,int h,const Enemy& foe,float time,bool veil):
        Figure{out,u,h,1,foe.facing<0?-1:1},e(foe),t(time),progress(foe.phase==1?
            std::clamp(1.f-foe.timer/street::prepare(foe.kind),0.f,1.f):0),
        spirit(veil),ready(e.phase==1),strike(e.phase==2),tired(e.phase==3),
        stride(int(std::sin(t*11+e.id)*std::min(std::abs(e.vx)*.094f,4.f))),
        lift(int(progress*7)),breath(int(1.2f*std::sin(t*3.2f+e.id))){
        rim=e.hitFlash>.07f?White:veil?0x9ec8cb:0xd9b480;
        joint=veil?0x507694:0x7a5b43;
        fire=ready&&street::light(e.kind)?(e.stampSpirit?0x68fff2:0xffb04f):
            ready||strike?0xff773e:veil?0x61ded7:0xf8bb67;
        eye=tired?0x867d8c:fire;
    }
    void halo(int a,int h,int size,C c,float fader){r.glow(x+a*f,y-h,size,c,fader);}
    void limb(int a,int h,int b,int z,int w,C base,C c){
        for(int j=-w;j<=w;j++){
            if(std::abs(a-b)<=std::abs(h-z))thread(a+j,h,b+j,z,std::abs(j)==w?ink:base);
            else thread(a,h+j,b,z+j,std::abs(j)==w?ink:base);
        }
        thread(a,h,b,z,c);
    }
    void foot(int a,int z,int step){
        int h=std::max(0,step/2);
        limb(a,z,a+step+1,h+1,2,steel,shale);
        bead(a+step+1,h+2,2,2,ink);
        patch(a+step,h+1,5,2,dark);patch(a+step+1,h+2,3,1,joint);
        patch(a+step,h,6,1,ink);pin(a+step+3,h+1,brass);
    }
    void head(int a,int v,bool closed=false){
        bead(a,v,5,5,ink);
        bead(a,v,4,4,closed?steel:joint);
        bead(a+1,v+1,3,3,closed?shale:bone);
        patch(a,v+2,4,1,rim);
        patch(a-1,v-1,6,2,ink);pin(a+4,v-2,dark);
        pin(a,v-1,eye);patch(a+3,v-1,2,1,eye);
        if(!closed){
            patch(a+1,v-4,3,2,bone);
            pin(a+2,v-4,bark);pin(a+1,v-2,ink);pin(a+3,v-2,ivory);
        }else{
            for(int i=0;i<=4;i+=2)thread(a+i,v-2,a+i-1,v-4,i?rim:steel);
            patch(a-4,v+1,10,1,brass);pin(a+1,v+2,honey);
        }
    }
    void ribs(int a,int z){
        bead(a,z,6,7,ink);bead(a,z,5,6,dark);
        for(int j=0;j<3;j++){
            int h=z+j*3-3;
            thread(a-4,h+2,a+1,h,joint);thread(a-3,h+2,a+1,h+1,bone);
            thread(a+1,h+1,a+4,h+2,bone);pin(a+1,h,fire);
        }
        thread(a-4,z-5,a+5,z-5,bark);patch(a,z-6,3,2,brass);
    }
    void borrower(){
        int h=15+(tired?-3:ready?-lift/3:breath);
        foot(-3,h-4,-stride);foot(3,h-4,stride);
        for(int j=0;j<5;j++){
            int u=-10-j+int(2*std::sin(t*5+j*.5f));
            thread(0,h+6-j,u,h+4-2*j,j%2?scarlet:coal);
            pin(u-1,h+5-j*2,j%2?rose:rust);
        }
        ribs(0,h);
        head(0,h+9,true);
        thread(-1,h+13,-3,h+16,brass);
        thread(-3,h+16,-8,h+15,scarlet);thread(-3,h+15,-6,h+13,rose);
        patch(-5,h+4,9,2,scarlet);thread(-4,h+6,3,h+5,rose);
        bead(-5,h+3,3,3,steel);thread(-7,h+4,-3,h+5,rim);
        limb(-5,h+2,-8,h-4,1,ink,joint);
        limb(-8,h-4,-4,h-6,1,ink,bone);
        int a=strike?15:ready?8-lift:10,z=strike?12:ready?h+3+lift:h-6;
        limb(4,h+2,7+lift/2,h,2,steel,joint);limb(7+lift/2,h,a,z,2,steel,bone);
        int u=strike?39:ready?13-lift*3:20,v=strike?14:ready?34:4;
        limb(a,z,u,v,2,shale,rim);
        thread(a,z-1,u,v-1,pale);bead(a,z,2,2,coal);
        if(strike||ready){thread(a,z+2,u,v+2,fire);jewel(u,v,fire);}
        thread(u,v,u+(strike?3:-3),v+4,ivory);
    }
    void snuffer(){
        int v=19+breath-(tired?3:0);
        foot(-2,11,-stride);foot(3,11,stride);
        // A blacked-out watch cape and an iron candle snuffer on a hook.
        for(int i=-9;i<=8;i++){
            int h=v+5-std::abs(i),z=2+int(hash(i,3)%4);
            thread(i,z,i*2/3,h,i%4==0?0x503550:i>0?0x362442:0x211c34);
            pin(i,z,brass);pin(i,z+1,rust);
        }
        bead(0,v+5,7,8,ink);bead(0,v+5,6,7,0x563955);
        bead(2,v+4,5,5,ink);patch(2,v+4,5,1,eye);
        patch(1,v+3,6,1,dark);pin(4,v+5,White);
        thread(-9,v+14,1,v+12,0xa57677);
        thread(-8,v+13,-5,v+9,0x835074);
        thread(1,v+12,7,v+8,rim);
        for(int i=0;i<3;i++)thread(3-i*3,v-1,-i*3,v-5,joint);
        limb(-5,v-1,-10,v-6,2,0x503552,0x83526c);
        thread(-11,0,-11,30,ink);thread(-10,0,-10,30,brass);
        thread(-10,29,-16,31,rim);thread(-16,31,-18,28,rim);
        for(int j=0;j<7;j+=2)pin(-18,27-j,rim);
        for(int j=0;j<6;j++)patch(-18-j/2,20-j,1+j,1,j%2?joint:steel);
        patch(-22,14,9,1,honey);
        int a=11-lift/2,h=10+2*lift;
        limb(4,v-1,8,v-5,2,0x402841,rust);
        limb(8,v-5,a,h,2,joint,bone);
        bead(a,h+2,3,3,ink);
        patch(a-2,h-2,5,6,brass);patch(a-1,h,3,4,ink);
        bead(a,h+3,3,1,rim);pin(a,h+2,eye);
        if(!tired){
            halo(a,h+1,ready?25:12,fire,ready?.39f:.17f);
            patch(a-1,h,3,3,fire);pin(a,h+2,White);
            for(int i=0;ready&&i<3;i++)pin(a+i-1,h+5+int(t*19+3*i)%8,fire);
        }
    }
    void moth(){
        int h=10+(tired?-3:breath);
        float beat=std::sin(t*19+e.id);
        int wing=ready?17-lift*2:strike?9:tired?9:17+int(beat*3);
        int top=ready?20+lift*2:strike?13:tired?6:18+int(beat*7);
        for(int d:{-1,1}){
            int u=d*wing;
            for(int j=1;j<wing;j++){
                int v=h+1+(top-h-1)*j/wing;
                int bottom=v-2-(wing-j)*3/4+int(hash(j,d)%3);
                thread(d*j,v,d*j,bottom,(j&3)?0x614758:0x9d6a68);
                pin(d*j,bottom,ink);
            }
            thread(2*d,h+1,u,top,bone);thread(2*d,h+2,u,top+1,rim);
            thread(u,top,u-d*2,top-6,brass);
            thread(d*4,h+2,u-d*4,top-7,bone);
            thread(d*3,h,d*(wing/2),h-7,joint);
            thread(d*5,h-1,d*(wing/2),h-7,ivory);
            bead(u*2/3,(h+top)/2-1,2,2,ink);pin(u*2/3,(h+top)/2-1,eye);
            for(int j=0;j<3;j++)pin(d*(3+j),h-4-j,honey);
            thread(0,h+5,d*6,h+11,brass);pin(d*6,h+11,fire);
        }
        for(int j=0;j<5;j++){
            bead(0,h+2-j*2,3-j/2,2,ink);
            patch(-2+j/2,h+2-j*2,5-j,1,bone);
        }
        head(0,h+4);bead(0,h,1,1,fire);
        if(strike)for(int j=0;j<5;j++)thread(-7-j,h+j-1,-10-j*3,h+j-1,j%2?joint:bone);
        if(ready)halo(0,h,24,fire,.25f);
    }
    void roots(){
        constexpr C moss=0x729555,light=0xb6c169,pine=0x435e44;
        int v=18+(tired?-5:ready?lift/3:breath);
        for(int d:{-1,1}){
            limb(6*d,v-4,d*(8-stride),2,4,bark,joint);
            for(int i=0;i<4;i++){
                int u=d*(6-stride+i);
                thread(u,6,u+i*d,1,moss);thread(u+i*d,1,u+4*d+i*d,0,joint);
            }
            // New shoots come from the joints of older victims.
            for(int i=0;i<3;i++){
                int a=d*(6+i*3),b=v+10+i*3;
                limb(a,v+1,a+d*(2-i),b,1,bark,joint);
                thread(a+d*(2-i),b,a+5*d,b+3,moss);
                bead(a+d*4,b+2,2,1,pine);pin(a+5*d,b+3,light);
                thread(a,v+8,a-d*3,b+3,joint);pin(a-d*3,b+3,light);
            }
        }
        bead(0,v,13,13,ink);bead(0,v,12,11,bark);
        for(int i=-10;i<8;i+=3){
            limb(i,v-8,i+4,v+8,2,0x392d33,i%2?joint:pine);
            thread(i+1,v-4,i+4,v+1,moss);
        }
        head(-5,v+7);head(5,v+9);head(2,v-1);
        for(int d:{-1,1}){
            bool blow=d>0&&strike;
            int a=d*15,h=v+2+(d>0?lift:0);
            int u=blow?47:d*19,z=blow?12:8+(d>0?lift*3:0);
            limb(9*d,v+2,a,h,4,bark,pine);
            limb(a,h,u,z,4,joint,bark);
            bead(a,h,5,4,pine);thread(a-4,h+2,a+4,h+2,moss);
            for(int i=0;i<4;i++){
                int j=(blow?10:4)+i;
                int p=blow?6-i*3:ready&&d>0?4+i:-4-i;
                limb(u+i*d,z,u+j*d,z+p,1,joint,bone);
                thread(u+j*d,z+p,u+(j+2)*d,z+p-1,blow||lift>=5?fire:brass);
            }
            bead(u,z,4,4,steel);thread(u-2,z+3,u+3,z+2,light);
        }
        patch(-10,v-3,2,6,pine);pin(-9,v+3,moss);
        if(ready)halo(11,v+lift,23,fire,.27f);
    }
    void slab(){
        int v=(tired?9:14)+breath;
        foot(-4,v,-stride);foot(4,v,stride);
        ribs(-3,v);head(tired?2:-4,v+9,true);
        thread(-8,v+11,-12,v+7,rose);thread(-8,v+10,-15,v+5,scarlet);
        limb(-6,v+4,-12,v-1,3,coal,joint);
        int a=strike?10:ready?-9-lift:-15,z=strike?12:ready?13+lift*2:9;
        int u=strike?36:a-(ready?2:5),h=strike?6:ready?z+10:25;
        limb(-12,v-1,a,z,2,rust,bone);limb(a,z,u,h,1,steel,brass);
        bead(u,h,5,5,ink);patch(u-3,h-4,7,9,steel);
        for(int d:{-1,1}){patch(u-3,h+3*d,7,1,rim);patch(u+d*4,h-2,1,6,brass);}
        bead(u,h,2,2,eye);pin(u,h,ivory);
        if(ready)halo(u,h,21,fire,.33f);
        // The slab tips clear of the torso while the guardian kneels.
        int left=tired?9:1;
        int high=tired||strike?14:ready?31:28;
        for(int j=0;j<=high;j++){
            int inset=j>high-6?j-high+6:j<3?2-j:0;
            int x0=left+inset+(tired?j/3:0);
            int w=16-2*inset;
            patch(x0,j,w,1,ink);
            if(j>0&&j<high)patch(x0+1,j,w-2,1,j%6==0?steel:0x555362);
            if(j>1&&j<high-1){
                pin(x0+2,j,shale);pin(x0+w-3,j,rim);
                pin(x0+4,j,brass);pin(x0+w-5,j,brass);
                if(j<high-4)pin(x0+w/2,j,joint);
            }
        }
        int top=high/2,axis=left+8+(tired?top/3:0);
        for(int i=0;i<3;i++)patch(axis-2,top-5+i*2,5-i,1,pale);
        bead(axis,top+2,3,3,ink);bead(axis,top+2,2,2,brass);
        pin(axis,top+2,eye);pin(axis,top+3,honey);
        thread(axis+4,top+4,axis-1,top-1,ink);thread(axis-1,top-1,axis+2,top-3,ink);
    }
    void archer(){
        int v=15+breath-(tired?2:0);
        foot(-3,v-3,-stride);foot(3,v-3,stride);
        for(int i=0;i<3;i++){
            int u=-9-i*3;
            thread(-6,11,u,28-i*2,bone);
            thread(u,28-i*2,u-2,27-i*2,rose);pin(u+1,26-i*2,rose);
        }
        limb(-5,v-6,-11,v+6,3,bark,rust);thread(-14,v+5,-8,v+7,rim);
        ribs(0,v);head(1,v+9);
        bead(-1,v+13,5,2,scarlet);patch(-5,v+10,12,2,coal);
        thread(-4,v+12,7,v+12,rose);
        thread(-4,v+11,-12,v+9,scarlet);
        int u=ready?14:10,z=tired?14:18;
        int pull=ready?u-6-lift*2:u-4;
        limb(4,v+2,u,z,2,steel,bone);
        limb(-5,v+3,pull,z,1,joint,ivory);
        for(int d:{-1,1}){
            limb(u,z,u-2,z+d*8,2,joint,bone);
            limb(u-2,z+d*8,u-6,z+d*12,1,joint,rim);
            thread(u-6,z+d*12,u-5,z+d*15,ivory);
            thread(u-6,z+d*12,pull,z,tired?steel:bone);
            if(ready)thread(u+9,z,u+5,z+d*2,fire);
        }
        if(ready){
            thread(pull,z,u+7,z,ivory);
            thread(pull,z,pull+3,z+1,scarlet);
            halo(u+7,z,16,fire,.31f);pin(u+7,z,White);
        }
    }
    void crawler(){
        int h=8-(ready?lift/2:tired?2:0);
        for(int i=0;i<4;i++){
            int a=i*6-10,z=h+int(1.4f*std::sin(t*11+i))+(i==1?2:0);
            int u=a+(strike?-6:int(2*std::sin(i+t*11)));
            int low=strike?3:0;
            limb(a,z-1,u-2,z-4,1,steel,0x85a987);
            thread(u-2,z-4,u+1,low,ink);thread(u-1,z-4,u+2,low,0xb6ba83);
            bead(a,z,6,6,ink);bead(a,z+1,5,5,0x395455);
            bead(a-1,z+2,4,3,0x537e63);
            thread(a-4,z+3,a-1,z+5,0x9bbb70);
            thread(a-1,z+5,a+4,z+3,0xccc275);pin(a+2,z,0xd3f354);pin(a+2,z+3,0xe8de89);
            if(ready&&i%2==0)bead(a,z-1,2,2,0xbeff43);
        }
        // The old grain seal still bridges two plates of the shell.
        thread(-8,h+5,-1,h-2,bone);thread(-6,h+6,0,h-1,ivory);
        bead(-4,h+2,3,3,scarlet);pin(-3,h+3,rose);pin(-5,h+2,brass);
        head(11,h);pin(15,h+2,fire);
        for(int d:{-1,1}){
            thread(13,h,18,h+d*3,rim);
            thread(18,h+d*3,20+lift/2,h+d,ivory);
        }
        if(ready)halo(0,h,24,0xc6ef6a,.25f);
    }
    void lantern(){
        int h=16+breath;
        C c=tired?0x58707b:ready?fire:spirit?0x88fff4:0x8ac7f6;
        halo(0,h,ready?37:25,c,ready?.37f:.23f);
        for(int d:{-1,1}){
            int vx=d*(7+lift);
            thread(0,h+10,d*5,h+14,joint);thread(d*5,h+14,0,h+18,rim);
            for(int j=0;j<9;j++){
                int a=d*(9+int(2*std::sin(t*4+j*.6f)+lift*.8f));
                int v=h+8-j*2;
                bead(a,v,1,2,j%2?bark:brass);pin(a,v,ink);
                if(j==8)thread(a-2,v-2,a+2,v-1,rim);
            }
            thread(d*3,h+5,vx,h+10,brass);
            int u=d*(4+int(std::sin(t*3)*2));
            thread(0,h-5,u,h-14,rust);thread(u,h-14,u+d*3,h-11,rim);
            bead(d*6,h+7,2,2,steel);pin(d*6,h+7,brass);
        }
        for(int j=-8;j<=8;j++){
            int w=6-std::max(0,std::abs(j)-4)/2;
            patch(-w-1,h+j,2*w+3,1,ink);patch(-w,h+j,2*w+1,1,joint);
            if(std::abs(j)<6)patch(-w+1,h+j,2*w-1,1,j<0?0x173148:0x285168);
        }
        bead(0,h,4,4,c);bead(0,h,2,3,honey);pin(0,h,White);
        for(int d:{-1,1})thread(d*4,h-6,d*3,h+6,brass);
        for(int d:{-1,1}){
            patch(-7,h+d*7,15,1,brass);patch(-5,h+d*8,11,1,rim);
        }
        bead(0,h+10,3,2,dark);pin(0,h+10,honey);
        for(int i=0;i<3;i++)pin(int(3*std::sin(t*4+i)),h+10+int(t*10+i*4)%13,c);
    }
    void delver(){
        int h=strike?10:12+breath-(tired?4:lift/2);
        foot(-5,h-4,-stride);foot(3,h-4,stride);
        bead(-2,h,12,9,ink);bead(-1,h,11,8,coal);
        for(int i=0;i<5;i++){
            int a=-11+i*4,v=h+3+(i<3?i*2:4);
            limb(a,h-3,a-3,v,2,steel,joint);
            thread(a-3,v,a+1,v+3,rim);pin(a-2,v,brass);
        }
        head(4,h+6,true);thread(1,h+9,8,h+9,rose);
        for(int d:{-1,1}){
            int a=d*(strike?12:9),v=h+2+lift;
            int u=d*(tired?13:ready?10:strike?19:15),z=strike?h+1:tired?3:6+lift;
            limb(6*d,h,a,v,3,bark,joint);limb(a,v,u,z,3,joint,brass);
            bead(u,z,4,4,steel);thread(u-4,z+3,u+3,z+3,rim);
            for(int i=0;i<3;i++){
                int ca=u+d*(i*2-1),cz=z-2+i;
                int p=ca+d*(strike?7:4);
                int q=tired?0:strike?cz-2:cz-4;
                limb(ca,cz,p,q,1,steel,ready||strike?fire:pale);
                pin(p+d,q,ready?White:rim);
            }
            if(ready){halo(u,z,16,fire,.38f);jewel(u+d*4,z-3,fire);}
        }
        if(!strike)for(int j=-13;j<=13;j+=4){
            int u=j+int(hash(e.id,j)%3);
            bead(u,int((ready?2:0)+std::sin(t*12+j)),2,1,bark);
            pin(u-1,1,brass);
        }
    }
    void draw(){
        switch(e.kind){
        case 0:borrower();break;
        case 1:snuffer();break;
        case 2:moth();break;
        case 3:roots();break;
        case 4:slab();break;
        case 5:archer();break;
        case 6:crawler();break;
        case 7:lantern();break;
        case 8:delver();break;
        default:borrower();break;
        }
        if(e.hitFlash>0)halo(0,13,22,ivory,.34f*e.hitFlash/.15f);
    }
};
