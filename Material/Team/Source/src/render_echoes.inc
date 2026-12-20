// Identities 0..7 live at the mainland anchors, 12..23 testify on the
// ward chairs and 24..26 have no mainland anchor. Reuse the very same
// lost individual wherever there is a second thread of their story.
constexpr int graftVoice[]={24,1,25,23,26,5,0,27};
constexpr int witnessBase=12;

void tradeMark(Figure a,int j,float t,uint32_t rim,uint32_t dim){
    using C=uint32_t;
    constexpr C indigo=0x251f44,pearl=0xf4f5da,red=0xfa7660,bronze=0xd48b54;
    int swing=int(std::round(1.4f*std::sin(1.8f*t+j)));
    int h=12+swing;
    switch(j){
    case 12:{ // Tao's soup ladle and two copper bands on the handle.
        a.bead(-6,32,4,3,dim);a.thread(-8,31,2,34,rim);
        a.patch(-7,30,12,2,rim);a.patch(-4,31,3,1,pearl);
        a.thread(7,h,13,29,bronze);a.thread(8,h,14,29,Gold);
        for(int d:{17,20})a.patch(7+(d-h)/3,d,3,1,rim);
        a.bead(14,29,3,3,bronze);a.bead(14,30,2,2,indigo);
        a.thread(12,28,14,27,pearl);a.pin(16,30,pearl);
        a.thread(-5,18,5,12,rim);a.thread(5,12,2,4,dim);
        break;
    }
    case 13:{ // Du's two severed cables.
        a.bead(0,31,6,3,dim);a.patch(-8,29,16,2,rim);
        a.patch(-4,31,3,2,Gold);a.jewel(1,32,pearl);
        for(int d:{-1,1}){
            int u=d*9;
            for(int k=0;k<8;k++){
                int y=4+k,x=u+d*((k+swing+3)%3==0);
                a.patch(x,y,2,1,bronze);a.pin(x,y,k%2?Gold:rim);
            }
            a.thread(u,4,u+2*d,1,rim);a.thread(u+1,4,u+1,1,Gold);
        }
        for(int y=10;y<=17;y+=3)a.patch(-6,y,13,1,dim);
        a.thread(6,18,12,26,rim);a.thread(12,26,15,26,rim);a.thread(12,26,11,29,rim);
        break;
    }
    case 14:{ // Chun tore up her own red apron.
        a.patch(-6,29,13,5,rim);a.patch(-7,30,2,3,pearl);a.patch(4,31,1,2,red);
        a.thread(-5,17,2,10,red);a.thread(5,17,2,10,pearl);
        for(int i=-3;i<=4;i++){
            int y=7+(i+3)%3;C c=i<0?0xa84e65:red;
            a.patch(i,y,1,13-y,c);if(i%3==0)a.pin(i,12,pearl);
        }
        a.thread(6,h+1,12,h-2,rim);
        for(int i=0;i<4;i++)a.thread(10+i,h,11+i+swing,4,i%2?red:0xbd4155);
        break;
    }
    case 15:{ // A compositor's loupe above two mismatched letters.
        for(int i:{0,5}){a.bead(i,26,2,2,Gold);a.bead(i,26,1,1,dim);a.pin(i-1,27,pearl);}
        a.thread(-7,13,-14,26,bronze);a.thread(-13,25,-10,26,rim);
        for(int k=0;k<2;k++){
            int u=3+k*6,v=10+k;
            a.patch(u,v,6,8,rim);a.patch(u+1,v+1,4,6,indigo);
            a.patch(u+2,v+3,2,1,pearl);a.pin(u+1,v+5,Gold);
        }
        a.thread(11,19,15,25,dim);a.bead(14,25,3,3,Gold);a.bead(14,25,2,2,indigo);a.pin(13,26,rim);
        break;
    }
    case 16:{ // Patrol white, made from an old shirt.
        a.patch(-7,29,14,2,rim);a.bead(0,32,5,2,dim);a.pin(0,34,pearl);
        a.thread(-8,1,-8,36,bronze);a.thread(-7,2,-7,36,rim);
        for(int i=0;i<9;i++){
            int u=-8-i,v=34+int(1.9f*std::sin(t*3+i*.42f));
            a.patch(u,v-6,1,6,0xcdede4);a.pin(u,v,pearl);
            if(i==3||i==6)a.pin(u,v-4,dim);
        }
        a.thread(-9,15,-16,19,red);a.thread(-1,15,7,9,bronze);
        break;
    }
    case 17:{ // Enamel kettle, cinder marks.
        a.patch(-6,27,13,3,dim);a.patch(-6,29,12,1,rim);
        a.bead(-3,29,2,2,Gold);a.pin(-3,29,pearl);
        a.bead(10,h-4,5,4,dim);a.patch(6,h-6,8,4,rim);
        a.patch(5,h-3,10,1,pearl);a.patch(6,h-5,8,1,bronze);
        a.thread(13,h-4,17,h,pearl);a.thread(7,h-2,9,h+3,rim);a.thread(9,h+3,14,h-2,rim);
        for(int k=0;k<6;k++)a.pin(16+int(std::sin(4*t+k*.61f)*1.7f),h+3+k,rim);
        break;
    }
    case 18:{ // Signal cord wrapped over a bobbin.
        for(int k=0;k<5;k++)a.bead(-6-k/2,28-k*3,2,2,k==3?Gold:dim);
        a.patch(-1,31,8,1,rim);
        for(int off:{-2,3})a.patch(7,h+off,7,1,bronze);
        a.patch(8,h-1,5,4,0xef8272);
        for(int i=0;i<16;i++)a.pin(11-i,h-2+int(3*std::sin(-i*.2f+t*.81f)),red);
        for(int i=0;i<2;i++)a.thread(-10,17+i*4,-7,11+i*4,rim);
        break;
    }
    case 19:{ // Pallbearer's storm lantern.
        a.patch(-8,28,15,2,rim);a.bead(-1,32,6,2,dim);
        a.thread(-8,27,-3,19,dim);a.thread(6,28,6,18,dim);
        a.thread(7,h,12,h+7,rim);a.thread(12,h+7,15,h,rim);
        a.patch(8,h-9,9,10,indigo);a.patch(9,h-8,7,8,bronze);
        for(int k=0;k<7;k++)a.pin(10+(k*2)%5,h-2-k/3*2,pearl);
        a.patch(8,h,9,1,Gold);a.patch(9,h-10,7,2,Gold);a.jewel(12,h-5,Gold);
        break;
    }
    case 20:{
        a.thread(-7,30,-14,34,dim);a.thread(-12,33,-10,37,rim);
        a.thread(-3,19,2,13,rim);a.thread(6,19,2,13,rim);a.bead(2,13,1,2,Gold);
        a.patch(8,h-5,5,6,0xa44052);a.patch(7,h,6,2,pearl);
        a.bead(12,h-6,4,2,red);a.patch(12,h-7,3,1,0xffb376);a.pin(8,h-5,pearl);
        break;
    }
    case 21:{
        a.bead(-1,28,7,2,dim);a.patch(-5,26,13,1,rim);a.pin(7,26,Gold);
        a.thread(9,h,14,h+5,rim);a.bead(13,h+8,4,5,bronze);a.bead(13,h+8,3,4,dim);
        a.thread(11,h+7,14,h+10,pearl);
        a.patch(-10,h-2,6,7,bronze);
        for(int i=0;i<4;i++)a.patch(-11+i*2,h+2,1,i==2?6:4,Gold);
        a.patch(-11,h-3,8,1,pearl);break;
    }
    case 22:{
        a.bead(-5,31,4,4,dim);a.thread(-7,33,4,29,Gold);
        a.thread(7,h,11,h+6,red);a.thread(11,h+6,14,h+3,red);a.thread(14,h+3,10,h-1,red);
        a.bead(11,h-4,4,4,bronze);a.bead(11,h-4,3,3,Gold);
        for(int i=0;i<7;i++)a.patch(11+i%2,h-i-1,5,1,indigo);
        a.pin(9,h-2,pearl);a.pin(10,h-4,indigo);break;
    }
    case 23:{ // He repeats three flashes on his little brass mirror.
        a.thread(-6,26,5,29,0xf6aa5f);
        for(int d:{-1,1}){
            a.thread(-5,27,-10,28+d*3,red);a.pin(-11,29+d*3,Gold);
        }
        a.patch(-2,19,9,2,dim);a.thread(-4,18,-12,16+swing,red);
        a.thread(-4,18,-14,17+swing,0xd14a4c);
        a.bead(11,h+3,5,6,bronze);a.bead(11,h+3,4,5,indigo);
        a.bead(11,h+3,3,4,dim);a.thread(9,h+1,13,h+5,pearl);
        int moment=int(t*10)%38;
        if(moment<15&&moment%5<2){
            a.jewel(11,h+3,pearl);a.thread(17,h+4,20,h+5,rim);a.pin(14,h+9,Gold);
            a.r.glow(a.x+11*a.s,a.y-a.s*(h+3),11*a.s,Gold,.52f);
        }
        break;
    }
    case 24:{ // Yan Ke's floured hands.
        a.bead(-1,32,6,4,rim);
        for(int i:{-5,0,5})a.bead(i,33+(i==0),3,2,pearl);
        a.patch(-6,29,12,2,red);a.pin(-3,30,Gold);
        a.bead(7,h,8,4,bronze);a.bead(6,h+1,7,3,0xe0a561);
        for(int i:{2,6,10})a.thread(i,h+1,i+2,h+3,pearl);
        for(int i=0;i<10;i++)a.pin((i*7)%14-7,7+(i*3)%10,pearl);
        break;
    }
    case 25:{ // Miro's oar, with the old brass fare tag.
        a.patch(-8,29,16,2,rim);
        for(int i=-8;i<=8;i++)a.thread(i,30,i,34-std::abs(i)/2,dim);
        a.thread(-1,35,8,30,Gold);
        a.thread(-13,38,14,2,bronze);a.thread(-12,38,15,2,rim);
        for(int i=-2;i<=2;i++)a.thread(-13+i,38,-8+i,30,dim);
        a.thread(-14,38,-9,30,rim);a.thread(-8,18,-13,11,bronze);
        a.patch(-15,7,6,6,bronze);a.patch(-14,9,4,1,Gold);a.pin(-12,11,pearl);break;
    }
    case 26:{ // Qin's wrap and apricot blossom.
        a.thread(-6,29,4,33,pearl);a.thread(-6,28,6,31,rim);
        for(int k=0;k<4;k++)a.bead(-6+k%2*3,30+k/2*3,1,1,0xffbdb0);
        a.pin(-4,31,Gold);
        for(int i=-5;i<10;i++){
            int v=h+3-i/3;a.patch(i,v-5,2,6,dim);a.pin(i,v,rim);
            if(i%4==0)a.thread(i-2,v,i,v-5,pearl);
        }
        a.bead(-6,h+4,4,4,rim);a.bead(-5,h+4,3,2,indigo);a.thread(-7,h+3,-3,h+5,pearl);
        break;
    }
    case 28: // Roadside courier.
        a.thread(-5,18,8,9,bronze);a.patch(5,6,10,7,bronze);a.patch(6,8,8,4,Gold);a.pin(10,9,red);break;
    case 29: // Tracker.
        a.thread(9,3,15,10,rim);a.thread(15,10,15,18,rim);a.thread(15,18,9,26,rim);a.thread(9,3,9,26,bronze);break;
    case 30:
        a.patch(-8,29,16,2,dim);a.thread(-9,0,-9,41,Gold);
        for(int k=0;k<7;k++)a.patch(-16+k,31+k/3,1,5,red);
        break;
    case 31:
        a.thread(7,h,12,h+5,bronze);a.bead(12,h+1,3,4,Gold);a.patch(8,h-3,9,2,bronze);a.pin(12,h-4,pearl);break;
    case 36: // The captain's shoulder is riveted to the clamp.
        for(int d:{-1,1}){
            a.bead(d*7,19,5,4,indigo);a.bead(d*7,19,4,3,dim);a.pin(d*8,20,bronze);
            a.thread(d*3,31,d*8,36,rim);a.pin(d*8,37,Gold);
        }
        a.patch(-8,29,17,2,bronze);a.patch(-5,30,11,1,pearl);
        a.thread(10,6,14,23,bronze);a.bead(14,22,3,4,bronze);a.pin(14,23,pearl);
        break;
    case 37:
        for(int d:{-1,1}){
            a.thread(d*4,32,d*9,17,rim);a.thread(d*9,17,d*12,8+swing,dim);
            a.thread(d*2,30,d*4,36,Gold);a.pin(d*4,37,pearl);
        }
        a.thread(-6,22,7,23,dim);a.patch(8,14,10,7,pearl);
        for(int k:{15,17,19})a.patch(9,k,8,1,indigo);
        a.pin(11,20,bronze);a.pin(15,16,bronze);
        break;
    case 38:
        for(int d:{-1,1}){
            a.thread(d*4,28,d*5,32,bronze);a.pin(d*5,33,rim);
            a.thread(d*4,13,d*7,6,rim);a.pin(d*7,5,pearl);
        }
        a.patch(-5,28,11,1,Gold);a.jewel(0,31,Gold);
        a.patch(-6,15,12,2,0xd86876);a.thread(-6,16,-11,10+swing,red);
        break;
    default:break;
    }
}

