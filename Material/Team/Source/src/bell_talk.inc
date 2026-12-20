// A carried object can repeat a recording, only an anchored witness can
// answer a question. Never let a witness know what happened after death.
namespace {
using Line=city::Words;
struct Exchange {
    Line speaker,title,first,question,answer,thanks,again;
};
constexpr Exchange conversations[]={
 {{"缝合师莉丝","Lys, seamstress"},
  {"握着我的人","The hand in mine"},
  {"「别把手抽走。杏抓你抓得很紧。」莉丝正往床上那副身体的胸口贴引火瓷。她忽然朝我这边说了一句。「我看得见你。过来。」","“Don't pull away. Apricot's holding tight.” Lys sets a sliver of kiln tile on the chest of the body in bed. Then she's looking straight at me. “Yes. I can see you. Come here.”"},
  {"床上是我。那我现在是谁？","If that's me in the bed, who am I?"},
  {"「也还是你。十三年前，是七个人留下的骨肉把你救了回来。今晚穗送来的瓷片烧热了旧缝线。你的魂沿着它找了副临时的身子。听听，跟床上是一个心跳。」","“Still you. Thirteen years ago, flesh from seven people saved you. Sui's tile warmed the old stitches. Your soul followed them into a borrowed body. Listen. One heartbeat between you.”"},
  {"「我怕你迷路，留了四件你经手修过的东西。」莉丝展开长刃上的布。缠柄的针脚和我胸口的一样。「哪条路都行，只要还认得回来。」","“I kept four things you'd mended in case you got lost.” Lys unwraps a long blade. The stitches match the ones on my chest. “Go whichever way you need to. Know your way back.”"},
  {"「我没见过你家棠。可你把她教给你的那个结，打在了城里每一条船上。」她拽了拽线头。「你也教过我。记得吗？」","“I never met Tang. But you've tied her knot on every boat in this city.” Lys tests a stitch. “You taught me too, remember?”"}},
 {{"守钟人伊文","Iven, bell keeper"},
  {"钟卫守着什么","What the Warden guards"},
  {"伊文写了一行字，马上用袖口擦掉。你把石板侧过来，仍看得清。「督闸官的人？别再给我看他那张修钟令了。」","Iven writes on his slate and rubs it away. Tilt it and the marks are clear. ‘Here from the marshal? I've seen his repair order.’"},
  {"为什么不肯修钟？","Why leave the bell broken?"},
  {"他画了三盏灯，在第三盏上打了个叉。「第二声疏散，第三声放水。要是那个孩子没报错呢？要是下街真的还有人呢？」","Three lamps on his slate. A cross through the third. ‘Two to evacuate. Three to flood. What if that lad was right? What if the street was full?’"},
  {"你放下断索。刀口向内。伊文把自己的佩刀放在缺口上，一丝不差。「队长借去的时候，说只耽搁我一晚。」","The cut faces inwards. Iven fits his knife to the scar. A perfect match. ‘When the captain borrowed it he said it was just for one night.’"},
  {"石板擦干净了。只留下一幅画。一个人背朝全城，举刀迎向落下的钟槌。","The slate is clean except for a man with his back to the town and a knife raised against a falling hammer."}},
 {{"档案员奈瑞丝","Neris, archivist"},
  {"被拆走的保险","The missing brake"},
  {"「别踩那两个螺孔。十三年前我们这儿有根闸杆，往下一扳，王庭也开不了二号闸。有人拿着整套手续把它运走了。」","‘Mind those bolt holes. A pull on that lever once stopped even the court opening Gate Two. They took it away. Every permit in order.’"},
  {"当晚你在做什么？","What did you do that night?"},
  {"「我在誊写撤空告示。从这扇窗看出去，恰好看见一个女人在收衣服。我在那张告示上签了字。」","‘Copying the all-clear. Through this very window I watched a woman take her washing in. I put my signature on that notice.’"},
  {"两张禁页叠上去，拼成了一套不经两闸的泵线。「这里缺个能滤掉铁渣的东西。去问问奥伦，他连最难养的东西也能种活。」","Together the leaves show a pump bypassing both gates. ‘It needs something to filter iron. Ask Orun. He can grow anything.’"},
  {"奈瑞丝把署名放回了更正告示的第一行。「这回我去窗口等，等最后一户熄了灯再写。」","Neris puts her name first on the correction. ‘This time I'll wait at the window until the last light goes out.’"}},
 {{"唱堂领声薇","Vey, cantor"},
  {"看不见的钟","A bell out of sight"},
  {"灵界的歌席上，有个女人在指挥空椅子。「终于有个跟不上拍子的。活人，对吗？」","A woman conducts empty chairs across the Veil. ‘At last, someone out of time. You're alive, aren't you?’"},
  {"低钟没响，水怎么会来？","How did the water come without the low bell?"},
  {"「我唱过它的音。管子会把声音送到闸底。有人说去救被困的孩子，让我把音留下。你手里那把锉刀，我记得。」","‘I sang its note. Pipes carry it under the gate. Someone said a child was trapped and asked me to leave that note behind. I remember the file in your hand.’"},
  {"薇照着你的笔迹，唱出一小节当年的试音。「你说过，如果有人拿救援线发命令，就剪掉它。你教过我。可那道命令传来的时候，我已经死了。我的手碰不到剪刀了。」","Vey sings from your notes. ‘You taught me to cut the rescue line if it ever gave orders. By the time the order came, I was dead. I couldn't touch the shears.’"},
  {"「你还记得怎么停吗？」薇收住尾音。她肩上的谱线垂了下来，空椅子还在唱。","‘Do you remember how to stop?’ Vey lets the last note die. The lines at her shoulders fall slack. The empty chairs keep singing."}},
 {{"育根人奥伦","Orun, root keeper"},
  {"会换网的树","A growing filter"},
  {"「来得好，帮我端一下。」他往浑水里放了一把白根。上面结满了黑色的渣，下面滴出一滴清水。","‘Hold this, will you?’ He lowers white roots into murky water. Black flecks on top. One clear drop beneath."},
  {"这样的根能长多大？","How big can that grow?"},
  {"「给它一只杯子，它就能养活一棵苗。给它一台泵，能给一座城换气。以前有人想试，那时我连一粒种子也保不住。」","‘In a cup, enough for a seedling. In a pump, enough for a city. Someone tried once. I couldn't keep a single seed safe.’"},
  {"「好好拿着。冷了就揣到衣服里。」他在你掌心种下一根白须。「要是找着两张泵图，去见瑟拉。她知道谁有权把它接回去。」","‘Keep it warm under your coat.’ He plants a fibre in your palm. ‘Find both plans and go to Sera. She knows who can reconnect it.’"},
  {"一截白根探进你绷带里。奥伦很满意。「喜欢你的脉。和暖泵跳得一样快。」","A white tip slips under your bandage. ‘It likes your pulse,’ Orun says. ‘Same speed as the pump.’"}},
 {{"无烬见证者","Cinderless Witness"},
  {"初炉手记","First Kiln log"},
  {"瓷偶用两根指头打出一个结。你想都没想就解开了。它把一截线放在你手心。「就是你。那晚接上唱堂的人。」","A porcelain figure ties a knot with two fingers. You undo it without thinking. ‘You. The one who connected the choir that night.’"},
  {"把我当时说的话放一遍。","Play back my words."},
  {"「下街真的空了？……好，我接。敲完就断。」瓷偶把旧线两头递给你。接头焊死了。「你回来拆过一次。莉丝把你的心从蒸汽里抢了出来。」","‘Are you sure they're clear? All right. I'll connect it. Cut it after the bell.’ The join is welded. ‘You came back to undo it. Lys pulled your heart out of the steam.’"},
  {"「等王冠一停，我替你拉开魂闸。被困的守卫能走，可泵只剩一冬的余热。下一冬，活人得自己想办法。」","‘When the Crown stops, I'll open the spirit gates. The guards can leave. One winter of heat for the pumps. The living will have to plan the next.’"},
  {"「你来值守，泵就能一直转。每天早晨，得亲自下来。你肯每天都来，还是只肯说今天？」","‘Stand watch and the pump can run for years. You'll have to come down every morning. Every one. Are you sure?’"}},
 {{"渡船人玛尔","Mal the ferryman"},
  {"桥下的灯","Under the bridge"},
  {"一盏灯贴着水面漂来。一只手把你往船外推。「满了，后面还有一班。」他看着贴在岸上的末班牌，陷入沉默。","A drifting lamp. A hand holds you back. ‘We're full. Take the next.’ He sees the LAST CROSSING board and falls silent."},
  {"船从哪条路过的？","Where did your boat pass?"},
  {"「走桥洞。桥栏上有只手，一直扳着闸。我叫他跳下来。他说要数够人。我死在外湾，也没能回去叫他。」","‘Under the bridge. A hand at the rail held the brake. I told him to jump. He had people to count. I died out in the bay. Never went back for him.’"},
  {"你把八处记忆里的声音带到灯前。玛尔一一听过。「原来还有这么多人在等他上船。」他把灯递给你。","Mal listens to the eight voices. ‘So many of us waiting for him to climb aboard.’ He hands you his lamp."},
  {"「你要是也碰见个不肯上船的人，别只管催。给他留一个位置，让他看得见。」","‘If someone won't board, don't hurry him. Leave him a place where he can see it.’"}},
 {{"守契人瑟拉","Sera, oath keeper"},
  {"谁有权停机","Who can stop it"},
  {"石碑边的亡者听着你的脚步。「两快，一慢。你也接了一颗修过的心。别怕，你能替自己作主。」","The dead woman hears your tread. ‘Two quick. One slow. A mended heart like mine. Don't worry. You can still decide for yourself.’"},
  {"为什么要把停机图禁掉？","Why ban a drawing of a stop lever?"},
  {"「王冠怕人把泵停了，怕得很有道理。城里有那么多孩子。后来没人敢问，守炉的亡者为什么一冬又一冬都走不掉。」","‘The Crown feared the pumps would stop. With so many children here, that made sense. Then nobody asked why the dead stood watch winter after winter.’"},
  {"「我见证两张禁页合一，也认得奥伦的活根。把手放上来。王冠停下时，让水自己带动轮子。守炉的灵，可以回家了。」","‘I witness the two plans and Orun's live root. Give me your hand. When the Crown falls, let the water turn its own wheel. The watch can go home.’"},
  {"碑上，水流的纹路绕过了守炉人的位置。「这里本来就能空着。」","Water runs round the empty keeper's seat on the tablet. ‘It was built that way.’"}}
};
static_assert(std::size(conversations)==8);
DialogueView bellConversation(const Game& g){
    const int id=std::clamp(g.npcId,0,7);
    const auto& a=conversations[id];const auto& s=g.save;
    auto t=[&](Line line){return std::string(line.get(g.language));};
    auto bl=[&](const char* zh,const char* en){return city::tr(g,zh,en);};
    DialogueView v;
    v.speaker=t(a.speaker);v.title=t(a.title);
    if(g.dialogueNode==1)v.text=t(a.answer);
    else if(g.dialogueNode==2){
        v.text=t(a.thanks);
        if(id==5&&s.bosses[2])v.text=bl("「王冠的线已经断了。要知道城里怎么样了，就亲自走一趟。门开着。」","‘The Crown is disconnected. Go and see what became of the city. The door is open.’");
    }
    else if(g.dialogueNode==3){
        v.text=id==5?t(a.again):bl("「赫岚。天快亮了，我举着灯，看他一步一步把穗背上岸。阿荻一手接女儿，一手还提着男孩的干衣服。那件衣服后来是我替阿禾换的。」","‘Harlan. I held the light as he carried Sui ashore at dawn. Adi took her with one arm. In the other she had dry clothes for her boy. I dressed Ahe in those clothes myself.’");
    }else {
        constexpr int finished[]={1,8,3,5,7,-1,17,19};
        v.text=t(finished[id]>=0&&s.storyFlags[finished[id]]?a.again:a.first);
        std::string back=bl("我该走了。","I have to go.");
        v.options={t(a.question),bl("我能帮忙吗？","Can I help?"),back};
        if(id==0){
            v.options.insert(v.options.end()-1,bl("当年是谁把穗救上来的？","Who saved Sui?"));
            if(s.bosses[0]&&!s.storyFlags[1])v.text=bl("「钟槌的索是从里面砍断的？那你想过没有……要是低钟没响，水是怎么进来的？」","‘Cut from inside? Then if the low bell never rang, how did the water get in?’");
        }else if(id==1&&s.bosses[0]&&!s.storyFlags[8])v.text=bl("伊文的目光落在你取回的断索上。他把石板翻过来。「你也看见那一刀了？」","He sees the broken rope. ‘You saw the cut too?’");
        else if(id==3&&s.bosses[1]&&!s.storyFlags[5])v.text=bl("「这儿终于安静了。你把手摊开。」一截看不见的线勒进你的指缝。「循着它，找到初炉。」","‘Quiet at last. Open your hand.’ A line cuts into your palm. ‘Follow it to the First Kiln.’");
        if(id==5){
            v.options={t(a.question),bl("开魂闸，让守卫离去。","Release the bound guards."),bl("我留下来守炉。","I will tend the kiln."),back};
            if(s.storyFlags[10])v.text=t(a.thanks);
            if(s.storyFlags[11])v.text=t(a.again);
            if(s.storyFlags[19])v.text=bl("「瑟拉把水轮接上了。保留这个选择，铁冠落地时它就会启动。换了主意，记得再去告诉她。」","‘Sera connected the waterwheel. It will start as the Crown falls. Tell her if you change your mind.’");
            if(s.bosses[2]){
                v.text=bl("瓷偶把那截烧焦的线叠好，收进抽屉。「修理完毕。」","It folds the burnt wire into a drawer. ‘Repair complete.’");
                v.options={t(a.question),bl("城里怎么样了？","And the city?"),back};
            }
        }
    }
    return v;
}
}
