// All elevated architecture is part of the mainland: a rope going out of
// frame is still fixed to the same building when the camera follows it.
struct Upwind:DeepWorks {
    const loft::Reach& path;
    Upwind(Renderer& rr,const Game& game,int zone):DeepWorks(rr,game,zone),path(loft::place(zone)){
        constexpr C dyes[]={0xab4e35,0x704466,0x236278,0x9a5047,0x96392f,0x4d3e71,0x6f8350};
        if(!soul){
            roof=dyes[k];trim=mix(roof,0xa8704a,.59f);
            plaster=mix(roof,0x231827,.65f);gleamEdge=0xd19a65;
        }
    }
    void pennons(int a,int e,int side,C c,int h,int index){
        for(int j=0;j<h;j++){
            float motion=std::sin(j*.069f-t*2.05f+index)*float(j)/h;
            int dx=int(side*motion*13);
            int w=10+(j<7?3:0);
            if(j>=h-10)w-=j+11-h;
            if(w<=0)continue;
            int u=a+dx;
            C tint=mix(c,iron,.17f+.19f*motion);
            b(u-w-1,e+j,2*w+3,1,iron);
            b(u-w,e+j,2*w,1,tint);p(u-w+2,e+j,gleamEdge);p(u+w-2,e+j,gleamEdge);
            if(j<3||j==h-13||j==h-16)b(u-w,e+j,2*w,1,gleamEdge);
            if(std::abs(j-26)<11){
                int stripe=std::abs(10-std::abs(j-26))/2;
                p(u+stripe,e+j,pale);p(u-stripe,e+j,pale);
            }
        }
    }
    void glider(int a,int e,int side,int slant,bool wide){
        // Broad, bent bamboo spars and two panels sewn in the shape of a
        // swallow. The tails follow the roll instead of changing coordinates
        // when the player turns.
        Scrawl f{r,a,e,1,side};
        C sail=soul?0x3898ad:0xc34830;
        C silk=soul?0xabeada:0xffcd70;
        int low=wide?0:8;
        for(int s:{-1,1}){
            int u=s*34,tip=-5+s*slant+low;
            f.fill(iron,{{0,-11},{u,tip},{s*18,8},{s*13,5},{s*4,13},{0,4}});
            f.fill(sail,{{0,-10},{u,tip},{s*17,6},{s*13,3},{s*4,11},{0,4}});
            f.pen(silk,{{0,-10},{u,tip},{s*18,6}},2);
            f.fill(silk,{{0,-8},{s*19,tip+2},{s*4,7}});
            f.pen(iron,{{0,-7},{s*12,1},{s*17,7}});
            if(wide){
                f.seg(s*26,tip+4,s*6,29,trim);
                f.seg(s*6,29,s*4,32,amber);
                f.seg(s*9,29,-s*9,29,iron,3);
                f.seg(s*8,28,-s*9,28,gleamEdge);
            }
        }
        f.b(-1,-11,3,23,iron);f.b(-1,-10,1,20,gleamEdge);
        for(int i=0;i<2;i++){
            int u=-24-i*8;
            int last=u,old=2+low;
            for(int j=0;j<9;j++){
                int nx=u-(wide?5*j:1*j)+int(5*std::sin(t*3+j*.58f));
                int ny=low+2+int(4*std::sin(t*5+j*.49f))+(wide?j:j*4);
                f.seg(last,old,nx,ny,i?silk:sail,2);
                last=nx;old=ny;
            }
        }
        f.oval(0,0,4,4,iron);f.oval(0,0,3,3,silk);f.p(0,-1,0xffffff);
    }
    void spool(int u,int v,bool taken){
        plank(u-29,v,u-29,v-47,4);plank(u+25,v,u+28,v-43,4);
        plank(u-36,v-47,u+37,v-45,4);pin(u-29,v-47,2,true);
        for(int s:{-1,1}){
            plank(u+s*27,v-25,u+s*13,v-45,3);
            b(u+s*19-6,v-7,12,7,iron);band(u+s*19,v-9,7,dust);
        }
        wheel(u-23,v-18,10,taken?t*2.f:.9f,trim,7);pin(u-23,v-18,3,true);
        if(!taken)glider(u+2,v-42,1,3,false);
        else pennant(u+29,v-45,1,trim,26,true);
    }
    void mailbox(int u,int v,bool done){
        plank(u-11,v,u-13,v-28,3);plank(u+12,v,u+12,v-26,3);
        fill(iron,{{u-20,v-35},{u+17,v-35},{u+16,v-12},{u-16,v-12}});
        b(u-16,v-32,33,18,trim);b(u-15,v-27,30,11,plaster);
        b(u-10,v-26,21,9,iron);b(u-10,v-27,21,1,gleamEdge);
        if(!done){
            b(u-7,v-24,14,10,pale);
            pen(roof,{{u-7,v-24},{u,v-18},{u+6,v-24}});
            oval(u,v-19,2,2,0xbb4129);
            gleam(u,v-18,21,lamp,.36f);
            int h=v-58+int(std::sin(t*3)*2);
            diamond(r,u,h,7,iron);diamond(r,u,h,5,amber);diamond(r,u,h,3,trim);
            star(u,h,2,pale);
        }else b(u-9,v-21,20,1,dust);
        tiles(u,v-33,18,12,roof);pin(u,v-42,2,done);
    }
    #include "render_roof_horizon.inc"
    #include "render_roof_structures.inc"
    #include "render_roof_wind.inc"
    void upper(){
        int u=sx(path.nest.col),v=gy(path.nest.row);
        if(on(u,212)&&v<880)station(u,v);
        for(int i=0;i<3;i++){
            auto& perch=path.roofs[i];int a=sx(perch.col),e=gy(perch.row);
            if(on(a,222)&&e<846)perches(a,e,perch,i);
        }
        for(int i=0;i<5;i++)airstream(path.air[i],i);
    }
};
void drawRoof(Renderer& r,const Game& g){
    if(g.roomId||!loft::enabled(g.room())||g.cameraY>515)return;
    int cx=int(g.cameraX);
    if(g.cameraY<5){
        Upwind sky(r,g,loft::district(g.player.x));
        sky.skyline();
    }
    for(int d=0;d<loft::count;d++){
        if(d*1280-cx>r.width+100||d*1280-cx< -1360)continue;
        Upwind(r,g,d).upper();
    }
}
void drawSail(Renderer& r,const Game& g){
    if(g.roomId||!loft::enabled(g.room())||!g.kite.unfolded)return;
    Upwind art(r,g,loft::district(g.player.x));
    int u=int(g.player.x)-art.cx,v=int(g.player.y)-art.cy;
    art.glider(u,v-48,g.player.facing,int(g.kite.roll*17)*g.player.facing,true);
}
#include "render_roof_letter.inc"
