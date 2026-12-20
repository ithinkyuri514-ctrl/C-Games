// The marks on the front of each shell sit inside the actual 34 x 42
// collision body. The large silhouettes are articulated cloth and tools.
struct TowerFoe:Figure {
    const Enemy& e;
    float t,wind,fall;
    bool spirit,primed,swing,down;
    int pose,step,bob,crouch;
    static constexpr C night=0x090c1a,black=0x171725,metal=0x302f3d,steel=0x606472,silver=0xb0b9bc,
        crimson=0x792838,cloth=0xad413d,lining=0x3d2334,gilt=0xa4613a,bright=0xeda665,
        ivory=0xffebb8,sky=0x7ce9df,blue=0x297086,violet=0x7758a7,blood=0xf15e3e;
    C crest,lamp,edge,core;
    TowerFoe(Renderer& renderer,int u,int h,const Enemy& foe,float time,bool shade):
        Figure{renderer,u,h,1,foe.facing<0?-1:1},e(foe),t(time),
        wind(foe.phase==1?std::clamp(1.f-foe.timer/1.05f,0.f,1.f):0.f),
        fall(foe.phase==2?std::clamp(foe.actionTime*4.5f,0.f,1.f):0.f),
        spirit(shade),primed(e.phase==1),swing(e.phase==2),down(e.phase==3),
        pose(primed||swing?e.attackPattern:-1),
        step(int(std::sin(time*(std::abs(e.vx)>120?17:7))*std::clamp(std::abs(e.vx)/12.f,0.f,6.f))),
        bob(int(1.6f*std::sin(time*3.6f+e.kind))),
        crouch((down?8:e.phase==1?int(4*wind):std::abs(step)/4)-bob){
        crest=shade?0x6b9eb1:bright;
        lamp=e.enraged?(shade?0xec8aff:0xff4b2b):shade?sky:e.kind==11?0xace7fc:0xffbb58;
        edge=e.hitFlash>.06f?White:shade?0x94d1c8:0xdeaf69;
        core=down?0xb4ffe4:primed?(e.stampSpirit?sky:0xffa866):lamp;
    }
    void gem(int a,int b,int size,C c){diamond(r,x+a*f,y-b,size,c);}
    void glow(int a,int b,int w,C c,float alpha){r.glow(x+a*f,y-b,w,c,alpha);}
    void limb(int a,int h,int b,int z,int w,C shade,C line){
        int n=std::max(std::abs(b-a),std::abs(h-z));
        if(!n)n=1;
        for(int j=0;j<=n;j++){
            int u=a+(b-a)*j/n,v=h+(z-h)*j/n;
            patch(u-w,v-w,w*2+1,w*2+1,night);
        }
        for(int j=0;j<=n;j++){
            int u=a+(b-a)*j/n,v=h+(z-h)*j/n;
            patch(u-w+1,v-w+1,w*2-1,w*2-1,shade);pin(u+w-1,v+w-1,line);
        }
        thread(a,h+w-1,b,z+w-1,line);
    }
    void pivot(int a,int b,int size,C rim){
        bead(a,b,size+1,size+1,night);bead(a,b,size,size,rim);
        bead(a,b,size-1,size-1,metal);patch(a-1,b,3,1,edge);pin(a,b+1,ivory);
    }
    void tassel(int u,int v,int len,int sway,C shade,C glint,int seed){
        int a=u,z=v;
        for(int i=1;i<=len;i++){
            int j=u+int(i*(sway+4*std::sin(t*3+.25f*i+seed))/len);
            int h=v-i+int(std::abs(step)*float(i)/len);
            thread(a-1,z,j-1,h,night);thread(a,z,j,h,shade);thread(a+1,z,j+1,h,i%11?shade:glint);
            if(i%5==0)pin(j,h,glint);
            a=j;z=h;
        }
        gem(a,z,2,glint);pin(a,z,ivory);
    }
    void arm(int sx,int sy,int elbow,int eh,int hand,int hh,C c){
        limb(sx,sy,elbow,eh,4,c,crest);limb(elbow,eh,hand,hh,3,steel,edge);
        pivot(elbow,eh,3,gilt);
        for(int j=0;j<3;j++){
            int u=hand+(elbow-hand)*j/5,h=hh+(eh-hh)*j/5;
            thread(u-2,h-2,u+2,h+1,j?metal:edge);
        }
        bead(hand,hh,4,4,night);bead(hand,hh,3,3,c);pin(hand+2,hh+2,edge);
    }
    void boot(int d,int hip,int length){
        int u=d*(length+step),k=d*length+3+step*d/2,h=std::max(0,d*step/2);
        limb(d*7,hip,k,h+8,4,metal,steel);limb(k,h+7,u,h+2,4,steel,silver);
        pivot(k,8+h,3,crest);patch(u-4,h,13,4,night);patch(u-2,h+1,9,2,metal);patch(u,h+2,7,1,edge);
    }
    void tool(int a,int v,float angle,bool hammer,bool wide=false){
        float dx=std::cos(angle),dz=std::sin(angle);
        auto blade=[&](int j,int h,int w,C c){
            int u=a+int(dx*j),z=v+int(dz*j);
            thread(u-int(dz*h),z+int(dx*h),u-int(dz*w),z+int(dx*w),c);
        };
        int handle=hammer?28:35;
        for(int k=-12;k<handle;k++){
            blade(k,-2,2,night);blade(k,-1,1,k%6==0?edge:hammer?gilt:steel);
            blade(k,1,1,k%4==0?edge:crest);
        }
        if(hammer){
            for(int j=-12;j<=12;j++){
                int w=2+std::abs(j)/3;
                for(int k=-w;k<=w;k++){
                    int u=a+int(dx*(handle+k)-dz*j),h=v+int(dz*(handle+k)+dx*j);
                    pin(u,h,std::abs(k)==w||std::abs(j)==12?night:std::abs(k)==w-1?edge:
                        std::abs(j)==9?crest:std::abs(j)>9?steel:k>0?0x724348:metal);
                }
            }
            int u=a+int(dx*handle),h=v+int(dz*handle);
            gem(u,h,5,night);gem(u,h,3,core);gem(u,h,1,ivory);
            if(primed||swing)glow(u,h,25,core,.33f);
        }else{
            for(int k=0;k<35;k++){
                int w=std::min(wide?6:4,1+(35-k)/4);
                blade(k+7,-w,w,night);blade(k+7,1-w,0,k%3?crest:steel);blade(k+7,1,w-1,wide?0x944958:silver);
                blade(k+7,w-1,w-1,ivory);blade(k+7,0,0,k%4?core:metal);
            }
            for(int j=3;j<8;j++)blade(j,-9,9,j==5?edge:j==4?gilt:night);
            for(int j:{-8,8})gem(a+int(dx*5-dz*j),v+int(dz*5+dx*j),2,edge);
        }
        for(int k=-3;k<4;k++)patch(a-3,v+k,7,1,k%2?steel:metal);
        patch(a-2,v+2,4,1,crest);pin(a+2,v+2,ivory);
    }
    void warden(){
        int v=38-crouch,u=std::clamp(int(f*e.vx*.027f),-5,8);
        if(pose==1&&swing&&!e.grounded)v+=3;
        bool hoist=pose==4;
        int left=-25-int((hoist?wind:0)*4),hand=v+(hoist?(primed?int(21*wind):int(12-std::min(e.actionTime*74.f,28.f))):-9+bob);
        // His other arm still grips the thin rescue line.
        for(int i=0;i<31;i++){
            int h=hand+30-i;
            int a=left-int(7*std::sin(i*.1013f));
            patch(a-1,h,3,1,night);pin(a,h,i%4==0?edge:hoist?brass():0x96674e);
            if(i%6==3)patch(a-1,h,2,1,crest);
        }
        tassel(left,hand,24,-4,0x9d7049,gilt,2);
        arm(u-10,v,left+5,v-13,left,hand,metal);
        for(int i=0;i<6;i++)tassel(u-13+i*2,v,25+i,-13-i-step/2,i%2?crimson:lining,cloth,i);
        for(int d:{-1,1})boot(d,16-crouch/2,10);
        C copper=spirit?0x377579:0x874839;
        C shell=e.hitFlash>.085f?0xc9ccbd:spirit?0x284250:0x473138;
        // The unsupported side of the bell breaks away in phase two.
        for(int i=0;i<31;i++){
            int h=v-i,w=12+(i*i)/106;
            if(h<4)continue;
            int k=u*(30-i)/30;
            int scar=e.enraged&&i>12?int((i-10)/3+2*std::sin(i*.6f)):0;
            int a=k-w+scar,b=k+w;
            patch(a-1,h,b-a+3,1,night);patch(a,h,b-a+1,1,shell);
            patch(a+2,h,4,1,copper);patch(b-6,h,6,1,metal);
            patch(k+3,h,3,1,copper);pin(k+7,h,crest);
            if(i==2||i==8||i==22||i==27||i==29)patch(a,h,b-a,1,i==29||i==8?edge:gilt);
            if(i>23&&i<27)for(int j=a+4;j<b-2;j+=6)pin(j,h,edge);
            if(scar){pin(a+1,h,blood);pin(a+2,h,core);}
            pin(b,h,edge);
        }
        for(int d:{-1,1}){
            pivot(u+13*d,v-2,7,steel);
            patch(u+d*13-6,v+1,13,2,crest);pin(u+d*13+4,v+2,ivory);
        }
        // Nameplate and split steel sallet.
        int head=u+1+(down?5:0);
        bead(head,v+6,10,12,night);bead(head,v+7,8,10,metal);
        for(int j=0;j<7;j++)patch(head-7+j/2,v+9+j,15-j,1,j>4?steel:0x4e4446);
        patch(head-9,v+8,21,2,crest);patch(head+1,v+9,11,1,edge);
        patch(head-2,v+4,13,3,night);patch(head+2,v+5,8,1,down?steel:lamp);pin(head+6,v+5,ivory);
        for(int i=0;i<4;i++)patch(head-1+i*3,v-1,1,5,steel);
        patch(head-2,v+12,3,9,gilt);patch(head-2,v+15,1,6,edge);
        for(int i=0;i<25;i++){
            int h=v+20-i*i/35+int(1.5f*std::sin(t*4+i*.26f));
            patch(head-2-i,h,2,4,crimson);pin(head-i,h+3,cloth);
        }
        gem(0,v-15,9,night);gem(0,v-15,7,crest);gem(0,v-15,6,metal);
        gem(0,v-15,4,core);gem(0,v-15,2,ivory);glow(0,v-15,20,core,.31f);
        if(e.enraged)thread(u+4,v+8,u+8,v,core);
        int a=u+23,z=v-11;
        float angle=1.28f;
        if(down){angle=-.43f;a=18;z=14;}
        if(primed){
            if(pose==1||pose==2){a-=int(16*wind);z+=int(19*wind);angle=1.4f+wind*1.1f;}
            else if(pose==3){a+=3;angle=.55f;z-=int(wind*10);}
            else {z-=int(4*wind);angle=1.15f-wind*.83f;}
        }
        if(swing){
            if(pose==1||pose==2){
                angle=pose==1&&!e.grounded?1.7f-.2f*fall:1.48f-2.18f*fall;
                a=19;z=29-int(4*fall);
            }else if(pose==0||pose==5){angle=.13f;z-=8;a+=6;}
            else if(pose==3){angle=1.08f;z+=8;}
        }
        arm(u+12,v-4,u+18,v-12,a,z,metal);tool(a,z,angle,true);
    }
    static constexpr C brass(){return 0xc2854c;}
    void mask(int a,int h,int size,bool singing){
        int d=size;
        bead(a,h,d+2,d+4,night);bead(a,h,d+1,d+2,crest);
        for(int j=-d-2;j<d+1;j++){
            int w=j<0?d+(j/3):d-j*j/(d*3);
            patch(a-w,h+j,w*2+1,1,j<-d+2?steel:silver);
            patch(a,h+j,w+1,1,j<d/2?ivory:edge);pin(a-w,h+j,0x576078);
        }
        for(int k:{-1,1}){
            thread(a+k,h,a+k*(d-1),h+2,metal);thread(a+2*k,h-1,a+k*(d-1),h+1,night);
            pin(a+k*(d-2),h+1,lamp);
            if(singing){thread(a+k*3,h-1,a+k*3,h-d,blue);pin(a+k*3,h-d,sky);}
        }
        if(singing){
            bead(a,h-d+1,2,d/2,night);patch(a,h-d+1,1,2,core);glow(a,h-d,16,core,.28f);
        }else patch(a-1,h-d+1,3,1,metal);
        gem(a,h+d,2,gilt);pin(a,h+d,ivory);
    }
    void choir(){
        int v=39-crouch;
        C cloth1=spirit?0x174550:0x493050,cloth2=spirit?0x317779:0x77547f;
        int lift=primed?int(10*wind):swing?5:0;
        for(int i=0;i<42;i++){
            float angle=i*.1496f+t*.22f;
            if(e.enraged&&i%6<2)continue;
            int a=int(std::sin(angle)*26),h=v+int(std::cos(angle)*26);
            gem(a,h,i%7?1:3,i%7?gilt:edge);
        }
        for(int d:{-1,1})for(int j=0;j<5;j++){
            int a=d*(9+4*j),h=v+25-4*j+int(2*std::sin(t*2+j));
            int th=pose==2?lift:pose==3?lift/2:0;
            h+=th;
            patch(a-2,v-16,5,h-v+15,night);patch(a-1,v-13,3,h-v+11,steel);patch(a,v-13,1,h-v+9,edge);
            patch(a-2,h,5,2,gilt);patch(a-1,h-2,3,2,night);
            if(primed&&(pose==2||j%2==pose%2))patch(a-1,h,3,1,core);
        }
        // Four singers sit on separate jointed crooks. Each attack raises
        // the group whose pipes are about to open.
        for(int d:{-1,1})for(int j:{0,1}){
            bool on=(primed||swing)&&(pose==3||pose==2||(pose==0&&d>0)||(pose==1&&d<0)||
                (pose==4&&((j==0)==(d<0)))||(pose==5&&j==1));
            int u=d*(j?33:17)+(down?0:int(3*std::sin(t*2+j+d)));
            int h=v+(j?-7:9)+(on?lift:0)+int(3*std::cos(t*3+j+2*d));
            if(down){h-=7;u=u*4/5;}
            limb(7*d,v-8,23*d,v-18,2,metal,gilt);
            limb(23*d,v-18,u,h-2,2,steel,crest);
            pivot(23*d,v-18,3,crest);
            tassel(u,h-3,j?18:27,6*d,cloth2,edge,j);
            mask(u,h,4,on);
            if(on)for(int k=0;k<4;k++)pin(u+int(3*std::sin(k+t)),h+9+int(16*t+5*k)%17,core);
        }
        int hem=down?0:3+bob;
        for(int h=hem;h<v;h++){
            int w=11+(v-h)*(v-h)/92;
            int a=int((v-h)*std::sin(t*2+.12f*h)*.096f);
            patch(a-w-1,h,2*w+3,1,night);patch(a-w,h,2*w+1,1,cloth1);
            for(int j=-3;j<=3;j++){
                int u=a+j*(w-1)/3;
                if(h<hem+4&&(j&1))patch(u-2,h,6,1,night);
                else{patch(u,h,3,1,cloth2);pin(u+1,h,(h-hem)%13==0?edge:steel);}
            }
            if(h==hem+4)patch(a-w,h,2*w,1,crest);
        }
        for(int d:{-1,1}){
            int a=d*(pose==0?24:16),h=v-19+lift/2;
            if(swing&&pose==4)h+=d*7;
            arm(10*d,v-4,17*d,v-22,a,h,cloth1);
            for(int j=0;j<4;j++)thread(a+j-1,h+1,a+j-1+d*(j-2),h+4+j%3,ivory);
            if(d==1){thread(a+1,h+3,a+11,h+16,edge);pin(a+11,h+16,White);}
        }
        gem(0,v-12,12,night);gem(0,v-12,10,edge);gem(0,v-12,9,cloth1);
        gem(0,v-12,6,core);gem(0,v-12,3,ivory);glow(0,v-12,20,core,.34f);
        mask(down?5:0,v+3,7,primed||swing);
    }
    void sovereign(){
        int v=39-crouch;
        int lead=down?4:primed?-3:std::clamp(int(e.vx*f*.025f),-5,8);
        C silk=spirit?0x263457:lining;
        C trim=spirit?violet:crimson;
        C gold=spirit?sky:0xffc469;
        bool copy=pose==4,stars=pose==2;
        int lift=primed?int(wind*17):swing?int(19*(1-fall)):0;
        // A perforated mantle trails in flight. The ribs enclose a light,
        // not a human body. The gear ring loses teeth on the second phase.
        for(int j=0;j<39;j++){
            int a=lead-10-j/2-int(std::abs(e.vx)*.002f*j);
            int h=std::max(0,v-j);
            int l=a-int(2*std::sin(t*5-j*.27f));
            patch(l,h,lead-l+1,1,silk);patch(l+1,h,2,1,trim);
            if(j%16<3)patch(l+3,h,lead-l-3,1,mix(crest,silk,.6f));
            pin(l,h,gilt);
        }
        for(int j=0;j<6;j++)tassel(lead-6-j,v-1,28+int(hash(13,j)%10),-28+j*4,trim,gilt,j);
        if(!down)for(int j=0;j<32;j++){
            if(e.enraged&&j%4==1)continue;
            float a=j*.1963495f+t*(e.enraged?-.57f:.24f);
            int rad=30+(stars?lift/2:0);
            int p=lead+int(std::cos(a)*rad),h=v-8+int(std::sin(a)*rad);
            if(h<2||j%4==2)continue;
            int q=j%4?2:4;
            gem(p,h,q,night);gem(p,h,q-1,j%4?gilt:core);
            if(j%4==0)thread(p,h,p+int(std::cos(a)*7),h+int(std::sin(a)*7),gold);
        }
        for(int d:{-1,1}){
            boot(d,v-20,8);
            int a=lead+13*d;
            for(int j=0;j<31;j++){
                int u=a+d*(j*j/95);
                patch(u-4,v-j,10,1,silk);patch(u-2,v-j,4,1,trim);pin(u+3*d,v-j,j%5?gold:silk);
                if(j>25)pin(u-2*d,v-j,gilt);
            }
        }
        int left=-21-lift/4,h=v-14+lift/2;
        if(pose==3||pose==5||stars)h+=lift;
        arm(lead-13,v-1,lead-18,v-20,left,h,silk);
        if(pose==3||pose==5||stars||copy){
            C color=copy?(e.stampSpirit?sky:bright):core;
            gem(left,h+8,8,night);gem(left,h+8,6,color);gem(left,h+8,4,silk);
            gem(left,h+8,2,White);glow(left,h+8,22,color,.36f);
        }
        for(int j=0;j<23;j++){
            int a=lead*(23-j)/23,w=12-j/4;
            patch(a-w-1,v-j,2*w+3,1,night);
            patch(a-w,v-j,2*w+1,1,metal);
            if(j<18){
                patch(a-w+2,v-j,2*w-3,1,night);
                if(j%4==1)for(int d:{-1,1})thread(a+(w-1)*d,v-j,a+2*d,v-j-3,j%8==1?edge:silver);
                if(j%4==2)for(int d:{-1,1})thread(a+(w-1)*d,v-j,a+2*d,v-j-3,gilt);
            }else if(j%3==0)patch(a-w,v-j,2*w,1,edge);
        }
        int c=lead/2;
        gem(c,v-12,6,night);gem(c,v-12,4,core);gem(c,v-12,2,White);glow(c,v-12,24,core,.34f);
        for(int d:{-1,1}){
            int a=lead+14*d;
            pivot(a,v-2,7,edge);
            for(int j=0;j<3;j++)thread(a+d*(2+j),v+2,a+11*d,v+9-j,j==0?gold:gilt);
            gem(a,v-2,4,trim);pin(a,v-2,ivory);
        }
        // Antlered crown. No eyes or face behind the visor.
        bead(lead,v+6,9,11,night);bead(lead,v+5,8,9,silver);
        bead(lead+1,v+6,7,8,night);
        for(int d:{-1,1}){
            int a=lead+d*6;
            for(int j=0;j<3;j++){
                thread(a,v+11+j,a+d*12,v+21+j,j==0?gilt:edge);
                thread(a+d*12,v+21+j,a+d*21,v+22+j,j==0?gilt:edge);
            }
            for(int i=0;i<3;i++){
                int p=a+d*(i*6+1),k=v+13+i*4;
                thread(p,k,p+d*3,k+10,gilt);thread(p+d,k,p+d*4,k+10,gold);
            }
            thread(lead+d*8,v+7,lead+d*5,v-4,gold);gem(lead+d*6,v-4,2,edge);
        }
        patch(lead-10,v+10,21,6,gilt);patch(lead-9,v+12,19,3,metal);
        for(int i=-2;i<=2;i++){gem(lead+i*4,v+14,2,crest);pin(lead+i*4,v+15,gold);}
        gem(lead,v+14,4,gold);gem(lead,v+14,2,trim);
        if(!down){thread(lead,v+6,lead+5,v+6,core);pin(lead+3,v+6,White);}
        int a=lead+24,z=v-17;
        float angle=1.13f;
        if(down){a=23;z=14;angle=-.28f;}
        else if(copy){
            if(e.imprint.move==0)angle=primed?.21f+wind*1.8f:1.8f-fall*2;
            if(e.imprint.move==2)angle=.02f;
        }else if(primed){
            angle=pose==1?1.53f:pose==0?.12f:1.23f+wind*.53f;z+=lift/3;
        }else if(swing){angle=pose==0?-.08f:pose==1?1.58f:1.52f-fall*1.78f;z-=4;}
        arm(lead+12,v-5,a-6,v-21,a,z,metal);
        if(copy&&e.imprint.move==3)weaponSprite(r,x+f*a,y-z,Weapon::GraveBow,f,primed);
        else if(copy&&e.imprint.move==1){
            for(int i=0;i<5;i++){
                float ang=i*1.2566f+t*2;
                gem(a+int(std::cos(ang)*10),z+7+int(std::sin(ang)*10),2,core);
            }
            gem(a,z+7,5,edge);gem(a,z+7,3,core);pin(a,z+7,White);glow(a,z+7,24,core,.38f);
        }else tool(a,z,angle,copy&&e.imprint.move==0&&e.imprint.flavor==3,true);
    }
    void draw(){
        if(e.kind==10)warden();
        else if(e.kind==11)choir();
        else sovereign();
        if(e.hitFlash>0)glow(0,24,34,0xffedce,.4f*e.hitFlash/.15f);
        if(e.enraged||primed){
            for(int i=0;i<12;i++){
                int a=int(hash(i,e.kind)%57)-28,h=int(t*(14+i)+i*17)%45;
                if((a<-17||a>17)&&h>0)pin(a,h,core);
            }
        }
    }
};
