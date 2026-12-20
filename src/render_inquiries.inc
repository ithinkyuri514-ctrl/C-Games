// A portrait is a window onto the current occupant of this place. Even
// the etched surround changes when the player looks across the Veil.
struct InterviewArt:JournalArt {
    const int id;
    const bool echo,after;
    const float t;
    const C fire,frame,body,slate;
    explicit InterviewArt(Renderer& canvas,const Game& game):
        InterviewArt(canvas,game,std::clamp(game.npcId,0,15)%8,game.spirit){}
    InterviewArt(Renderer& canvas,const Game& game,int person,bool side):
        JournalArt(canvas,game),id(person),echo(side),
        after(id==8?market::returned(g)==market::count:(g.save.funerals.relayed&(1<<id))!=0),t(game.reducedMotion?3.f:game.time),
        fire(echo?0x8de4dc:0xffca81),frame(echo?0x426780:0x946144),
        body(echo?0x0d152c:0x131822),slate(echo?0x1c2b4b:0x272435){}
    void window(bool sitting,const std::string& words={}){
        int x=96,y=270;
        box(42,104,109,177,Ink);
        for(int n=-51;n<=51;n++){
            int z=156-int(std::sqrt(51*51-n*n)*.89f);
            box(x+n,z,1,119+156-z,frame);
            if(std::abs(n)<=48){
                box(x+n,z+4,1,271-z,slate);
                r.pixel(x+n,z+2,Ink);
                r.pixel(x+n,z+6,mix(frame,Ink,.55f));
            }
            if(n%9==0)gem(x+n,z+1,1,fire);
        }
        for(int d:{-1,1}){
            int b=x+d*48;
            ln(b,151,b,274,frame);
            for(int h:{154,244,265}){
                box(b-3,h,7,4,Ink);ln(b-3,h+1,b+3,h+1,frame);gem(b,h+3,1,fire);
            }
            ln(x,115,b,151,Ink);
        }
        gem(x,112,7,Ink);gem(x,112,5,frame);gem(x,112,2,fire);
        const C trim=mix(slate,frame,.47f);
        if(id==0||id==2||id==7||id==8){
            for(int j=0;j<4;j++){
                int a=163+j*29;
                for(int k=0;k<17;k++){
                    int u=54+k*5,h=5+hash(j,k)%16;
                    box(u,a-h,4,h,hash(j+id,k)%4==1?trim:Ink);
                    box(u,a-h+2,3,1,slate);r.pixel(u+1,a-3,trim);
                }
                ln(53,a,139,a,trim);ln(53,a+1,139,a+1,Ink);
            }
        }else if(id==1||id==5){
            for(int d:{-1,1}){
                int u=x+26*d;
                for(int j=0;j<17;j++){
                    box(u-2,135+8*j,5,6,trim);box(u-1,136+8*j,3,4,Ink);
                    box(u,139+8*j,1,5,frame);
                }
                for(int j=0;j<18;j++){
                    int w=7+j*j/45;
                    box(u-w,179+j,2*w+1,1,trim);box(u-w+2,179+j,2*w-3,1,Ink);
                }
                box(u-15,197,31,2,trim);gem(u,201,3,frame);
            }
        }else{
            for(int k=0;k<6;k++){
                int u=x+((k%2)?1:-1)*(19+k*4);
                for(int j=0;j<117;j++){
                    int a=u+int(3*std::sin(.1f*j+k));
                    r.pixel(a,149+j,trim);
                    if(j%18==k){
                        ln(a,j+149,a+3,j+144,trim);gem(a+3,j+144,2,frame);
                    }
                }
            }
            for(int j=0;j<14;j++)box(x-34+int(hash(j,4)%46),234+j*3,6+int(hash(77,j)%13),1,frame);
        }
        r.glow(x,186,62,echo?0x55cbc3:0xffad5d,.17f);
        for(int j=0;j<26;j++){
            int a=x+int(hash(7,j)%79)-39,z=263-(int(t*8)+j*17)%114;
            r.pixel(a,z,j%5?frame:fire);
        }
        // Never borrow a living portrait as a stand-in for a memory.
        sitForInterview(r,g,id,x,y,t,echo,sitting,words);
        for(int k=0;k<3;k++)box(46+k,270+2*k,101-2*k,2,k==1?frame:Ink);
        if(after||((g.save.funerals.heard>>id)&1)){
            C thread=after?Teal:0xf99072;
            for(int j=-48;j<=48;j++)r.pixel(x+j,269-int(3*std::cos(j*.13f+t)),thread);
            gem(96,268,6,Ink);gem(96,268,4,thread);
            if(!after)gem(96,268,2,Ink);
        }
    }
    void cameo(const std::string& line){
        window(false,line);
        box(42,280,109,38,slate);ln(42,280,150,280,frame);
        centre(96,zh?284:287,echo?tr("灵魂界","SPIRIT"):tr("物质界","MATTER"),fire);
        centre(96,zh?300:303,g.canShift()?tr("Q  换界","Q   SHIFT"):tr("位置受阻","OBSTRUCTED"),White);
    }
    void draw(){
        auto view=dialogueView(g);
        box(25,62,590,266,Ink);box(27,64,586,262,frame);box(28,65,584,260,body);
        box(31,68,578,29,slate);ln(31,97,608,97,frame);
        for(int d:{0,1})for(int u:{0,1}){
            int x=d?612:27,y=u?325:64;
            gem(x,y,4,Ink);gem(x,y,3,frame);gem(x,y,1,fire);
        }
        gem(45,82,6,Ink);gem(45,82,4,fire);gem(45,82,2,slate);
        txt(61,zh?76:79,clipped(r,view.speaker,327),fire);
        closeButton(r,589,78);
        std::string state=after?tr("回信已送达","DELIVERED"):
            veil::absent(g,id)?((g.save.funerals.heard>>id)&1?tr("等待转交","IN YOUR KEEPING"):tr("可记下线索","A CLUE TO CARRY")):
            ((g.save.funerals.heard>>id)&1?tr("可转交口信","READY TO DELIVER"):"");
        txt(568-r.textWidth(state),zh?76:79,state,after?Teal:Gold);
        cameo(view.text);
        txt(166,104,clipped(r,view.title,420),fire);
        auto lines=wrapped(r,424,view.text);
        int rowHeight=zh?14:12;
        int start=125;
        if(lines.size()>=7){start=121;rowHeight=zh?13:11;}
        for(const auto& s:lines){txt(166,start,s,White);start+=rowHeight;}
        int count=int(view.options.size());
        for(int k=0;k<count;k++){
            int y=216+k*(count>5?18:22),h=count>5?17:19;
            bool focus=g.selected==k;
            bool mail=(g.npcId>=8&&k==0&&count==2)||
                 (g.npcId<8&&g.dialogueNode==0&&((g.save.funerals.heard&~g.save.funerals.relayed)&(1<<id))&&k==count-2);
            C accent=mail?Teal:fire;
            box(166,y,425,h,focus?mix(slate,accent,.19f):mix(body,slate,.55f));
            box(166,y,2,h,focus?accent:mail?Teal:slate);
            if(focus||mail){
                gem(176,y+h/2,focus?4:3,accent);gem(176,y+h/2,2,Ink);
                if(focus){ln(169,y,590,y,frame);ln(169,y+h-1,590,y+h-1,mix(frame,Ink,.4f));}
            }
            txt(186,y+(zh?2:5),clipped(r,view.options[k],400),focus||mail?accent:0xb9c8cd);
        }
        centre(320,zh?333:335,tr("点击头像或 Q 换界     上下选择     Enter 回应     Esc 离开",
            "PORTRAIT OR Q  SHIFT     ARROWS  SELECT     ENTER  REPLY     ESC  LEAVE"),Muted);
    }
};
