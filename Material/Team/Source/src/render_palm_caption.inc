    void draw(){
        r.clear(Ink);
        if(s.scene==1||s.scene==2)ink();
        else room();
        r.blend(0,0,960,53,0x060917,.94f);
        for(int j=0;j<55;j++)r.blend(0,318+j,960,1,0x090c19,j/55.f);
        r.rect(0,373,960,167,0x090c19);
        if(s.scene&&s.pulse>0&&!g.reducedMotion)r.blend(0,53,960,310,light,.25f*s.pulse);
    }
    void caption(){
        auto& value=palm::entry(s.item);
        bool answering=s.scene==1;
        auto title=w(value.title);
        txt(27,zh?12:15,title,Gold);
        if(s.returnFile)txt(53+r.textWidth(title),zh?12:15,tr("回想","Remembered"),Muted);
        uiButton(562,7,64,25,"Esc",false);
        bool water=s.shade&&(s.scene==1||s.scene==2);
        std::string where=water?tr("灵界   /   水面","Spirit   /   Water"):
            s.item==4?tr("现世   /   旧船坞","Matter   /   Boatyard"):
            tr("现世   /   暮钟旅店","Matter   /   Bell Inn");
        txt(541-r.textWidth(where),zh?12:15,where,water?Teal:Gold);
        auto voice=s.scene==0?tr("杏","Apricot"):
            s.scene==3?tr("杏和我","Both of us"):w(value.reply(s.shade).gesture);
        txt(34,250,voice,answering||s.scene==2?light:Teal);
        int n=50+r.textWidth(voice);
        ln(n,256,606,256,0x3d3444);
        if(answering){
            auto& line=palm::glyph(s.item,s.shade);
            float f=s.trace.ink[int(s.shade)]/line.length;
            box(n,255,int((606-n)*f),3,light);
            gem(606,256,3,light);
        }
        auto words=palm::caption(g,s.item,s.scene,s.shade);
        wrapLines(r,34,272,567,words,0xffe7c2,2,17);
        if(answering){
            auto alt=w(value.reply(!s.shade).gesture);
            uiButton(28,315,181,34,"Q   "+alt,false);
            uiButton(215,315,210,34,tr("按住 J   /   沿光点描画","Hold J   /   Trace with mouse"),true);
            uiButton(431,315,181,34,s.trace.guided?tr("E   停笔","E   Pause"):tr("E   自动描画","E   Guide my hand"),false);
        }else{
            std::string go=s.scene==0?tr("E   回应","E   Answer"):
                s.scene==2?tr("E   听她说","E   Listen"):
                tr("E   离开","E   Leave");
            uiButton(431,315,181,34,go,true);
            if(s.scene==0){
                std::string tip=s.group>0?tr("铜鱼把旅店的动静传到了我掌心。","Her touch travels along the brass fish."):
                    s.item<3?tr("她握着我留在床上的那只手。","She holds the hand I left behind."):
                    tr("这回，我听得见她说话。","This time I can hear every word.");
                txt(34,326,tip,Muted);
            }else if(s.scene==3&&s.returnFile)txt(34,326,tr("第一次的回答仍在手记里。","Your first answer is still in the journal."),Muted);
        }
    }
