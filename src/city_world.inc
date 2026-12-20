// One unbroken route through ten neighbourhoods. A case is streamed in at a
// time; combat RNG, display language, saves and menu openings cannot move it.
namespace city {
namespace {
constexpr int coast=26;
using T=Trial;
using K=Task;
unsigned layoutKey(unsigned n){
    n^=n>>16;n*=0x7feb352du;n^=n>>15;n*=0x846ca68bu;return n^(n>>16);
}
struct Builder {
    Game& game;
    Room map;
    int number,chapter,leaf;
    unsigned seed;
    std::vector<int> floor;
    std::vector<int> ceiling;
    using S=Structure;
    Builder(Game& g):game(g),number(g.save.city.current),chapter(number/casesPerDistrict),
        leaf(number%casesPerDistrict),seed(layoutKey(g.save.seed+7919u*(number+1))){
        map.id=roomIndex;map.playable=true;map.h=110;
        map.name=district(chapter).name.get(g.language);
        map.subtitle=episode(number).name.get(g.language);
        map.biome=district(chapter).biome;
    }
    int sample(int id,int n)const{return int(layoutKey(seed+unsigned(id)*3343u)%unsigned(n));}
    Site& site(int i){return game.route.sites[i];}
    unsigned roll(const Site& s,int id)const{return layoutKey(s.seed+373u*unsigned(id));}

    void zones(){
        // The penultimate objective links back to this district's profession.
        // The final case in each district ends with its own named custodian.
        constexpr Trial signature[districtCount]={T::Bells,T::Cistern,T::Orchard,T::Loom,T::Patrol,T::Firebreak,
            T::Spire,T::Crypt,T::Hunt,T::Mirror,T::Tithe,T::Witness};
        constexpr Trial first[10]={T::Refuge,T::Spire,T::Bells,T::Cistern,T::Ambush,
            T::Loom,T::Orchard,T::Hunt,T::Mirror,T::Witness};
        std::array<T,18> bag{};
        for(int j=0;j<18;j++)bag[j]=T(j);
        for(int j=17;j>=1;j--)std::swap(bag[j],bag[sample(991+j,j+1)]);
        auto draw=[&](int index,int pick){
            int j=index;
            while(j<18&&int(bag[j])!=pick)j++;
            if(j<18)std::swap(bag[j],bag[index]);
        };
        draw(0,int(leaf%3==0?T::Refuge:signature[(chapter+leaf)%districtCount]));
        draw(2,int(signature[chapter]));
        draw(4,int((leaf+chapter)%2?T::Loom:T::Mirror));
        draw(7,int(leaf%2?T::Hunt:T::Patrol));
        const bool modern=number>=game.save.city.oldStreets;
        if(modern&&number){
            // Each family, captain and claimant has one story in this ward.
            // Draw substitutes from the unused tail, without duplicates.
            auto named=[](T k){return k==T::Refuge||k==T::Pact||k==T::Relay||k==T::Witness;};
            int tail=siteCount;
            for(int i=0;i<siteCount;i++)if(named(bag[i])){
                while(tail<int(bag.size())&&named(bag[tail]))++tail;
                std::swap(bag[i],bag.at(tail++));
            }
            if(leaf==0)bag[0]=T::Refuge;
            if(leaf==reliefCase)bag[reliefStop]=T::Pact;
            if(leaf==mailCase)bag[mailStop]=T::Relay;
            if(leaf==witnessCase(chapter))bag[witnessStop(chapter)]=T::Witness;
        }
        int start=0;
        for(int i=0;i<siteCount;i++){
            auto& s=site(i);
            s=Site{};
            s.trial=number==0?first[i]:bag[i];
            if(i==siteCount-1&&leaf==casesPerDistrict-1)s.trial=T::Tribunal;
            s.seed=layoutKey(seed+unsigned(i)*41u);
            int span=151+sample(i+400,66);
            if(s.trial==T::Pact||s.trial==T::Tithe||s.trial==T::Mirror)span-=25;
            if(s.trial==T::Tribunal)span=126;
            if(number==0&&i<2)span-=19;
            s.left=start;s.right=start+span-1;start+=span;
        }
        map.w=start;map.tiles.assign(map.w*map.h,TileKind::Air);
        floor.resize(map.w);ceiling.resize(map.w);
    }

