#include "game.h"
#include <algorithm>

namespace sf {
const char* weaponName(Weapon w) {
    switch(w) {
    case Weapon::Bellglaive:return "BELLGLAIVE";
    case Weapon::ThreadSickle:return "THREADSICKLE";
    case Weapon::AshHammer:return "ASH HAMMER";
    case Weapon::GraveBow:return "GRAVE BOW";
    case Weapon::ChainWhip:return "CHAIN WHIP";
    case Weapon::Talons:return "RED TALONS";
        case Weapon::Sunwheel:return "SUNWHEEL";
        case Weapon::Scattergun:return "BRINELOCK";
        case Weapon::Lance:return "WATCH PIKE";
        case Weapon::BellShield:return "OATH SHIELD";
        case Weapon::StormRod:return "RAIN STAFF";
        case Weapon::Censer:return "VIGIL CENSER";
        case Weapon::Harpoon:return "TIDE HARPOON";
        default:return "SHARDBLADE";
    }
}

int memoryCount(const Save& save) {
    int count=0;
    for(int i=10;i<=29;i++)if(save.collected[i])++count;
    for(int i=50;i<=55;i++)if(save.collected[i])++count;
    for(int i=56;i<=58;i++)if(save.collected[i])++count;
    return count;
}

namespace {
void pointTo(QuestView& quest,const Game& game,int region,ObjectKind kind,int id=-1){
    quest.realm=kind==ObjectKind::Npc?1+int(veil::shade(id)):0;
    quest.targetRoom=region;quest.targetX=400;quest.targetY=448;
    std::string label;
    if(region>=0&&region<int(game.rooms.size()))for(const auto& object:game.rooms[region].objects)if(object.kind==kind&&(id<0||object.id==id)){label=object.label;break;}
    for(const auto& room:game.rooms)if(room.playable)for(const auto& object:room.objects)if(object.kind==kind&&(id<0||object.id==id)&&(label.empty()||object.label==label)){
        quest.targetRoom=room.id;quest.targetX=object.x;quest.targetY=object.y;return;
    }
}
void pointToBoss(QuestView& quest,const Game& game,int region,int kind){
    quest.targetRoom=region;quest.targetX=720;quest.targetY=448;
    for(const auto& room:game.rooms)if(room.playable)for(const auto& spawn:room.spawns)if(spawn.kind==kind){quest.targetRoom=room.id;quest.targetX=spawn.x;quest.targetY=spawn.y;return;}
}
QuestState questState(bool accepted,bool ready,bool complete){return complete?QuestState::Completed:!accepted?QuestState::Available:ready?QuestState::Ready:QuestState::Active;}
int npcQuest(int npc){const int ids[]={1,5,2,3,4,-1,6,7};return npc>=0&&npc<8?ids[npc]:-1;}
int acceptFlag(int quest){const int flags[]={-1,0,2,4,6,20,16,18};return quest>0&&quest<8?flags[quest]:-1;}
std::string questOption(const QuestView& quest){
    const char* prefix=quest.state==QuestState::Available?"[Accept] ":quest.state==QuestState::Ready?"[Turn in] ":quest.state==QuestState::Completed?"[Completed] ":"[Progress] ";
    return std::string(prefix)+quest.title;
}
}

#include "veil.inc"
#include "meetings.inc"
#include "contacts.inc"
std::vector<QuestView> questEntries(const Game& g){
    const auto& s=g.save;std::vector<QuestView> result;
    QuestView main;main.id=0;main.main=true;main.state=QuestState::Active;
    if(s.bosses[2]){
        main.title="THE MAIDEN VOYAGE";
        main.objective="Return to Matter. Meet Apricot at the slipway on the far east shore of Beyond the Dawn. Launch the boat you built with Tang.";
        main.reward="The maiden voyage of Tomorrow";pointTo(main,g,12,ObjectKind::Slipway);main.realm=1;
        if(s.bell.home.launched){main.state=QuestState::Completed;main.objective="Tomorrow is afloat. The dock at Dawn remains open. There are other names to remember in Downbell.";}
    }else if(!s.bosses[0]){
        main.title="THE CURL IN THE TAIL";
        main.objective=s.city.outcome?
            "The street is safe. Follow Tang's brass fish east to Ashen Cloister and defeat the Warden at the bell tower.":
            "Tang's mark appeared at the eastern bell tower. Defeat the Cinder Warden at Ashen Cloister. The broken rope may reveal her last route.";
        main.reward="Ashwing body: double jump and glide";pointToBoss(main,g,1,10);
    }else if((!s.bodies[3]||!s.souls[1])&&!s.visited[3]&&!s.visited[9]&&!s.visited[5]){
        main.title="HER LAST CROSSING";
        main.objective=!s.bodies[3]?"Tang guided the ferry. Follow her line east into Drowned Archive. Dive to examine the Abyssal Remains.":
            "A towline follows the speaking pipe. Wake Storm in a Bottle by the remains, then follow the pipe east.";
        main.reward="Abyssal body and Storm soul";pointTo(main,g,2,!s.bodies[3]?ObjectKind::BodyShrine:ObjectKind::SoulShrine);
    }else if(!s.bosses[1]){
        main.title="WHERE THE LINE BROKE";
        main.objective="Her towline ends at Veil Cathedral. Climb the Spirit steps and defeat the Veiled Choir. Listen again to the night of the flood.";
        main.reward="Revenant body and Frost soul";pointToBoss(main,g,3,11);
    }else if(!s.storyFlags[12]&&!s.visited[5]){
        main.title="A FAMILIAR KNOT";
        main.objective="The Crown is holding the boats in place. Go east to the First Kiln. Question the Cinderless Witness in Matter about severing the relay.";
        main.reward="Decide the fate of the bound guards";pointTo(main,g,9,ObjectKind::Npc,5);
    }else{
        main.title="LET HER COME ASHORE";
        main.objective=s.city.outcome?
            "The street brake is secure. Visit the kiln to change your pledge, then defeat the Hollow Sovereign at Crown of Silence to release Tang's skiff.":
            "Your pledge at the kiln decides who will keep the pumps running. Defeat the Hollow Sovereign to the east at Crown of Silence. Let Tang come ashore.";
        main.reward="Your chosen ending and the road Beyond the Dawn";pointToBoss(main,g,5,12);
    }
    result.push_back(main);
    auto add=[&](int id,const char* title,const std::string& objective,const char* reward,bool accepted,bool ready,bool complete,int npc,int region){
        QuestView q;q.id=id;q.title=title;q.objective=complete?"Completed. Your reward has been received.":objective;q.reward=reward;q.state=questState(accepted,ready,complete);pointTo(q,g,region,ObjectKind::Npc,npc);result.push_back(q);
    };
    add(1,"FOUR REPAIRS","Recover four pale memories from caves and hidden passages. Return to Lys beside the Cinder Sanctum forge.\nRecovered memories: "+std::to_string(memoryCount(s))+" / 4","Bellglaive weapon",s.storyFlags[0],memoryCount(s)>=4,s.storyFlags[1],0,0);
    if(result.back().state==QuestState::Active){for(const auto&r:g.rooms)if(r.playable){bool found=false;for(const auto&o:r.objects)if(o.kind==ObjectKind::Memory&&o.id>=0&&o.id<64&&!s.collected[o.id]){pointTo(result.back(),g,r.id,ObjectKind::Memory,o.id);found=true;break;}if(found)break;}}
    add(2,"TWO FORBIDDEN PAGES","In Drowned Archive, recover the Archivist's Last Word and the Page That Never Got Wet. Use Q for the dry page, then return to Neris on the eastern bank.","Threadsickle weapon",s.storyFlags[2],s.collected[12]&&s.collected[13],s.storyFlags[3],2,2);
    if(result.back().state==QuestState::Active)pointTo(result.back(),g,2,ObjectKind::Memory,s.collected[12]?13:12);
    add(3,"THE CHOIR CONNECTION","Enter the hidden garden above Veil Cathedral in spirit. Recover the First Soulsmith and Your Own Handwriting, then return to Vey in the cathedral.","25 shards and the truth of your past",s.storyFlags[4],s.collected[17]&&s.collected[18],s.storyFlags[5],3,3);
    if(result.back().state==QuestState::Active)pointTo(result.back(),g,6,ObjectKind::Memory,s.collected[17]?18:17);
    add(4,"THE WHITE FILTER","Find the Seed of the Next Life high in Rootbound Hollow, or the Last Seed in the hidden garden. Return either seed to Orun in Rootbound Hollow.","One vessel tempering and 15 shards",s.storyFlags[6],s.collected[34]||s.collected[37],s.storyFlags[7],4,4);
    if(result.back().state==QuestState::Active)pointTo(result.back(),g,4,ObjectKind::Reliquary,34);
    add(5,"THE INWARD CUT","Defeat the Cinder Warden in Ashen Cloister, then return to Iven beside the western cloister road.","18 soul shards",s.storyFlags[20],s.bosses[0],s.storyFlags[8],1,1);
    if(result.back().state==QuestState::Active)pointToBoss(result.back(),g,1,10);
    add(6,"EIGHT VOICES AT THE BRIDGE","Recover eight memories, then return to Mal on the western bank of Drowned Archive.\nRecovered memories: "+std::to_string(memoryCount(s))+" / 8","20 maximum soul energy and 20 shards",s.storyFlags[16],memoryCount(s)>=8,s.storyFlags[17],6,10);
    add(7,"THE FREE WHEEL",s.bosses[2]&&!s.storyFlags[19]?"This world's ending is already fixed. Begin another cycle to fulfill Sera's promise before the final battle.":"Enter Palimpsest Chapel from the First Kiln with eight memories in spirit. Complete Neris's forbidden-page task and Orun's seed task, then return to Sera before defeating the Hollow Sovereign.","Unlock the fourth ending: The Day After the Fire",s.storyFlags[18],s.storyFlags[3]&&s.storyFlags[7]&&!s.bosses[2],s.storyFlags[19],7,11);
    if(result.back().state==QuestState::Active&&!s.bosses[2]){if(!s.storyFlags[3])pointTo(result.back(),g,2,ObjectKind::Npc,2);else if(!s.storyFlags[7])pointTo(result.back(),g,4,ObjectKind::Npc,4);}
    QuestView bridge;bridge.id=8;bridge.title="DAWN WITHOUT A SUN";bridge.reward="30 shards and the sealed observatory inheritance";bridge.state=s.storyFlags[13]&&s.storyFlags[14]?QuestState::Completed:s.visited[8]||s.storyFlags[13]||s.storyFlags[14]?QuestState::Active:QuestState::Available;
    bridge.objective=bridge.state==QuestState::Completed?"Completed. The observatory's sealed inheritance is now accessible.":!s.storyFlags[13]?"Reach Starfall Observatory from Drowned Archive. Climb the left amber balcony in matter and activate Dawn with E.":"Cross into spirit with Q. Climb the right blue stair in Starfall Observatory and activate Dusk with E.";
    pointTo(bridge,g,8,ObjectKind::Resonator,s.storyFlags[13]?1:0);result.push_back(bridge);
    QuestView buried;buried.id=9;buried.title="THE EVACUATION COPY";buried.reward="90 shards and the workers' testimony";
    buried.state=questState(s.storyFlags[22],s.collected[56]&&s.collected[57]&&s.collected[58],s.storyFlags[23]);
    buried.objective=buried.state==QuestState::Completed?"Completed. The names beneath the city are now part of its history.":"Return three buried records to Lys. Search deep below Cinder Sanctum, Drowned Archive and First Kiln for the original evacuation order.";
    pointTo(buried,g,0,ObjectKind::Npc,0);
    if(buried.state==QuestState::Active){int id=!s.collected[56]?56:!s.collected[57]?57:58;pointTo(buried,g,0,ObjectKind::Memory,id);}
    result.push_back(buried);
    if(g.save.song.seen)result.push_back(tide::quest(g));
    if(s.album.seen)result.push_back(tram::quest(g));
    if(s.funerals.seen)result.push_back(wake::quest(g));
    if(s.funerals.heard)result.push_back(veil::letters(g));
    if(s.funerals.dined)result.push_back(wake::supperQuest(g));
    if(s.funerals.stubs)result.push_back(market::quest(g));
    if(s.bell.fixed(bell::Drain))result.push_back(west::quest(g));
    if(s.bell.sortie)result.push_back(cage::quest(g));
    if(s.bell.towpath.visited)result.push_back(tow::quest(g));
    return result;
}

QuestView trackedQuest(const Game& g){
    const auto entries=questEntries(g);
    for(const auto&q:entries)if(q.id==g.save.trackedQuest&&q.state!=QuestState::Completed)return q;
    for(const auto&q:entries)if(q.main&&q.state!=QuestState::Completed)return q;
    for(const auto&q:entries)if(q.state==QuestState::Ready||q.state==QuestState::Active)return q;
    return {};
}

#include "bell_talk.inc"
#include "their_boats.inc"
DialogueView dialogueView(const Game& g) {
    if(g.npcId>=8&&g.npcId<16)return veil::alternative(g,g.npcId-8);
    const auto& s=g.save;
    DialogueView v=bellConversation(g);
    const int task=npcQuest(g.npcId);
    if(task>=0)for(const auto&q:questEntries(g))if(q.id==task){
        if(g.dialogueNode==0&&v.options.size()>1)v.options[1]=questOption(q);
        if(g.dialogueNode==2&&q.state!=QuestState::Completed){v.title=q.title;v.text=q.objective+"\nReward: "+q.reward;}
        break;
    }
    if(g.npcId==0&&g.dialogueNode==0){for(const auto&q:questEntries(g))if(q.id==9)v.options.insert(v.options.end()-1,questOption(q));}
    if(g.npcId==0&&g.dialogueNode==4){
        v.title="THE EVACUATION COPY";
        v.text=s.storyFlags[23]?"Lys lines up the holes. 'My sister Antea's signature. Twenty-seven and an infant STILL TO BOARD. Somebody made it ALREADY ABOARD.'":"'My sister counted people getting aboard. She would never count those still waiting. Search beneath the homes, the sluice and the cold kiln. She kept copies.'";
    }
    if(g.dialogueNode==0&&veil::pending(g))v.options.insert(v.options.end()-1,veil::people[g.npcId].deliver.get(g.language));
    if(g.dialogueNode==9){
        const auto& entry=veil::people[g.npcId];v.title=entry.title.get(g.language);v.text=entry.answer.get(g.language);v.options.clear();
    }
    veil::listen(g,v);boatConversation(g,v);
    if(v.options.empty())v.options={"Ask another question","Return to the journey"};
    return v;
}

void chooseDialogue(Game& g,int choice) {
    auto& s=g.save;
    auto view=dialogueView(g);
    if(choice<0||choice>=int(view.options.size()))return;
    if(g.npcId>=8&&g.npcId<16){veil::carry(g,choice);return;}
    if(g.dialogueNode==0&&veil::pending(g)&&choice==int(view.options.size())-2){veil::relay(g);return;}
    if(g.dialogueNode==0&&choice==askAt(g)){
        g.dialogueNode=6;g.selected=0;
        int bit=1<<g.npcId;
        if(!(s.bell.home.letters&bit)){
            s.bell.home.letters|=bit;g.writeSave();
        }
        return;
    }
    if(g.dialogueNode==6&&choice==1&&g.npcId==0){g.dialogueNode=3;g.selected=0;return;}
    if(g.dialogueNode==1&&choice==1){g.dialogueNode=5;g.selected=0;return;}
    if(g.dialogueNode!=0){if(choice==0){g.dialogueNode=0;g.selected=0;}else g.mode=Mode::Playing;return;}
    if(choice==int(view.options.size())-1){g.mode=Mode::Playing;return;}
    g.dialogueNode=choice+1;g.selected=0;
    if(g.npcId==0&&choice==3){
        const auto tasks=questEntries(g);const auto& q=*std::find_if(tasks.begin(),tasks.end(),[](const auto& v){return v.id==9;});s.trackedQuest=9;
        if(!s.storyFlags[22]){s.storyFlags[22]=true;g.announceQuest("QUEST ACCEPTED: "+q.title);}
        else if(q.state==QuestState::Ready&&!s.storyFlags[23]){s.storyFlags[23]=true;s.shards+=90;g.announceQuest("QUEST COMPLETED: "+q.title);g.sound(8);}
        g.writeSave();return;
    }
    const int task=npcQuest(g.npcId);
    if(choice==1&&task>=0){
        const auto tasks=questEntries(g);const auto found=std::find_if(tasks.begin(),tasks.end(),[&](const QuestView& q){return q.id==task;});
        if(found!=tasks.end()){
            if(found->state!=QuestState::Completed)s.trackedQuest=task;
            if(found->state==QuestState::Available){s.storyFlags[acceptFlag(task)]=true;g.announceQuest("QUEST ACCEPTED: "+found->title);g.sound(11);g.writeSave();return;}
        }
    }
    auto reward=[&](const std::string&msg){g.notify(msg,5);g.sound(8);g.burst(g.player.x,g.player.y-15,0xe9c587,24);};
    const auto previousTasks=questEntries(g);
    switch(g.npcId) {
    case 0:
        if(choice==1){s.storyFlags[0]=true;if(memoryCount(s)>=4&&!s.storyFlags[1]){s.storyFlags[1]=true;s.weapons[1]=true;g.player.weapon=Weapon::Bellglaive;reward("BELLGLAIVE INHERITED - a longer, heavier strike. Equip weapons at a forge.");}}
        break;
    case 1:
        if(choice==1&&s.bosses[0]&&!s.storyFlags[8]){s.storyFlags[8]=true;s.shards+=18;reward("IVEN'S ATONEMENT - 18 soul shards.");}
        break;
    case 2:
        if(choice==1){s.storyFlags[2]=true;if(s.collected[12]&&s.collected[13]&&!s.storyFlags[3]){s.storyFlags[3]=true;s.weapons[2]=true;g.player.weapon=Weapon::ThreadSickle;reward("THREADSICKLE INHERITED - strike both sides and draw soul energy.");}}
        break;
    case 3:
        if(choice==1){s.storyFlags[4]=true;if(s.collected[17]&&s.collected[18]&&!s.storyFlags[5]){s.storyFlags[5]=true;s.shards+=25;reward("A VOICE RECOGNISED - ask the Witness at the First Kiln to the east.");}}
        break;
    case 4:
        if(choice==1){s.storyFlags[6]=true;if((s.collected[34]||s.collected[37])&&!s.storyFlags[7]){s.storyFlags[7]=true;s.upgrades=std::min(5,s.upgrades+1);s.shards+=15;g.applyTraits();g.player.hp=g.player.maxHp;reward("ROOTBOUND HEART - a free vessel tempering and 15 shards.");}}
        break;
    case 6:
        if(choice==1){s.storyFlags[16]=true;if(memoryCount(s)>=8&&!s.storyFlags[17]){s.storyFlags[17]=true;g.applyTraits();g.player.energy=g.player.maxEnergy;s.shards+=20;reward("THE FERRYMAN'S BREATH - maximum soul energy +20, and 20 shards.");}}
        break;
    case 7:
        if(choice==1&&!s.bosses[2]&&s.storyFlags[3]&&s.storyFlags[7]){s.storyFlags[19]=true;s.storyFlags[10]=s.storyFlags[11]=false;reward("PERMIT RESTORED - defeat the Hollow Sovereign to start the waterwheel.");}
        break;
    default:
        s.storyFlags[12]=true;
        if(choice==1&&!s.bosses[2]){s.storyFlags[10]=true;s.storyFlags[11]=s.storyFlags[19]=false;reward("A PROMISE MADE - the soul gates will open when the Crown falls.");}
        if(choice==2&&!s.bosses[2]){s.storyFlags[11]=true;s.storyFlags[10]=s.storyFlags[19]=false;reward("A PROMISE MADE - you will become the keeper of the furnace.");}
        break;
    }
    if(choice==1&&task>=0)for(const auto& after:questEntries(g))if(after.id==task&&after.state==QuestState::Completed){
        for(const auto& before:previousTasks)if(before.id==task&&before.state!=QuestState::Completed)g.announceQuest("QUEST COMPLETED: "+after.title);
    }
    g.writeSave();
}

std::vector<int> lorePages(const std::vector<LoreEntry>& entries,int section){
    std::vector<int> pages;
    if(section==0)pages.push_back(0);
    for(int i=0;i<int(entries.size());i++)if(entries[i].section==section)pages.push_back(i+1);
    return pages;
}
void turnJournal(Game& g,const Input&in){
    auto hit=[&](int x,int y,int w,int h){return in.mousePressed&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;};
    if(in.escPressed||in.codexPressed||hit(580,35,18,18)){
        g.loreIndex=false;g.mode=g.endingSelection?Mode::Title:Mode::Playing;return;
    }
    auto entries=journalEntries(g);
    auto& section=g.loreSection;auto& page=g.lorePage;auto& cursor=g.loreCursor;
    int count=int(entries.size())+1;
    page=std::clamp(page,0,count-1);
    bool left=hit(50,308,90,18),right=hit(494,308,90,18);
    if(in.harvestPressed||hit(237,305,166,23)){
        if(!g.loreIndex){
            section=page?entries[page-1].section:0;
            auto pages=lorePages(entries,section);
            cursor=int(std::find(pages.begin(),pages.end(),page)-pages.begin());
        }
        g.loreIndex=!g.loreIndex;return;
    }
    if(g.loreIndex){
        int next=(section+int(in.rightPressed)-int(in.leftPressed)+loreSections)%loreSections;
        for(int i=0;i<loreSections;i++)if(hit(55+106*i,68,104,24))next=i;
        if(next!=section){section=next;cursor=0;return;}
        auto pages=lorePages(entries,section);int total=int(pages.size());
        if(!total)return;
        int jump=int(in.downPressed)-int(in.upPressed);
        cursor=(cursor+jump+total)%total;
        if(left||right){
            int sheets=(total+loreRows-1)/loreRows;
            cursor=((cursor/loreRows+int(right)-int(left)+sheets)%sheets)*loreRows;
            return;
        }
        bool see=in.enterPressed||in.interactPressed;
        for(int i=0;i<loreRows;i++){
            int p=cursor/loreRows*loreRows+i;
            if(p>=total)break;
            if(hit(56,100+25*i,528,23)){cursor=p;see=true;break;}
        }
        if(see){page=pages[cursor];g.loreIndex=false;g.sound(11,.36f);}
        return;
    }
    if(in.leftPressed||left)page=(page+count-1)%count;
    if(in.rightPressed||right)page=(page+1)%count;
    if(in.interactPressed||in.enterPressed)g.mode=g.endingSelection?Mode::Title:Mode::Playing;
}
std::vector<LoreEntry> journalEntries(const Game& g) {
    const auto& s=g.save;
    auto tr=[&](const char* zh,const char* en){return city::tr(g,zh,en);};
    std::vector<LoreEntry> entries{
        {tr("明早见","Until morning"),s.bell.home.launched?
            tr("今天下水。弯尾鱼给了杏。回船坞前我去买了些木料。明天开始造第二条。","Launched today. Apricot has the brass fish. I bought timber on the way back. Tomorrow I start another boat."):
            s.bosses[2]?tr("我在水尽头见到了棠。我说我还想活。再睁眼时，掌心有一小块面粉。等我能走动了，和杏一起到东岸推船。","I met Tang where the river ends. I told her I wanted to live. When I opened my eyes there was flour on my hand. Apricot and I have a boat to launch."):
            s.bosses[1]?tr("洪水毁了她的船，王冠机的命令却把她留在了原地。初炉能停下它吗？我得先问明白，解开这条线，会有多少人受牵连。","Her skiff sank. The order to hold position remained. Can I stop it at the kiln? First find out who would suffer if I cut the wire."):
            s.bosses[0]?tr("棠是那一班渡船的引路人。去档案馆追她的绳结。独眼鱼拴在船头，我送她的那把凿子应该还挂在腰上。","Tang guided the ferry. I'm following her knot to the archive. The one-eyed fish at her bow. My chisel at her belt."):
            tr("我救起杏，自己摔进了河里。眼下我正躺在旅店，心脏还在跳。可我站在床边，掌心有她画的鱼。棠，等我。先去东边亮灯的钟楼。","I pulled Apricot to safety and fell in. My heart is beating in a bed at the inn. I stand beside it with Tang's fish on my palm. Wait for me. I'll try that tower to the east.")},
        {tr("造船的人","The boatwright"),tr("棠造船，我修闸。那年我们凑够了木料，想趁解冻顺河去海边成亲。她在船名栏写下「明早」。我以为她是说，明早再想个名字。","Tang built boats. I mended gates. We saved enough timber to sail downriver and get married by the sea. On the plans, under Name, she wrote Tomorrow. I thought she'd meant we'd decide on it the next day.")},
        {tr("一、二、三","One, two, three"),tr("第一声，点起警灯。第二声，撤出街巷。听见值班员亲口说出闸号、确认无人，再敲低钟。第三声经铜管送入水下，闸轮才会转。","One, light the warning lamps. Two, evacuate. Wait for the keeper's clearance naming the gate. Strike the low bell. Its note travels underwater and turns the gate wheel.")},
        {tr("城下的水","Water beneath the city"),tr("山里涌出热泉，从城下流进黑色内海。冰墙堵住河口时，蓄池就会涨。西渠原该泄水。若是开了二号闸，水会穿过七排工舍。","Hot springs drain to the inland sea. When ice dams the outlet the reservoir rises. The west channel should drain it. Gate Two runs through seven rows of homes.")},
        {tr("莉丝的诊断","Lys's diagnosis"),tr("十三年前蒸汽灼穿了我的身子。莉丝用七位救援者生前自愿捐出的骨肉救了我。今晚我又落水了。濒死时，初炉的火能让我的魂暂时借用那些骨肉的记忆。","Thirteen years ago, steam tore my body apart. Lys saved me with the gifts of seven willing donors. I nearly drowned tonight. At the edge of death, the kiln lets my soul borrow the memory of their flesh.")},
        {tr("记声和亡者","Recordings and the dead"),tr("在现世，记声筒能用任何人的声音，一遍遍说同一句话。灵界的亡者能回答没被问过的问题，却只知道临终前见过的事。想辨真假，问他一件小事。","In Matter a cylinder can repeat anybody's voice. A lost soul can answer a new question but knows nothing that followed death. Ask something small.")},
        {tr("护钟盟约","The bell covenant"),tr("最早的守卫自愿死后留守一冬。盔甲记住他们守门的动作。换班令一直没有来，后来的人只能听见刀锋刮着石头。","The first watch volunteered one winter after death. Their armour learnt to guard the door. The relief never came. Now a blade scratches stone behind it.")},
        {tr("冰潮前的暮临城","Before the ice"),tr("长冬第七年，工匠们建起初炉，用暖泉驱动第一台泵。二十四年后，九国的流民在炉边立城。王冠机接手了城防和水闸。","Seven years into the Long Winter, the First Kiln drove a pump with spring heat. Twenty-four years later refugees of nine kingdoms built Vesper here. The Crown took charge of defence and drainage.")},
        {tr("旧案 · 十三年前","Thirteen years ago"),tr("通告上写着，下街的报时学徒误报撤空。死者没有申辩。旅店老板一直留着儿子最后一张旷工罚单。既然旷了工，又是怎么发令的？","The notice blamed a Downbell apprentice for the false clearance. He died. His mother kept the citation for missing that shift. How could he give an order if he wasn't there?")},
        {tr("换一边看","From the other side"),tr("新墙与旧路不在同一边。琥珀色的实体属于今天，青色残影属于灵界。切换前避开对面的实墙。认得人还要认得地方，井边的活人和井底的亡者可以各自留下半句证词。","Amber walls stand in Matter. Blue remnants hold in Spirit. Make room for the other side before crossing. A survivor above a well and a ghost below may hold two halves of a story.")},
        {tr("沿路的门","Doors off the road"),tr("档案馆上方的观星台还在收测报。大教堂的灵阶可以进花园。初炉的旧礼拜堂只为携八段记忆的灵体开门。走完岔路，有时可以直接回到更远处的大路。","The observatory above the archive still takes readings. Spirit steps reach the cathedral garden. Eight memories open the kiln chapel in Spirit. Some detours rejoin the road farther on.")},
        {tr("我留下的决定","My decision"),s.storyFlags[19]?tr("瑟拉见证，水轮和活根将接替守卫。","Sera witnessed my choice. Waterwheel and living roots will replace the watch."):
            s.storyFlags[11]?tr("我答应亲自接班，守着这座泵。","I promised to take the pump watch."):
            s.storyFlags[10]?tr("开魂闸。剩下的一冬，大家一起想办法。","I will open the spirit gates. One winter for all of us to make a plan."):
            s.bosses[2]?tr("旧令切断。泵靠余热运转。","The order is cut. The pump runs on stored heat."):
            tr("还没有许诺。到初炉时，先问清守炉的人能不能离开。","No promise yet. At the kiln ask if those on watch can leave.")},
    };
    const bool awake=s.bosses[2]&&s.bell.home.pending!=harbor::Pier;
    if(awake)entries.push_back({tr("那一夜 · 两界重叠之处","Two shores that night"),
        tr("我在河的两岸走了那么久，床边的灯芯才短了一点。醒来时，杏还攥着我的手。一揉眼睛，面粉又沾了我一脸。","I walked both banks for what felt like days. The wick at my bedside had barely burnt down. Apricot was still holding my hand. I rubbed my eyes and got flour all over my face.")});
    else entries.push_back({tr("今夜 · 两界重叠之处","Two shores"),tr("我走在两界的交界处。现世的灯火和人声随旧缝线传来，借来的形体也能触碰他们。灵界留住死者最后牵挂的地方。这里只有我的路在变长，床边的灯芯才短了一点。","I walk the seam. In Matter I can touch the living through the stitches. In Spirit the dead linger beside what still holds them. The road stretches here. By the bed the wick has barely burnt down.")});
    entries.push_back({tr("鱼从哪里来","Cast in pairs"),tr("棠在铜鱼里掺了初炉的釉，成对浇铸。一只系在船头，一只留给岸上的人。哪怕雾浓得看不见灯，换到灵界，两只鱼之间仍有一条发亮的线。","Tang glazed the brass with kiln dust and cast her fish in pairs. One on each boat, one for someone ashore. When the mist swallowed the lamps a bright line still ran between the two in Spirit.")});
    entries.push_back({tr("被扣下的船","Held at the chain"),s.bosses[1]?
        tr("救生艇的铜牌接着王冠机。只要没收到解令，奉命待命的船员就得留在原处，死后也是。空王只管重复最后一句，连哪艘船已经沉了都不知道。","Crown plates held rescue crews at their posts until formally relieved, even after death. The Sovereign repeats the last order, blind to which craft have sunk."):
        tr("城里的船都有块号牌。救生艇的牌子接着王冠机，发令时和军用的钟卫走同一条线。","Each rescue boat carries a brass plate linked to the Crown. The same line carries orders to the Warden.")});
    entries.push_back({tr("下街旧案 · 第二道闸","Downbell / Gate Two"),s.city.outcome?city::outcome(g):
        tr("传声管里是阿禾的声音。「二号闸，已撤空。」阿荻听出那是她死去十三年的儿子。穗从水底回答，闸里还有人。按 C 可回看这场争执，从旅店的检修管去下街。","An all-clear in Ahe's voice. Adi's boy died thirteen years ago. His sister Sui calls from below. People are still inside. C replays the alarm. The inn's service pipe leads to Downbell.")});
    if(awake)entries.push_back({tr("醒来之后","After waking"),tr("莉丝把临时的躯壳拆了，留下心口一点余温。我能靠它再走进灵界。床上的毯子叠好了，再也不用别人坐在旁边数我的呼吸。","Lys unpicked the temporary vessel. Its warmth under my ribs still lets me step into Spirit. The blanket is folded away. No one has to sit by the bed counting breaths.")});
    for(int i=0;i<8;i++)if(s.bell.home.letters&(1<<i)){
        const auto& n=neighbours[i];
        entries.push_back({std::string(conversations[i].speaker.get(g.language))+" / "+n.ask.get(g.language),
            (hasNews(g,i)?n.discovered:n.body).get(g.language)});
    }
    for(int i=0;i<palm::scenes;i++)if(int n=palm::choice(s,i)){
        const auto& entry=palm::entry(i);auto& response=entry.reply(n==2);
        auto label=std::string(entry.title.get(g.language))+"   /   "+response.gesture.get(g.language);
        entries.push_back({label,palm::caption(g,i,0,n==2)+"  "+palm::caption(g,i,2,n==2)+"  "+palm::caption(g,i,3,n==2),1,215+i});
    }
    for(int i=0;i<=loft::count;i++)if(loft::received(g,i))
        entries.push_back({loft::title(g,i),loft::mail(g,i,0)+"  "+loft::mail(g,i,1)+"  "+loft::mail(g,i,2),1,200+i});
    for(int i=0;i<duet::districts;i++)if(duet::opened(g,i))entries.push_back({duet::name(g,i),duet::letter(g,i),1,180+i});
    for(int i=0;i<12;i++)if(s.bell.home.keepsakes&(1<<i))entries.push_back({tr("弯尾鱼 · ","Brass fish / ")+std::to_string(1+i),harbor::memory(g,i)+"  "+harbor::murmur(g,i),1,160+i});
    for(const auto& q:questEntries(g))if(q.id>=1&&q.id<=9&&q.state!=QuestState::Available){
        auto title=tr("委托 · ","Task / ")+translate(q.title,g.language);
        entries.push_back({title,translate(q.objective,g.language)+tr("\n报酬  ","\nReward  ")+translate(q.reward,g.language)});
    }
    for(const auto& room:g.rooms)if(room.playable)for(const auto&o:room.objects)if(o.kind==ObjectKind::Memory&&o.id>=0&&o.id<64&&s.collected[o.id])entries.push_back({o.label,room.name+" - "+o.text,1,o.id});
    if(s.storyFlags[23])entries.push_back({"THE WORKERS' TESTIMONY","Antea pricked the paper beside twenty-seven workers and an infant. STILL TO BOARD became ALREADY ABOARD. The last boat sailed fifteen minutes after the release.",1,56});
    for(int d=0;d<tide::bays;d++)if(tide::solved(s.song,d)||fathoms::landed(g,d))
        entries.push_back({tide::title(g,d),tide::record(g,d),1,64+d});
    auto& m=s.funerals;
    auto w=[&](city::Words a){return std::string(a.get(g.language));};
    for(int i=0;i<8;i++)if(m.heard&(1<<i)){
        const auto& a=veil::people[i];
        std::string msg=w(a.other)+"\n"+w(a.voice)+"\n\n";
        if(m.relayed&(1<<i))msg+=w(a.host)+"\n"+w(a.answer);
        else msg+=city::tr(g,"捎给  ","For  ")+w(a.host)+"   /   "+w(a.deliver);
        entries.push_back({w(a.title),msg,2,i});
    }
    for(int i=0;i<city::districtCount;i++)if(m.witnessed&(1<<i)){
        const auto& a=city::testimony(i);
        std::string msg=w(a.story)+"\n\n"+w(city::district(i).witness)+"\n";
        if(m.verified&(1<<i))msg+=w(a.consequence);
        else msg+=city::tr(g,"尚未核实。回到这张椅子旁，换到物质界。","Unconfirmed. Return to the same chair in Matter.");
        entries.push_back({w(city::district(i).name)+"  /  "+w(a.voice),msg,3,i});
    }
    for(int i=0;i<wake::count;i++)if((m.farewell|m.found|m.spoken)&(1<<i)){
        auto& a=wake::tale(i);std::string msg;
        if(m.found&(1<<i))msg=w(a.artifact)+"\n"+w(a.truth)+"\n\n";
        if(m.farewell&(1<<i))msg+=w(a.parting);
        else if(m.spoken&(1<<i))msg+=w(a.voice)+"\n"+w(a.confession);
        entries.push_back({w(a.place),msg,4,i});
    }
    return entries;
}
}
