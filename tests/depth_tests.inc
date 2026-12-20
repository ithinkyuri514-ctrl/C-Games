// Actual held-jump traversal, with the authored map and default Vessel physics.
// Enemies are removed from these route fixtures so AI cannot mask a blocked exit.
void depthRoutes(){
    auto g=fresh();
    auto steer=[&](float target){
        Input in;const float delta=target-g.player.x;
        const float stopping=g.player.vx*std::abs(g.player.vx)/1460.f;
        in.right=delta>std::max(2.f,stopping);in.left=delta<std::min(-2.f,stopping);
        return in;
    };
    auto leap=[&](float x,float y){
        for(int frame=0;frame<100;frame++){
            Input in=steer(x);in.jump=true;in.jumpPressed=frame==0;tick(g,in);
            if(frame>12&&g.player.grounded&&close(g.player.y,y,.2f)&&std::abs(g.player.x-x)<23)return true;
        }
        return false;
    };
    for(int district=0;district<7;district++)for(int index=0;index<4;index++){
        const int x=district*80+(index==0?9:index==1?48:index==2?21:61);
        const int top=index<2?40:56,bottom=index<2?62:81;
        g.player=Player{};g.spirit=false;
        authoredRoom(g,0,(x+1.5f)*Tile,float((top+2)*Tile));
        check(close(g.player.y,float((top+2)*Tile)),"Shaft entrance does not have a stable landing");
        // The continuous central fall lane is reachable by walking off a ledge.
        for(int frame=0;frame<210;frame++)tick(g,steer(float((x+4)*Tile)));
        check(close(g.player.y,float(bottom*Tile)),"Shaft descent blocked in district "+std::to_string(district));
        const int last=(bottom-1-(top+2))/3;
        for(int step=last;step>=0;step--){
            const float tx=(x+(step%2?6.5f:1.5f))*Tile,ty=float((top+2+step*3)*Tile);
            check(leap(tx,ty),"Vessel cannot climb shaft "+std::to_string(index)+" in district "+std::to_string(district));
        }
    }
    // End-to-end routes begin at the original surface stair, descend through
    // both new strata, reach each quest record and return to the same surface.
    // No teleport or coordinate assignment occurs between these waypoints.
    auto walk=[&](float x,float y,bool jumping){
        for(int frame=0;frame<1500;frame++){
            Input in=steer(x);in.jump=jumping&&std::abs(x-g.player.x)>12;
            in.jumpPressed=in.jump&&frame%39==0;tick(g,in);
            if(std::abs(g.player.x-x)<4&&close(g.player.y,y,1)&&g.player.grounded)return true;
        }
        return false;
    };
    g.save.bosses.fill(true);
    for(int district:{0,2,4}){
        const float offset=district*1280.f;
        g.player=Player{};g.spirit=false;authoredRoom(g,0,offset+1184,448);
        check(walk(offset+832,992,false),"Surface stair does not connect to the buried workshops");
        check(walk(offset+1040,1296,true),"Workshops do not connect to the deep gallery");
        check(walk(offset+920,district==2?1296:1264,true),"Deep quest record cannot be reached by a Vessel");
        check(walk(offset+1040,1296,true),"Record chamber has no walkable return route");
        for(int n=7;n>=0;n--)check(leap(offset+(61+(n%2?6.5f:1.5f))*Tile,float((58+n*3)*Tile)),"Deep record return shaft is blocked");
        check(walk(offset+832,992,true),"Deep shaft cannot return to the workshops");
        for(int n=6;n>=0;n--)check(leap(offset+(48+(n%2?6.5f:1.5f))*Tile,float((42+n*3)*Tile)),"Workshop return shaft is blocked");
        check(leap(offset+872,672),"Shaft mouth cannot be crossed on the return route");
        check(walk(offset+1184,448,true),"Buried record route cannot return to the surface");
    }
    int deepRewards=0;
    for(const auto&o:g.rooms[0].objects)if((o.kind==ObjectKind::Memory&&o.id>=56&&o.id<=58)||(o.kind==ObjectKind::Reliquary&&o.id>=47&&o.id<=49)){
        deepRewards++;
        for(bool spirit:{false,true}){
            g.player=Player{};g.spirit=spirit;authoredRoom(g,0,o.x,o.y);tick(g,{},8);
            check(close(g.player.x,o.x)&&close(g.player.y,o.y)&&g.player.grounded&&!g.blocked(g.player.rect()),"Deep reward has an obstructed or unstable landing");
        }
    }
    check(deepRewards==6,"Expected three buried records and three deep inheritances");
    // The new strata cannot tunnel under any existing boss seal, even after a
    // realm change. These pillars deliberately stop short local loops at borders.
    for(int x:{158,318,442,478})for(int y=28;y<g.rooms[0].h;y++)
        check(g.rooms[0].at(x,y)==TileKind::Stone&&g.rooms[0].at(x+1,y)==TileKind::Stone,"A deep passage bypasses the guardian seal");
}
