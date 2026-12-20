// Screen actions are in world resolution. Words are laid out independently
// afterwards, so the animations have identical timing in either language.
using L=Lens;
constexpr Words me={"我","I"}, her={"棠","Tang"}, lys={"莉丝","Lys"}, girl={"杏","Apricot"};
constexpr Shot river[]={
 {L::Bridge,{"今夜   /   暮临城西桥","Tonight   /   West Bridge, Vesper"},
 {"我把面包房的杏托上桥。她抓住了栏杆。脚下那块木板这才断了。","I lifted Apricot, the baker's girl, onto the bridge. She caught the rail. Then the plank beneath me gave way."},5.9f,0},
 {L::Drift,me,{"我没去抓绳子。手先伸进了口袋，攥住了她留给我的那条小鱼。","I missed the rope. My hand had gone straight to my pocket, closing round the little fish she left me."},5.f,28},
 {L::Wrist,{"十三年前   /   旧船坞","Thirteen years earlier   /   The boatyard"},
 {"船坞里锤声太响。棠想跟我说话，就把我的手扳过来，在掌心画。","It was too loud to talk in the yard. Tang would turn my hand over and draw on my palm."},5.4f,24},
 {L::Yard,her,{"「再猜。哪有羊在水里游，尾巴还拐这么个弯的？」","“Try again. What kind of sheep swims with a tail that curls like that?”"},4.6f,25},
 {L::DryDock,me,{"我们说好，新船下水那天就成亲。洪水先到了。后来我替半座城修过船，只有我们那条，一直没下过水。","We were getting married the day we launched her. The flood came first. Since then I've mended half the boats in Vesper. Ours is still high and dry."},7.4f,0},
 {L::Ceiling,{"暮钟旅店   /   莉丝","Downbell Inn   /   Lys"},
 {"「有脉了。杏，握着他的手。别松。」我看见他们围着一张床。床上躺着我。","“A pulse. Apricot, hold his hand. Don't let go.” They're gathered round a bed. I'm in it."},5.6f,26},
 {L::Pulse,me,{"瓷片一热，十三年前的七道缝线依次亮了。床上的我吸了口气。我也跟着吸了一口。","The china on my chest warms. Seven seams Lys stitched thirteen years ago light up, one by one. The man in the bed breathes in. So do I."},6.8f,26},
 {L::Needle,me,{"口袋里的铜鱼还攥在床上那只手里。我的手心却痒了一下。有谁正慢吞吞地补上最后一笔。","My hand on the bed still holds the little brass fish. But this palm tickles. Someone is very slowly finishing the tail."},6.3f,24},
 {L::Beacon,me,{"棠？东边，灰烬回廊的钟楼上，又亮起一条弯尾鱼。","Tang? East of here. Another curled tail lights up on the bell tower at Ashen Cloister."},4.8f,25}
};
constexpr Shot rope[]={
 {L::Catch,{"钟卫的左手","The Warden's left hand"},
 {"刀刃朝里。钟卫割断了放水的槌索。它另一只手始终攥着什么，连跟我交手时都没松开。","He cut the hammer rope to stop the flood. All the while we fought, his left fist never opened."},5.7f,19},
 {L::Haul,me,{"一截引船绳。绳头的铜鱼缺了一只眼。棠铸坏的头一只，我说扔了吧。","A towline. The fish on it is missing an eye. The first one Tang cast. I said we should throw it away."},5.8f,24},
 {L::Fare,{"旧船坞   /   棠","Boatyard   /   Tang"},
 {"「留着吧。夜里它也认得回家的水路。」她给每条救生艇都系了一只。船过了，鱼形的光还留在水上，给后面的人引路。","“Let him be. He can find his way home in the dark.” She tied a fish to every skiff. Each left a trail of light for the boats behind it."},6.7f,25},
 {L::Passenger,{"钟卫记下的最后一班船","Last crossing witnessed by the Warden"},
 {"大船挤满了人。有条小艇在拉它的船头，绳上就是这只独眼鱼。钟卫替她接住了缆绳。","A packed ferry. A skiff towing its bow. That one-eyed fish on the line. The Warden caught the rope for her."},5.7f,28},
 {L::Beacon,me,{"我一直以为她没赶上船。原来她在前面引路。传声管里有人叫「七号引船」。那是她的船号。大教堂还在重放那一夜。","I thought she'd missed the ferry. She was guiding it. The pipe calls for Pilot Seven. Her boat. The cathedral is still playing back that night."},6.2f,24}
};
constexpr Shot hull[]={
 {L::Cylinder,{"唱堂   /   留声筒","Choir loft   /   Speaking cylinder"},
 {"「二号闸已撤空，准许放水。」每七息重播一遍。十三年前，我听信了这句话，替王冠机接通了备用闸线。","“Gate Two evacuated. Release the water.” Again every seven breaths. Thirteen years ago I believed it. I connected the reserve gate line to the Crown."},6.3f,20},
 {L::Workers,me,{"水进了街。我赶回去拆线，蒸汽掀开铁板。莉丝救回了我。我一醒来就问她，棠在哪儿。","Water in the streets. I went back to cut the wire. Steam blew the plate off. Lys saved me. When I woke I asked her where Tang was."},6.4f,27},
 {L::Haul,{"唱堂   /   七号引船的回声","Choir loft   /   The echo of Pilot Seven"},
 {"小艇卡进了拦河链。有人用凿子砍断拖索，好让大船过去。凿柄上，缠着我旧衬衣的袖口。","The skiff caught on the river chain. Someone cut the towline with a chisel to let the ferry through. The handle is wrapped in the cuff of my old shirt."},7.1f,19},
 {L::Scraper,me,{"我在她的工具箱里找了十三年。每次修完一条船，还是会拉开那个空抽屉。","I've looked for that chisel for thirteen years. Every time I finish a boat, I still open that empty drawer."},5.8f,0},
 {L::Crown,me,{"王冠机还在给每一艘救生艇下令。「原地待命。」连沉下去的也不放过。","The Crown is still issuing orders to every lifeboat. “Hold position.” Even the ones at the bottom of the river."},5.6f,20},
 {L::Pulse,me,{"瓷片一热，十三年前的七道缝线依次亮了。床上的我吸了口气。我也跟着吸了一口。","The china on my chest warms. Seven seams Lys stitched thirteen years ago light up, one by one. The man in the bed breathes in. So do I."},6.8f,26},
 {L::Needle,me,{"我把掌心摊开。这回，我先画了一笔。等我，棠。我要去把那道命令停下来。","I open my hand. This time I draw the first stroke. Wait for me, Tang. I'll put an end to that order."},5.4f,24}
};
constexpr Shot pier[]={
 {L::Crown,{"王冠机   /   最后一道命令","The Crown   /   Last order"},
 {"「原地待……」声音断了。水下几十根绷直的绳子，忽然一起松了。","“Hold posi…” The voice cuts out. Underwater, a hundred taut lines go slack at once."},4.8f,19},
 {L::FarBank,me,{"有一根擦过我的手腕。我跟着它，走到了我们约好下水的地方。","One brushes my wrist. I follow it to the place we'd picked for our launch."},5.f,28},
 {L::Crossing,{"两界的渡口","Where the rivers meet"},
 {"我在船坞里演练过上千回，第一句该说什么。","A thousand times in the yard I'd rehearsed what I'd say first."},6,24,Act::Walk},
 {L::Meet,me,{"「你……你那把凿子，我找着了。」","“I… I found your chisel.”"},4.2f,0},
 {L::Face,her,{"「那你怎么还拿刨子修那块船板？都快给你刨穿了。」","“Then why are you still planing that plank? You'll go right through.”"},4.7f,25},
 {L::Pair,me,{"「你怎么知道？」","“How did you know?”"},3.2f,0},
 {L::Turn,her,{"「你看你的手。以前，只有我这儿长茧。」","“Look at your hand. I used to be the only one with a callus there.”"},4.6f,0},
 {L::Palm,{"她把我的手扳了过来","She turns my hand over"},
 {"「猜。」","“Guess.”"},5,24,Act::Guess},
 {L::Wrist,me,{"「我早就知道是鱼。我一猜错，你就会多握一会儿。」","“I always knew it was a fish. Every time I got it wrong, you'd hold on a little longer.”"},6.4f,0},
 {L::Face,her,{"「我知道呀。」她没有抬头。「不然一条鱼，我怎么画得了那么久。」","“I know.” She doesn't look up. “Why do you think it took me so long to draw one little fish?”"},6.5f,25},
 {L::Pair,me,{"「棠，那天是我接通了闸线。我要是再多等一声……」","“Tang, I connected the gate that night. If only I'd waited for one more bell…”"},5.1f,0},
 {L::Turn,her,{"「我也总在想，要是晚一点再砍绳，能不能两条船都保住。那条大船……」","“I kept thinking, if I'd cut the rope a little later, could I have saved both boats? The ferry…”"},6.1f,0},
 {L::Letter,me,{"「大船过了。二十七个人，还有个小娃娃。你记得那只柳条篮子吗？」","“The ferry made it. Twenty-seven people, and a baby. Do you remember the willow basket?”"},5.6f,0},
 {L::Face,her,{"「那个小的，一放下就哭。她也……？」","“The little one who cried whenever we put her down. Did she…?”"},4.3f,0},
 {L::Grip,me,{"「她叫杏。十三岁了，在学做面包。现在握着我另一只手的，就是她。」","“Her name's Apricot. Thirteen now. An apprentice baker. That's her holding my other hand.”"},5.7f,26},
 {L::Pair,me,{"棠在我掌心写了个「杏」。那一横抖了好几下。原来她也等了十三年，想听一句后来。","Tang traces Apricot's name on my hand. Her finger trembles. All these years she's been waiting, too."},7.45f,0},
 {L::Turn,her,{"「那你呢？你这十三年，过得好吗？」","“And you? How have they been for you, these thirteen years?”"},4.4f,0},
 {L::Scraper,me,{"「头几年，我怕有一天想不起你的声音。后来有一天，在船坞里，我笑了一下午。」","“At first I was afraid I'd forget your voice. Then one day in the yard I spent a whole afternoon laughing.”"},5.8f,0},
 {L::Pair,me,{"「我一路跑回去，想趁还记得，赶紧讲给你听。钥匙插进去，才想起来。……那晚我睡在门口。」","“I ran all the way home to tell you while I still had it word for word. Got the key in the lock. Then I remembered. I slept on the step.”"},7.8f,0},
 {L::Face,her,{"「那我现在开门了。还记得吗？」","“Well, I've answered the door now. Do you remember how it went?”"},4.7f,0},
 {L::Letter,me,{"「有天我跟徒弟说，你去把船翻个面，咱们补船底。等我回来，他把图纸翻了个面，坐那儿等我呢。」","“I told my apprentice to turn her over so we could patch the hull. I came back and there he sat, waiting for me. He'd turned the drawing over.”"},7.1f,25},
 {L::Pair,me,{"棠笑弯了腰。我也笑了。我在那扇门口坐了那么久，终于把这件事讲完了。","She doubles over. And I laugh too. After all that time on the doorstep, I've finished telling her."},6.f,0},
 {L::Grip,girl,{"「师傅？刚才你的手动了一下。再动一下，好吗？」","“Sir? Your hand moved. Could you do it again?”"},5.f,26},
 {L::Pair,me,{"「棠，我要是不回去呢？」","“Tang… what if I stayed?”"},4.7f,0},
 {L::Kitchen,me,{"她推开了那扇门。我的外套还在滴水，火上的壶刚好烧开。和我们最后一次一起回家那天一样。","She opens the door. My coat is dripping. The kettle has just boiled. Just like the last time we came home together."},6.9f,34},
 {L::Teacup,her,{"「先暖暖手。小心烫。」","“Here. Warm your hands on this. Careful, it's hot.”"},4.3f,0},
 {L::Teacup,me,{"茶烫得我缩了下手。她笑了。壶又响了。又一滴茶落在我的指尖。连烫的位置都没变。","A scalding drop. I flinch and she laughs. The kettle whistles again. Another drop lands on the very same spot."},7.15f,34},
 {L::Face,her,{"「我也想和你在这儿坐一下午。可是我试过了，连这杯茶都等不凉。」","“I'd love to sit here with you all afternoon. I've tried. I can't even stay long enough for the tea to cool.”"},7.2f,0},
 {L::Corner,her,{"「借我看一眼吧。咱们家……现在什么样了？」","“Let me see through your eyes. What's our home like these days?”"},6.8f,25,Act::Look},
 {L::Later,me,{"门后多了几道划痕。","There are marks behind the door."},6.8f,0},
 {L::Later,her,{"「谁刻的？」","“Who made those?”"},4.7f,0},
 {L::Later,me,{"「小孩儿。就在咱家门口。」","“A little girl. Right there by our door.”"},7.4f,25},
 {L::Pair,her,{"「真好。」棠用袖口擦了擦眼睛。「我一直怕，后来就只有你一个人吃饭了。」","“I'm glad.” She wipes her eyes on her sleeve. “I was so afraid you'd be eating alone.”"},6.35f,0},
 {L::Turn,her,{"「回去以后，第一件事想做什么？」","“When you get back, what's the first thing you want to do?”"},6,0,Act::Request},
 {L::Face,her,{"「嗯。我也想听。」","“Yes. I'd like that.”"},4.4f,0},
 {L::Pair,me,{"「我想回去了，棠。」说完这句，我才哭出来。「我还想活。」","“I want to go home, Tang.” And now at last I can cry. “I want to live.”"},6.2f,0},
 {L::Palm,her,{"「那，再借我一会儿。」她把最后那截尾巴，画得好慢，好慢。","“Then give me a minute.” She takes her time over that last curl of the tail."},6.4f,24},
 {L::Pull,me,{"她松开了手。另一只手一直握着我。","She lets go. Another hand has been holding mine all this time."},6,26,Act::Breathe},
 {L::Breath,{"暮钟旅店   /   现世","Downbell Inn   /   Matter"},
 {"睁眼时，天刚泛白。我咳出一口水。杏的手上全是面粉，沾了我一手。","First light when I open my eyes. I cough up river water. Apricot has got flour all over my hand."},5.8f,29},
 {L::Wake,me,{"「杏，等天亮了，跟我去推条船吧。」","“Apricot. When the sun comes up, will you help me launch a boat?”"},5.8f,25}
};
constexpr Shot launch[]={
 {L::Slip,{"数日后   /   东岸的下水坡","A few days later   /   East slipway"},
 {"我以为只叫了杏。等我把船推出棚子，坡上已经站满了人。","I thought I'd only asked Apricot. By the time I wheeled her out of the shed, the whole slip was full."},5.8f,24},
 {L::Cup,girl,{"「这个带上。尾巴烤焦了，掰掉就行。」","“Here, take this. The tail's a bit burnt. Break it off.”"},4.8f,0},
 {L::Yard,me,{"我把面包仔细包好，没舍得掰。把两块名牌重新钉好。","I wrap the loaf carefully, tail and all. I nail both pieces of the name back in place."},5.6f,25},
 {L::Sail,me,{"「明早」第一次离岸，船头就歪向左边。和她在图纸上算的一模一样。","Tomorrow pulls a little to port as she leaves shore for the first time. Just as Tang worked out on paper."},5.9f,28},
 {L::Course,{"明早   /   出港","TOMORROW   /   CAST OFF"},
 {"我坐在她的老位置上，脚边有行小字。「往右挪挪，给我留半个座。」","Under her old seat I find six words. “Move over. Leave me half, please.”"},18,24,Act::Steer},
 {L::WakeLine,me,{"我往右挪了半个座位。水面上，弯弯一道白痕，慢慢直了。","I slide half a seat to starboard. In our wake a curl of white slowly straightens."},7.3f,30},
 {L::Place,me,{"傍晚，杏来敲门。水壶响了。茶喝到一半，她给我讲起今天在面包房里出的糗。再拿起杯子，茶已经凉了。","Apricot knocks at dusk. Over tea she tells me all about the mishap at the bakery. When I pick up my cup again, the tea has gone cold."},8.5f,36}
};
