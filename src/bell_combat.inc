// Each machine records the world where it was primed. A bolt can remain
// visible as a trace in the other world, but only its own walls can stop it.
namespace {
int realm(bool z){return z?2:1;}
void echoShot(Game& g,float x,float y,float a,float speed,float damage,int type,int plane=0,float size=5){
    Projectile p{x,y,speed*std::cos(a),speed*std::sin(a),3.25f,type,damage,true,size};
    p.plane=plane;g.projectiles.push_back(p);
}
void breakCycle(Game& g,Enemy& e,float delay){
    e.phase=3;e.timer=delay;e.actionTime=0;e.telegraph=0;e.vx=0;e.seam=delay;
    g.burst(e.x,e.y-27,0x75f3e1,13);g.sound(16,.55f);
    g.floatTexts.push_back({e.x,e.y-61,1.22f,city::tr(g,"错拍","MISSED BEAT"),0x78f5e4});
    g.save.bell.parries=std::min(999999,g.save.bell.parries+1);g.progressDirty=true;
}
void imitate(Game& g,Enemy& e){
    float a=std::atan2(e.aimY-e.y+10,e.aimX-e.x);
    int f=e.facing;
    switch(e.imprint.move){
    case 1:{
        int count=e.imprint.flavor==3||e.imprint.flavor==8?5:3;
        for(int j=-count/2;j<=count/2;j++)
            echoShot(g,e.x,e.y-23,a+.21f*j,179,12,e.imprint.flavor,realm(e.stampSpirit));
        break;}
    case 2:
        e.vx=366.f*f;e.vy=-74;e.timer=.54f;break;
    case 3:
        for(int j=0;j<3;j++)echoShot(g,e.x,e.y-19,a,166+64.f*j,10,1,realm(e.stampSpirit),3.5f);
        break;
    default:{
        float reach=e.imprint.flavor==5?130.f:e.imprint.flavor==1?102.f:77.f;
        float dx=(g.player.x-e.x)*f,dy=std::abs(g.player.y-e.y);
        if(dx>=-13&&dx<reach&&dy<43&&g.spirit==e.stampSpirit)g.damagePlayer(17,e.x);
        echoShot(g,e.x,e.y-19,f>0?0.f:3.14159f,169,12,0,realm(e.stampSpirit),6);
        e.vx=f*124.f;e.timer=.36f;
        break;}
    }
}
}
void remember(Game& g,int move,int flavor){
    // Keep the last real input, never a key pressed in a paused menu.
    g.lastMove={move,flavor};
}
void lockOn(Game& g,Enemy& e){
    e.baseX=e.x;e.baseY=e.y;e.stampSpirit=g.spirit;e.imprint=g.lastMove;
    e.aimX=g.player.x;e.aimY=g.player.y;
    if(e.kind==10&&e.attackPattern==4)e.aimX=std::clamp(e.aimX+g.player.vx*.17f,e.x-235,e.x+235);
}
// The road wardens may hear a fighter on a gallery or in a tower.
// Nothing targets a foundry through the bedrock, or crosses a closed seal.
bool inArena(const Game& g,const Enemy& e){
    if(g.roomId!=0||e.kind<10||e.kind>12)return true;
    if(g.player.y>31*Tile||g.player.y<98)return false;
    for(auto q: {std::pair{158,0},std::pair{318,1},std::pair{442,1},std::pair{478,2}}){
        int x=q.first*Tile;
        if(!g.save.bosses[q.second]&&((g.player.x<x)!=(e.x<x)))return false;
    }
    return true;
}
int nextStrike(Game& g,Enemy& e){
    // Choose the order of each pair from the current range, retaining both.
    // The high singer opens with a drop if the player camps on a balcony.
    int n=e.patternIndex=(e.patternIndex+1)%6;
    static constexpr int seq[3][6]={{0,4,2,1,5,3},{0,5,1,2,4,3},{4,0,3,1,5,2}};
    if((n&1)==0){
        float distance=std::abs(g.player.x-e.x);
        e.reversePair=e.kind==11?(g.player.y<e.y-32||g.spirit):distance>(e.enraged?143.f:224.f);
    }
    return seq[e.kind-10][n^(e.reversePair?1:0)];
}
bool isCopy(const Enemy& e){
    return (e.kind==24&&e.attackPattern==18)||(e.kind==12&&e.attackPattern==4);
}
float copyWindow(const Game& g,const Enemy& e){
    if(!isCopy(e))return 0;
    if(e.kind==24?deposed(g):g.save.bell.fixed(Cam))return 1.54f;
    return relay::unlocked(g,2)?.85f:0.f;
}
bool copyBreak(Game& g,Enemy& e){
    float delay=copyWindow(g,e);
    if(delay>0&&e.stampSpirit!=g.spirit){
        breakCycle(g,e,delay);return true;
    }
    return false;
}
void copyFire(Game& g,Enemy& e){imitate(g,e);}

