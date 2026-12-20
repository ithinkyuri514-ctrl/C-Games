namespace {
constexpr Petition captains[]={
#include "captains.inc"
};
constexpr Petition claimants[]={
#include "claimants.inc"
};
static_assert(std::size(captains)==districtCount&&std::size(claimants)==districtCount);
struct Shelter {
    Words west,first,shade,echo,east,last,today,then;
};
constexpr Shelter families[]={
#include "refuges.inc"
};
static_assert(std::size(families)==districtCount);
const Shelter& household(const Game&g){
    // The opening shelter belongs to the district. In later cases,
    // displaced households have come in from the neighbouring streets.
    int page=g.save.city.current;
    return families[(page/casesPerDistrict+page%casesPerDistrict)%districtCount];
}
std::string spoken(const Game&g,Words text){return text.get(g.language);}
}
const Petition& meeting(const Game&g,int i){
    int ch=g.save.city.current/casesPerDistrict;
    return (g.route.sites[i].trial==Trial::Pact?captains:claimants)[ch];
}
std::string resident(const Game&g,int i,int k){
    if(g.route.sites[i].trial==Trial::Relay){
        auto& a=dispatch(g.save.city.current/casesPerDistrict);
        return spoken(g,k==0?a.sender:a.recipient);
    }
    if(g.route.sites[i].trial==Trial::Refuge){
        auto& a=household(g);
        return spoken(g,k==0?a.west:k==1?a.shade:a.east);
    }
    return spoken(g,meeting(g,i).name);
}
std::string bedside(const Game&g,int i,int k){
    auto& a=household(g);
    return resident(g,i,k)+"   "+spoken(g,k==0?a.first:k==1?a.echo:a.last);
}
std::string firesideName(const Game&g,int i){
    if(g.route.sites[i].trial==Trial::Relay)
        return resident(g,i,g.spirit?2:0)+tr(g," · 回信"," / Reply");
    if(g.route.sites[i].trial==Trial::Refuge)
        return g.spirit?resident(g,i,1):resident(g,i,0)+tr(g,"和"," & ")+resident(g,i,2);
    if(g.spirit)return g.route.sites[i].trial==Trial::Pact?
        tr(g,"关卡下的旧痕","Under the checkpoint"):tr(g,"证物的背面","Reverse of the exhibit");
    return resident(g,i,0);
}
std::string fireside(const Game&g,int i){
    if(g.route.sites[i].trial==Trial::Refuge){
        auto& a=household(g);return spoken(g,g.spirit?a.then:a.today);
    }
    auto& p=meeting(g,i);
    return spoken(g,g.spirit?p.record:g.save.city.page().sites[i].decisions==1?p.first:p.second);
}
bool homeReady(const Game&g,int i){
    if(i<0||i>=siteCount||!complete(g,i))return false;
    const Trial trial=g.route.sites[i].trial;
    if(trial==Trial::Refuge)return true;
    if(trial==Trial::Relay)return g.save.city.current>=g.save.city.oldStreets;
    return (trial==Trial::Pact||trial==Trial::Witness)&&g.save.city.page().sites[i].decisions;
}
int costume(const Game&g,int i,int k){
    auto& s=g.route.sites[i];
    if(s.trial==Trial::Refuge)return 32+(g.save.city.current%casesPerDistrict+g.save.city.current/casesPerDistrict+k)%4;
    auto kind=s.tasks[k].kind;
    return kind==Task::Courier?28:kind==Task::Hunter?29:kind==Task::Captain?30:
           kind==Task::Bellkeeper?31:32+(g.save.city.current+i+k)%4;
}
// Return a spoken clue at the person or object, before the next waystone.
std::string fieldLine(const Game&g,int i,int task){
    auto& site=g.route.sites[i];
    int ch=g.save.city.current/casesPerDistrict;
    if(site.trial==Trial::Relay&&g.save.city.current>=g.save.city.oldStreets){
        auto& a=dispatch(ch);
        if(task==1)return spoken(g,a.rubbing);
        return resident(g,i,task)+"   "+spoken(g,task==0?a.courier:a.echo);
    }
    if(site.trial==Trial::Hunt){
        if(g.save.city.page().sites[i].dead&site.targetFoes)
            return g.spirit?tr(g,"「他身上那张猎单写的是我的名字。我早死了，他们还追了十三年。」",
                "My name was on his list. Thirteen years hunting a dead man."):
                tr(g,"「你看他的鞋底。军靴钉，巡灯人用的。猎单我带去作证。」",
                "Patrol hobnails. I'll take his orders to the hearing.");
        return g.spirit?tr(g,"「我解开了他护身的咒。现在用术式，他会知道疼。」  对红印猎手元素伤害 +30%",
            "I've unwound his ward. Use a spell.   +30% elemental damage to the marked hunter."):
            tr(g,"「他把护胸缝进了大衣，肩头有道豁口。看我指的地方。」  对红印猎手物理伤害 +30%",
            "A tear in his hidden mail. Aim where I point.   +30% physical damage to the marked hunter.");
    }
    if(site.trial!=Trial::Tithe)return {};
    if(task==0)return tr(g,"录音里全是水声。在现世校准听筒，再去灵界问问守在管口的人。","Only rushing water. Tune the horn in Matter, then ask the spirit by the pipe.");
    static constexpr Words lastCalls[]={
        {"「你往窗子那头看。那一点火还在，我们就不能吹熄楼下的引路灯。」","“Look at that window. As long as there's a light up there, we keep the path lit.”"},
        {"「放下绳的时候我就在井口。水还没碰到岸，井里先响了一声。」","“I was at the well as the rope went down. We heard it below before water touched the bank.”"},
        {"「有人把婴儿床也推到楼梯上了。两边各留一个人，大家轮换着抬。」","“They had the cots on the stairs too. Two bearers at a time, taking turns.”"},
        {"「我校过那张检修单。原件上应当有我用蓝墨点的一个点。」","“I proofed the service order. Look for a dot of blue ink on the original.”"},
        {"「车轮的声音我认得。军械车一过桥，屋顶上准有瓦掉下来。」","“I knew the wheels. Every time a gun wagon crossed the bridge a tile fell off our roof.”"},
        {"「最后一炉煤是我推过去的。我经过通风井的时候，还听到有人在喊停。」","“I wheeled the last coal in. Someone was still shouting ‘Stop’ through the vent.”"},
        {"「我放的那只风筝缠在塔顶。我使劲往回拽。忽然，绳子那头也有人拽了三下。」","“My kite caught on the tower. I pulled and pulled. Then someone pulled back three times.”"},
        {"「别把箱盖钉死。我往里面放了一截蜡烛，要是有人醒了，他就知道怎样往外推。」","“Leave the lid loose. I put a candle in with him. If he wakes he'll see where to push.”"},
        {"「林子那头原先有两条路。猎犬只肯走有车辙印的那条。」","“There were two trails over the hill. The dogs would only take the one with wheel marks.”"},
        {"「小船贴着桥墩走。我把灯往下递的时候，水里忽然多了一张仰着的脸。」","“Boats kept close to the pier. I lowered the lamp. Another face was looking up from the water.”"},
        {"「库门合拢时有一角信纸夹在缝里。我伸手没拉住，门里有人把它抽走了。」","“A corner of paper caught as the vault shut. I reached. Someone inside pulled it back.”"},
        {"「你们叫他报时员。我跟着他跑到街口，看见他把怀里的音叉换成了一根撬棒。」","“You call him a timekeeper. At the end of the street I saw him trade his fork for a crowbar.”"}
    };
    static_assert(std::size(lastCalls)==districtCount);
    return task==2?spoken(g,lastCalls[ch]):std::string{};
}
