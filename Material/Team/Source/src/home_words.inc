std::string option(const Game& g,int i){
    bool request=shot(g.investigation.item,g.investigation.scene).act==Act::Request;
    constexpr Words guesses[]={
        {"这次猜鱼","A fish, this time"},{"还是羊","Still a sheep"},{"再画一遍，好吗","Once more, please"}
    }, hopes[]={
        {"跟杏学烤面包","Bake with Apricot"},{"把船推下水","Launch Tomorrow"},{"跟人说起你","Tell them about you"}
    };
    return (request?hopes:guesses)[std::clamp(i,0,2)].get(g.language);
}
std::string murmur(const Game& g,int n){
    constexpr Words answers[]={
        {"棠   「你往左坐一点。就一点，再挪我可要掉下去了。」","Tang   “Move a little to port. Just a little! Any further and I'm going in.”"},
        {"棠   「你站远点儿。……再远点，我可没说水只往灯上泼。」","Tang   “Stand back. Further. I never said I'd only splash the lamp.”"},
        {"棠   「轮子都停了，怎么还有人摇头晃脑的？」","Tang   “The wheel's stopped. Why's your head still bobbing?”"},
        {"棠   「笑什么？你画的那只鱼，倒过来就是张笑脸。」","Tang   “What? Turn that fish of yours upside down. See the smile?”"},
        {"棠   「你说，它换牙的时候，得漏进来多少水啊？」","Tang   “How much water do you think got in while it was losing its baby teeth?”"},
        {"棠   「我都划到半道了。你是不是就想见我？」","Tang   “Halfway over already. You just wanted to see me, didn't you?”"},
        {"棠   「这是给你留的。你这人，一起雾就爱往北跑。」","Tang   “These are for you. Fog always sends you north.”"},
        {"棠   「你那件蓝衬衣还在这儿呢。往里站点儿，别淋着。」","Tang   “Here's that old blue shirt of yours. Come under. Keep dry.”"},
        {"棠   「你笑什么？……让我也摸摸你的脸。」","Tang   “What's so funny? Here. Hold your face still.”"},
        {"棠   「挑大的吧。小的那个我尝了两口。」","Tang   “Take the big one. I had two bites of the other.”"},
        {"棠   「鸟全停在鱼尾巴上了。你去看看嘛。」","Tang   “The birds are all sitting on the tails. Go and look.”"},
        {"棠   「以后要是跟丢了，别乱划。在原地等一等我。」","Tang   “If we lose each other, stay right there. I'll come looking.”"}
    };
    return answers[std::clamp(n,0,11)].get(g.language);
}
std::string memory(const Game& g,int n){
    constexpr Words memories[]={
        {"我跟棠头一回试船，互相嫌对方占地方。上了岸，才知道我把两支桨都放在了她那边。","Our first trial, we each accused the other of taking up all the room. I'd stowed both oars on her side."},
        {"她把灯罩的接缝改了五回。试完最后一次，一身干的只有我手里那盏灯。","Five versions of the lamp housing. By the last trial only the wick was dry."},
        {"水轮转得慢，她坐在岸上，用脚跟给它打拍子。我跟着她学。","The wheel turned slowly. Tang beat time on the bank with her heels. I joined in."},
        {"没能打起水漂的白石子，她一块块捡来画上鱼，带回去压舱。","She drew fish on the white stones we couldn't skip and used them for ballast."},
        {"她牙疼那天，我们躲在鲸骨底下避雨。她抬头数了数，又把手放回了腮帮子上。","She had a toothache. Sheltering under the whale, she counted its teeth and held her cheek again."},
        {"她会折苇哨。我只吹得出一声，倒恰好能把她从对岸叫回来。","I could get just one note out of her reed whistle. Enough to call her across the water."},
        {"雾里她在两边塔窗各留一盏灯。看成一盏，就对准了回家的航道。","One lamp in each tower. When the two became one we were on course for home."},
        {"我把一件褪色的衬衣拆了。她把布缝进吊篮的雨篷，每次经过，我都认得那颗白扣子。","My faded shirt became a patch on the lift canopy. I always looked for its one white button."},
        {"水巷窄得划不开桨。她用手推着石墙走，一抹汗，一脸白灰。","The alley was too narrow to row. Tang pushed along the wall. One wipe of her brow and she was white with lime."},
        {"她教我拿熄炉的余温烤梨。拿湿纸一包，边等边猜，哪一只更甜。","She taught me to bake pears in the cooling kiln. We wrapped them in damp paper and bet on the sweeter one."},
        {"她在船棚顶上种番茄。我挂了一排铜鱼吓鸟，棠非叫我上去看看。","She grew tomatoes on the shed roof. I hung brass fish to scare the birds. She insisted I come up to see."},
        {"在海上互相认不出时，她把桨往左倒两下。我的船就跟了上去。","Out at sea I looked for an oar dipping twice to port. I followed her home."}
    };
    return memories[std::clamp(n,0,11)].get(g.language);
}
#include "home_kitchen.inc"
// Spoken variants keep the same beat in both subtitle languages.
Words speech(const Game& g){
    const auto& s=g.investigation;
    const auto& a=s.film;
    if(s.item==Pier){
        if(s.scene==22){
            auto text=palm::bedsideWords(g);if(*text.zh)return text;
        }
        if(s.scene==pledge+1){
            if(a.wish==0)return Words{"「那你得看好炉子。上回你把我那条面包烤得能拿来钉钉子。」","“Mind the oven then. That last loaf you made me, I could drive nails with it.”"};
            if(a.wish==1)return Words{"「坐右边一点。左边的板子……我也多刨了几下。」","“Sit a little to starboard. On that port plank… I got carried away with the plane too.”"};
            return Words{"「你说说我考上引船员那天吧。别漏了我在船底哭鼻子的那一段。」","“Tell them about the day I got my licence. Don't leave out the bit where I cried in the hold.”"};
        }
        if(s.scene==heart+2){
            if(a.wish==0)return Words{"「杏，天亮了教我和面吧。咱们带上面包，去推条船。」","“Apricot, teach me to knead in the morning. We'll take some bread with us when we launch her.”"};
            if(a.wish==2)return Words{"「杏，你想听听棠的事吗？她考上引船员那天，怕得躲到了船舱里。你猜我是怎么找到她的？」","“Apricot, want to hear about Tang? When she got her licence she was so scared she hid in the hold. Guess how I found her.”"};
        }
    }
    return current(g).words;
}
std::string line(const Game& g){
    const auto& s=g.investigation;
    const auto& a=s.film;
    const auto& f=current(g);
    auto tr=[&](const char* cn,const char* en){return city::tr(g,cn,en);};
    if(s.item==Pier){
        if(f.act==Act::Walk){
            if(s.shade){
                if(a.x<312)return tr("莉丝的声音很远。「别再添火了。握着他。」","Lys, very far away. “No more coals. Hold his hand.”");
                if(a.x<581)return tr("「师傅，面包还在烤。你得起来替我看一眼。」","“Sir, the bread's still in the oven. Get up and check it for me.”");
                return tr("杏还握着我的手。我还有一句话，要当面跟棠说。","Apricot is still holding on. There's something I need to tell Tang.");
            }
            if(a.x>=nearHer)return tr("她朝旁边挪了半个座位。","She slides over half a seat.");
            if(a.x>373)return tr("现在一句也想不起来。","Now I can't remember a word.");
        }
        if(s.scene==17&&g.save.bell.river.seen(ferry::reaches-1))
            return tr("「有个下午，我跟小徒弟在船坞里，笑得连手上的活儿都干不了。」","“One afternoon in the yard, my apprentice and I laughed so hard we had to put down our tools.”");
        if(s.scene==8){
            if(a.answer==1)return tr("「羊。……其实我知道是鱼。我一猜错，你就会多握一会儿。」","“A sheep. …I knew it was a fish. Every time I got it wrong, you'd hold on a little longer.”");
            if(a.answer==2)return tr("「再一遍。以前我都是故意猜错的。想让你多握一会儿。」","“Once more. I used to get it wrong on purpose. So you'd hold on a little longer.”");
        }
        if(s.scene==20&&g.save.bell.home.keepsakes){
            constexpr Words afternoon[]={
                {"「头回教人划船。徒弟问我，师傅，我怎么越划离你越远了？我说好小子。后来才发现，是我这条船没系。」","“He asked how he was getting so far from me. I told him, good rowing. Then I noticed I hadn't tied my boat up.”"},
                {"「试你那盏灯，我让徒弟泼桶水。他把灯接过去，让我站远点。说话的口气跟你一模一样。」","“We tested your lamp. My apprentice took it, told me to stand well back. You should've heard him. Just like you.”"},
                {"「我在水轮边修船，怎么也对不齐榫头。徒弟蹲下来一看，师傅，您能不能先把脚停一停？」","“Couldn't get a joint lined up by the wheel. My apprentice knelt down to look. Master, could you stop tapping your foot?”"},
                {"「船上卸压舱石，徒弟悄悄往兜里塞了一块。我说你倒有眼光，挑了个笑得最好看的。一摸，他兜里全是。」","“He slipped a stone into his pocket. Nice choice, I said. Best smile of the lot. Then I saw both pockets were full.”"},
                {"「徒弟捡了颗鲸牙，问能不能也做个牙套。我说谁有这么大的嘴？他说，师傅，您打呵欠的时候，我比过了。」","“The lad found a whale tooth. Who's got a mouth that big, I said. 'Well, sir, I checked when you yawned.'”"},
                {"「我教徒弟吹你的苇哨。吹了一下午，没把对岸的人叫来，倒有一群鸭子跟我们走回了船坞。」","“We tried your reed whistle. No answer from the far bank. A whole flock of ducks followed us home to the yard.”"},
                {"「我让徒弟盯着那两盏灯，叠成一盏就叫我。半天没动静。一回头，船上两盏灯也被他摞起来了。」","“I told the boy to call when the lamps lined up. So quiet behind me. He was stacking our own lamps one on top of the other.”"},
                {"「徒弟坐吊篮，硬说瞧见个跟我穿一样衣服的人。还跟人打招呼。我一抬头，是你缝的那块补丁。」","“The boy called up to a fellow in the lift wearing my shirt. Even waved to him. I looked up. It was your patch.”"},
                {"「过水巷，我说千万别拿脏手擦汗。徒弟点点头，伸手替我擦了。还给我画了两撇胡子。」","“Don't wipe your brow with your hands, I said. He nodded, wiped mine for me. Gave me a lovely white moustache.”"},
                {"「我说炉子里那只大的梨归徒弟。等他剥完纸才知道，他拿来跟我猜的，是一只大土豆。」","“I let my apprentice have the bigger pear. He unwrapped it. It was the potato he'd brought for lunch.”"},
                {"「那年我给番茄扎了个草人。傍晚我上去收衣服，客客气气跟它借了个过。」","“I put up a scarecrow by the tomatoes. Went up to fetch the washing at dusk and politely asked him to excuse me.”"},
                {"「我朝徒弟摆了两下桨，叫他跟上。他也朝我摆。等划近了才听见，他一直在喊，师傅，您也迷路了？」","“I dipped an oar twice. He did the same. When we got close I could hear him. 'Are you lost too, sir?'”"}
            };
            return afternoon[std::max(0,keepsake(g))].get(g.language);
        }
        if(f.act==Act::Look)return reflection(g);
        if(f.lens==Lens::Later)return visitors(g,a.corner,s.scene-kitchen-1);

    }
    if(s.item==Launch){
        if(f.lens==Lens::Place)return afterTea(g);
        if(f.act==Act::Steer&&a.sailing){
            if(s.shade)return tr("铜鱼的尾巴在水下闪了一下。两岸的灯，一对一对地亮起来。","A flash of brass under the keel. The lamps come on in pairs.");
            if(a.run<.32f)return tr("两盏灯中间，正好够一条船过去。","Just enough space between those two lights for one boat.");
            if(a.run<.72f)return tr("岸上传来一声苇哨。有人使劲地朝我挥手。","A reed whistle from the shore. Someone waving with both arms.");
            return tr("我也把手举了起来。我知道，傍晚还会有人在这里等我。","I raise my hand. When I come back in the evening, someone will be here.");
        }
        if(s.scene==1&&a.wish==0)return tr("「这是你烤的头一条面包。尾巴有点硬。还行，钉不了钉子。」","“Your first loaf. The tail's a bit hard. Still, you couldn't drive a nail with it.”");
        if(s.scene==0&&a.wish==2)return tr("杏把手拢在嘴边。「我只讲给两个人听过，真的。」坡上的人给我们让出一条下水的路。","“I only told two people, I swear,” Apricot whispers. The crowd on the slope parts to give us a path to the water.");
    }
    return speech(g).get(g.language);
}
std::string synopsis(const Game& g,int k){
    constexpr Words notes[]={
        {"我在西桥落水。莉丝还在旅店里抢救我。我身上的铜鱼和棠生前做的引船记号彼此呼应，指向东方。","I fell at West Bridge. Lys is fighting to save me at the inn. My brass fish answers the marks Tang made for her boats. They lead east."},
        {"断绳上那条独眼鱼，认得棠最后一趟走过的水路。钟卫曾经帮过她。","The Warden caught her line. The fish with one eye remembers the course Tang took that night."},
        {"是我接通了备用闸线。棠替渡船砍断了拖索。直到今天，王冠机仍命令那些船原地待命。","I connected the gate. Tang cut the towline to save the ferry. The Crown still commands the skiffs to hold position."},
        {"她想知道这些年我过得好不好。我告诉她，有那么一天下午，我一直在笑。","She asked how the years had been. I told her about the afternoon I spent laughing."},
        {"两个人造的船。半座城的人帮我把它推下了水。","A boat built by two people. Half the town helped launch her."},
        {"今晚警钟重响。管道里回荡着死去十三年的报时员的声音。去暮钟旅店，沿检修管下行。","The alarm sounds. A boy dead thirteen years speaks through the pipe. Follow the service pipe down from the inn."}
    };
    if(!allowed(g,k))return objective(g,k);
    return notes[index(k)].get(g.language);
}
std::string objective(const Game& g,int k){
    constexpr Words targets[]={
        {"口袋里的铜鱼，是她最后送我的东西。","A brass fish. Her last gift."},
        {"去灰烬回廊，打败拦住钟室的钟卫。","Defeat the Warden at Ashen Cloister."},
        {"穿过淹没档案馆，去大教堂追踪水下的绳索。","Trace the submerged line to Veil Cathedral."},
        {"沿东路进入寂静王冠，击败空王。","Face the Hollow Sovereign at the Crown of Silence."},
        {"从王冠往东，去黎明彼岸的下水坡。","Beyond the Crown, visit the eastern slipway at Dawn."},
        {"下街的调查会改变城里人的命运。可以随时回来。","Downbell is optional. Return to change the city's fate."}
    };
    if(!allowed(g,k)&&k==Launch&&!g.save.bosses[2])return targets[Pier].get(g.language);
    return targets[index(k)].get(g.language);
}
