// Beyond the glass of the old pressure galleries. Each wall records
// the trade that once brought a family here. Only the solid pendants in
// front of the rock, the crossings and the lit buoys can meet the bell.
struct Littoral:Scrawl {
    const Game& g;
    int coast;
    float t;
    bool soul,free,lit;
    C undertone,opal,shadow;
    Littoral(Renderer& brush,const Game& game,int district,C mist)
    :Scrawl{brush,1280*district-int(game.cameraX),1344-int(game.cameraY)},
     g(game),coast(district),t(g.reducedMotion?0:g.time),soul(g.spirit),
     free(tide::solved(g.save.song,coast)),lit(fathoms::landed(g,coast)),
     undertone(mist),opal(soul?0x85dacc:0xe3b773),shadow(mix(0x091429,mist,.15f)){}
    bool on(int u,int half)const{return tx(u)>-half&&tx(u)<ScreenW+half;}
    Scrawl frame(int u,int v,int zoom=1,int sign=1)const{return {r,tx(u),ty(v),zoom,sign};}
    // Draped line between fixed points. Brass knots double as the old
    // lamplighter's marks when a shore comes back on line.
    void catenary(int u,int v,int w,int h,int drop,C c,int spacing=0)const{
        if(w<=u)return;
        int y0=v;
        for(int a=u;a<=w;a++){
            float f=float(a-u)/(w-u);
            int row=int(v+(h-v)*f+4*drop*f*(1-f));
            seg(a-1,y0,a,row,c);y0=row;
            if(spacing&&(a-u)%spacing==spacing/2){
                b(a-1,row,3,4,shadow);b(a,row,1,3,c);
                oval(a,row+5,2,2,free?opal:c);
                if(free){p(a,row+4,0xfff8d2);gleam(a,row+5,11,opal,.24f);}
            }
        }
    }
    void nimbus(int u,int v,int w,int h,C c,int width=1)const{
        if(w<2||h<2)return;
        int lx=u+w,ly=v;
        int cnt=std::max(w,h)*4;
        for(int k=1;k<=cnt;k++){
            float a=k*6.283185f/cnt;
            int a1=u+int(std::round(w*std::cos(a))),a2=v+int(std::round(h*std::sin(a)));
            seg(lx,ly,a1,a2,c,width);lx=a1;ly=a2;
        }
    }
    void shafts(int source,int span,int reach,int turn,C c,float strength)const{
        // Refracted bands open out from the caisson, never a strip across
        // the camera. Adjacent cuts get different offsets and apertures.
        for(int k=-3;k<=3;k++){
            int pivot=source+span*k/4;
            int drift=turn+k*15+int(std::sin(t*.5f+1.81f*k)*9);
            for(int j=0;j<reach;j+=3){
                float f=float(j)/reach;
                int w=std::max(2,int((k%2==0?1:.36f)*span*(.08f+.14f*f)));
                int a=pivot+int(drift*f+3*std::sin(j*.033f+t*.35f+k));
                float fade=strength*(1-f);
                r.blend(tx(a-w),ty(j-19),w*2,3,c,fade);
                r.blend(tx(a-w-4),ty(j-19),2,3,c,fade*.82f);
            }
        }
    }
    void screen(int u,int v,int w,int h,C tint,float a)const{
        r.blend(tx(u),ty(v),w,h,tint,a);
    }
    void salt(int u,int v,int w,int h,int freq,C color)const{
        for(int k=0;k<freq;k++){
            unsigned f=hash(k,coast+84);
            int a=u+int(f%w),j=v+((int((f>>8)%h)-int(t*(4+k%7)))%h+h)%h;
            a+=int(std::sin(a*3.f+t*.62f)*4);
            if(!on(a,7))continue;
            if(f%6==1){
                oval(a,j,2,2,mix(undertone,color,.37f));oval(a,j,1,1,undertone);
                p(a-1,j-1,color);
            }else p(a,j,f%3?color:opal);
        }
    }
    #include "render_ceramics.inc"
    #include "render_sailworks.inc"
    #include "render_letters_below.inc"
    #include "render_ivory_choir.inc"
    #include "render_saltworks.inc"
    #include "render_seat.inc"
    #include "render_daybreak.inc"
    void stage(){
        if(ty(439)<0||ty(-45)>=ScreenH)return;
        switch(coast){
            case 0:porcelain();break;
            case 1:sailworks();break;
            case 2:post();break;
            case 3:ivory();break;
            case 4:brine();break;
            case 5:inverted();break;
            case 6:daybreak();break;
        }
        screen(0,-32,1280,480,mix(shadow,undertone,.12f),g.dive.riding()?.24f:.092f);
        salt(24,0,1220,355,197,mix(undertone,opal,.43f));
    }
};
void underGlass(Renderer& r,const Game& g,int d,uint32_t hue){
    Littoral(r,g,d,hue).stage();
}
#include "render_diver.inc"
