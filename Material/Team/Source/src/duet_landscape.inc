// A wind well is the common service connection between three independent
// spaces. The original two climbs either side of each are always usable.
void landscape(Room& m){
    using T=TileKind;
    constexpr T rock=T::Stone,air=T::Air,board=T::Platform,live=T::Material,echo=T::Spirit;
    struct Section {int x,y;};
    for(int d=0;d<districts;d++){
        int offset=80*d;
        auto& a=house(d);
        auto put=[&](int x,int y,T tile){
            if((x>=48&&y>=39)||(x<=28&&y>=55)||(x<=16&&y>=40))return;
            if(x>=2&&x<(d==5?42:72)&&y>8&&y<=81)m.tiles[offset+x+y*m.w]=tile;
        };
        auto get=[&](int x,int y){return m.at(offset+x,y);};
        auto bed=[&](int start,int roof,int depth,std::initializer_list<Section> end){
            for(auto s:end)while(start<s.x){
                int x=start++;
                for(int y=roof;y<s.y;y++)put(x,y,air);
                for(int y=s.y;y<s.y+depth;y++)put(x,y,rock);
            }
        };
        auto shelf=[&](int x,int y,int width,T t){
            for(int u=x;u<x+width;u++)if(get(u,y)==air)put(u,y,t);
        };
        auto open=[&](int u,int v,int rx,int ry){
            for(int x=u-rx;x<=u+rx;x++)for(int y=v-ry;y<=v+ry;y++)
                if(y>=30&&(x-u)*(x-u)*ry*ry+(y-v)*(y-v)*rx*rx<=rx*rx*ry*ry&&get(x,y)==rock)put(x,y,air);
        };
        auto tooth=[&](int u,int v,int h,int width,int slope){
            for(int j=0;j<h;j++){
                int dx=width*(h-j)/h,base=u+slope*j/4;
                for(int q=-dx;q<=dx;q++)if(get(base+q,v+j)==air)put(base+q,v+j,rock);
            }
        };
        // The river carved these chambers first. Only stone in their central
        // fields is dressed. The east relay and the bed of the archive stay.
        for(int x=29;x<46;x++){
            for(int y=46;y<=55;y++)put(x,y,air);
            for(int y=65;y<=74;y++)put(x,y,air);
        }
        switch(d){
        case 0: // Sail loft with a curved cutting bench and drying gallery.
            bed(19,36,2,{{31,42},{32,41},{33,40},{36,42},{37,41},{42,40},{43,41},{47,42}});
            open(29,36,6,5);shelf(18,38,5,live);shelf(14,35,5,echo);
            tooth(27,43,8,5,-2);tooth(44,43,4,3,1);
            open(35,50,10,5);
            bed(29,55,2,{{31,61},{32,60},{37,59},{40,59},{41,60},{43,61},{45,60},{48,59}});
            shelf(24,52,5,live);shelf(29,49,5,echo);
            open(41,68,10,5);
            bed(29,74,3,{{31,79},{32,78},{33,77},{36,76}});
            tooth(38,62,7,5,2);
            break;
        case 1: // Dye vats and folded chalk, the highest vault west of the archive.
            bed(18,36,3,{{24,42},{25,41},{33,42},{34,41},{39,42},{40,41},{41,40},{44,39},{45,40},{46,41},{47,42}});
            open(36,35,7,5);tooth(28,29,6,3,-1);
            tooth(22,43,10,5,-1);tooth(44,41,10,3,-1);
            bed(29,54,4,{{31,60},{32,59},{33,58},{34,57},{36,56},{37,59},{40,57},{41,58},{43,59},{44,58},{47,57}});
            open(39,50,8,4);
            tooth(33,60,12,3,-1);tooth(45,61,6,3,2);
            shelf(21,53,6,echo);shelf(28,52,4,live);shelf(41,53,5,echo);
            bed(29,74,4,{{31,80},{32,79},{33,78},{34,77},{35,76},{38,79},{42,78},{43,77},{44,76},{48,75},{49,76},{50,77},{51,78}});
            shelf(36,72,6,echo);
            break;
        case 2: // Hollow piers of the old gauge. The covered cistern is flooded later.
            bed(21,37,2,{{29,42},{30,41},{31,42}});
            bed(39,39,2,{{40,41},{46,42}});
            tooth(27,43,5,4,0);tooth(37,44,8,3,0);
            open(29,50,7,6);
            bed(29,55,4,{{33,61},{34,60},{40,59},{41,60},{43,59},{45,60},{47,61}});
            shelf(28,54,7,echo);shelf(30,51,4,live);shelf(18,48,4,live);
            tooth(32,65,4,3,2);tooth(47,61,10,4,0);
            break;
        case 3: // Three breathing lobes under the organ. The return ledge is in Spirit.
            open(29,36,8,8);
            bed(18,34,3,{{21,42},{23,43},{25,42},{26,41},{27,40},{30,39},{31,40},{32,41},{36,42},{37,43},{45,42},{47,41}});
            tooth(25,44,7,4,1);tooth(40,44,6,4,-1);tooth(46,44,8,3,1);
            bed(29,53,3,{{32,58},{34,59},{37,60},{41,59},{42,58},{43,57},{45,56},{46,57},{47,58}});
            shelf(20,53,5,live);shelf(24,50,5,echo);shelf(41,53,4,live);
            tooth(37,62,9,4,0);tooth(43,63,5,6,-1);
            bed(29,73,3,{{31,78},{36,79},{38,80},{40,79},{41,78},{42,77},{43,76},{46,75},{49,76},{50,77},{51,78}});
            shelf(35,73,4,board);shelf(39,71,5,echo);break;
        case 4: // Cooling trenches over the real oil bed.
            open(37,35,5,7);
            bed(19,36,4,{{20,42},{21,41},{24,40},{25,41},{30,42},{31,41},{34,42},{35,41},{36,40},{40,39},{41,40},{42,41},{44,42},{47,43}});
            open(29,48,9,4);
            tooth(41,43,8,5,2);
            bed(29,54,3,{{32,59},{35,60},{36,59},{37,58},{40,57},{41,58},{42,59},{43,60},{46,61},{47,60}});
            tooth(37,60,9,4,2);tooth(28,61,7,3,2);
            shelf(25,49,5,echo);shelf(40,53,8,live);
            shelf(27,72,6,echo);shelf(33,74,6,board);shelf(42,74,6,board);break;
        case 5: // The west gallery ends at the locked stone of the Crown.
            open(28,34,7,4);
            bed(18,35,3,{{20,42},{21,41},{22,40},{25,39},{26,40},{27,41},{30,42},{32,43},{37,42},{42,42}});
            tooth(29,43,8,6,-1);tooth(40,44,7,4,1);
            bed(29,54,4,{{31,56},{32,57},{33,58},{37,59},{40,59},{42,58}});
            open(28,54,5,3);shelf(31,52,4,echo);shelf(37,54,5,live);
            tooth(37,62,11,4,1);
            bed(29,74,4,{{31,78},{32,79},{38,80},{39,79},{40,78},{42,77}});
            shelf(35,75,5,echo);break;
        case 6: // Greenhouse terraces cut into the seaward flank.
            open(36,37,9,6);
            bed(21,36,2,{{23,41},{27,40},{28,41},{34,42},{35,43},{42,42},{44,41},{45,42}});
            tooth(25,42,9,5,-2);
            bed(29,54,2,{{31,59},{36,60},{37,59},{40,58},{41,57},{43,56},{46,57},{47,58}});
            open(34,67,5,4);tooth(43,59,12,4,2);
            bed(29,74,3,{{30,79},{33,80},{34,79},{35,78},{36,77}});
            shelf(21,51,6,live);shelf(27,48,6,echo);shelf(34,52,4,live);
            break;
        }
        // Preserve the load-bearing patch under the resident of the middle
        // level. The foot of a wind well goes no lower than the next water table.
        for(auto& e:m.spawns)if(e.id==200+3*d){
            int local=int(e.x/Tile)-offset,py=int(e.y/Tile);
            for(int x=local-1;x<=local+1;x++){
                for(int y=py-3;y<py;y++)put(x,y,air);
                put(x,py,rock);put(x,py+1,rock);
            }
        }
        for(int y=37;y<(d==2?76:d==6?78:a.bed);y++)for(int x=a.pipe-1;x<=a.pipe+1;x++)
            put(x,y,y==42||y==59?board:air);
        // Open the hillside rather than drawing a painted door onto
        // the rock. The other bank of each passage has the opposite seal.
        if(d==4){
            for(int x=20;x<=41;x++){
                int roof=x<23||x>=39?25:x<26||x>=36?24:23;
                for(int y=roof;y<28;y++)put(x,y,x==21?live:x==39?echo:air);
            }
        }else if(d==6){
            for(int x=21;x<45;x++){
                int roof=x<24?26:x<26?25:x<29?24:x<31?23:x<36?22:x<39?23:x<41?24:x<43?25:26;
                for(int y=roof;y<28;y++)put(x,y,x==24?echo:x==41?live:air);
                if(x>25&&x<32)shelf(x,25,1,live);
                if(x>31&&x<36)shelf(x,24,1,echo);
            }
            // Leave the marker and its slab at 45/26 intact. The crawl
            // channel goes one course deeper and opens onto the stone beach.
            for(int x=43;x<=47;x++)for(int y=27;y<=28;y++)put(x,y,air);
            for(int x=43;x<=47;x++)put(x,26,board);
        }
        if(lip(d)<42){
            for(int y=lip(d);y<42;y++)for(int x=a.pipe-1;x<=a.pipe+1;x++)
                put(x,y,(y-lip(d))%3==0?board:air);
        }
        // Fins down the sides keep it possible to jump out at either end.
        // No fin occupies the central downdraft.
        for(int n=0;n<11;n++){
            int y=45+3*n;
            if(y>75||y>=a.bed-1||std::abs(59-y)<3)continue;
            int x=a.pipe+(n%2?-3:1);
            shelf(x,y,3,board);
        }
    }
}
