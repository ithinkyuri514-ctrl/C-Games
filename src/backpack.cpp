#include "game.h"
#include "grade.h"
#include "liquids.h"
#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>

namespace sf::pack {
namespace {
#include "catalog.inc"
static_assert(std::size(catalog)==Count&&std::size(bodies)==bodyCount&&
    std::size(arms)==weaponCount&&std::size(spirits)==soulCount);
using G=Group;
using T=TileKind;
constexpr uint32_t pageSize=1u<<20,nodeSpace=pageSize/2;
uint32_t prefix(const Game&g){
    return (tow::active(g)?16u+city::caseCount+wake::count+tow::id(g):wake::active(g)?16u+city::caseCount+g.save.funerals.current:city::isActive(g)?16u+g.save.city.current:unsigned(g.roomId))*pageSize;
}
uint32_t key(const Game&g,int x,int y){return prefix(g)+y*g.room().w+x;}
unsigned noise(unsigned x){
    x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);
}
std::string tr(const Game& g,const char* zh,const char* en){return g.language==Language::Chinese?zh:en;}
void tell(Game&g,std::string words,float duration=2){
    g.kit.notice=duration;g.kit.note=std::move(words);
}
const std::vector<Recipe> recipes={
    {G::Goods,Tea,false,{{Dew,2},{Flax,1}},2},
    {G::Goods,Ether,false,{{Lily,1},{Crystal,1}},2},
    {G::Goods,Bread,false,{{Morel,1},{Dew,1}}},
    {G::Goods,Salve,false,{{Fang,2},{Iron,1},{Dew,1}}},
    {G::Goods,Torch,false,{{Morel,1},{Timber,1}},2},
    {G::Goods,Bomb,false,{{Flint,3},{Copper,1}},3},
    {G::Goods,MirrorOil,false,{{Lily,1},{Morel,1},{Jade,1}}},
    {G::Goods,Wind,false,{{Reed,1},{Flax,1}},2},
    {G::Goods,Seed,false,{{Dew,1},{Flint,1}},4},
    {G::Goods,Salt,false,{{Silver,1},{Crystal,1}},2},
    {G::Flesh,4,true,{{Fang,4},{Flax,3},{Timber,3}}},
    {G::Flesh,5,true,{{Iron,6},{Flint,9},{Copper,4}}},
    {G::Flesh,6,true,{{Dew,5},{Lily,3},{Timber,6}}},
    {G::Flesh,7,true,{{Cinder,5},{Silver,4},{Flax,6}}},
    {G::Spirit,6,true,{{Copper,4},{Lily,3},{Morel,3}}},
    {G::Spirit,7,true,{{Timber,3},{Jade,3},{Fang,3}}},
    {G::Spirit,8,true,{{Crystal,3},{Iron,3},{Cinder,2}}},
    {G::Spirit,9,true,{{Silver,3},{Crystal,3},{Reed,2}}},
    {G::Arms,6,true,{{Fang,2},{Copper,2}}},
    {G::Arms,7,true,{{Timber,3},{Copper,3},{Flax,1}}},
    {G::Arms,8,true,{{Flint,6},{Iron,4},{Cinder,1}}},
    {G::Arms,9,true,{{Iron,3},{Timber,4}}},
    {G::Arms,10,true,{{Flint,5},{Copper,4},{Silver,1}}},
    {G::Arms,11,true,{{Crystal,2},{Reed,2},{Jade,2}}},
    {G::Arms,12,true,{{Cinder,2},{Jade,3},{Iron,2}}},
    {G::Arms,13,true,{{Reed,3},{Fang,3},{Flax,2}}}
};
}
const std::vector<Recipe>& book(){return recipes;}
const Info& item(int n){return catalog[std::clamp(n,0,int(Count)-1)];}
int slots(G t){
    switch(t){
    case G::Goods:return Count;case G::Workshop:return int(recipes.size());
    case G::Flesh:return bodyCount;case G::Spirit:return soulCount;case G::Arms:return weaponCount;case G::Tickets:return tram::stops;
    }
    return 0;
}
const Info& gear(G t,int n){
    n=std::clamp(n,0,slots(t)-1);
    if(t==G::Workshop){const auto& v=recipes[n];return gear(v.group,v.result);}
    if(t==G::Tickets)return tram::at(n).ticket;
    return t==G::Flesh?bodies[n]:t==G::Spirit?spirits[n]:t==G::Arms?arms[n]:item(n);
}
bool owns(const Game& g,G t,int n){
    if(n<0||n>=slots(t))return false;
    if(t==G::Workshop){auto& v=recipes[n];return owns(g,v.group,v.result);}
    if(t==G::Flesh)return g.save.bodies[n];
    if(t==G::Spirit)return g.save.souls[n];
    if(t==G::Arms)return g.save.weapons[n];
    if(t==G::Tickets)return tram::lit(g.save.album,n);
    return g.save.bag.stock[n]>0;
}
std::string name(const Game&g,G t,int id){
    const auto& a=gear(t,id);return tr(g,a.zh,a.en);
}
std::string detail(const Game&g,G t,int id){
    const auto& a=gear(t,id);return tr(g,a.detail,a.english);
}
bool forgeNear(const Game& g){
    if(g.mode==Mode::Forge||g.kit.forge)return true;
    for(const auto&o:g.room().objects)if((o.kind==ObjectKind::Forge||o.kind==ObjectKind::Waystone)
        &&std::hypot(o.x-g.player.x,o.y-g.player.y)<88)return true;
    return false;
}
void write(std::ostream& o,const Inventory& bag){
    o<<"\nSATCHEL ";
    for(int v:bag.stock)o<<v<<' ';
    for(int v:bag.hot)o<<v<<' ';
    o<<bag.changed.size()<<'\n';
    for(auto [id,v]:bag.changed)o<<id<<' '<<int(v)<<'\n';
}
bool read(std::istream& in,Inventory& bag){
    std::string magic;size_t n=0;
    if(!(in>>magic)||magic!="SATCHEL")return false;
    for(int& v:bag.stock)if(!(in>>v)||v<0||v>99999)return false;
    for(int& v:bag.hot)if(!(in>>v)||v<Tea||v>=Count)return false;
    if(!(in>>n)||n>uint64_t(pageSize)*(16+city::caseCount+wake::count+tow::count))return false;
    bag.changed.clear();
    for(size_t i=0;i<n;i++){
        unsigned id;int kind;
        if(!(in>>id>>kind)||id/pageSize>=16+city::caseCount+wake::count+tow::count||kind<1||kind>4||
            ((id%pageSize>=nodeSpace)!=(kind==int(Edict::Gathered))))return false;
        if(!bag.changed.emplace(id,Edict(kind)).second)return false;
    }
    return true;
}
void give(Game&g,int id,int n,bool show){
    if(id<0||id>=Count||n<=0)return;
    auto& count=g.save.bag.stock[id];
    int before=count;count=std::min(99999,count+n);
    if(show){
        g.kit.hint=id;
        tell(g,name(g,G::Goods,id)+"  +"+std::to_string(count-before));
    }
    g.progressDirty=true;
}
void loot(Game& g,const Enemy& e){
    if(e.id<0)return;
    unsigned a=noise(g.save.seed+e.id*911+prefix(g));
    bool boss=e.kind>=10;
    if(boss||city::marked(g,e.id)||a%35==0)give(g,Cinder,boss?3:1,boss);
    if(boss||a%3==0||e.kind==2||e.kind==7){
        int id=e.kind==2||e.kind==7?Flax:e.kind==4?Iron:e.kind==5?Timber:Fang;
        give(g,id,boss?3:1,false);
        if(!boss)g.floatTexts.push_back({e.x,e.y-36,1,name(g,G::Goods,id)+" +1",item(id).color});
    }
}
bool equip(Game& g,G t,int id){
    if(!owns(g,t,id)){
        tell(g,tr(g,"还未取得，查看配方或线索。","Not yet owned. Check recipes or clues."));return false;
    }
    if(t==G::Flesh){
        if(g.player.dashTime>0||g.blocked(g.player.rect())){
            tell(g,tr(g,"先离开障碍。","Move clear of the wall first."));return false;
        }
        if(g.player.body!=Body(id)&&!g.player.grounded&&g.mode!=Mode::Forge&&
            !forgeNear(g)){tell(g,tr(g,"落地后才能改造肉体。","Land before changing flesh."));return false;}
        g.player.body=g.save.body=Body(id);
        g.applyTraits();
        g.player.hp=std::min(g.player.hp,g.player.maxHp);
        g.player.energy=std::min(g.player.energy,g.player.maxEnergy);
    }else if(t==G::Spirit)g.player.soul=g.save.soul=Soul(id);
    else if(t==G::Arms){g.player.weapon=g.save.weapon=Weapon(id);g.kit.combo=0;}
    else if(t==G::Tickets)tram::changeTicket(g,id);
    else return false;
    tell(g,tr(g,"已装备   ","Equipped   ")+name(g,t,id));g.sound(8,.65f);g.writeSave();
    return true;
}
bool craft(Game& g,int page){
    if(page<0||page>=int(recipes.size()))return false;
    auto& v=recipes[page];
    if(v.kiln&&!forgeNear(g)){
        tell(g,tr(g,"需靠近熔炉或路炉。","Stand by a forge or wayside ember."));return false;
    }
    if(v.group!=G::Goods&&owns(g,v.group,v.result)){
        tell(g,tr(g,"已铸成，可切换到装备页。","Already made. Open its equipment tab."));return false;
    }
    auto& bag=g.save.bag;
    if(v.group==G::Goods&&bag.stock[v.result]+v.count>99999)return false;
    for(auto c:v.costs)if(c.amount>bag.stock[c.id]){
        tell(g,tr(g,"还缺   ","Missing   ")+name(g,G::Goods,c.id)+" x"+std::to_string(c.amount-bag.stock[c.id]));return false;
    }
    for(auto c:v.costs)bag.stock[c.id]-=c.amount;
    switch(v.group){
    case G::Goods:bag.stock[v.result]+=v.count;break;
    case G::Flesh:g.save.bodies[v.result]=true;break;
    case G::Spirit:g.save.souls[v.result]=true;break;
    case G::Arms:g.save.weapons[v.result]=true;break;
    default:break;
    }
    tell(g,tr(g,"制成   ","Made   ")+name(g,v.group,v.result)+" x"+std::to_string(v.count));
    g.burst(g.player.x,g.player.y-16,gear(v.group,v.result).color,15);g.sound(8);g.writeSave();
    return true;
}
bool use(Game&g,int id){
    if(id<Tea||id>=Count)return false;
    auto& a=g.kit;auto& p=g.player;auto& stock=g.save.bag.stock;
    if(!stock[id]){
        tell(g,tr(g,"没有   ","Out of   ")+name(g,G::Goods,id));return false;
    }
    bool used=true;
    switch(id){
    case Tea:used=p.hp<p.maxHp;p.hp=std::min(p.maxHp,p.hp+40);break;
    case Ether:used=p.energy<p.maxEnergy;p.energy=std::min(p.maxEnergy,p.energy+55);break;
    case Bread:
        used=p.flasks<3||p.hp<p.maxHp;
        p.flasks=std::min(3,p.flasks+1);p.hp=std::min(p.maxHp,p.hp+20);break;
    case Salve:used=a.armor<=5;if(used)a.armor=50;break;
    case Torch:used=a.lamp<=6;if(used)a.lamp=90;break;
    case Bomb:{
        if(g.mode!=Mode::Playing){tell(g,tr(g,"请离开熔炉后投掷。","Leave the forge to throw."));return false;}
        if(a.charge>0)return false;
        Projectile q{p.x+p.facing*8,p.y-13,p.facing*224.f,-87,1.18f,0,65,false,4,350};
        q.special=1;g.projectiles.push_back(q);a.charge=.6f;
        a.open=false;break;}
    case MirrorOil:used=a.venom<=4;if(used)a.venom=40;break;
    case Wind:used=a.speed<=5;if(used)a.speed=45;break;
    case Seed:tell(g,tr(g,"在场景里按 G 搭桥。","Press G out in the world."));return false;
    case Salt:if(g.mode!=Mode::Playing||p.dashTime>0)return false;break;
    default:return false;
    }
    if(!used){tell(g,tr(g,"暂时用不上，已留在包中。","No effect right now. Item kept."));return false;}
    stock[id]--;
    if(id==Salt){
        a.open=false;g.spirit=false;
        if(wake::active(g))wake::enter(g,g.save.funerals.current,true);
        else if(city::isActive(g))city::enter(g,g.save.city.current,g.save.city.rest);
        else g.enterRoom(g.save.checkpointRoom,g.save.checkpointX,g.save.checkpointY);
    }
    g.sound(8,.6f);g.burst(g.player.x,g.player.y-12,item(id).color,10);
    tell(g,tr(g,"已使用   ","Used   ")+name(g,G::Goods,id));g.writeSave();
    return true;
}
// Only the catalogue decides whether a piece has a recipe. The forge,
// the bag and their pointer actions must agree on the same destination.
int recipeFor(G group,int id){
    for(int n=0;n<int(recipes.size());n++)
        if(recipes[n].group==group&&recipes[n].result==id)return n;
    return -1;
}
std::string source(const Game& g,G group,int id){
    if(recipeFor(group,id)>=0)return tr(g,"在熔炉或路炉旁制作","Make at a wayside fire or forge");
    if(group==G::Flesh){
        if(id==1)return tr(g,"灰烬回廊 · 击败灰烬守卫","Cloister / Cinder Warden");
        if(id==2)return tr(g,"帷幕教堂 · 击败帷幕合唱","Cathedral / Veiled Choir");
        if(id==3)return tr(g,"淹没档案馆 · 水下肉身龛","Archive / Drowned body shrine");
    }
    if(group==G::Spirit){
        if(id==1)return tr(g,"淹没档案馆 · 瓶中风暴","Archive / Storm in a Bottle");
        if(id==2)return tr(g,"帷幕教堂 · 击败帷幕合唱","Cathedral / Veiled Choir");
    }
    if(group==G::Arms){
        if(id==1)return tr(g,"物质界 · 交给莉丝四段记忆","Matter / Take 4 memories to Lys");
        if(id==2)return tr(g,"物质界 · 把禁页交给奈瑞丝","Matter / Give both pages to Neris");
    }
    if((group==G::Spirit||group==G::Arms)&&id>=3&&id<6)
        return tr(g,"物质界 · 在玛拉的摊上购买","Matter / Buy at Mara's stall");
    return tr(g,"旅程开始时获得","Received at the start");
}
void selectEquipment(Game&g,G group,int id){
    if(owns(g,group,id)){
        if(equip(g,group,id)&&group==G::Flesh&&g.mode==Mode::Forge)
            g.burst(g.player.x,g.player.y-15,0x7be4da,25);
        return;
    }
    int n=recipeFor(group,id);
    if(n<0){tell(g,source(g,group,id),4);return;}
    auto& a=g.kit;
    a.open=true;a.forge=g.mode==Mode::Forge;a.tab=G::Workshop;
    a.selection=n;a.notice=0;a.effort=0;g.attackBuffer=g.jumpBuffer=0;
    g.sound(11,.6f);
}
int shortage(const Game& g,int page){
    if(page<0||page>=int(recipes.size()))return -1;
    const auto& product=recipes[page];
    for(auto c:product.costs)if(c.amount&&g.save.bag.stock[c.id]<c.amount)return c.id;
    return -1;
}
bool menu(Game&g,const Input& in){
    auto& a=g.kit;
    if(a.notice>0)a.notice=std::max(0.f,a.notice-g.dt);
    if(g.route.panel!=city::Panel::None||(g.mode!=Mode::Playing&&g.mode!=Mode::Forge))return false;
    auto hit=[&](int x,int y,int w,int h){return in.mouseX>=x&&in.mouseY>=y&&in.mouseX<x+w&&in.mouseY<y+h;};
    if(!a.open){
        bool icon=in.mousePressed&&g.mode==Mode::Playing&&hit(5,41,54,19);
        bool fire=in.mousePressed&&g.mode==Mode::Forge&&hit(254,50,120,25);
        if(!in.inventoryPressed&&!icon&&!fire)return false;
        a.open=true;a.forge=g.mode==Mode::Forge;a.selection=0;a.notice=0;
        a.tab=a.forge?G::Workshop:G::Goods;g.attackBuffer=g.jumpBuffer=a.effort=0;
        if(a.forge&&g.forgeTab!=2){
            G group=g.forgeTab==0?G::Flesh:g.forgeTab==1?G::Spirit:G::Arms;
            int recipe=recipeFor(group,g.selected);
            if(recipe>=0)a.selection=recipe;
        }
        g.sound(11,.6f);return true;
    }
    if(in.inventoryPressed||in.escPressed||in.rightMousePressed||(in.mousePressed&&hit(577,32,24,23))){
        a.open=false;a.forge=false;a.notice=0;g.sound(11,.5f);return true;
    }
    int group=int(a.tab);
    if(in.codexPressed)group=(group+1)%tabCount;
    if(in.shiftPressed)group=(group+tabCount-1)%tabCount;
    for(int i=0;i<tabCount;i++)if(in.mousePressed&&hit(50+i*90,61,87,23))group=i;
    if(group!=int(a.tab)){a.tab=G(group);a.selection=0;a.notice=0;g.sound(11,.4f);return true;}
    int count=slots(a.tab);
    int& pos=a.selection;
    int dx=int(in.rightPressed)-int(in.leftPressed),dy=int(in.downPressed)-int(in.upPressed);
    if(dx)pos=(pos+dx+count)%count;
    if(dy){
        int col=pos%6;
        int next=pos+6*dy;
        if(next<0)next=col+((count-1-col)/6)*6;
        if(next>=count)next=col;
        pos=next;
    }
    bool confirm=in.interactPressed||in.enterPressed;
    for(int i=0;i<count;i++){
        if((in.mouseMoved||in.mousePressed)&&hit(53+i%6*48,92+i/6*37,45,34)){
            pos=i;
            if(in.mousePressed)confirm=true;
        }
    }
    pos=std::clamp(pos,0,count-1);
    if(in.mousePressed&&hit(359,252,218,25))confirm=true;
    int material=a.tab==G::Goods&&pos<Tea?pos:a.tab==G::Workshop?shortage(g,pos):-1;
    if(a.tab==G::Workshop&&in.mousePressed)for(int i=0;i<3;i++){
        auto c=recipes[pos].costs[i];
        if(c.amount&&hit(355,194+i*17,225,17))material=c.id;
    }
    bool mouse=in.mousePressed&&((a.tab==G::Goods&&hit(358,211,219,32))||
        (a.tab==G::Workshop&&hit(355,194,225,52))||hit(355,281,225,22));
    if((in.harvestPressed||mouse)&&(material>=0||a.pin>=0)){
        a.pin=(a.pin==material?-1:material);locate(g);
        tell(g,a.pin<0?tr(g,"取消追踪","Tracking off"):
            tr(g,"追踪  ","Tracking  ")+name(g,G::Goods,a.pin));
        g.sound(11,.5f);return true;
    }
    if(a.tab==G::Goods)for(int i=0;i<4;i++){
        if(!in.numberPressed[i]&&!(in.mousePressed&&hit(54+i*72,282,69,19)))continue;
        if(pos<Tea||pos==Seed){tell(g,tr(g,"选择可使用的物品。","Select a usable item first."));return true;}
        g.save.bag.hot[i]=pos;g.sound(8,.5f);g.writeSave();tell(g,tr(g,"已放入快捷栏 ","Assigned to belt ")+std::to_string(i+1));return true;
    }
    if(confirm){
        if(a.tab==G::Workshop){
            auto& v=recipes[pos];
            if(v.group!=G::Goods&&owns(g,v.group,v.result))equip(g,v.group,v.result);
            else craft(g,pos);
        }else if(a.tab==G::Goods){
            if(pos>=Tea)use(g,pos);
            else{
                // Click an ingredient to jump to an actual matching recipe.
                int n=-1;
                for(size_t k=0;k<recipes.size()&&n<0;k++)for(Cost c:recipes[k].costs)
                    if(c.amount&&c.id==pos){n=int(k);break;}
                if(n>=0){pos=n;a.tab=G::Workshop;a.notice=0;}
            }
        }else if(a.tab==G::Tickets&&!owns(g,a.tab,pos)){
            tell(g,tram::at(pos).place.get(g.language),3);
        }else selectEquipment(g,a.tab,pos);
    }
    return true;
}

#include "harvest.inc"
#include "arsenal.inc"
} // namespace sf::pack
