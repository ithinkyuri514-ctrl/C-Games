// Questions open from the personal conversation. They never change a
// pledge or claim a reward. A visitor can come back with new information.
struct Exchange {W title,question,first,after,returnLine;};
constexpr Exchange exchanges[]={
 {{"针篮底下","Under the sewing basket"},
  {"你能听见你姐姐吗？","Can you hear your sister?"},
  {"「不能。活人留在这边，死者的声音留在那边。你能过去，是那七个人肯把路借给你。」莉丝拢了拢红线。「她要是说了什么，你记着就好。用不着把她带回来。」","'No. We live here. The dead speak across the Veil. You can cross because seven people lent you the way.' Lys winds her thread. 'If she speaks, remember it. You needn't bring her back.'"},
  {"莉丝把安缇的袖口缝回衣裳。「她护住了两份底册。我以前一直恨她在那张纸上签字。等看见背面的针眼，才知道她把真正的命令带了回来。」","Lys sews the cuff back onto Antea's coat. 'I hated her for signing the order. Then I saw those needle holes. She brought the original back with her.'"},
  {"顶针套在莉丝的指尖。她把另一枚放到你手里。「下回听见她说话，替我告诉她，最后一针留着呢。」","Lys presses a second thimble into your hand. 'Tell her I've left the last stitch for her.'"}},
 {{"没换过的岗","An unfinished watch"},
  {"石板背面写着谁？","Whose name is on the other side?"},
  {"伊文提起粉笔，写完一个「洛」字，又用手掌涂掉。他在左靴上比了个挂铃的动作。你右手的指节突然绷紧了。","Iven chalks the start of a name and rubs it away. He mimes hanging a bell from his boot. The knuckles of your right hand tighten."},
  {"你替他写下「洛安」。伊文在旁边添了两个字，「到岗」。他把粉笔折成两段，留了一段给那只会打绳结的右手。","You write Loan. Iven adds PRESENT. He breaks his chalk in two and gives a piece to the right hand that remembers the knot."},
  {"伊文把那朵磨得发亮的花描了一遍。他解下自己靴子上的铃铛，让你拿去。又摇摇头，拿回来，替你系牢。","Iven retraces the worn flower. He offers the little bell from his boot, thinks again and ties it securely for you."}},
 {{"桥柱上的两道水痕","Two marks on a pier"},
  {"书院淹没那天，你在哪儿？","Where were you when the Archive flooded?"},
  {"「我在东窗誊那张告示。旧水痕朝着外湾。十三年前多了道新痕，从城里往外冲。那天要是肯从桌边走到窗边，我就看得见。」","‘At the east window copying their notice. The old mark came from the bay. The new one runs out from town. All I had to do was get up from my desk.’"},
  {"奈瑞丝把渡船底单摊开。「岸上的人签了二十七个名。弥舟在最后还画了个襁褓。我当年把它看成了一包行李。」","Neris unfolds the manifest. ‘Twenty-seven signatures. Mizhou drew a little bundle at the end. I took it for luggage.’"},
  {"那把锈钥匙下面垫了一张新纸。奈瑞丝在上面写下「守库人莎弥，在门内守到了最后」。写完，她把自己的印章也盖了上去。","A fresh sheet lies under the key. Neris writes, 'Sami stayed inside until the end.' She presses her own seal beneath it."}},
 {{"最后一个音","The last note"},
  {"镜前的人能听见你唱歌吗？","Can the people at the mirror hear you?"},
  {"「他们听得见存在镜子里的那一小节。我不开口，它也照样唱。你听。」她合起嘴唇。镜子又把同一个音唱了一遍。","‘They can hear the bar they stored in the mirror. Even when I don't sing. Listen.’ Her lips close. The note sounds again."},
  {"「秦杉抱着那个孩子从我面前走过去。她对着镜子摇头。我头一次没照着谱唱。孩子哭得好响，好响。」薇学着那孩子的调子，哼了两声。","'Qin passed the mirror carrying a baby. She shook her head at me. For once I left out the last line. How that child cried.' Vey hums two notes in the pitch of that cry."},
  {"那首歌很短。唱完最后一小节，薇故意吸了口气。「现在这口气归我，我想用它说什么都成。」","The song is short. Vey draws a deliberate breath. 'This one belongs to me. I can spend it on any words I like.'"}},
 {{"梨花落下的那天","When the petals fall"},
  {"根里的人还活着吗？","Are the people in the roots alive?"},
  {"「活着的时候可以把疼痛留给树根。那段感觉不会答话。真有人在树下跟你说话，那就是长眠在这儿的人。」","‘We could leave a memory of pain in the roots. That memory can't answer you. Anyone who speaks under the trees was buried here.’"},
  {"奥伦从枝头取下一只婴儿腕牌。「树名只许借到家人来领。秦杉把那块牌子系得那么松，孩子长大了也勒不疼。」","Orun unhooks a child's tag. 'A tree name is a loan until kin return. Qin left the loop so loose the child could grow without pain.'"},
  {"绑带已经收好。奥伦没再给那块空地浇水。他在旁边种了一株梨，树冠正对着能看见天光的裂缝。","Orun no longer waters the empty patch. Beside it he plants a pear tree where a crack in the roof admits daylight."}},
 {{"瓷人和制瓷人","The maker"},
  {"你认得的是我，还是那双手？","Do you know me or these hands?"},
  {"「你修我的时候总把零件摆成一排，缺了一颗也不肯收手。你回来拆线那晚，手套里也掖着一颗。那是王冠机的止动销。」","‘You laid my parts out in a row. Wouldn't leave one missing. The night you came back to cut the line you had one up your glove. A stop pin from the Crown.’"},
  {"「骆闻修过我的炉门。打开它要逆着齿轮用力。创造我的人给我留了命令，修理我的人教会了我拒绝。」","'Wen repaired my furnace door. To open it I push against the gears. My maker left commands. My mender taught me how to refuse.'"},
  {"瓷人用补好的拇指捻起一粒余烬。「骆闻说我手心粗糙。这回看起来，可以试着穿针了。」","The Witness rolls a coal between mended fingers. 'Wen said my hands were rough. Perhaps I could thread a needle now.'"}},
 {{"回航的绳结","The return knot"},
  {"你在等谁靠岸？","Whose boat are you waiting for?"},
  {"「我的徒弟弥舟。他的船载过二十八个人。我能在这边听见水响，摸不着那边的绳子。你回到岸上，替我看看桩上还剩几个结。」","'Miro, my apprentice. He carried twenty-eight souls. I hear water here, but I cannot touch the rope there. Count the knots on the mooring post.'"},
  {"「我先带了末班船过桥，没能回去接弥舟。你说那个孩子也上了岸？」玛尔掐指算了一回。「二十八个。他全接到了。」","‘I took the last scheduled ferry through. Never made it back for Mizhou. The baby got ashore too?’ Mal counts. ‘Twenty-eight. He got them all.’"},
  {"玛尔把船灯往高处提了提。第二个结只在你手里留下了记忆，他照着你的动作，把它打在灵界的缆绳上。","Mal raises his lantern. You show him what your hands remember. He ties the second knot on this side of the Veil."}},
 {{"碑刻的第一行","First line of the law"},
  {"王令能管到灵界吗？","Can a royal decree reach the dead?"},
  {"「钟里存着每个人立下的誓言。只要旧令一遍一遍响，守灵就离不开值守的地方。你在碑上找找，还有没有『自愿』那两个字？」","‘The bell holds the oath we each took. Every repetition binds the watchers to another shift. Can you still read “by consent” on my stone?’"},
  {"「安缇留下两份原件。纸在你们那边，落笔的那一刻在我这边。把手放上来。现在你也能认得她最后写的是什么了。」","'Antea left twin records. You have the paper. I have the moment her pen touched it. Put your hand here. Feel her last word.'"},
  {"雨水把「自愿」两个字装满了。瑟拉顺着笔画读了两遍。第二遍的时候，她停下来，给你留了一个可以说不的空当。","Rain fills the word CONSENT. Sera reads it twice. The second time she stops long enough for you to say no."}}
};
constexpr int connection[]={6,1,2,4,4,5,2,6};
static_assert(std::size(exchanges)==std::size(people)&&std::size(connection)==std::size(people));

