// Offset elliptical cuts create walkable pockets and collapsed upper galleries.
// Only natural stone is removed. Platforms, world seals and resonators stay put.
// Run before the reservoirs settle so a bore cannot drain a completed pool.
namespace {
void excavate(Room& r,int x,int y,int a,int b,int bottomLimit){
    for(int i=-a;i<=a;++i){
        int h=int(std::sqrt(std::max(0.,1.-double(i*i)/(a*a)))*b+.35);
        int col=x+i;
        if(col<=0||col>=r.w-1)continue;
        for(int j=std::max(1,y-h);j<=std::min(bottomLimit,y+h);j++)
            if(r.at(col,j)==TileKind::Stone)r.tiles[j*r.w+col]=TileKind::Air;
    }
}

void erode(Room& r,int start,int id,bool deep){
    // A chain of variable-width caves under the old road. A stone lintel
    // is left over the descent, and a bed is retained beneath every building.
    int hollow=34+((id*7)%3);
    for(int col=10;col<57;col+=7){
        int arch=2+((id+col*3)%4);
        int span=4+((id*3+col)%5);
        excavate(r,start+col,hollow+1,span,arch,38);
    }
    if(id==2){
        // The upper reservoir needs its complete bed at row 32.
        block(r,start+38,32,16,1);
        for(int x=21;x<=24;x++)block(r,start+x,30,1,1);
    }
    if(!deep){
        // Each small region has a further grotto, not another junction.
        int pocket=id==6?14:id==11?36:22;
        excavate(r,pocket,32,6,4,37);
        if(id==6)block(r,13,28,3,1);
        shelf(r,pocket-3,38,4,TileKind::Spirit);
        return;
    }

    // Each district has its own vertical silhouette. Pinch points change the
    // sightlines, broad bays give ranged builds room, spillways lead downward.
    struct Section {int head,waist,foot,side;};
    constexpr Section profile[]={{19,41,32,5},{38,26,51,6},{31,46,28,2},
        {47,35,43,3},{26,43,36,7},{28,49,41,5},{45,27,30,6}};
    auto f=profile[id];
    excavate(r,start+f.head,47,7+f.side,4,52);
    excavate(r,start+f.waist,47,7,2,52);
    excavate(r,start+f.foot,66,7+f.side,4,72);
    excavate(r,start+12+f.side,70,6,5,76);
    excavate(r,start+60-f.side,67,9,4,72);
    // Preserve the walking path beneath the hanging stone ribs. Their roots
    // taper sideways instead of leaving two identical straight pillars.
    for(int column:{34,46}){
        int top=column==34?47:66,anchor=start+column-1;
        int dir=(id+column)%3?-1:1;
        for(int i=0;i<9;i++){
            int x=anchor+dir*i/3;
            int width=std::max(1,6-i);
            for(int u=x-width/2;u<x+(width+1)/2;u++){
                int y=top+i;
                if(r.at(u,y)==TileKind::Air)block(r,u,y,1,1);
            }
        }
    }

    // A diagonal fissure from the old mine to a dry refuge. The corridor
    // doubles back over its entrance. Three low shelves let a Vessel return.
    int begin=start+3;
    for(int i=0;i<16;i++){
        int center=54+i;
        int u=begin+std::abs(i-6);
        excavate(r,u,center,4,3,74);
    }
    excavate(r,start+11,72,8,5,78);
    for(int k=0;k<6;k++){
        int u=begin+std::abs(3*k-6)-1;
        for(int j=0;j<3;j++)
            if(u+j>start&&u+j<start+20&&r.at(u+j,57+k*3)==TileKind::Air)shelf(r,u+j,57+k*3,1);
    }
    // Broken ledges run up only one side of each gallery. The middle is left
    // free for combat and the stairwells retain a continuous fall lane.
    if(id==1||id==4||id==6){
        for(int a=-4;a<=4;a++){
            int h=3-std::abs(a)/2;
            int x=start+35+a;
            for(int j=59-h;j<=61;j++)if(r.at(x,j)==TileKind::Air)block(r,x,j,1,1);
        }
    }
    for(int i=0;i<5;i++){
        int a=start+10+i*12+(id*7)%5;
        int high=61+((i+id)%3);
        if(a<start+20||(a>start+28&&a<start+44))excavate(r,a,high+5,4+i%2,3,69);
    }
    // Irregular alcoves break up the straight shaft walls but never remove the
    // actual central plank or the guaranteed floor at the end of a shaft.
    for(int a:{9,48,21,61}){
        int lo=a==9||a==48?43:60;
        int column=start+a+((a+id)%2?7:0);
        excavate(r,column,lo+1,2+(id+a)%4,4,lo+4);
        if(a==9||a==48)excavate(r,start+a+7,54,4,3,57);
        else excavate(r,start+a,70,3+(a+id)%4,6,75);
    }
    // Repair the safety of the permanent gallery settlements near the stairs.
    for(int x:{9,48})block(r,start+x,62,8,1);
    for(int x:{21,61})block(r,start+x,81,8,1);
    block(r,start+55,id==2?81:79+(4+id)%2,5,1);
}
// A bore may sever a small lip from an adjacent ceiling. Sweep loose
// fragments out of the route and record the outlines of load-bearing arches.
void braceCaverns(Room& r){
    std::vector<uint8_t> seen(r.tiles.size());
    std::vector<int> queue;
    for(int n=0;n<int(r.tiles.size());n++){
        if(seen[n]||r.tiles[n]!=TileKind::Stone)continue;
        int lo=r.w,hi=0,deep=0;
        queue.clear();queue.push_back(n);seen[n]=1;
        for(size_t i=0;i<queue.size();i++){
            int at=queue[i],x=at%r.w,y=at/r.w;
            lo=std::min(lo,x);hi=std::max(hi,x);deep=std::max(deep,y);
            for(int d:{1,-1,r.w,-r.w}){
                int z=at+d;
                if((d==-1&&x==0)||(d==1&&x==r.w-1)||z<0||z>=int(seen.size()))continue;
                if(!seen[z]&&r.tiles[z]==TileKind::Stone){queue.push_back(z);seen[z]=1;}
            }
        }
        if(deep==r.h-1)continue;
        if(queue.size()<=5){
            for(int at:queue)r.tiles[at]=TileKind::Air;
            continue;
        }
        int spacing=hi-lo>16?10:7;
        for(int x=lo+std::min(2,(hi-lo)/2);x<=hi;x+=spacing){
            int top=0;
            for(int at:queue)if(at%r.w==x)top=std::max(top,at/r.w);
            if(top<26)continue;
            int y=top+1;
            while(y<r.h&&r.at(x,y)!=TileKind::Stone)y++;
            if(y-top>=4)r.supports.push_back({x,top,y});
        }
    }
}
void carveNewCaverns(Room& main,std::vector<Room>& rooms){
    for(int i=0;i<7;i++)erode(main,80*i,i,true);
    // The old engine houses stand on a raised plinth above their galleries.
    for(int i=0;i<7;i++){
        int x=i*80+35;
        block(main,x,59,10,3);
        for(auto& e:main.spawns)if(e.x>(x-1)*Tile&&e.x<(x+10)*Tile&&e.y>=56*Tile&&e.y<=61*Tile){
            int u=int(e.x)/Tile,y=59;
            while(main.at(u,y-1)==TileKind::Stone&&y>55)--y;
            e.y=float(y*Tile);
        }
    }
    main.tiles[19*main.w+183]=TileKind::Air;
    duet::landscape(main);
    braceCaverns(main);
    for(int i:{4,6,8,11}){
        erode(rooms[i],0,i,false);
        block(rooms[i],1,1,78,6,TileKind::Air);
        braceCaverns(rooms[i]);
    }
}
}
