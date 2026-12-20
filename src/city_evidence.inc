    // All twelve personal stories have physical evidence. Each district has
    // multiple playable streets, so a late arrival can recover clues without
    // replaying a previous case. The space reserved for quests is never dug out.
    void hiddenStories(){
        auto& discoveries=game.route.evidence;
        auto free=[&](int x,int y){
            if(x<2||x>=map.w-2||y<3||y>=map.h-1)return false;
            auto base=map.at(x,y);
            if(base!=TileKind::Platform&&base!=TileKind::Stone)return false;
            if(base==TileKind::Stone&&stoneGrade(map,x,y).angled())return false;
            for(int row=y-2;row<y;row++){
                auto t=map.at(x,row);
                if(t!=TileKind::Air&&t!=TileKind::Platform&&t!=TileKind::Water)return false;
            }
            for(auto& o:map.objects)
                if(std::abs(pixel(x)-o.x)<62&&std::abs(y*Tile-o.y)<47)return false;
            return true;
        };
        auto set=[&](int k,int station,int x,int y,Discovery::Spot spot){
            if(!free(x,y))return false;
            discoveries[k]={station,pixel(x),y*Tile,spot};
            object(map,ObjectKind::Trace,float(pixel(x)),float(y*Tile),k,"LOST PROPERTY");
            return true;
        };
        for(auto& item:discoveries)item={};
        auto& first=site(0);
        // At street level, away from the first ember and its witness.
        for(int x=first.left+23;x<first.right-14;x++){
            if(first.chamber&&(std::abs(pixel(x)-first.west)<94||std::abs(pixel(x)-first.east)<94))continue;
            if(set(0,0,x,y(x),Discovery::Hearth))break;
        }
        // An attic reached by stairs in *both* realms. Do not put the clue on
        // a phase-locked rung; the player needs a free hand to switch worlds.
        for(int i=1;i<6&&discoveries[1].site<0;i++){
            auto& s=site(i);
            for(auto& b:map.buildings){
                if(b.x<s.left||b.x>=s.right||b.buried||b.style==S::Aqueduct)continue;
                int row=b.floor-b.levels*6;
                for(int j=2;j<b.width-2;j++){
                    int x=b.x+j;
                    if(map.at(x,row)!=TileKind::Platform)continue;
                    if(set(1,i,x,row,Discovery::Attic))break;
                }
                if(discoveries[1].site>=0)break;
            }
        }
        if(chapter==1){
            for(int i=0;i<siteCount;i++)if(site(i).valveLeft>=0){
                auto& s=site(i);
                if(set(2,i,(s.valveLeft+s.valveRight)/2+4,s.bed,Discovery::Canal))break;
            }
        }
        for(int i=2;i<siteCount&&discoveries[2].site<0;i++){
            auto& s=site(i);
            if(!s.chamber)continue;
            int row=s.deep/Tile;
            for(int dx=7;dx<(s.east-s.west)/16-4;dx++){
                int x=s.west/16+dx;
                if(map.at(x,row-1)==TileKind::Air&&map.at(x,row)==TileKind::Stone&&
                    set(2,i,x,row,Discovery::Underground))break;
            }
        }
        // The last few columns of every site are guaranteed to be level and
        // walkable, even if a future trial has no roof or lower chamber.
        for(int k=0;k<3;k++)if(discoveries[k].site<0){
            int i=std::min(8,k+1);
            for(int x=site(i).right-12;x<site(i).right-1;x++)if(set(k,i,x,y(x),Discovery::Hearth))break;
        }
    }
