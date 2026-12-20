void arm(Game& g,Enemy& e){
    if(g.roomId!=room||e.id<first||e.id>=first+foes)return;
    if(e.kind==guardian){
        e.hp=e.maxHp=1150.f*(1+g.save.cycle*.19f);
        e.rite.delay=6.8f;e.attackCd=1.12f;
        return;
    }
    // Keep the patient bay quiet. Only maintenance automata work these rails.
    static constexpr int crew[]={wild::Railjaw,wild::Kite,wild::Sexton,wild::Ray,
        wild::Shell,wild::Puppet,wild::Kite,wild::Banner,wild::Railjaw,wild::Owl};
    e.breed=crew[e.id-first];e.tethered=(e.id&1)==0||e.breed>=wild::Railjaw;
    if(e.tethered){
        auto pair=wild::pairAt(wild::thread(e.breed));
        e.breed=g.spirit?pair.echo:pair.living;
    }
    e.hp=e.maxHp=std::max(47.f,e.hp);e.attackCd=.82f;
}
void fight(Game& g,Enemy& e,float slow){
    auto& p=g.player;
    if(!alert(g)){
        e.phase=0;e.rite.active=false;e.rite.delay=6;e.attackCd=1;e.telegraph=0;e.vx=e.vy=0;
        e.x+=(e.homeX-e.x)*std::min(g.dt*2.7f,1.f);
        return;
    }
    float dist=std::abs(e.x-p.x),dt=g.dt*(.62f+.38f*slow);
    auto approach=[&](float x,float v){
        float d=std::clamp(x-e.x,-v*dt,v*dt);
        e.vx=d/std::max(dt,.001f);
        g.moveEnemy(e,d,2);
        if(g.roomId==room)e.x=std::clamp(e.x,float(pos(132)),float(pos(170)));
    };
    auto loose=[&](float x,float y,float u,float v,int type,float size){
        g.projectiles.push_back({x,y,u,v,3,type,11,true,size});
    };
    if(!e.enraged&&e.hp<e.maxHp*.48f){
        e.enraged=true;g.sound(9,.6f);g.burst(e.x,e.y-32,0xf5ab65,16);
        g.notify(tr(g,"制动带烧断了。留意回程的吊臂。","The brake burns through. Watch the return swing."),3.5f);
    }
    if(e.phase==0){
        if(dist>125)approach(p.x,e.enraged?89.f:68.f);
        else e.vx=0;
        if(e.attackCd>0)return;
        e.patternIndex=(e.patternIndex+1)%6;
        static constexpr int series[]={0,1,2,3,0,2};
        int k=series[e.patternIndex];
        if(dist>220)k=e.attackPattern==0?1:0;
        if(p.y<e.y-48&&k==3)k=1;
        e.attackPattern=k;e.stampSpirit=g.spirit;
        e.aimX=p.x+(k==1?p.vx*.19f:0);
        if(g.roomId==room)e.aimX=std::clamp(e.aimX,float(pos(131)),float(pos(172)));
        e.aimY=std::clamp(p.y-12,e.y-181,e.y-10);e.baseX=e.x;e.baseY=e.y;
        e.timer=e.telegraph=k==1?1.22f:k==3?1.08f:.94f;
        e.actionTime=0;e.phase=1;e.vx=0;g.sound(k==1?19:17,.67f);
        return;
    }
    int k=e.attackPattern;
    e.timer-=dt;
    if(e.phase==1){
        e.telegraph=std::max(0.f,e.timer);
        if(e.timer>0)return;
        e.phase=2;e.timer=k==3?(e.enraged?1.42f:.77f):k==2?.94f:.61f;
        g.sound(21,.64f);
    }
    if(e.phase==2){
        float a=e.actionTime,b=e.actionTime+=dt;
        if(k==0){
            // The chain is solid in the world in which it was wound.
            float u=std::clamp((b-.05f)/.27f,0.f,1.f);
            float hx=e.x+(e.aimX-e.x)*u,hy=e.y-31+(e.aimY-e.y+31)*u;
            if(u>0&&b<.45f&&std::abs(p.x-hx)<20&&std::abs(p.y-11-hy)<22&&g.spirit==e.stampSpirit){
                float hp=p.hp;g.damagePlayer(16,e.x);
                if(!has(g,Cut)&&p.hp<hp){p.vx=e.x<p.x?-276.f:276.f;p.vy=-87;}
            }
        }else if(k==1){
            if(a<.16f&&b>=.16f){
                g.shake=4;g.burst(e.aimX,e.y-4,0xf4be7d,20);
                if(std::abs(p.x-e.aimX)<34&&p.y>e.y-211)g.damagePlayer(22,e.aimX);
                for(int side:{-1,1})loose(e.aimX,e.y-10,side*158.f,-6,0,6);
            }
        }else if(k==2){
            for(int j=0;j<3;j++){
                float at=.05f+.26f*j;
                if(a<at&&b>=at)for(int d:{-1,1}){
                    int x=pos(150)+d*(194-67*j);
                    g.burst(float(x),e.y-2,0x9bdbeb,8);
                    loose(float(x),e.y-10,0,-196.f,1,7);
                }
            }
        }else{
            bool returning=b>.76f;
            if(b<.63f||returning)approach(returning?e.baseX:e.aimX+e.facing*62,returning?304.f:362.f);
            else e.vx=0;
            if(dist<34&&p.y>e.y-36)g.damagePlayer(14,e.x);
        }
        if(e.timer<=0){
            e.phase=3;e.vx=0;e.timer=.87f;
            if(k==0&&e.stampSpirit!=g.spirit){
                e.timer+=.86f;g.burst(e.x,e.y-22,0x89f6d7,12);g.sound(20,.54f);
            }
        }
        return;
    }
    if(e.phase==3&&e.timer<=0){e.phase=0;e.attackCd=e.enraged?.31f:.6f;}
}
