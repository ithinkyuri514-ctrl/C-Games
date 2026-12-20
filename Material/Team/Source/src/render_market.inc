// Gui has her own outline, a reed fan and a porcelain-blue apron.
// A mended keepsake hangs on its cord in both scales of the drawing.
struct MarketArt:JournalArt {
    MarketArt(Renderer& rr,const Game& gg):JournalArt(rr,gg){}
    void relic(int x,int y,int id,int scale,bool fixed){
        Figure f{r,x,y,scale,1};
        C rust=0x83503d,ochre=0xc58952,linen=0xffdda0,enamel=0x6899a1;
        C glint=fixed?(g.spirit?Teal:Gold):rust;
        if(id==0){
            for(int j=0;j<6;j++){
                int w=7+j;
                f.patch(-w,j,2*w+1,1,j==5?linen:j==0?Ink:j==2?rust:ochre);
                f.pin(-w+1,j,glint);f.pin(w-2,j,rust);
            }
            f.patch(-2,6,2,12,rust);f.patch(-2,15,7,2,0xbf543f);
            for(int i=0;i<9;i++)f.patch(-9+i,i+6,8-i,1,i%4?linen:0xd7a064);
            if(fixed){
                for(int i=0;i<8;i++)f.patch(0,i+6,8-i,1,i<3?enamel:linen);
                f.bead(4,3,2,2,glint);f.bead(5,4,1,1,rust);
                f.thread(10,5,14,9,ochre);
            }else f.patch(3,1,4,4,Ink);
        }else if(id==1){
            f.bead(0,16,2,2,linen);f.bead(0,16,1,1,Ink);
            f.bead(0,9,6,6,rust);
            for(int i=0;i<12;i++){
                int a=4+i*i/30;
                f.patch(-a,13-i,2*a+1,1,i%6?ochre:rust);
                f.patch(-a+1,13-i,2,1,linen);
            }
            f.patch(-9,2,19,2,linen);f.patch(-9,1,19,1,rust);
            f.bead(0,2,7,1,Ink);if(fixed)f.bead(1,1,2,2,glint);
            f.pin(0,10,linen);f.jewel(0,8,enamel);
        }else if(id==2){
            f.bead(-1,5,9,4,0xa33e46);f.bead(-6,7,4,4,0xde694f);
            f.patch(2,5,6,7,0x933247);f.patch(1,11,8,1,linen);
            f.patch(-8,1,16,2,rust);f.patch(-9,2,18,1,ochre);
            for(int a=-7;a<=6;a+=2)f.pin(a,3+(a+7)%3,glint);
            f.thread(-7,10,-4,6,linen);f.thread(-7,7,-3,9,linen);
            f.patch(1,6,4,1,linen);f.patch(0,8,5,1,linen);
            if(fixed)f.thread(6,11,0,16,glint);
        }else if(id==3){
            f.bead(0,8,4,4,ochre);f.bead(0,8,2,2,Ink);
            for(int d:{-1,1}){
                int len=(fixed||d==1)?10:6;
                f.thread(3*d,8,d*len,8,linen);f.thread(3*d,7,d*len,7,rust);
                if(len==10){
                    f.thread(10*d,8,10*d,8-5*d,ochre);
                    f.thread(7*d,8,7*d,8-3*d,d==1?ochre:glint);
                }
            }
            f.pin(2,12,linen);f.pin(-3,11,linen);
        }else if(id==4){
            f.bead(0,8,10,9,rust);f.bead(0,8,9,8,linen);
            f.bead(0,8,8,7,0x315478);f.bead(-2,10,5,4,enamel);
            f.thread(-6,8,-1,13,White);f.thread(-5,6,2,13,White);
            f.thread(4,15,1,9,glint);f.thread(1,9,4,7,glint);
            f.thread(4,7,-1,1,glint);f.thread(1,9,-8,5,glint);
            if(fixed)f.jewel(5,10,Teal);
        }else{
            for(int i=0;i<13;i++){
                int cut=i%3;
                f.patch(-9,i+2,8+cut,1,i%6?linen:ochre);
                if(fixed)f.patch(-1+cut,i+2,11-cut,1,i%6?linen:ochre);
                f.pin(-1+cut,i+2,glint);
            }
            f.patch(-7,4,1,8,rust);f.pin(-6,13,Ink);
            if(fixed){
                f.patch(8,4,1,8,rust);f.thread(-5,7,6,7,0x804238);
                f.patch(-3,6,8,1,0x9f5140);f.patch(0,8,1,5,0x78394c);
                f.thread(1,11,4,9,0xa8533f);
            }
        }
        if(fixed)r.glow(x,y-9*scale,15*scale,glint,.2f);
    }
    void stall(int x,int y){
        // Mobile counter was fitted around the old chair.
        auto color=g.spirit?Teal:Gold;
        if(g.spirit){
            absentChair(r,x-12,y,g.time);
            keeper(x-12,y+1,1);
            box(x+1,y-14,28,4,0x29516a);
            for(int i=0;i<3;i++){
                int a=x+4+i*10;
                ln(a,y-10,a-2,y,0x68a39f);
                ln(a-1,y-14,a+3,y-14,Teal);
            }
            for(int d:{-1,1}){
                ln(x-5,y-52,x-5+d*30,y-43,0x699ea6);
                ln(x-5+d*30,y-43,x-5+d*33,y-36,0x69769a);
                for(int j=0;j<30;j+=5){
                    int u=x-5+d*j,v=y-51+j/3;
                    ln(u,v,u+d*3,v+7,0x38717c);r.pixel(u+d*3,v+7,Teal);
                }
            }
            relic(x+16,y-15,0,1,(g.save.funerals.repaired&1)!=0);
        }else{
            peddler(x-14,y);
            for(int d:{-31,19}){
                box(x+d,y-47,3,47,0x493239);box(x+d+1,y-43,1,42,0x836044);
                ln(x+d,y-6,x+d-4,y-1,0xb57649);
            }
            for(int j=-35;j<26;j++){
                int v=y-51-((j+5)*(j+5))/245;
                C c=((j+35)/8)%2?0x703942:0x996144;
                box(x+j,v,1,8+(j+35)%8/3,c);r.pixel(x+j,v,0xe1b478);
                r.pixel(x+j,v+8+(j+35)%8/3,0xf0bf81);
            }
            box(x+1,y-16,26,16,0x44303a);box(x+3,y-15,22,11,0x693e37);
            box(x-1,y-19,30,4,0x986445);ln(x,y-19,x+27,y-19,0xe2ae6a);
            box(x+11,y-14,5,6,Gold);r.pixel(x+13,y-12,Ink);box(x+13,y-11,1,2,Ink);
            if(g.save.funerals.repaired&1)relic(x+13,y-19,0,1,true);
            else{
                box(x+4,y-26,7,7,0x5a8487);box(x+6,y-29,3,4,0xc7dfac);
                gem(x+19,y-24,4,Teal);r.pixel(x+18,y-26,White);
            }
        }
        for(int k=0;k<market::count;k++){
            int a=x-27+k*9,b=y-40+std::abs(3-k);
            if(g.save.funerals.returned&(1<<k)){
                ln(a,b-7,a,b,color);gem(a,b,2,color);r.pixel(a,b,White);
                r.glow(a,b,9,color,.3f);
            }else if(g.save.funerals.stubs&(1<<k)){
                box(a-1,b-4,3,5,0xb38861);r.pixel(a,b-2,Ink);
            }
        }
    }
    void tickets(){
        using market::Stage;
        int k=std::clamp(g.selected,0,market::count-1);
        auto s=market::stage(g,k);
        const auto& a=market::token(k);
        int count=market::returned(g);
        const bool fixed=s==Stage::Fixed||s==Stage::Home;
        auto color=g.spirit?Teal:Gold;
        r.panel(54,48,532,280,g.spirit?tr("桂婆的旧摊   /   柜台下的台阶","Gui's stall   /   Under the Counter"):
            tr("玛拉的修补台   /   柜台下的台阶","Mara's workbench   /   Under the Counter"));
        closeButton(r,560,56);
        uiButton(405,53,147,22,g.spirit?tr("Q  找玛拉","Q  Visit Mara"):tr("Q  找桂婆","Q  Visit Gui"),false);
        txt(70,86,tr("已归还    ","Returned   ")+std::to_string(count)+" / 6",color);
        for(int i=0;i<market::count;i++){
            auto state=market::stage(g,i);
            int v=112+i*29;
            bool select=i==k;
            C c=state==Stage::Home?Teal:state==Stage::Fixed?Gold:state==Stage::Known?0xe58b69:0x5d6a80;
            box(70,v,161,27,select?g.spirit?0x25424d:0x413533:0x152430);
            box(70,v,2,27,select?color:c);
            gem(83,v+13,4,c);
            if(state==Stage::Lost||state==Stage::Known)gem(83,v+13,state==Stage::Lost?3:2,Ink);
            if(state==Stage::Home)ln(80,v+13,84,v+14,Ink);
            txt(95,v+(zh?7:10),w(market::token(i).name),select?White:state==Stage::Lost?Muted:c);
            if(state==Stage::Home){ln(214,v+13,216,v+15,Teal);ln(216,v+15,221,v+10,Teal);}
        }
        ln(240,88,240,282,0x405053);
        for(int j=-30;j<=30;j++){
            int top=121-int(std::sqrt(float(900-j*j)));
            box(281+j,top,1,158-top,0x192a38);r.pixel(281+j,top,0x665448);
        }
        r.glow(281,126,32,color,.15f);
        if(g.spirit)keeper(278,160,2);
        else peddler(279,159,2);
        r.glow(352,125,35,0xb38249,.19f);relic(350,141,k,2,fixed);
        ln(323,147,376,147,0x785244);ln(326,150,374,150,0x443745);
        txt(390,96,w(a.name),Gold);
        txt(390,119,s==Stage::Home?tr("已修复  /  来历已明","Repaired  /  Identified"):
            s==Stage::Fixed?tr("已修复  /  等待辨认","Repaired  /  Show Gui"):
            s==Stage::Known?tr("拓印在手  /  待修复","Rubbing  /  Needs repair"):
            tr("未认领","Unclaimed"),s==Stage::Home?Teal:Muted);
        ln(251,161,564,161,0x494048);
        auto line=g.spirit?(s==Stage::Home?a.answer:a.request):fixed?a.mended:a.work;
        std::string story=w(line);
        if(!g.spirit&&s==Stage::Home&&k==5)
            story=count==market::count?tr("玛拉顺着旧图，摸到了柜台底下的暗闩。门外，六级台阶一直通向水边。「娘从前就坐在最上面这一级等我。」",
                "Mara follows the chart to a latch. Six steps to the water. ‘Mum used to wait for me on the top one.’"):
                tr("玛拉蹲在柜台下，指头一寸寸划过老木板。「进门到上车，中间那段路，我一直记不起来。」",
                "Mara feels along the boards. ‘I never could remember how I got from the shop to the tram.’");
        wrapLines(r,252,172,315,story,White,5,14);
        PackArt icons(r,g);
        if(!fixed){
            int n=g.save.bag.stock[a.material];
            icons.thing(263,258,a.material);
            std::string need=pack::name(g,pack::Group::Goods,a.material)+"  "+std::to_string(n)+" / "+std::to_string(a.quantity);
            txt(282,zh?252:255,need,n>=a.quantity?Teal:Gold);
            if(s==Stage::Known)txt(451,zh?252:255,tr("F   追踪材料","F   Track supply"),Teal);
        }else{
            icons.thing(263,258,a.reward);
            txt(281,zh?252:255,(s==Stage::Home?tr("已收下   ","Received  "):tr("谢礼   ","Gift   "))+pack::name(g,pack::Group::Goods,a.reward)+" ×"+std::to_string(a.amount),Teal);
        }
        std::string effect=count==market::count?tr("喝药时恢复 16 魂能","Flasks give 16 energy"):
            count>=3?tr("六件 · 药瓶回魂能","6   Flasks give energy"):tr("三件 · 货物八折","3   Save 20% in shop");
        txt(385,zh?140:142,effect,count==market::count?Teal:0xe1b075);
        if(g.spirit)centre(147,zh?302:305,tr("E / Esc  离开旧摊","E / Esc   Leave"),Muted);
        else uiButton(64,294,203,28,tr("Tab   看看货架","Tab   Stock"),false);
        if(s==Stage::Home)centre(415,zh?294:297,tr("辨认完成    E 离开","Identified    E to leave"),Teal);
        else if(g.spirit&&s==Stage::Lost)uiButton(272,283,296,34,tr("回车    拓下旧物","Enter    Take rubbing"),true);
        else if(!g.spirit&&s==Stage::Known){
            if(g.save.bag.stock[a.material]<a.quantity)
                uiButton(272,283,296,34,tr("材料不足    F  追踪","Short of supplies    F to track"),false);
            else uiButton(272,283,296,34,tr("回车    交出材料，请玛拉修补","Enter    Spend supplies to repair"),true);
        }else if(g.spirit&&s==Stage::Fixed)uiButton(272,283,296,34,tr("回车    把修好的样子给桂婆看","Enter    Show Gui the repair"),true);
        else uiButton(272,283,296,34,g.spirit?tr("Q    找玛拉修补","Q    Visit Mara's workbench"):
            s==Stage::Fixed?tr("Q    回去让桂婆辨认","Q    Return to Gui"):tr("Q    向桂婆打听","Q    Ask Gui"),true);
    }
};