    // Interpolated geological profile. The steepest natural grade is 1:1.
    // Rock below a reservoir, foundations and switch landings are flattened
    // locally. The remaining slopes and upper tunnels meet without walls.
    void landscape(){
        int last=0,grade=coast;
        auto knot=[&](int x,int h){
            if(x<=last)return;
            int d=x-last;
            h=std::clamp(h,std::max(15,grade-d),std::min(73,grade+d));
            for(int k=0;k<=d;k++){
                double f=double(k)/d;
                double eased=f*f*(3.-2.*f);
                if(std::abs(grade-h)>d*2/3)eased=f;
                floor[last+k]=int(.5+grade+(h-grade)*eased);
            }
            last=x;grade=h;
        };
        constexpr int baseDepth[]={24,37,24,48,29,55,21,57,31,50,28,36};
        for(int j=0;j<siteCount;j++){
            auto& s=site(j);
            int level=baseDepth[chapter]+int(roll(s,47)%19)-9;
            if(s.trial==T::Crypt)level=65;
            if(s.trial==T::Spire||s.trial==T::Orchard)level=24;
            if(s.trial==T::Cistern)level=chapter==1?52:30;
            if(s.trial==T::Tribunal)level=chapter%3?28:54;
            if(number==0&&j==0)level=24;
            knot(s.left+10,grade);
            int i=0;
            for(int a=s.left+24;a<s.right-10;){
                int delta=std::clamp(level-grade,-13,13);
                int drift=int(roll(s,i*7+21)%19)-9;
                int lift=delta+drift;
                if(s.trial==T::Spire&&a>s.left+42)lift=int(roll(s,i+23)%13)-6;
                knot(a,grade+lift);
                a+=11+int(roll(s,i+92)%15);++i;
            }
            knot(s.right-11,grade);
            knot(s.right,grade);
        }
        auto flatten=[&](int mid,int radius,int height){
            int l=std::max(1,mid-radius),h=std::min(map.w-2,mid+radius);
            for(int j=l;j<=h;j++)floor[j]=height;
            // Ease out to the previous silhouette. This leaves the road
            // runnable without relying on an inherited movement form.
            for(int d:{-1,1}){
                int a=d==1?h:l;
                for(int x=a+d;x>=0&&x<map.w;x+=d){
                    int f=floor[x-d];
                    if(std::abs(floor[x]-f)<=1)break;
                    floor[x]=std::clamp(floor[x],f-1,f+1);
                }
            }
        };
        for(int j=0;j<siteCount;j++){
            Site& s=site(j);
            int width=s.right-s.left+1;
            int center=s.left+width/2;
            flatten(s.left+9,8,floor[s.left+9]);
            flatten(s.right-9,7,floor[s.right-9]);
            int level=floor[center];
            if(s.trial==T::Tribunal)level=std::clamp(level,22,66);
            if(s.trial==T::Spire)level=std::max(24,level);
            if(s.trial==T::Cistern)level=std::min(65,level);
            flatten(center,s.trial==T::Tribunal?34:s.trial==T::Cistern?24:14,level);
            if(s.trial!=T::Tribunal){
                flatten(s.left+width/4,9,floor[s.left+width/4]);
                flatten(s.left+width*3/4,11,floor[s.left+width*3/4]);
            }
        }
        // Equal-height perches stay two blocks wide. Smooth one-cell peaks
        // which could otherwise snag a player sprinting through fog.
        for(int j=1;j<map.w-1;j++){
            if(floor[j-1]==floor[j+1])floor[j]=floor[j-1];
            floor[j]=std::clamp(floor[j],floor[j-1]-1,floor[j-1]+1);
        }
        // Pin the actual masonry and shaft mouths as level intervals before
        // carving a single tile. Preserve organic knots between these anchors.
        int lastPlate=-1;
        auto pin=[&](int first,int end,int value){
            first=std::max(0,first);end=std::min(map.w-1,end);
            if(first<=lastPlate)first=lastPlate+1;
            if(first>end)return;
            if(lastPlate>=0){
                int length=first-lastPlate;
                value=std::clamp(value,floor[lastPlate]-length,floor[lastPlate]+length);
                for(int x=lastPlate+1;x<first;x++){
                    int gap=first-x;
                    int low=std::max(value-gap,floor[x-1]-1);
                    int high=std::min(value+gap,floor[x-1]+1);
                    floor[x]=std::clamp(floor[x],low,high);
                }
            }
            std::fill(floor.begin()+first,floor.begin()+end+1,value);
            lastPlate=end;
        };
        for(int i=0;i<siteCount;i++){
            const auto& s=site(i);
            int span=s.right-s.left+1,a=s.left+span/4,b=s.left+span/2,c=s.left+span*3/4;
            pin(s.left,s.left+20,floor[s.left+7]);
            if(s.trial==T::Tribunal)pin(b-35,b+35,std::clamp(floor[b],22,66));
            else{
                pin(a-10,a+10,floor[a]);
                int w=s.trial==T::Cistern?23:13;
                pin(b-w,b+w,floor[b]);
                pin(c-10,c+10,floor[c]);
            }
            pin(s.right-19,s.right,floor[s.right-9]);
        }
        for(int i=0;i<siteCount;i++){
            const auto& s=site(i);
            if(s.trial==T::Tribunal)terrace(s.left+(s.right-s.left+1)/2);
        }
        for(int x=0;x<map.w;x++){
            int y=floor[x];
            block(map,x,y,1,map.h-y);
            float arc=std::sin(.083f*x+.4f*number)*2.6f+2*std::cos(.139f*x);
            int depth=std::max(0,y-30);
            int roof=std::min(y-19,depth*2-4+int(arc));
            if(depth<2||roof<=0)roof=0;
            ceiling[x]=roof;
            if(roof>0)block(map,x,0,1,roof);
        }
        block(map,0,0,1,map.h);block(map,map.w-1,0,1,map.h);
    }

