// The twelve old jobs of the court. The first pass is made by the
// working implement, the second by its impression on the other shore.
// Rendering, range cues and swept collision all evaluate sample().
namespace arms {
namespace {
constexpr Words titles[]={
    {"封口梭","Suture shuttle"},{"沉水钟","Diving bell"},
    {"滚荆轮","Briar wheel"},{"对开字模","Type blocks"},
    {"夺旗车","Ram cart"},{"炉心活塞","Fire piston"},
    {"悬索空篮","Rescue sling"},{"合棺盖","Coffin lid"},
    {"猎犬折返","Double back"},{"破浪舟","Wave cutter"},
    {"垂印","Lead seal"},{"换手","Change hands"}
};
static_assert(std::size(titles)==districtCount);
int job(const Enemy& e){return std::clamp(e.kind-13,0,districtCount-1);}
bool grazed(Head a,Head b,Rect target){
    // A circle swept across the three closest points on the avatar's
    // upright spine. Test the whole stroke even at a low render rate.
    float dx=b.x-a.x,dy=b.y-a.y;
    float pad=std::min(5.f,target.w*.44f);
    float rs=(b.radius+pad)*(b.radius+pad);
    float length=std::max(.0001f,dx*dx+dy*dy);
    for(float y:{target.y+pad,target.y+target.h*.5f,target.y+target.h-pad}){
        float u=target.x+.5f*target.w-a.x,v=y-a.y;
        float q=std::clamp((u*dx+v*dy)/length,0.f,1.f);
        u-=q*dx;v-=q*dy;if(u*u+v*v<=rs)return true;
    }
    return false;
}
}
Words name(int chapter){return titles[std::clamp(chapter,0,districtCount-1)];}
Head sample(const Enemy& e,int wave,float progress){
    float t=std::clamp(progress,0.f,1.f);
    float u=t*2-1,swing=std::sin(pi*t),arc=1.f-u*u;
    int f=wave?-e.facing:e.facing;
    int d=e.summons>1?-f:f;
    float x=0,y=0,radius=10;
    switch(job(e)){
    case 0:  // A needle sweeps ankle height. The return thread lifts.
        x=227*u*d;y=-11-(wave?47.f:14.f)*u*u;radius=7;break;
    case 1:  // Cast iron has weight. The echo comes up from under the quay.
        x=(wave?39:0)*d*u;
        y=wave?(-191+180*arc*arc*arc):std::min(-16.f,-225.f+810.f*t*t);
        if(!wave&&t>.55f)y-=16*std::abs(std::sin((t-.55f)*14))*(1.0f-t)*2;
        radius=16;break;
    case 2:
        x=177*u*d;y=-13-std::abs(std::sin(t*2*pi))*(wave?62:26);radius=13;break;
    case 3:  // Paired presses fall vertically, then slide apart on a rail.
        x=128*d*std::max(0.f,t-.56f)*2;
        y=std::min(-12.f,-195+770*t*t);radius=13;break;
    case 4:  // Back up before ramming. Turn the facing only on the second pass.
        x=d*(t<.21f?-159-93*t:-179+406*(t-.21f)/.79f);
        y=-13+(t<.21f?0.f:1.7f*std::sin(t*33));radius=14;break;
    case 5:  // Eccentric crank: a valve punches down, holds, then recoils.
        x=32*d*u;
        y=-10-202*std::max(0.f,std::abs(u)*1.28f-.28f);radius=14;break;
    case 6:
        x=201*d*u;y=-144+132*arc;radius=12;break;
    case 7:  // A hinged lid slams in from the far side and is lifted again.
        x=d*(-121+120*std::sin(1.57f*arc));y=-14-120*std::cos(1.57f*arc);
        radius=12;break;
    case 8:  // Two very different bounds. A running hound lands by the mark.
        x=219*d*u;y=-11-std::max(0.f,-std::sin(pi*2*t))*(wave?19:66);radius=11;break;
    case 9:
        x=223*d*u;y=-9-22*(1-std::cos(u*6.28f));radius=12;break;
    case 10: { // Large and small pendulums pass through the same nadir.
        float a=-1.22f*std::cos(pi*t),l=wave?104.f:159.f;
        x=l*std::sin(a)*d;y=-14-l*(1-std::cos(a));radius=14;break;}
    default: // A copy of the last gesture changes the path of a porcelain fist.
        x=(e.imprint.move==2?215.f:153.f)*d*u;
        y=-14-(e.imprint.move==1?124.f:e.imprint.move==3?50.f:e.imprint.move==2?0.f:80.f)
               *(1.f-swing);radius=11;break;
    }
    return {e.aimX+x,e.aimY+y,radius,d,e.stampSpirit!=(wave!=0)};
}
bool running(const Enemy& e){
    return e.kind>=13&&e.kind<13+districtCount&&e.attackPattern==move&&(e.phase==1||e.phase==2);
}
void prime(Game& g,Enemy& e){
    ++e.summons;
    e.phase=1;e.attackPattern=move;
    e.vx=0;e.timer=e.telegraph=warning;e.actionTime=0;
    bell::lockOn(g,e);
    // Anchor a jump to the nearest real ledge below, if there is one.
    const float start=e.aimY;
    for(int j=0;j<=104;j++){
        float q=start+j+.06f;
        auto k=g.room().at(int(e.aimX/Tile),int(q/Tile));
        if(g.solidAt(e.aimX,q)||(k==TileKind::Platform&&int(q)%Tile==0)){
            e.aimY=std::floor(q);break;
        }
    }
    g.sound(17,.42f);
}
void update(Game& g,Enemy& e){
    e.vx=0;e.vy=std::min(364.f,e.vy+707*g.dt);
    g.moveEnemy(e,0,e.vy*g.dt);
    if(e.phase==1){
        e.timer-=g.dt;e.telegraph=std::max(0.f,e.timer);
        if(e.timer>0)return;
        e.phase=2;e.timer=finish;e.actionTime=0;g.sound(21,.50f);
    }
    float before=e.actionTime;
    e.actionTime+=g.dt;e.timer=finish-e.actionTime;
    if(before<interval&&e.actionTime>=interval)g.sound(18,.44f);
    for(int wave=0;wave<2;wave++){
        float t=(e.actionTime-interval*wave)/travel,u=(before-interval*wave)/travel;
        if(t<=0||u>=1)continue;
        Head b=sample(e,wave,t);
        if(u<.5f&&t>=.5f){
            g.burst(b.x,b.y,b.shade?0x64ead9:0xffb168,6);
            if(b.shade==g.spirit)g.sound(5,.24f);
        }
        if(b.shade!=g.spirit)continue;
        if(grazed(sample(e,wave,u),b,g.player.rect()))
            g.damagePlayer(e.enraged?16.f:13.f,b.x);
    }
    if(e.timer<=0){
        e.phase=3;e.timer=bell::examined(g,job(e))?1.69f:1.16f;
        e.rite.delay=std::max(e.rite.delay,e.timer+.18f);
        e.actionTime=0;
    }
}
}
