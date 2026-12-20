// Each move takes one reading of the player. Moving, retreating beyond
// the alert radius, or shifting after the tell never updates that reading.
namespace street {
namespace {
void brace(Game& g,Enemy& e){
    e.phase=1;e.timer=e.telegraph=prepare(e.kind);e.vx=0;e.actionTime=0;
    e.stampSpirit=g.spirit;e.aimX=g.player.x;e.aimY=g.player.y;
    e.baseX=e.x;e.baseY=e.y;
    if(airborne(e.kind))e.vy=0;
}
void relax(Enemy& e,float opening,float delay){
    e.phase=3;e.timer=opening;e.attackCd=opening+delay;e.telegraph=0;e.vx=0;
    if(airborne(e.kind))e.vy=0;
}
void shoot(Game& g,Enemy& e){
    bool bow=e.kind==5,snuff=e.kind==1;
    float y=e.y-muzzle(e.kind);
    float angle=std::atan2(e.aimY-14-y,e.aimX-e.x);
    float pace=bow?205.f:snuff?120.f:122.f;
    Projectile p{e.x,y,std::cos(angle)*pace,std::sin(angle)*pace,
        e.kind==7?2.93f:3.f,bow?-1:snuff?1:5,bow?12.f:snuff?8.f:10.f,true,bow?3.f:4.f};
    if(!bow)p.plane=e.stampSpirit?2:1;
    if(e.kind==7)p.special=5;
    g.projectiles.push_back(p);
    relax(e,e.kind==7?.62f:.4f,1.86f);
}
void cut(Game& g,Enemy& e){
    float ahead=(g.player.x-e.x)*e.facing;
    int w=edge(g,e),h=height(e.kind);
    Rect bladeBox{e.x-(e.facing<0?w:0),e.y-h,float(w),float(h+3)};
    if(ahead>=0&&overlaps(bladeBox,g.player.rect()))g.damagePlayer(e.kind==0?9:16,e.x);
    if(e.kind!=0)g.burst(e.x+e.facing*w,e.y-3,e.kind==3?0x92b36c:0xc3c8d3,5);
    // The flash and the dangerous frame coincide. A player stepping in
    // after the edge passes is safe during the rest of the follow-through.
    e.phase=2;e.actionTime=0;e.timer=.15f;
}
void approach(Game& g,Enemy& e,float dx,float dy,float slow){
    int k=e.kind;
    float dist=std::abs(dx),rise=std::abs(dy);
    bool close=dist<(k==7?350:340)&&rise<(airborne(k)?184:160);
    bool ready=e.attackCd<=0;
    if(!close){
        if(airborne(k)){e.vx=0;e.vy=std::sin(g.time*2+e.id)*12;}
        else e.vx=std::sin(g.time*.7f+e.id)*12;
        return;
    }
    if(k==2){
        e.vx=e.facing*(dist<88?-31.f:dist>145?62.f:0.f)*slow;
        e.vy=std::clamp(dy-48.f+std::sin(g.time*3+e.id)*24,-65.f,68.f)*slow;
        if(ready&&dist<212&&rise<128)brace(g,e);
    }else if(k==7){
        e.vx=std::clamp(dx-e.facing*130.f,-55.f,55.f)*slow;
        e.vy=std::clamp(dy-65+std::sin(g.time*2+e.id)*26,-65.f,65.f)*slow;
        if(ready)brace(g,e);
    }else if(k==1||k==5){
        e.vx=(dist<120?-e.facing*35.f:dist>220?e.facing*30.f:0)*slow;
        if(ready&&e.grounded)brace(g,e);
    }else if(k==6||k==8){
        e.vx=k==6?e.facing*60.f*slow:0;
        if(ready&&dist<span(k)+8&&rise<77&&e.grounded)brace(g,e);
    }else{
        if(e.hitFlash<=0)e.vx=e.facing*(k==4?23.f:k==3?30.f:45.f)*slow;
        if(ready&&dist<=reach(k)&&rise<32&&e.grounded)brace(g,e);
    }
}
void unleash(Game& g,Enemy& e){
    const int k=e.kind;
    e.telegraph=0;e.actionTime=0;
    if(blade(k))cut(g,e);
    else if(k==2){
        e.phase=2;
        const float dx=e.aimX-e.x,dy=e.aimY-6-e.y;
        float distance=std::max(1.f,std::hypot(dx,dy));
        e.vx=dive()*dx/distance;e.vy=dive()*dy/distance;
        e.timer=(distance+17.f)/dive();
    }else if(k==6||k==8){
        e.phase=2;e.timer=1.36f;e.vx=e.facing*speed(k);e.vy=-lift(k);
    }else shoot(g,e);
}
void fly(Game& g,Enemy& e){
    Rect box=e.rect();box.x+=e.vx*g.dt;box.y+=e.vy*g.dt;
    bool diving=e.kind==2&&e.phase==2;
    if(diving){
        if(g.blocked(box)){relax(e,1.06f,.7f);g.burst(e.x,e.y-8,0xd5cab2,5);return;}
        e.x+=e.vx*g.dt;e.y+=e.vy*g.dt;
        if(overlaps(box,g.player.rect())){g.damagePlayer(10,e.x);relax(e,.74f,.87f);}
        else if(e.timer<=0)relax(e,.74f,.87f);
        return;
    }
    box=e.rect();box.x+=e.vx*g.dt;
    if(!g.blocked(box))e.x+=e.vx*g.dt;
    box=e.rect();box.y+=e.vy*g.dt;
    if(!g.blocked(box))e.y+=e.vy*g.dt;
}
void land(Game& g,Enemy& e){
    if(overlaps(g.player.rect(),e.rect()))g.damagePlayer(e.kind==8?15:11,e.x);
    if(e.grounded){
        if(e.kind==6)for(int d:{-1,1})
            g.projectiles.push_back({e.x,e.y-6,d*65.f,0,1.5f,3,8,true,5});
        g.burst(e.x,e.y-2,e.kind==6?0xb4d565:0xae8a6b,7);
        relax(e,e.kind==8?.93f:.7f,1.36f);
    }else if(e.timer<=0)relax(e,.6f,1.4f);
}
}
void act(Game& g,Enemy& e,float dx,float dy,float slow){
    int k=e.kind;
    if(e.phase==0)approach(g,e,dx,dy,slow);
    else if(e.phase==1){
        e.vx=0;e.timer-=g.dt*(.76f+.24f*slow);
        e.telegraph=std::max(0.f,e.timer);
        if(e.timer<=0)unleash(g,e);
    }else if(e.phase==2){
        e.actionTime+=g.dt;e.timer-=g.dt;
        if(blade(k)&&e.timer<=0)relax(e,k==4?.96f:k==3?.66f:.29f,.88f);
    }else{
        e.timer-=g.dt;e.vx*=.8f;
        if(k==2)e.vy=e.timer<.32f?-36.f:0;
        if(e.timer<=0)e.phase=0;
    }
    if(airborne(k)){fly(g,e);return;}
    if(e.grounded&&e.vx!=0&&e.phase!=2){
        auto foot=g.room().at(int((e.x+sign(e.vx)*16)/Tile),int((e.y+5)/Tile));
        if(!g.tileSolid(foot,g.spirit)&&foot!=TileKind::Platform)e.vx=0;
    }
    e.vy=std::min(e.vy+700*g.dt,350.f);
    g.moveEnemy(e,e.vx*g.dt,e.vy*g.dt);
    if((k==6||k==8)&&e.phase==2)land(g,e);
}
}
