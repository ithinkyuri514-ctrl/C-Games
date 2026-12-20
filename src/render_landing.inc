// After each return the rescuers take their places under their own lamps.
// The boy's boot, the sling and the smith's stiff hands survive the cut.
struct LandingFigure:Figure {
    int id;
    float t;
    static constexpr C ink=0x0c1120,black=0x211a29,rope=0xae744c,back=0x473044,brass=0xe39654,
        gold=0xffce7e,pale=0xffecb1,steel=0x677083,grey=0xb5b8ae;
    void draw(){
        constexpr C coats[]={0xb35035,0x318481,0x7463a0,0x813845,0x925a31,0x345e88};
        constexpr C heads[]={0x632e2b,0x372234,0x482539,0x2d202a,0x86807d,0xdfccac};
        int tall=id==3?5:id==1?-4:id==4?3:0;
        int wide=id==3?4:id==1?-1:0;
        C shade=coats[id],coat=mix(shade,ink,.41f),light=mix(shade,0xffdaa3,.43f),hair=heads[id];
        C skin=id==0||id==3?0xc06a47:0xe99356;
        int breath=gait();
        int belt=20+tall,head=43+tall+breath;
        if(id==4){
            thread(-13,4,-10,48,rope);thread(-12,4,-9,48,brass);
            bead(-10,45,6,7,ink);bead(-10,46,4,5,steel);bead(-10,48,2,3,black);
            patch(-12,50,5,5,ink);
        }
        // Laced waterproof boots and bent knees.
        for(int d:{-1,1}){
            for(int j=2;j<=belt+2;j++){
                int a=d*(j>14?4:6);
                patch(a-5,j,10,1,ink);patch(a-4,j,8,1,j<12?back:coat);
                patch(a-2,j,3,1,j<11?mix(rope,back,.5f):shade);
                if(j>13&&j%3==0)patch(a,j,4,1,back);
            }
            int p=d*6;
            patch(p-5,0,13,5,ink);patch(p-4,1,11,3,back);patch(p-2,3,7,1,rope);
            patch(p-5,10,10,3,black);patch(p-4,11,9,1,rope);pin(p+2,11,gold);
            for(int j=0;j<3;j++)patch(p,5+j*2,2,1,brass);
        }
        for(int j=belt-4;j<head-3;j++){
            int w=9+wide+std::max(0,(j-belt-8)/3)+std::max(0,(belt-j)/2);
            patch(-w,j,2*w+1,1,ink);patch(-w+1,j,2*w-1,1,coat);
            patch(-4,j,w+3,1,shade);pin(w-2,j,light);
            if(j%4==2){patch(2,j,2,2,brass);pin(3,j+1,pale);}
            if(j<=belt+4)patch(-8,j+1,5,1,back);
        }
        if(id==0||id==3){
            patch(-7,belt-3,16,20,black);patch(-6,belt-2,14,18,back);
            for(int d:{-1,1})for(int j=0;j<3;j++)thread(d*8+j,head-6,d*3+j,belt+10,j==2?brass:rope);
            for(int j=0;j<4;j++)thread(-5+j,belt+8,-1+j,belt+2,j%2?rope:back);
        }
        patch(-10-wide,belt,20+wide*2,4,black);patch(-9-wide,belt+2,19+wide*2,1,rope);
        patch(3,belt,5,4,brass);patch(4,belt+1,3,2,back);pin(3,belt+3,pale);
        // Facing the next arrival rather than the camera.
        int x0=id==5?3:1,h=head+3;
        bead(x0,h,11,12,ink);bead(x0,h,10,11,hair);
        bead(x0+4,h-2,7,9,0x813f3b);bead(x0+6,h-1,6,8,skin);
        bead(x0-1,h-1,2,3,back);pin(x0-1,h,brass);pin(x0-2,h-2,gold);
        patch(x0+10,h-3,4,3,skin);patch(x0+11,h-1,2,1,gold);
        patch(x0+5,h+2,6,1,black);patch(x0+6,h,5,2,black);
        if(std::sin(t*2+id)<.96f)pin(x0+9,h+1,pale);
        thread(x0+8,h-6,x0+11,h-5,black);patch(x0+8,h-7,3,1,gold);
        if(id==5){
            bead(-9,h+5,7,7,black);bead(-9,h+5,6,6,hair);
            for(int j=0;j<6;j++){
                thread(j-8,h+7,j-6,h+10,grey);thread(j+4,h+8,j+2,h+2,grey);
            }
            patch(6,h-1,7,4,back);patch(7,h,5,2,0x598482);pin(10,h+1,pale);
            thread(-13,h+2,-7,h+10,rope);thread(-12,h+1,-6,h+9,brass);
        }else if(id==3||id==4){
            for(int j=0;j<11;j++){
                patch(x0+j,h-10-j%3,1,6,j%3==1?back:hair);
                if(j<5)thread(x0+j,h-1,x0+4+j,h-8,hair);
            }
            patch(-10,h+5,22,4,shade);patch(-10,h+6,22,1,light);
            patch(-13,h+3,5,4,coat);
            thread(-11,h+6,-16,h-5,shade);thread(-9,h+5,-14,h-6,light);
        }else{
            for(int j=0;j<9;j++){
                int w=12-j*j/8;
                patch(-w,h+4+j,2*w+1,1,ink);patch(-w+2,h+4+j,w*2-3,1,shade);
                if(w>4)pin(w-3,h+4+j,light);
            }
            patch(-12,h+4,28,3,black);patch(-11,h+5,26,1,brass);
            bead(8,h+8,4,4,ink);bead(8,h+8,3,3,rope);bead(9,h+9,2,2,gold);pin(9,h+10,pale);
        }
        int collar=head-9;
        C scarf=id==1||id==2?0xd2914f:0x904242;
        for(int j=0;j<4;j++)thread(-11,collar+2+j,7,collar-2+j,j==0?black:scarf);
        thread(-9,collar+5,5,collar+1,light);
        if(id==2)for(int j=0;j<14;j++){bead(-9-j/4,head+1-j,2,2,hair);pin(-10-j/4,head+1-j,rope);}
        // Holding a lantern, bracing the other elbow, nursing cramped hands,
        // or leaning on a cane, according to the worker.
        auto arm=[&](int ax,int ah,int bx,int bh){
            for(int n=0;n<=16;n++){
                int a=ax+(bx-ax)*n/16,v=ah+(bh-ah)*n/16;
                bead(a,v,4,4,ink);bead(a,v,3,3,coat);patch(a-1,v,4,3,shade);pin(a,v+2,light);
            }
        };
        int lift=0;
        if(id==0||id==2)lift=7+int(2*std::sin(t*2+id));
        if(id==5){
            thread(15,0,17,belt+6,rope);thread(16,0,18,belt+6,brass);
            patch(13,belt+5,10,3,rope);patch(13,belt+7,9,1,gold);
        }
        int hand=belt+5+lift;
        arm(9+wide,head-13,16,hand);bead(16,hand,3,4,black);bead(17,hand,2,3,skin);
        arm(-10-wide,head-11,-13-wide,belt+6);
        int a=id==1||id==3?9:-7;
        arm(-13-wide,belt+6,a,belt+4);
        patch(a-3,belt+2,6,5,rope);patch(a-2,belt+4,6,3,skin);pin(a+2,belt+6,gold);
        if(id==0||id==2){
            thread(16,hand,12,hand-8,rope);thread(17,hand,21,hand-8,rope);
            patch(11,hand-16,12,10,black);patch(13,hand-15,8,8,brass);
            patch(14,hand-14,5,5,gold);patch(15,hand-14,3,3,pale);r.glow(x+f*16*s,y-(hand-11)*s,37,brass,.41f);
        }
        if(id==3){
            for(int j=0;j<3;j++)thread(2,belt+2*j,15,belt+2+j*2,grey);
            patch(12,belt+2,6,2,pale);
        }
    }
    int gait()const{return int(1.15f*std::sin(t*2.3f+id));}
};
