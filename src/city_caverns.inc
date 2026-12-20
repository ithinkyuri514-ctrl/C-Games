    // Failed excavations split the city's foundations into two routes. A
    // continuous road runs over the vault. From either mouth the player can
    // see and enter the lower vein, which emerges farther along the road.
    void gallery(int index,int a,int b,int c){
        Site& s=site(index);
        switch(s.trial){
        case T::Cistern:case T::Tribunal:return;
        case T::Refuge:s.buriedTask=2;break;
        case T::Bells:s.buriedTask=0;break;
        case T::Patrol:case T::Hunt:s.buriedTask=1;break;
        case T::Orchard:case T::Tithe:s.buriedTask=0;break;
        case T::Relay:case T::Witness:case T::Firebreak:s.buriedTask=1;break;
        case T::Pact:case T::Crypt:case T::Ambush:s.buriedTask=0;break;
        default:break;
        }
        // The prologue contains one complete rooftop rescue before the first
        // descent. In quiet neighbourhoods a buried cache is entirely optional.
        if(number==0&&index==0)s.buriedTask=-1;
        s.theme=int(roll(s,551)%7);
        int focal=s.buriedTask>=0?int(s.tasks[s.buriedTask].x/16):int(s.vaultX/16);
        int home=std::abs(focal-c)<15?c:std::abs(focal-a)<15?a:b;
        int start=home==a?s.left+16:home==b?a+6:b+8;
        int finish=home==a?b-8:home==b?c-6:s.right-15;

        bool narrow=finish-start<40;
        int tx=std::clamp(home+(narrow?0:int(roll(s,228)%11)-5),start+12,finish-12);
        int depth=std::min(100,*std::max_element(floor.begin()+start-5,floor.begin()+finish+6)
                            +14+int(roll(s,112)%10));
        int lo=y(start),hi=y(finish);
        // The west and east approaches coincide with the fixed pads.
        start=home==a?s.left+16:home==b?a+6:b+8;
        finish=home==a?b-8:home==b?c-6:s.right-15;
        lo=y(start);hi=y(finish);
        for(int x=start-7;x<=finish+7;x++)depth=std::max(depth,y(x)+12);
        s.chamber=true;s.west=pixel(start);s.east=pixel(finish);
        s.upperWest=lo*Tile;s.upperEast=hi*Tile;s.deep=depth*Tile;
        // The ceiling is the intersection of hanging stone lobes. Its height
        // changes independently of the path and the floor of the houses above.
        int vaultStart=std::max(s.left+1,start-8-int(roll(s,56)%4));
        int vaultEnd=std::min(s.right-1,finish+7+int(roll(s,54)%4));
        int alt=s.theme;
        std::vector<int> bottom(vaultEnd-vaultStart+1,depth);
        auto level=[&](int x)->int&{return bottom[x-vaultStart];};
        for(int x=vaultStart;x<=vaultEnd;x++){
            int d=std::min({std::abs(x-tx),std::abs(x-start),std::abs(x-finish)});
            int longwave=int(std::round(2.3*std::sin(x*.23f+index)+1.3*std::cos(x*.48f+alt)));
            int offset=(d<=8)?0:std::clamp(longwave,-(d-8),d-8);
            if(x>vaultStart)offset=std::clamp(offset,level(x-1)-depth-1,level(x-1)-depth+1);
            level(x)=depth+offset;
            int h=10+int(3*std::sin(.34*x+alt)+2.2*std::sin(.149*x+chapter));
            int edge=std::min(x-vaultStart,vaultEnd-x);
            if(edge<5)h=std::min(h,2+edge*2);
            int ceilingAt=std::max(y(x)+4,depth-h);
            if(x>=start-2&&x<=finish+2)ceilingAt=std::min(ceilingAt,level(x)-7);
            if(std::abs(x-tx)<9)ceilingAt=std::min(ceilingAt,depth-8);
            if(std::abs(x-start)<5||std::abs(x-finish)<5)ceilingAt=depth-8;
            block(map,x,ceilingAt,1,level(x)-ceilingAt,TileKind::Air);
        }
        for(int mouth:{start,finish}){
            int lip=y(mouth);
            int l=mouth-4,w=9;
            // Soft lips flatten over eight columns, so S + Jump can be used
            // anywhere on the central trapdoor. Ungraded edges meet the road.
            for(int a=l;a<l+w;a++){
                int original=y(a);
                int bed=std::min(original,lip);
                block(map,a,bed,1,depth-bed,TileKind::Air);
                floor[a]=lip;
            }
            // Sediment and fractured rock bulge outward behind the iron
            // uprights. The natural pockets meet the shaft without breaking
            // the grade at either mouth or the two protected floors.
            for(int d:{-1,1})for(int j=0;j<4;j++){
                int col=mouth+d*(5+j);
                int cap=std::max(y(col),lip)+3+j/2;
                for(int u=cap;u<depth-4;u++){
                    float cut=1.55f+1.55f*std::sin(u*.72f+d*alt)+.85f*std::cos(.45f*u+mouth);
                    if(j<cut&&map.at(col,u)==TileKind::Stone)
                        map.tiles[u*map.w+col]=TileKind::Air;
                }
            }
            shelf(map,l,lip,w,TileKind::Platform);
            int k=0;
            for(int v=lip+3;v<depth;v+=3,k++){
                int side=(k+alt+(mouth==finish?1:0))%2;
                shelf(map,l+(side?5:0),v,4);
                if(v>lip+4&&v<depth-7&&k%3==1){
                    int u=mouth+(side?5:-5);
                    int low=*std::max_element(floor.begin()+u-4,floor.begin()+u+5);
                    if(v-low>=8)excavate(map,u,v-1,2+int(roll(s,k)%3),3,v+1);
                }
            }
            // Restoring the floor leaves the centre of the shaft in the
            // chamber rather than a blind drill hole through the floor.
            block(map,l,depth,w,2);
        }
        s.road.assign(floor.begin()+s.left,floor.begin()+s.right+1);
        if(s.buriedTask>=0){
            auto& p=s.tasks[s.buriedTask];
            p.x=float(pixel(tx));p.y=float(depth*Tile);
        }else{
            s.vaultX=pixel(tx);s.vaultY=depth*Tile;s.vaultChamber=1;
        }
        if(s.theme==0||s.theme==2||s.theme==4||s.theme==6){
            S wall=s.theme==0?S::Crypt:s.theme==2?S::Foundry:s.theme==4?S::Library:S::Conservatory;
            house(map,wall,tx-6,depth,13,1,true);
        }
        if(s.theme==1||s.theme==5){
            for(int j=-1;j<=1;j++){
                int x=tx+3*j;
                if(map.at(x,depth-4)==TileKind::Air)shelf(map,x,depth-4,3,j==0?TileKind::Spirit:TileKind::Material);
            }
        }
        // A dry stone lip and a real shallow spring below the dripstone.
        if(s.theme==3||s.theme==6){
            int mid=tx-start>finish-tx?(tx+start)/2:(tx+finish)/2;
            int f=depth;
            for(int x=mid-7;x<=mid+7;x++){
                if(x==start||x==finish)continue;
                block(map,x,f-5,1,5,TileKind::Air);
                block(map,x,f,1,5);
            }
            block(map,mid-3,f,7,2,TileKind::Air);
            fillBasin(map,{mid-4,mid+4,f,f+2},f);
        }
        // A hollow is not a penalty for a missed jump. Each chamber contains a
        // distinct local inhabitant and an all-form escape at the opposite lip.
        int enemyX=tx+5;
        enemy(map,float(pixel(enemyX)),float(depth*16),int(roll(s,65)%4),firstEnemy+index*foesPerSite+7);
    }