void alternate(Game& g,Enemy& e,float slow){
    int k=e.attackPattern;int f=e.facing;
    auto& p=g.player;
    constexpr float pi=3.14159265f;
    const float dt=g.dt*(.77f+.23f*slow);
    if(e.phase==1){
        e.timer-=dt;e.telegraph=std::max(0.f,e.timer);e.vx=0;
        if(e.timer>0)return;
        if(isCopy(e)&&copyBreak(g,e))return;
        e.phase=2;e.timer=.9f;e.actionTime=0;
        if(e.kind==10){
            if(k==4){
                // The severed weight descends on the marked position. An
                // intact hoist bounces, a restored one has a proper ratchet.
                e.timer=g.save.bell.fixed(Winch)?.68f:1.08f;
                e.vx=-f*82.f;
            }else{
                e.vx=195.f*f;e.vy=-198;e.timer=1.07f;
            }
        }else if(e.kind==11){
            if(k==4){
                e.vy=-201;e.vx=-f*116.f;e.timer=1.22f;
            }else{
                e.timer=1.2f;
            }
        }else if(k==4)imitate(g,e);
        else{
            e.timer=1.42f;
            e.vx=-f*103.f;e.vy=-223;
        }
        g.sound(21,.47f);return;
    }
    float a=e.actionTime,b=e.actionTime+=dt;e.timer-=dt;
    auto hit=[&](float at){return a<at&&b>=at;};
    if(e.kind==10&&k==4){
        if(hit(.18f)||hit(.85f)){
            float x=hit(.18f)?e.aimX:e.aimX-f*88.f;
            if(std::abs(p.x-x)<27&&p.y>e.aimY-185&&p.y<e.aimY+28)g.damagePlayer(19,x);
            g.burst(x,e.aimY-6,0xffab6a,16);g.shake=4;
            for(int d:{-1,1})echoShot(g,x,e.aimY-11,d<0?pi:0,132,10,0,realm(e.stampSpirit));
        }
    }else if(e.kind==10){
        if(hit(.33f)){e.vx=-f*300.f;e.vy=67;}
        if(hit(.27f)||hit(.61f)){
            for(int d:{-1,1})echoShot(g,e.x,e.y-22,d<0?pi-.27f:.27f,158,11,0,realm(e.stampSpirit));
        }
    }else if(e.kind==11&&k==4){
        // Antiphonal singing: two opposing voices, each locked to one world.
        for(int j=0;j<(g.save.bell.fixed(Choir)?2:3);j++)if(hit(.09f+j*.36f)){
            for(int d:{-1,1}){
                float u=e.aimX+166*d,v=e.aimY-(d<0?13:49)-j*11;
                echoShot(g,u,v,d<0?0.f:pi,151+j*14.f,12,2,d<0?1:2,6);
            }
        }
    }else if(e.kind==11){
        // The delayed part is always in the opposite realm. A clear lane
        // opens exactly where the previous three notes descended.
        for(int j=0;j<2;j++)if(hit(.08f+.63f*j)){
            for(int i=-1;i<=1;i++){
                float x=e.aimX+92*i+44*j;
                echoShot(g,x,e.aimY-150,pi*.5f,188,12,2,realm(e.stampSpirit!=(j>0)));
            }
        }
    }else if(k==5){
        for(int j=0;j<(g.save.bell.fixed(Boiler)?2:3);j++)if(hit(.11f+.43f*j)){
            float x=e.aimX+(j-1)*85;
            for(int i=-1;i<=1;i++){
                float u=pi*1.5f+.28f*i;
                echoShot(g,x,e.aimY-13,u,149,13,1,realm(e.stampSpirit!=(j==1)));
            }
        }
    }else if(e.imprint.move==2&&hit(.31f)){
        e.vx*=.25f;
        for(int i=0;i<5;i++)echoShot(g,e.x,e.y-23,i*1.2566f,122,9,5,realm(e.stampSpirit));
    }
    if(e.timer<=0){
        e.vx=0;e.phase=3;e.timer=(e.enraged?.75f:1.03f);
        if(e.kind==10&&g.save.bell.fixed(Winch))e.timer+=.42f;
    }
}
