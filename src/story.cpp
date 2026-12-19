#include "game.h"
#include <algorithm>

namespace sf {
const char* weaponName(Weapon w) {
    switch(w) {
    case Weapon::Bellglaive:return "BELLGLAIVE";
    case Weapon::ThreadSickle:return "THREADSICKLE";
    default:return "SHARDBLADE";
    }
}

int memoryCount(const Save& save) {
    int count=0;
    for(int i=10;i<=29;i++)if(save.collected[i])++count;
    for(int i=50;i<=55;i++)if(save.collected[i])++count;
    return count;
}

namespace {
void pointTo(QuestView& quest,const Game& game,int region,ObjectKind kind,int id=-1){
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

std::vector<QuestView> questEntries(const Game& g){
    const auto& s=g.save;std::vector<QuestView> result;
    QuestView main;main.id=0;main.main=true;main.state=QuestState::Active;
    if(s.bosses[2]){
        main.title="BEYOND THE LAST FIRE";main.objective="Walk east through Crown of Silence into Beyond the Dawn. See the world your choice created.";main.reward="A changed world and a new cycle";pointTo(main,g,12,ObjectKind::Forge);
        if(s.visited[12]){main.state=QuestState::Completed;main.objective="You reached Beyond the Dawn. Explore unfinished stories, or begin a new cycle from the ending screen.";}
    }else if(!s.bosses[0]){
        main.title="SILENCE THE FIRST BELL";main.objective="Follow the mainland east into Ashen Cloister. Defeat the Cinder Warden; attack when its raised weapon exposes the armor.";main.reward="Ashwing body: double jump and glide";pointToBoss(main,g,1,10);
    }else if((!s.bodies[3]||!s.souls[1])&&!s.visited[3]&&!s.visited[9]&&!s.visited[5]){
        main.title="THE DROWNED INHERITANCE";main.objective=!s.bodies[3]?"Continue east to Drowned Archive. Descend into the flooded chamber and interact with the Abyssal Remains.":"In Drowned Archive, awaken Storm in a Bottle beside the drowned body shrine. Rest at a forge to equip your discoveries.";main.reward="Abyssal body and Storm soul";pointTo(main,g,2,!s.bodies[3]?ObjectKind::BodyShrine:ObjectKind::SoulShrine);
    }else if(!s.bosses[1]){
        main.title="END THE BORROWED SONG";main.objective="Continue east into Veil Cathedral and defeat the Veiled Choir. Q reveals spirit paths through the broken church.";main.reward="Revenant body and Frost soul";pointToBoss(main,g,3,11);
    }else if(!s.storyFlags[12]&&!s.visited[5]){
        main.title="THE FIRST BODY REMEMBERS";main.objective="Follow the mainland east to the First Kiln. Speak to the Cinderless Witness and ask what the furnace was built for.";main.reward="Choose the meaning of the final battle";pointTo(main,g,9,ObjectKind::Npc,5);
    }else{
        main.title="BREAK THE HOLLOW CROWN";main.objective="Continue east from the First Kiln to Crown of Silence. Defeat the Hollow Sovereign. Finish any promises before the final blow.";main.reward="Your chosen ending and the road Beyond the Dawn";pointToBoss(main,g,5,12);
    }
    result.push_back(main);
    auto add=[&](int id,const char* title,const std::string& objective,const char* reward,bool accepted,bool ready,bool complete,int npc,int region){
        QuestView q;q.id=id;q.title=title;q.objective=complete?"Completed. Your reward has been received.":objective;q.reward=reward;q.state=questState(accepted,ready,complete);pointTo(q,g,region,ObjectKind::Npc,npc);result.push_back(q);
    };
    add(1,"A DEBT WRITTEN IN ASH","Recover four pale memories from caves and hidden passages. Return to Lys beside the Cinder Sanctum forge.\nRecovered memories: "+std::to_string(memoryCount(s))+" / 4","Bellglaive weapon",s.storyFlags[0],memoryCount(s)>=4,s.storyFlags[1],0,0);
    if(result.back().state==QuestState::Active){for(const auto&r:g.rooms)if(r.playable){bool found=false;for(const auto&o:r.objects)if(o.kind==ObjectKind::Memory&&o.id>=0&&o.id<64&&!s.collected[o.id]){pointTo(result.back(),g,r.id,ObjectKind::Memory,o.id);found=true;break;}if(found)break;}}
    add(2,"TWO FORBIDDEN PAGES","In Drowned Archive, recover the Archivist's Last Word and the Page That Never Got Wet. Use Q for the dry page, then return to Neris on the eastern bank.","Threadsickle weapon",s.storyFlags[2],s.collected[12]&&s.collected[13],s.storyFlags[3],2,2);
    if(result.back().state==QuestState::Active)pointTo(result.back(),g,2,ObjectKind::Memory,s.collected[12]?13:12);
    add(3,"THE FORGOTTEN PROMISE","Enter the hidden garden above Veil Cathedral in spirit. Recover the First Soulsmith and Your Own Handwriting, then return to Vey in the cathedral.","25 shards and the truth of your past",s.storyFlags[4],s.collected[17]&&s.collected[18],s.storyFlags[5],3,3);
    if(result.back().state==QuestState::Active)pointTo(result.back(),g,6,ObjectKind::Memory,s.collected[17]?18:17);
    add(4,"A SEED FOR NO KING","Find the Seed of the Next Life high in Rootbound Hollow, or the Last Seed in the hidden garden. Return either seed to Orun in Rootbound Hollow.","One vessel tempering and 15 shards",s.storyFlags[6],s.collected[34]||s.collected[37],s.storyFlags[7],4,4);
    if(result.back().state==QuestState::Active)pointTo(result.back(),g,4,ObjectKind::Reliquary,34);
    add(5,"THE GUARDIAN'S REST","Defeat the Cinder Warden in Ashen Cloister, then return to Iven beside the western cloister road.","18 soul shards",s.storyFlags[20],s.bosses[0],s.storyFlags[8],1,1);
    if(result.back().state==QuestState::Active)pointToBoss(result.back(),g,1,10);
    add(6,"FARE FOR THE NAMELESS","Recover eight memories, then return to Mal on the western bank of Drowned Archive.\nRecovered memories: "+std::to_string(memoryCount(s))+" / 8","20 maximum soul energy and 20 shards",s.storyFlags[16],memoryCount(s)>=8,s.storyFlags[17],6,10);
    add(7,"THE UNWRITTEN PROMISE",s.bosses[2]&&!s.storyFlags[19]?"This world's ending is already fixed. Begin another cycle to fulfill Sera's promise before the final battle.":"Enter Palimpsest Chapel from the First Kiln with eight memories in spirit. Complete Neris's forbidden-page task and Orun's seed task, then return to Sera before defeating the Hollow Sovereign.","Unlock the fourth ending: The Day After the Fire",s.storyFlags[18],s.storyFlags[3]&&s.storyFlags[7]&&!s.bosses[2],s.storyFlags[19],7,11);
    if(result.back().state==QuestState::Active&&!s.bosses[2]){if(!s.storyFlags[3])pointTo(result.back(),g,2,ObjectKind::Npc,2);else if(!s.storyFlags[7])pointTo(result.back(),g,4,ObjectKind::Npc,4);}
    QuestView bridge;bridge.id=8;bridge.title="DAWN WITHOUT A SUN";bridge.reward="30 shards and the sealed observatory inheritance";bridge.state=s.storyFlags[13]&&s.storyFlags[14]?QuestState::Completed:s.visited[8]||s.storyFlags[13]||s.storyFlags[14]?QuestState::Active:QuestState::Available;
    bridge.objective=bridge.state==QuestState::Completed?"Completed. The observatory's sealed inheritance is now accessible.":!s.storyFlags[13]?"Reach Starfall Observatory from Drowned Archive. Climb the left amber balcony in matter and activate Dawn with E.":"Cross into spirit with Q. Climb the right blue stair in Starfall Observatory and activate Dusk with E.";
    pointTo(bridge,g,8,ObjectKind::Resonator,s.storyFlags[13]?1:0);result.push_back(bridge);return result;
}

QuestView trackedQuest(const Game& g){
    const auto entries=questEntries(g);
    for(const auto&q:entries)if(q.id==g.save.trackedQuest&&q.state!=QuestState::Completed)return q;
    for(const auto&q:entries)if(q.main&&q.state!=QuestState::Completed)return q;
    for(const auto&q:entries)if(q.state==QuestState::Ready||q.state==QuestState::Active)return q;
    return {};
}

DialogueView dialogueView(const Game& g) {
    const auto& s=g.save;
    DialogueView v;
    switch(g.npcId) {
    case 0:
        v.speaker="LYS, KEEPER OF NAMES";
        if(g.dialogueNode==1) {
            v.title="THE SEAM IN YOUR CHEST";
            v.text="I stitched you from seven bodies. None was a hero. A ferryman, a midwife, a deserter... The crown took their names, but their hands still remember kindness. The eighth soul in you is one I did not put there. It answers to your voice.";
        } else if(g.dialogueNode==2) {
            v.title="A DEBT WRITTEN IN ASH";
            v.text=s.storyFlags[1]?"Four names returned. Four families may finally grieve. The Bellglaive was my sister's. Its long reach kept soldiers away from the wounded. Let it remember that duty, even if you choose a different one.":"The Crown burns a person's name before it burns their soul. Find four scattered memories. Bring them back, and I will give you the Bellglaive: a weapon made to keep death at a distance. Names recovered: "+std::to_string(memoryCount(s))+" / 4.";
        } else if(g.dialogueNode==3) {
            v.title="THE THREE CUSTODIANS";
            v.text="The Bellward Covenant kept the furnace sealed. The Tide Scribes counted what it swallowed. The Root Kin buried what it returned. They called this peace. Then the king asked the furnace to make a world where nobody could leave him.";
        } else {
            v.title="A THREAD STILL WARM";
            v.text="Lys works a needle through a ribbon of old funeral cloth. Her eyes are covered, but she turns before you speak. 'There you are. I wondered which of your hearts would wake first.'";
            if(s.storyFlags[1])v.text="Four new ribbons hang beside Lys's needle. Each bears a recovered name. 'Their families came,' she says. 'One woman was angry. One laughed. Two said nothing. You did not bring their dead back. You gave them the right to remember.'";
            if(s.bosses[2])v.text=s.storyFlags[10]?"Lys leaves a place at her table for souls who choose to return. Beside it she leaves an empty chair for those who do not. 'An open door,' she says, 'must work in both directions.'":"Lys is sewing a new banner without a crown. 'A city is more than a person who keeps its fire,' she says. 'Come back when the work becomes too heavy. Even a keeper needs someone to remember their name.'";
            if(s.endingOutcome==4)v.text="Lys has folded the last royal funeral banner. A thin morning light touches her needle. 'I thought my hands only knew how to mend the dead,' she says. 'Perhaps they can learn to make something for the living.'";
            v.options={"Whose body am I wearing?",s.storyFlags[1]?"Remember the four names":memoryCount(s)>=4?"Return the recovered names":"Help recover the lost names","Who kept this world alive?","Leave the keeper to her work"};
        }
        break;
    case 1:
        v.speaker="IVEN, THE LAST BELLWARD";
        if(g.dialogueNode==1) {
            v.title="WHAT THE BELLS HELD BACK";
            v.text="Each bell was cast around a willing soul. We rang them to keep the Veil from touching flesh. When the king stopped asking for volunteers, we kept ringing. I did not kill anyone with these hands. That is the coward's sentence I have lived inside.";
        } else if(g.dialogueNode==2) {
            v.title=s.bosses[0]?"THE FIRST SILENCE":"THE GUARDIAN'S OATH";
            v.text=s.bosses[0]?"You broke his armor, and the bell was empty. He had been guarding nothing for a hundred years. Take these shards. I cannot follow you into the cathedral, but I can stop pretending that staying here is courage.":"Our captain is welded inside the great bell. When he raises his weapon, the armor must open. That is your moment to evade. Give him the silence we were too frightened to grant him.";
        } else {
            v.title="THE MAN WITHOUT A TONGUE";
            v.text="An armored penitent taps words into a slate. His bell-shaped helm hangs from a nail. Beneath it, old burns form the outline of a crown. He writes: 'If you have come to pray, you are late.'";
            if(s.storyFlags[8])v.text="Iven's slate carries no prayer today. He is copying the names of people taken by the Covenant. Some are crossed out, then written again. When he sees you, he moves aside. The passage no longer needs his permission.";
            v.options={"Ask about the Bellward Covenant",s.bosses[0]?"Tell him the guardian is free":"Ask how to end the guardian's vigil","Leave a moment of silence"};
        }
        break;
    case 2:
        v.speaker="NERIS, TIDE SCRIBE";
        if(g.dialogueNode==1) {
            v.title="THE BOOK BELOW THE WATER";
            v.text="We flooded the archive ourselves. Salt keeps a stolen name from burning. The dead below are not invaders; they are readers who forgot to go home. Their bodies learned to breathe the water. Mine is learning too.";
        } else if(g.dialogueNode==2) {
            v.title="TWO PAGES, ONE CONFESSION";
            v.text=s.storyFlags[3]?"The dry page was the king's order. The drowned page was our signature. We were not witnesses. We were accomplices. Take my Threadsickle. Cut the ties I could not. Its returning edge draws soul energy from each enemy it touches.":"Find the Archivist's Last Word and the page that never got wet. One lies above the water; the other can only be read across the Veil. Bring both, and I will surrender the Threadsickle I used to sever names from their owners.";
        } else {
            v.title="INK MOVES AGAINST THE CURRENT";
            v.text="Neris wrings black water from her sleeves. Small gill-like scars open at her neck. 'Do not call this a ruin,' she says. 'A ruin has finished hurting people. We are still an institution.'";
            if(s.storyFlags[3])v.text="Neris has opened the true ledger on the dry bank. Instead of numbers, she is writing names. 'A confession is not a repair,' she says. 'But it tells us where the repair must begin.' Her empty blade sheath lies beside the book.";
            v.options={"Why was the archive drowned?",s.storyFlags[3]?"Ask about the Threadsickle":s.collected[12]&&s.collected[13]?"Return both forbidden pages":"Offer to recover the forbidden pages","Leave the scribe"};
        }
        break;
    case 3:
        v.speaker="VEY, THE BORROWED REFLECTION";
        if(g.dialogueNode==1) {
            v.title="A CHILD OLDER THAN THE CHURCH";
            v.text="The singers made me to remember a girl who died. Then they asked me to remember everyone. I know a thousand lullabies, but none ends with my name. The woman in the great veil says that makes me holy. I think it makes me tired.";
        } else if(g.dialogueNode==2) {
            v.title="THE GARDEN YOU PROMISED";
            v.text=s.storyFlags[5]?"You found your handwriting beside the gardener's first promise. You have been here before. You asked us to erase you, so the Crown could not find the person who knew how to open it. I remember now: you promised there would be a door.":"There is a garden above the cathedral's broken middle stair. Cross into spirit to see its door. Find the first soulsmith's promise, and the note written in your own hand. If you return with both, I will tell you what you asked me to forget.";
        } else {
            v.title="THE REFLECTION BLINKS LATE";
            v.text="A small figure stands beside a mirror covered in funeral gauze. Its shadow moves a heartbeat late. 'You promised me a garden,' it says. 'I have waited through so many of your faces.'";
            if(s.storyFlags[5])v.text="For the first time, Vey's reflection moves when she does. 'I chose a name,' she says. 'Not one the singers gave me. Mine.' She does not tell it to you yet. You understand that being trusted can mean being allowed not to know.";
            v.options={"Who are you remembering?",s.collected[17]&&s.collected[18]?"Return with the two garden memories":"Ask about the promised garden","Leave the reflection"};
        }
        break;
    case 4:
        v.speaker="ORUN, GRAVE-GARDENER";
        if(g.dialogueNode==1) {
            v.title="THE ROOT KIN'S MERCY";
            v.text="When a soul has nowhere to go, we lend it a root. Not a prison. A season. The Crown called us thieves because we gave its dead another use. Now the forest flowers with faces. Some of them still ask to be buried properly.";
        } else if(g.dialogueNode==2) {
            v.title="A SEED FOR NO KING";
            v.text=s.storyFlags[7]?"A seed that has never known the Crown. There is still such a thing. Let me stitch a living root around your heart. It will hold when flesh would split. Plant the rest of the seed in whatever future you leave us.":"Bring me the memory inside the Seed of the Next Life, high in this hollow, or the Last Seed from the hidden garden. I will strengthen your vessel without asking another soul to pay for it.";
        } else {
            v.title="THE HAND THAT BURIES";
            v.text="A giant in a bark-and-bone mask kneels beside a grave no larger than a glove. He sets down a rusted spade with exquisite care. 'Mind where you stand. Someone is trying very hard to become a flower.'";
            if(s.storyFlags[7])v.text="A pale shoot has grown from the seed you carried. Orun has placed no fence around it. 'If it takes root, good. If it travels, good.' Beneath his mask, something like a smile moves the bark. 'We are gardeners. Not owners.'";
            v.options={"Ask what grows in these graves",s.collected[34]||s.collected[37]?"Offer the recovered seed":"Offer to find an untainted seed","Leave the gardener"};
        }
        break;
    case 6:
        v.speaker="MAL, THE LANTERN FERRYMAN";
        if(g.dialogueNode==1){
            v.title="A BOAT UNDER THE ROOTS";
            v.text="Before the bells, the dead crossed this water with their names intact. I keep my boat on the western bank of the archive now. Explore the chambers beyond the main road. Clear their inhabitants, and a forward passage may open where the Crown expected a dead end.";
        }else if(g.dialogueNode==2){
            v.title="FARE FOR THE NAMELESS";
            v.text=s.storyFlags[17]?"Eight names, freely carried. Enough for a boat that has forgotten its passengers. Take a breath from my lantern; your soul can hold more now. A chapel beside the First Kiln answers those same eight names, but only on the spirit shore.":"Bring eight recovered memories. No coins. No blood. I want proof that someone still carries the dead without owning them. Then I will lend your soul a deeper breath, and tell you how to reach the chapel the Crown erased.";
        }else{
            v.title="THE RIVER BENEATH EVERY ROAD";
            v.text="A ferryman waits on the western bank beside a boat woven from roots and ribs. His lantern burns without oil. He turns its shutter toward you. 'You stopped to listen. Good. Most people mistake movement for a destination.'";
            v.options={"Ask about the roads beyond the bank",memoryCount(s)>=8?"Offer the eight recovered memories":"Ask the price of a passage","Leave the ferryman"};
        }
        break;
    case 7:
        v.speaker="SERA, THE UNWRITTEN";
        if(g.dialogueNode==1){
            v.title="THE PAGE BENEATH THE LAW";
            v.text="Every royal law was written over an older promise. The winter would end. The soul tax would end. The furnace would be dismantled when the sun returned. The Crown erased the first promise because the second would follow. The true ledger and an unclaimed seed can make those words legible again.";
        }else if(g.dialogueNode==2){
            v.title="A DAWN THAT NEEDS NO KEEPER";
            if(s.endingOutcome==4)v.text="The ink has left Sera's veil. Beyond the last furnace, a pale horizon warms without consuming a name. 'There will still be winters,' she says. 'That is not the same as needing a king to decide who may survive them.'";
            else if(s.bosses[2])v.text="This world's choice has already taken root. Sera closes the unwritten page gently. 'Carry what you learned into another cycle. A different ending begins long before the final blow.'";
            else if(s.storyFlags[19])v.text="You have returned the true ledger and given a seed a life beyond the Crown. When the Sovereign falls, we can unweave the soul tithe instead of inheriting it. The first sunrise will be small. Nothing small is insignificant.";
            else v.text="First return the two forbidden pages to Neris. Then bring an untainted seed to Orun. Truth without a future is only an accusation; a future without truth repeats the old fire. Complete both, then return here before you break the Crown.";
        }else{
            v.title="THE CHAPEL THAT WAS ERASED";
            v.text="Words move across a veiled woman's skin, then fade before they can be read. The chapel around her has been scraped out of every map. 'They forgot the place,' she says. 'They could not make the place forget them.'";
            v.options={"Ask what the Crown wrote over",s.storyFlags[19]?"Remember the promise of another dawn":"Choose a dawn beyond the furnace","Leave the unwritten chapel"};
        }
        break;
    default:
        v.speaker="THE CINDERLESS WITNESS";
        if(g.dialogueNode==1) {
            v.title="BEFORE THERE WAS A CROWN";
            v.text="I am the first body you made. You built this kiln to keep a dying child warm. The king saw a machine that could deny death. You saw a city that could survive winter. Both of you were correct. Neither of you asked who would feed the fire.";
        } else if(g.dialogueNode==2) {
            v.title="AN UNLOCKED DOOR";
            v.text="Then break the Crown, and leave the soul gates open. Some will choose flesh. Some will choose the roots. Some will leave us entirely. You will lose the power to bring everyone back. That is what makes it mercy.";
            if(s.bosses[2])v.text=s.endingOutcome==4?"No king has replaced the fire. No fire has replaced the sun. The Witness opens its porcelain hand and lets the last coal cool. 'I would like to see the morning,' it says. This is the first thing it has ever asked for itself.":"The Crown is gone, but a choice must be lived after it is made. Follow the newly opened road beyond this kiln. Look at the horizon your promise has left behind. Then decide which stories you still owe an ending.";
        } else if(g.dialogueNode==3) {
            v.title="THE KEEPER'S BURDEN";
            v.text="Then break the Crown and take its place at the furnace. You can keep the city alive. You can return the dead. Every life will depend on your judgement. Remember how gently the last king began.";
        } else {
            v.title="THE FIRST BODY REMEMBERS";
            v.text="A porcelain figure sits inside an unlit furnace. Its chest is shaped exactly like the seam in yours. 'Creator,' it says without accusation. 'You finally came back without a name. Now the Crown cannot tell you what to choose.'";
            if(s.storyFlags[10])v.text="The Witness has unlatched the empty furnace door. 'Your promise is not a command,' it says. 'You may still change it. I was your first creation. Let this be the first choice you refuse to make for me.'";
            else if(s.storyFlags[11])v.text="The Witness holds out an unlit coal. 'Keep it warm if you must. But listen when it asks to become ash.' It waits without kneeling. You made it before you learned to expect obedience.";
            v.options={"Ask what the first kiln was for","Promise to open the soul gates","Promise to preserve the furnace","Leave the choice unanswered"};
            if(s.bosses[2]){v.text="The First Kiln no longer hides behind the Crown's command. The Witness waits beside an open eastern passage. 'The end of a king,' it says, 'is not the end of a world.'";v.options={"Remember why the first kiln was built","Ask what your choice has changed","Follow the road beyond the kiln"};}
        }
        break;
    }
    const int task=npcQuest(g.npcId);
    if(task>=0)for(const auto&q:questEntries(g))if(q.id==task){
        if(g.dialogueNode==0&&v.options.size()>1)v.options[1]=questOption(q);
        if(g.dialogueNode==2){v.title=q.title;v.text=q.objective+"\nReward: "+q.reward;}
        break;
    }
    if(v.options.empty())v.options={"Ask another question","Return to the journey"};
    return v;
}

void chooseDialogue(Game& g,int choice) {
    auto& s=g.save;
    auto view=dialogueView(g);
    if(choice<0||choice>=int(view.options.size()))return;
    if(g.dialogueNode!=0){if(choice==0){g.dialogueNode=0;g.selected=0;}else g.mode=Mode::Playing;return;}
    if(choice==int(view.options.size())-1){g.mode=Mode::Playing;return;}
    g.dialogueNode=choice+1;g.selected=0;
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
        if(choice==1){s.storyFlags[4]=true;if(s.collected[17]&&s.collected[18]&&!s.storyFlags[5]){s.storyFlags[5]=true;s.shards+=25;reward("THE FORGOTTEN PROMISE - your past returns. Seek the Witness east of the cathedral.");}}
        break;
    case 4:
        if(choice==1){s.storyFlags[6]=true;if((s.collected[34]||s.collected[37])&&!s.storyFlags[7]){s.storyFlags[7]=true;s.upgrades=std::min(5,s.upgrades+1);s.shards+=15;g.applyTraits();g.player.hp=g.player.maxHp;reward("ROOTBOUND HEART - a free vessel tempering and 15 shards.");}}
        break;
    case 6:
        if(choice==1){s.storyFlags[16]=true;if(memoryCount(s)>=8&&!s.storyFlags[17]){s.storyFlags[17]=true;g.applyTraits();g.player.energy=g.player.maxEnergy;s.shards+=20;reward("THE FERRYMAN'S BREATH - maximum soul energy +20, and 20 shards.");}}
        break;
    case 7:
        if(choice==1&&!s.bosses[2]&&s.storyFlags[3]&&s.storyFlags[7]){s.storyFlags[19]=true;s.storyFlags[10]=s.storyFlags[11]=false;reward("THE UNWRITTEN PROMISE - defeat the Sovereign to end the soul tithe.");}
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

std::vector<LoreEntry> journalEntries(const Game& g) {
    const auto& s=g.save;
    std::vector<LoreEntry> entries{
        {"THE WORLD AFTER THE LONG WINTER","Before the Crown, there were nine small kingdoms around a black inland sea. A winter without a dawn ended their wars. The First Kiln gave warmth by weaving flesh to soul. Refugees built the city of Vesper around its fire. Five centuries later, the furnace still burns. The sun has not returned. No one agrees whether the kiln saved the world or prevented it from ending."},
        {"FLESH, SOUL, MEMORY","Flesh knows what a body can do. Soul gives it the will to act. Memory tells it why. The kiln can replace the first, divide the second, and burn the third. A nameless soul can be bound to any body. This made miracles possible. It also made ownership possible. You are a soulsmith whose hands remember the craft, even when your own history has been taken away."},
        {"THE BELLWARD COVENANT","Founded to contain the Veil, the Covenant cast a willing soul into every protective bell. Its captains later accepted condemned prisoners in place of volunteers. Their rusted saints now guard empty shrines, obeying vows whose speakers died centuries ago. Iven is the last Bellward who still knows the difference between duty and refusal."},
        {"THE TIDE SCRIBES","The Scribes recorded every soul the kiln consumed. To protect the true ledger from the Crown, they flooded their own archive with salt water. The drowned readers adapted; the books did not decay. Neris carries a blade once used to cut names from souls. Recovering her forbidden pages exposes the institution's complicity."},
        {"THE ROOT KIN","The Root Kin offered restless souls a temporary life inside plants. They called this the Second Season. The forest now contains the grief of whole families, and its blossoms sometimes speak. Orun tends the graves of people who would rather rest than return. To him, resurrection without consent is only a more patient kind of burial."},
        {"THE CROWN OF SILENCE","King Aster lost a child during the Long Winter. He first used the kiln to save strangers from the same grief. Later he removed their names so they could never leave the city. He finally fed his own memory to the fire, hoping to escape regret. What remains on the throne is an order without a person: keep everyone here, forever."},
        {"A CHRONOLOGY IN ASH","Year 0: the Long Winter. Year 7: the First Kiln. Year 31: Vesper becomes a city. Year 86: the Bellward Covenant. Year 142: the first compulsory soul tithe. Year 203: the Tide Scribes drown their archive. Year 277: the Root Kin are outlawed. Year 391: the Crown consumes its own name. The present year is unknown; all official calendars repeat the last day before the king's grief."},
        {"QUEST: A DEBT WRITTEN IN ASH",s.storyFlags[1]?"Completed. Lys returned four names to the dead and gave you her sister's Bellglaive. The weapon can be equipped at any forge.":std::string(s.storyFlags[0]?"Lys has asked for four recovered memories.":"Speak to Lys beside the sanctum forge.")+" Explore platforms and hidden passages for pale memory lights. Recovered: "+std::to_string(memoryCount(s))+" / 4. Return to Lys and ask about the names."},
        {"QUEST: TWO FORBIDDEN PAGES",s.storyFlags[3]?"Completed. Neris surrendered the Threadsickle and confessed the Tide Scribes' part in the Crown's crimes.":std::string(s.storyFlags[2]?"Neris awaits two memories from the Drowned Archive.":"Speak to Neris at the far bank of the Drowned Archive.")+" Find the Archivist's Last Word and the Page That Never Got Wet. Cross the Veil to reach the dry page. Return both to receive the Threadsickle."},
        {"QUEST: THE FORGOTTEN PROMISE",s.storyFlags[5]?"Completed. Vey remembers your request: you erased your own name to escape the Crown's command. Seek the Cinderless Witness in the First Kiln, east of the cathedral on the mainland.":"Vey waits in the Veil Cathedral. A spirit doorway above its middle stair leads to the Unremembered Garden. Recover the First Soulsmith and Your Own Handwriting, then return to Vey. The reflection knows a piece of your life that you deliberately surrendered."},
        {"QUEST: A SEED FOR NO KING",s.storyFlags[7]?"Completed. Orun has strengthened your heart with a living root. A small kindness has survived the Crown.":"Orun tends Rootbound Hollow. Retrieve either the Seed of the Next Life from the high hollow or the Last Seed from the hidden garden. Return to the gardener for a free vessel tempering and soul shards."},
        {"THE CHOICE BELOW THE WORLD",s.storyFlags[10]?"You promised the Cinderless Witness to open the soul gates. Defeat the Hollow Sovereign to give every soul the right to choose whether to return.":s.storyFlags[11]?"You promised to preserve the furnace. Defeat the Hollow Sovereign and inherit the burden of deciding which souls return. The Witness asked you to remember how gently the last king began.":"The First Kiln stands east of Veil Cathedral on the mainland. Something older than the Crown remembers who built the furnace. Its final question may change the meaning of your victory."}
    };
    entries.push_back({"QUEST: DAWN WITHOUT A SUN",
        s.storyFlags[13]&&s.storyFlags[14]?"Completed. Dawn and Dusk now hold a note across the Veil. The observatory's sealed inheritance has awakened. You received 30 soul shards; claim the reliquary above the eastern stair.":
        s.storyFlags[13]?"Stage 2 / 3. Dawn is aligned. Cross into spirit and climb the blue stair on the Observatory's right side. Activate Dusk with E. The sealed inheritance awakens when both notes endure.":
        s.storyFlags[14]?"Stage 2 / 3. Dusk is aligned. Return to matter and climb the amber stair on the Observatory's left side. Activate Dawn with E. The sealed inheritance awakens when both notes endure.":
        "Stage 1 / 3. Reach the Starfall Observatory from the Drowned Archive. Amber stairs exist only in matter; blue stairs only in spirit. Align Dawn on the left in matter, and Dusk on the right in spirit. Their notes persist when you change realms."});
    entries.push_back({"THE LAW OF TWO SHORES","Stone belongs to both worlds. Amber matter belongs only to flesh; blue echoes belong only to spirit. Changing realms removes one set of walls and creates the other. An amber cage can open around you, but returning while a wall overlaps your body is forbidden. Find clear space before you cross back. The first sanctum hides a reliquary that teaches this law."});
    entries.push_back({"ROADS THE CROWN DID NOT DRAW","One mainland road crosses seven regions. Rootbound Hollow, the hidden garden, Starfall Observatory and Palimpsest Chapel branch away from it. Clear a side chamber to open its forward shortcut. The road you choose can carry you beyond a guardian without taking its inherited body."});
    entries.push_back({"QUEST: FARE FOR THE NAMELESS",s.storyFlags[17]?"Completed. Mal gave your soul a deeper breath: +20 maximum energy. Keep exploring the mainland and its hidden side chambers; the names you recovered may open another sealed door.":"Find Mal on the western bank of Drowned Archive. Accept his task, recover eight memories, and return to claim +20 maximum soul energy and 20 shards."});
    entries.push_back({"QUEST: THE UNWRITTEN PROMISE",s.storyFlags[19]?"You chose a hidden future. Defeat the Hollow Sovereign after restoring Neris's true ledger and helping Orun plant an unclaimed seed. The soul tithe will end; the caves will quiet, and a pale dawn will reach the world beyond the kiln.":"Sera waits in Palimpsest Chapel, reached from the First Kiln with eight memories in the spirit realm. Complete Neris's forbidden-page quest and Orun's seed quest, then return to Sera before the final battle. Her unwritten page offers a fourth answer to the furnace."});
    const char* outcomes[]={"The Crown still binds this world.","THE FIRST EMBER: a refuge survives. Its future remains unwritten.","THE OPEN DOOR: many bound enemies have departed. Pale souls travel freely through the caverns.","KEEPER OF THE KILN: amber fires answer your presence. You inherited the furnace's burden.","THE DAY AFTER THE FIRE: the soul tithe is ended. The remaining caverns are quiet, and a first dawn reaches the horizon."};
    entries.push_back({"THE WORLD AFTER YOUR CHOICE",std::string(outcomes[std::clamp(s.endingOutcome,0,4)])+" After the final battle, walk east through Crown of Silence into Beyond the Dawn. Endings are remembered across new cycles."});
    for(const auto& room:g.rooms)if(room.playable)for(const auto&o:room.objects)if(o.kind==ObjectKind::Memory&&o.id>=0&&o.id<64&&s.collected[o.id])entries.push_back({o.label,room.name+" - "+o.text});
    return entries;
}
}
