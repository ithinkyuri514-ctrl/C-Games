// Each street's undercroft was a necessary trade on the water. Layer all
// three storeys behind actual ledges, the wind vanes and paired chimes in
// front. Not every memory belongs to the world where its object remains.
struct DeepWorks:TowArt {
    int offset;
    const duet::House& stop;
    bool open;
    C ash,dust,pale,glassBlue;
    DeepWorks(Renderer& rr,const Game& game,int ward):
        TowArt(rr,game,ward),offset(ward*1280-cx),stop(duet::house(ward)),open(duet::opened(game,ward)){
        constexpr C tile[]={0x934331,0x754254,0x166776,0x985239,0x773135,0x554d86,0x3a7052};
        constexpr C fires[]={0xf3a64f,0xff8799,0x56e9dc,0xffcd74,0xff6435,0xb3a7ff,0xcbe680};
        roof=soul?mix(0x336291,tile[k],.24f):tile[k];
        iron=soul?0x0c172d:0x19182a;
        lamp=soul?(k%2?0x9fbaff:0x68ece0):fires[k];
        trim=soul?0x427298:mix(0xa56846,roof,.33f);
        gleamEdge=soul?0x88bada:mix(0xecac6a,roof,.16f);
        plaster=mix(iron,roof,.39f);
        ash=mix(iron,roof,.2f);dust=mix(iron,trim,.66f);
        pale=mix(amber,0xfff3c7,.6f);
        glassBlue=soul?0x3d8194:0x23818a;
    }
    int sx(int col)const{return offset+16*col+8;}
    int gy(int row)const{return row*16-cy;}
    // An elliptical metal rim. Draw a half for the part of a hoop which
    // passes behind the object. The same arc can carry a pitched meridian.
    void rim(int u,int v,int a,int l,C c,int wd=1,int slope=0,int start=0,int end=64){
        int last=0,old=0;
        for(int i=start;i<=end;i++){
            float phi=i*.09817477f;
            int nx=u+int(std::lround(std::cos(phi)*a));
            int ny=v+int(std::lround(std::sin(phi)*l))+slope*(nx-u)/std::max(1,a);
            if(i>start)seg(last,old,nx,ny,c,wd);
            last=nx;old=ny;
        }
    }
    void band(int u,int v,int w,C top){
        b(u-w-1,v-1,2*w+2,6,iron);
        b(u-w,v,2*w,3,trim);b(u-w,v,2*w,1,top);
        for(int j=-w+2;j<w;j+=9)p(u+j,v+2,iron);
    }
    void duct(int u,int v,int length,int width,C c,bool vertical=true){
        int h=std::max(1,length);
        for(int j=-width;j<=width;j++){
            C hue=mix(c,iron,.14f+.59f*std::abs(j)/width);
            if(j==-width/2)hue=mix(c,gleamEdge,.68f);
            if(std::abs(j)==width)hue=iron;
            if(vertical)b(u+j,v,1,h,hue);else b(u,v+j,h,1,hue);
        }
        for(int i=0;i<=h-3;i+=38){
            if(vertical)band(u,v+i,width+1,mix(c,gleamEdge,.6f));
            else{
                b(u+i,v-width-1,5,2*width+2,iron);b(u+i+1,v-width,2,2*width,c);
                b(u+i+1,v-width/2,3,1,gleamEdge);
            }
        }
    }
    void footing(int u,int v,int w,int depth){
        // Only the dressed face is a line. The lower arch drops into rough
        // support blocks, with a single bright rivet at the load bearing joint.
        for(int s:{-1,1}){
            int a=u+s*(w-8);
            // Find the next bank below instead of cutting off a timber in air.
            int col=std::clamp((a+cx)/Tile,0,g.room().w-1),foot=v+depth;
            while(foot+cy<81*16&&g.room().at(col,(foot+cy)/Tile)!=T::Stone)foot+=8;
            plank(a,v-1,a,foot+9,8);
            band(a,foot-7,8,dust);
            plank(a,v+48,a-s*43,v,6);
            band(a,v+32,8,dust);
            pin(a,v+48,3,false);
        }
        band(u,v,w,dust);
    }
    void thread(int u,int v,int length,C c,int n){
        int a=u,e=v;
        for(int i=1;i<=length;i++){
            int left=u+int(std::sin(i*.118f+t*1.4f+n)*i*.075f);
            seg(a,e,left,v+i,c);a=left;e=v+i;
            if(i%11==4)p(a,e,pale);
        }
        pin(a,e,2,open);
    }
    void progress(int u,int v,int scale,C c){
        for(int i=-1;i<2;i++){
            int a=u+i*scale,h=i?2:4;
            b(a,v-h,1,2*h+1,c);b(a-1,v-h+2,3,2*h-3,c);
        }
    }
    #include "render_duet_lofts.inc"
    #include "render_duet_engine.inc"
    #include "render_duet_bottom.inc"
    #include "render_duet_bells.inc"
    void build(){
        if(gy(42)>-24&&gy(30)<r.height+15)anteroom();
        if(gy(61)>-24&&gy(44)<r.height+15)engine();
        if(gy(82)>-24&&gy(61)<r.height+15)abyss();
        if(gy(stop.bed)>-16&&gy(38)<r.height+15)chimney();
    }
};
void workshops(Renderer& r,const Game& g,bool front){
    if(g.roomId!=0||int(g.cameraY)>1320||int(g.cameraY)+r.height<450)return;
    for(int k=0;k<duet::districts;k++){
        int left=k*1280-int(g.cameraX);
        if(left+1200<0||left+125>r.width)continue;
        DeepWorks dd(r,g,k);
        if(!front)dd.build();
        else if(left+752>=0&&left+286<=r.width&&dd.gy(43)>-30&&dd.gy(34)<r.height){
            dd.chime(false);dd.chime(true);
        }
    }
}
#include "render_duet_echo.inc"
