// Field geometry lives separately from the art pass. Windows, stairs and
// lintels snap to these dimensions. The player can enter every ground floor.
namespace {
using Style=Structure;

void house(Room& r, Style style,int x,int base,int w,int levels,bool below=false) {
    // Set a real foundation. Merchant counters and ramparts cannot float above
    // a slope, and excavated lower rooms must keep their stairs clear.
    if(!below&&style!=Style::Aqueduct){
        for(int col=x;col<x+w;col++){
            for(int y=base-6*levels;y<base;y++)
                if(y>0&&r.at(col,y)==TileKind::Stone)r.tiles[y*r.w+col]=TileKind::Air;
            for(int y=base;y<std::min(34,base+6)&&r.at(col,y)==TileKind::Air;y++)r.tiles[y*r.w+col]=TileKind::Stone;
        }
    }
    r.buildings.push_back({style,x,base,w,levels,unsigned(x*31+base*7+int(style)*373),below});
    auto deck=[&](int left,int y,int len){
        for(int i=0;i<len;i++)if(r.at(left+i,y)==TileKind::Air)
            r.tiles[y*r.w+left+i]=TileKind::Platform;
    };
    for(int i=0;i<levels;i++){
        // A broad one-way loft and a landing halfway up the stairs.
        int y=base-6*i;
        int stair=(i&1)?x+w-5:x+1;
        if(!(below&&levels==1)){
            deck(stair,y-3,4);
            deck(x,y-6,w);
        }
    }
}

void buildStreets(Room& main,std::vector<Room>& rooms){
    // Surface grade changes at authored breakpoints. Keep the last descent
    // and first refuge of each district clear across versions of the save.
    auto contour=[](Room& r,int off,std::initializer_list<std::pair<int,int>> sections){
        int x=17;
        for(auto stop:sections){
            while(x<stop.first){
                int col=off+x++;
                block(r,col,1,1,stop.second-1,TileKind::Air);
                int stairRoof=x-1>=58?std::min(34,23+2*((73-x)/2)):34;
                block(r,col,stop.second,1,stairRoof-stop.second);
            }
        }
    };
    // Trade quarter, a terraced chapel and a sloping bridge to the parapet.
    contour(main,0,{{18,27},{19,26},{21,25},{22,24},{23,23},{26,22},{29,21},{38,25},{40,24},{43,25},{44,26},{45,27},{46,28},{52,28},{54,27},{57,26},{61,25},{65,26},{67,28}});
    block(main,29,19,1,6,TileKind::Material);
    block(main,36,19,1,6,TileKind::Material);
    shelf(main,29,19,8,TileKind::Material);
    shelf(main,23,21,3,TileKind::Material);
    shelf(main,35,16,6,TileKind::Spirit);
    house(main,Style::Inn,2,28,15,2);
    house(main,Style::Belfry,29,25,8,3);
    house(main,Style::Cottage,46,28,6,1);
    house(main,Style::Fortress,54,26,10,3);
    // Cloister. A sunken drill court lies under the high campanile.
    contour(main,80,{{20,27},{23,25},{30,22},{33,23},{37,24},{40,26},{44,25},{47,26},{63,28},{67,28}});
    house(main,Style::Barracks,82,28,13,2);
    house(main,Style::Belfry,103,22,8,3);
    house(main,Style::Gallery,113,25,11,1);
    house(main,Style::Fortress,139,28,8,3);
    shelf(main,115,20,5,TileKind::Spirit);
    // The library is on two banks. The east sluice is a separate, sunken floor.
    house(main,Style::Library,162,28,13,3);
    int steps[]={27,26,24,23,21};
    for(int i=0;i<5;++i){
        block(main,184+i,17,1,steps[i]-17,TileKind::Air);
        block(main,184+i,steps[i],1,33-steps[i]);
    }
    house(main,Style::Observatory,189,19,9,2);
    house(main,Style::Aqueduct,199,28,14,1);
    house(main,Style::Library,214,28,13,2);
    shelf(main,200,21,5,TileKind::Spirit);
    // Cathedral. A nave sunk under a processional gallery. The west clerestory
    // and the suspended organ loft give two ways through the choir's arena.
    contour(main,240,{{18,28},{23,25},{27,26},{31,27},{37,28},{43,25},{46,26},{49,27},{66,28}});
    house(main,Style::Crypt,242,28,13,1);
    house(main,Style::Belfry,258,25,7,3);
    house(main,Style::Cathedral,265,28,22,3);
    house(main,Style::Gallery,287,28,12,1);
    house(main,Style::Belfry,299,28,8,3);
    shelf(main,271,18,5,TileKind::Spirit);
    shelf(main,279,25,5); // raised organ loft with the garden door
    // Foundry: an elevated pouring floor followed by a broad gantry.
    contour(main,320,{{20,28},{23,25},{27,22},{31,20},{35,21},{39,22},{42,25},{48,28},{52,27},{61,28},{65,26},{68,28}});
    house(main,Style::Foundry,322,28,13,2);
    house(main,Style::Foundry,343,22,15,2);
    house(main,Style::Aqueduct,363,28,8,1);
    house(main,Style::Foundry,373,28,8,3);
    shelf(main,360,19,5,TileKind::Spirit);
    // The keep has a gatehouse, banner hall, open causeway and two towers.
    contour(main,400,{{18,28},{22,25},{24,24},{29,22},{31,23},{34,24},{40,25},{42,27},{48,28},{62,28},{65,26},{68,28}});
    house(main,Style::Fortress,402,28,13,3);
    house(main,Style::Fortress,423,22,7,3);
    house(main,Style::Gallery,430,25,11,2);
    house(main,Style::Cathedral,445,28,15,3);
    house(main,Style::Fortress,460,28,8,4);
    shelf(main,431,15,6,TileKind::Spirit);
    // Dawn is open sky over a stepped orchard and an abandoned orangery.
    contour(main,480,{{21,28},{24,27},{26,25},{29,22},{32,20},{36,19},{39,20},{41,22},{44,23},{48,26},{51,28},{55,29},{59,30},{63,28},{66,27},{68,28}});
    block(main,481,1,78,6,TileKind::Air);
    house(main,Style::Cottage,483,28,10,1);
    house(main,Style::Conservatory,509,20,9,2);
    shelf(main,521,18,5,TileKind::Spirit);
    // The net loft at the end of the long sail. These steps lead back
    // from the tidal pocket without putting a floor across its surface.
    shelf(main,544,18,4);
    shelf(main,542,21,3);
    shelf(main,545,24,3);
    // Shallow and deep building silhouettes must not obstruct shaft landings.
    for(int i=0;i<7;i++){
        constexpr Style cellar[]={Style::Crypt,Style::Barracks,Style::Library,Style::Crypt,Style::Foundry,Style::Gallery,Style::Conservatory};
        int o=i*80;
        house(main,cellar[i],o+19,42,11,1,true);
        house(main,cellar[(i+3)%7],o+35,59,10,1,true);
        house(main,cellar[i],o+51,i==2?81:79+(4+i)%2,9,1,true);
    }

    // Stairs lead to a functioning balcony. Items and characters keep their
    // identifiers, but stand on the new surfaces rather than at the old height.
    auto ground=[](const Room& room,int x){
        for(int y=18;y<34;y++)if(room.at(x,y)==TileKind::Stone&&room.at(x,y+1)==TileKind::Stone)return y;
        return 28;
    };
    auto settle=[&](Room& r){
        for(auto& o:r.objects){
            if(o.y>520||o.kind==ObjectKind::Door||o.kind==ObjectKind::Forge||o.kind==ObjectKind::Resonator)continue;
            int x=int(o.x)/Tile;
            if(r.id==0&&o.kind==ObjectKind::Memory&&o.id==13)continue;
            o.y=float(ground(r,x)*Tile);
        }
        for(auto& s:r.spawns)if(s.y<=520){
            int y=ground(r,int(s.x)/Tile);
            s.y=float(y*Tile-(s.kind==2?70:0));
        }
    };
    // Side districts have their own traversable profiles. The observatory
    // keeps its dual-world resonator spacing.
    contour(rooms[4],0,{{18,28},{19,27},{20,26},{22,25},{24,24},{25,25},{27,26},{28,25},{29,24},{30,23},{31,22},{32,21},{35,19},{36,20},{38,21},{39,22},{40,23},{42,24},{43,25},{45,26},{46,27},{48,28},{54,29},{57,28},{62,27},{65,28}});
    contour(rooms[6],0,{{21,28},{24,27},{27,24},{32,26},{36,27},{40,25},{44,23},{47,25},{50,27},{55,28},{60,26},{66,28}});
    contour(rooms[11],0,{{22,28},{26,25},{29,22},{37,19},{40,22},{44,25},{49,28},{57,26},{62,27},{67,28}});
    house(rooms[4],Style::Cottage,5,28,10,1);
    house(rooms[6],Style::Conservatory,27,26,12,2);
    house(rooms[8],Style::Observatory,3,28,12,2);
    house(rooms[11],Style::Cathedral,28,20,10,2);
    house(rooms[11],Style::Crypt,50,26,7,2);
    for(auto& o:rooms[6].objects)if(o.kind==ObjectKind::Reliquary&&o.id==36)o.x=694;
    settle(main);
    for(int i:{4,6,11})settle(rooms[i]);
    for(auto& o:main.objects){
        if(o.kind==ObjectKind::Memory&&o.id==10)o.y=336;
        if(o.kind==ObjectKind::Memory&&o.id==52){o.x=2560+824;o.y=480;}
    }
}
}