// A clockwork memory does not wear its operator's face.
void imprint(Renderer& r,int x,int y,int s,bool punch,float time){
    Figure a{r,x,y,s,1};
    constexpr uint32_t brass=0xbc8257,shadow=0x1a2039;
    int live=int(time*12)%19;
    a.patch(-12,0,25,4,shadow);a.patch(-11,3,23,1,brass);
    a.patch(-9,4,19,13,shadow);a.patch(-8,5,17,10,0x365269);
    for(int i:{-7,7}){a.patch(i,5,1,11,brass);a.pin(i,14,Gold);}
    a.patch(-6,9,13,3,shadow);a.patch(-6,12,13,1,brass);
    a.patch(-3,4,7,6,0xe5c387);a.patch(-2,6,5,1,0x774b53);
    a.bead(0,21,9,9,brass);a.bead(0,21,8,8,shadow);a.bead(0,21,6,6,0x31475e);
    for(int k=0;k<12;k++){
        float b=k*.523599f;
        int u=int(std::round(7*std::cos(b))),v=int(std::round(7*std::sin(b)));
        a.pin(u,21+v,k%3?Teal:Gold);
        if(!punch){
            int d=9+(k+live)%3;
            a.pin(int(std::round(d*std::cos(b))),21+int(std::round(d*std::sin(b))),Teal);
        }
    }
    if(punch){
        a.thread(0,21,int(5*std::cos(live*.33f)),21+int(5*std::sin(live*.33f)),Teal);
        a.thread(0,21,-2,25,Gold);
        a.thread(7,18,13,14,brass);a.thread(13,14,13,26-live/5,Gold);
        a.bead(13,26-live/5,2,2,0xcd6151);
    }else{
        a.bead(0,21,2,3,Teal);a.thread(0,23,0,18,White);
        a.thread(-7,27,-10,34,brass);a.thread(-10,34,-3,32,brass);a.thread(-10,34,-7,27,Gold);
        for(int i=-2;i<=2;i++)a.patch(i-11,35+i,1,4,Teal);
    }
    a.jewel(0,21,Gold);r.glow(x,y-s*21,21*s,Teal,.29f);
}