void listen(const Game&g,DialogueView&v){
    auto& m=g.save.funerals;
    int id=g.npcId;
    if(id<0||id>=8)return;
    const auto& a=exchanges[id];
    bool returned=m.relayed&(1<<id),found=m.farewell&(1<<connection[id]);
    if(g.dialogueNode==1){
        v.options={"Ask another question",say(g,a.question),"Return to the journey"};
    }else if(g.dialogueNode==5){
        v.title=say(g,a.title);v.text=say(g,found?a.after:a.first);
    }else if(g.dialogueNode==0){
        if(id==5&&(g.save.storyFlags[10]||g.save.storyFlags[11]||g.save.bosses[2]))return;
        if(returned){v.title=say(g,a.title);v.text=say(g,a.returnLine);}
        if(found){v.title=say(g,a.title);v.text=say(g,a.after);}
        if(id==0){
            if(g.save.city.outcome){
                v.title=city::tr(g,"从下街寄来的信","A letter from Downbell");
                v.text=city::outcome(g);
            }
            if(m.decision){
                v.title=city::tr(g,"最后一针","The last stitch");
                v.text=m.decision==1?
                    city::tr(g,"桌上有七封回信。最后一封只装着一块小小的面包皮。「那孩子长大了，跟燕珂一样，当了面包师。」莉丝说。她分了一半给你。","Seven replies. The last contains a crust. 'The child grew up to be a baker too,' Lys says. She breaks it in half for you."):
                    city::tr(g,"莉丝把底册卷好，交给你一根短针。「我把每件旧衣都补好了。今后有人问起那七个人，先问清楚他为什么要知道。」","Lys puts away the rubbed sheets and gives you a short needle. 'I mended every coat. Find out why they want the names before you tell them.'");
            }
        }
    }
}
