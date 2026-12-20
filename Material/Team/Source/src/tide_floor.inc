// A quiet, optional fourth depth cut straight into the existing mainland.
// Tide wells terminate inside their own old ward, even in the split keep.
// The only intact membrane in the throat is real mineable rock at row 80.
void shape(Room& m){
    using K=TileKind;
    m.h=mainlandDepth;
    m.tiles.resize(m.h*m.w,K::Stone);
    for(int d=0;d<bays;d++){
        const int o=80*d,n=lamps(d);
        int limit=d==5?40:75;
        auto stone=[&](int x,int y,K k=K::Stone){
            if(x>1&&x<limit&&y>0&&y<m.h)m.tiles[y*m.w+o+x]=k;
        };
        auto at=[&](int x,int y){return m.at(o+x,y);};
        int west=d==5?8:23,east=d==5?32:60;
        int home=d==5?4:13,out=d==5?37:68;
        int floor[80]{},roof[80]{};
        int posts[7]{};
        for(int j=0;j<n;j++)posts[j]=west+(east-west)*j/(n-1);
        for(int x=2;x<limit;x++){
            float phase=x*(.12f+d*.017f);
            float level=105+std::sin(phase+d)*4+std::cos(x*.41f-d)*1.6f;
            if(d==1)level=109-std::abs(39-x)*.35f+2*std::sin(phase);
            if(d==3)level=98+std::abs(37-x)*.31f+std::sin(phase);
            if(d==4)level=100+x*.139f+std::sin(x*.28f)*2.5f;
            if(d==5)level=105+(x<16?-1:2)+std::sin(.32f*x);
            if(d==6)level=104+3.7f*std::sin(.19f*x-1);
            floor[x]=std::clamp(int(std::round(level)),96,110);
            if(x>2)floor[x]=std::clamp(floor[x],floor[x-1]-1,floor[x-1]+1);
            int ridge=int(3*std::sin(.21f*x+d)+1.8f*std::sin(.51f*x+4*d));
            roof[x]=std::max(85,std::min(floor[x]-9,89+ridge));
        }
        // Smooth both sides of each level lamp socket into a walkable bank.
        auto land=[&](int x){
            int y=floor[x];floor[x-1]=floor[x+1]=y;
            for(int k=x+2;k<limit;++k)floor[k]=std::clamp(floor[k],floor[k-1]-1,floor[k-1]+1);
            for(int k=x-2;k>=2;--k)floor[k]=std::clamp(floor[k],floor[k+1]-1,floor[k+1]+1);
        };
        land(home);land(out);
        for(int j=0;j<n;j++)land(posts[j]);
        for(int x=2;x<limit;x++){
            int cap=std::min(roof[x],floor[x]-9);
            if(x==2||x==limit-1)cap=floor[x]-5;
            for(int y=cap;y<floor[x];y++)stone(x,y,K::Air);
        }
        // A ragged, flared air chimney fans out from the glassy mineral vein.
        for(int x=entry-3;x<=entry+3;x++){
            int delta=std::abs(x-entry);
            for(int y=74;y<closing;y++)if(delta<=2)stone(x,y,K::Air);
            stone(x,closing);
            if(delta<=1)for(int y=closing+1;y<floor[x];y++)stone(x,y,K::Air);
            else for(int y=closing+2+delta+int(std::sin(float(d+x))*2);y<floor[x];y++)
                if(y>closing+2)stone(x,y,K::Air);
        }
        // Move the old braces off the breakable shell. No floating stubs
        // should be left after the miner opens the throat.
        for(auto& p:m.supports)if(std::abs(p.x-o-entry)<=2&&p.foot>=74){
            p.x=o+entry-4;
            p.foot=p.top+1;
            while(p.foot<m.h-1&&m.at(p.x,p.foot)!=K::Stone)++p.foot;
        }
        for(int j=0;j<n-1;j++){
            if(d==5&&j%2)continue;
            // Interlaced mangrove knees block opposite shores in each realm.
            // No seal spans the ceiling, and all legs lie away from a lamp.
            int mid=(posts[j]+posts[j+1])/2;
            if(std::abs(mid-entry)<=1)continue;
            int end=floor[mid],rise=std::min(end-roof[mid]-3,5+((d+j)%4));
            K type=(d+j)%2?K::Spirit:K::Material;
            for(int y=end-rise;y<end;y++)if(at(mid,y)==K::Air)stone(mid,y,type);
            if(posts[j+1]-posts[j]>=8){
                int side=(j%2?1:-1);
                for(int i=1;i<=3;i++)if(at(mid+side*i,end-3)==K::Air)
                    stone(mid+side*i,end-3,type);
                for(int i=1;i<4;i++)if(at(mid-side*i,end-rise)==K::Air)
                    stone(mid-side*i,end-rise,type);
            }
        }
        if(d!=5){
            // An unlit salt pool west of the pilot. The beach extends down
            // to a submerged deposit and is shallow enough to wade out.
            int bed=floor[8];
            for(int x=4;x<=11;x++){
                for(int y=bed-4;y<bed;y++)stone(x,y,K::Air);
                for(int y=bed;y<=bed+4;y++)stone(x,y);
                for(int y=bed;y<bed+std::min({x-4,11-x,3});y++)stone(x,y,K::Air);
            }
            fillBasin(m,{o+4,o+11,bed,bed+3},bed);
            if(d==0||d==2||d==4||d==6){
                int x=d==2?49:33;
                int base=std::min(91,std::max(88,floor[x]-15));
                for(int k=-8;k<=8;k++){
                    int f=std::abs(k);
                    int y=base+int(2*std::sin(.45f*k+d));
                    if(y>floor[x+k]-6||y<=roof[x+k]+1)continue;
                    if(f<5)for(int v=roof[x+k];v<=y-1-f/2;v++)
                        if(at(x+k,v)==K::Air)stone(x+k,v);
                }
            }
        }
        auto put=[&](ObjectKind kind,int x,int id){
            Object a;a.kind=kind;a.x=float((o+x)*16+8);a.y=float(floor[x]*16);a.id=id;
            m.objects.push_back(a);
        };
        fathoms::curve(m,d);
        put(ObjectKind::TideReader,home,d);
        for(int j=0;j<n;j++)put(ObjectKind::BellShell,posts[j],index(d,j));
        put(ObjectKind::Upwelling,out,d);
    }
}
