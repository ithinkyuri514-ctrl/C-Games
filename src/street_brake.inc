// Three ratchet teeth on the down-street shaft. This shaft does not run
// off the Crown. A partial turn waits for a safe opening, a latched tooth
// survives death. Nothing about the fight requires accepting Sui's help.
namespace brake {
bool fitted(const Game& g){
    const auto& seat=g.route.sites.back();
    return isActive(g)&&g.save.city.current==caseCount-1&&seat.trial==Trial::Tribunal&&!seat.tasks.empty();
}
bool safe(const Game& g,const Enemy& e){
    if(e.kind!=24||e.dead||!fitted(g))return false;
    const auto& wheel=g.route.sites.back().tasks.front();
    if(std::abs(g.player.x-wheel.x)>468||std::abs(g.player.y-wheel.y)>253)return false;
    return std::abs(e.x-wheel.x)>=clearance||(e.phase==3&&bell::isCopy(e)&&e.seam>0);
}
void ratchet(Game& g,Enemy& e){
    auto& job=g.route.brake;
    job.flash=std::max(0.f,job.flash-g.dt);
    if(g.save.bell.teeth>=3||!safe(g,e))return;
    job.travel+=g.dt*(e.phase==3&&bell::isCopy(e)&&e.seam>0?1.8f:1.f);
    if(job.travel+.0001f<stroke)return;
    int n=++g.save.bell.teeth;
    job.travel=0;job.flash=.64f;
    const auto& s=g.route.sites.back().tasks.front();
    g.sound(n==3?20:16,.57f);
    g.burst(s.x,s.y-77,n==3?0x87ebd5:0xedc178,13);
    g.player.energy=std::min(g.player.maxEnergy,g.player.energy+14);
    g.floatTexts.push_back({s.x,s.y-121,1.5f,n==3?tr(g,"制动咬合","BRAKE SET"):
        tr(g,"制动   ","BRAKE   ")+std::to_string(n)+"/3",n==3?0x87ebd5u:0xedc178u});
    g.progressDirty=true;
}
std::string cue(const Game& g,const Enemy& e){
    if(!fitted(g)||e.kind!=24)return {};
    if(g.save.bell.teeth==3)return tr(g,"街闸锁住了 · 代行偶的复写已断","Gate locked / Copy drive cut");
    bool turning=safe(g,e);
    std::string msg=turning?(g.spirit?tr(g,"手轮在转","Wheel turning"):tr(g,"穗正在压下制动","Sui is setting the brake")):
        tr(g,"把代行偶引出两盏红灯之间","Lure the proxy past either red lamp");
    return msg+"    "+std::to_string(g.save.bell.teeth)+"/3";
}
}
