// Keep the cast recognisable at conversation scale and street scale.
// Details changed by a delivered letter are persistent in both views.
struct LocalPortrait:Figure {
    const Game& g;
    int id;
    bool returned;
    float t;
    static constexpr C rim=0xd3a05f,low=0x182032,gold=0xe9bf75,red=0xde5f50,cloth=0x6a3946,
        shadow=0x111220,china=0xddd9bc,glaze=0x99a4a0,white=0xfff2d6,blue=0x446179;
    LocalPortrait(Renderer& rr,const Game& world,int X,int Y,int who,int size):
        Figure{rr,X,Y,size,1},g(world),id(who),returned(g.save.funerals.relayed&(1<<who)),t(g.reducedMotion?2:g.time){}
    void rivet(int u,int z){
        bead(u,z,2,2,shadow);bead(u,z,1,1,rim);pin(u,z,gold);
    }
    void porcelain(){
        const C soot=0x51364a,flame=0xfb8146;
        int h=23+int(std::sin(1.9f*t)>.6f);
        // The old vessel is too heavy to walk. The written knock lights
        // the two coals in the ribs, and a third one answers in the mask.
        bead(0,2,14,2,shadow);patch(-11,1,23,1,soot);
        patch(-5,4,12,17,shadow);patch(-4,7,10,11,blue);
        for(int d:{-1,1}){
            int u=d*8;
            // Wide folded knees, with brass pins and fired white guards.
            bead(u,5,6,4,shadow);bead(u,5,5,3,glaze);bead(u,6,5,2,china);
            patch(u-4,5,6,1,rim);pin(u+3,6,white);
            thread(u,6,d*4,2,blue);
            patch(u-2,10,5,11,shadow);
            patch(u-1,11,3,9,glaze);patch(u,13,1,6,white);
            bead(d*6,18,5,4,shadow);bead(d*6,18,4,3,glaze);
            bead(d*6,19,4,2,china);patch(d*6-2,20,5,1,white);
            rivet(u,17);rivet(u,10);
            thread(d*8,19,d*11,22,blue);pin(d*9,21,gold);
        }
        bead(0,14,7,7,shadow);bead(0,14,6,6,rim);bead(0,14,5,5,0x76352b);
        for(int k=-3;k<=3;k++){
            int height=4+int(2*std::sin(t*5+k*2));
            patch(k,11,1,height,flame);
            pin(k,11,white);
        }
        for(int k:{-3,0,3})patch(k,10,1,9,soot);
        patch(-5,17,11,1,gold);patch(-6,9,13,2,blue);patch(-6,10,12,1,china);
        r.glow(x,y-13*s,10*s,flame,.28f);
        // The damaged right thumb used to catch on the firebox door.
        for(int d:{-1,1}){
            int u=d*6,v=d<0?7:8;
            bead(u,v,4,3,shadow);patch(u-3,v-1,7,3,china);
            for(int j:{-2,0,2}){patch(u+j,v-2,1,3,glaze);pin(u+j,v-1,white);}
            if(d<0||returned){
                patch(u-3*d-1,v+1,3,2,white);pin(u-3*d,v+1,d>0?gold:glaze);
            }else pin(u-2,v+1,shadow);
        }
        if(returned){thread(4,6,7,9,gold);pin(5,8,white);}
        // Hollow porcelain mask, cobalt glaze and a mended crack through
        // one empty eye. No human face behind it.
        patch(-4,20,10,4,shadow);patch(-3,20,8,3,rim);
        for(int d:{-1,1}){
            int u=d*7;
            patch(u-1,h+1,3,8,shadow);patch(u,h+3,1,5,rim);
            rivet(u,h+4);
        }
        bead(0,h+5,7,7,shadow);bead(0,h+5,6,6,glaze);
        bead(1,h+6,5,5,china);patch(-3,h,8,5,glaze);
        patch(-2,h,6,5,china);patch(-2,h+10,6,1,white);
        for(int d:{-1,1}){
            int u=1+3*d;
            patch(u-1,h+4,3,2,low);patch(u,h+3,1,4,low);
            pin(u,h+4,flame);pin(u,h+5,white);
            pin(u,h+2,blue);
        }
        patch(-4,h+8,10,1,blue);pin(1,h+8,gold);
        thread(-1,h+10,-3,h+8,rim);thread(-3,h+8,-1,h+6,rim);
        patch(0,h+1,3,1,blue);pin(-3,h+3,rim);pin(-4,h+4,rim);
        patch(-5,h+11,11,2,shadow);patch(-4,h+12,9,1,gold);
        gemKey(0,h+13);
        for(int j=0;j<4;j++){
            int b=(int(t*9)+j*3)%10;
            pin(-9+(j%2)*18+int(std::sin(t+b*.54f)),23+b,j%2?flame:rim);
        }
    }
    void gemKey(int u,int z){
        thread(u-3,z,u,z+3,rim);thread(u+3,z,u,z+3,gold);
        pin(u,z+1,0xfa8445);pin(u,z+3,white);
    }
    void gardener(){
        C moss=0x526847,leaf=0x9baa56,dark=0x2b3729,wood=0x6d4735,bark=0xa96e41;
        int h=24+int(std::sin(t*1.8f)>.3f);
        // Orun kneels over a hand-sized grave, leaning on the old spade.
        bead(-3,4,12,5,shadow);bead(-4,4,10,4,wood);patch(-12,2,7,2,bark);
        bead(4,6,7,6,dark);bead(5,7,6,4,moss);
        bead(-1,14,11,11,shadow);bead(-1,14,10,10,dark);
        for(int j=-8;j<8;j++){
            int z=3+hash(j,31)%6;
            patch(j,z,1,19-z,j%3?wood:bark);
            if(j%3)pin(j,z-1,moss);
            if(hash(3,j)%3)thread(j,z+5,j+2,z,0x4c302d);
        }
        for(int d:{-1,1}){
            bead(8*d,17,5,5,shadow);bead(8*d,18,5,4,moss);
            bead(9*d,19,4,2,leaf);thread(4*d,21,9*d,15,wood);
            for(int j=0;j<3;j++)thread((6+j)*d,18-j,(6+j)*d,15-j,bark);
            bead(8*d,11,3,4,dark);bead(8*d,10,2,4,wood);
            patch(8*d-1,7,1,5,bark);pin(9*d,8,leaf);
        }
        thread(11,3,14,31,shadow);thread(12,3,15,31,bark);thread(11,4,14,31,rim);
        patch(12,30,5,2,rim);patch(10,5,4,2,low);
        thread(8,10,11,9,wood);patch(10,9,3,2,bark);
        for(int k=0;k<6;k++)patch(12-k/2,1+k,1+k,1,k%2?blue:glaze);
        patch(9,6,7,1,rim);
        bead(-2,h+2,9,9,shadow);bead(-2,h+2,8,8,wood);
        for(int d:{-1,1}){
            int u=d>0?6:-9;
            thread(u,h+3,u-d*2,h+8,bark);
            thread(u,h+4,u+d*3,h+11,bark);thread(u+d*3,h+11,u+d,h+14,wood);
            thread(u+d*3,h+10,u+d*5,h+12,rim);
            for(int k:{3,7,9}){
                int a=u+d*(k/4),b=h+k;
                bead(a,b,2,1,k%3?moss:leaf);pin(a+1,b,leaf);
            }
            if(returned){bead(u+d*2,h+11,2,1,white);pin(u+d*2,h+11,Gold);}
        }
        // A bone mask pinned to the outermost layer of bark.
        bead(0,h+1,6,6,shadow);bead(0,h+1,5,5,glaze);bead(1,h+2,4,4,china);
        patch(-2,h-5,6,5,china);patch(0,h-6,3,4,glaze);
        for(int d:{-1,1}){
            int u=1+d*3;bead(u,h+1,2,2,low);pin(u,h+1,0xd8f78a);
            thread(u,h+4,u+d*2,h+6,white);
        }
        pin(1,h-2,shadow);pin(1,h-3,wood);thread(0,h+2,-2,h+6,rim);
        thread(-5,h+4,4,h+4,dark);bead(-5,h+6,2,1,leaf);
        if(!returned){thread(-8,12,-5,4,china);thread(-7,12,-4,4,glaze);}
        for(int j=0;j<5;j++){int u=-12+int(hash(j,4)%16);thread(u,1,u+1,4+j%3,moss);pin(u+1,4+j%3,j?leaf:china);}
    }
    void draw(){
        float dx=g.player.x-(x+int(g.cameraX));
        inRealm(g.spirit,dx<0?-1:1,std::abs(dx)<74&&std::abs(g.player.y-(y+int(g.cameraY)))<46);
    }
    void inRealm(bool spirit,int dir=1,bool watching=false){
        if(!spirit){
            if(id==4){gardener();return;}
            if(id==5){porcelain();return;}
            if(veil::shade(id)){
                anchorProp(r,x,y,id,s,t);
                if(id==3){
                    for(int j=0;j<(returned?5:2);j++){
                        int u=j*3-6,h=22-j%3*2+int(2*std::sin(t*1.5f+j));
                        patch(u,h,2,1,china);patch(u+1,h,1,4,returned?gold:glaze);
                    }
                }else if(id==6){
                    bead(-3,19,2,2,shadow);bead(-3,19,1,1,gold);
                    bead(4,15,2,2,shadow);bead(4,15,1,1,gold);
                    if(returned)thread(12,17,16,13,white);
                }else if(id==7){
                    int v=29-int(std::fmod(t*8,19.f));
                    thread(-2,v,0,v-2,returned?gold:Teal);pin(0,v-3,white);
                    thread(9,2,13,6,china);patch(8,1,3,2,0x995f3c);
                }
                return;
            }
        }
        QuayResident(r,g,x,y,s,dir,id,spirit,watching).paint();
    }
};
