// The seam changes the entire span: its profile, where the far end
// lands, the work done under the arch and the light hitting the street.
struct Quays:Upwind {
    Quays(Renderer& rr,const Game& game,int d):Upwind(rr,game,d){}
    int street(int u)const{return offset+u;}
    int grade(int a)const{
        int col=std::clamp((a+cx)/16,0,g.room().w-1);
        int row=18;
        while(row<32&&g.room().at(col,row)!=T::Stone)++row;
        return gy(row);
    }
    int walk(int index,int a)const{
        return int(std::lround(arc::bridges[index].at(float(a+cx),soul)))-cy;
    }
    void cable(int i,int start,int end,int lift,C c,int width=1){
        int last=walk(i,start)+lift;
        for(int j=start+1;j<=end;j++){
            int v=walk(i,j)+lift;
            seg(j-1,last,j,v,c,width);last=v;
        }
    }
    void stud(int u,int v,int size,C tint){
        oval(u,v,size+1,size+1,iron);oval(u,v,size,size,tint);p(u-1,v-1,pale);p(u+1,v+1,dust);
    }
    void surface(int i,int a,int end,int depth=6,int spacing=9){
        C timber=soul?glassBlue:trim;
        C rimLight=soul?0x88eadc:0xf2c17e;
        for(int u=std::max(a,-14);u<std::min(end+1,r.width+12);u++){
            int v=walk(i,u);
            int serial=(u-a)/spacing;
            C c=mix(timber,iron,.11f+.08f*(hash(serial,k)%4));
            bool nail=(u-a)%spacing==1;
            b(u,v-1,1,depth+3,iron);
            b(u,v,1,depth,nail?dust:c);
            if((u-a)%spacing==2)b(u,v+2,1,depth-1,dust);
            if((u-a)%spacing==4)p(u,v+3,gleamEdge);
            b(u,v,1,2,rimLight);
            if(soul&&(u-a)%23==0)p(u,v-2,pale);
        }
        // Join the diagonal runs at their endpoints. A bright line in
        // this layer always follows a real walking surface.
        cable(i,a,end,0,rimLight);
    }
    void handline(int i,int a,int end,int high,int gap,bool droops){
        int last=a,old=walk(i,a)-high;
        for(int j=a;j<=end+gap-1;j+=gap){
            int u=std::min(end,j),v=walk(i,u);
            plank(u,v,u,v-high,3);
            if(u!=last)rope(last,old,u,v-high,droops?8:1,dust,2);
            if(u!=last)rope(last,old-1,u,v-high-1,droops?8:1,gleamEdge);
            stud(u,v-high,2,gleamEdge);
            last=u;old=v-high;
        }
    }
    void blockAndTackle(int u,int v,int size,int end){
        wheel(u,v,size,.72f,trim,6);
        pin(u,v,3,true);
        for(int s:{-1,1}){
            int a=u+s*size;
            seg(a,v,a,end,iron,3);seg(a,v,a,end,trim);
            for(int j=v+6;j<end-3;j+=9)b(a,j,2,2,dust);
        }
        wheel(u,end,size-1,.27f,trim,5);
        pin(u,end,2,false);
    }
    #include "render_quay_boats.inc"
    #include "render_quay_wall.inc"
    #include "render_quay_foundry.inc"
    #include "render_quay_orchard.inc"
    #include "render_quay_roofs.inc"
    #include "render_quay_flues.inc"
    void span(int i){
        auto& path0=arc::bridges[i];
        int a=street(path0.left),end=street(path0.right);
        if(a>=r.width+150||end<=-150)return;
        int u=(a+end)/2,v=walk(i,u);
        if(v< -378||v>r.height+437)return;
        switch(i){
            case arc::Slip:slip(a,end,v);break;
            case arc::Store:stalls(a,end);break;
            case arc::Falcon:duel(a,end,u,v);break;
            case arc::Channel:viaduct(a,end,u,v);break;
            case arc::Folio:pages(a,end,u,v);break;
            case arc::Choir:rosette(a,end,u,v);break;
            case arc::Ladle:spout(a,end,u,v);break;
            case arc::Mill:conveyor(a,end,u);break;
            case arc::Crown:regent(a,u,v);break;
            case arc::Grove:hedge(a,end,u,v);break;
            case arc::Strait:fishing(a,end);break;
        }
        surface(i,a,end);
    }
};
void drawQuays(Renderer& r,const Game& g,bool front){
    if(g.roomId||!loft::enabled(g.room())||g.cameraY>719||g.cameraY< -854)return;
    for(int d=std::max(0,int((g.cameraX-134)/1280));d<7&&(d*1280<g.cameraX+r.width+133);d++){
        Quays area(r,g,d);
        if(front)area.finish();
        else{
            area.inlet();area.local();
            for(int i=arc::first[d];i<arc::first[d+1];i++)area.span(i);
        }
    }
}
