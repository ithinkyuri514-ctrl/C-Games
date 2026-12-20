namespace {
// Mainland entrances and forward exits are in authored tiles. None crosses
// a tower seal. The old routes keep working without a single brass fish.
constexpr Route rivers[]={
 {Puzzle::Beam,45,28,74,28,{"枯潮船坞","Lowtide Yard"},
  {"升起两架龙骨吊车，取回短桨。","Lift both cradle cranes to free the short oar."},
  {"铜鱼成对。Z 抛线挂住一只，Q 拉动另一界的吊车。","Z hooks a fish. Q pulls its partner's crane across the Veil."},
  {"我还记得她把桨一长一短摆在地板上的样子。","I remember her laying the two unequal oars side by side on our floor."},0xffba67},
 {Puzzle::Ferry,24,42,61,26,{"倒悬灯村","The Upside-Down Quay"},
  {"跟着一扇扇亮起的窗，送最后一盏灯回家。","Follow the windows. Carry the last lamp home."},
  {"先认门牌。一道刻痕、两道、三道。按这个次序牵动鱼环。","Read the cuts in the doorposts. One, two, three. Pull in that order."},
  {"漏雨的屋檐下，每盏灯都背着一个小小的铜壳。","A little brass roof over every lamp under the dripping eaves."},0xff9149},
 {Puzzle::Sluice,93,22,126,26,{"鸣潮磨坊","Floodmill"},
  {"用引船索挪开三道堰板，让泉水接手水轮。","Pull the sluice boards and let the spring turn three wheels."},
  {"水总向下走。从高处的泉眼开始，最后放尾水。","Water runs downhill. Start high at the spring, finish at the outflow."},
  {"闸门升起来。一片漆成红色的旧桨叶跟着水轮转了一圈。","One old paddle painted red comes round as the wheel turns."},0x75e5c9},
 {Puzzle::Prism,101,42,134,28,{"白石晶窟","Chalkglass Caverns"},
  {"照亮三簇石英。两侧的鱼环还会改变相邻的簇。","Light three quartz clusters. Outer rings also invert the next cluster."},
  {"每根索都会翻转它照到的晶体。中间的索只照到自己。","Every line flips its own light. The middle line only affects itself."},
  {"石室里存着两箱压舱石。她在其中一颗上面画了笑脸。","Two boxes of ballast. She drew a smile on one of the stones."},0xd9b4ff},
 {Puzzle::Bones,184,42,216,28,{"石鲸腹地","In the Stone Whale"},
  {"引出卡在鲸骨里的回声。在灵界听全三声。","Free three voices in the ribs. Hear each one in Spirit."},
  {"从暖色的鱼环出发，落在灵界。逆向只会听见风。","Start at the amber fish and land in Spirit. The return line carries wind."},
  {"鲸骨下躺着一张裹药的纸，折痕处画了好大一颗牙。","A scrap of apothecary paper. An enormous tooth on the fold."},0x90dcec},
 {Puzzle::Reed,170,16,225,28,{"苇海浮市","Reedwater Market"},
  {"听三架风琴。把失散的船叫到一起。","Call the boats home with the three reed organs."},
  {"看屋顶的苇管。先吹最短，再吹最长，最后吹中间长度。","Look at the pipes. Sound the shortest, then the longest, then the middle length."},
  {"桅杆旁挂着她做的苇哨，绳子打了两个结。","Her whistle hangs from the mast. Two knots."},0xd1dc71},
 {Puzzle::Sundial,300,22,315,28,{"雾港双塔","The Fog Beacons"},
  {"找准两道光交叠的时机，让三座镜架留下光。","Catch the crossing beams in all three lenses."},
  {"挂在鱼环上。白针进入金色扇面时按 Q。错过可以再试。","Hook a fish. Press Q with the white hand in the golden arc. Missed it? Try again."},
  {"从海上看，两盏灯终于重成了一盏。","From the water the two lights become one."},0xffaf77},
 {Puzzle::Weight,263,42,283,28,{"绞索悬峡","The Hanging Rift"},
  {"按砝码上的箭头，平衡三只运人的吊篮。","Balance three passenger lifts. Follow the arrows on each weight."},
  {"轻的去灵界，重的回现世。空篮必须往上走。","Light goes to Spirit, heavy to Matter. The empty car must rise."},
  {"篷布背面绣了四个歪歪扭扭的字。「坐在中间」","Four crooked words stitched into the roof. SIT IN THE MIDDLE."},0xe6956d},
 {Puzzle::Trim,348,42,377,28,{"回音船巷","Hull Alley"},
  {"收紧两条索。清掉把渡船卡住的守链者。","Tighten both lines and clear the chain guards from the ferry."},
  {"红灯下有守链者。牵索换界时，绳子也能截住它们的弩箭。","The guards work under red lamps. A crossing line cuts through their bolts."},
  {"水巷最窄的那段墙上，有两排手印。","Two sets of palm prints at the narrowest turn."},0x7ac5ba},
 {Puzzle::Anneal,333,22,368,27,{"退火窑庭","Annealing Court"},
  {"让引船牌依次经过炉火、水槽和冷风。","Temper a pilot's badge in flame, water and air."},
  {"先在现世加热，再送进灵界的泉眼。最后回到现世吹干。","Heat in Matter. Quench in the Spirit spring. Cool in Matter."},
  {"火钳上留着两片焦黑的梨皮。","Two curls of burnt pear skin on the tongs."},0xff815d},
 {Puzzle::Canopy,430,25,440,25,{"风帆果园","Sailcloth Orchard"},
  {"唤醒棚顶的三株种苗，替它们引来一场雨。","Water the three saplings on the canvas roof."},
  {"三根索都牵过之后，在活根旁落回现世。","Pull all three lines. Return to Matter beside the living root."},
  {"最向阳的那一株已经开花了。","The sunniest of the three is already in bloom."},0xabc36e},
 {Puzzle::Helm,427,42,437,25,{"搁浅的航标城","City of Buoys"},
  {"翻出三面引航旗，放下拦河链。","Turn three pilot flags and lower the river chain."},
  {"照旗语行船。左岸，左岸，右岸。中间一根索要走反向。","Follow the signal. West, west, east. Take the centre line backwards."},
  {"一面用蓝线缝补过的旗，迎着海风展开了。","A flag darned in blue opens to the sea."},0x91bcff}
};
static_assert(std::size(rivers)==count);
// The ground profile is a sequence of sections, not a biome noise seed.
// First and last ledges have space for turning even without a double jump.
struct Plan {
    int width,level[9],x[3],rise[3],span[3],order[3];
};
constexpr Plan charts[]={
 {148,{30,30,32,28,37,36,31,31,31},{27,102,0},{8,12,0},{11,15,0},{0,1,2}},
 {171,{39,44,48,43,50,55,56,47,45},{27,74,129},{11,8,15},{10,-15,12},{1,0,2}},
 {184,{26,28,32,36,41,45,49,54,56},{23,82,131},{7,14,8},{13,9,15},{0,1,2}},
 {158,{55,58,50,42,43,35,37,45,45},{29,68,114},{11,15,7},{16,14,-12},{0,1,2}},
 {201,{41,52,54,55,54,58,50,40,39},{34,95,148},{13,18,13},{16,15,17},{0,1,2}},
 {191,{38,34,39,43,37,32,29,33,34},{40,94,147},{12,9,11},{-14,13,15},{2,0,1}},
 {175,{50,43,31,34,46,42,29,23,25},{23,74,132},{15,14,16},{12,9,-12},{0,1,2}},
 {168,{32,37,48,58,62,54,45,36,32},{34,69,117},{7,18,13},{12,-13,11},{0,1,2}},
 {151,{43,45,52,51,48,50,57,56,52},{33,107,0},{12,8,0},{11,9,0},{0,1,2}},
 {192,{42,49,44,34,38,31,29,41,48},{34,93,146},{13,10,14},{10,-12,14},{0,1,2}},
 {161,{32,30,20,26,36,33,25,23,23},{21,65,117},{10,13,11},{12,-15,9},{0,1,2}},
 {209,{41,45,39,33,45,53,44,36,32},{31,94,162},{10,12,12},{13,-16,14},{0,1,2}}
};
int notes(int k){return charts[k].x[2]?3:2;}
int needed(int k){return flag(notes(k))-1;}
bool lower(int k){return rivers[k].ty>32;}
int surfaceOf(int k,int x){
    const auto& plan=charts[k];
    x=std::clamp(x,8,plan.width-9);
    int range=plan.width-17;
    float f=float(x-8)*8/range;
    int part=std::min(7,int(f));f-=part;
    int base=int(std::lround(plan.level[part]+(plan.level[part+1]-plan.level[part])*f));
    float grain=1.15f*std::sin(x*.27f+k*2)+.8f*std::sin(x*.117f+k*.8f);
    return base+int(std::round(grain*std::clamp(std::min(x-11,plan.width-13-x)*.12f,0.f,1.f)));
}
int countBits(int v){int n=0;while(v){n++;v&=v-1;}return n;}
}
const Route& place(int k){return rivers[std::clamp(k,0,count-1)];}
int floorAt(int k,int x){return surfaceOf(k,x);}
int stations(int k){return notes(k);}
int width(int k){return charts[k].width;}
int number(int k,int a){
    auto& p=charts[k];
    for(int j=0;j<3;j++)if(p.order[j]==a)return j;
    return a;
}
bool buried(int k){return lower(k);}
namespace {
void post(Room& m,Sign type,int k,int x,int y){
    Object o;o.kind=ObjectKind::Towpath;o.targetRoom=int(type);o.id=k;
    o.x=float(col(x));o.y=float(row(y));m.objects.push_back(o);
}
bool openSocket(const Room& m,int x,int y){
    for(int v=y-3;v<y;v++){
        T t=m.at(x,v);
        if(t!=T::Air&&t!=T::Platform)return false;
    }
    return true;
}
Point socket(const Room& m,int x,int y){
    for(int j=0;j<=9;j++){
        if(openSocket(m,x,y-j))return {col(x),row(y-j)};
        if(j&&openSocket(m,x,y+j))return {col(x),row(y+j)};
    }
    return {};
}
void join(Room& m,int x,int y,int u,int v,int latch=-1){
    Point a=socket(m,x,y),b=socket(m,u,v);
    if(a.y&&b.y)m.spans.push_back({a,b,latch});
}
void put(Room& m,int x,int y,T tile){
    if(x>0&&x<m.w-1&&y>0&&y<m.h-1)m.tiles[y*m.w+x]=tile;
}
void ledge(Room& m,int x,int y,int span,T tile){
    // Broken bow / outcrop, with its own underside, rising at both ends.
    int mid=x+span/2;
    for(int u=x;u<x+span;u++){
        int wall=std::min(u-x,x+span-1-u);
        int lip=y+(span>5&&wall==0?1:0);
        int h=1+std::max(0,(span/2-std::abs(mid-u)+1)/2);
        for(int row=lip;row<lip+h;row++)if(m.at(u,row)==T::Air)put(m,u,row,tile);
    }
}
void spring(Room& m,int x,int span,int depth){
    // Fill from the bed up and close both banks. The inner slope is
    // deliberately shallow at either end so the first body can swim out.
    auto grade=[&](int u){
        int v=m.h-2;while(v>2&&m.at(u,v)==T::Stone)--v;
        return v+1;
    };
    int endX=x+span;
    int v=(grade(x)+grade(endX)+1)/2+1;
    if(v>m.h-8)return;
    // Continue the slope all the way down to both banks. Simply taking
    // the deeper end used to leave an eight-cell overhang above the water.
    for(int side:{-1,1})for(int j=0;j<=9;j++){
        int u=(side<0?x:endX)+side*j;
        int prior=grade(u);
        int top=std::clamp(prior,v-1-j,v-1+j);
        if(top==prior)break;
        for(int y=prior;y<top;y++)put(m,u,y,T::Air);
        for(int y=top;y<prior;y++)put(m,u,y,T::Stone);
    }
    for(int a=1;a<span;a++){
        int u=x+a;
        int end=v+std::min({depth,1+(std::min(a,span-a)-1)/2});
        for(int y=grade(u);y<v;y++)put(m,u,y,T::Air);
        for(int y=v;y<end;y++)put(m,u,y,T::Water);
        for(int y=end;y<m.h-1;y++)put(m,u,y,T::Stone);
    }
}
void terrainAt(Room& m,int k){
    const auto& c=charts[k];
    m.id=room;m.w=c.width;m.h=80;
    constexpr int biomes[]={0,8,1,6,2,4,3,11,2,9,6,12};
    m.biome=biomes[k];
    m.name=place(k).name.en;m.subtitle=place(k).goal.en;
    m.tiles.assign(m.w*m.h,T::Air);
    for(int x=0;x<m.w;x++){
        int surface=surfaceOf(k,x);
        int edge=std::min(x,m.w-1-x);
        int wall=edge<=1?m.h:edge<5?4*(5-edge):0;
        for(int v=surface-wall;v<m.h;v++)if(v>=0)m.tiles[v*m.w+x]=T::Stone;
        if(lower(k)){
            // Capillaries, buttresses and natural chutes over the old routes.
            float wave=3.f*std::sin(x*.137f+k)+5.f*std::cos(x*.056f-k);
            int ceiling=std::max(1,surface-(k==4?37:31)+int(wave));
            if((k==7&&x>58&&x<101)||(k==1&&x>86&&x<98))ceiling=1;
            for(int i=0;i<notes(k);i++){
                int u=c.x[i],dest=u+c.span[i];
                if(std::abs(x-dest)<11||std::abs(x-u)<8)ceiling=std::min(ceiling,surfaceOf(k,u)-c.rise[i]-9);
            }
            for(int v=0;v<std::max(1,ceiling);v++)m.tiles[v*m.w+x]=T::Stone;
        }
    }
    // Different routes have different water tables. Never use the raised
    // ledges to enclose water: they may vanish in the other world.
    switch(k){
    case 0:spring(m,59,18,4);break;
    case 1:spring(m,42,15,5);spring(m,105,14,4);break;
    case 2:spring(m,35,12,4);spring(m,89,13,3);spring(m,147,14,5);break;
    case 3:spring(m,86,7,3);break;
    case 4:spring(m,48,20,5);spring(m,111,19,6);break;
    case 5:spring(m,16,16,5);spring(m,52,24,5);spring(m,105,19,5);spring(m,158,16,4);break;
    case 6:spring(m,85,22,4);break;
    case 7:spring(m,78,13,4);break;
    case 8:spring(m,41,24,4);spring(m,117,15,5);break;
    case 9:spring(m,78,12,3);break;
    case 10:spring(m,72,13,3);break;
    case 11:spring(m,43,19,5);spring(m,113,25,6);spring(m,171,14,4);break;
    }
    post(m,Sign::Back,k,7,c.level[0]);
    post(m,Sign::Plaque,k,12,surfaceOf(k,12));
    post(m,Sign::Exit,k,m.w-9,c.level[8]);
    // Landing cradles carry the full body even after a swift change of
    // direction. Their ledges occupy opposite layers of the same ruin.
    for(int j=0;j<notes(k);j++){
        int x=c.x[j],deck=surfaceOf(k,x);
        int u=x+c.span[j],loft=std::min(deck-c.rise[j],surfaceOf(k,u)-6);
        int other=u+(c.span[j]>0||(k==7&&j==1)?6:-6);
        // Keep the lower passage open in both realms, including the extra
        // headroom a swimming Vessel needs when leaving the end of a pool.
        int edge=loft+4;
        for(int a=std::min(u,other)-4;a<=std::max(u,other)+4;a++){
            int top=m.h-2;
            while(top>1&&(m.at(a,top)==T::Stone||m.at(a,top)==T::Water))--top;
            edge=std::min(edge,top-6);
        }
        loft=std::min(loft,edge-2);
        int low=deck-5;
        ledge(m,u-4,loft,9,T::Spirit);
        ledge(m,other-3,edge,7,T::Material);
        if(j==0)post(m,Sign::Summit,k,u,loft);
        join(m,x,low,u,loft,j);
    }
    // A free switching line or a ladder of broken rib ends lets a novice
    // regain the high approach even if the hook was released too soon.
    for(int j=0;j<notes(k);j++){
        int x=c.x[j],u=x+c.span[j],d=u>x?1:-1;
        auto a=m.spans[j];
        int y1=a.b.y/16;
        int base=surfaceOf(k,u);
        if(base-y1>10)join(m,u+3*d,base-6,u+2*d,y1-4);
        if(base-y1>14)ledge(m,u+d*5-2,y1+7,5,T::Spirit);
        // Planks are secured to the housing behind them (not floating).
        int y=surfaceOf(k,x)-3;
        for(int j0=0;j0<3;j0++)if(m.at(x-5-j0,y)==T::Air)put(m,x-5-j0,y,T::Platform);
    }
    // Optional loft, independently accessible from the west side.
    int safe=(c.x[0]+c.x[1])/2;
    while(safe<m.w-20&&(!openSocket(m,safe,surfaceOf(k,safe))||m.at(safe,surfaceOf(k,safe))!=T::Stone||
          m.at(safe,surfaceOf(k,safe)-1)==T::Stone||
          m.at(safe-1,surfaceOf(k,safe))!=T::Stone))++safe;
    post(m,Sign::Mooring,k,safe,surfaceOf(k,safe));
    // The lower path remains continuous. Crossings bridge the deepest water.
    for(int x=11;x<m.w-16;x++){
        int firstWater=-1;
        for(int y=13;y<m.h-5;y++)if(m.at(x,y)==T::Water){firstWater=y;break;}
        if(firstWater<0||m.at(x-1,firstWater)==T::Water)continue;
        int end=x+1;while(m.at(end,firstWater)==T::Water)end++;
        if(end-x<11)continue;
        int mid=(x+end)/2;
        for(int u=mid-2;u<=mid+2;u++)if(m.at(u,firstWater-1)==T::Air)put(m,u,firstWater-1,T::Platform);
    }
    if(k==7)join(m,64,43,84,30);
    if(k==4)join(m,64,49,83,34);
    if(k==6)join(m,96,38,111,27);
    if(k==11)join(m,54,41,76,20);
    // No random draws during layout, ever. The same sortie and seed address
    // the same creatures, mineral cells and harvested growth after reload.
    constexpr int sceneKinds[][4]={{0,1,2,7},{3,7,1,2},{4,5,0,2},{7,4,8,2},
        {3,8,7,1},{1,2,6,3},{5,7,0,4},{4,2,1,6},{4,5,2,3},{1,6,5,7},{8,2,3,7},{6,0,7,8}};
    int population=k==8?10:5+(k%4);
    for(int j=0;j<population;j++){
        int a=19+(m.w-38)*(2*j+1)/(2*population);
        int kind=sceneKinds[k][j%4],py=surfaceOf(k,a);
        bool wing=kind==2||kind==7;
        if(wing)py-=5;
        else{
            while(a<m.w-10&&(m.at(a,py)!=T::Stone||!openSocket(m,a,py)||
                    (kind==3&&(!openSocket(m,a-1,py)||!openSocket(m,a+1,py))))){
                ++a;py=surfaceOf(k,a);
            }
        }
        if(wing){
            int nominal=py;
            for(int n=0;n<28;n++){
                int y=nominal+(n%2?1:-1)*((n+1)/2);
                if(openSocket(m,a,y)&&openSocket(m,a-1,y)&&openSocket(m,a+1,y)&&
                   openSocket(m,a-1,y+1)&&openSocket(m,a+1,y+1)&&openSocket(m,a,y+1)){py=y;break;}
            }
        }
        m.spawns.push_back({float(col(a)),float(row(py)),kind,first+j});
    }
}
}
void entrances(Room& m){
    for(int k=0;k<count;k++){
        auto& r=rivers[k];
        post(m,Sign::Entrance,k,r.tx,r.ty);
    }
    // Pairs are wholly inside a gate interval, including those below ground.
    // No cast can skip a mandatory guardian by crossing the middle of a wall.
    join(m,14,23,26,16);join(m,34,17,44,21);join(m,48,20,62,16);
    join(m,15,39,31,36);join(m,44,37,53,33);
    join(m,89,24,103,16);join(m,116,21,128,23);join(m,133,23,145,17);
    join(m,94,36,112,34);join(m,117,39,134,34);
    join(m,168,23,181,17);join(m,192,16,207,19);join(m,212,24,223,16);
    join(m,177,37,186,34);join(m,205,38,219,35);
    join(m,249,23,261,16);join(m,272,21,283,14);join(m,286,23,302,17);
    join(m,254,37,266,33);join(m,277,38,288,35);
    join(m,327,24,341,19);join(m,352,17,366,23);join(m,373,21,385,18);
    join(m,336,38,348,34);join(m,360,35,370,34);
    join(m,410,24,422,18);join(m,427,19,438,15);join(m,449,23,464,18);
    join(m,417,37,426,34);join(m,428,38,439,33);
    join(m,490,23,504,19);join(m,514,15,524,21);
}
