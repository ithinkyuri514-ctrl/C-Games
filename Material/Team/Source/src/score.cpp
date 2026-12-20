#include "score.h"
#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf::score {
unsigned Cue::code()const{
    return (region&15u)|(unsigned(place)<<4)|(unsigned(spirit)<<8)|(unsigned(combat)<<9)|
        (unsigned(rage)<<10)|(unsigned(reading)<<11)|((tone&31u)<<12);
}
Cue Cue::decode(unsigned x){
    return {x&15u,Place(x>>4&15u),bool(x&256),bool(x&512),bool(x&1024),bool(x&2048),x>>12&31u};
}
Cue scene(const Game& g){
    Cue c;
    if(g.mode==Mode::Title||g.rooms.empty()){c.place=Hall;return c;}
    c.spirit=g.spirit;
    c.region=unsigned(std::clamp(g.biome(),0,12));
    c.reading=g.mode!=Mode::Playing||g.kit.open||g.logbook.open||
        g.vigil.page!=wake::Page::None||g.route.panel!=city::Panel::None||
        g.tramRide.page!=tram::Page::Closed;
    const auto& p=g.player;
    bool cityMap=city::isActive(g),memory=wake::active(g);
    if(g.investigation.page==bell::Page::Opening&&g.investigation.item!=harbor::Alarm){
        const auto& s=g.investigation;
        c.place=Crossing;c.spirit=s.item!=harbor::Launch&&
            (s.item!=harbor::Pier||(!s.shade&&s.scene<harbor::heart+1&&harbor::shot(s.item,s.scene).lens!=harbor::Lens::Later));
        c.region=12;c.reading=false;
        c.tone=s.item==harbor::Pier?(s.scene<3?1u:s.scene<22?2u:s.scene<harbor::heart+1?3u:4u):
            s.item==harbor::Launch?5u:0u;
        return c;
    }
    if(g.investigation.page==bell::Page::Ferry){
        const auto& a=g.investigation.trip;
        bool fold=a.mode==ferry::Mode::Fold;
        c.region=fold?12u:unsigned(3+a.run()*3);
        c.tone=fold?(a.turned?4u:2u):unsigned(a.run());
        c.spirit=fold?!a.turned:a.ghost;
        c.place=fold?Crossing:Shore;
        c.reading=!fold&&a.mode!=ferry::Mode::Row;
        c.combat=!fold&&a.boss()&&a.enemies[0].live();
        c.rage=c.combat&&a.enemies[0].phase()==2;
        return c;
    }
    if(cityMap){
        c.tone=unsigned(g.save.city.current/city::casesPerDistrict);
        c.region=(c.tone+1u)%13;
    }else if(memory)c.tone=unsigned(g.save.funerals.current+12);
    else c.region=unsigned(std::clamp(g.regionId(),0,12));
    if(g.mode==Mode::Ending||(g.roomId==0&&g.regionId()==12))c.place=Dawn;
    else if(p.inWater||(g.roomId==0&&p.y>1320))c.place=Shore;
    else if(memory)c.place=Branch;
    else if((g.roomId==0&&p.y>586)||(cityMap&&city::below(g,city::location(g))))c.place=Below;
    else if(g.mode==Mode::Forge||g.mode==Mode::Shop||g.vigil.page==wake::Page::Supper||
        (g.roomId==0&&p.x<285&&p.y<532))c.place=Hearth;
    else if(g.biome()==2||g.biome()==8)c.place=Archive;
    for(const auto& e:g.enemies)if(e.kind>=10&&!e.dead&&bell::inArena(g,e)&&std::abs(p.x-e.x)<560&&std::abs(p.y-e.y)<320){
        if(memory&&!wake::engaged(g))continue;
        c.combat=true;c.tone=unsigned(e.kind-10);c.rage=e.enraged||e.hp*2<=e.maxHp;
        break;
    }
    return c;
}
namespace {
// Each stave is an eight-note call in the Dorian family and an independent
// answer. 99 is a rest. The same bar counter drives both worlds.
struct Stave {
    int tonic,pace;
    int call[8],answer[8];
};
constexpr int r=99;
constexpr Stave streets[]={
    {38,378, {0,7,10,9,7,r,3,2}, {12,10,7,r,9,5,3,0}}, // the inn
    {35,336, {0,r,7,5,3,0,2,r}, {7,8,7,3,5,r,2,0}},
    {40,407, {7,10,12,14,r,12,9,7},{3,r,7,5,10,9,5,2}},
    {37,402, {3,7,8,7,5,r,2,0},{12,r,10,7,8,3,5,r}},
    {33,352, {0,3,7,10,7,r,5,7},{10,7,3,2,5,7,0,r}},
    {36,276, {0,0,7,r,5,3,2,r},{3,5,7,10,8,7,3,2}},
    {41,401, {7,3,r,5,10,9,5,0},{12,10,9,7,r,5,3,7}},
    {31,438, {0,r,3,2,0,7,5,3},{7,5,r,10,8,7,3,2}},
    {42,331, {0,7,14,12,9,7,r,3},{3,10,9,5,7,r,2,0}},
    {34,296, {0,3,2,0,7,3,2,r},{7,10,r,5,7,3,r,0}},
    {39,414, {2,3,7,5,r,3,0,2},{10,7,5,r,3,2,0,7}},
    {36,388, {0,r,7,8,7,3,2,0},{12,10,r,3,7,5,3,2}},
    {38,396, {0,4,7,r,9,14,12,7},{12,9,7,4,2,4,7,r}} // morning
};
constexpr int bass[]={0,0,-5,-5,-2,-2,-7,-7,0,3,-5,-5,-2,-7,0,0};
constexpr int ostinato[]={0,7,12,7,0,3,7,5,0,7,10,12,7,5,3,2};
constexpr int meters[]={0b1000100010010010,0b1001001010001000,0b1000101010010100,
                       0b1010001010010010,0b1001010010100100,0b1010100010010001};
}
Ensemble::Ensemble(){
    for(int i=0;i<4096;i++)waves[i]=float(std::sin(i*6.283185307179586/4096));
}
float Ensemble::wave(float x)const{
    float u=x*4096.f;
    int n=int(u);
    float f=u-n;
    n&=4095;
    return waves[n]+f*(waves[n+1]-waves[n]);
}
float Ensemble::grain(){
    rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;
    return (float(rng&65535u)-32767.f)/32768.f;
}
void Ensemble::pick(Part part,Voice voice,int key,float duration,float strength,float pan,float offset){
    if(key>100)return;
    auto* s=&strings[0];
    for(auto& test:strings){
        if(test.age>=test.length){s=&test;break;}
        if(test.length-test.age<s->length-s->age)s=&test;
    }
    const float periods=440.f*std::exp2((key-69)/12.f);
    static constexpr float attacks[]={.42f,.006f,.012f,.115f,.004f,.18f,.003f};
    *s={voice,part,-int(offset*rate),int(rate*duration),0,periods/rate,strength,
       1-pan*.63f,1+pan*.63f,1/(rate*attacks[voice])};
}
void Ensemble::conduct(Cue c){
    c.region=std::min(12u,c.region);
    if(c.place==Dawn)c.region=12;
    if(c.place==Crossing&&cue.place!=Crossing){pulse=0;countdown=0;}
    if(frames&&cue.combat!=c.combat&&c.place!=Crossing){
        int root=streets[c.region].tonic;
        if(c.combat){
            pick(Guard,Drum,root-3,.85f,.080f,0);
            pick(Guard,Reed,root+7,1.4f,.037f,-.64f);
        }else{
            pick(Common,Glass,root+19,2.6f,.035f,-.37f);
            pick(Common,Pipe,root+24,2.9f,.040f,.34f,.22f);
        }
    }
    cue=c;
}
void Ensemble::beat(){
    const auto& line=streets[cue.region];
    const unsigned step=pulse%16,bar=pulse/16;
    int root=line.tonic,home=root+bass[(bar/2)%16];
    bool battle=cue.combat;
    bool lowRoad=cue.place==Below||cue.place==Shore;
    bool homeFire=cue.place==Hall||cue.place==Hearth;
    int pace=battle?(cue.rage?202:238):line.pace+(lowRoad?42:0);
    float beatTime=pace*.001f;
    countdown=pace*rate/1000;
    if(cue.place==Crossing){
        countdown=(cue.tone==5?405:496)*rate/1000;
        // Two parts of a duet. Bedside and pier share the same downbeat.
        constexpr int lineA[]={2,r,9,11,r,6,r,r,4,r,2,r,r,r,r,r};
        constexpr int lineB[]={r,r,r,14,r,13,9,r,11,9,r,6,r,r,4,r};
        const int chords[]={38,35,31,33};
        int base=chords[bar%4];
        float v=cue.tone==3?.26f:cue.tone==2?.57f:1.f;
        if(!step||step==8){
            pick(Common,Bow,base,4.9f,.042f*v,-.37f);
            pick(Common,Bow,base+7,4.5f,.019f*v,.43f,.14f);
        }
        if(lineA[step]!=r){
            pick(Lamp,Lute,60+lineA[step],2.48f,.045f*v,-.48f);
            pick(Echo,Pipe,60+lineA[step],2.29f,.024f*v,-.45f,.04f);
        }
        if(lineB[step]!=r&&cue.tone!=3){
            pick(Echo,Glass,60+lineB[step],3.31f,.038f*v,.62f,.13f);
            if(cue.tone>=4)pick(Lamp,Lute,60+lineB[step],1.53f,.036f,.47f,.15f);
        }
        if(step==13&&(bar&1)&&cue.tone<4)pick(Common,Reed,57,2.84f,.020f*v,0);
        return;
    }
    if(step==0||step==8){
        int bassNote=step==8&&(bar+cue.tone)%5==2?home+7:home;
        float length=beatTime*10;
        pick(Common,Bow,bassNote,length,.043f,-.17f);
        pick(Common,Bow,home+7,length,.022f,.55f,.085f);
        if(bar%4!=3)pick(Common,Reed,home+12,length,.011f,-.5f,.34f);
        if(homeFire&&step==0)pick(Lamp,Lute,root+19,3.1f,.031f,.48f,.05f);
        if(lowRoad&&step==0)pick(Common,Reed,home-7,length,.024f,0,.1f);
    }
    // Leave a breath between verses. The answer continues across a shift
    // even when the player enters a menu or interrupts a boss wind-up.
    const bool rest=bar%8==6||bar%11==9;
    if(step%2==0&&!rest){
        unsigned n=step/2;
        bool descending=(bar/4)%3==1;
        int a=line.call[descending?7-n:n];
        int b=line.answer[(n+(bar%4==2?2:0))%8];
        float lead=battle?.48f:homeFire?1.f:.81f;
        float pan=.58f*grain();
        if(a!=r&&(bar%3!=2||n%2==1)){
            int key=root+24+a-(bar%5==4?12:0);
            pick(Lamp,homeFire||n%3?Lute:Pipe,key,1.6f,.035f*lead,pan);
            if(n==3&&bar%3==0)pick(Lamp,Pipe,key-12,2.1f,.019f*lead,-pan,.11f);
        }
        if(b!=r&&(n+bar)%5!=0){
            pick(Echo,Glass,root+24+b,2.9f,.032f*lead,-pan,.063f);
            if(n%3==0)pick(Echo,Reed,root+12+b,2.6f,.021f*lead,pan,.21f);
        }
    }
    if(step%4==1&&(bar%3==1||homeFire)&&!battle){
        int key=home+12+ostinato[(step+bar)%16];
        pick(Lamp,Lute,key,1.38f,.020f,.74f);
        pick(Echo,Pipe,key+12,1.53f,.015f,-.62f,.18f);
    }
    // Ci's landing signal on a brass bell. The other bank answers on glass.
    if(cue.place==Shore&&step==3&&bar%3==0){
        for(float d:{0.f,.54f,.72f}){
            pick(Lamp,Hammer,root+24+(d>0?5:0),.52f,.033f,.66f,d);
            pick(Echo,Glass,root+31-(d>0?5:0),1.15f,.031f,-.64f,d+.31f);
        }
    }
    if(cue.place==Archive&&step==6&&bar%2)pick(Common,Glass,root+31,3.1f,.02f,grain()*.5f);
    if(battle){
        int mask=meters[cue.tone%std::size(meters)];
        if(mask&(32768>>step)){
            pick(Guard,Drum,home-(step==0?3:0),.6f,step==0?.082f:.064f,0);
            pick(Guard,Hammer,root+12+(step%3?7:0),.3f,.030f,.6f*grain());
        }
        if(step%2==0||cue.rage){
            int key=home+ostinato[(step+cue.tone)%16];
            pick(Guard,Lute,key+12,.55f,.049f,step%4<2?-.5f:.48f);
            if(cue.rage&&step%4==3)pick(Guard,Reed,key+19,.63f,.03f,.12f);
        }
    }
    ++pulse;
}
Stereo Ensemble::sample(){
    if(countdown--<=0)beat();
    shade+=(float(cue.spirit)-shade)*.00064f;
    tension+=(float(cue.combat)-tension)*.00033f;
    hush+=(float(cue.reading)-hush)*.00035f;
    fade+=(1-fade)*.00016f;
    const float gains[]={1,1-shade,shade,tension};
    float noise=grain();
    air+=.087f*(noise-air);
    low+=.015f*(air-low);
    swirl+=.002f*(low-swirl);
    float wind=cue.place==Shore?.086f:cue.place==Below?.037f:.014f;
    float room=(low+swirl)*wind+(air-low)*wind*.13f;
    if(cue.place==Hearth){
        chime*=.979f;
        if(noise>.9993f)chime=.046f;
        room+=chime*air*(1-shade);
    }
    Stereo mix{room,room};
    for(auto& s:strings){
        if(s.age>=s.length)continue;
        if(s.age<0){s.age++;continue;}
        float life=float(s.age)/s.length,tail=1-life;
        float amt=std::min(1.f,s.age*s.attack)*s.volume*gains[s.part];
        s.age++;
        float ph=s.phase;
        s.phase+=s.step*(s.voice==Drum?1.f+1.78f*tail*tail*tail*tail:1.f);
        s.phase-=int(s.phase);
        if(amt<.00002f)continue;
        float tone=wave(ph);
        switch(s.voice){
        case Bow:tone=tone+.19f*wave(ph*2)+.1f*wave(ph*3);
            amt*=tail*(1.f+life);break;
        case Reed:tone=.72f*tone+.22f*wave(3*ph)+.08f*wave(5*ph)+.035f*noise;
            amt*=tail;break;
        case Lute:tone=.8f*tone+.35f*wave(2*ph)*tail+.21f*wave(3*ph)*tail;
            amt*=tail*tail*tail;break;
        case Glass:tone=.78f*tone+.23f*wave(3*ph)*tail+.095f*wave(5*ph);
            amt*=tail*tail;break;
        case Pipe:tone=.83f*tone+.10f*wave(2*ph)+.036f*air;
            amt*=tail;break;
        case Drum:tone+=.13f*noise*tail*tail;
            amt*=tail*tail*tail;break;
        case Hammer:tone=.7f*tone+.16f*wave(4*ph)+.25f*noise;
            amt*=tail*tail*tail;break;
        }
        mix.l+=tone*amt*s.left;mix.r+=tone*amt*s.right;
    }
    float l=leftRoom[leftIndex],b=rightRoom[rightIndex];
    float send=.27f+.22f*shade+(cue.place==Below?.12f:0);
    leftRoom[leftIndex]=mix.r*send+.31f*b;
    rightRoom[rightIndex]=mix.l*send+.27f*l;
    leftIndex=(leftIndex+1)%int(leftRoom.size());rightIndex=(rightIndex+1)%int(rightRoom.size());
    float gain=fade*(1-.43f*hush);
    frames++;
    return {(mix.l+l*.52f)*gain,(mix.r+b*.52f)*gain};
}
}
