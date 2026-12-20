// Present-day worker and iron-clad marshal. Anchored memories are
// separate characters, painted with a different silhouette and tool.
struct SluiceFigure:Figure {
    float t;
    SluiceFigure(Renderer& paint,int px,int py,int size,int dir,float time):Figure{paint,px,py,size,dir},t(time){}
    static constexpr C outline=0x0d1222,deep=0x241f35,brown=0x713837,brass=0xd78340,
        wax=0xffce79,shine=0xffefb5,teal=0x388077,pale=0x81bea2,blue=0x183a48;
    void draw(bool boss,bool strain=true){
        int v=int(std::sin(t*2.4f)*1.15f),tilt=strain?3:0;
        C coat=boss?0x582641:teal,coat2=boss?0x91323c:pale,dark=boss?0x2e1d36:blue;
        for(int i=0;i<18;i++){
            int a=-8+i*tilt/15;
            patch(a-2,5+i,16,1,outline);
            patch(a,5+i,13,1,dark);
            patch(a+7,5+i,5,1,coat);pin(a+12,5+i,coat2);
            if(i>2)pin(a+8,5+i,coat2);
            if(i%3==0)pin(a+3,5+i,brass);
        }
        for(int fwd:{-1,1}){
            int a=fwd*(strain?7:4);
            for(int i=0;i<10;i++){
                int x0=a*(12-i)/12;
                patch(x0-2,i,5,1,outline);patch(x0-1,i+1,3,1,brown);pin(x0+1,i+1,brass);
                if(i==4||i==6)patch(x0-2,i+1,4,1,dark);
            }
            patch(a-2,0,8,3,outline);patch(a,2,5,1,brown);pin(a+4,2,brass);
        }
        for(int i=0;i<11;i++){
            int a=tilt*i/9;
            patch(a-6,10+i,12,1,outline);patch(a-5,10+i,9,1,coat);
            patch(a-4,10+i,4,1,dark);pin(a+4,10+i,brass);
        }
        patch(-5,11,12,3,brown);patch(-4,13,10,1,brass);
        patch(2,11,3,3,wax);pin(3,12,deep);
        int u=tilt+1,h=26+v;
        bead(u,h,6,7,outline);bead(u,h,5,6,boss?iron():brown);
        bead(u+2,h-1,4,4,brown);patch(u+2,h-3,4,6,0xd6744c);
        patch(u+5,h-2,2,3,wax);patch(u+3,h-1,2,2,deep);
        if(std::fmod(t,4.f)>.18f)pin(u+4,h-1,shine);
        pin(u+4,h+1,brass);pin(u+5,h-3,deep);
        if(boss){
            patch(u-7,h+1,14,3,deep);patch(u-6,h+3,14,1,brass);
            patch(u+1,h+4,2,3,wax);patch(u-5,h-4,4,7,iron());
            thread(u+1,h-2,u+5,h-6,0xb1a097);thread(u+2,h-4,u+4,h-7,0x777287);
        }else{
            // Turban and scarlet braid, brass ear defenders, spanner at belt.
            bead(u-6,h+3,3,3,deep);bead(u-6,h+3,2,2,0x9c452d);
            for(int i=0;i<15;i++){
                int a=u-7-i/3+int(std::sin(t*2+i*.3f)*1.6f);
                patch(a-2,h+1-i,4,1,outline);pin(a,h+1-i,brass);pin(a-1,h+1-i,i%2?brown:0xc75b37);
            }
            patch(u-5,h+2,12,3,0x7f3239);patch(u-4,h+4,9,1,0xe36a42);pin(u+2,h+3,shine);
            bead(u-1,h,2,2,outline);bead(u-1,h,1,1,brass);pin(u-1,h,shine);
            thread(-3,12,-6,6,0x648894);thread(-4,12,-7,6,pale);
            pin(-7,5,pale);pin(-5,6,pale);pin(-6,5,brass);
        }
        patch(u-5,19+v,11,3,0x652635);patch(u-3,21+v,10,1,0xdc6842);
        for(int j=-2;j<=2;j++){
            int wood=strain?13:6,b=strain?18+v:12;
            thread(tilt-3,18+v+j,tilt+4,15+j,j==-2||j==2?outline:coat);
            thread(tilt+4,15+j,wood,b+j,j==-2||j==2?outline:brown);
            patch(wood,b+j,4,1,j==-2?outline:brass);
        }
        if(strain){thread(5,16,11,18+v,wax);pin(16,18+v,shine);}
        else{
            patch(7,1,2,28,outline);patch(7,1,1,28,brass);patch(5,27,6,4,iron());pin(7,30,shine);
        }
        bead(tilt-4,18+v,4,3,outline);bead(tilt-4,19+v,3,2,boss?iron():coat);
        thread(tilt-6,20+v,tilt-3,21+v,boss?wax:coat2);
        pin(tilt-2,20+v,wax);
    }
    C iron()const{return 0x5c5767;}
};
