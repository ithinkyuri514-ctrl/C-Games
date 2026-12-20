struct BenchArt:JournalArt {
    const bell::State& s;
    float t;
    C key,shade,bright;
    static constexpr C navy=0x0b111d,line=0x374255,cold=0x437788,edge=0x985e44,
        heat=0xff7847,light=0xf1d394,slate=0x1d2a37,faded=0x9daeb0,ice=0xb9f8e9;
    BenchArt(Renderer& surface,const Game& game):JournalArt(surface,game),s(game.investigation),
        t(game.reducedMotion?1.2f:game.time),key(s.shade?Teal:Gold),shade(s.shade?0x163044:0x322631),bright(s.shade?ice:light){}
    void nut(int x,int y,C c){
        r.circle(x,y,4,navy);r.circle(x,y,3,c);ln(x-1,y+1,x+1,y-1,shade);r.pixel(x-1,y-2,light);
    }
    void rim(int x,int y,int w,int h,C c){
        box(x-2,y-2,w+4,h+4,navy);box(x-1,y-1,w+2,h+2,c);
        box(x,y,w,h,shade);
        for(int u:{x,x+w-1})for(int v:{y,y+h-1})r.pixel(u,v,bright);
    }
    void pipe(int x,int y,int u,int v,C c,int radius){
        int dx=x==u,dy=y==v;
        for(int k=-radius;k<=radius;k++){
            C tint=k==-radius?mix(c,White,.24f):k==radius?navy:k==0?c:mix(c,navy,.43f);
            ln(x+k*dx,y+k*dy,u+k*dx,v+k*dy,tint);
        }
    }
    void sprig(int x,int y,int side,C c){
        for(int i=0;i<7;i++){
            int a=x+side*(i/2);
            ln(a,y-i,a+side*i/3,y-i-2,c);r.pixel(a,y-i,light);
        }
    }
    void prop(const Object& o,int x,int y){
        bool done=g.save.bell.fixed(o.id);
        key=done?0x79e4a7:g.spirit?Teal:Gold;
        shade=g.spirit?0x1a3049:0x382732;
        bright=g.spirit?ice:light;
        int k=o.id;
        // Anchor the legs and brass collar on the same plane as the player.
        r.glow(x,y-24,34,key,done?.1f:.17f);
        for(int d:{-1,1}){
            int u=x+d*12;box(u-3,y-16,7,16,navy);box(u-1,y-14,3,14,edge);
            box(u-2,y-4,6,4,slate);box(u-2,y-4,6,1,cold);
        }
        rim(x-16,y-18,32,12,edge);box(x-16,y-19,32,2,bright);
        for(int i=-13;i<14;i+=5)box(x+i,y-14,2,5,i<0?cold:key);
        if(k==bell::Winch||k==bell::Cam){
            Relief plate(r,g,x,y-26,1,109,g.spirit);
            plate.toothwheel(0,0,14,14,done?0.f:t*.53f,true);
            plate.toothwheel(-10,-4,7,9,done?1.f:-t);
            if(k==bell::Winch){
                for(int i=0;i<24;i++){box(x+8,y-39-i*2,3,2,slate);r.pixel(x+9+i%2,y-39-i*2,key);}
                ln(x+8,y-39,x-11,y-38,light);
                rim(x-15,y-36,7,11,edge);
            }else{
                ln(x-3,y-31,x+9,y-23,light);nut(x+10,y-23,key);
                for(int i=0;i<4;i++)gem(x-12+i*8,y-45,2,done||i==int(t*2)%4?key:cold);
            }
        }else if(k==bell::Fork||k==bell::Choir){
            if(k==bell::Choir){
                Relief plate(r,g,x,y-28,1,0,g.spirit);plate.recorder();
                for(int j=0;j<14;j++)box(x+16+j,y-32-j/2,1,4+j,j%3?edge:Gold);
            }else for(int i=-1;i<=1;i++){
                int u=x+i*10,v=y-30+i*3;C c=i==0&&g.spirit?ice:bright;
                box(u-1,v,3,y-v-18,navy);box(u,v,1,y-v-17,c);
                for(int d:{-1,1}){
                    ln(u,v,u+3*d,v-2,c);box(u+3*d-1,v-11,2,10,c);
                    r.pixel(u+3*d,v-11,White);
                }
                if(i==0)r.pixel(u+3,v-5,navy);
            }
        }else if(k==bell::Mirror){
            for(int i=-1;i<=1;i++) {
                r.circle(x,y-34,17+i,i?edge:light);
                r.circle(x,y-34,13+i,0x305473);r.circle(x-3,y-36,10,0x417c93);
            }
            ln(x-6,y-25,x+7,y-43,ice);ln(x-9,y-29,x+2,y-43,Teal);nut(x,y-19,edge);
        }else if(k==bell::Roots){
            for(int i=-2;i<=2;i++){
                int a=x+i*6,h=29+(i+2)*17%13;
                ln(a,y-19,a+i,y-h,paleGreen());
                sprig(a+i,y-h,-1,0x609b78);sprig(a+i,y-h,1,0x54ba82);
                r.pixel(a+i,y-h,White);
            }
        }else{
            for(int i=-1;i<=1;i++){
                int a=x+i*12;rim(a-4,y-34,8,17,cold);box(a-3,y-32,5,11,navy);
                int n=done?6:6+int(3*std::sin(t*3+i));
                box(a-3,y-19-n,6,n,k==bell::Drain?Teal:heat);
                r.circle(a,y-35,5,navy);r.circle(a,y-35,4,key);r.circle(a,y-35,3,slate);
                ln(a,y-35,a+i*2,y-37,bright);
            }
        }
        if(g.spirit){
            for(int i=0;i<8;i++){
                int y0=y-12-(i*7+int(t*14))%46;
                r.pixel(x+int(std::sin(t+i)*21),y0,i%3?Teal:White);
            }
        }
        int h=y-(k==bell::Mirror?64:56)-int(2*std::sin(t*2));
        gem(x,h,6,navy);gem(x,h,5,key);gem(x,h,3,shade);
        if(done){ln(x-2,h,x,h+2,Teal);ln(x,h+2,x+3,h-2,Teal);}
        else{box(x,h-2,1,3,key);r.pixel(x,h+2,bright);}
    }
    C paleGreen()const{return g.spirit?Teal:0x98c880;}
    void forks(){
        for(int k=0;k<3;k++){
            int x=107+86*k,y=178;bool chosen=s.cursor==k;
            C c=chosen?bright:0x716969;
            int shake=chosen&&s.sequence&&!g.reducedMotion?int(s.pulse*5*std::sin(t*54)):0;
            rim(x-34,106,68,124,chosen?key:line);
            if(chosen)box(x-32,108,64,120,mix(navy,shade,.28f));
            box(x-3,148,7,23,navy);box(x-2,146,4,23,c);box(x-2,168,5,3,edge);
            for(int d:{-1,1}){
                int u=x+11*d;
                for(int j=-2;j<=2;j++){
                    ln(x,150+j,u,144+j,j<1?c:edge);
                    ln(u+j,144,u+j+shake,116,j==2?key:c);
                }
                ln(u-1,117,u+1,117,White);
                if(k==1&&d==1)ln(u-2+shake,122,u+2+shake,124,navy);
                if(k==2)box(u-4,119,9,7,0x8d4041);
            }
            box(x-26,y+16,53,1,line);
            for(int j=0;j<40;j++){
                int amp=bell::shotLength(k,j)*3/5;
                if(s.shade){int m=bell::shotLength(1,j)*3/5;r.pixel(x-20+j,y+16-m,Teal);r.pixel(x-20+j,y+16+m,Teal);}
                if(s.sequence==k+1||g.save.bell.fixed(s.item))box(x-20+j,y+16-amp,1,amp*2+1,k==s.cursor?Gold:faded);
            }
            centre(x,213,std::to_string(k+1),chosen?Gold:faded);
        }
    }
    void balance(){
        int x=194,y=141,w=s.cursor+1;
        for(int i=0;i<5;i++){
            int a=90+i*52;centre(a,108,std::to_string(i+1),i==s.cursor?Gold:Muted);
            if(i==s.cursor)gem(a,123,3,key);
        }
        for(int j=0;j<6;j++)ln(x,y,x-24-j,223,cold);
        for(int j=0;j<6;j++)ln(x,y,x+24+j,223,cold);
        box(x-39,220,78,4,edge);
        int slope=4-w;
        for(int i=-2;i<=2;i++)ln(x-106,y-5*slope+i,x+106,y+5*slope+i,i<0?key:edge);
        for(int n=-5;n<=5;n++){
            int u=x+n*20,v=y+slope*n;
            r.circle(u,v,2,navy);r.pixel(u,v,bright);
            if(n!=-w&&n!=3)continue;
            bool left=n<0;C c=left?Gold:s.shade?Teal:line;
            for(int d:{-1,1})ln(u,v,u+d*13,v+29,c);
            rim(u-16,v+29,32,21,c);centre(u,v+35,left?"3":s.shade?"4":"?",c);
        }
        nut(x,y,key);centre(x,232,s.shade?std::to_string(3*w)+"    /    12":"3 x "+std::to_string(w)+"   /   ? x 3",key);
    }
    void valveGrid(bool mirror){
        int dx[]={0,1,0,-1},dy[]={-1,0,1,0};
        int p=mirror?198:138,q=mirror?138:198;
        pipe(64,p,111,p,Teal,4);pipe(262,q,317,q,cold,4);
        gem(75,p,7,Teal);gem(75,p,4,ice);
        gem(307,q,8,edge);gem(307,q,5,Gold);gem(307,q,3,navy);
        for(int k=0;k<6;k++){
            int x=132+k%3*61,y=138+k/3*60;
            rim(x-26,y-26,52,52,s.cursor==k?key:line);
            if(k==s.cursor)box(x-25,y+23,51,2,key);
            if(mirror){
                int dy1=s.val[k]?-1:1;
                for(int j=-3;j<=3;j++)ln(x-18,y+dy1*18+j,x+18,y-dy1*18+j,j==0?ice:j<0?cold:Teal);
                r.circle(x-18,y+dy1*18,3,key);r.circle(x+18,y-dy1*18,3,key);
            }else{
                for(int j=0;j<4;j++)if(bell::ports(s.val[k])&bell::bit(j)){
                    pipe(x,y,x+26*dx[j],y+26*dy[j],0x90726a,7);
                    pipe(x+22*dx[j],y+22*dy[j],x+24*dx[j],y+24*dy[j],0xc59761,9);
                }
                r.circle(x,y,9,edge);r.circle(x-1,y-1,6,shade);nut(x,y,Gold);
            }
            if(s.shade){
                int stage=0;
                while(stage<5&&bell::pathPiece(mirror,stage)!=k)++stage;
                r.circle(x-18,y-18,6,navy);centre(x-18,y-22,std::to_string(stage+1),Teal);
            }
        }
        int x=0,y=mirror?1:0,h=1;
        C c=mirror?0xffda7e:0x57cfdd;
        for(int i=0;i<24;i++){
            int u=132+x*61,v=138+y*60;
            int k=y*3+x;
            if(!mirror&&!(bell::ports(s.val[k])&bell::bit(h^2))){gem(u-28*dx[h],v-28*dy[h],3,heat);break;}
            pipe(u-30*dx[h],v-30*dy[h],u,v,c,2);
            if(mirror)h^=s.val[k]?3:1;
            else{
                int remain=bell::ports(s.val[k])^bell::bit(h^2);
                for(int j=0;j<4;j++)if(remain==bell::bit(j))h=j;
            }
            pipe(u,v,u+31*dx[h],v+31*dy[h],c,2);
            int m=int(t*39)%31;r.circle(u+m*dx[h],v+m*dy[h],2,White);
            r.glow(u,v,16,c,.18f);x+=dx[h];y+=dy[h];
            if(x<0||x>2||y<0||y>1){
                if(x!=3||y!=(mirror?0:1))gem(u+30*dx[h],v+30*dy[h],4,heat);
                else{pipe(286,q,307,q,c,2);gem(307,q,4,light);}
                break;
            }
        }
        centre(194,238,mirror?tr("井底报平安灯","WELL SIGNAL"):tr("外湾溢流口","OUTER BAY"),key);
    }
    void tracks(){
        for(int i=0;i<3;i++){
            int x=107+i*86;
            rim(x-34,111,68,117,i==s.cursor?key:line);
            C c=i==s.cursor?Gold:Muted;
            for(int d:{-1,1}){
                int y=d<0?103:234;
                ln(x-6,y-2*d,x,y+2*d,c);ln(x,y+2*d,x+6,y-2*d,c);
            }
            box(x-29,118,58,103,navy);
            for(int j=0;j<5;j++){
                int y=129+j*20;
                ln(x-27,y,x+26,y,line);box(x-26,y-2,4,5,cold);
                if(s.shade&&bell::target(i)==j){box(x-26,y-6,5,13,Teal);box(x+21,y-6,5,13,Teal);ln(x-20,y,x+21,y,Teal);}
            }
            for(int j=0;j<40;j++){
                int y=129+(j-7)*5/2;
                int a=bell::groove(i,(j+8*(5+bell::target(i)-s.val[i]))%40);
                box(x-a,y,a*2+1,1,c);
                if(j%8==7)r.pixel(x,y,White);
            }
            box(x-29,129+s.val[i]*20-1,59,2,c);gem(x+29,129+s.val[i]*20,4,bright);
        }
    }
    void pressure(){
        for(int i=0;i<3;i++){
            int a=107+86*i;bool picked=i==s.cursor;
            C c=picked?key:cold;
            r.circle(a,128,26,navy);r.circle(a,128,24,c);r.circle(a,128,22,shade);
            r.circle(a,128,19,0x0e1723);
            for(int j=0;j<=5;j++){
                float h=j*.72f-3.37f;
                int x=int(17*std::cos(h)),y=int(17*std::sin(h));
                r.circle(a+x,128+y,2,j==2&&s.shade?Teal:Muted);
                if(s.val[i]==j){ln(a,128,a+x,128+y,heat);ln(a+1,128,a+x,127+y,Gold);}
            }
            nut(a,128,c);centre(a,137,std::to_string(s.val[i]),White);
            pipe(a,151,a,165,c,4);
            rim(a-17,161,34,65,c);
            for(int j=0;j<5;j++){
                int y=214-12*j;
                box(a-13,y,26,8,s.val[i]>j?(j<2?Teal:heat):navy);
                if(s.val[i]>j)box(a-13,y,26,2,bright);
                if(j==1&&s.shade){ln(a-21,y-2,a+21,y-2,Teal);gem(a+21,y-2,3,Teal);}
            }
            if(i<2){pipe(a+20,189,a+66,189,cold,2);ln(a+38,183,a+45,189,key);ln(a+38,195,a+45,189,key);}
            if(picked)gem(a,236,4,Gold);
        }
        pipe(297,191,311,191,edge,2);pipe(311,191,311,245,edge,2);
        pipe(311,245,73,245,edge,2);pipe(73,245,73,190,edge,2);pipe(73,190,88,190,edge,2);
    }
    void glyphAt(int x,int y,int type,C c){
        if(type==0){r.circle(x,y,10,c);r.circle(x+4,y-3,9,shade);}
        if(type==1)for(int i=0;i<3;i++){ln(x-9,y+7+i,x,y-9+i,c);ln(x,y-9+i,x+9,y+7+i,c);}
        if(type==2){box(x-6,y-9,4,18,c);box(x+2,y-9,4,18,c);}
        if(type==3)for(int j=-8;j<=8;j+=4)box(x+j,y,2,1,c);
    }
    void cams(){
        for(int i=0;i<4;i++){
            int x=97+65*i;rim(x-25,108,50,43,cold);
            bool set=i<s.sequence;
            if(set||s.shade)glyphAt(x,129,set&&i==3?3:bell::pattern(i),set?Gold:Teal);
            else centre(x,124,"?",Muted);
            if(i==s.sequence)gem(x,161,3,key);
            rim(x-26,173,52,46,s.cursor==i?key:line);
            glyphAt(x,196,i,s.cursor==i?Gold:faded);
        }
        centre(194,232,tr("最后一枚是留白","THE LAST MARK IS A REST"),faded);
    }
    void roots(){
        int on=bell::filter(s);
        for(int i=0;i<3;i++){
            int x=107+i*86;
            bool sel=s.cursor==i;
            for(int row=0;row<2;row++){
                int y=114+43*row;C c=(on&bell::bit(i+row*3))?Teal:0x814534;
                rim(x-28,y-6,56,28,c);box(x-27,y+6,54,14,mix(shade,c,.28f));
                for(int d:{-1,1}){
                    sprig(x+d*7,y+1,d,c);
                    for(int j=0;j<15;j++)ln(x+d*7,y+3,x+d*(7+j/2)+int(3*std::sin(j+t)),y+4+j,j%4?c:light);
                }
            }
            if(s.shade){ln(x,181,x,204,sel?Teal:cold);if(i==1){
                for(int sign:{-1,1})ln(x,195,x+86*sign,174,sel?Teal:cold);
            }}
            rim(x-18,203,36,33,sel?key:line);nut(x,218,sel?key:cold);
            ln(x-9,219,x+10,219+(s.val[i]?-9:8),sel?Gold:Muted);
        }
    }

    void panelBody(){
        int id=s.item;const auto& a=bell::works(id);bool done=g.save.bell.fixed(id);
        frame(w(a.name),done?tr("已复原","RESTORED"):s.shade?tr("灵界 · 旧痕","RESIDUE"):tr("现世 · 实物","MECHANISM"));
        txt(58,69,w(a.place),faded);ln(53,87,586,87,line);
        box(51,93,285,160,navy);
        for(int i=0;i<10;i++)ln(51,95+i*17,335,95+i*17,0x172332);
        for(int i=0;i<17;i++)ln(57+i*17,94,57+i*17,251,0x172332);
        for(int x:{55,331})for(int y:{98,248})nut(x,y,cold);
        switch(id){
        case bell::Fork:forks();break;
        case bell::Winch:balance();break;
        case bell::Drain:case bell::Mirror:valveGrid(id==bell::Mirror);break;
        case bell::Boiler:pressure();break;
        case bell::Choir:tracks();break;
        case bell::Cam:cams();break;
        case bell::Roots:roots();break;
        }
        int x=355;
        txt(x,99,done?tr("查明","FINDING"):tr("待查","TASK"),Gold);
        wrapLines(r,x,120,226,w(done?a.conclusion:a.prompt),White,done?6:4,15);
        if(done){
            txt(x,213,tr("影响","EFFECT"),Teal);wrapLines(r,x,232,224,w(a.effect),ice,3,14);
            centre(192,263,tr("已记入案卷   /   C","FILED   /   C"),Gold);
        }else{
            bool bad=s.mark>0&&!s.help;
            if(s.help){
                auto h=bell::suggest(s);
                if(h.index>=0){
                    int i=h.index;
                    bool grid=id==bell::Drain||id==bell::Mirror;
                    int u=grid?132+(i%3)*61:id==bell::Winch?90+i*52:id==bell::Cam?97+i*65:107+i*86;
                    int v=grid?114+i/3*60:id==bell::Cam?173:id==bell::Roots?202:103;
                    if(id==bell::Choir)u-=20;
                    for(int j=0;j<5;j++)box(u-4+j,v-5+j,9-2*j,1,j==0?light:Teal);
                }
            }
            std::string m=w(a.rubbing);
            if(bad&&id==bell::Fork)m=!s.examined?tr("先按 Q 翻到旧蜡，再敲一次。","Press Q for the old wax. Strike again."):
                !s.cursor?tr("只响了一声，蜡上却有两峰。","One hit. Two peaks on the wax."):tr("间隔太长，两个峰一样高。","Too far apart. Equal peaks.");
            else if(bad&&id==bell::Winch)m=s.cursor<3?tr("右边沉。左侧砝码向外挪。","Heavy on the right. Move out."):tr("左边沉。砝码靠近中轴一些。","Left too heavy. Move inward.");
            else if(bad&&id==bell::Choir)m=tr("金针和三处蓝色标记还没重合。","Set each gold needle between its blue marks.");
            else if(bad&&id==bell::Cam)m=!s.examined?tr("按 Q 读原来的四个动作。","Press Q to read the four marks."):tr("轮子弹回起点。末尾要留空。","The wheel resets. Leave the last blank.");
            if(!bad&&!s.shade&&!s.help)m=tr("按 Q 叠看灵界旧痕，检视时人物会留在原地。","Q overlays the old marks. This keeps your body in place.");
            if(s.help)m=bell::hintText(g);
            txt(x,189,s.help?tr("下一步","NEXT MOVE"):bad?tr("反馈","RESULT"):s.shade?tr("留下的线索","RESIDUE"):tr("另一面","REVERSE"),bad?heat:Teal);
            wrapLines(r,x,209,226,m,bad?light:ice,5,14);
            auto ctrl=id==bell::Choir?tr("A D  换轨   W S  移动","A D  TRACK    W S  SLIDE"):
                id==bell::Mirror||id==bell::Drain?tr("方向键选择   E  旋转","ARROWS SELECT    E TURN"):
                tr("A  D   选择","A  D   SELECT");
            centre(193,262,ctrl,White);
        }
        uiButton(44,286,119,27,s.shade?tr("Q   实物","Q  PRESENT"):tr("Q   旧痕","Q  TRACE"),s.shade);
        if(!done){
            uiButton(169,286,104,27,s.help?tr("R   收起","R   HIDE"):tr("R   提示","R   HINT"),s.help);
            uiButton(279,286,111,27,tr("F   复位","F   RESET"),false);
        }
        static const city::Words verb[]={{"敲响","STRIKE"},{"试放","RELEASE"},{"转动","TURN"},{"落针","PLAY"},
            {"送汽","VENT"},{"刻下","CUT"},{"开关","TOGGLE"},{"转动","TURN"}};
        uiButton(447,286,148,27,done?tr("E   收起","E   CLOSE"):"E   "+w(verb[id]),true);
    }
    void inquiry(){
        int id=s.item;
        const auto& q=bell::question(id);
        frame(w(city::district(id).name),tr("案情推断","INQUIRY"));
        // The actual print is shown next to the question. No guessing a code.
        const int evidence[]={0,14,24,33,43,52,64,73,82,94,103,114};
        Relief(r,g,100,108,1,evidence[id],true).draw();
        wrapLines(r,154,78,409,w(q.issue),light,3,16);
        txt(154,127,tr("复核物证    ","Review    ")+w(city::episode(g,evidence[id]).name),Teal);
        if(bell::examined(g,id)){
            txt(60,161,w(q.choices[q.correct]),Gold);
            wrapLines(r,60,189,502,w(q.finding),White,3,17);
            txt(60,245,tr("已记入案卷。该区守印人重击后露出破绽。","Filed. Longer openings after this ward boss strikes."),ice);
            uiButton(396,282,187,25,tr("E   回到案卷","E   BACK"),true);
        }else{
            for(int i=0;i<3;i++)uiButton(56,159+i*34,528,30,std::to_string(i+1)+"     "+w(q.choices[i]),s.cursor==i);
            std::string hint=s.answer>=0?w(city::episode(g,evidence[id]).clue):tr("上下选择   E  确认   /   不消耗物证","Arrows and E   /   Evidence is never spent.");
            wrapLines(r,59,275,510,hint,s.answer>=0?Teal:Muted,2,15);
        }
    }
    void shelf(){
        using namespace bell;
        int tab=s.group,i=s.selection;
        frame(tr("明早见   /   航行日志","UNTIL MORNING   /   LOGBOOK"),std::to_string(progress(g.save.bell))+" / 8  "+tr("机关","works"));
        int remain=readyCount(g.save);
        uiButton(44,61,133,23,tr("归航","HOMEWARD"),tab==0);
        uiButton(181,61,133,23,tr("机关与现场","DEVICES"),tab==1);
        uiButton(318,61,133,23,tr("下街推断","INQUIRIES"),tab==2);
        uiButton(455,61,133,23,tr("现场复原","REPLAY")+(remain?"  +"+std::to_string(remain):""),tab==3);
        int n=tab==3?scenes:tab==2?12:tab==1?int(count):int(harbor::films),step=tab==2?18:26;
        box(255,93,336,220,navy);ln(253,94,253,311,line);
        auto title=[&](int j){
            return w(tab==3?plate(j).name:tab==2?city::district(j).name:tab==1?works(j).name:harbor::title(j));
        };
        for(int k=0;k<n;k++){
            int y=94+step*k;
            bool won=tab==3?paired(g.save,k):tab==2?examined(g,k):tab==1?g.save.bell.fixed(k):harbor::allowed(g,k);
            bool visible=tab!=2||g.save.city.unlocked>=k*10;
            if(i==k){box(44,y,202,step-1,0x3b2c30);box(44,y,2,step-1,Gold);}
            gem(56,y+step/2,won?4:3,won?Teal:i==k?Gold:line);
            if(won)gem(56,y+step/2,2,navy);
            if(tab==3&&bell::ready(g.save,k)&&!won)gem(56,y+step/2,3,Gold);
            txt(68,y+step/2-(zh?6:4),visible?clipped(r,title(k),tab==2?130:175):"----",i==k?Gold:visible?White:Muted);
            if(tab==2&&visible)txt(205,y+step/2-4,std::to_string(level(g,k))+"/10",bell::available(g,k)?Teal:Muted);
        }
        int x=271;
        std::string body,extra,btn;
        bool ready=true;
        txt(x,106,title(i),Gold);
        ln(x,125,574,125,line);
        if(tab==0){
            ready=harbor::allowed(g,i);
            body=harbor::synopsis(g,i);
            extra=ready?harbor::objective(g,i):tr("继续旅程后，可以在这里回看。","Continue your journey to see this chapter.");
            btn=ready?tr("E   回看这一幕","E   View again"):tr("尚未抵达","Not reached yet");
            txt(53,268,tr("A D  分类     W S  翻页","A D  TABS     W S  PAGES"),Muted);
            txt(53,292,tr("C   收起日志","C    CLOSE"),Muted);
        }else if(tab==1){
            const auto& a=works(i);ready=g.save.bell.fixed(i);
            body=ready?w(a.conclusion):w(a.prompt);
            extra=w(a.place)+"\n"+(ready?w(a.effect):tr("到现场按 E 拆检，按 Q 对照旧痕。","Use E on site. Q for the old marks."));
            btn=ready?tr("E   复查现场记录","E   Review mechanism"):
                s.mark>0?tr("只能在现场操作","Operate on location"):tr("尚待调查","Visit in person");
        }else if(tab==3){
            bool won=paired(g.save,i);ready=bell::ready(g.save,i);
            body=won?w(plate(i).proof):ready?w(plate(i).search):
                tr("找到下面两份记录，就能逐格对照现场。可以先去别处调查。","Recover both records to examine the scene frame by frame. You can come back later.");
            extra=needed(g,i);
            btn=won?tr("E   回看现场","E   View again"):ready?tr("E   逐格比对     +32 碎魂","E   Compare    +32 shards"):
                tr("等待两份记录","Missing evidence");
            txt(49,264,tr("金色  待查     碧色  已复原","GOLD   READY   /   JADE   FILED"),Muted);
            txt(49,289,tr("A D  分类     W S  翻页","A D  TAB     W S  PAGE"),Teal);
        }else{
            bool had=examined(g,i);ready=bell::available(g,i);
            body=had?w(question(i).finding):ready?w(question(i).issue):tr("先在这一带查明五件事，再用找到的证据作出推断。","Finish the first five cases of this ward to draw a conclusion.");
            extra=had?tr("该区守印人重击后，留给你的反击时间更长。","Longer openings after this ward boss attacks."):
                ready?tr("可重试。正确推断会揭露本区守印人的弱点。","Try again freely. A sound deduction exposes a weakness in the ward guardian."):
                tr("调查进度   ","Investigated   ")+std::to_string(level(g,i))+" / 5";
            btn=had?tr("E   回看推断","E   Review"):ready?tr("E   作出推断","E   Deduce"):tr("证据不足","More evidence needed");
        }
        wrapLines(r,x,137,302,body,White,6,15);
        wrapLines(r,x,231,302,extra,Teal,3,14);
        uiButton(269,282,316,26,btn,ready);
    }
    void display(){
        switch(s.page){
            case bell::Page::Bench:panelBody();break;
            case bell::Page::File:shelf();break;
            case bell::Page::Inquiry:inquiry();break;
            default:break;
        }
    }
};
