// A page can be found before or after the other investigation. The source
// object and its dates never change. Only the party's reading of it changes.
Episode episode(const Game&g,int n){
    auto p=episode(n);
    const auto& record=g.save.bell;
    bool lifted=west::has(g,west::Safe);
    bool heard=west::has(g,west::Bedside);
    bool east=g.save.bosses[2];
    switch(n){
    case 2:
        if(cage::delivered(g)>0)
            p.discovery={"你把手放在那根传过换轨铃声的细管上，轻轻敲了一下。有人笑了。「这回我知道你在。井盖下有西渠的图。白袍已经下井了，快！」",
                "You tap the thin line that carried the sound of the switch bells. A laugh. ‘This time I know you're there. West Cut plan under the hatch. Hurry. White robes are in the well!’"};
        break;
    case 7:
        if(record.fixed(bell::Fork))
            p.discovery={"那两响与你在试音台听到的一模一样。阿禾把叉子搁下时，第二声紧跟着第一声。谁给试音换了闸号？",
                "The same double tap you heard on the bench. Ahe laid down the broken fork. Who changed the gate number on his test?"};
        break;
    case 14:
        if(west::has(g,west::Seen)||heard||lifted)
            p.discovery={"你认得墙后推床时的两下磕碰。隔壁就是从档案馆下去的疗所。泊叔问你，这里究竟藏了多少人？",
                "You recognise the double bump of a rolling bed. The infirmary under the Archive is right here. Bo asks how many patients they hid."};
        break;
    case 19:
        if(heard)
            p.discovery={"盔里缝着地下病房的旧路条。西渠，三百一十六床。你沿着床号找到林那一行。有一支红箭头，指向嫁枝园。",
                "The lead hood holds a route slip. West Cut, 316 beds. A red arrow by Lin's bed points to the orchard."};
        break;
    case 22:
        if(heard)p.discovery={"你听过十七床的孩子说话。林，腿伤。木牌上被刮掉的家属栏里，还剩一个「赫」字。九枝想起一个每晚来换药的军官。",
            "You spoke to the boy in that bed. Lin, leg injury. One letter of his father's name survives. Nine remembers an officer who came every night."};
        break;
    case 23:
        if(lifted)p.discovery={"从这里能看见柳留下的十二张空床。再往里，一扇接一扇的窗子亮着。西渠收容的人远比一间病房多。",
            "You see Willow's twelve empty beds. Farther in, lit windows, one after another. The west cut shelters more than one ward."};
        break;
    case 26:
        if(heard||west::has(g,west::Mural))
            p.lead={"你在西渠见过这张北山图。这里多画了一条铅笔线，从检修桥拐到一扇小门。",
                "The same hill as in the infirmary. An extra pencil line bends from the repair bridge to a small door."};
        break;
    case 27:
        if(west::has(g,west::Fitted))p.discovery={"你量了量楼梯，确实过不去。林画的桥路却避开了这个窄弯，你已经把桥放平了。谁把这道侧门封了？",
            "A bed can't turn here. Lin's bridge avoids this corner. You proved it when you lowered the deck. Who sealed the side door?"};
        break;
    case 52:
        if(record.fixed(bell::Boiler))
            p.discovery={"你调平过回汽泵。热量没丢，轮齿也一颗不少。黑渣堵在临时换上的铁滤网里。图上画的是一层白根。",
                "You've balanced the return pump. No lost heat. Every tooth intact. Slag chokes the iron substitute for the roots in the plan."};
        break;
    case 64:
        if(record.fixed(bell::Mirror))
            p.discovery={"观测所复原的三下短光，正是从这里发出的。穗要照的是哥哥守着的手轮。镜背还有一块更小的镜片。",
                "The three flashes you recovered at the observatory started here. Sui aimed for her brother's wheel. A second, smaller mirror is hidden behind the first."};
        break;
    case 83:
        if(heard)p.discovery={"林的炭笔字，你一眼就认出来了。刻到第七年，笔迹换了。墙根还留着一条细线，通往猎犬挖开的树坑。",
            "Lin's charcoal handwriting. In the seventh year another hand took over. A thread runs to a hole dug by the hounds."};
        break;
    case 87:
        if(record.fixed(bell::Roots))p.discovery={"林病故前托白牙把滤根送回疗所。你把育根槽里发芽的事告诉她。「那这边一株也不必拔了。」她收起了小铲。",
            "Lin asked Fang to send the roots to the infirmary before he died. You tell her the nursery is growing again. ‘We can leave these here.’ She puts her spade away."};
        break;
    case 88:
        if(lifted)p.discovery={"图里是你放平的桥。两排扶手下沉，担架就能上船。泊位旁画着十二个圈，跟柳交到船上的床数一样。",
            "The bridge you lowered. Retract the rails and a bed can reach the boat. Twelve circles by the berth. Twelve patients handed over by Willow."};
        else if(west::has(g,west::Fitted))p.discovery={"你已放平图里的检修桥。纸边还写着一句话。「把吊机停掉，朝船坞鸣笛。」",
            "You've lowered this bridge. A note in the margin. ‘Stop the crane and sound the siren at the quay.’"};
        break;
    case 98:
        if(g.save.bosses[1])p.discovery={"水下的声音和你在唱席听到的一模一样。岸上的人只听到两声，管道里却传来了第三声。谁按下了你接好的开关？",
            "The same note you heard in the choir. Two strokes above, a third in the pipe. Who pressed the switch you connected?"};
        break;
    case 109:
        if(east)p.discovery={"第一声警钟唤醒了这枚反装的齿轮。你已停下王冠机，可一截通往街底的独立传动轴仍在转。穗的纸条卡在里面。",
            "The first alarm engaged this reversed gear. You stopped the Crown. An independent shaft still turns below. Sui's note is caught inside."};
        break;
    case 110:
        if(cage::delivered(g)==6)
            p.discovery={"你把手递下去。指节上有人敲了一下。穗攀着你的胳膊爬上来。「这回你一直等到最后一个人。上回，你也这么答应过我哥吧？」",
                "One tap against your knuckles. Sui clambers up your arm. ‘You waited for the last one this time. You promised my brother the same thing once, didn't you?’"};
        break;
    case 115:
        if(bell::deposed(g))p.discovery={"穗把赫岚的签名摊到桌上。他说：「当年我也是坐在这里，听着他说别放水。」他从勋状底下抽出制动销。",
            "Sui lays Harlan's signed testimony on the table. ‘I sat here when I heard him plead for a halt.’ He slips a brake pin from beneath his citation."};
        break;
    case 116:
        if(lifted){
            p.lead={"「把人抬上山要用多久，你知道吗？」穗摇摇头，把西渠交接簿也摆到桌上。",
                "‘Do you know how long it takes to carry a bed up that hill?’ Sui shakes her head and adds the infirmary register."};
            p.discovery={"「九个人走山路。还有十二个躺着上了船。」赫岚一眼看见末页林画的那座山。「两条路。」他慢慢合起簿子。「我只让他们算过一条。」",
                "‘Nine up the hill. Twelve by boat.’ Harlan sees Lin's mountain on the last page. ‘Two ways.’ He closes the book. ‘I only ever had them time one.’"};
        }
        break;
    case 117:
        if(east)p.lead={"王冠机已经停了。赫岚拔下街侧独立汽箱的钥匙，一只瓷手却在里面重新上紧了发条。",
            "The Crown is silent. Harlan pulls the street engine's key. A porcelain hand inside winds the spring back up."};
        break;
    case 118:
        if(record.fixed(bell::Cam)||bell::deposed(g)||(record.passages&4))
            p.discovery={"你让最后一齿空转，代行偶停了半拍。穗接过制动销。「它要是学你挥刀呢？」你指了指铜镜。只能学会一面。",
                "You skip the last tooth. The proxy hesitates. ‘And if it copies your blade?’ Sui takes the pin. You point at the mirror. It can only follow one side."};
        break;
    case 119:
        if(record.teeth==3)
            p.clue={"穗在铁栅后压下第三齿。代行偶举起手，等了很久。它再也学不会你的下一招了。",
                "Sui caught the third tooth behind the grille. The proxy raised its hand and waited. It could no longer learn your next move."};
        else if(record.teeth>0)
            p.clue={"穗压住的齿没有滑回去。你握紧另一根轮辐，两个人一起把制动压到了底。",
                "The teeth Sui caught held fast. You gripped the opposite spoke and set the brake together."};
        if(east)p.discovery={"街侧的齿轮也停了。窗外只剩暖泵的低鸣。穗把听筒交给你。过了七次呼吸，阿荻的声音传来。「我还在。你们两个，回来吧。」",
            "The last gear stops. Only the pump hums outside. Sui hands you the receiver. Seven breaths later Adi answers. ‘Still here. Come home, both of you.’"};
        break;
    }
    return p;
}
