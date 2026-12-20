// Small articulated portraits. Local coordinates are measured in pixels from
// the boots. The same drawing is used at street and conversation scale.
struct Figure {
    using C=uint32_t;
    Renderer& r;int x,y,s,f;
    void patch(int u,int v,int w,int h,C c){
        r.rect(x+s*(f>0?u:1-u-w),y-s*(v+h),w*s,h*s,c);
    }
    void pin(int u,int v,C c){patch(u,v,1,1,c);}
    void thread(int a,int b,int c,int d,C color){
        int n=std::max(1,std::max(std::abs(a-c),std::abs(b-d)));
        for(int j=0;j<=n;j++)pin(a+(c-a)*j/n,b+(d-b)*j/n,color);
    }
    void bead(int a,int b,int w,int h,C c){
        for(int j=-h;j<=h;j++){
            int d=int(w*std::sqrt(std::max(0.f,1.f-j*j/float(h*h+1)))+.32f);
            patch(a-d,b+j,d*2+1,1,c);
        }
    }
    void jewel(int a,int b,C c){
        patch(a-2,b,5,1,c);patch(a,b-2,1,5,c);
        pin(a,b,White);
    }
    void person(int id,float time,bool ghost=false,bool gear=true){
        constexpr C fabric[]={0x914655,0x336972,0x4e753d,0x526597,0x784236,0xad5b30,
          0x357889,0x68467a,0x615342,0x56518b,0x824955,0x347b71,
          0x326080,0x844338,0x287172,0x715294,0x466339,0x7a756c,0x456350,0x60676e};
        constexpr C heads[]={0x6e3938,0xbcafa4,0x463337,0x231c2a,0x854c33,0x352532,
          0x342436,0xd2c5ac,0x6d594d,0xbebdc4,0xd3cdad,0x40292f,
          0xc6c9be,0x754332,0x2f3c42,0xced4cb,0x613e30,0xa99f81,0x51393b,0xd1ccb8};
        constexpr C faces[]={0xf4b789,0xbd7c57,0xcd9367,0xe9b589,0xc98f70,0x965538,
          0xeca882,0xcc9986,0x955839,0xe7ae82,0xcb9375,0xf1c8a5};
        C ink=0x110f1a,coat=fabric[id],hair=heads[id],face=faces[id%12],trim=Gold;
        if(ghost){face=mix(face,0x92f3ea,.68f);coat=mix(coat,0x347e88,.42f);hair=mix(hair,0x708fc2,.42f);trim=Teal;}
        C low=mix(coat,ink,.52f),lit=mix(coat,0xffe3ac,.31f),hairShine=mix(hair,0xffd895,.27f);
        C dark=mix(hair,ink,.54f),skin=mix(face,0x752846,.48f);
        int bob=std::sin(time*2.6f+id)>.55f;
        int swing=int(std::round(1.4*std::sin(time*1.8f+id)));
        bool shorty=id==5||id==11||id==15;
        bool armor=id==4||id==8||id==13||id==17;
        bool apron=id==0||id==2||id==3||id==10;
        bool beard=id==1||id==9||id==13;
        bool hood=id==7||id==12||id==18||id==19;
        bool dress=hood||apron||id==6||id==11||id==14;
        bool braid=id==0||id==2||id==6||id==11||id==12||id==14;
        int neck=(shorty?17:20)+bob,nose=neck+5;
        if(gear&&(id==18||id==5||id==8)){
            patch(-12,9,11,16,ink);patch(-11,10,9,14,0x694135);
            patch(-11,13,9,2,0x9d6942);patch(-10,10,1,13,0xa67443);
            for(int i=0;i<3;i++){bead(-11+i*3,25+i%2,2,2,dark);pin(-11+i*3,26+i%2,trim);}
        }
        if(gear&&(id==4||id==13)){
            thread(-9,6,11,30,ink);thread(-9,7,11,31,0x998879);
            thread(-9,8,11,32,0xfadba6);thread(4,30,11,24,trim);
        }
        for(int d:{-1,1}){
            int k=d*4;
            patch(k-3,0,6,12,ink);patch(k-2,2,4,10,low);patch(k-1,3,2,8,coat);
            patch(k-2,1,5,3,0x402935);patch(k-2,4,4,1,0xa56f49);
            patch(k-1,1,3,1,0x795344);
        }
        if(braid||hood||id==15){
            bead(-1,neck-1,8,10,dark);
            for(int i=0;i<10;i++){
                int a=-7-i/3+i*swing/7;
                patch(a,neck-i,4,1,hair);pin(a,neck-i,hairShine);
            }
            if(braid)for(int j=0;j<6;j++){
                int a=-7-j/2+j*swing/4;
                bead(a,neck-2*j,2,2,dark);patch(a-1,neck-2*j,3,2,hair);pin(a,neck+1-2*j,hairShine);
                if(j==4)patch(a-2,neck-2*j,4,1,trim);
            }
        }
        for(int i=dress?2:7;i<=neck;i++){
            int w=(i>neck-4?6:4)+(i<12?(12-i)/(dress?2:3):0);
            patch(-w-1,i,2*w+3,1,ink);patch(-w,i,w*2,1,low);
            patch(-w+2,i,w,1,coat);pin(-w+2,i,lit);pin(3+(i<9),i,coat);
            if(apron&&i>=5&&i<=neck-3){
                int a=3+(13-i)/5;
                C apronColor=id==3?0x766056:0xd4b084;
                patch(-a+1,i,2*a+1,1,apronColor);
                pin(a,i,mix(ink,apronColor,.7f));
            }
            if(armor&&i>12){
                patch(-4,i,9,1,i%3?0x566071:0x272631);patch(-3,i,3,1,i%3?0x7a8586:0x999087);
            }
        }
        patch(-6,10,13,2,0x482730);patch(-5,11,11,1,0x885037);
        patch(0,10,3,2,trim);pin(1,11,0x663e28);
        for(int d:{-1,1}){
            int a=7*d;
            int elbow=13+(d>0?swing:0);
            bead(a,neck-3,3,3,ink);bead(a,neck-3,2,2,armor?0x838995:coat);
            patch(a-2,elbow-2,5,neck-elbow-1,low);
            patch(a-2,elbow,3,neck-elbow-1,coat);patch(a-2,elbow-1,5,1,lit);
            patch(a-1,elbow-3,3,3,skin);patch(a-1,elbow-2,2,2,face);
            if(armor){patch(a-3,neck-2,7,2,0x4a4858);patch(a-2,neck-1,5,1,trim);}
        }
        // Hair, brow and jaw are deliberately asymmetrical in profile.
        bead(0,nose+1,6,6,ink);bead(-1,nose+2,5,5,dark);
        bead(-1,nose+3,5,4,hair);
        bead(1,nose,5,4,skin);bead(2,nose+1,4,4,face);
        patch(-4,nose-1,2,4,hair);patch(-5,nose,2,2,skin);
        patch(6,nose-1,1,2,skin);pin(6,nose,face);
        int eyes=std::fmod(time+id*.28f,4.1f)<.13f?1:2;
        for(int z:{0,4}){
            patch(z,nose,1,eyes,ink);patch(z-1,nose+2,2,1,dark);
            if(eyes==2)pin(z+1,nose+1,0xffebc9);
        }
        patch(2,nose-2,2,1,0x803945);
        for(int i=-5;i<=5;i++){
            int h=2+(i<0?std::abs(i)/2:0);
            patch(i,nose+4-h/2,1,h,hair);
            if(i%3!=0)pin(i,nose+6-std::abs(i)/3,hairShine);
        }
        if(beard){
            for(int i=-4;i<=5;i++){
                int h=std::max(1,(id==9?12:8)-std::abs(i-2));
                patch(i,nose-h-2,1,h,dark);patch(i,nose-h,1,h-1,hair);
                if(i%3==0)patch(i,nose-h+1,1,h-2,hairShine);
            }
            patch(1,nose-3,3,1,ink);
        }
        if(hood){
            for(int d:{-1,1})for(int i=0;i<8;i++){
                int a=d*(7-i/2);
                patch(a-1,nose+i,3,2,coat);pin(a-d,nose+i,lit);
                thread(d*6,nose,d*8,neck-6,low);
            }
            patch(-4,nose+7,8,2,coat);patch(-2,nose+9,4,1,lit);
            if(id==12||id==19){
                patch(-4,nose,11,3,0xc8bda3);patch(-5,nose+2,11,1,0xf4e2bd);
                pin(1,nose+1,0xa56352);
            }
        }
        if(!beard){
            patch(-6,neck-1,12,3,low);patch(-6,neck,11,1,lit);
            thread(-4,neck,0,neck-3,trim);thread(4,neck,1,neck-3,trim);
            bead(1,neck-3,1,1,ghost?White:0x73ccbd);
        }
        if(!gear)return;
        int h=11+swing;
        // Occupational marks have different shapes at 1x and readable
        // silhouettes in dialogue portraits.
        switch(id){
        case 0: // Adi, red head cloth and a steaming copper bowl.
            bead(-6,nose+6,4,4,dark);bead(-6,nose+6,3,3,hair);
            patch(-5,nose+5,11,2,0xbe4d48);pin(-5,nose+6,trim);
            bead(9,h,6,3,0x753e27);patch(3,h+1,13,2,0xcf7740);patch(4,h+2,10,1,0xffd08a);
            for(int i=0;i<7;i++)pin(11+int(std::sin(time*3+i)),h+4+i,0xc2a18a);
            thread(13,h+1,16,h+8,0xf3ba73);break;
        case 1:case 14:
            patch(-7,nose+5,14,2,low);patch(-5,nose+7,9,2,coat);
            patch(10,0,2,34,0x88523c);patch(10,0,1,34,trim);
            for(int j=1;j<33;j+=3)patch(11,j,j%2?3:2,1,0xf1cc8c);
            thread(11,31,15,28,White);bead(15,27,2,2,Teal);break;
        case 2:case 16:
            for(int d:{-1,1}){
                thread(d*3,nose+5,d*9,nose+12,0x996c40);
                thread(d*7,nose+9,d*6,nose+13,0x708a4d);bead(d*9,nose+10,2,1,0x91ad63);
                bead(d*4,nose+6,2,2,0xda6c74);pin(d*4,nose+6,trim);
            }
            patch(6,h,8,7,0x9b593d);patch(5,h+6,10,2,0xd48a4d);
            thread(10,h+6,11,h+14,0xb5d76d);bead(13,h+11,2,1,0x84b455);break;
        case 3:case 10:
            for(int i:{0,5}){
                bead(i,nose+1,2,2,trim);patch(i-1,nose,3,3,0x383343);pin(i-1,nose+2,White);
            }
            if(id==10){bead(-1,nose+8,4,3,hair);thread(-8,nose+10,5,nose+6,trim);}
            else{thread(-4,nose+2,-8,nose+10,Gold);patch(-8,nose+8,2,4,White);}
            patch(1,h,11,7,ink);patch(2,h+1,9,6,0xddc798);patch(6,h+1,1,6,0x97624b);
            for(int j=2;j<6;j+=2){patch(3,h+j,2,1,0x77645b);patch(8,h+j,2,1,0x645756);}
            break;
        case 4:case 13:case 17:
            bead(0,nose+6,6,3,0x626674);patch(-7,nose+4,15,2,0x363846);patch(-6,nose+5,13,1,trim);
            thread(0,nose+8,-6,nose+12,coat);thread(-6,nose+12,-10,nose+10,lit);
            patch(-5,neck,11,2,0xb83b3d);thread(-5,neck+1,-14,neck+swing+1,0xd25842);
            break;
        case 5:case 18:
            patch(-5,nose+3,12,3,0x714438);bead(2,nose+5,3,3,ink);bead(2,nose+5,2,2,trim);pin(2,nose+5,White);
            patch(9,h-6,7,9,ink);patch(10,h-5,5,6,0xec7739);patch(11,h-4,2,4,0xffed96);
            thread(9,h,7,h+2,brass());patch(9,h+2,7,1,trim);
            r.glow(x+12*f*s,y-(h-2)*s,16*s,0xffaf49,.36f);break;
        case 6:case 15:
            for(int d:{-1,1}){bead(d*6,nose+6,3,3,dark);patch(d*6-2,nose+6,5,1,trim);}
            thread(8,h,14,h+11,0xf1dfb3);
            for(int k=-6;k<=6;k++){
                int w=(6-std::abs(k))*2/3;
                patch(14-w,h+17+k,w+1,1,0xa34554);patch(15,h+17+k,w,1,trim);
            }
            thread(14,h+11,17,h+5,0x75a5cc);break;
        case 7:case 12:
            thread(9,h,12,29,0xad956e);
            patch(10,26,6,3,trim);patch(11,29,4,6,0xe4cdaf);bead(13,37,1,2,Teal);
            for(int j=1;j<=5;j++)thread(-4,neck-j*3,-8+j,neck-j*3-2,lit);
            break;
        case 8:
            for(int d:{-1,1}){thread(3*d,nose+5,7*d,nose+11,0xbeb197);thread(7*d,nose+11,8*d,nose+7,hair);}
            patch(-5,nose+1,7,1,ink);patch(-2,nose-1,4,4,ink);
            for(int i=-6;i<=6;i+=2)patch(i,neck-i%3,2,3,0xd4b789);
            thread(7,h,14,h-5,0xe7bc83);thread(14,h-5,10,0,0xc3996a);break;
        default:
            if(id==11){
                for(int d:{-1,1}){thread(-4,nose+4,-8,nose+4+d*3,0xeb5b53);pin(-9,nose+4+d*3,Gold);}
                thread(7,h,13,h+5,trim);bead(13,h+5,2,2,trim);pin(13,h+5,Ink);
                patch(7,h,1,3,trim);patch(9,h+2,1,3,trim);
            }else{
                patch(11,h-7,2,10,brass());bead(12,h+6,5,7,trim);bead(12,h+6,4,6,0x344969);
                thread(9,h+3,14,h+9,Teal);pin(13,h+10,White);
            }
        }
    }
    static constexpr C brass(){return 0xa97946;}
};
void witnessSprite(Renderer&r,int x,int y,int id,float t,int scale=1,bool echo=false,int facing=1){
    Figure person{r,x,y,scale,facing};person.person(std::clamp(id,0,11),t,echo);
}
void familiarSprite(Renderer&r,int x,int y,int id,float time,int s=1,int f=1){
    if(id<0||id>=12)return;
    Figure a{r,x,y,s,f};
    using C=uint32_t;
    const C hues[]={0xe6b26b,0x5cccc0,0x9bc55d,0x9bb6ed,0xd39a56,0xf17237,0x68b4ed,0xc18ee3,0xd7edcf,0x81ceea,0xe9c773,0xe58766};
    C c=hues[id],line=0x130f20,low=mix(c,line,.52f);
    int beat=int(2*std::sin(time*6+id));
    if(id==0||id==8){
        a.bead(0,6,7,4,line);a.bead(0,6,6,3,low);a.patch(-5,7,9,2,c);
        for(int d:{-1,1}){
            int u=d*4;
            a.patch(u-1,1,3,5,line);a.patch(u-1,2,2,4,c);
            a.patch(u-1,1,3,2,id?low:0xcf4442);a.patch(u-1,0,4,1,line);
        }
        a.thread(-6,6,-10,9+beat,c);a.thread(-7,6,-11,9+beat,low);
        a.thread(-11,9+beat,-10,11+beat,White);
        a.bead(5,10,5,5,line);a.bead(5,10,4,4,c);a.patch(7,8,5,2,0xffe0ad);a.patch(10,9,2,2,line);
        a.patch(6,11,2,2,line);a.pin(7,12,White);
        if(id==8){
            for(int d:{-1,1}){
                int b=5+d*3;
                a.thread(b,13,b+d*2,18,0xe8cc87);a.thread(b+d,16,b+4*d,17,0xe8cc87);
                a.pin(b+2*d,19,White);
            }
        }else{a.bead(2,11,2,4,0x542d29);a.thread(2,14,4,16,c);a.patch(5,6,3,1,0xe24837);}
        return;
    }
    if(id==2){
        a.bead(0,5,5,5,line);a.bead(0,5,4,4,c);a.patch(-2,5,1,2,line);a.patch(2,5,1,2,line);
        a.thread(0,9,beat,13,c);a.bead(4+beat,13,3,1,0xbfe067);a.bead(-3+beat,14,3,2,0x5f9d43);
        for(int d:{-1,1})a.thread(d*3,3,d*7,4+d*beat,low);
        return;
    }
    if(id==4){
        a.patch(-4,1,12,4,line);a.patch(-4,4,7,8,low);a.patch(-5,10,9,2,c);a.patch(-3,3,9,2,c);
        for(int i=0;i<4;i++)a.thread(-3,7-i, -10,11-i*2+beat,0xf8cd85);
        a.jewel(1,7,c);return;
    }
    if(id==7||id==11){
        for(int d:{-1,1}){
            int h=6+d*beat;
            a.bead(d*5,8+beat,4,h,line);a.bead(5*d,8+beat,3,h-1,id==11&&d<0?Teal:c);
            a.bead(5*d,9+beat,2,2,low);a.pin(6*d,10+beat,White);
            a.thread(0,10,d*3,15,Gold);
        }
        a.patch(-1,4,3,7,line);a.patch(0,5,1,5,Gold);return;
    }
    bool bird=id==3||id==10;
    a.bead(1,6,8,5,line);a.bead(1,6,7,4,low);a.bead(1,7,7,3,c);
    a.patch(2,3,5,2,0xffe6b8);a.patch(5,7,2,2,line);a.pin(6,8,White);
    if(bird){
        for(int i=0;i<5;i++)a.thread(1,6,-7+i,13-i+beat,i%2?low:c);
        a.thread(-5,6,-11,3+beat,c);a.thread(-5,5,-11,1+beat,low);
        a.patch(8,7,4,1,Gold);a.patch(8,6,2,1,Gold);
        if(id==10)a.bead(10,5,2,2,Gold);
    }else{
        for(int j=-3;j<=3;j++)a.thread(-6,6,-10,6+beat+j,j<0?low:c);
        for(int j=-2;j<=2;j++)a.thread(1+j,6,beat+j,2,low);
        if(id==5){for(int k=-5;k<4;k+=3)a.thread(k,9,k+beat,12,Gold);a.jewel(-11,7+beat,0xffcd73);}
        if(id==6){a.thread(3,9,2,13,c);a.pin(4,14+beat,White);a.pin(-1,14-beat,White);}
        if(id==9)a.jewel(-3,7,White);
        if(id==1)a.thread(1,10,1,14,Gold);
    }
}

