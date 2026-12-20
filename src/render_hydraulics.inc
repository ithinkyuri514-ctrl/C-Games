    // The abutment belongs to the dam itself. Restrict the facing to
    // existing rock, so excavating beside the weir cannot reveal a false wall.
    void sluiceFace(){
        if(game.roomId!=0)return;
        const auto& rm=game.room();
        int stop=(ArchivePool.left+1)*Tile-cx,base=ArchivePool.surface*Tile-cy;
        if(stop+31<0||stop-98>=ScreenW||base+74<0||base-155>ScreenH)return;
        bool other=game.spirit,low=game.save.city.archiveDrained;
        C joint=other?0x18182c:0x0f202e;
        C body=other?0x363450:0x25404a;
        C edge=other?0x746b87:0x52646f;
        C rim=other?0x7bc7b8:0xac845d;
        C bead=other?0xa5e0dc:0xf2cc96;
        int origin=base-142;
        auto stone=[&](int u,int v){
            return rm.at((cx+u)/16,(cy+v)/16)==TileKind::Stone;
        };
        for(int j=0;j<206;j++){
            int v=origin+j;
            if(v<0||v>=ScreenH)continue;
            float f=(j-22)*.0062f;
            int w=34+int(52*std::pow(std::max(0.f,1.f-std::abs(f)),1.8f));
            if(j>165)w+=int((j-165)*.28f);
            for(int i=0;i<w;i++){
                int u=stop-1-i;
                if(!stone(u,v))continue;
                unsigned a=hash((i+11*(j/12%2))/23,j/12);
                int cut=(i+11*(j/12%2))%23;
                C c=mix(body,edge,(a%21)*.009f);
                if(!cut||j%12==0)c=joint;
                else if(cut==1||j%12==1)c=mix(c,edge,.48f);
                if(a%8==1&&cut-j%12==6)c=joint;
                if(w-i<12&&hash(i+1,j)%15>unsigned(w-i))continue;
                if(w-i<15)c=mix(c,joint,.5f);
                if(i<9)c=i==0||i==6?rim:i==2?edge:i==8?joint:c;
                px(u,v,c);
            }
        }
        int x=stop-45,y=origin+40;
        const float t=game.reducedMotion?1.f:game.time;
        // Feed pipes run down the interior of the stone buttress.
        for(int d:{-1,1}){
            int u=stop-23+d*7;
            box(u-4,y+3,9,157,joint);box(u-3,y+3,7,156,mix(body,rim,.3f));
            box(u-2,y+5,2,153,mix(edge,rim,.56f));box(u+1,y+8,1,150,joint);
            for(int b=y+23;b<base+57;b+=28){
                box(u-5,b,11,5,joint);box(u-5,b,11,2,edge);
                px(u+2,b,rim);px(u-2,b+1,bead);
            }
            if(other)for(int k=0;k<4;k++){
                int v=base+48-((k*33+int(23*t))%113);
                box(u-1,v,2,5,Teal);r.glow(u,v,8,Teal,.28f);
            }
        }
        for(int k=0;k<=20;k++){
            int a=stop-29-k,b=base+36-k*k/47;
            ln(a,b-6,a,b+5,joint);ln(a,b-3,a,b+2,body);px(a,b-4,edge);
        }
        for(int j=0;j<34;j++){
            float a=j*6.283185f/34;
            int u=x+int(29*std::cos(a)),v=y+int(29*std::sin(a));
            dot(u,v,5,joint);dot(u,v,3,j%3?edge:rim);
        }
        dot(x,y,29,joint);dot(x,y,27,rim);dot(x,y,25,body);dot(x,y,22,joint);
        for(int i=0;i<32;i++){
            float a=i*.19635f;
            float h=i%8?22.f:17.f;
            ln(x+int(h*std::cos(a)),y+int(h*std::sin(a)),x+int(24*std::cos(a)),y+int(24*std::sin(a)),i%4?edge:bead);
        }
        for(int i=-19;i<=19;++i){
            int h=int(std::sqrt(float(361-i*i)));
            int d=low?11:-2;
            if(h>d){
                box(x+i,y+std::max(-h,d),1,h-std::max(-h,d),other?0x285270:0x225063);
                if(-h<d)px(x+i,y+d,other?Teal:0x699baf);
            }
        }
        float arm=(low?-2.8f:-.44f)+(game.reducedMotion?0:.045f*std::sin(t*3));
        int ex=x+int(19*std::cos(arm)),ey=y+int(19*std::sin(arm));
        ln(x,y+1,ex,ey+1,0xb24736);ln(x,y,ex,ey,bead);
        dot(x,y,5,body);dot(x,y,3,rim);dot(x,y,1,bead);
        r.glow(x,y,44,other?Teal:Gold,.095f);
        // The depth scale and the exposed grating remain after draining.
        box(stop-11,base-24,9,83,0x263037);
        for(int k=0;k<20;k++){
            int v=base-22+k*4;
            int len=k%4==0?7:4;
            ln(stop-2-len,v,stop-2,v,k%4?edge:bead);
        }
        int value=low?base+55:base;
        for(int k=-4;k<=4;k++)ln(stop-11,value+k,stop-6-std::abs(k),value+k,other?0x73eed7:0xe87745);
        for(int j=0;j<3;j++){
            int a=stop-1-j*12;
            ln(a,base-140,a-2,base-123,edge);px(a,base-132,rim);
        }
    }
    void foundations(const Building& b,int left,int y,int w){
        // Submerged feet belong below the reflection layer. Basement piers
        // use the actual floor, including a newly mined recess.
        const auto& room=game.room();
        bool canal=b.style==S::Aqueduct;
        if(!b.buried&&!canal)return;
        int n=canal?std::max(1,w/74):std::max(1,w/64);
        for(int j=0;j<=n;j++){
            int a=left+3+(w-6)*j/n;
            int col=(a+cx)/16;
            int upper=b.floor,row=upper;
            while(row<room.h&&row<upper+19&&room.at(col,row)!=TileKind::Stone)row++;
            if(row==upper)continue;
            int h=16*(row-upper);
            if(h>=300){
                // A shaft mouth carries the lip on a masonry cantilever.
                int dir=j==0?1:-1;
                for(int v=0;v<26;v++){
                    int span=42-int(std::sqrt(float(676-(25-v)*(25-v))));
                    int u=dir==1?a-3:a+4-span;
                    box(u,y+v,span,1,v<3?trim:slate);
                    px(dir==1?u+span-1:u,y+v,trim);
                    if(v%9==1)ln(u,y+v,u+span-1,y+v,Ink);
                }
                continue;
            }
            box(a-6,y-1,13,h+9,Ink);box(a-5,y-1,11,h+9,mix(slate,Ink,.29f));
            box(a-4,y,2,h+4,trim);
            for(int k=9;k<h;k+=16){
                ln(a-5,y+k,a+6,y+k,Ink);px(a+2,y+k+1,trim);
            }
            for(int v:{0,h-6}){
                timber(a-9,y+v,19,6,slate);ln(a-8,y+v+1,a+8,y+v+1,trim);
            }
            if(!canal)for(int dir:{-1,1}){
                if((j==0&&dir<0)||(j==n&&dir>0))continue;
                int z=std::min(h,25);for(int d=0;d<4;d++)ln(a+d,y+z,a+d+z*dir,y,slate);
            }
        }
    }
