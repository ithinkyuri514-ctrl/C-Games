// The eight machines that kept the workers' names. Attack windup, stagger,
// charged movement and the player's journal share these exact silhouettes.
struct Executor {
    using C=uint32_t;
    Renderer& r;const Enemy& foe;
    int x,y,i,dir;float t,pulse,sw;
    C soot=0x0c0b19,weld,coat,light,fire,flare;
    int h,lean;
    Executor(Renderer& rr,int u,int v,const Enemy&e,float time):
        r(rr),foe(e),x(u),y(v),i(e.kind-wake::firstBoss),dir(e.facing),t(time){
        constexpr C hues[]={0x914635,0x564444,0x264758,0x393e69,0x493444,0x783833,0x453254,0x6f593f};
        pulse=.5f+.5f*std::sin(t*3.5f);
        sw=e.phase==1?std::clamp(1-e.telegraph/.86f,0.f,1.f):0;
        fire=e.enraged?0xff5444:wake::path(i).color;
        coat=hues[i];weld=mix(coat,soot,.53f);light=mix(coat,0xffe4aa,.51f);
        flare=mix(fire,White,.58f);
        h=foe.phase==3?-7:int(2*pulse)-int(4*sw);
        lean=foe.phase==2?6:foe.phase==3?3:-int(5*sw);
    }
    C hue(C c){return foe.hitFlash>.035f?mix(c,0xffecd2,.5f):c;}
    void b(int u,int v,int w,int n,C c){r.rect(x+(dir==1?u:1-u-w),y-v-n,w,n,hue(c));}
    void pt(int u,int v,C c){r.pixel(x+dir*u,y-v,hue(c));}
    void ln(int a,int v,int u,int w,C c){r.line(x+dir*a,y-v,x+dir*u,y-w,hue(c));}
    void orb(int u,int v,int d,C c){r.circle(x+dir*u,y-v,d,hue(c));}
    void spark(int u,int v,int size,C c){diamond(r,x+dir*u,y-v,size,hue(c));}
    void shine(int u,int v,int d,float a){r.glow(x+dir*u,y-v,d,fire,a);}
    void egg(int a,int v,int w,int height,C c){
        for(int k=-height;k<=height;k++){
            int z=int(w*std::sqrt(1-k*k/float(height*height+1)));
            b(a-z,v+k,2*z+1,1,c);
        }
    }
    void stick(int a,int v,int u,int w,int d,C c){
        int n=std::max(1,std::max(std::abs(u-a),std::abs(w-v)));
        for(int j=0;j<=n;j++)orb(a+(u-a)*j/n,v+(w-v)*j/n,d,c);
    }
    void bar(int a,int v,int u,int w,int d,C c){
        stick(a,v,u,w,d+1,soot);stick(a,v,u,w,d,c);
        ln(a,v+d,u,w+d,mix(c,light,.6f));
    }
    void wheel(int a,int v,int z,float theta,C c,int spokes){
        orb(a,v,z+2,soot);orb(a,v,z+1,c);orb(a,v,z,weld);
        orb(a,v,z-2,soot);
        for(int j=0;j<spokes;j++){
            float phi=theta+j*6.283185f/spokes;
            int u=int(std::cos(phi)*z),w=int(std::sin(phi)*z);
            ln(a,v,a+u,v+w,light);orb(a+u,v+w,1,c);
        }
        orb(a,v,3,c);orb(a,v,2,weld);pt(a,v,fire);
    }
    void blaze(int a,int v,int w,int height){
        for(int k=-w;k<=w;k++){
            int n=std::max(1,int((height-std::abs(k)*height/(w+1))*(.8f+.24f*std::sin(t*9+k*.99f)+.13f*std::sin(k+t*16))));
            for(int j=0;j<n;j++){
                int dx=int(std::sin(j*.32f-t*5)*j*.21f);
                pt(a+k+dx,v+j,j<n/3?flare:j<n*2/3?fire:mix(fire,coat,.4f));
            }
        }
        shine(a,v+height/3,w*3+12,.31f);
    }
    void joint(int a,int v,int z=5){
        orb(a,v,z,soot);orb(a,v,z-1,light);orb(a-1,v-1,z-2,coat);
        orb(a,v,1,soot);pt(a,v+1,fire);
    }
    void stepper(int span,int z){
        for(int d:{-1,1}){
            int a=d*span+int(std::sin(t*7)*d*std::min(6.f,std::abs(foe.vx)*.05f));
            int v=std::abs(foe.vx)>12?int(3+3*std::sin(t*7+d*1.57f)):0;
            bar(d*span,z+h,a+3,8+v,4,coat);bar(a+3,8+v,a,2+v,3,weld);
            joint(a+3,v+9,4);b(a-5,v,13,4,soot);b(a-4,v+2,10,2,light);
        }
    }
    void cook(){
        int q=23+h;
        stepper(9,18);
        for(int a:{-16,-10}){
            b(a-4,q+7,9,23,soot);b(a-2,q+10,5,19,coat);
            b(a-4,q+27,9,3,light);blaze(a,q+30,3,16+int(8*sw));
        }
        // One arm is a bread shovel. The other suspends a small balance pan.
        int u=27+lean,v=q+int(9*sw)+2;
        bar(8,q+8,u,v,4,coat);joint(u,v);bar(u-2,3,u+8,56+lean,1,0x916547);
        for(int j=-9;j<=9;j++){
            int size=12-j*j/12;
            b(u+j+7,v+19,1,size,soot);b(u+j+7,v+20,1,size-2,j>3?light:0x7b6b73);
        }
        b(u-1,v+22,17,1,Gold);
        bar(-10,q+7,-34,q+18,2,woodTone());
        for(int d:{-1,1})ln(-34,q+17,-34+d*7,q-1,light);
        egg(-34,q-2,8,3,coat);b(-42,q,17,1,Gold);
        for(int k=0;k<3;k++)orb(-37+k*4,q+2,2,fire);
        egg(0,q,20,15,soot);egg(0,q+1,18,13,coat);egg(3,q-2,15,11,weld);
        for(int d:{-1,1})joint(16*d,q+9);
        b(-15,q+7,31,3,light);b(-17,q-9,35,2,light);
        egg(2,q-1,12,8,soot);egg(2,q-1,10,6,0x892f21);
        blaze(2,q-6,9,10);for(int k=-7;k<=11;k+=4)b(k,q-8,2,13,soot);
        egg(3+lean,q+16,10,9,soot);
        egg(3+lean,q+18,10,6,light);b(lean-7,q+16,21,3,coat);
        for(int d:{-1,1})b(lean+3+d*4,q+13,3,2,fire);
        spark(lean+3,q+23,3,Gold);shine(4,q+14,11,.18f);
    }
    C woodTone(){return mix(coat,0x965335,.6f);}
    void stag(){
        int q=22+h;C bone=0xe3d0a3,shade=0x906b57;
        for(int d:{-1,1})for(int k:{0,1}){
            int leg=14*d+k*6-4;
            float p=t*(std::abs(foe.vx)>30?9:2)+d*1.9f+k*3.14f;
            int foot=leg+int(std::sin(p)*(std::abs(foe.vx)>30?8:2));
            int lift=std::abs(foe.vx)>30?int(4+std::cos(p)*4):0;
            bar(leg,q-2,leg-3*d,11+lift,2,k?shade:weld);
            bar(leg-3*d,11+lift,foot,2+lift,1,k?bone:light);
            b(foot-2,lift,6,3,soot);
        }
        egg(-1,q,22,10,soot);egg(-3,q+1,19,9,coat);
        for(int j=0;j<8;j++){
            int u=-18+j*4;
            ln(u,q+7,u+6,q+11,bone);ln(u,q+6,u+1,q-3,shade);ln(u+1,q-3,u+4,q-7,bone);
        }
        for(int j=0;j<12;j++)b(-18-j*2,q+7+int(3*std::sin(.4f*j+t*3)),3,3+j%3,0xb24739);
        int a=19+lean,v=q+13-int(sw*8);
        bar(12,q+2,a,v,6,coat);joint(10,q+3);spark(9,q+3,2,fire);
        for(int d:{-1,1}){
            int f=0,k=0;
            for(int j=0;j<=25;j++){
                int u=d*(j+j/5)-(d>0?5:4),rise=j/2+j*j/50;
                stick(a+f,v+7+k,a+u,v+7+rise,j<9?2:1,d==1?bone:shade);
                if(j==6||j==14||j==20){
                    bar(a+u,v+8+rise,a+u-4,v+19+rise,1,d==1?bone:shade);
                    ln(a+u-3,v+17+rise,a+u-2,v+24+rise,bone);
                    if(j==14){
                        ln(a+u,v+7+rise,a+u,v-3+rise,Gold);orb(a+u,v-4+rise,2,fire);
                    }
                }
                f=u;k=rise;
            }
        }
        egg(a,v,11,9,soot);egg(a+1,v,10,8,bone);
        for(int j=0;j<10;j++)b(a+3+j,v-j-4,6,5,j%2?bone:0xcdb294);
        b(a+10,v-14,8,3,soot);orb(a+4,v+1,4,soot);orb(a+5,v+1,2,fire);shine(a+5,v,16,.38f);
    }
    void anchor(){
        int q=27+h;
        for(int c=0;c<6;c++){
            int a=c*6-14,v=q-6;
            for(int n=1;n<=21;n++){
                int u=a+int(std::sin(t*2+c*.93f+n*.26f)*1.7f)+(c-3)/2;
                int w=n>16?2+int(2*std::sin(t*2+c)):v-1;
                stick(a,v,u,w,n<14?3:2,soot);stick(a,v,u,w,n<14?2:1,n%6?coat:light);
                if(n%4==0)pt(u+1,w,fire);
                a=u;v=w;
            }
        }
        wheel(-7,q+6,18,-t*.3f,0x967354,9);
        egg(5,q-1,17,18,soot);egg(6,q,15,15,coat);
        b(-10,q,32,2,light);b(-8,q-9,27,2,light);
        wheel(9,q,11,0,light,4);orb(9,q,8,0x103043);orb(10,q,5,fire);
        orb(11,q,3,0x122739);orb(10,q+3,1,White);shine(11,q,24,.27f);
        int u=28+lean;
        for(int k=-8;k<=u;k+=4){int v=q+19-(k+8)*(u-k)/49;orb(k,v,3,soot);orb(k,v,2,k%8?light:Gold);orb(k,v,1,weld);}
        bar(u,q+20,u,q-9,2,light);bar(u-8,q+10,u+8,q+10,1,light);
        for(int d:{-1,1}){
            bar(u,q-10,u+d*9,q-4,2,light);
            stick(u+d*9,q-4,u+d*11,q+3,1,light);spark(u+d*11,q+3,2,flare);
        }
        for(int k=0;k<7;k++)orb(-14+int(std::sin(t*2+k)*9),q+14+(int(t*33)+k*9)%34,1,fire);
    }
    void lenses(){
        int q=32+h+int(3*std::sin(t*1.9f));
        stepper(6,19);
        for(int d:{-1,1}){
            int pivot=22+int(5*pulse+sw*7);
            bar(d*9,q+3,d*pivot,q+21,3,weld);
            for(int j=0;j<6;j++){
                int u=pivot+3-(j*j/3);
                int w=q+23-j*6;
                int tip=u+9+(5-j)-int(sw*7);
                int v=w+(j<2?9:-3)-j*2;
                bar(u*d,w,tip*d,v,2,light);
                ln(u*d,w-2,(tip+4)*d,v,fire);ln(u*d,w,(tip+4)*d,v,flare);
            }
            joint(d*pivot,q+21);
            for(int j=0;j<4;j++){
                int v=q-20+j*10;
                ln(d*14,v,d*19,v+16,0xb77749);
                spark(d*19,v+5,2,fire);
            }
        }
        wheel(0,q,19,t*.61f,light,8);
        for(int j=0;j<3;j++){
            float a=t*1.5f+j*2.0944f;
            int u=int(25*std::cos(a)),v=int(24*std::sin(a));
            orb(u,q+v,5,soot);orb(u,q+v,4,light);orb(u,q+v,3,0x18253e);
            spark(u,q+v,2,fire);
        }
        spark(lean,q,14,soot);spark(lean,q,12,fire);spark(lean,q,9,coat);
        egg(lean,q,7,4,flare);egg(lean+1,q,2,5,soot);shine(0,q,33,.32f);
        ln(0,q+17,0,q+38,Gold);spark(0,q+32,4,fire);spark(0,q+32,2,White);
    }
    void shear(){
        int q=30+h;
        for(int j=0;j<13;j++){
            float angle=-1.46f+j*.244f;
            int u=int(28*std::sin(angle)),v=q+int(28*std::cos(angle));
            bar(u/2,(q+v)/2,u,v,1,0x46683e);
            for(int k=0;k<5;k++){
                float a=k*1.2566f+t*.4f;
                orb(u+int(std::sin(a)*4),v+int(std::cos(a)*4),3,(j+k)%3?0x8d435c:0xbf5c60);
            }
            orb(u,v,3,soot);orb(u,v,1,fire);pt(u+1,v+2,Gold);
        }
        for(int y0=0;y0<32;y0++){
            int width=23-y0/2+int(std::sin(y0*.28f)*2);
            for(int a=-width;a<=width;a++){
                int fold=int(std::abs(a)*14.f/width);
                C hem=fold%5<1?weld:fold%3==0?0x674853:coat;
                int v=y0+int(3*std::abs(std::sin(a*.33f)));
                pt(a,v,y0<2?light:hem);
            }
        }
        egg(lean,q+1,13,15,soot);egg(lean,q+2,11,14,0x344b3d);
        egg(lean+1,q+1,7,10,0xd8cb9a);
        for(int d:{-1,1}){
            egg(lean+1+d*3,q+3,2,2,soot);pt(lean+1+d*3,q+4,fire);
            int u=d*(21+int(sw*5)),v=q-7+int(std::sin(t*2+d)*3);
            bar(d*7,q-6,d*16,q-15,3,0x344831);bar(d*16,q-15,u,v,2,light);
            for(int f:{-1,1}){
                int n=d*(6+int(sw*7))*f;
                orb(u-n/2,v-3,4,light);orb(u-n/2,v-3,2,soot);
                bar(u-n/2,v,u+n,v+22,1,light);
                ln(u+n,v+22,u+n,v+27,White);
            }
            joint(u,v+6,3);
        }
        spark(lean,q-12,4,fire);shine(lean,q-12,24,.25f);
        for(int j=0;j<15;j++)pt(int(std::cos(t+j*3)*31),int((j*7+60-int(t*10)%60)%60),0xee9393);
    }
    void furnace(){
        int q=23+h;
        for(int j=-1;j<=1;j++){
            wheel(j*15,9,8,t*.77f,light,6);
            int a=j*13-6,v=q+22-j*5;
            b(a-5,q+3,11,v-q+2,soot);b(a-3,q+6,8,v-q-3,coat);
            b(a-5,v,12,4,light);b(a-2,q+8,2,v-q-8,light);
            blaze(a,v+4,4,13+int(6*pulse));
            for(int n=0;n<3;n++){
                int py=(int(t*19)+n*11)%31;
                orb(a-py/4,v+10+py,2+py/9,mix(0x46344a,0x352839,py/30.f));
            }
        }
        egg(-4,q,21,17,soot);egg(-4,q,19,15,weld);
        for(int v=-12;v<15;v+=5){b(-20,q+v,34,4,coat);b(-20,q+v+3,34,1,light);}
        for(int u:{-18,-5,9}){
            b(u,q-13,3,28,weld);for(int a=-11;a<14;a+=6)pt(u+1,q+a,Gold);
        }
        wheel(-6,q,11,t,light,6);orb(-6,q,8,0xdfbb83);
        for(int j=-3;j<=3;j++)pt(-6+j*2,q+6-j*j/3,weld);
        ln(-6,q,-10+int(10*(sw+pulse*.3f)),q+6,0xc33537);orb(-6,q,1,soot);
        int reach=foe.phase==2?14:int(sw*-6);
        bar(4,q+8,25+reach,q+5,4,light);
        bar(4,q-6,25+reach,q-8,3,light);
        for(int j=-3;j<=3;j++){
            int a=20+reach+(j<0?1:0);
            b(a,q+j*5-2,11,5,soot);b(a,q+j*5,10,3,light);
            b(a+2,q+j*5-1,6,1,fire);pt(a+12,q+j*5,flare);
        }
        blaze(13,q+13,5,13);
    }
    void scribe(){
        int q=32+h;
        stepper(7,23);
        for(int d:{-1,1}){
            for(int j=0;j<5;j++){
                int a=(12+j*4)*d,v=q-2+int(std::sin(t*2+j)*3);
                for(int k=0;k<21;k++){
                    int u=a+int(std::sin(k*.19f+t)*3);
                    b(u-2,v-k,5,1,k%5==0?0x815566:k%4?0xbfa793:0x85534f);
                }
            }
        }
        for(int j=0;j<26;j++){
            int z=18-j/4;
            b(-z,q-24+j,z*2+1,1,soot);b(-z+2,q-24+j,z*2-3,1,j%7?coat:weld);
            pt(-z+3,q-24+j,light);pt(z-4,q-24+j,light);
        }
        for(int d:{-1,1}){
            int a=d*(8+int(pulse*2)),v=q+7+d*3;
            egg(a,v,9,14,soot);egg(a,v,7,12,d==1?0xc4ceda:0x776288);
            for(int j=0;j<7;j++)b(a+d*5-2,v+7-j*2,5-j/2,2,j%3?0xeee3c4:0x7e6277);
            ln(a-d*4,v+3,a+d*6,v+1,weld);
            b(a+d*2-2,v,5,2,soot);b(a+d*3,v+1,2,1,fire);
            int u=24*d;
            bar(9*d,q-4,u,q-11,2,light);
            bar(u-d*6,q-24,u+d*11,q+18,1,0xaa936e);
            for(int k=0;k<21;k++){
                int reach=(21-k)/3;
                ln(u+d*(7+k/3),q+7+k,u+d*(7+k/3+reach),q+7+k,k%4?0xd2cada:0x8e6276);
            }
        }
        spark(0,q-6,5,fire);spark(0,q-6,3,soot);shine(0,q,35,.23f);
    }
    void charter(){
        int q=35+h;
        wheel(0,q,27,t*.21f,Gold,14);
        for(int d:{-1,1})for(int j=0;j<4;j++){
            int a=d*(29+j),v=q-j*7;
            bar(0,q-9,a,v,2,0x99604c);
            bar(a,v,d*(49-j*3),v+(4-j)*5,2,light);
            ln(d*(49-j*3),v+(4-j)*5,d*(55-j*3),v+(3-j)*7,Gold);
        }
        for(int j=0;j<7;j++){
            float a=j*6.283185f/7+t*.35f;
            int u=int(32*std::sin(a)),v=q+int(32*std::cos(a));
            int size=foe.phase==3?4:8;
            spark(u,v,size+1,soot);spark(u,v,size,light);spark(u,v,size-2,weld);
            spark(u,v,2,wake::path(j).color);pt(u,v,White);
        }
        egg(0,q,16,21,soot);egg(0,q,13,19,0x83483d);
        for(int j=-4;j<=4;j++)b(j*3,q-13,1,27,j%2?Gold:light);
        egg(0,q,13,10,soot);egg(0,q,11,8,flare);egg(3,q,4,8,fire);egg(4,q,2,7,soot);
        orb(1,q+3,2,White);shine(0,q,43,.28f);
        for(int d:{-1,1})bar(d*8,q-11,d*6,q-22,2,light);
        b(-9,q-25,19,5,soot);b(-8,q-24,17,3,Gold);b(-6,q-26,13,2,0xb44945);
    }
    void draw(){
        shine(0,28,59,.13f+.1f*sw);
        switch(i){
        case 0:cook();break;
        case 1:stag();break;
        case 2:anchor();break;
        case 3:lenses();break;
        case 4:shear();break;
        case 5:furnace();break;
        case 6:scribe();break;
        case 7:charter();break;
        }
        if(foe.phase==3)for(int j=0;j<3;j++){
            float a=t*5+j*2.094f;
            spark(int(14*std::cos(a)),65+int(3*std::sin(a)),2,Gold);
        }
    }
    void warning(const Game&g,C red){
        auto& plan=wake::move(foe);
        using A=wake::Action;
        int tx=(int(foe.aimX-g.cameraX)-x)*dir,ty=y-int(foe.aimY-g.cameraY);
        auto line=[&](int x1,int y1,int x2,int y2){
            int n=std::max(1,int(std::hypot(float(x2-x1),float(y2-y1))/7));
            for(int j=0;j<n;j++)b(x1+(x2-x1)*j/n,y1+(y2-y1)*j/n,2,2,red);
        };
        auto land=[&](int a,int h,int span){
            for(int j=-span;j<=span;j+=5)b(a+j,h,4,2,red);
            for(int d:{-1,1})ln(a+d*span,h,a+d*span,h+5,red);
        };
        int span=int(plan.reach);
        switch(plan.action){
        case A::Blink:case A::Leap:
            land(tx,ty+3,plan.action==A::Blink?22:65);
            spark(tx,ty+18,7,red);spark(tx,ty+18,5,Ink);spark(tx,ty+18,2,red);
            if(plan.action==A::Leap)for(int j=0;j<=24;j++)b(tx*j/24,ty*j/24+3+j*(24-j)*5/8,2,2,red);
            break;
        case A::Charge:land(tx/2,3,std::abs(tx)/2);ln(tx,3,tx-9,11,red);break;
        case A::Lash:land(span/2,5,span/2);line(0,33,span,33);line(span,33,span,4);break;
        case A::Rain:
            for(int j=0;j<plan.shots;j++){
                int a=tx+int((j-(plan.shots-1)*.5f)*49);
                line(a,ty+146,a,ty+13);spark(a,ty+14,3,red);
            }
            break;
        case A::Arc:
            for(int j=0;j<plan.shots;j++){
                int a=std::clamp(tx,-span,span)+int((j-(plan.shots-1)*.5f)*39);
                for(int k=0;k<15;k+=2)b(k*a/15,int(38+13.02f*k-1.026f*k*k),2,2,red);
                land(a,4,6);
            }
            break;
        case A::Wave:
            for(int j=0;j<plan.shots;j++)line(0,11+j/2*39,(j%2?-1:1)*144,11+j/2*39);
            break;
        case A::Spear:line(16,18,219,18);line(16,23,219,34);break;
        case A::Bloom:case A::Volley:
            for(int j=0;j<plan.shots;j++){
                float a=plan.action==A::Bloom?-.11f+j*6.283185f/plan.shots:
                    std::atan2(float(19-ty),float(tx))+(j-(plan.shots-1)*.5f)*(i==3?.21f:.265f);
                line(0,31,int(112*std::cos(a)),31-int(112*std::sin(a)));
            }break;
        }
    }
};
