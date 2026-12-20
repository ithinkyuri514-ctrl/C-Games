int plane(const Beast& e){return e.ghost?2:1;}
int plane(const Journey& a){return a.ghost?2:1;}
float targetY(const Journey& a){return a.hand().y-(a.ghost?0:10);}
void shoot(Journey& a,float x,float y,float vx,float vy,int side,int kind,int damage=1){
    for(auto& q:a.bolts)if(q.life<=0){
        q={x,y,vx,vy,kind<3?5.f:1.8f,side,kind,damage};
        return;
    }
}
void aim(Journey& a,float x,float y,float tx,float ty,float speed,int side,int kind,
         float rotate=0,int damage=1){
    float u=std::atan2(ty-y,tx-x)+rotate;
    shoot(a,x,y,std::cos(u)*speed,std::sin(u)*speed,side,kind,damage);
}
int nearest(const Journey& a,float x,float y){
    int target=-1;float best=999;
    for(int k=0;k<3;k++){
        auto& e=a.enemies[k];
        if(!e.live()||e.ghost!=a.ghost||e.turn>0)continue;
        float len=dist(e.x,e.y,x,y);
        if(len<best){best=len;target=k;}
    }
    return target;
}
void fire(Game& g,bool returnShot=false){
    auto& a=g.investigation.trip;
    float x=a.hand().x,y=targetY(a);
    int k=nearest(a,x,y);
    if(k<0&&!returnShot&&reach(a.id).key==K::Chord&&a.ghost)return;
    int side=plane(a);
    bool charged=returnShot||a.streak==3;
    if(!returnShot)a.streak=0;
    if(k>=0){
        auto& e=a.enemies[k];
        aim(a,x,y,e.x,e.y,charged?441.f:334.f,side,charged?3:4,0,charged?4:1);
    }else shoot(a,x,y,a.hand().face*322.f,0,side,charged?3:4);
    if(!returnShot){
        a.recoil=.28f;
        g.sound(a.ghost?3:1,.24f);
    }
}
void breakShell(Game& g,int j,int damage){
    auto& a=g.investigation.trip;
    auto& e=a.enemies[j];
    if(!e.live()||e.turn>0)return;
    e.hurt=.14f;
    int base=e.large()?e.limit/3*(2-e.phase()):0;
    e.hp=std::max(base,e.hp-damage);
    ring(a,e.x,e.y,e.ghost?1:0);g.sound(2,.22f);
    if(!e.hp){
        g.save.bell.river.quiet[j]|=flag(a.id);
        if(e.large()){
            a.immune=3;
            for(auto& q:a.bolts)q.life=0;
            g.sound(32,.66f);
        }else g.sound(27,.34f);
        g.writeSave();
        return;
    }
    if(e.hp==base){
        e.ghost=!e.ghost;e.turn=.87f;
        e.clock=.78f;e.wind=e.action=0;e.attacks=0;
        for(auto& q:a.bolts)q.life=0;
        g.sound(26,.54f);
    }
}
void hitHull(Game& g,float x,float y){
    auto& a=g.investigation.trip;
    if(a.ward>0){
        if(!a.rebound){
            a.rebound=1;fire(g,true);a.streak=3;
            g.sound(4,.5f);ring(a,x,y,2);
        }
        return;
    }
    if(a.immune>0||a.hp==0)return;
    a.hp--;a.immune=1.1f;a.hurt=.28f;a.streak=0;
    ring(a,x,y,3);g.sound(5,.58f);
    if(!a.hp){a.mode=Mode::Debris;a.cursor=0;g.sound(10,.42f);}
}
void updateFire(Game& g){
    auto& a=g.investigation.trip;
    for(auto& q:a.bolts){
        if(q.life<=0)continue;
        q.life-=g.dt;
        if(q.kind==2)q.vy+=g.dt*31;
        if(q.kind==3||q.kind==4){
            // Locks onto a target on its OWN bank. An unpaid attack never
            // jumps worlds or hits a creature during a phase change.
            int pick=-1;float min=480;
            for(int i=0;i<3;i++){
                auto& e=a.enemies[i];
                if(!e.live()||e.turn>0||plane(e)!=q.side)continue;
                float d=dist(q.x,q.y,e.x,e.y);
                if(d<min){min=d;pick=i;}
            }
            if(pick>=0&&min>1){
                auto& e=a.enemies[pick];
                float u=std::clamp(g.dt*9,0.f,1.f),s=q.kind==3?441.f:334.f;
                q.vx+=u*((e.x-q.x)*s/min-q.vx);q.vy+=u*((e.y-q.y)*s/min-q.vy);
            }
        }
        int n=1+int(std::max(std::abs(q.vx),std::abs(q.vy))*g.dt/5);
        for(int m=0;m<n&&q.life>0;m++){
            q.x+=q.vx*g.dt/n;q.y+=q.vy*g.dt/n;
            if(q.x<0||q.x>480||q.y<12||q.y>238){q.life=0;break;}
            if(q.kind<3){
                if(!(q.side&plane(a)))continue;
                float radius=a.ward>0?28.f:(a.ghost?9.f:13.f);
                if(dist(q.x,q.y,a.hand().x,targetY(a))<=radius+(q.kind==1?8:0)){
                    hitHull(g,q.x,q.y);q.life=0;
                }
            }else for(int j=0;j<3;j++){
                auto& e=a.enemies[j];
                if(!e.live()||plane(e)!=q.side||e.turn>0)continue;
                if(dist(q.x,q.y,e.x,e.y)<=(e.large()?23:12)){
                    q.life=0;breakShell(g,j,q.value);break;
                }
            }
        }
    }
}
int move(const Beast& e){return e.attacks%3;}
void turnTo(Game& g,Beast& e){
    auto& a=g.investigation.trip;
    e.wind=e.large()?.87f-.07f*e.phase():.6f;
    e.tx=a.hand().x;e.ty=targetY(a);
    if(e.kind==F::Kite&&move(e)==0)e.ty=std::clamp(e.ty,52.f,188.f);
    if(e.kind==F::Eel&&move(e)==1)e.tx=std::clamp(e.tx,46.f,434.f);
    if(e.large())g.sound(29,.38f);
}
void discharge(Game& g,Beast& e){
    auto& a=g.investigation.trip;
    int side=plane(e),phase=e.phase(),type=move(e);
    float rate=83.f+phase*21;
    auto fan=[&](int n,int bank,float span,float speed){
        for(int j=-n;j<=n;j++)aim(a,e.x,e.y,e.tx,e.ty,speed,bank,0,span*j);
    };
    auto wave=[&](float v,int bank){
        for(int sign:{-1,1})shoot(a,e.x,sea-4,v*sign,0,bank,1);
        ring(a,e.x,sea,3);
    };
    switch(e.kind){
    case F::Crab:
        if(type==0){wave(129.f+phase*24,3);e.action=.33f;}
        if(type==1)fan(2+phase,side,.26f,rate+13);
        if(type==2){
            for(int j=-1-phase;j<=1+phase;j++)shoot(a,e.tx+47*j,22,0,105,side,2);
            wave(89,side);
        }
        break;
    case F::Kite:
        if(type==0){e.action=.81f;e.home=e.x;e.alt=e.y;}
        if(type==1){
            fan(3+phase,side,.28f,rate+20);
            if(phase>0)wave(110,3);
        }
        if(type==2){
            for(int j=-3;j<=3;j++)shoot(a,e.tx+42*j,19,(e.tx<235?1.f:-1.f)*19,92+phase*11,j?side:3,2);
        }
        break;
    case F::Eel:
        if(type==0)for(int j=-1-phase;j<2+phase;j++)
            aim(a,e.x,e.y,e.tx,e.ty,rate+15,j?side:3,0,.21f*j);
        if(type==1){
            for(int j=-1-phase;j<=1+phase;j++){
                float x=e.tx+j*58;
                shoot(a,x,19,0,125.f+phase*16,j?side:3,2);
                shoot(a,x,222,0,-124.f-phase*23,j?side:3,0);
            }
        }
        if(type==2){
            e.action=1.f;wave(149,3);
            for(int j=0;j<8+phase*3;j++)
                aim(a,e.x,e.y,e.tx,e.ty,94,side,0,j*6.283185f/(8+phase*3));
        }
        break;
    case F::Thorn:wave(94,side);break;
    case F::Heron:fan(1,side,.32f,101);break;
    case F::Lamp:fan(2,side,.45f,69);break;
    case F::Leech:fan(0,side,0,127);break;
    default:break;
    }
    e.attacks++;
    e.clock=e.large()?1.01f-phase*.16f:1.87f;
    g.sound(e.large()?5:3,e.large()?.42f:.16f);
}
void foes(Game& g){
    auto& a=g.investigation.trip;
    for(int j=0;j<3;j++){
        auto& e=a.enemies[j];if(!e.live())continue;
        e.turn=std::max(0.f,e.turn-g.dt);
        e.hurt=std::max(0.f,e.hurt-g.dt);
        if(e.turn>0)continue;
        float t=a.time*.89f+j*6.97f;
        if(e.action>0){
            e.action=std::max(0.f,e.action-g.dt);
            if(e.kind==F::Kite){
                float u=std::sin(e.action/.81f*3.14159f);
                e.x=e.home+(e.tx-e.home)*u;e.y=e.alt+(e.ty-e.alt)*u;
                if(e.ghost==a.ghost&&dist(e.x,e.y,a.hand().x,targetY(a))<26)
                    hitHull(g,e.x,e.y);
            }else if(e.kind==F::Eel){
                // The whirlpool draws in the current pilot. An anchored
                // boat never moves while the player is swimming the fish.
                auto& q=a.ghost?a.fish:a.boat;
                q.x=blend(q.x,e.x,37*g.dt);
            }else if(e.kind==F::Crab)e.y=139+9*std::sin(e.action*9.5f);
            continue;
        }
        if(e.wind>0){
            e.wind-=g.dt;
            if(e.wind<=0)discharge(g,e);
            continue;
        }
        float x=e.home,y=e.alt;
        switch(e.kind){
        case F::Crab:x=277+73*std::cos(t*.82f);y=136+3*std::sin(t*3);break;
        case F::Kite:x=267+112*std::cos(t);y=79+17*std::sin(t*2.3f);break;
        case F::Eel:x=275+81*std::cos(t*1.6f);y=124+55*std::sin(t*2);break;
        case F::Lamp:x+=19*std::sin(t);y+=22*std::sin(t*1.3f);break;
        case F::Heron:x+=50*std::sin(t);y+=24*std::cos(t*2.3f);break;
        case F::Leech:x+=28*std::cos(t*1.8f);y+=22*std::sin(t*1.15f);break;
        case F::Thorn:x+=13*std::sin(t);y+=2*std::sin(t*3.3f);break;
        default:break;
        }
        e.x=blend(e.x,x,g.dt*(e.large()?104:66));
        e.y=blend(e.y,y,g.dt*(e.large()?95:47));
        if(a.ghost!=e.ghost)continue;
        e.clock-=g.dt;
        if(e.clock<=0)turnTo(g,e);
    }
    updateFire(g);
}
