// Conversation and epilogue use their own wide framing. The menu hitboxes
// remain in logical 640 x 360 coordinates, as in the rest of the journal.
struct Coda:AlarmArt {
    using AlarmArt::AlarmArt;
    std::string tr(const char* zh,const char* en)const{return city::tr(g,zh,en);}
    void hearing(){
        r.clear(shadow);sky(true);flakes();window();
        beam(5,381,960,147,shadow,iron);beam(665,140,48,290,mid,copper);
        profile(723,222,true);
        r.glow(602,228,188,0xfd8251,.22f);
        for(int i=0;i<680;i++){
            float f=std::clamp((670-i)/252.f,0.f,1.f);
            r.blend(i,0,1,540,0x0a0e1e,f*.93f);
        }
        for(int i=0;i<122;i++)r.blend(0,418+i,960,1,shadow,i/134.f);
        r.rect(0,0,960,40,shadow);
        r.beginUi();JournalArt ui(r,g);
        r.text(32,8,tr("王庭   /   证物桌","COURT   /   THE EVIDENCE TABLE"),Gold);
        r.text(435,8,bell::deposed(g)?tr("供词已签","STATEMENT SIGNED"):tr("现世   /   私下对质","MATTER   /   IN PRIVATE"),Muted);
        r.text(40,52,s.scene==1?tr("铸魂师","SOULSMITH"):tr("督闸官赫岚","MARSHAL HARLAN"),Gold,2);
        r.line(40,87,360,87,0x9d6441);diamond(r,364,87,3,Gold);
        if(s.scene==0){
            wrapLines(r,40,103,302,bell::deposed(g)?
                tr("「我已签了字。那晚还有什么是你想知道的？」","“You have my signature. What else do you need from that night?”"):
                tr("「剑放下了。把你带来的东西，一件一件给我看。」","“The sword is down. Show me what you brought, one piece at a time.”"),White,3,13);
            for(int i=0;i<4;i++){
                int y=146+37*i;
                bool done=g.save.bell.hearing&bell::bit(i),lock=i==3&&(g.save.bell.hearing&7)!=7;
                std::string line=lock?tr("接线钳  ·  先核对三件证物","Pliers / Check all three items"):bell::hearingLine(g,i,0);
                ui.uiButton(39,y,322,30,line,s.selection==i);
                if(done){diamond(r,50,y+14,4,Teal);diamond(r,50,y+14,2,Ink);}
            }
        }else{
            auto line=bell::hearingLine(g,s.selection,s.scene);
            wrapLines(r,40,109,302,line,0xffebd0,10,16);
            ui.uiButton(40,268,273,27,s.scene==1?tr("E    听他说完","E    Hear him out"):tr("E    记下答复","E    Keep the answer"),true);
            if(s.selection==3&&s.scene==2)ui.txt(40,301,tr("读完供词，代行偶便有了破绽。","File this reply to expose the proxy."),Teal);
        }
        r.text(40,334,s.mark>0?tr("还有没问清的事。","A question remains."):tr("上下选择     E 继续","ARROWS   /   E    CONTINUE"),Muted);
        r.text(506,334,tr("Esc   起身离开","ESC    LEAVE"),Gold);
        r.endUi();
    }
    void horizon(int outcome){
        t=g.reducedMotion?2.4f:g.time;
        r.clear(shadow);sky(outcome!=4);flakes(outcome==1||outcome==3);
        int cx=720,cy=212;
        if(outcome==1)alarm();
        else if(outcome==2){
            for(int i=0;i<3;i++){
                int x=565+i*144;
                beam(x,119,26,375,iron,ash);beam(x-4,108,36,24,shadow,copper);
                chain(x+16,42,57,i);
                for(int j=0;j<11;j++)r.line(x+13,133+j,x+144,125+j,mid);
            }
            for(int j=0;j<39;j++){
                int y=417-((j*173+int(t*13))%370),x=677+j%7*29+int(std::cos(j*1.7f+y*.04f)*28);
                r.glow(x,y,26,Teal,.19f);diamond(r,x,y,2,Teal);
                r.line(x,y,x+3,y+14,sea);
            }
        }else{
            r.glow(cx,cy,215,outcome==4?0xffcd7b:0xd24534,.44f);
            for(int j=0;j<16;j++){
                float a=j*.3927f+.18f*t;
                int x=cx+int(std::cos(a)*121),y=cy+int(std::sin(a)*121);
                for(int u=-5;u<=5;u++)r.line(cx+u,cy,x+u,y,u==-5?ash:iron);
                r.circle(x,y,20,shadow);r.circle(x,y,16,copper);r.circle(x,y,13,mid);
                diamond(r,x,y,6,outcome==4?Teal:Gold);
            }
            for(int i=0;i<144;i++){
                float a=i*.0436332f;
                int x=cx+int(std::cos(a)*98),y=cy+int(std::sin(a)*98);
                r.circle(x,y,8,i%9==0?copper:iron);
            }
            r.circle(cx,cy,45,shadow);r.circle(cx,cy,39,copper);
            r.circle(cx,cy,34,mid);diamond(r,cx,cy,23,Gold);diamond(r,cx,cy,21,shadow);
            r.glow(cx,cy,88,Gold,.4f);
            if(outcome==3)r.playerSprite(cx,cy+33,g.player.body,-1,t,false,false);
            else for(int i=0;i<8;i++){
                float v=t*.46f+.7854f*i;
                int x=cx+int(std::cos(v)*58),y=cy+int(std::sin(v)*58);
                diamond(r,x,y,3,iceColor());r.glow(x,y,13,Teal,.52f);
            }
        }
        for(int i=0;i<664;i++)r.blend(i,0,1,540,shadow,std::clamp((661-i)/196.f,0.f,1.f)*.92f);
        for(int i=0;i<175;i++)r.blend(0,365+i,960,1,shadow,std::min(1.f,i/123.f));
        r.rect(0,0,960,36,shadow);
    }
    static constexpr C iceColor(){return 0x9cf7eb;}
    void ending(){
        int id=g.save.endingOutcome;
        if(!id)id=g.save.storyFlags[10]?2:g.save.storyFlags[11]?3:1;
        horizon(id);r.beginUi();JournalArt ui(r,g);
        std::string title=tr("第一炉余火","EMBERS"),
            text=tr("你切断传令管。街上的人等了很久，低钟没有响。初炉里的一点余热够备用泵再转一夜。天亮前，铁匠铺的门开了。门上贴着一张纸，招人修西渠。","You cut the line. People wait. The low bell never rings. The kiln can drive the spare pump for one more night. Before dawn the smithy opens. A sign on its door calls for hands to mend the west canal.");
        if(id==2){
            title=tr("门开了","THE OPEN DOOR");
            text=tr("你解开被重复了十三年的守炉誓约。最后一副空甲在门前转了半圈，像是想给后面的人让路。没人跟来。你替它把门撑了一会儿。","You release the watch from its thirteen-year oath. The last suit of armour turns at the door, making room for the next one. Nobody comes. You hold the door a moment longer.");
        }else if(id==3){
            title=tr("接班人","ON WATCH");
            text=tr("你把手按在暖泵上。它按你的心跳往外送水。值守簿的最后一栏写着「任期」。你填上一个冬天，亲手拆下王冠机里那只会把日期拨回去的轮子。","You set a hand on the pump. It carries the water out in time with your heart. Under Term you write One winter. You take out the little wheel that kept turning the date back.");
        }else if(id==4){
            title=tr("熄炉以后","A FREE WHEEL");
            text=tr("瑟拉留下的图纸缺了一笔。两张禁页拼上去，活根把回水引回暖泵。你松开手，轮子转了半圈，停了。第一滴回水落下。它自己又转了起来。","You fit the two missing pages into Sera's design. Living roots carry the return flow. You let go. Half a turn, then nothing. The first drop comes home. The wheel begins to turn by itself.");
        }
        r.text(34,7,tr("暮临城   /   东行终章","VESPER   /   EASTERN EPILOGUE"),Muted);
        r.text(40,46,title,Gold,2);r.line(40,83,306,83,ash);diamond(r,312,83,3,sun);
        wrapLines(r,40,99,300,text,White,7,15);
        std::string note;
        if(g.save.city.outcome&&bell::deposed(g))note=tr("两份亲笔供词压在一起。阿荻说，「把第三份也拿来。我要听我儿子的原话。」","Two signatures side by side. Adi asks for the third record. Her son's own words.");
        else if(g.save.city.outcome)note=tr("街侧的制动也已锁住。穗给你寄来卸下的检修楔。","The street brake holds too. Sui sends you her old wedge.");
        else if(west::has(g,west::Safe))note=tr("西渠的第一船已经靠岸。穗还在二号闸。","The first boat is safe. Sui is still at Gate Two.");
        else note=tr("下街的检修管里还有敲击声。有人在等你。","A hand keeps tapping in the service pipe below.");
        wrapLines(r,40,217,291,note,Teal,5,15);
        const char* items[]={"CONTINUE EXPLORING","BEGIN A NEW CYCLE"};
        for(int i=0;i<2;i++)ui.uiButton(135,277+i*30,370,22,items[i],g.selected==i);
        r.centered(340,tr("回车确认    旅程已保存","ENTER    /    SAVED"),Muted);
        r.endUi();
    }
};
