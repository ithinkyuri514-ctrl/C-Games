#include "render_ferry_album.inc"
struct ChannelLog:JournalArt {
    const ferry::Journey& a;
    const ferry::Record& b;
    C light;
    ChannelLog(Renderer& rr,const Game& gg):JournalArt(rr,gg),a(g.investigation.trip),b(g.save.bell.river),light(a.ghost?0x8df9ea:0xffc076){}
    std::string title(int id){return w(ferry::reach(id).title);}
    void draw(){
        if(a.mode==ferry::Mode::Fold)LastWatch(r,g).paint();
        else Canal(r,g).scene();
    }
    void sheet(){
        bool final=a.queued==ferry::reaches-1&&!a.turned;
        box(0,0,640,24,0x090f20);box(0,23,640,1,0x9b6543);
        centre(320,zh?5:8,tr("一只纸船    /    ","A PAPER BOAT    /    ")+std::string(ferry::water(g,a.run())),Gold);
        for(int j=0;j<33;j++)r.blend(0,192+j,640,1,0x0b1121,j/33.f);
        box(0,225,640,135,0x0b1121);
        int id=a.queued;
        std::string heading=std::to_string(id%7+1)+"    "+title(id);
        centre(320,213,heading,Gold);
        ln(57,219,192,219,0x855c46);ln(448,219,583,219,0x855c46);
        gem(192,219,2,Gold);gem(448,219,2,Gold);
        std::string words=final?tr("风把火吹灭的时候，我听见有人沿着木板往岸边走。我一直以为那是自己离开的脚步声。",
                "When the flame went out I heard footsteps on the boards. For years I thought that was the sound of me going home."):
            w(ferry::reach(id).note);
        int top=239;
        for(auto& line:wrapped(r,505,words)){centre(320,top,line,White);top+=17;}
        if(a.browse){
            uiButton(64,287,101,33,tr("A  上一只","A  Back"),false);
            uiButton(176,287,115,33,tr("D  下一只","D  Next"),false);
        }else txt(67,zh?296:299,tr("收进航海图    +6  魂屑","Logbook     +6 shards"),Teal);
        uiButton(407,287,165,34,final?tr("Q   回头看","Q   Look back"):a.browse?tr("E   航海图","E   Chart"):tr("E   继续行船","E   Sail on"),true);
        if(!a.browse)centre(320,337,tr("靠岸前，随时按 M 重读纸船里的信","M   Read your paper boats on the river"),Muted);
    }
    void map(){
        int done=b.passed[a.run()],which=a.cursor,id=ferry::first(a.run())+std::min(which,6);
        frame(tr("引灯暗河  /  ","UNDERCURRENT  /  ")+std::string(ferry::water(g,a.run())),tr("M     继续","M     Back"));
        centre(320,70,tr("每次过闸自动记下航程。可以从已开的闸口重新出发。","Each lock saves the voyage. Sail from any open lock."),Muted);
        ln(78,124,554,124,0x915f40);
        for(int k=0;k<7;k++){
            int u=69+k*73,n=ferry::first(a.run())+k;
            bool open=k<=done,sel=k==which;
            C stroke=sel?Gold:open?Teal:0x3e4352;
            box(u,96,64,55,stroke);box(u+1,97,62,53,k==a.slot()?0x293b4a:sel?0x37262c:0x101b28);
            if(k==a.slot())gem(u+32,96,4,Gold);
            centre(u+32,107,std::to_string(k+1),stroke);
            if(b.seen(n)){
                ln(u+21,132,u+42,132,Gold);ln(u+21,132,u+26,137,Gold);ln(u+42,132,u+37,137,Gold);
                box(u+26,136,12,2,Gold);gem(u+31,130,3,Gold);
            }else gem(u+32,133,4,k<done?Teal:0x46515c);
        }
        std::string name=which<7?title(id):which==7?tr("回到原来的地下码头","Return to the starting quay"):tr("越过水道，在东岸下船","Sail to the far bank");
        centre(320,163,name,Gold);
        std::string note;
        if(which<7)note=b.seen(id)?tr("纸船已收好","Paper boat recovered"):tr("灵界有一只纸船，靠近它展开。","Swim close to the folded paper in Spirit.");
        else note=tr("上岸不会改变已点亮的复活点。","Your forge will stay where it was.");
        centre(320,186,note,White);
        if(which<7)centre(320,205,tr("R  从这道闸重新来过","R  Restart here"),Muted);
        uiButton(73,223,226,34,tr("Q   重读纸船","Q   Read paper boat"),which<7&&b.seen(id));
        uiButton(338,223,226,34,which==a.slot()?tr("E   继续","E   Resume"):tr("E   从这里启航","E   Sail from here"),which<7);
        uiButton(73,278,226,34,tr("原码头上岸","Near bank"),which==7);
        uiButton(338,278,226,34,done==7?tr("穿过水门去东岸","Far bank"):tr("东岸水门未开","Far gate closed"),which==8);
    }
    void arrival(){
        bool live=a.mode==ferry::Mode::Land;
        frame(live?ferry::water(g,a.run()):tr("船进水了","TAKING WATER"),tr("M   航海图","M   Chart"));
        int q=0;
        for(int j=0;j<7;j++)q+=b.seen(ferry::first(a.run())+j);
        centre(320,90,live?tr("水门已开","The water gate is open"):tr("铜鱼把你带回上一个避风处。","The fish brought you back to the last mooring."),Gold);
        std::string msg=live?ferry::account(g,a.run()):tr("已带出的纸船还在。已经击败的敌人也不会回来。",
            "The notes are dry. Defeated creatures stay gone.");
        int y=127;
        for(auto& line:wrapped(r,477,msg)){centre(320,y,line,White);y+=17;}
        if(live){
            centre(320,177,ferry::gift(g,b.stars()),Teal);
            centre(320,211,tr("本段纸船   ","Paper boats   ")+std::to_string(q)+" / 7",Gold);
            if(a.rebound)centre(320,233,tr("+36  魂屑","+36  Shards"),Muted);
        }else centre(320,196,tr("K 能挡回飞矢。浪会同时穿过两界，乘船时用空格跃过。","K returns fire. Waves cross both worlds. Space jumps the boat."),Muted);
        uiButton(93,271,207,39,live?tr("驶往东岸","Far bank"):tr("重新出发","Try again"),!a.cursor);
        uiButton(340,271,207,39,tr("原码头上岸","Near bank"),a.cursor);
    }
    void display(){
        using M=ferry::Mode;
        if(a.mode==M::Chart){map();return;}
        if(a.mode==M::Fold){sheet();return;}
        if(a.mode!=M::Row){arrival();return;}
        r.blend(0,0,640,33,0x080d18,.94f);
        box(0,32,640,1,a.ghost?0x355967:0x614434);
        gem(12,17,4,light);
        txt(23,zh?10:13,a.ghost?tr("Q   灵界","Q   SPIRIT"):tr("Q   物质界","Q   MATTER"),light);
        for(int i=0;i<6;i++){
            gem(108+i*12,16,5,0x59363c);gem(108+i*12,16,4,i<a.hp?0xed6652:0x222134);
            if(i<a.hp)gem(107+i*12,15,1,0xffda9d);
        }
        centre(322,zh?9:13,std::to_string(a.slot()+1)+" / 7     "+title(a.id),White);
        txt(454,zh?10:13,b.seen(a.id)?tr("已拾取纸船","Recorded"):tr("寻找纸船","Paper boat"),b.seen(a.id)?Gold:Muted);
        uiButton(552,4,82,24,tr("M 航海图","M Chart"),false);
        if(a.boss()&&a.enemies[0].live()){
            auto& e=a.enemies[0];
            r.blend(177,35,286,24,Ink,.82f);
            centre(320,zh?36:39,std::string(ferry::adversary(g,a.run()))+"    "+(e.ghost?tr("灵界","SPIRIT"):tr("物质界","MATTER")),e.ghost?Teal:Gold);
            for(int k=0;k<3;k++){
                int life=std::clamp(e.hp*3-k*e.limit,0,e.limit);
                box(187+k*89,53,86,3,0x684851);box(187+k*89,53,86*life/e.limit,3,e.ghost?Teal:0xff7055);
            }
        }
        r.blend(0,302,640,58,Ink,.95f);box(0,302,640,1,0x68563c);
        centre(320,zh?308:310,ferry::notice(g),light);
        std::string row=a.ghost?tr("WASD 游动    Shift 加速    J 击发    K 反射","WASD swim   Shift sprint   J fire   K parry"):
            tr("A D 划船    空格 跃浪    J 鱼叉    K 反射","A D row   Space leap   J harpoon   K parry");
        centre(283,zh?335:337,row,White);
        box(494,335,88,9,0x29394b);box(495,336,int(86*(1-a.reset/1.57f)),7,a.streak==3?Gold:Teal);
        txt(595,zh?333:336,"K",a.reset>0?Muted:White);
    }
};
