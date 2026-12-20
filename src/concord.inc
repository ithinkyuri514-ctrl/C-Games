// The last shift of a two-person job. Step onto the dead worker's treadle
// in Spirit and cross. Their echo keeps that end working while the player
// steps on a different treadle in Matter. There is no timer or extra panel.
// Each completed operation is permanent. Standing on a pedal is not.
namespace {
constexpr Partnership work[]={
    {{{-6,7},{},{}},1,{"开炉送粮","The bread lift"},{"「炉门太沉了。你去踩脚闸，我来推面包。」","'Too heavy. Take the brake while I slide the bread through.'"},
     {"一炉面包滑到街口，热气穿过了紧闭的铁门。","Bread reaches the street. Steam seeps through the gate."},{"火轮在身后再扫一次","A second sweep behind you"}},
    {{{8,-5},{},{}},1,{"拆除路障","The barricade"},{"「我拉这根绳。听见靴铃，就放下鹿角那头。」","'I'll pull. At the boot bell lower the antler end.'"},
     {"路障沉进草丛。那晚，洛安给工人留出了一条小路。","The barricade sinks. The way Loan made through the grass reappears."},{"穿阵的护身延长一倍","Twice the protection on a dash"}},
    {{{-8,5},{6,-6},{}},2,{"渡船离岸","Casting off"},{"「先松开船尾，再到另一头接缆绳。」","'Free the stern first. Then catch the bow line.'"},
     {"渡船离岸。桨叶推开水，二十八盏小灯浮了起来。","The oar bites. The ferry clears the quay. Twenty-eight lights rise."},{"退潮每消去一弹再回 4 生命","Ebb heals 4 more per bullet"}},
    {{{-4,8},{9,-5},{}},2,{"报平安","All clear"},{"「你举铜镜，我替你数。等光转过来，咱们换个位置。」","'Lift the mirror. I'll count. Trade places as the beam turns.'"},
     {"三下短光穿过雨幕，照亮了下街水闸。","Three short flashes reach the gate through rain."},{"落星尺再落两道外侧星光","Two extra beams at the edges"}},
    {{{7,-9},{-4,5},{}},2,{"两只腕牌","Two wrist tags"},{"「握住断口。我来接线，别把她们的名字弄反了。」","'Hold the ends. I'll stitch. Mind you get the names in order.'"},
     {"腕牌上的线终于接好。空摇篮旁长出一株杏树。","The tags match. An apricot tree stirs by the empty cradle."},{"同枝命中额外恢复 10 生命","10 extra life on a root hit"}},
    {{{5,-6},{-8,8},{-4,5}},3,{"重启暖管","Rekindling"},{"「把风放干净，接上热泉，最后试一下送水泵。」","'Vent the line. Connect the spring. Test the pump.'"},
     {"白瓷管热了。隔墙有个孩子把冻僵的小手贴上来。","Porcelain warms. Through the wall, a small hand touches it."},{"反弹范围扩大，反击更重","Wider, stronger reflection"}},
    {{{-6,7},{9,-7},{-9,4}},3,{"重叠的拓印","Two copies"},{"「我压着原件。你牵住这角，翻面，收好最后一份。」","'I'll hold it flat. Take the edge. Turn it over. Save the copy.'"},
     {"背面的字从纸里浮了出来。王庭没能刮掉这一份。","Writing rises from the back. One copy escaped the blade."},{"护名镜可连续抵挡两击","The mirror blocks twice"}},
    {{{8,-7},{-8,5},{5,-5}},3,{"两双手","Two pairs of hands"},{"瓷人敲了一声。你还它两声。沉寂多年的铜轮开始转了。","Porcelain knocks once. You answer twice. Brass wakes."},
     {"手模从原契上抬起。第八栏依旧空着。","Two brass hands lift. The last space remains blank."},{"多四道羽刃，起跳时短暂护身","Four more blades and a safe lift"}}
};
static_assert(std::size(work)==count);
}
const Partnership& job(int i){return work[std::clamp(i,0,count-1)];}
int finished(const Memorial& m,int i){return (m.paired>>(2*i))&3;}
bool together(const Memorial& m,int i){return i>=0&&i<count&&finished(m,i)==job(i).steps;}
int middle(int i){return (shaft(i)+mouth(i))/2;}
int socket(int i,int step,bool echo){
    const auto& p=job(i);
    const auto& a=p.link[std::clamp(step,0,p.steps-1)];
    return middle(i)+(echo?a.echo:a.brass);
}
int bed(const Game&g,int column){
    int y=vault(g.save.funerals.current)-4;
    while(y<g.room().h-1){
        auto k=g.room().at(column,y);
        if(k==TileKind::Water||k==TileKind::Stone)break;
        ++y;
    }
    return 16*y;
}
bool atWork(const Game&g){
    if(!active(g))return false;
    int i=g.save.funerals.current;
    return std::abs(g.player.y-vault(i)*16)<117&&std::abs(g.player.x-(middle(i)*16+8))<332;
}
bool atop(const Game&g,int x){
    float dy=g.player.y-bed(g,x);
    return std::abs(g.player.x-(x*16+8))<25.f&&dy>=-26&&dy<=56;
}
void handOver(Game&g){
    if(!active(g))return;
    auto& m=g.save.funerals;int i=m.current;
    auto& v=g.vigil;
    v.braced=false;v.contact=0;
    if(g.spirit||!(m.found&mark(i))||together(m,i)||!atWork(g))return;
    int step=finished(m,i),a=socket(i,step,true);
    if(!atop(g,a))return;
    v.braced=true;
    g.burst(a*16+8.f,bed(g,a)-6.f,0x73eed5,18);g.sound(7,.6f);
}
void workTogether(Game&g){
    auto& v=g.vigil;auto& m=g.save.funerals;
    int i=m.current;
    v.chime=std::max(0.f,v.chime-g.dt);
    if(!atWork(g)||g.spirit||together(m,i)||!(m.found&mark(i))){
        v.braced=false;v.contact=0;return;
    }
    if(!v.braced)return;
    int step=finished(m,i),b=socket(i,step,false);
    if(!atop(g,b)){v.contact=0;return;}
    v.contact+=g.dt;
    if(v.contact<.27f)return;
    v.braced=false;v.contact=0;v.chime=1.45f;
    m.paired+=1<<(2*i);
    g.burst(b*16+8.f,bed(g,b)-6.f,path(i).color,22);
    g.sound(8,.68f);
    if(together(m,i)){
        g.burst(middle(i)*16+8.f,vault(i)*16-32.f,0x77f6ce,33);
        g.player.energy=g.player.maxEnergy;
        g.announceQuest(w(g,job(i).name)+"   /   "+w(g,job(i).gift));
        g.notify(w(g,job(i).result),4.5f);
    }
    g.writeSave();
}
