// Two stalls share one set of tokens. Gui remembers their owners.
// Only Mara can handle the goods. A rubbing crosses the Veil, not the skiff.
namespace market {
namespace {
using namespace pack;
constexpr Token counter[]={
    {{"木船模型","Model skiff"},
     {"「木匠拿它给我们演示。船到桥洞，得把桅杆放倒。我看着这小东西，一直想，连我们的船都能过去吗？」","‘The builder showed us how to lower the mast at the bridge. Looking at his model I wondered if even our boat would fit.’"},
     {"「滑槽缺一截。给我一根赤榆枝。咱们家的真船上也有这么一截。」","‘Part of the runner's missing. Bring red elm. Our real boat had one just like it.’"},
     {"「船底画了半个月亮。我记得小时候见过。你把这道月牙描给桂婆看。」","‘A crescent on the keel. I remember it from childhood. Can you draw it for Gui?’"},
     {"「从下街出去，认准有月牙的桥洞。旁边那孔净宽差一尺。那夜大雾，我就靠这道记号撑出去了。」","‘Take the arch with the crescent. The other one's a foot too narrow. I got us out of Downbell by that mark in the fog.’"},
     Timber,1,Bread,2},
    {{"无舌铃","A mute bell"},
     {"「末班车上坐不下了，车长把铃舌给了我。说要是桥那头还有人，就拿它敲栏杆。」","'The last tram was full. The driver gave me his bell clapper. Tap the rail if you see anyone left beyond the bridge, he said.'"},
     {"「这铃我认得。原来的舌头还焊在栏杆上。我用炉铜再给它铸一个。」","'I know it. They welded the old clapper to the rail. I can cast a new one in copper.'"},
     {"「我朝这头的铁轨敲了一下。桥那头也响了一声。你问问桂婆，当年她听到几声？」","‘I hit the rail here once. There was a knock from across the bridge. Ask Gui how many she heard.’"},
     {"「两声。对岸有人敲回来。我把耳朵贴在铁轨上，听见一辆车在往回开。」","‘Two. Somebody answered from across the water. I put my ear to the rail. The tram was reversing.’"},
     Copper,2,Torch,2},
    {{"缝反的小鞋","Inside-out shoe"},
     {"「逃水的孩子跑丢了一只鞋。有人替她补了一只，可针脚扎脚。她宁可光脚走。」","'A girl lost a shoe in the flood. Someone made another but the stitches bit. She went barefoot.'"},
     {"「我小时候也有双这样的。用夜蛾丝把线头缝在外边，就不会磨了。」","'I had a pair like that. Moth silk, with the seam on the outside. No blisters.'"},
     {"「鞋底有三个小洞，正好能穿一根挂绳。我好像知道它原来挂在哪儿了。」","'Three holes in the sole. Just right for a cord. I think I know where this used to hang.'"},
     {"「她把鞋吊在高窗，告诉渡船这里有孩子。船接走她时，我把鞋摘下来。一只鞋，换了一船人。」","'She hung it from a high window to signal the boats. I took it down when they came. One shoe bought a whole boatload of lives.'"},
     Flax,1,Wind,2},
    {{"两头开口的钥匙","Double key"},
     {"「守军堵住旅店前门，说是怕人回到下街。店主悄悄递给我一把钥匙，在我掌心画了两扇门。」","‘Soldiers blocked the inn to keep people out of Downbell. The innkeeper slipped me a key and drew two doors in my palm.’"},
     {"「齿断了。给我一块沉铁，我照另一头磨。倒过来看的话……这是我家储藏室的锁。」","'One bit snapped. With deep iron I can copy the other. Turn it over. That's my storeroom lock.'"},
     {"「两扇门背靠背。孩子们从旅店这头进去，从我家那头出来。难怪那天屋里全是泥脚印。」","'Back to back. In through the inn and out through our cupboard. That explains the little muddy prints.'"},
     {"「我们从两边各开一次。最后进来的小姑娘鞋底上，全是从门外蹭下来的绿漆。」","‘We opened it from both sides. Last girl through had green paint from the door all over her soles.’"},
     Iron,1,Salve,2},
    {{"裂开的车秤","Cracked weigh dial"},
     {"「有辆迁院的车从我铺子前上秤。没听见病人咳嗽，只听到铁链声。秤针转了一圈，镜面裂开了。」","‘A hospital wagon came up onto my scales. No coughs. Just chains rattling. The needle went right round. Cracked the dial.’"},
     {"「镜背有一层字。得用灵界采来的镜晶补上，才能把整行都照出来。」","'There's writing on the back. A shard of spirit glass will make the whole line legible.'"},
     {"「‘双轮炮，一门。’我小时候抄过这几个字。原来这就是我娘说的，看不见的病人。」","‘One field gun, two wheels. I copied those words as a child. Mother's invisible patient.’"},
     {"「我把过秤的底单塞进抄写员的针篮。袖口打两个结的姑娘。她冒着险把这张纸带到了桥上。」","‘I put the weight slip in a clerk's sewing basket. Two knots on her cuff. She risked her life getting it to the bridge.’"},
     Crystal,1,MirrorOil,2},
    {{"半张船图","Half a boat plan"},
     {"「我那年教女儿认航道，图画到半截，屋里涌进了水。纸被扯成了两半。你去看看，另一半还在不在。」","‘I was showing my girl the channel when the water came through the door. The chart tore in two. Will you look for the other half?’"},
     {"「我娘那晚帮人撑船。打捞上来时，手里攥着半张银苇纸。再给我一根苇子，我把它托起来。」","'Mum helped pole a ferry that night. When they pulled her out she was clutching reed paper. Bring a reed for the backing.'"},
     {"「拼上了。娘画了一道回头的水路，一直通到咱们家柜台下的台阶。她是回来接我的？」","‘It fits. She's drawn a way back to the steps under our counter. Was she coming back for me?’"},
     {"「玛拉小时候爱钻柜台，听见摇铃才肯爬出来。那晚我先送她上了车，又撑船回去摇了一回铃。还有两个孩子在里头。」","‘Mara would hide under the counter until I rang. That night I put her on the tram and rowed back to ring once more. Two children still under there.’"},
     Reed,1,Salt,2}
};
static_assert(std::size(counter)==count);
int next(const Game&g){
    const auto& m=g.save.funerals;
    for(int mask:{m.repaired&~m.returned,m.stubs&~m.repaired,full&~m.stubs})
        for(int i=0;i<count;i++)if(mask&(1<<i))return i;
    return count-1;
}
std::string words(const Game& g,city::Words w){return w.get(g.language);}
}
const Token& token(int k){return counter[std::clamp(k,0,count-1)];}
Stage stage(const Game&g,int k){
    int bit=1<<k;const auto& m=g.save.funerals;
    return m.returned&bit?Stage::Home:m.repaired&bit?Stage::Fixed:m.stubs&bit?Stage::Known:Stage::Lost;
}
int returned(const Game&g){
    int n=0;for(int a=g.save.funerals.returned;a;a&=a-1)++n;return n;
}
int price(const Game&g,int row){
    int amount=shopCatalog().at(row).price;
    return returned(g)>=3?(amount*4+4)/5:amount;
}
QuestView quest(const Game&g){
    using city::tr;
    QuestView q;q.id=15;
    q.title=tr(g,"柜台下的台阶","Under the Counter");
    q.reward=tr(g,"修好三件，玛拉的货物打八折。六件齐，喝药另回 16 魂能。",
                "Return three for 20% off. All six make flasks restore 16 energy too.");
    q.objective=std::to_string(returned(g))+" / 6   ";
    int k=next(g);
    auto& a=token(k);
    auto status=stage(g,k);
    if(status==Stage::Home){
        q.state=QuestState::Completed;q.objective+=tr(g,"六件旧物都有了来历。","All six keepsakes have a story again.");return q;
    }
    q.objective+=words(g,a.name)+"   ";
    q.realm=status==Stage::Known?1:2;q.state=QuestState::Active;
    if(status==Stage::Known){
        q.objective+=tr(g,"在玛拉摊前按 Tab，交","Tab at Mara's stall. Bring ")+pack::name(g,pack::Group::Goods,a.material)+" ×"+std::to_string(a.quantity);
        if(g.save.bag.stock[a.material]>=a.quantity)q.state=QuestState::Ready;
    }else if(status==Stage::Lost)q.objective+=tr(g,"在灵界摊位找桂婆辨认旧物。","See Gui at the spirit stall.");
    else {q.state=QuestState::Ready;q.objective+=tr(g,"回灵界让桂婆辨认修好的形状。","Show Gui the repair in Spirit.");}
    q.targetRoom=0;q.targetY=448;
    q.targetX=g.roomId==0&&g.player.x>3424?5344.f:104.f;
    return q;
}
void greet(Game&g){
    g.marketVisit={};g.mode=Mode::Shop;
    g.marketVisit.current=next(g);
    g.marketVisit.desk=g.spirit;
    g.selected=g.spirit?g.marketVisit.current:0;
    g.sound(11);
}
void input(Game&g,const Input&in){
    using city::tr;
    auto& visit=g.marketVisit;
    bool desk=g.spirit||visit.desk;
    int size=desk?count:int(shopCatalog().size());
    int& k=g.selected;
    k=std::clamp(k,0,size-1);
    auto hit=[&](int x,int y,int w,int h){
        return in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;
    };
    bool click=in.mousePressed;
    auto leave=[&](){g.mode=Mode::Playing;g.nearObject=-1;g.attackBuffer=g.jumpBuffer=0;};
    if(in.escPressed||in.interactPressed||in.rightMousePressed||(click&&hit(558,52,23,24))){leave();return;}
    const bool button=click&&desk&&hit(272,283,296,34);
    auto status=desk?stage(g,k):Stage::Home;
    bool swapButton=button&&((g.spirit&&status==Stage::Known)||
        (!g.spirit&&(status==Stage::Lost||status==Stage::Fixed)));
    if(in.shiftPressed||(click&&hit(405,53,147,22))||swapButton){
        if(!veil::listenAcross(g))return;
        if(!desk)visit.stock=k;
        if(g.spirit||stage(g,k)!=Stage::Lost){visit.desk=true;k=desk?k:visit.current;}
        else {visit.desk=false;visit.current=k;k=visit.stock;}
        return;
    }
    if(!g.spirit&&(in.codexPressed||(click&&hit(64,294,203,28)))){
        if(desk){visit.current=k;k=visit.stock;}else{visit.stock=k;k=visit.current;}
        visit.desk=!desk;g.sound(11,.4f);return;
    }
    int delta=int(in.downPressed||in.rightPressed)-int(in.leftPressed||in.upPressed);
    if(delta){k=(k+size+delta)%size;g.sound(11,.35f);}
    bool act=in.enterPressed;
    if(click||in.mouseMoved)for(int i=0;i<size;i++){
        if(!hit(70,112+i*(desk?29:26),desk?161:230,desk?27:24))continue;
        k=i;
        if(!desk&&click)act=true;
    }
    if(!desk){if(act)g.purchase(k);return;}
    auto& m=g.save.funerals;
    visit.current=k;
    const int bit=1<<k;
    const auto& a=token(k);
    auto s=stage(g,k);
    if(s==Stage::Known&&(in.harvestPressed||(click&&hit(246,248,320,23))||(!g.spirit&&button&&g.save.bag.stock[a.material]<a.quantity))){
        g.kit.pin=a.material;pack::locate(g);leave();
        g.notify(tr(g,"追踪材料    ","Tracking    ")+pack::name(g,pack::Group::Goods,a.material));return;
    }
    if(!act&&!button)return;
    if(g.spirit&&s==Stage::Lost){
        m.stubs|=bit;
        g.announceQuest(tr(g,"柜台下的台阶    Q 让玛拉看看","Under the Counter    Q to show Mara"));
    }else if(!g.spirit&&s==Stage::Known){
        int& held=g.save.bag.stock[a.material];
        if(held<a.quantity){g.sound(5,.35f);return;}
        held-=a.quantity;m.repaired|=bit;
        if(g.kit.pin==a.material){g.kit.pin=-1;pack::locate(g);}
    }else if(g.spirit&&s==Stage::Fixed){
        m.returned|=bit;
        pack::give(g,a.reward,a.amount,false);
        g.announceQuest(words(g,a.name)+"   "+pack::name(g,pack::Group::Goods,a.reward)+" ×"+std::to_string(a.amount));
    }else return;
    if(m.returned!=full)g.save.trackedQuest=15;
    g.sound(8,.56f);g.burst(g.player.x,g.player.y-18,g.spirit?0x82e8dd:0xffbe70,17);g.writeSave();
}
} // namespace market
