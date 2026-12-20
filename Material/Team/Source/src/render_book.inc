    void fieldGuide(){
        using namespace wild;
        const auto& book=g.logbook;
        int k=std::clamp(book.selected,0,entries-1);
        auto logged=[&](int i){return (g.save.sighted&(uint64_t(1)<<i))!=0;};
        auto killed=[&](int i){return (g.save.vanquished&(uint64_t(1)<<i))!=0;};
        int known=0,slain=0;
        for(int n=0;n<entries;n++){known+=logged(n);slain+=killed(n);}
        frame(tr("异兽志   /   纸页与兽痕","Bestiary   /   Paper and tracks"),
            std::to_string(known)+" / "+std::to_string(entries));
        auto sample=[&](int id){
            Enemy foe;
            foe.kind=id<9?id:id<ordinary?0:10+id-ordinary;
            if(id>=9&&id<ordinary)foe.breed=id-9;
            foe.facing=1;foe.hp=foe.maxHp=100;foe.id=id;
            return foe;
        };
        Renderer paper(176,112);
        auto portrait=[&](int id,int left,int top,int w,int height){
            // Draw the actual animated actor into a transparent miniature.
            // Fit solid pixels first, so a breathing aura never resizes a card.
            std::fill(paper.pixels.begin(),paper.pixels.end(),0u);
            auto foe=sample(id);
            if(foe.breed>=0)wildSprite(paper,83,100,foe,g.time,1,g.spirit);
            else paper.enemySprite(83,100,foe,g.time,g.spirit);
            int x0=paper.width,y0=paper.height,x1=-1,y1=-1;
            for(int j=0;j<paper.height;j++)for(int i=0;i<paper.width;i++){
                if((paper.pixels[j*paper.width+i]>>24)<220u)continue;
                x0=std::min(x0,i);y0=std::min(y0,j);
                x1=std::max(x1,i);y1=std::max(y1,j);
            }
            if(x1<x0)return;
            int sw=x1-x0+1,sh=y1-y0+1;
            float scale=std::min(float(w)/sw,float(height)/sh);
            if(scale>1)scale=std::min(3.f,std::floor(scale));
            int dw=std::max(1,int(sw*scale)),dh=std::max(1,int(sh*scale));
            int ox=left+(w-dw)/2,oy=top+(height-dh)/2;
            for(int j=0;j<dh;j++)for(int i=0;i<dw;i++){
                int a=x0+i*sw/dw,v=y0+j*sh/dh;
                int ex=std::max(a+1,x0+(i+1)*sw/dw),ey=std::max(v+1,y0+(j+1)*sh/dh);
                int sr=0,sg=0,sb=0,weight=0,peak=0;
                C brightest=0;
                for(int y=v;y<ey;y++)for(int x=a;x<ex;x++){
                    C c=paper.pixels[y*paper.width+x];int alpha=int(c>>24);
                    if(alpha<126)continue;
                    int red=(c>>16)&255,green=(c>>8)&255,blue=c&255;
                    sr+=red;sg+=green;sb+=blue;weight++;
                    if(red+green+blue>peak){peak=red+green+blue;brightest=c;}
                }
                if(!weight)continue;
                C avg=(sr/weight<<16)|(sg/weight<<8)|(sb/weight);
                r.pixel(ox+i,oy+j,mix(avg,brightest,.42f));
            }
        };
        for(int i=0;i<entries;i++){
            int a=54+i%8*32,b=74+i/8*31;
            bool select=k==i;
            C c=select?Gold:i>=ordinary?0x9b5471:0x3d5160;
            box(a,b,30,29,select?0x453334:logged(i)?0x1a2a39:0x121c29);box(a,b,30,1,c);
            if(logged(i)){
                portrait(i,a+2,b+2,26,24);
                if(killed(i))gem(a+25,b+25,2,Teal);
            }else{
                gem(a+15,b+14,7,select?0x85624a:0x283648);
                gem(a+15,b+14,6,0x111b2a);txt(a+13,b+11,"?",select?Gold:0x485973);
            }
        }
        uiButton(55,297,119,20,tr("<  上一页","<  Previous"),false);
        uiButton(183,297,119,20,tr("下一页  >","Next  >"),false);
        int x=322;
        const auto& article=notes(k);
        int knot=k>=9&&k<ordinary?thread(k-9):-1;
        if(knot>=0&&book.threadPage&&logged(k)){
            auto& two=pairAt(knot);
            centre(450,70,w(two.name),Gold);
            for(int side:{0,1}){
                int a=x+side*137,id=9+int(side?two.echo:two.living);
                C tint=side?Teal:Gold;
                box(a,85,121,76,0x0f1927);
                box(a,85,121,1,tint);box(a,160,121,1,0x3b4962);
                r.glow(a+60,119,38,tint,.15f);
                centre(a+60,90,side?tr("灵界","Spirit"):tr("物质界","Matter"),tint);
                if(logged(id))portrait(id,a+28,104,65,53);
                else {gem(a+61,128,12,0x304457);gem(a+61,128,11,Ink);centre(a+61,124,"?",tint);}
                centre(a+60,165,logged(id)?clipped(r,w(notes(id).name),117):tr("尚未照面","Not seen"),logged(id)?White:Muted);
            }
            for(int j=-1;j<=1;j++){
                ln(440,120+j*3,462,120-j*3,j?Teal:Gold);
                gem(451,120,3,Ink);gem(451,120,2,White);
            }
            bool both=logged(9+two.living)&&logged(9+two.echo);
            wrapLines(r,x,183,257,both?w(two.record):tr("王庭以红线把野兽和亡魂缝在一起。找到头顶有金青双结的异兽，换界认出另一半。","The court bound beasts to dead names. Find a creature bearing a gold and blue knot. Shift near it to identify its other half."),White,4,13);
            ln(x,240,579,240,0x41414a);
            wrapLines(r,x,246,257,tr("双结发亮时按 Q 打断。1.6 秒内首击伤害 ×1.5，回 8 魂能。两种形态共用生命。","Q at the bright knot to parry. Hit within 1.6s for 1.5x damage and 8 SP. Both forms share HP."),Teal,3,12);
            uiButton(x,286,257,27,tr("F   返回异兽志","F   Back to field notes"),false);
            return;
        }
        if(!logged(k)){
            sigil(r,450,133,k,0x5e5461,45);
            centre(450,189,tr("未曾照面","Still at large"),Muted);
            wrapLines(r,x,216,255,tr("靠近异兽会记下招式与破绽。初次击败能取一份样本。","Approach creatures to learn their attacks. Your first victory yields a sample."),White,4);
            centre(451,291,tr("已击败   ","Defeated   ")+std::to_string(slain)+" / "+std::to_string(entries),Teal);
            return;
        }
        bool boss=k>=ordinary;
        box(x,69,257,83,0x101a29);
        r.glow(x+46,112,43,boss?0xbd6168:0x6e9fad,.18f);
        portrait(k,x+3,72,88,72);
        ln(x+11,146,x+83,146,0x635442);
        txt(x+96,79,clipped(r,w(article.name),162),Gold);
        txt(x+96,102,boss?w(signature(k-ordinary)):tr("野外生灵","Wild creature"),boss?0xf59183:Teal);
        std::string loot=tr("掉落  ","Drop  ")+pack::name(g,pack::Group::Goods,article.drop);
        txt(x+96,124,clipped(r,loot,161),killed(k)?Teal:Muted);
        wrapLines(r,x,163,255,w(article.lore),White,4,13);
        ln(x,222,579,222,0x41414a);
        wrapLines(r,x,231,255,w(article.tactic),0xe3c297,4,13);
        if(boss)wrapLines(r,x,287,257,tr("红圈出现时，换界后在圈旁攻击可截断。","Shift and strike near the red seal to interrupt."),Teal,2,13);
        else if(knot>=0)uiButton(x,286,257,27,tr("F   查看双生缝线","F   Read the twin bond"),true);
        else txt(x,291,killed(k)?tr("样本已取得","Sample collected"):tr("初次击败可取样","First kill grants a sample"),Teal);
    }
    void danger(const Enemy&e){
        if(city::arms::running(e)){
            using namespace city::arms;
            float age=e.phase==1?-e.timer:e.actionTime;
            bool second=age>=interval,shade=e.stampSpirit!=second;
            std::string line=w(city::arms::name(e.kind-13))+(second?"    II   ":"    I   ")+
                (shade?tr("灵界","SPIRIT"):tr("现世","MATTER"));
            C c=shade?0x75e6dd:0xffb962;
            int size=r.textWidth(line)+26;
            r.blend(337-size/2,37,size,21,Ink,.86f);
            centre(337,zh?40:43,line,c);
            float amount=age<0?-age/warning:second?(finish-age)/travel:1-age/interval;
            box(337-size/2,56,int(size*std::clamp(amount,0.f,1.f)),2,c);
            return;
        }
        auto& s=e.rite;
        if(!s.active&&e.kind==24&&city::brake::fitted(g)){
            std::string line=city::brake::cue(g,e);
            int size=r.textWidth(line)+25;
            bool go=city::brake::safe(g,e)||g.save.bell.teeth==3;
            r.blend(337-size/2,36,size,21,Ink,.88f);
            centre(337,zh?39:42,line,go?Teal:Gold);
            float n=g.save.bell.teeth+g.route.brake.travel/city::brake::stroke;
            for(int j=0;j<3;j++){
                box(219+j*80,54,76,3,0x333041);
                box(219+j*80,54,int(76*std::clamp(n-j,0.f,1.f)),3,n>=j+1?Teal:Gold);
            }
            return;
        }
        if(!s.active){
            if(e.kind<wake::firstBoss||!wake::active(g))return;
            if(e.phase!=1)return;
            std::string line=w(wake::move(e).title);
            int size=r.textWidth(line)+22;
            r.blend(337-size/2,37,size,19,Ink,.77f);
            centre(337,zh?40:43,line,e.phase==1?0xff9b85:Teal);return;
        }
        std::string msg=w(wild::signature(e.kind-10));
        if(s.elapsed<1.24f){
            if(s.spirit!=g.spirit)msg+=tr("    Q 换界破印","   Q  Shift");
            else if(std::abs(g.player.x-s.seal)>69||std::abs(g.player.y-s.y)>72)msg+=tr("    靠近阵眼","   Reach the seal");
            else msg+=tr("    J / K  截断","   J / K  Sever");
        }else msg+=tr("   避开亮线","   Dodge lit lines");
        int size=r.textWidth(msg)+25,a=337-size/2;
        bool can=g.spirit==s.spirit&&s.elapsed<1.24f;
        C tint=can?Teal:0xff9b85;
        r.blend(a,37,size,21,Ink,.84f);
        centre(337,zh?40:43,msg,tint);
        if(s.elapsed<1.24f)box(a,56,int(size*(1-s.elapsed/1.24f)),2,tint);
    }
