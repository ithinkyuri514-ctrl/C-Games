void mobile(Game&g,const Input& in){
    auto& p=g.player;auto& a=g.kit;
    // Every face chipped out with F retains pick notches. A miner can always
    // climb out again, even on a new save with no timber or metamorphoses.
    if(in.up&&!in.harvest&&p.dashTime<=0&&!g.save.bag.changed.empty()){
        int x=int(p.x/Tile),y=int((p.y-.25f)/Tile);
        if(handhold(g,x,y)||handhold(g,x,y-1)||handhold(g,x,y+1)){
            p.vy=std::min(p.vy,-129.f);p.grounded=false;
            if(a.stroke<=0){a.stroke=.28f;g.burst(p.x-4,p.y-8,0xfba558,3);g.sound(1,.19f);}
        }
    }
    if(g.save.city.familiar==1&&p.inWater&&in.jump&&p.body!=Body::Eel)
        p.vy=std::min(-88.f,p.vy);
    if(g.save.city.familiar==6&&in.jump&&!p.grounded)p.vy=std::min(69.f,p.vy);
    if(p.body==Body::Vessel&&p.grounded&&!p.inWater)p.energy=std::min(p.maxEnergy,p.energy+g.dt*2);
    if(p.body==Body::Drake){
        if(!p.grounded&&in.jump&&p.energy>=1&&!p.inWater&&a.wings<2.8f&&p.dashTime<=0){
            p.vy=std::max(-184.f,p.vy-1280*g.dt);
            p.energy=std::max(0.f,p.energy-g.dt*31.f);a.wings+=g.dt;
            if(g.frameCount%5==0)g.burst(p.x,p.y-12,0xf7924c,2);
        }
        if(p.dashTime>0&&a.spark<=0){
            a.spark=.12f;
            for(auto& e:g.enemies)if(!e.dead&&std::abs(e.x-p.x)<46&&std::abs(e.y-p.y)<43)g.damageEnemy(e,18,0);
        }
    }
    if(p.grounded)a.wings=0;
    if(p.body==Body::Lynx&&!p.grounded&&p.dashTime<=0&&a.wallCd<=0){
        for(int d:{p.facing,-p.facing}){
            if(!g.solidAt(p.x+d*8,p.y-13)&&!g.solidAt(p.x+d*8,p.y-5))continue;
            if(in.jumpPressed&&p.vy> -226){
                p.vy=-306;p.vx=-d*177.f;p.facing=-d;a.wallCd=.15f;g.jumpBuffer=0;g.sound(0,.7f);
            }else if(in.up){p.vy=-115;p.facing=d;}
            else if((d>0?in.right:in.left)&&p.vy>50)p.vy=50;
            break;
        }
    }
}
void landed(Game&g,bool wasGrounded,float falling){
    auto& p=g.player;auto& a=g.kit;
    if(p.body!=Body::Basalt||wasGrounded||!p.grounded||falling<285||a.stompCd>0)return;
    a.stompCd=.7f;g.shake=std::max(g.shake,3.f);g.sound(5,.52f);
    for(int j=-4;j<=4;j++)g.burst(p.x+j*15,p.y-5,0xe1b67f,3);
    for(auto& e:g.enemies)if(!e.dead&&std::abs(e.x-p.x)<86&&std::abs(e.y-p.y)<47)g.damageEnemy(e,25,1);
}
bool parry(Game&g,float& d,float fromX){
    auto& p=g.player;auto& a=g.kit;
    if(a.shell>0&&(fromX-p.x)*p.facing>=-3){
        a.shell=0;a.retort=.27f;p.invuln=.48f;p.attackCd=0;g.sound(8,.72f);
        p.energy=std::min(p.maxEnergy,p.energy+20);
        g.burst(p.x+p.facing*9,p.y-14,0xffe389,23);
        for(auto& e:g.enemies)if(!e.dead&&std::hypot(e.x-p.x,e.y-p.y)<99)g.damageEnemy(e,55,1);
        return true;
    }
    if(p.body==Body::Basalt)d*=.76f;
    if(a.armor>0)d*=.7f;
    if(p.body==Body::Rowan)for(auto& e:g.enemies)
        if(!e.dead&&std::hypot(e.x-p.x,e.y-p.y)<57)g.damageEnemy(e,11,3);
    return false;
}
void attack(Game&g,const Input& in,int id){
    auto& p=g.player;auto& a=g.kit;int f=p.facing;
    constexpr float delays[]={.16f,.72f,.79f,.5f,.62f,.52f,.74f,.61f};
    p.attackCd=delays[id-6];p.attackAnim=std::min(.36f,p.attackCd*.73f);
    float bonus=g.hasTrait(0)?1.2f:1.f;
    auto shot=[&](float sx,float sy,float damage,float life,int kind){
        Projectile q{p.x+f*9,p.y-14,sx,sy,life,-1,damage*bonus,false,3};
        q.special=kind;g.projectiles.push_back(q);
    };
    auto within=[&](Enemy& e,float range,bool both=false){
        float d=(e.x-p.x)*f;
        return !e.dead&&std::abs(e.y-p.y)<37&&(both||d>=-7)&&std::abs(d)<range+5;
    };
    g.sound(id==8?5:id==11?2:1,.76f);
    switch(p.weapon){
    case Weapon::Talons:
        a.combo=(a.combo+1)%3;
        for(auto& e:g.enemies)if(within(e,32))g.damageEnemy(e,(a.combo?10:22)*bonus,a.combo?-1:3);
        break;
    case Weapon::Sunwheel:
        a.sling=.68f;a.diskX=p.x;a.diskY=p.y-14;a.diskDirection=f;
        a.diskHits.assign(g.enemies.size(),0);break;
    case Weapon::Scattergun:{
        float center=in.up?-.49f:in.down?.41f:0;
        for(int j=-2;j<=2;j++){
            float angle=center+.132f*j;
            shot(f*std::cos(angle)*342,std::sin(angle)*342,10,.55f,0);
        }
        p.vx-=f*104;g.burst(p.x+f*12,p.y-14,0xffc970,16);g.shake=2;break;}
    case Weapon::Lance:
        for(auto& e:g.enemies)if(within(e,85)){
            bool tip=std::abs(e.x-p.x)>57;
            if(tip&&e.kind==4){e.phase=3;e.timer=.56f;}
            g.damageEnemy(e,(tip?47:19)*bonus,tip?1:-1);
        }
        p.vx=f*193.f;break;
    case Weapon::BellShield:
        a.shell=.32f;
        for(auto& e:g.enemies)if(within(e,35))g.damageEnemy(e,22*bonus,-1);
        break;
    case Weapon::StormRod:
        shot(f*336.f,in.up?-170.f:in.down?137.f:0.f,24,.91f,0);
        g.projectiles.back().element=1;break;
    case Weapon::Censer:
        for(auto& e:g.enemies)if(within(e,71,true))g.damageEnemy(e,38*bonus,0);
        break;
    case Weapon::Harpoon:
        shot(f*420.f,in.up?-200.f:in.down?186.f:0.f,p.inWater?51:30,.69f,2);
        break;
    default:break;
    }
}
void updateEffects(Game&g){
    auto& a=g.kit;auto& p=g.player;
    if(a.sling<=0)return;
    float old=a.sling;
    a.sling=std::max(0.f,a.sling-g.dt);
    int side=a.sling>.34f?1:2;
    if(side==1){
        float f=(.68f-a.sling)/.34f;
        float prev=(.68f-old)/.34f;
        a.diskX+=a.diskDirection*175.f*(f*(2-f)-prev*(2-prev));
        a.diskY-=g.dt*25;
        if(g.solidAt(a.diskX,a.diskY)){a.sling=.34f;return;}
    }else{
        float f=g.dt/std::max(g.dt,old);
        a.diskX+=(p.x-a.diskX)*f;a.diskY+=(p.y-14-a.diskY)*f;
    }
    for(size_t i=0;i<g.enemies.size()&&i<a.diskHits.size();i++){
        auto& e=g.enemies[i];if(e.dead||a.diskHits[i]&side)continue;
        if(overlaps({a.diskX-9,a.diskY-9,18,18},e.rect())){
            a.diskHits[i]|=uint8_t(side);g.damageEnemy(e,g.hasTrait(0)?28:23,-1);
        }
    }
    if(g.frameCount%3==0)g.burst(a.diskX,a.diskY,0xffbd51,1);
}
void cast(Game&g,const Input& in,int element){
    auto& p=g.player;auto& a=g.kit;int f=p.facing;
    switch(element){
    case 6:
        p.hp=std::min(p.maxHp,p.hp+19);p.castCd=1.65f;
        for(auto& e:g.enemies)if(!e.dead&&std::hypot(e.x-p.x,e.y-p.y)<79)g.damageEnemy(e,26,0);
        for(int k=0;k<15;k++)g.burst(p.x+std::sin(.419f*k)*70,p.y-15+std::cos(.419f*k)*42,0xffd979,3);
        break;
    case 7:
        p.castCd=1.29f;
        for(auto& e:g.enemies)if(!e.dead&&std::hypot(e.x-p.x,e.y-p.y)<138){
            g.damageEnemy(e,28,3);
            if(e.kind<10)e.bound=2.35f;
            g.burst(e.x,e.y-9,0x93d063,11);
        }
        g.burst(p.x,p.y,0x9dcc74);break;
    case 8:
        for(int k=-1;k<=1;k++){
            float x=p.x+f*(in.up?50:119)+43*k,y=p.y-18;
            while(y>p.y-189&&!g.solidAt(x,y-10))y-=7;
            g.projectiles.push_back({x,y,-f*42.f,160,1.34f,0,34,false,6,475});
        }
        p.castCd=1.03f;break;
    case 9:
        a.ward=2;p.castCd=2.8f;g.burst(p.x,p.y-13,0x96f9e5,22);break;
    }
}
