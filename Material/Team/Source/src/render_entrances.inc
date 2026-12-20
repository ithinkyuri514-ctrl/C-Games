// A doorway belongs to its parent building. Its leaves swing back with
// distance. The light, stairs, lintel and lock remain anchored to the sill.
struct Threshold {
    using C=uint32_t;
    Renderer& r;
    const Game& g;
    int x,y;
    C lamp,iron,wood,high,low;
    int open;
    Threshold(Renderer& canvas,const Game& game,int u,int v,C color)
      :r(canvas),g(game),x(u),y(v),lamp(g.spirit?mix(color,Teal,.54f):color),
       iron(g.spirit?0x3c4864:0x4d4750),wood(g.spirit?0x403448:0x633731),
       high(g.spirit?0x8caeca:0xb69175),low(0x11111c){
        float d=std::hypot(g.player.x-(x+int(g.cameraX)),g.player.y-(y+int(g.cameraY)));
        open=g.reducedMotion?5:int(10*std::clamp((88-d)/64.f,0.f,1.f));
    }
    void b(int a,int v,int w,int h,C c){r.rect(x+a,y-v-h,w,h,c);}
    void p(int a,int v,C c){r.pixel(x+a,y-v,c);}
    void l(int a,int v,int u,int z,C c){r.line(x+a,y-v,x+u,y-z,c);}
    void dot(int a,int v,int z,C c){r.circle(x+a,y-v,z,c);}
    void gem(int a,int v,int size,C c){diamond(r,x+a,y-v,size,c);}
    void glow(int a,int v,int z,C c,float f){r.glow(x+a,y-v,z,c,f);}
    void ember(int a,int v,int z){
        glow(a,v,z,lamp,.23f);glow(a,v,z/2,lamp,.29f);
        dot(a,v,3,lamp);b(a-1,v-1,2,5,0xfff2ce);
    }
    void lamps(int width,int height){
        for(int d:{-1,1}){
            int u=d*width;
            l(u-d*5,height+10,u,height+11,high);
            l(u,height+11,u,height+2,low);
            b(u-4,height-5,9,10,low);b(u-3,height-4,7,8,wood);
            b(u-2,height-3,5,7,lamp);b(u,height-3,1,8,White);
            b(u-3,height-5,7,1,high);b(u-4,height+4,9,1,high);
            glow(u,height,19,lamp,.29f);
        }
    }
    void arc(int a,int v,int radius,C c,int steps=64){
        for(int j=0;j<steps;j++){
            float angle=j*6.283185f/steps;
            p(a+int(std::round(radius*std::cos(angle))),v+int(std::round(radius*std::sin(angle))),c);
        }
    }
    void trim(int height,bool shut,bool ironDoor=false){
        // Receding stair treads and a glimpse of the room beyond.
        for(int a=-18;a<=18;a++){
            int h=height-10+int(13*std::sqrt(std::max(0.f,1-a*a/324.f)));
            b(a,0,1,h,low);
            if(std::abs(a)>13){b(a,0,1,h-3,std::abs(a)==15?high:iron);continue;}
            int top=height-9+int(8*std::sqrt(std::max(0.f,1-a*a/196.f)));
            b(a,0,1,top,mix(iron,Ink,.74f));
            p(a,top,high);
            if(a%4==0)p(a,top+1,lamp);
        }
        for(int j=0;j<6;j++){
            int width=13-j;
            b(-width,j*3,width*2+1,3,j%2?0x302431:0x211c31);
            l(-width,j*3+2,width,j*3+2,mix(lamp,iron,.3f+.1f*j));
        }
        l(-5,28,-5,34,lamp);l(0,25,0,35,lamp);l(5,27,5,33,lamp);
        glow(0,24,15,lamp,.19f);
        int panel=shut?14:12-open;
        for(int d:{-1,1}){
            for(int j=0;j<panel;j++){
                int u=d*(13-j);
                int h=height-10+int(8*std::sqrt(1-u*u/196.f));
                C mat=ironDoor?iron:wood;
                b(u,1,1,h,j%4?mix(mat,Ink,(j%4)*.11f):low);
                if(j%4==1)b(u,3,1,h-4,mix(mat,high,.26f));
                if((j+1)%4==3)p(u,7+(u*u)%17,high);
                for(int v:{6,22}){p(u,v,low);p(u,v+1,ironDoor?high:iron);if(j%4==2)p(u,v+1,Gold);}
            }
            if(panel>4){int u=d*(16-panel);dot(u,15,2,low);dot(u,16,1,lamp);}
            for(int j=0;j<4;j++)l(13*d,9*j,18*d,9*j+1,low);
            for(int j=0;j<5;j++){
                int u=14*d,v=height-13;
                float a=j*.349f;
                l(int(u*std::cos(a)),v+int(12*std::sin(a)),int((u+5*d)*std::cos(a)),v+int(17*std::sin(a)),low);
            }
        }
        b(-20,-2,41,3,low);b(-19,0,39,2,high);
        if(shut){
            for(int d:{-1,1})for(int j=-16;j<17;j+=2){
                int v=18+j*d/2;
                b(j-1,v-1,3,3,Ink);p(j,v,high);
            }
            b(-4,12,9,9,wood);arc(0,20,3,high);gem(0,17,2,Gold);p(0,16,Ink);
        }else glow(0,7,26,lamp,.085f+.016f*open);
    }
    void tunnel(bool antler,bool wet){
        int radius=antler?32:25;
        for(int j=-radius;j<=radius;j++){
            float q=float(j)/radius;
            int h=int((wet?35:47)*std::sqrt(std::max(0.f,1-q*q)))+
                  int(3*std::sin(j*.29f))+int(hash(j/3,radius)%4);
            C rock=wet?0x234960:0x42353b;
            b(j,0,1,h,rock);b(j,0,1,h-3,mix(rock,Ink,.42f));
            b(j,0,1,h-9-int(hash(j/4,radius)%6),0x0d101a);
            b(j,h-3,1,2,j%5?mix(rock,high,.38f):iron);
            if(!wet&&j%3==0)b(j,h,1,2+int(hash(j,h)%6),0x6d8a4a);
        }
        for(int d:{-1,1})for(int n=0;n<9;n++){
            float a=n*.16f;
            int u=d*int((radius-4)*std::cos(a)),v=5+int((wet?25:36)*std::sin(a));
            int size=3+int(hash(u,v)%5);
            dot(u,v,size,low);dot(u,v+1,size-1,wet?0x2e4956:0x534341);
            l(u-size+2,v,u-1,v+size-1,high);
            if(n%3==1)l(u+2,v,u,v-size,low);
            if(n%4==0)gem(u,v,1,lamp);
        }
        for(int k=0;k<6;k++){
            int u=k-12,v=k*2;
            l(u,v,-u,v+1,mix(iron,lamp,.65f-.1f*k));
        }
        if(wet){
            for(int i=0;i<12;i++){
                int h=(i*17+int(g.time*14))%61;
                int u=int(5*std::sin(i+h*.1f))+i-6;
                arc(u,h,i%3==1?2:1,mix(lamp,iron,.33f));p(u+1,h+1,White);
            }
        }
        if(antler){
            for(int d:{-1,1}){
                for(int j=0;j<30;j++){
                    int a=4+j,bv=39+j/2+(j*j)/61;
                    b(a*d,bv,1,4-j/10,0xceb593);
                    if(j%8==4){
                        l(a*d,bv,(a-4)*d,bv+14-j/4,0xd5cea2);l(a*d,bv,(a+1)*d,bv+4,0x886859);
                    }
                }
            }
            dot(0,42,7,0xb99c81);b(-3,32,7,9,0xe7d7b9);
            for(int d:{-1,1})dot(d*3,42,2,low);
        }
        glow(0,14,27,lamp,.18f);
    }
    void lens(){
        for(int d:{-1,1}){
            l(0,30,17*d,1,low);l(d,31,19*d,1,high);
            b(16*d-3,0,7,3,iron);
        }
        dot(0,32,23,low);dot(0,32,22,iron);arc(0,32,22,Gold,145);
        dot(0,32,18,wood);arc(0,32,17,high,110);
        dot(0,32,15,0x152e49);dot(0,32,12,0x245270);
        for(int i=-12;i<=10;i+=4)l(i,33,i+4,37,mix(0x245270,lamp,.36f));
        for(int n=0;n<16;n++){
            float a=n*.392699f+g.time*.12f;
            gem(int(20*std::cos(a)),32+int(20*std::sin(a)),n%4?1:2,n%4?high:lamp);
        }
        l(-11,41,1,29,0xa6c9eb);l(2,37,8,45,0xd7f5e8);ember(0,32,32);
    }
    void hollow(){
        for(int d:{-1,1}){
            for(int i=0;i<29;i++){
                int u=6+i;
                int a=13+int(9*std::cos(i*.082f)),v=42+i;
                l(a*d,v,d*u,3+(i>19?0:6),i%4?wood:low);
            }
            for(int n=0;n<5;n++){
                l(d*21,24,d*(26+n*5),0,low);l(d*21,23,d*(26+n*5),2,wood);
            }
            for(int j=0;j<4;j++){
                int h=53+j*8;
                l(d*6,h,d*(49-j*7),h+j*4,wood);
                l(d*6,h+2,d*(47-j*7),h+j*4+1,high);
                dot(d*(39-j*7),h+j*4+1,8,0x28433d);
                dot(d*(37-j*7),h+j*4+5,6,0x48634b);
            }
            int u=d*36;l(u,54,u,29,0xc3a687);
            for(int j=0;j<23;j++)b(u+int(std::sin(g.time*2+j*.25f)*2),44-j,5,1,j%6?0xd7d5ac:0xc69579);
        }
        for(int i=-11;i<=11;i++){
            int h=51-std::abs(i)*2-(i*i/33);
            b(i,2,1,h,low);p(i,h+2,lamp);
        }
        for(int h=0;h<32;h+=8)gem(0,h+7,2,lamp);
        glow(0,16,36,lamp,.28f);
    }
    void border(bool bloom){
        for(int d:{-1,1}){
            for(int j=0;j<49;j++){
                int a=d*(16+int(4*std::sin(j*.25f)));
                int z=j<32?a:(a*(49-j))/17;
                b(z-1,j,3,2,0x40402d);p(z,j,0x788055);
                if(j%5==2){
                    l(z,j,z+d*6,j+3,0x59805b);l(z+d*2,j+1,z+d*5,j+3,0x81ac6b);
                    if(bloom||j%9<3){
                        for(int k:{-1,1}){dot(z+k*2,j,1,White);dot(z,j+2*k,1,White);}
                        p(z,j,Gold);
                    }
                }
            }
        }
    }
    void entrance(int i,bool done){
        using M=wake::Mouth;
        int cap=49;
        switch(M(i)){
        case M::Cellar:
            trim(36,false);
            for(int d:{1,-1}){
                b(d*22-5,0,11,27,low);b(d*22-4,2,9,23,wood);
                for(int k=0;k<3;k++){
                    b(d*22-6,8*k+1,13,2,high);
                    dot(d*22,8*k+5,3,0xbf7042);b(d*22-3,8*k+4,7,3,0xd78b4e);l(d*22-1,k*8+6,d*22,k*8+8,Gold);
                }
            }
            lamps(21,34);cap=47;break;
        case M::Den:tunnel(true,false);cap=58;break;
        case M::Drain:tunnel(false,true);cap=44;break;
        case M::Lens:lens();cap=64;break;
        case M::Tree:hollow();cap=53;break;
        case M::Grate:
            trim(43,false,true);
            for(int d:{-1,1}){
                int a=d*22;
                b(a-5,1,11,37,low);b(a-4,1,9,35,0x803e2c);
                for(int j=0;j<5;j++){
                    b(a-5,j*6+3,11,2,iron);b(a-4,j*6+5,9,1,Gold);
                    b(a-2,j*6+6,5,2,0xe26c37);
                }
                b(a-6,35,13,3,high);b(a-4,38,9,4,iron);
                glow(a,19,21,lamp,.27f);
            }
            dot(0,39,8,low);arc(0,39,7,high);arc(0,39,5,lamp);
            for(int n=0;n<3;n++)l(0,39,int(5*std::cos(g.time+n*2.094f)),39+int(5*std::sin(g.time+n*2.094f)),Gold);
            cap=56;break;
        case M::Coffin:
            for(int d:{1,-1}){
                int v=d*(10+open/2);
                for(int j=0;j<45;j++){
                    int n=v+(j>34?45-j:(j*8)/34)*d;
                    l(0,j,n,j,low);p(n,j,high);p(n-d*3,j,iron);
                    if(j>5&&j<39&&(j%5<2))p(n-d*5,j,lamp);
                }
                b(d*20-2,0,5,13,0xe3cca1);ember(d*20,14,16);
            }
            for(int j=-7;j<=7;j++)b(j,5,1,34-std::abs(j),mix(0x332c51,lamp,(j+9)*.035f));
            l(-7,15,7,23,White);l(-6,20,6,27,lamp);l(-3,13,2,16,lamp);
            cap=54;break;
        case M::Bloom:trim(41,false);border(true);cap=56;break;
        }
        int offset=g.reducedMotion?0:int(1.6f*std::sin(g.time*2.2f));
        gem(0,cap+offset,6,Ink);gem(0,cap+offset,5,done?Teal:lamp);
        gem(0,cap+offset,4,Ink);b(-1,cap-2+offset,2,5,done?Teal:White);
        glow(0,cap,14,lamp,.16f);
    }
    void branch(const Object&o){
        bool lock=o.requirement==12&&!g.cleared(g.roomId==0?o.targetRoom:g.roomId);
        lock|=(o.requirement==5&&!g.spirit)||(o.requirement==10&&(!g.spirit||memoryCount(g.save)<8))
           ||(o.requirement==1&&!g.save.bodies[1]);
        int side=g.roomId?g.roomId:o.targetRoom;
        if(side==4&&g.roomId&&o.targetRoom==0&&o.x>800)tunnel(false,false);
        else{
            trim(side==8?44:39,lock,side==11);
            if(side==4||side==6)border(side==6);
            if(side==11)for(int d:{-1,1}){
                for(int i=0;i<3;i++){
                    int u=(20+i*5)*d,h=7+i*4;
                    b(u-1,1,3,h,0xcabba3);ember(u,h+2,16);
                }
                l(-19*d,34,0,58,high);l(-19*d,35,0,59,iron);
            }
        }
        if(side==8){
            dot(0,44,9,Ink);arc(0,44,9,Gold);arc(0,44,6,high);
            for(int j=0;j<3;j++){
                float a=g.time*.7f+j*2.094f;
                gem(int(8*std::sin(a)),44+int(8*std::cos(a)),2,lamp);
            }
        }
        if(side!=11)lamps(22,25);
        if(lock){arc(0,18,4,Gold);b(-4,11,9,8,iron);gem(0,15,2,Gold);}
        else{gem(0,25,2,lamp);glow(0,25,16,lamp,.36f);}
    }
};
