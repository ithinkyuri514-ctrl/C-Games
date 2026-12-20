#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf::wild {
city::Words signature(int id){
    static constexpr city::Words names[]={
        {"焚城晚钟","Curfew bells"},{"落音礼","Falling hymn"},{"失主之冠","Abandoned crown"},
        {"封唇三针","Three stitches"},{"逆潮井","Countertide"},{"嫁接荆冠","Thorn graft"},
        {"删去此行","Strike this line"},{"断旗列阵","Broken ranks"},{"六口风箱","Six bellows"},
        {"星轮倒转","Star wheel"},{"合棺","Closing lids"},{"围猎","The drive"},
        {"镜中河","River of mirrors"},{"熔蜡封库","Molten seals"},{"铸魂回火","Temper the soul"},
        {"封仓火令","Granary fire"},{"合围令","Encirclement"},{"沉江锁","Sinking chains"},
        {"三短光","Three signals"},{"断枝","Pruning"},{"开炉泄压","Overpressure"},
        {"对影删名","Redaction"},{"七印归一","Seven into one"},{"沉锤交剪","Scissor falls"}
    };
    static_assert(std::size(names)==rulers);
    return names[std::clamp(id,0,rulers-1)];
}
void Volley::add(float x,float y,float u,float v,float w,float at,float duration,int kind){
    if(size==int(attacks.size()))return;
    attacks[size++]={x,y,u,v,w,at,duration,kind};
    end=std::max(end,at+duration);
}
bool Volley::touches(int i,float x,float y,float pad)const{
    auto& a=attacks[i];
    float x1=a.x,y1=a.y,dx=a.x2-x1,dy=a.y2-y1;
    float t=std::clamp(((x-x1)*dx+(y-y1)*dy)/std::max(.00001f,dx*dx+dy*dy),0.f,1.f);
    float u=x-(x1+dx*t),v=y-(y1+dy*t);
    return u*u+v*v<(a.radius+pad)*(a.radius+pad);
}
// Both warning art and damage read this geometry. Each capsule has its own
// time window and vanishes when struck through the counterseal.
Volley pattern(const Enemy&e){
    const Rite& r=e.rite;
    Volley v;
    float x=r.x,y=r.y,at=1.24f;
    auto wave=[&](float a,float b,float c,float d,float offset,int kind=0,float radius=7.f,float length=.19f){
        v.add(x+a,y+b,x+c,y+d,radius,at+offset,length,kind);
    };
    auto pillar=[&](float col,float offset,float h=130.f,float width=9.f){
        wave(col,-h,col,-7,offset,1,width,.27f);
    };
    int f=r.dir;
    switch(e.kind-10){
    case 0:
        for(int d:{-1,1})for(int n=0;n<5;n++)
            wave(d*(n*45.f-10),-6,d*(n*45.f+34),-6,n*.18f,0,6,.22f);
        wave(-101,-8,101,-8,1.06f,0,9,.24f);break;
    case 1:
        for(int j=-3;j<=3;j++)pillar(61.f*j,.19f*(3-std::abs(j)),163,10);
        for(int j=-2;j<2;j++)pillar(61*j+30.5f,1.f,136,6);
        break;
    case 2:
        for(int d:{-1,1}){
            wave(153*d,-150,-42*d,-2,0,2);
            pillar(d*103,.74f,161,19);
        }
        pillar(0,1.1f,205,22);break;
    case 3:
        for(int j=-2;j<=2;j++){
            wave(j*72.f-37*f,-98,j*72.f+36*f,-3,.155f*(j+2),2,5);
            wave(j*72.f+37*f,-98,j*72.f-36*f,-3,.93f-.17f*j,2,5);
        }
        wave(-149,-11,149,-11,1.73f,0,5);break;
    case 4:
        for(int d:{-1,1})for(int k=0;k<5;k++){
            int u=(4-k)*43*d;
            wave(u,-6,u+40*d,-12,.16f*k,0,9,.23f);
        }
        pillar(0,1.06f,148,18);break;
    case 5:
        for(int i=-3;i<=3;i++)pillar(i*58,std::abs(i)*.24f,59+std::abs(i)*8,13);
        for(int i=-1;i<=1;i++)pillar(i*51,1.36f,100,9);
        break;
    case 6:
        for(int j=0;j<3;j++){
            int d=(j%2?1:-1)*f;
            wave(151*d,-113,151*d,-7,j*.42f,1,17);
            wave(41*d,-145,41*d,-14,j*.42f,1,17);
        }
        wave(-182,-10,182,-10,1.6f,0,6);break;
    case 7:
        for(int j=-3;j<=3;j++){
            int a=j*49*f;
            wave(a,-7,a-44*f,-64,(j+3)*.21f,2,7,.22f);
        }
        wave(184*f,-20,-94*f,-20,1.87f,2,6);break;
    case 8:
        for(int j=-3;j<=3;j++)pillar(j*49,j%2?.78f:0,147,13);
        wave(-123,-5,123,-5,1.55f,0,8);break;
    case 9:
        for(int k=0;k<12;k++){
            float a=k*.523599f*f;
            wave(22*std::cos(a),-44+22*std::sin(a),175*std::cos(a),-44+175*std::sin(a),k*.13f,2,6,.27f);
        }
        break;
    case 10:
        for(int d:{1,-1}){
            wave(d*153,-10,d*25,-10,0,0,7);
            wave(d*38,-91,d*38,-8,.62f,1,10);
            wave(d*116,-85,d*16,-43,1.24f,2,8);
        }
        pillar(0,1.24f,66,11);break;
    case 11:
        for(int d:{-1,1}){
            wave(d*168,-85,-d*65,-7,d==f?0:.53f,2);
            wave(169*d,-7,17*d,-7,1.12f,0,8);
        }
        pillar(0,1.65f,161,16);break;
    case 12:
        for(int j=0;j<4;j++)for(int d:{1,-1})
            pillar(d*(155-44*j),.23f*j,122,8);
        wave(146,-72,-146,-13,1.27f,2,7);break;
    case 13:
        for(int d:{1,-1})pillar(99*d,0,171,18);
        for(int k=-1;k<=1;k++){
            int a=k*102*f;
            wave(a-41,-14,a+41,-14,1.f+k*.32f,0,13);
            pillar(a,.98f+k*.32f,129,5);
        }
        break;
    case 14:
        pillar(-39*f,0,179,23);pillar(39*f,.52f,179,23);
        for(int i=0;i<6;i++)pillar((161-62*i)*f,.95f+i*.135f,66,13);
        wave(-164,-11,164,-11,2.25f,0,7);break;
    case 15:
        for(int j=0;j<5;j++){
            int c=(j-2)*65*f;wave(c-28,-7,c+28,-7,j*.21f,0,9,.31f);
            if(j%2==0)pillar(c,.98f,121,11);
        }
        break;
    case 16:
        for(int j=0;j<3;j++)for(int d:{-1,1})
            wave(d*170,-12-36*j,d*(j*41-40),-14,j*.41f,2,7);
        wave(-162,-58,162,-58,1.46f,2,9);
        break;
    case 17:
        for(int k=-3;k<=3;k++){
            float c=k*48;pillar(c,(k&1)?.64f:0,79,7);
            wave(c,-6,c-39*f,-97,1.18f-.09f*k,2,6);
        }
        break;
    case 18:
        for(int k=-1;k<=1;k++){
            wave(-148*f,-170,103.f*k,-7,.45f*(k+1),2,11);
            pillar(103.f*k,1.58f,185,11);
        }
        break;
    case 19:
        for(int j=0;j<4;j++)for(int d:{-1,1}){
            int u=d*(148-42*j);
            wave(u,-5,u+d*(j%2?33:-22),-41-j*23,j*.26f,2,8,.4f);
        }
        wave(-121,-13,121,-13,1.55f,0,10);break;
    case 20:
        for(int d:{-1,1}){
            wave(d*66,-178,d*66,-56,0,1,19);
            wave(d*35,-6,d*210,-6,.54f,0,11,.29f);
        }
        for(int j=-2;j<=2;j++)pillar(j*62,1.08f+std::abs(j)*.19f,165,13);
        break;
    case 21:
        for(int j=0;j<3;j++)for(int d:{-1,1}){
            int u=d*(30+j*57);
            wave(u,-155,-u,-12,.41f*j,2,6,.22f);
            pillar(u,1.6f-.17f*j,103,9);
        }
        break;
    case 22:
        for(int k=-3;k<=3;k++){
            int c=k*52*f;
            pillar(c,.16f*(k+3),138,9);
            wave(c,-8,c+33*f,-64,1.16f+.155f*(3-k),2,7);
        }
        wave(-167,-8,167,-8,2.51f,0,6);break;
    case 23:
        // Two diagonal lifting chains, followed by alternating counterweights.
        for(int j=0;j<3;j++)for(int d:{-1,1}){
            int u=d*(163-j*53);
            wave(u,-156,-u,-8,.52f*j,1,6,.19f);
            pillar(u,.31f+.52f*j,85+j*18,10);
        }
        wave(-145,-14,145,-14,1.98f,0,7);break;
    }
    return v;
}
void ritual(Game&g,Enemy&e,const Input& in){
    if(e.kind<10||e.dead||g.mode!=Mode::Playing)return;
    auto& p=g.player;
    auto& r=e.rite;
    if(!bell::inArena(g,e)||std::abs(p.x-e.x)>500||std::abs(p.y-e.y)>221){
        r.active=false;r.delay=2.6f;return;
    }
    if(!r.active){
        if(e.bound>0)return;
        r.delay-=g.dt;
        if(r.delay>0||e.phase==2||city::arms::running(e)||(e.phase==1&&bell::isCopy(e)))return;
        r.active=true;r.elapsed=0;r.ox=e.x;r.oy=e.y;r.x=p.x;r.y=p.y;
        r.dir=e.x<p.x?1:-1;
        // Project onto nearby ground instead of planting a rune in mid-jump.
        for(int d=0;d<90;d++){
            float y=p.y+d+.05f;
            auto k=g.room().at(int(p.x/Tile),int(y/Tile));
            if(g.solidAt(p.x,y)||k==TileKind::Platform){r.y=std::floor(y);break;}
        }
        r.spirit=!g.spirit;r.seal=r.x-28*r.dir;++r.form;
        e.phase=0;e.telegraph=0;e.attackCd=4.85f;
        e.vx=0;e.vy=0;g.sound(9,.6f);
    }
    r.elapsed+=g.dt;
    if(r.elapsed<1.24f&&g.spirit==r.spirit&&std::abs(p.x-r.seal)<70&&
       std::abs(p.y-r.y)<73&&(in.attack||in.attackPressed||in.castPressed)){
        r.active=false;r.delay=7;e.bound=1.22f;e.phase=3;e.timer=.48f;
        g.burst(r.seal,r.y-24,0x78eae5,32);g.burst(e.x,e.y-22,0xffcd83,22);
        g.sound(8,.61f);p.energy=std::min(p.maxEnergy,p.energy+14);
        g.save.intercepted++;g.progressDirty=true;
        const auto& seals=g.save.funerals;
        if(wake::unlocked(seals,0))e.bound+=.36f;
        if(wake::unlocked(seals,1))p.energy=std::min(p.maxEnergy,p.energy+12);
        if(wake::unlocked(seals,2))p.hp=std::min(p.maxHp,p.hp+8);
        if(e.kind>=13&&e.kind<wake::firstBoss&&city::isActive(g)&&
            (g.save.funerals.verified&(1<<(e.kind-13)))){
            e.bound+=.66f;
            if(p.flasks<3)++p.flasks;
            g.floatTexts.push_back({p.x,p.y-47,1.5f,city::tr(g,"双界作证","BEAR WITNESS"),0xffcf8a});
        }
        g.floatTexts.push_back({e.x,e.y-68,1.5f,city::tr(g,"截断","SEVERED"),0x7bf5db});
        g.damageEnemy(e,e.maxHp*.053f,-1);return;
    }
    auto v=pattern(e);
    for(int i=0;i<v.size;i++)if(v.attacks[i].live(r.elapsed)){
        for(float u:{-5.f,-11.f,-17.f})if(v.touches(i,p.x,p.y+u,5)){
            g.damagePlayer(e.enraged?16.f:12.f,r.x);
            break;
        }
    }
    if(r.elapsed>v.end){
        r.active=false;r.delay=e.enraged?5.15f:7.12f;
        e.phase=3;e.timer=.82f;e.telegraph=0;e.vx=0;e.attackCd=.62f;
    }
}
} // namespace sf::wild