    int y(int x)const{return floor.at(x);}
    int pixel(int x)const{return x*Tile+8;}
    float feet(int x)const{
        return footHeight(map,{float(pixel(x)-6),0,12,0},x,y(x));
    }
    void point(Site& s,K type,int x,int ground,int realm=0,int order=0,int payload=0){
        float v=float(ground*Tile);
        if(ground==y(x))v=feet(x);
        if(!realm&&veil::person(type))realm=1;
        s.tasks.push_back({type,float(pixel(x)),v,realm,order,payload});
    }
    void mark(Site& s,K type,int x,int realm=0,int order=0,int payload=0){point(s,type,x,y(x),realm,order,payload);}
    void building(int x,int width,int levels,S style){
        int l=x-width/2,base=y(x);
        levels=std::max(1,std::min(levels,(base-2)/6));
        for(int a=l-2;a<=l+width+1;a++){
            if(ceiling[a]>base-6*levels-6){
                int top=std::max(0,base-6*levels-6);
                block(map,a,top,1,ceiling[a]-top,TileKind::Air);
                ceiling[a]=top;
            }
        }
        house(map,style,l,base,width,levels);
    }
    S material(const Site& s,int i)const{
        constexpr S kits[12][4]={
            {S::Inn,S::Cottage,S::Belfry,S::Gallery},
            {S::Library,S::Gallery,S::Crypt,S::Barracks},
            {S::Conservatory,S::Cottage,S::Inn,S::Gallery},
            {S::Library,S::Observatory,S::Crypt,S::Inn},
            {S::Fortress,S::Barracks,S::Gallery,S::Belfry},
            {S::Foundry,S::Gallery,S::Inn,S::Barracks},
            {S::Observatory,S::Cathedral,S::Library,S::Belfry},
            {S::Crypt,S::Cathedral,S::Belfry,S::Gallery},
            {S::Cottage,S::Barracks,S::Conservatory,S::Gallery},
            {S::Observatory,S::Library,S::Conservatory,S::Cathedral},
            {S::Inn,S::Foundry,S::Gallery,S::Fortress},
            {S::Cathedral,S::Belfry,S::Fortress,S::Library}
        };
        return kits[chapter][roll(s,i+577)%4];
    }
    void sluice(Site& s,int mid,int index){
        // Four-block basin with inset walking steps on the two banks. Never
        // allow a switch or a veil to provide the only support for water.
        int w=11+int(roll(s,79)%6);
        s.valveLeft=mid-w;s.valveRight=mid+w;s.water=y(mid);
        s.bed=y(mid)+4;
        block(map,s.valveLeft+1,s.water,w*2-1,4,TileKind::Air);
        for(int d:{-1,1}){
            block(map,mid+d*(w-2)-1,s.water+2,3,2);
            block(map,mid+d*(w-3),s.water+3,1,1);
        }
        if((roll(s,711)&1)==0){
            for(int a=-1;a<=1;a++)block(map,mid+a,s.water+3,1,1);
        }
        bool drained=(game.save.city.page().sites[index].flags&5)==1;
        fillBasin(map,{s.valveLeft,s.valveRight,s.water,s.bed},drained?s.bed:s.water);
        // A stone bridge floats above the sluices on four visible arches.
        house(map,S::Aqueduct,s.valveLeft,y(mid),w*2+1,1);
        mark(s,K::Valve,s.valveLeft-2,1);
        point(s,K::Echo,mid-4,s.bed,2,1);
        mark(s,K::Valve,s.valveRight+2,1,2);
    }
    void upstairs(Site& s,int middle,int n,bool hidden){
        int levels=std::clamp(n,1,(y(middle)-2)/6);
        S style=s.trial==T::Spire?S::Belfry:s.trial==T::Mirror?S::Observatory:
            s.trial==T::Loom?S::Library:s.trial==T::Crypt?S::Crypt:material(s,14);
        int width=s.trial==T::Spire?10:12+int(roll(s,14)%5);
        building(middle,width,levels,style);
        if(hidden){
            s.vaultX=pixel(middle-2);s.vaultY=(y(middle)-levels*6)*Tile;
        }
    }
    void phase(Site& s,int x,int number){
        int width=5+int(roll(s,number)%5);
        int h=*std::min_element(floor.begin()+x-width/2-1,floor.begin()+x+width/2+5);
        auto empty=[&](int a,int y,int w){
            for(int i=a;i<a+w;i++)if(map.at(i,y)!=TileKind::Air)return false;
            return true;
        };
        if(h<12)return;
        TileKind k=roll(s,number+1)%2?TileKind::Spirit:TileKind::Material;
        if(!empty(x-width/2,h-4,width))return;
        shelf(map,x-width/2,h-4,width,k);
        if(roll(s,number+2)%2==0&&empty(x-width/2+3,h-7,width-1)){
            shelf(map,x-width/2+3,h-7,width-1,k==TileKind::Spirit?TileKind::Material:TileKind::Spirit);
        }
    }
    void crypt(Site& s,int a,int b,int c){
        // A roofed, walk-through crypt with a clue in the spirit layer.
        building(b,18,1,S::Crypt);
        int f=y(b);
        block(map,b-3,f-4,1,4,TileKind::Material);
        block(map,b+3,f-4,1,4,TileKind::Material);
        shelf(map,b-3,f-5,7,TileKind::Material);
        mark(s,K::Grave,a,1);mark(s,K::Grave,b,2);mark(s,K::Grave,c,1);
    }
#include "city_caverns.inc"
#include "courts.inc"
    void scene(int index){
        auto& s=site(index);
        int span=s.right-s.left+1;
        int a=s.left+span/4,b=s.left+span/2,c=s.left+span*3/4;
        const int dusk=1+int(roll(s,2)%2),dawn=3-dusk;
        int device=int((number+index+roll(s,94)%5)%int(Machine::Count));
        s.campX=pixel(s.left+7);s.campY=y(s.left+7)*Tile;
        object(map,ObjectKind::Waystone,float(s.campX),float(s.campY),index,"WAYSIDE EMBER");
        if(index==0||index==4||index==9){
            object(map,ObjectKind::Witness,float(pixel(s.left+11)),feet(s.left+11),index,"WITNESS");
        }
        if(s.trial!=T::Tribunal){
            // A roof or a cellar holds a discretionary inheritance in each site.
            int home=roll(s,3)%2?c:a;
            bool upper=s.trial==T::Spire||s.trial==T::Bells;
            int levels=std::min((y(home)-2)/6,upper?2:1+int(roll(s,11)%2));
            S style=material(s,0);
            if(s.trial==T::Orchard)style=S::Conservatory;
            if(s.trial==T::Bells)style=S::Belfry;
            if(s.trial==T::Refuge)style=S::Cottage;
            building(home,10+int(roll(s,5)%5),levels,style);
            s.vaultX=pixel(home+3);s.vaultY=(y(home)-levels*6)*Tile;
            if(roll(s,27)%3==0)building(home==a?c:a,11,1,material(s,17));
            if(index%2==0&&s.trial!=T::Crypt)phase(s,home==a?c:a,index+62);
        }else{
            palace(s,b);
        }
        switch(s.trial){
        case T::Refuge:
            upstairs(s,b,2,false);
            mark(s,K::Guest,a);point(s,K::Guest,b-3,y(b)-6,2);mark(s,K::Guest,c);
            break;
        case T::Bells:{
            building(b,10,2,S::Belfry);
            int first=roll(s,39)%2?dusk:dawn;
            mark(s,K::Gong,a,first,0,0);
            point(s,K::Gong,b-1,y(b)-6,3-first,1,1);
            mark(s,K::Gong,c,first,2,2);
            break;}
        case T::Cistern:sluice(s,b,index);break;
        case T::Loom:
            upstairs(s,b,2,false);
            mark(s,K::Shard,a,dusk);point(s,K::Console,b,y(b)-6,dawn,1,device);
            mark(s,K::Lantern,c,0,2);
            break;
        case T::Patrol:
            building(b,20,2,S::Barracks);mark(s,K::Survey,a);mark(s,K::Survey,c);
            s.targetFoes=0b00011110;
            break;
        case T::Spire:{
            int lv=std::min(3,(y(b)-2)/6);
            building(b,13,lv,S::Fortress);
            mark(s,K::Beacon,a,1);point(s,K::Beacon,b-4,y(b)-6*lv,2,1);
            mark(s,K::Beacon,c,1,2);break;}
        case T::Relay:
            building(b,19,1,S::Gallery);
            mark(s,K::Courier,a,1);
            if(number>=game.save.city.oldStreets){
                mark(s,K::Echo,b,1,1);mark(s,K::Guest,c,2,2);
            }else{
                mark(s,K::Echo,b,dusk,1);mark(s,K::Guest,c,dawn,2);
            }
            break;
        case T::Ambush:
            building(b,16,1,S::Inn);
            mark(s,K::Heart,b);s.targetFoes=0b00111100;
            break;
        case T::Witness:
            upstairs(s,b,2,false);
            mark(s,K::Evidence,a,1);mark(s,K::Evidence,b,2);mark(s,K::Bellkeeper,c,0,2);
            break;
        case T::Pylon:
            building(b,14,2,S::Observatory);
            mark(s,K::Sigil,a,2);point(s,K::Console,b-2,y(b)-6,1,1,int(Machine::Dial));mark(s,K::Sigil,c,2,2);
            break;
        case T::Mirror:
            upstairs(s,b,1,false);
            point(s,K::Console,b,y(b)-6,0,0,int(roll(s,23)%2?Machine::Lens:Machine::Loom));
            phase(s,b-18,351);break;
        case T::Orchard:
            building(b,19,2,S::Conservatory);
            mark(s,K::Shard,a,2);mark(s,K::Shard,b+3,1);mark(s,K::Heart,c,0,2);
            break;
        case T::Crypt:crypt(s,a,b,c);break;
        case T::Hunt:
            building(b,16,2,S::Cottage);
            mark(s,K::Hunter,a,dusk);mark(s,K::Hunter,c,dawn);s.targetFoes=0b00001000;break;
        case T::Shrine:
            building(b,20,2,S::Cathedral);
            point(s,K::Console,b+4,y(b)-6,0,0,int(Machine::Runes));mark(s,K::Seal,c,dawn,1);break;
        case T::Pact:
            building(b,18,2,S::Fortress);
            mark(s,K::Captain,b);break;
        case T::Firebreak:
            building(b,19,2,S::Foundry);
            mark(s,K::Brazier,a,1);mark(s,K::Brazier,b,2,1);mark(s,K::Valve,c,1,2);
            for(int i:{a,b,c}){
                for(int j=3;j<=6;j++)if(map.at(i+j,y(i)-1)==TileKind::Air)block(map,i+j,y(i)-1,1,1,TileKind::Oil);
            }
            break;
        case T::Tithe:
            building(b,14,1,S::Library);
            mark(s,K::Evidence,a,0);mark(s,K::Console,b,1,1,int(Machine::Tide));mark(s,K::Guest,c,2,2);break;
        case T::Tribunal:
            mark(s,K::Seal,b,number==caseCount-1?1:0);s.targetFoes=1;break;
        default:break;
        }
        gallery(index,a,b,c);
        for(size_t i=0;i<s.tasks.size();i++){
            auto& p=s.tasks[i];
            object(map,ObjectKind::CaseTask,p.x,p.y,index*16+int(i),"MEMORY TRACE");
        }
        object(map,ObjectKind::CaseVault,float(s.vaultX),float(s.vaultY),index,"HIDDEN BEQUEST");
    }
    void inhabitants(int index){
        auto& s=site(index);
        int total=s.trial==T::Tribunal?1:s.trial==T::Ambush?7:s.trial==T::Hunt?6:5+int(roll(s,34)%2);
        for(int k=0;k<total;k++){
            int sub=firstEnemy+index*foesPerSite+k;
            int span=s.right-s.left+1;
            int x=s.left+(k+1)*span/(total+1);
            int kind=int(roll(s,140+k)%9);
            bool objective=s.targetFoes&(1<<k);
            if(s.trial!=T::Tribunal){
                x+=int(roll(s,440+k)%15)-7;
                if(s.trial==T::Hunt&&k==3)kind=4;
                if(s.trial==T::Ambush&&k>=2&&k<=5)x=(s.right+s.left)/2+(k-4)*9;
                if(objective&&kind==7)kind=3;
                if(s.trial==T::Cistern&&x>=s.valveLeft&&x<=s.valveRight)x=s.valveRight+6;
                if(s.trial==T::Crypt&&std::abs(x-(s.left+span/2))<=4)x=s.left+span/2+10;
                if(kind==2||kind==7){
                    // Find a tall pocket clear of gate masonry for winged foes.
                    if(objective)kind=6;
                    else if(map.at(x,y(x)-4)!=TileKind::Air)kind=0;
                }
            }else{
                x+=4;kind=13+chapter;
            }
            // Ground a creature on its uphill foot. Never spawn a large guard
            // with his shoulder inside a slope or a solid realm door.
            int start=x;
            int radius=kind>=10?17:kind==3?11:kind==2?9:7;
            float height=0;
            for(int trial=0;trial<39;trial++){
                x=std::clamp(start+(trial%2?1:-1)*((trial+1)/2),s.left+3,s.right-3);
                int col=y(x);
                if(map.at(x,col)!=TileKind::Stone)continue;
                height=footHeight(map,{float(pixel(x)-radius),0,float(2*radius),0},x,col);
                if(kind==2||kind==7)height-=58;
                bool clear=true;
                int offset=(radius+7)/16;
                for(int j=x-offset;j<=x+offset;j++){
                    for(int row=int(height-((kind>=10)?42:30))/16;row<=int(height-.1f)/16;row++){
                        auto t=map.at(j,row);
                        if(t!=TileKind::Air&&t!=TileKind::Platform&&t!=TileKind::Oil&&
                            (j!=x||height>col*16+16||row!=col||t!=TileKind::Stone))clear=false;
                    }
                }
                if(clear)break;
            }
            enemy(map,float(pixel(x)),height,kind,sub);
        }
    }
#include "city_evidence.inc"
    void finish(){
        zones();landscape();
        for(int i=0;i<siteCount;i++){
            scene(i);inhabitants(i);
        }
        // The approach to each ember is on a surveyed, level stretch.
        // Place reunions down the road, not back at the original refuge.
        // They are derived from the old SiteLog, including on revisits.
        for(int i=0;i<siteCount;i++){
            auto k=site(i).trial;
            if(k!=T::Refuge&&k!=T::Witness&&k!=T::Pact&&
               !(k==T::Relay&&number>=game.save.city.oldStreets))continue;
            int x=i+1<siteCount?site(i+1).left+2:map.w-15;
            object(map,ObjectKind::Neighbours,float(pixel(x)),feet(x),i,"FIRESIDE");
        }
        hiddenStories();
        if(number>=115){
            int x=site(0).left+3;
            object(map,ObjectKind::Marshal,float(pixel(x)),feet(x),0,"MARSHAL HARLAN");
        }
        object(map,ObjectKind::CaseExit,float(pixel(map.w-9)),feet(map.w-9),number,"WITNESS BELL");
        for(auto& o:map.objects)if(o.kind==ObjectKind::Witness||o.kind==ObjectKind::Waystone){
            o.y=feet(int(o.x)/16);
            if(o.kind==ObjectKind::Waystone)site(o.id).campY=int(o.y);
        }
        if(game.rooms.size()==roomIndex)game.rooms.emplace_back();
        game.rooms[roomIndex]=std::move(map);
    }
};
} // namespace

void buildDistrict(Game& g){Builder(g).finish();}
void addCityEntrances(Room& r){
    // The amber guest-book sits between the first kiln and the old watchman.
    for(int i:{0,1,2,3,4,5,6}){
        int x=i==0?201:i==1?103:i==2?88:i==3?202:i==4?90:i==5?241:208;
        object(r,ObjectKind::CityDoor,float(i*1280+x),448,i,"DOWNBELL PASSAGE");
    }
    object(r,ObjectKind::Waterwheel,2560+864,448,0,"ARCHIVE SLUICE");
}
} // namespace city
