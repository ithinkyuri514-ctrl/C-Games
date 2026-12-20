// A small standing or seated figure is composed afresh at street scale.
// The palette, props and gesture agree with the corresponding Sitter.
// Origin is the floor. A glance never mirrors the street furniture.
struct QuayResident:Scrawl {
    static constexpr C ink=0x0e0e21,navy=0x1a2039,plum=0x52263d,
        low=0x243353,wood=0x794337,bark=0xae6243,rust=0xd38a4d,
        gold=0xf6bb64,bone=0xffe39e,white=0xfff1cb,
        glass=0xb2ffe5,sea=0x58ced0,slate=0x466787,deep=0x28446a,
        lake=0x317488,linen=0xede0bc,rose=0xdd4655;
    int id,air,breath,nod;
    bool home,nearby,shade,blink;
    float t;
    QuayResident(Renderer& rr,const Game& g,int X,int Y,int size,int face,int who,bool ghost,bool watching):
        Scrawl{rr,X,Y,size,face},id(who),home(who==8?(ghost?market::returned(g)==market::count:market::returned(g)>=3):(g.save.funerals.relayed&(1<<who))!=0),
        nearby(watching),shade(ghost),t(g.reducedMotion?2:g.time){
        float beat=t+.85f*id;
        air=int(2.4f*std::sin(beat*1.46f));
        breath=int(std::sin(beat*2.45f)>.45f);
        nod=nearby?0:int(std::sin(beat*1.95f)>.3f);
        blink=std::fmod(beat,3.7f)<.14f;
    }
    void shoes(int stance,C cloth,int heel=0){
        for(int k:{1,-1}){
            int u=k*stance,h=k==1?heel:0;
            seg(k*3,-14,u,-4-h,ink,6);
            seg(k*3,-14,u,-4-h,cloth,4);
            b(u-2,-6-h,5,5,ink);b(u-1,-5-h,3,4,wood);
            b(u-1,-3-h,6,3,ink);b(u-1,-3-h,5,2,plum);
            b(u,-3-h,3,1,bark);b(u-2,-6-h,5,1,rust);
        }
    }
    void sleeve(int u,int v,int a,int h,int endX,int endY,C cloth,C rim,C skin){
        Chain path={{u,v},{a,h},{endX,endY}};
        pen(ink,path,7);pen(cloth,path,5);pen(rim,{{u-2,v},{a-2,h},{a,h+1}});
        seg(endX-3,endY+1,endX-1,endY+3,ink,2);
        seg(endX-3,endY,endX-1,endY+2,rim);
        oval(endX+1,endY-1,3,2,ink);b(endX-1,endY-2,5,3,skin);
        b(endX,endY-3,2,1,shade?glass:bone);p(endX+2,endY-1,shade?lake:wood);
    }
    void shine(){
        for(int k=0;k<9;k++){
            int h=(9*k+int(t*7))%38;
            int a=(k%2?-1:1)*(8+(int(hash(k,id)%6))+int(1.9f*std::sin(.26f*h+t+k)));
            p(a,-h,k%3?lake:glass);
            if(home&&k%4==0)b(a-1,-h,3,1,sea);
        }
        // Wisps over a gap where the soles of living feet would be.
        for(int k=-2;k<=2;k++)b(k*4+air,-1-((8+k)%3),2+(k+2)%2,1,k%2?lake:sea);
    }
    #include "render_street_quay.inc"
    #include "render_street_river.inc"
    #include "render_street_witnesses.inc"
    #include "render_street_market.inc"
    void paint(){
        if(!shade){
            if(id==0)lys();
            if(id==1)iven();
            if(id==2)neris();
            return;
        }
        shine();
        y-=z*(1+int(air>0));
        switch(id){
            case 0:antea();break;
            case 1:loan();break;
            case 2:sami();break;
            case 3:vey();break;
            case 4:doctor();break;
            case 5:wen();break;
            case 6:mal();break;
            case 7:sera();break;
        }
    }
};
