    // Each verdict takes place where the crime was committed. The flat
    // fighting core is flanked by different grades, cover and high ground.
    struct Court {
        S west,centre,east;
        int h1,h2,h3;
        int westRise,eastRise,westWidth,eastWidth;
    };
    const Court& court()const{
        static constexpr Court halls[12]={
            {S::Cottage,S::Inn,S::Belfry,          1,2,3, 2,-2, 9, 8},
            {S::Belfry,S::Gallery,S::Observatory, 3,2,2,-4, 2, 8,11},
            {S::Cottage,S::Conservatory,S::Crypt,  1,2,1, 4, 4,10, 9},
            {S::Observatory,S::Library,S::Belfry,  2,3,2,-2, 4,11, 8},
            {S::Fortress,S::Barracks,S::Fortress,  3,2,3, 4,-1,10,10},
            {S::Foundry,S::Foundry,S::Gallery,     3,2,1,-3,-4,11,12},
            {S::Gallery,S::Observatory,S::Belfry,  2,3,3,-2, 5,13, 7},
            {S::Crypt,S::Cathedral,S::Crypt,        1,3,1, 3, 3,13,13},
            {S::Barracks,S::Belfry,S::Conservatory,2,3,2,-3, 1,10,12},
            {S::Observatory,S::Gallery,S::Library,  3,2,1, 2,-5,11,10},
            {S::Fortress,S::Library,S::Foundry,    3,2,3,-4,-3,12,10},
            {S::Belfry,S::Cathedral,S::Foundry,    3,3,2, 5, 3, 8,11}
        };
        return halls[chapter];
    }
    void terrace(int centre){
        const auto& a=court();
        for(int d:{-1,1}){
            int rise=(d<0?a.westRise:a.eastRise);
            for(int j=12;j<35;j++){
                int delta=std::min({j-11,35-j,std::abs(rise)});
                floor[centre+d*j]=floor[centre]+(rise>0?-delta:delta);
            }
        }
    }
    void palace(Site& s,int b){
        const auto& a=court();
        // Leave a broad open sky above the kiteworks and the central glass
        // roof. Upper caves elsewhere meet the masonry rather than cutting it.
        int f=y(b);
        for(int j=-35;j<=35;j++){
            int x=b+j;
            int y0=(chapter==6||chapter==9)?0:std::max(0,f-32+int(2*std::sin(.19f*j)));
            if(ceiling[x]>y0){block(map,x,y0,1,ceiling[x]-y0,TileKind::Air);ceiling[x]=y0;}
        }
        building(b-23,a.westWidth,a.h1,a.west);
        building(b+23,a.eastWidth,a.h3,a.east);
        // Asymmetric maintenance landings bolted to each landmark. The
        // central floor remains clear for horizontal attacks. The east
        // stair admits a basic body, with no dependence on a drop or seal.
        static constexpr int steps[12][6]={
            {8,9,6,7}, {6,9,8,7}, {9,6,4,7}, {7,9,6,4,6,7},
            {8,6,9,7}, {6,5,8,7}, {8,5,7,9,5,7}, {7,5,8,6,4,7},
            {6,8,5,7,9,7}, {9,7,4,7}, {7,5,8,7}, {9,7,5,8,5,7}
        };
        static constexpr int west[12][4]={
            {-10,-8,-7}, {-9,-6}, {-7,-9,-6,-5}, {-9,-7,-5},
            {-9,-7,-9,-6}, {-8,-6,-9}, {-9,-7}, {-8,-9,-6,-8},
            {-10,-7,-5,-8}, {-7,-9,-6}, {-6,-9,-6}, {-7,-9,-6,-4}
        };
        auto ledge=[&](int offset,int up,int width){
            int left=b+offset-width/2;
            s.walks.push_back({left,f-up,width});
            shelf(map,left,f-up,width);
        };
        int levels=std::clamp(a.h2,1,(f-2)/6);
        for(int i=0;i<levels*2;i++){
            int offset=i==levels*2-1?7:steps[chapter][i];
            ledge(offset,(i+1)*3,i==levels*2-1?6:4);
        }
        for(int i=0;i<4&&west[chapter][i];i++)
            ledge(west[chapter][i],(i+1)*3,4+(chapter+i)%2);
        s.vaultX=pixel(b+7);s.vaultY=(f-levels*6)*Tile;
        for(int dir:{-1,1}){
            int x=dir<0?b-17:b+12;
            TileKind side=(dir<0)^(chapter%2==0)?TileKind::Material:TileKind::Spirit;
            int height=std::min(f,y(b+dir*23))-6;
            bool free=true;
            for(int q=x;q<x+5;q++)if(map.at(q,height)!=TileKind::Air)free=false;
            if(free)shelf(map,x,height,5,side);
        }
    }
