// The palace bound each animal to a different dead name. The two faces
// keep one position, hit box, status, death flag, and loot roll.
namespace {
constexpr Twins bindings[]={
    {Shell,Leech,{"淹没的潜钟","The sunken bell"},
     {"试音筒沉进水井，铜铃被蟹背驮走，熔蜡被蛭吞下。过界那一瞬，两种东西还围着同一只筒。","When the test roll sank a crab took the bell. A leech took the wax. Across the Veil both circle the same sunken roll."}},
    {Bloom,Sexton,{"棺上的花","Flowers on the bier"},
     {"守墓人给尚有脉搏的病人系铃，园丁用灯笼花标病床。两人都怕夜里错过同一阵微弱的呼吸。","A bell at the wrist, a bloom on the bed. The sexton and gardener both feared they might miss a faint breath in the night."}},
    {Owl,Ray,{"缆线上的猎手","Hunters on the wire"},
     {"水淹邮站以前，夜鸮伏在缆线上捕鼠。大水过后，鳐群沿着同一条线的倒影游进了天井。","Owls hunted mice from the cable over the post. After the flood rays followed its reflection into the courtyard."}},
    {Banner,Usurer,{"秤上的军旗","The price of a flag"},
     {"等候验印的兵总把旗帜卷起来，裹住沉重的铜章。金库里的噬铜兽学会了循着旗布的气味觅食。","Guards wrapped heavy seals in their flags. The gnawers in the vault learned the smell of that cloth."}},
    {Salamander,Puppet,{"煤窑木偶戏","The pit theatre"},
     {"矿工把小木偶放在窑口，替炭脊螈试烟。空王封窑那天，偶人忽然抬手，指着地底还在敲管的人。","Miners set a puppet at the flue to test the air for the coalbacks. When the Crown sealed the pit it raised one hand, pointing to those still tapping on the pipes."}},
    {Fox,Hart,{"两道足印","Two tracks"},
     {"旧猎场的霜角麋倒下以后，狐狸循着蹄印找到了出路。现在还常有人看见雾里并排亮起两双眼。","A fox followed a fallen hart's tracks out of the grounds. Walkers still see both pairs of eyes in the fog."}},
    {Railjaw,Rivet,{"锯齿与铆钉","Teeth and rivets"},
     {"新桥缓缓落下，旧桥的铆钉往上飞。把两张图压在一起，刚好能看见桥栏当初断在哪个孔。","The new deck went down as the old rivets flew up. Overlay the sketches and the broken joint is plain."}},
    {Kite,Shroud,{"窗外与窗内","At the window"},
     {"疗所的孩子听见哨音，就在玻璃上描一双翅膀。那是林教他们的。数到第十双，护士就该来换药了。","Each time a whistle blew the children drew wings on the window. Lin taught them. Ten pairs meant it was time for fresh dressings."}}
};
static_assert(std::size(bindings)==pairs);
}
const Twins& pairAt(int id){return bindings[std::clamp(id,0,pairs-1)];}
int thread(int breed){
    for(int i=0;i<pairs;i++)
        if(breed==bindings[i].living||breed==bindings[i].echo)return i;
    return -1;
}
void shift(Game& g,bool inCombat){
    bool caught=false;
    for(auto& e:g.enemies){
        if(!e.tethered||e.dead)continue;
        int k=thread(e.breed);
        if(k<0)continue;
        int next=g.spirit?bindings[k].echo:bindings[k].living;
        if(next==e.breed)continue;
        e.breed=next;
        float dx=std::abs(g.player.x-e.x),dy=std::abs(g.player.y-e.y);
        bool riposte=inCombat&&e.phase==1&&e.telegraph>0&&dx<=348&&dy<=214&&e.bound<=0;
        if(riposte){
            // A parry is an opportunity, not free damage. Only the next hit
            // can pull this thread and it must be made before it fades.
            e.seam=1.6f;e.bound=.54f;e.vx=e.vy=0;
            e.phase=3;e.timer=.39f;e.attackCd=1.81f;
            e.telegraph=e.actionTime=0;
            g.burst(e.x,e.y-17,0xa9f2e4,17);
            caught=true;
        }else if(e.phase==2){
            // A body mid-leap cannot inherit a different species' attack
            // clock. Committed projectiles and current vertical inertia stay.
            e.phase=3;e.timer=.38f;e.attackCd=1.13f;
            e.telegraph=e.actionTime=e.vx=0;
        }else if(e.phase==1){
            e.timer=std::max(e.timer,.44f);e.telegraph=e.timer;
            e.rite.spirit=g.spirit;
        }
        if(inCombat&&dx<455&&dy<256)g.burst(e.x,e.y-12,g.spirit?0x6ce3e0:0xffbc68,7);
    }
    if(caught)g.sound(15,.78f);
}
float unravel(Game&g,Enemy&e,float damage){
    if(e.seam<=0||!e.tethered||e.dead)return damage;
    e.seam=0;
    g.player.energy=std::min(g.player.maxEnergy,g.player.energy+8.f);
    g.floatTexts.push_back({e.x,e.y-53,1.24f,city::tr(g,"断线  +8","Severed  +8"),0x8aefe6});
    g.burst(e.x,e.y-15,0xffd581,10);g.sound(16,.65f);
    return damage*1.5f;
}
