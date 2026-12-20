#include "game.h"
#include "liquids.h"
#include <algorithm>
#include <cmath>

namespace sf::wake {
namespace {
using T=TileKind;
constexpr Path entries[]={
 {0,49,28,58,26,0,0xffb16c,{"面包架后的木门","Pantry door"}},
 {4,49,29,62,28,4,0xd7cf8b,{"鹿角洞口","Antler den"}},
 {0,203,32,220,28,2,0x66e1da,{"盐水下的裂隙","Flooded arch"}},
 {8,9,16,20,25,8,0x89c7ff,{"折光的望镜","Signal lens"}},
 {6,57,26,65,28,6,0xcce891,{"育婴树的空洞","Nursery hollow"}},
 {0,350,22,360,25,9,0xff9052,{"炉膛检修门","Boiler access"}},
 {11,53,26,63,28,11,0xe2b3ed,{"银棺里的甬道","Mirror passage"}},
 {0,514,20,526,26,12,0xffe5ad,{"白花掩着的暗门","Flowered hatch"}}
};
static_assert(std::size(entries)==count);
struct Plan {
    int arena,idler,deep,profile[13];
    Structure home,high;
    int breeds[12];
};
using S=Structure;
using namespace wild;
// Each column of the profile is a survey point, 14 tiles apart. Each chamber
// has its own watershed, relief, vault section, sightline and two wardens.
constexpr Plan plans[]={
 {214,46,60,{26,26,30,36,36,30,26,24,28,34,33,31,31},S::Cottage,S::Inn,
    {0,9,4,11,0,2,7,11,0,10,4,9}},
 {224,67,56,{28,28,23,17,20,25,28,22,17,24,28,26,24},S::Barracks,S::Belfry,
    {9,8,3,4,2,9,8,7,6,8,4,9}},
 {230,45,65,{28,28,31,38,39,33,33,37,42,41,36,34,35},S::Aqueduct,S::Library,
    {0,6,1,6,10,0,11,1,6,1,10,0}},
 {240,75,56,{32,32,25,22,25,24,18,15,20,23,19,16,20},S::Observatory,S::Gallery,
    {3,11,9,10,3,11,4,9,7,11,7,3}},
 {221,60,68,{25,25,30,35,39,32,30,34,28,23,20,24,29},S::Conservatory,S::Cottage,
    {2,9,2,0,8,2,9,3,8,2,8,0}},
 {253,71,68,{23,23,25,30,37,41,37,32,37,34,26,31,34},S::Foundry,S::Barracks,
    {5,1,4,5,6,1,11,5,9,5,1,7}},
 {234,82,60,{30,30,25,18,21,28,31,26,22,28,31,24,26},S::Crypt,S::Cathedral,
    {7,11,3,9,10,4,7,11,3,11,10,4}},
 {247,59,55,{31,31,27,21,23,17,15,19,23,27,25,19,18},S::Conservatory,S::Observatory,
    {10,1,11,9,6,8,5,7,4,11,8,3}}
};
static_assert(std::size(plans)==count);
int centre(int x){return x*Tile+8;}
void marker(Room&r,int id,Sign sign,int x,int y){
    Object o;o.kind=ObjectKind::Vigil;o.x=float(centre(x));o.y=float(y*Tile);
    o.id=id;o.targetRoom=int(sign);
    r.objects.push_back(o);
}
int round(float v){return int(std::floor(v+.5f));}
}
const Path& path(int i){return entries[std::clamp(i,0,count-1)];}
int habit(int i,int foe){return plans[i].breeds[foe];}
int court(int i){return plans[i].arena;}
int west(int i){return court(i)-23;}
int east(int i){return court(i)+24;}
int ledge(int i){return plans[i].profile[12];}
int shaft(int i){return plans[i].idler;}
int mouth(int i){return shaft(i)+48+i%3*6;}
int vault(int i){return plans[i].deep;}
int rest(int i){return court(i)-33;}
int road(int i,int x){
    const int* h=plans[i].profile;
    if(x<14)return h[0];
    if(x>=168){
        int a=court(i)-x;
        if(a<=-26)return h[12]-std::min(4,(-a-26)/3);
        if(std::abs(a)<=21){
            int ridge=(i==1||i==4||i==6)?2:1;
            return h[12]-std::clamp((std::abs(a)-11)/4,0,ridge);
        }
        return h[12];
    }
    auto survey=[&](int u){
        int k=u/14;
        return h[k]+(h[k+1]-h[k])*(u%14)/14.f;
    };
    // Flat winch landings include a solid lip. One-way planks set higher than
    // their approach would otherwise let an ordinary walker slip underneath.
    for(int c:{shaft(i),mouth(i)}){
        int d=std::abs(x-c);
        if(d<=3)return round(survey(c));
        if(d<10)return round(survey(c)+(survey(x)-survey(c))*((d-3)/7.f));
    }
    return round(survey(x));
}
void place(Room&r){
    for(int i=0;i<count;i++){
        const auto& a=path(i);
        if(a.from==r.id)marker(r,i,Sign::Entrance,a.column,a.row);
    }
    if(r.id==0){
        marker(r,0,Sign::Supper,4,22);
        for(int i=0;i<gateCount;i++)marker(r,i,Sign::Threshold,159+i*160,28);
    }
}
void prepare(Room&r,int i){
    r=Room{};r.id=room;r.biome=path(i).biome;r.w=court(i)+44;r.h=78;
    r.tiles.resize(r.w*r.h,T::Air);
    const auto& p=plans[i];
    auto tile=[&](int x,int y)->T&{return r.tiles[y*r.w+x];};
    int lo=shaft(i),hi=mouth(i),depth=vault(i),height=ledge(i);
    auto put=[&](Sign sign,int x){marker(r,i,sign,x,road(i,x));};
    auto fill=[&](int x,int a,int b,T t){
        for(int y=std::max(a,0);y<std::min(b,r.h);y++)tile(x,y)=t;
    };
    for(int x=0;x<r.w;x++){
        int y=road(i,x);
        fill(x,y,r.h,T::Stone);
        if(x==0||x==r.w-1){fill(x,0,y,T::Stone);continue;}
        // Arches cut into an existing hillside, open to the sky at intervals.
        float t=x*.113f+i;
        float gap=16+std::sin(t)*4.2f+std::sin(t*2.71f)*2.2f+std::sin(t*6.8f)*.9f;
        if(i==0||i==2||i==5||i==6){
            float shaftLight=std::max(0.f,std::cos(t*.57f-.91f)-.7f)*44;
            if(x>west(i)-9&&x<east(i)+8)gap+=6;
            fill(x,0,y-int(gap+shaftLight),T::Stone);
        }else if(x<52&&x>21&&i!=3){
            int arch=round(6*std::sin((x-21)*.101f));
            if(arch>0)fill(x,y-13-arch,y-12-arch/4,T::Stone);
        }
    }
    // A second passage cuts obliquely through the subsoil. The two chimneys
    // are real vertical shafts. Descend through the planks or use the winch.
    for(int x=lo-10;x<=hi+10;x++){
        int clip=std::max({0,lo-x,x-hi});
        float u=float(x-lo)/(hi-lo);
        int roof=depth-13-round(3*std::sin(u*9+i)+1.4f*std::cos(x*.69f))+clip*clip/10;
        int floor=depth+round(2*std::sin(6.28f*u)*std::sin(12.56f*u))-clip*clip/14;
        if(x>=lo+12&&x<=hi-12){
            if(i==2||i==4||i==7)floor=depth;
            if(std::abs(x-(lo+hi)/2)<5)floor=depth;
        }
        if(std::abs(x-lo)<5||std::abs(x-hi)<5)floor=depth;
        fill(x,std::max(roof,road(i,x)+4),floor,T::Air);
    }
    for(int c:{lo,hi}){
        for(int x=c-2;x<=c+2;x++){
            int y=road(i,x);
            fill(x,y,depth,T::Air);tile(x,y)=T::Platform;
        }
        marker(r,i,Sign::Hatch,c,road(i,c));marker(r,i,Sign::Rope,c,depth);
    }
    if(i==2||i==4||i==7){
        int a=lo+12,b=hi-12;
        for(int x=a+1;x<b;x++){
            int d=std::min({3,x-a,b-x});
            fill(x,depth,depth+d,T::Air);
        }
        fillBasin(r,{a,b,depth,depth+3},depth);
    }
    // Elevated alternative line of travel. Material stone gives way to a
    // different span of roots and bone in spirit. Both leave the road open.
    for(int c:{28,lo+20,hi+8,151,court(i)-15,court(i)+15}){
        int y=road(i,c);
        bool battle=c>west(i);
        int slope=(c*3+i)%2?-1:1;
        bool ether=battle?((c>court(i))==(i%2!=0)):((c+i)&1)!=0;
        int left=3+(i+c)%3,right=2+(i*3+c)%3;
        for(int j=-left;j<=right;j++){
            int x=c+j;
            if(std::abs(x-hi)<5||std::abs(x-lo)<5||(!battle&&x>141&&x<150))continue;
            // A forked bough or a stair of ribs, rising one stride in the
            // direction of the bank. Avoid a low lintel over the front line.
            int saddle=(j*slope>1?1:0)-(j*slope<-2?1:0);
            int top=std::min(road(i,x)-4,y-(battle?5:4)-saddle);
            if(top>3&&tile(x,top)==T::Air&&tile(x,top-1)==T::Air&&tile(x,top-2)==T::Air)
                tile(x,top)=ether?T::Spirit:T::Material;
        }
    }
    auto house=[&](S s,int x,int n,int levels){
        int y=road(i,x);
        r.buildings.push_back({s,x,y,n,levels,unsigned((i+2)*779+x),false});
        for(int k=0;k<levels;k++)for(int j=x;j<x+n;j++){
            for(int a=y-6*(k+1);a<y-6*k;a++)tile(j,a)=T::Air;
            tile(j,y-6*(k+1))=T::Platform;
        }
    };
    house(p.home,3,11,1);
    house(p.high,rest(i)-7,12,2);
    put(Sign::Return,5);put(Sign::Witness,12);
    put(Sign::Offering,rest(i)-7);put(Sign::Refuge,rest(i)+1);
    put(Sign::Survivor,east(i)+4);put(Sign::Egress,east(i)+13);
    int trace=(lo+hi)/2;
    int bed=depth;while(bed<r.h-2&&tile(trace,bed)!=T::Stone)bed++;
    marker(r,i,Sign::Trace,trace,bed);
    auto spawn=[&](int n,int x,int y){
        int b=p.breeds[n];
        int kind=b==Owl||b==Ray?2:b==Shell||b==Banner?4:0;
        int altitude=0;
        if(kind==2){
            for(int h:{66,49,26,91,109}){
                bool clear=true;
                for(int v=(y*Tile-h-17)/Tile;v<=(y*Tile-h-1)/Tile;v++){
                    auto current=r.at(x,v);
                    if(current!=T::Air&&current!=T::Platform)clear=false;
                }
                if(clear){altitude=h;break;}
            }
        }
        r.spawns.push_back({float(centre(x)),float(y*16-altitude),kind,firstFoe+n});
    };
    // The stamped pair are part of the main approach. Above and below them
    // are optional patrols. Nothing requires retracing the lower passage.
    int cols[]={26,37,lo-5,lo+11,lo+29,hi-6,hi+9,hi+18,151,rest(i)-25,rest(i)-16};
    for(int n=0;n<11;n++){
        int x=cols[n];
        if(n==8)x=std::min(x,cols[9]-10);
        spawn(n,x,road(i,x));
    }
    spawn(11,lo+7,depth-1);
    r.spawns.push_back({float(centre(court(i)+6)),float(height*16),firstBoss+i,firstFoe+15});
}
} // namespace sf::wake