// A companion is still on the road in Matter. The smith carries a sign
// of its promise through the Veil, with a different mark for each friend.
void bondMark(Renderer&r,int x,int y,int id,float time,int s=1,int f=1){
    if(id<0||id>=12)return;
    constexpr uint32_t glow[]={0xf87862,0x8af8df,0xc8f380,0x9dbbfa,0xffc573,0xff8853,
        0x78ccff,0xd79df6,0xd5f4d8,0x65e1fb,0xffcf68,0xed9681};
    uint32_t c=glow[id],p=mix(c,0xcefffa,.73f),edge=mix(c,0x1c2f6e,.41f);
    int h=y-10*s-int(1.5f*s*std::sin(time*3+id));
    Figure a{r,x,h,s,f};
    r.glow(x,h,23*s,c,.26f);
    for(int j=0;j<2;j++)for(int u=2;u<18;u++){
        int k=int((3+u*.13f)*std::sin((u+time*14)*.29f+j*3.14f));
        a.pin(-u,k,mix(edge,0x26224e,u*.043f));
    }
    diamond(r,x,h,10*s,0x0e1430);diamond(r,x,h,9*s,edge);
    diamond(r,x,h,8*s,0x142644);
    for(int d:{-1,1}){
        a.pin(d*9,0,p);a.pin(0,d*9,c);
        a.pin(d*12,2,d==1?c:p);
        a.thread(d*6,5,d*3,8,c);
        a.thread(-d*6,-5,-d*3,-8,edge);
    }
    switch(id){
    case 0:
        a.bead(0,-2,3,2,c);a.pin(0,-1,p);
        for(int i:{-4,-1,1,4})a.patch(i-1,std::abs(i)==4?0:2,2,2,p);
        break;
    case 2:
        a.thread(0,-4,0,3,p);a.bead(-2,1,2,1,c);a.bead(2,3,2,1,c);
        a.thread(-3,-4,3,-4,c);break;
    case 4:
        a.thread(-1,4,-1,-3,p);a.patch(-1,-3,5,2,c);
        for(int i:{0,2})a.thread(-1,i,-5,2+i,c);
        break;
    case 5:
        a.thread(-4,0,-1,4,c);a.thread(-1,4,0,0,c);a.thread(3,3,4,-2,c);
        a.bead(0,-2,3,2,c);a.bead(1,-1,1,2,p);break;
    case 3:case 10:
        for(int d:{-1,1}){
            a.thread(0,-2,d*4,3,c);a.thread(0,-3,d*5,1,p);
            a.thread(0,-4,d*3,-2,c);
        }
        if(id==10)a.jewel(0,2,Gold);
        break;
    case 7:case 11:
        for(int d:{-1,1}){
            a.bead(d*3,1,2,2,id==11&&d<0?Teal:c);
            a.bead(d*2,-2,1,2,id==11&&d<0?Teal:c);a.pin(d*4,2,p);
        }
        a.thread(0,-2,0,3,p);break;
    case 8:
        for(int d:{-1,1}){
            a.thread(0,-4,d*4,2,p);a.thread(d*2,0,d*2,4,c);a.thread(d*3,0,d*5,0,c);
        }
        break;
    case 9:
        a.bead(0,0,5,2,c);a.bead(0,0,2,2,Ink);a.jewel(0,1,p);break;
    default:
        for(int d:{-1,1}){
            a.thread(-2,0,0,d*3,c);a.thread(0,d*3,5,0,p);
            a.thread(-2,0,-5,d*2,c);a.pin(2,0,c);
        }
        if(id==6)a.jewel(0,4,White);
        if(id==1)a.thread(-1,-4,2,-4,Gold);
        break;
    }
}

void bridgeGuest(Renderer&r,int x,int y,int gate,float t,int f){
    Figure a{r,x,y,1,f};
    a.person(gate==0?2:6,t,false,false);
    if(gate==0){
        a.patch(-6,27,13,2,0xcc5241);a.patch(-4,29,8,2,0xe6b162);
        a.thread(6,9,10,27,0xa9764e);a.thread(7,9,11,27,0xd49a5b);
        a.patch(6,25,11,5,Ink);a.patch(7,26,9,3,0x949b9c);a.patch(8,28,7,1,White);
        a.patch(-6,8,11,2,0xaa5842);a.patch(-2,8,3,2,Gold);
    }else{
        a.thread(-5,29,-9,11,0xaed2de);a.thread(-4,29,-8,12,0x4b828e);
        for(int j=0;j<4;j++){
            int h=9+j*3;
            a.patch(j*3,10,3,h,Ink);a.patch(j*3,11,2,h-2,0xc98a46);
            a.pin(j*3,h+9,0xffefcd);
        }
        a.patch(0,14,12,2,0x9e4742);
    }
}
