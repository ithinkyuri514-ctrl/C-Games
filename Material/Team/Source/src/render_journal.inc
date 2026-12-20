// The HUD deliberately leaves the upper skyline and both edges of the road
// visible. Panel coordinates are in the 640x360 input coordinate system.
struct JournalArt {
    using C=uint32_t;
    using P=city::Panel;
    const Game& g;
    Renderer& r;
    const city::Journal& casebook;
    const city::State& routeView;
    bool zh;
    JournalArt(Renderer& rr,const Game& gg):g(gg),r(rr),casebook(gg.save.city),routeView(gg.route),zh(gg.language==Language::Chinese){}
    std::string tr(const char* a,const char* b)const{return zh?a:b;}
    std::string w(city::Words t)const{return t.get(g.language);}
    void box(int x,int y,int width,int height,C c){r.rect(x,y,width,height,c);}
    void ln(int x,int y,int a,int b,C c){r.line(x,y,a,b,c);}
    void txt(int x,int y,const std::string& a,C c){r.text(x,y,a,c);}
    void centre(int mid,int y,const std::string& a,C c){r.text(mid-r.textWidth(a)/2,y,a,c);}
    void gem(int x,int y,int size,C c){diamond(r,x,y,size,c);}
    void uiButton(int x,int y,int width,int height,const std::string& text,bool active){
        C accent=active?Gold:0x566771;
        box(x,y,width,height,active?0x3e3332:0x172632);
        ln(x,y,x+width-1,y,active?0x9b744e:0x304351);
        ln(x,y+height-1,x+width-1,y+height-1,active?0x674634:0x213844);
        box(x,y+1,2,height-2,accent);
        if(active){gem(x+9,y+height/2,2,accent);gem(x+width-10,y+height/2,2,accent);}
        centre(x+width/2,y+height/2-(zh?6:4),clipped(r,text,width-23),active?0xffdda0:0xaabfc2);
    }
    void frame(std::string title,std::string corner=""){
        r.blend(0,0,UiW,UiH,0x030512,.75f);
        box(34,28,572,300,0x070c19);box(36,30,568,296,0x73543c);
        box(37,31,566,294,0x161722);box(40,34,560,288,0x0d1623);
        box(40,34,560,23,0x192331);
        for(int y=0;y<242;y++){
            C c=mix(0x151d2a,0x0c1421,.5f+float(y)/484.f);
            box(44,60+y,552,1,c);
        }
        for(int a:{38,601})for(int b:{32,323}){
            int x=a==38?1:-1,y=b==32?1:-1;
            ln(a+2*x,b+15*y,a+14*x,b+3*y,0x70513f);
            gem(a,b,4,0x764f37);gem(a,b,2,Gold);
        }
        ln(54,56,584,56,0x594734);gem(50,45,3,Gold);
        txt(60,zh?39:42,clipped(r,title,352),Gold);
        if(!corner.empty())txt(570-r.textWidth(corner),zh?39:42,corner,Teal);
        closeButton(r,580,36);
    }
#include "render_hearth.inc"
#include "render_book.inc"
#include "render_after.inc"
#include "render_lightbox.inc"
    void tracker(){
        int i=city::tracked(g),n=city::doneCount(g);
        int k=city::suggested(g,i);
        const auto& s=routeView.sites[std::max(0,i)];
        std::string name=i<0?tr("证人钟","Witness Bell"):w(city::siteName(s.trial));
        int destination=g.room().w*Tile-136,dy=0;
        int realm=0;
        std::string task;
        if(k>=0){
            auto& p=s.tasks[k];
            destination=int(p.x);dy=int(p.y-g.player.y);realm=p.realm;
            task=w(city::taskName(p.kind,p.realm));
            if(realm)task+=realm==2?tr(" · 灵"," · Spirit"):tr(" · 物"," · Matter");
        }else if(i>=0){
            float dist=1e9f;
            for(const auto& e:g.enemies)if(!e.dead&&city::marked(g,e.id)&&(e.id-city::firstEnemy)/city::foesPerSite==i){
                if(std::abs(e.x-g.player.x)<dist){
                    dist=std::abs(e.x-g.player.x);destination=int(e.x);dy=int(e.y-g.player.y);
                }
            }
            task=tr("击败红印守军","Defeat marked foe");
        }else task=tr("敲钟 · 交付证词","Ring the witness bell");
        // Give a route to a usable entrance. A straight arrow to the
        // objective would point through the intact rock over the vault.
        int here=city::location(g);
        const auto& chamber=routeView.sites[here];
        bool underground=city::below(g,here);
        bool buried=i>=0&&s.chamber&&((k>=0&&s.buriedTask==k)||
            (k<0&&std::abs(dy+g.player.y-s.deep)<80));
        bool down=buried&&!(here==i&&underground);
        bool up=underground&&!(here==i&&buried);
        if(up){
            bool west=destination<g.player.x;
            destination=west?chamber.west:chamber.east;
            dy=(west?chamber.upperWest:chamber.upperEast)-int(g.player.y);
            task=tr("沿踏板跳出井口","Jump up the shaft");realm=0;
        }else if(down){
            destination=std::abs(g.player.x-s.west)<std::abs(g.player.x-s.east)?s.west:s.east;
            dy=s.deep-int(g.player.y);
            task=tr("S + 空格 · 下井","S + Space  Descend");realm=0;
        }
        int dx=destination-int(g.player.x);
        std::string dist=std::to_string((std::abs(dx)+8)/Tile);
        std::string hint;
        if(std::abs(dx)>(up||down?61:32))hint=dx<0?"< "+dist:dist+" >";
        else if(up||dy<-43)hint=" ^ ";
        else if(down||dy>43)hint=" v ";
        else if(realm&&realm!=1+int(g.spirit))hint=" Q ";
        else if(k<0&&i>=0)hint=" J ";
        else hint=" E ";
        int width=std::max(153,std::max(r.textWidth(name),r.textWidth(task))+53);
        int l=634-width;
        r.blend(l,37,width,39,0x09101e,.78f);
        txt(l+6,zh?40:42,name,Gold);
        txt(l+6,zh?58:60,task,realm==1?0xf1c47a:realm==2?Teal:White);
        auto amount=std::to_string(n)+"/"+std::to_string(city::siteCount);
        txt(627-r.textWidth(amount),43,amount,Muted);
        txt(627-r.textWidth(hint),60,hint,0xd6f3ef);
        for(int a=0;a<city::siteCount;a++){
            int x=l+a*width/city::siteCount,len=(a+1)*width/city::siteCount-a*width/city::siteCount;
            box(x,74,len-1,2,city::complete(g,a)?Teal:a==i?Gold:0x344557);
        }
    }
    void hud(){
        const auto& p=g.player;
        // Corner silhouette and a narrow twin gauge for health and soul.
        for(int i=0;i<36;i++)r.blend(6,6+i,194-std::max(0,i-23),1,0x080e1d,.84f);
        gem(23,23,14,0x504344);gem(23,23,12,0xb18853);gem(23,23,11,0x1b2333);
        sigil(r,23,23,int(p.body)+3,g.spirit?Violet:Gold,8);
        auto gauge=[&](int y,int width,float percent,C color){
            int n=int(std::clamp(percent,0.f,1.f)*(width-2));
            box(41,y,width,7,0x343040);box(42,y+1,n,5,color);box(42,y+1,n,1,mix(color,White,.57f));
            box(42,y+5,n,1,mix(color,Ink,.3f));
            for(int x=25;x<width-4;x+=25)box(41+x,y+1,1,5,0x24212f);
        };
        gauge(11,101,p.hp/p.maxHp,0xc25356);gauge(22,101,p.energy/p.maxEnergy,g.spirit?0x9875bd:0x42a4a2);
        txt(147,11,std::to_string(std::max(0,int(p.hp)))+"/"+std::to_string(int(p.maxHp)),White);
        for(int i=0;i<3;i++){
            int x=151+i*10;
            box(x-1,21,3,2,0xbb9267);box(x-2,23,5,6,0x50646a);box(x-1,24,3,4,i<p.flasks?0xe88063:0x202935);
            if(i<p.flasks)r.pixel(x-1,24,0xffc677);
        }
        txt(181,23,"R",Muted);
        gem(46,35,2,Gold);txt(54,32,std::to_string(g.save.shards),Gold);
        std::string realm=g.spirit?tr("Q  灵魂界","Q  Spirit"):tr("Q  物质界","Q  Matter");
        int cap=r.textWidth(realm)+14;
        r.blend(634-cap,8,cap,21,Ink,.75f);txt(641-cap,zh?12:15,realm,g.spirit?Violet:Teal);
        if(g.mode!=Mode::Playing)return;
        bool fight=false;
        for(const auto& e:g.enemies)if(e.kind>=10&&!e.dead&&bell::inArena(g,e)&&std::abs(e.x-p.x)<560&&std::abs(e.y-p.y)<320){
            if(e.kind==west::guardian&&!west::alert(g))continue;
            if(e.kind>=wake::firstBoss&&!wake::engaged(g))continue;
            fight=true;
            std::string name=e.kind>=wake::firstBoss?w(wild::notes(wild::index(e)).name):e.kind>=13?w(city::district(e.kind-13).custodian):
                r.localized(e.kind==10?"THE CINDER WARDEN":e.kind==11?"THE VEILED CHOIR":"THE HOLLOW SOVEREIGN");
            if(e.phase==3)name+=tr(" · 破绽"," / Exposed");else if(e.enraged)name+=tr(" · 暴走"," / Unbound");
            r.blend(207,7,260,28,Ink,.76f);
            centre(337,zh?9:11,name,e.phase==3?Gold:White);
            if(wake::active(g)&&e.kind>=wake::firstBoss&&e.phase!=3&&!(g.save.funerals.solved&wake::mark(g.save.funerals.current))){
                gem(219,16,6,0x704048);gem(219,16,4,0xff8a74);gem(219,16,2,0x512731);
            }
            meter(r,214,24,246,6,e.hp/e.maxHp,e.phase==3?Gold:e.enraged?0xc44e62:0xb47887);danger(e);break;
        }
        bool longNight=city::isActive(g);
        if(longNight){
            if(!fight){tracker();privateTracker();}
            else if(city::deliveredMail(g,casebook.current/city::casesPerDistrict)){
                if(!routeView.aidUsed||routeView.aidLight>0){
                    std::string hint=routeView.aidLight>0?city::supportLine(g,casebook.current/city::casesPerDistrict,g.spirit):
                        p.hp*2<=p.maxHp?"Q   "+city::supportLine(g,casebook.current/city::casesPerDistrict,!g.spirit):
                        tr("半血后换界 · 街坊接应","Shift below half for aid");
                    int width=std::min(306,r.textWidth(hint)+18);
                    int top=city::brake::fitted(g)?65:51;
                    r.blend(634-width,top,width,20,Ink,.85f);
                    txt(642-width,top+(zh?4:6),clipped(r,hint,width-12),p.hp*2<=p.maxHp?Teal:Gold);
                }
            }
        }else if(wake::active(g)){
            if(!fight&&wake::atWork(g)&&(g.save.funerals.found&wake::mark(g.save.funerals.current))){
                const auto& m=g.save.funerals;
                int id=m.current,k=wake::finished(m,id);
                auto& a=wake::job(id);
                auto& v=g.vigil;
                bool done=wake::together(m,id),blue=!v.braced;
                int pos=wake::socket(id,k,blue);
                bool close=wake::atop(g,pos);
                std::string first=w(a.name)+"   "+std::to_string(k)+"/"+std::to_string(a.steps);
                std::string action;
                if(done)action=w(a.gift);
                else if(v.braced)action=close?tr("稳住铜踏板","Hold the brass treadle"):tr("走到金色踏板","Reach the gold treadle");
                else if(!g.spirit)action=tr("Q   去灵界找青色踏板","Q   Find the teal treadle in Spirit");
                else if(!close)action=tr("站上青色踏板","Stand on the teal treadle");
                else action=tr("Q   让回声替你压住踏板","Q   Leave the echo on the treadle");
                if(!close&&!done&&(g.spirit||v.braced))action+=p.x<pos*16+8?"   >":"   <";
                int width=std::max(r.textWidth(first),r.textWidth(action))+18;
                r.blend(633-width,36,width,39,Ink,.82f);
                txt(642-width,zh?39:42,first,done?Gold:White);
                txt(642-width,zh?56:59,action,blue?Teal:Gold);
                if(v.contact>0)box(633-width,74,int(width*v.contact/.27f),2,Gold);
            }else if(!fight){
                auto q=wake::quest(g);
                std::string line=wake::objective(g);
                if(q.targetRoom==g.roomId&&std::abs(p.x-q.targetX)>55)
                    line+=p.x>q.targetX?"  <":"  >";
                int width=r.textWidth(line)+14;
                r.blend(634-width,36,width,19,Ink,.8f);
                txt(641-width,zh?39:42,line,wake::waiting(g)?0xf59c81:Gold);
            }
        }else{
            auto q=trackedQuest(g);
            if(!fight&&tide::local(g)<0&&(g.destination.id>=0||(q.id>=0&&q.state!=QuestState::Completed))){
                std::string title=g.destination.id>=0?veil::bearing(g):"[V]  "+r.localized(q.title);
                int width=std::min(256,r.textWidth(title)+15);
                r.blend(634-width,37,width,20,Ink,.72f);txt(640-width,zh?40:43,clipped(r,title,width-12),Gold);
            }
            if(g.roomId==west::room&&!fight){
                auto task=west::quest(g);
                int to=int(task.targetX-g.player.x);
                std::string hint=std::abs(to)>55?(to>0?" >  ":" <  "):"";
                hint+=task.realm&&g.spirit!=(task.realm==2)?(task.realm==2?tr("Q 灵界","Q SPIRIT"):tr("Q 现世","Q MATTER")):
                    tr("西渠检修图  M","GALLERY MAP  M");
                if(task.state!=QuestState::Completed){
                    r.blend(623-r.textWidth(hint),62,r.textWidth(hint)+11,19,Ink,.69f);txt(628-r.textWidth(hint),zh?65:68,hint,Teal);
                }
            }else if(g.roomId!=0&&g.roomId!=west::room&&!tow::active(g)){
                int alive=0;for(const auto& e:g.enemies)if(!e.dead)alive++;
                std::string m=g.cleared(g.roomId)?r.localized("SIDE CHAMBER CLEARED"):r.localized("FOES REMAINING: ")+std::to_string(alive);
                r.blend(623-r.textWidth(m),62,r.textWidth(m)+11,19,Ink,.69f);txt(628-r.textWidth(m),zh?65:68,m,Teal);
            }
        }
        std::string loc=g.roomId==0&&p.y<0?loft::placeName(g,loft::district(p.x)):longNight?city::caseTitle(g,casebook.current):r.localized(g.regionName());
        std::string equip=r.localized(bodyName(p.body))+"   /   "+r.localized(soulName(p.soul))+"   /   "+r.localized(weaponName(p.weapon));
        std::string keys=longNight?tr("M 地图   V 卷宗   TAB 铭印","M Atlas   V Cases   TAB Crests"):
            tr("J 攻击   K 术式   V 任务   M 地图","J Strike   K Soul   V Quests   M Map");
        r.blend(0,339,UiW,21,0x070d19,.87f);
        ln(0,339,639,339,0x3a3a3f);
        txt(8,zh?343:347,clipped(r,equip,214),Muted);
        centre(320,zh?343:347,clipped(r,loc,193),Gold);
        txt(632-r.textWidth(keys),zh?343:347,keys,0x95b9b9);
        if(g.roomBanner>0&&!fight){
            std::string title=r.localized(g.regionName());int width=std::max(186,r.textWidth(title)+32);
            r.blend(320-width/2,66,width,24,Ink,.7f);centre(320,zh?71:74,title,White);
            gem(328-width/2,78,2,Gold);gem(312+width/2,78,2,Gold);
        }
        if(int bay=tide::local(g);bay>=0){
            bool piloting=g.dive.riding();
            int n=piloting?fathoms::route(bay).count:tide::lamps(bay);
            int v=piloting?(1<<g.dive.carried)-1:tide::lights(g.save.song,bay);
            auto title=tide::title(g,bay);
            int w=std::max(166,r.textWidth(title)+n*15+26);
            int l=320-w/2;
            r.blend(l,7,w,24,Ink,.86f);
            txt(l+9,zh?13:15,title,White);
            for(int k=0;k<n;k++){
                int x=l+w-13-15*(n-1-k);
                auto tint=piloting&&fathoms::route(bay).lanterns[k].shade?Teal:Gold;
                gem(x,19,6,(v&(1<<k))?tint:(piloting&&g.dive.carried==k?tint:0x496171));
                gem(x,19,4,(v&(1<<k))?(tint==Gold?0xffeda4:0xaff5e4):0x101b2e);
                if(piloting&&g.dive.carried==k)gem(x,19,1,tint);
            }
            if(fathoms::landed(g,bay)&&!tide::solved(g.save.song,bay)&&!g.dive.riding()){
                int node=tide::next(g.save.song,bay);
                if(node>=0){
                    auto name=node>=n?tr("灵界","Spirit"):tr("物质界","Matter");
                    auto line=tr("小瓷的引路灯    /    ","Ci's light    /    ")+name+tr("    灯 ","    Lamp ")+std::to_string(1+node%n);
                    int a=r.textWidth(line);r.blend(311-a/2,36,a+18,17,Ink,.86f);
                    centre(320,zh?39:41,line,node>=n?Teal:Gold);
                }
            }else if(!tide::solved(g.save.song,bay)&&!g.dive.riding()){
                auto line=g.spirit?tr("点亮所有灯   Q 换连线    船头可问小瓷","Light all lamps   Q Swap links   Ask Ci by the boat"):
                                   tr("点亮所有灯   Q 换连线    检查船头的铜铃","Light all lamps   Q Swap links   Inspect the bell at the bow");
                int a=r.textWidth(line);
                r.blend(314-a/2,36,a+12,17,Ink,.81f);centre(320,zh?39:41,line,Teal);
            }
        }else if(g.roomId==0&&g.room().h==tide::mainlandDepth&&p.y>1160&&std::abs(std::fmod(p.x,1280.f)-296)<103&&
            g.room().at(int(p.x/1280)*80+18,80)==TileKind::Stone){
            auto line=tr("白贝里的敲击声   [S + F] 凿开","Knocking under the shell   [S + F] Mine");
            int a=r.textWidth(line);
            r.blend(311-a/2,269,a+18,21,Ink,.84f);centre(320,zh?274:276,line,Gold);
        }
        if(g.mode==Mode::Playing&&g.echoTrack.id<0&&!fight&&g.questNoticeTime<=0){
            auto line=loft::skyCue(g);
            if(line.empty())line=duet::cue(g);
            if(tide::local(g)>=0)line=fathoms::caption(g);
            if(stairs::onDrain(g))line=tr("W  爬上检修梯","W  Climb the service ladder");
            if(!line.empty()){
                const auto& echo=g.refrain;
                int n=r.textWidth(line),left=320-n/2;
                r.blend(left-17,287,n+34,22,Ink,.9f);
                gem(left-9,298,3,Gold);gem(left+n+8,298,3,Teal);
                centre(320,zh?292:294,line,White);
                if(echo.answer>0)box(left,307,int(n*echo.answer/duet::interval),2,Teal);
                else if(echo.stored>0&&echo.last.district>=0)box(left,307,int(n*echo.stored/duet::memory),2,Gold);
            }
        }
        if(g.echoTrack.id>=0&&!fight&&g.questNoticeTime<=0&&g.mode==Mode::Playing){
            auto line=relay::cue(g);
            if(!line.empty()){
                int n=r.textWidth(line),left=320-n/2;
                r.blend(left-16,289,n+32,21,Ink,.87f);
                gem(left-8,299,3,Gold);gem(left+n+7,299,3,Teal);
                centre(320,zh?294:296,line,White);
                auto& s=g.echoTrack;
                if(s.held>=0&&!relay::landed(s))
                    box(left,308,int(n*s.age*30/std::max(1,s.n-1)),1,Teal);
            }
        }
        if(longNight&&g.nearObject<0){
            const auto& s=routeView.sites[city::location(g)];
            bool atMouth=s.chamber&&(std::abs(p.x-s.west)<71&&std::abs(p.y-s.upperWest)<9);
            atMouth|=s.chamber&&(std::abs(p.x-s.east)<71&&std::abs(p.y-s.upperEast)<9);
            if(atMouth){
                std::string sign=tr("[S + 空格]  下井","[S + Space]  Descend");
                int width=r.textWidth(sign)+22;
                r.blend(320-width/2,308,width,22,Ink,.84f);
                centre(320,zh?313:315,sign,Teal);
            }
        }
        if(!g.dive.riding()&&g.nearObject>=0&&g.nearObject<int(g.room().objects.size())&&
           !city::invisible(g,g.room().objects[g.nearObject])){
            const auto& o=g.room().objects[g.nearObject];
            bool shiftHere=city::needsShift(g,o);
            std::string s=(shiftHere?"[Q]  ":"[E]  ")+r.localized(city::markerName(g,o));
            s=clipped(r,s,472);int width=r.textWidth(s);
            int x=std::clamp(int((o.x-g.cameraX)*UiW/ScreenW)-width/2,9,631-width);
            // Keep the verb by the door unless it would cover the player's
            // head, an airborne attacker, or the double-knot parry signal.
            int foot=int((o.y-g.cameraY)*UiH/ScreenH);
            int y=std::clamp(foot-61,93,291);
            bool crowded=false;
            for(const auto& e:g.enemies){
                if(e.dead)continue;
                int u=int((e.x-g.cameraX)*UiW/ScreenW),v=int((e.y-g.cameraY)*UiH/ScreenH);
                int pad=e.kind>=10?58:26;
                if(u>=x-pad&&u<=x+width+pad&&v>=foot-120&&v<=foot+32){crowded=true;break;}
            }
            int hero=int((p.y-g.cameraY)*UiH/ScreenH);
            if(crowded||std::abs(hero-y)<45){
                int high=std::min(foot,hero)-(fight?145:122);
                if(high>=93&&!(g.questNoticeTime>0&&high<146))y=high;
                else if(std::max(foot,hero)+21<286)y=std::max(foot,hero)+21;
                else y=std::clamp(high,93,276);
            }
            if((o.kind==ObjectKind::Ferry||o.kind==ObjectKind::WindPost||o.kind==ObjectKind::Bedside||duet::district(g)>=0)&&!fight&&foot+24<=263&&std::abs(hero-foot)<28)
                y=foot+24;
            if(o.kind==ObjectKind::BellShell&&o.id%8==0&&!fight){
                // The boarding cradle occupies the space above the post.
                if(foot+21<=261)y=foot+21;
                else x=std::clamp(int((o.x-g.cameraX)*UiW/ScreenW)+(o.id==40?-width-23:23),9,631-width);
            }
            r.blend(x-6,y-4,width+12,zh?20:16,Ink,.91f);txt(x,y,s,shiftHere?Teal:Gold);
        }
        if(longNight&&!fight&&routeView.fieldTime>0&&g.messageTime<=0){
            auto line=w(city::episode(g,casebook.current).clue);
            int width=std::clamp(30+r.textWidth(line),271,384),x=320-width/2;
            int h=29+14*int(wrapped(r,width-20,line).size());
            r.blend(x,332-h,width,h,Ink,.9f);box(x,332-h,2,h,Gold);
            txt(x+12,338-h,tr("新物证    V  卷宗  /  R  验物","New evidence    V  Casebook  /  R  Inspect"),Gold);
            wrapLines(r,x+12,355-h,width-20,line,White,3,14);
        }
        if(g.messageTime>0&&!g.message.empty()){
            int width=std::min(533,std::max(193,r.textWidth(g.message)+28));
            int n=std::min(4,int(wrapped(r,width-24,g.message).size())),h=10+14*n;
            int x=(640-width)/2;
            r.blend(x,333-h,width,h,Ink,.92f);
            wrapLines(r,x+12,339-h,width-24,g.message,White,4);
        }
        if(g.questNoticeTime>0&&!g.questNotice.empty()&&(!longNight||g.questNoticeTime>3.7f)){
            int width=std::min(445,std::max(151,r.textWidth(g.questNotice)+24)),x=320-width/2;
            int n=std::min(2,int(wrapped(r,width-24,g.questNotice).size()));
            r.blend(x,99,width,10+14*n,Ink,.85f);wrapLines(r,x+12,104,width-24,g.questNotice,Teal,2);
        }else if(g.toastTime>0&&!g.toast.empty()){
            int width=std::min(340,r.textWidth(g.toast)+18);
            int pos=320-width/2,base=fight?79:41;
            if(!fight||!longNight){
                r.blend(pos,base,width,19,Ink,.83f);
                txt(pos+7,base+(zh?3:6),clipped(r,g.toast,width-12),g.toastTime>2.5f?0xff8775:Muted);
            }
        }
        if(g.muted)txt(576,322,"MUTED",Muted);
        if(g.debug)txt(8,324,"ROOM "+std::to_string(g.roomId)+" POS "+std::to_string(int(p.x))+","+std::to_string(int(p.y)),White);
    }
    void keeper(int x,int y,int scale){
        QuayResident(r,g,x,y,scale,1,8,true,false).trader();
    }
    void peddler(int x,int y,int scale=1){
        QuayResident(r,g,x,y,scale,1,8,false,false).trader();
    }
#include "render_atlas.inc"
    void ledger(){
        int chapter=routeView.tab,entry=routeView.tab*city::casesPerDistrict+routeView.selection;
        auto& d=city::district(chapter);auto ep=city::episode(g,entry);
        auto& rec=casebook.book[entry];
        frame(tr("暮临下街   /   长夜卷宗","Downbell   /   Casebook"),std::to_string(casebook.unlocked+(casebook.book.back().complete?1:0))+" / "+std::to_string(city::caseCount));
        uiButton(51,60,30,21,"<",false);uiButton(229,60,30,21,">",false);
        centre(155,zh?64:66,clipped(r,w(d.name),143),Gold);
        for(int a=0;a<city::casesPerDistrict;a++){
            int n=chapter*city::casesPerDistrict+a;
            bool seen=n<=casebook.unlocked,selected=routeView.selection==a;
            int v=86+a*22;
            if(selected)box(53,v,203,20,0x3d3335);
            gem(60,v+10,2,seen?casebook.book[n].complete?Teal:Gold:0x3c4b52);
            txt(68,v+(zh?4:6),seen?clipped(r,city::caseTitle(g,n),182):"---",selected?Gold:seen?White:Muted);
        }
        box(264,66,1,236,0x3c3a3e);
        int flag=1<<chapter;
        bool verified=g.save.funerals.verified&flag;
        bool known=g.save.funerals.witnessed&flag;
        bool found=city::canInspect(g,entry);
        box(275,67,305,25,0x182534);
        txt(280,74,clipped(r,w(d.witness),179),Teal);
        std::string flip=routeView.letterPage?tr("Q   案情  >","Q   Case  >"):tr("Q   线索  >","Q   Clues  >");
        txt(571-r.textWidth(flip),zh?74:76,flip,Gold);
        if(found)uiButton(486,93,93,23,city::traced(g,entry)?tr("R  余音","R  Echo"):tr("R  拓片","R  Print"),false);
        if(routeView.letterPage){
            auto& witness=city::testimony(chapter);
            txt(278,98,found?tr("第五站物证","Evidence / Stop 5"):tr("第五站   尚未查清","Stop 5   Awaiting evidence"),Gold);
            wrapLines(r,278,117,300,found?w(ep.clue):tr("办完第五站的委托，在现场寻找物证。","Resolve the fifth stop to recover the clue."),White,2,14);
            txt(278,152,verified?tr("已核实   ","Signed   ")+w(witness.voice):known?tr("回物质界对证","Confirm in Matter"):tr("未听取亡者证词","Statement missing"),Teal);
            std::string note=verified?w(witness.consequence):known?w(witness.story):
                tr("第 1、5、10 站的委托人旁。切到灵界询问亡者，再回物质界对证。","At the witness chair at stop 1, 5 or 10, shift to Spirit. Hear the dead and compare their accounts in Matter.");
            wrapLines(r,278,171,300,note,White,5,13);
        }else{
            txt(278,98,clipped(r,w(ep.name),found?201:298),Gold);
            wrapLines(r,278,119,300,w(ep.lead),White,4);
            if(rec.complete)wrapLines(r,278,182,300,w(ep.discovery),0xb9c3b7,4);
            else if(city::isActive(g)&&casebook.current==entry)wrapLines(r,278,182,300,city::goal(g,city::tracked(g)),0xe6bd7b,4);
        }
        std::string label=tr("隐匣 ","Caches ")+std::to_string(bits(rec.found))+"/"+std::to_string(city::siteCount);
        txt(278,248,clipped(r,label,82),Violet);
        uiButton(363,240,108,26,tr("F  私事","F  Mystery"),false);
        uiButton(475,240,105,26,tr("G  故人","G  Friends"),false);
        std::string go=city::isActive(g)&&entry==casebook.current?tr("继续探索","Keep exploring"):rec.complete?tr("重访 · 保留清场记录","Return to the cleared street"):tr("前往调查","Follow this case");
        uiButton(275,275,298,28,go,true);
    }
    int bits(unsigned n){int k=0;while(n){n&=n-1;k++;}return k;}
    void crests(){
        int selected=routeView.selection;
        frame(tr("铭印   /   继承三段记忆","Crests   /   Carry three memories"),
            std::to_string(bits(casebook.owned))+" / "+std::to_string(city::crestCount));
        for(int i=0;i<city::crestCount;i++){
            int a=57+i%6*56,b=84+i/6*51;
            bool lit=(casebook.owned&(1u<<i)),equipped=city::hasCrest(g,i);
            box(a,b,50,45,selected==i?0x453032:equipped?0x183839:0x162433);
            C c=selected==i?Gold:equipped?Teal:lit?Violet:0x36485b;
            ln(a,b,a+49,b,c);
            sigil(r,a+25,b+22,i,c,11);
            if(equipped)gem(a+43,b+36,3,Teal);
        }
        for(int i=0;i<3;i++){
            int id=casebook.crests[i];
            uiButton(57+109*i,254,103,35,std::to_string(i+1)+"  "+(id<0?tr("空位","Empty"):w(city::crestName(id))),routeView.tab==i);
        }
        txt(406,86,w(city::crestName(selected)),Gold);
        wrapLines(r,406,110,170,w(city::crestEffect(selected)),White,5);
        bool owned=(1u<<selected)&casebook.owned;
        std::string help=owned?tr("回车装卸。位置满时按 1 至 3 选替换位。","Enter to equip or remove. Use 1 to 3 to choose a slot."):
            tr("找屋顶和暗室里的紫色隐匣。","Search roofs and hidden rooms for violet caches.");
        wrapLines(r,406,215,170,help,owned?Teal:Muted,5);
    }
    void machine(){
        using M=city::Machine;
        const auto& b=routeView.machine;
        bool tide=b.kind==M::Tide;
        frame(w(city::machineName(b.kind)),tr("步数 ","Moves ")+std::to_string(b.moves));
        int n=b.n,s=192/n;
        constexpr C tint[]={0xe7ac69,0x6fd0c6,0xb3a0ed,0xd66f78,0x87b871,0x6d9fd6};
        int cx=76,cy=87;
        auto path=b.flow();
        box(cx-3,cy-3,198,198,0x544136);
        for(int i=0;i<n*n;i++){
            int x=cx+i%n*s,y=cy+i/n*s,a=x+s/2,v=y+s/2;
            bool lit=path&(1ull<<i),selected=b.cursor==i&&!tide;
            box(x,y,s,s,selected?Gold:0x29384a);
            box(x+1,y+1,s-2,s-2,selected?0x39303a:0x101c2a);
            C c=lit?Teal:0x7d8991;
            if(b.help==i&&!tide){box(x+3,y+2,s-6,2,Teal);gem(x+6,y+6,2,Gold);}
            if(b.kind==M::Circuit){
                constexpr int dx[]={0,1,0,-1},dy[]={-1,0,1,0};
                for(int k=0;k<4;k++)if(b.board[i]&(1<<k)){
                    for(int j=-2;j<=2;j++)ln(a+j*dy[k],v+j*dx[k],a+j*dy[k]+dx[k]*s/2,v+j*dx[k]+dy[k]*s/2,j==-2?0xb58054:j==2?0x684937:c);
                }
                r.circle(a,v,6,0x95694a);r.circle(a,v,4,c);gem(a,v,1,lit?White:Ink);
            }else if(b.kind==M::Dial){
                auto clock=[&](int pos,int len,C col,int start){
                    float ang=pos*1.570796f-1.570796f;
                    int x1=a+int(std::round(std::cos(ang)*start)),y1=v+int(std::round(std::sin(ang)*start));
                    int x2=a+int(std::round(std::cos(ang)*len)),y2=v+int(std::round(std::sin(ang)*len));
                    ln(x1,y1,x2,y2,col);gem(x2,y2,2,col);
                };
                r.circle(a,v,s/2-5,0x314558);r.circle(a,v,s/2-6,0x161c2c);
                clock(b.goal[i],s/2-5,Gold,s/2-7);
                clock(b.board[i],s/2-10,b.board[i]==b.goal[i]?Teal:White,0);
                gem(a,v,2,Gold);
            }else if(b.kind==M::Runes){
                if(b.board[i]){r.glow(a,v,s/2,Gold,.31f);sigil(r,a,v,2,Gold,s/4);gem(a,v,3,White);}
                else sigil(r,a,v,2,0x364754,s/4);
            }else if(b.kind==M::Tide){
                sigil(r,a,v,b.board[i],tint[b.board[i]],s/4);
                gem(x+s-7,y+7,4,tint[b.goal[i]]);gem(x+s-7,y+7,1,b.goal[i]==b.board[i]?White:Ink);
                txt(x+3,y+3,std::to_string(b.goal[i]+1),tint[b.goal[i]]);
            }else if(b.kind==M::Lens){
                if(b.board[i]!=2){
                    int sign=b.board[i]?1:-1;
                    for(int j=-2;j<=2;j++)ln(a-s/3,v-s/3*sign+j,a+s/3,v+s/3*sign+j,j==0?White:c);
                }else{gem(a,v,7,c);gem(a,v,5,0x121e2c);}
            }else if(b.kind==M::Loom){
                if(b.board[i]<0){gem(a,v,4,0x38605b);gem(a,v,2,0x131e2a);}
                else if(b.first==i||b.miss==i){
                    sigil(r,a,v,b.board[i],tint[b.board[i]%6],s/4);centre(a,v+s/4+1,std::to_string(b.board[i]+1),White);
                }else{gem(a,v,s/4,0x524669);gem(a,v,s/4-2,0x1e2a41);gem(a,v,2,Violet);}
            }
        }
        if(tide){
            for(int i=0;i<n;i++){
                int y=cy+s/2+i*s,x=cx+s/2+i*s;
                int l=58;
                C east=b.cursor==i?Gold:Muted,south=b.cursor==i+n?Gold:Muted;
                if(b.cursor==i)box(50,y-10,22,21,0x634539);
                if(b.cursor==i+n)box(x-10,61,21,21,0x634539);
                ln(l,y,l+8,y,east);ln(l+5,y-3,l+8,y,east);ln(l+5,y+3,l+8,y,east);
                ln(x,67,x,75,south);ln(x-3,72,x,75,south);ln(x+3,72,x,75,south);
            }
        }
        if(b.kind==M::Lens){
            int dest=cy+b.targetBeam*s+s/2;
            box(cx-10,cy+s/2-3,8,7,Teal);box(cx+192,dest-6,10,12,Gold);box(cx+192,dest-4,7,8,Ink);
            int dir=1,row=0,col=0,oldX=cx-8,oldY=cy+s/2;
            for(int j=0;j<4*n*n&&row>=0&&row<n&&col>=0&&col<n;j++){
                int x=cx+col*s+s/2,y=cy+row*s+s/2;
                ln(oldX,oldY,x,y,0xffed83);
                if(b.board[row*n+col]<2)dir^=b.board[row*n+col]?3:1;
                int dx=dir==1?1:dir==3?-1:0,dy=dir==2?1:dir==0?-1:0;
                oldX=x+dx*s/2;oldY=y+dy*s/2;
                ln(x,y,oldX,oldY,0xffed83);col+=dx;row+=dy;
            }
        }
        txt(331,84,city::caseTitle(g,casebook.current),Gold);
        wrapLines(r,331,110,240,w(city::machineRule(b.kind)),White,5,15);
        txt(331,193,b.help<0?tr("鼠标点选，或方向键和回车","Click, or use arrows and Enter"):
            tr("金色边框标明建议的一步。","Gold marks a suggested move."),Teal);
        for(int i=0;i<3;i++){
            std::string label=i==0?tr("1 提示","1 Hint"):i==1?tr("2 撤销","2 Undo"):tr("3 重置","3 Reset");
            uiButton(330+i*81,214,76,24,label,b.help>=0&&i==0);
        }
        wrapLines(r,331,258,233,tr("Esc 暂离。重新接触机关可再次尝试。","Esc to leave. Return to this device for a fresh attempt."),Muted,3);
    }
#include "render_post.inc"
    void letter(){
        const auto& d=city::district(casebook.current/city::casesPerDistrict);
        const auto& ep=city::episode(g,casebook.current);
        std::string title=city::caseTitle(g,casebook.current);
        std::string name=(g.spirit?tr("卷中手记  ·  ","Case notes  /  "):std::string())+w(d.witness),main,extra;
        std::vector<std::string> buttons;
        int ch=casebook.current/city::casesPerDistrict;
        bool last=casebook.current%city::casesPerDistrict==city::casesPerDistrict-1;
        switch(routeView.panel){
        case P::Harbour:
            title=tr("暮临下街   /   第三声钟","Downbell   /   The Third Bell");
            name=tr("封在铜门里的检修线","The line inside the door");
            main=casebook.book[0].accepted?tr("有人把一截粉笔塞进锁眼旁的墙缝里。你上次走到的地方，旁边又多了一行小字。「听筒还通。我等着。穗。」","There is chalk by the lock. A new line under your last entry. ‘The pipe is still open. I'm here. Sui.’"):
                tr("传令管每隔一阵就重复「二号闸已撤空」。贴近门缝的小管却能听到有人喘气。「是谁把我哥的声音接上去的？求你，先去问我娘。她住暮钟下街。」","The main pipe repeats the all-clear. In a thin tube by the lock you hear someone breathing. ‘Who put my brother on that line? Please. Ask Mum first. She lives on Downbell Row.’");
            if(casebook.outcome)main=g.save.bosses[2]?
                tr("两处传动都已经停下。门旁贴着阿荻留给你的纸条。「穗换了门闩。回来记得推，别把自己关在外面。」",
                   "Both drives are quiet. A note from Adi. ‘Sui replaced the latch. Push when you come back or you'll be stuck outside.’"):
                tr("街侧已经锁住，王冠机还在空转。你可以回访街坊，或向东去查是谁敲响了水下的第三声。",
                   "The street brake holds. The Crown is still turning. Revisit the wards or head east to trace the third stroke.");
            else if(g.save.bosses[2])main=tr("王冠机停了，门里却还有一截传动轴在响。穗从细管里叫你。「门底下还有一套。帮我找到它的制动销。」",
                "You stopped the Crown but a shaft still turns below. Sui calls through the narrow pipe. ‘A second drive down here. Help me find the brake pin.’");
            extra=city::caseTitle(g,casebook.page().complete?city::nextPage(g):casebook.current);
            buttons={casebook.book[0].accepted?tr("继续调查","Resume the case"):tr("用铜钥匙打开下街的门","Unlock the door to Downbell"),
                tr("翻阅卷宗","Browse the casebook"),tr("留在大陆","Stay on the mainland")};break;
        case P::Letter:
            if(casebook.current%10==0)main=w(d.opening);
            else main=ch&&casebook.verdict[ch-1]&&casebook.current%10==1?
                w(casebook.verdict[ch-1]==1?city::district(ch-1).aftermathMercy:city::district(ch-1).aftermathOath):
                w(city::episode(g,casebook.current-1).discovery);
            extra=w(ep.lead);
            buttons={casebook.page().accepted?tr("继续追查","Continue"):tr("记入卷宗","Take the case")};break;
        case P::Memory:
            main=w(ep.discovery);
            extra=tr("物证    ","Evidence    ")+w(ep.clue);
            buttons={last?(g.spirit?tr("展开证人留下的请求","Unfold the witness's request"):tr("听听证人的请求","Hear the witness")):tr("收存证词","File the testimony")};break;
        case P::Choice:
            main=w(d.question);
            extra=tr("两界核实  ","Verified  ")+std::to_string(bits(g.save.funerals.verified))+
                tr(" / 12。八地作证，且十二次裁决中有四到八次把决定留给各家，可请两界共同听证。"," / 12. With eight verified accounts and four to eight household rulings, both realms can testify together.");
            buttons={w(d.mercy),w(d.oath)};break;
        case P::Accord:{
            auto& p=city::meeting(g,routeView.station);
            name=w(p.name);main=w(p.request);
            if(routeView.sites[routeView.station].trial==city::Trial::Pact){
                extra=tr("魂屑 ","Shards ")+std::to_string(g.save.shards);
                extra+=g.save.shards<16?tr("    碎魂不足。可以亲自去，也能回来再试。","   Too few shards. Go in yourself or come back."):
                    tr("    亲自施救会受伤，至少保留 1 点生命。","   A direct rescue leaves at least 1 HP.");
                buttons={tr("引燃 16 碎魂 · 启动机械，补满药瓶    /    回信接应时再补一瓶","Drive it with 16 shards. Full flasks. Reply aid adds a flask"),
                         tr("亲自救人 · 最多受伤 17 点    /    回信接应时多回 14 生命","Go in. Rescue one. Lose up to 17 HP. Reply aid adds 14 HP")};
            }else{
                extra=tr("你们分头行动。另一件事交给同伴。","Split up. Your partner takes the other task.");
                buttons={tr("先取证 · 14 碎魂，满魂能    /    回信接应加 14 魂能","Evidence. 14 shards, full energy. Reply aid adds 14 energy"),
                         tr("先护送 · 满血，多救一人    /    回信接应延长护身","Escort. Full health, save one. Longer guard with reply aid")};
            }
            if(casebook.current<casebook.oldStreets){
                if(routeView.sites[routeView.station].trial==city::Trial::Pact)
                    buttons={tr("引燃 16 碎魂 · 启动机械，补满药瓶","Drive it with 16 shards. Full flasks"),
                             tr("亲自救人 · 最多受伤 17 点","Go in. Rescue one. Lose up to 17 HP")};
                else buttons={tr("先取证 · 14 碎魂，满魂能","Evidence. 14 shards, full energy"),
                              tr("先护送 · 满血，多救一人","Escort. Full health, save one")};
            }
            break;}
        case P::Fireside:{
            title=tr("路炉旁   /   ","By the fire   /   ")+w(city::siteName(routeView.sites[routeView.station].trial));
            name=city::firesideName(g,routeView.station);main=city::fireside(g,routeView.station);
            auto& log=casebook.page().sites[routeView.station];
            if(routeView.sites[routeView.station].trial==city::Trial::Refuge){
                extra=g.spirit?city::bedside(g,routeView.station,1):tr("两名生者在炉火旁落了脚。第三个人只能在灵界相见。",
                    "Two survivors have found shelter. You can only meet the third in Spirit.");
            }else{
                bool first=log.decisions==1,guard=routeView.sites[routeView.station].trial==city::Trial::Pact;
                extra=guard?(first?tr("你用碎魂启动了机械。","Your shards started the drive."):tr("你冒险把人救出来了。","You went in to bring someone out.")):
                    (first?tr("你负责带出了物证。","You secured the evidence."):tr("你先把证人送到了安全的地方。","You saw the witness to safety first."));
            }
            buttons={g.spirit?tr("Q   回到炉边","Q   Return to the fire"):tr("Q   听另一边的故事","Q   Hear the other side"),tr("E   继续旅途","E   Continue")};
            break;}
        case P::Conclusion:{
            bool end=casebook.current==city::caseCount-1;
            if(end){title=tr("终章   /   暮临下街","Epilogue   /   Downbell");main=city::outcome(g);}
            else if(last)main=w(casebook.verdict[ch]==1?d.aftermathMercy:d.aftermathOath);
            else main=w(city::episode(g,city::nextPage(g)).lead);
            if(!end)extra=tr("下一个线索 · ","Next lead · ")+city::caseTitle(g,city::nextPage(g));
            else extra=w(casebook.verdict[ch]==1?d.aftermathMercy:d.aftermathOath);
            buttons={end?tr("看看炉边的故人","Visit friends by the fire"):tr("继续追查","Follow the lead"),tr("回到大陆，保留进度","Return to the mainland and keep progress")};
            break;}
        default:return;
        }
        frame(title,city::playTime(casebook.ticks));
        box(60,74,86,114,0x29313f);box(62,76,82,110,0x101927);
        for(int i=0;i<41;i++){int h=int(std::sqrt(float(1681-i*i)));ln(103+i,117-h,103+i,180,0x1a2636);ln(103-i,117-h,103-i,180,0x1a2636);}
        r.glow(102,132,47,ch%2?0x9b5890:0xaa7636,.20f);
        bool showPrint=routeView.panel==P::Memory&&city::canInspect(g,casebook.current);
        if(!showPrint)sigil(r,103,113,ch,0x90674a,27);
        if(showPrint){
            Relief(r,g,103,130,1,casebook.current,g.spirit).draw();
            uiButton(53,192,101,23,tr("R  验物","R  Inspect"),true);
        }else if(routeView.panel==P::Accord){
            RoadCompany(r,g,routeView.station).actor(105,169,routeView.index,2);
        }else if(routeView.panel==P::Fireside){
            RoadCompany street(r,g,routeView.station);
            if(street.trial()==city::Trial::Refuge&&!g.spirit){
                street.actor(85,164,0,1,1);street.actor(121,164,2);
                gem(103,161,3,Gold);r.glow(103,161,22,Gold,.2f);
            }else street.together(103,171,2);
        }else if(g.spirit||routeView.panel==P::Harbour)guestBook(103,142);
        else witnessSprite(r,103,173,ch,g.time,2);
        for(int side:{-1,1}){gem(103+side*34,80,2,Gold);gem(103+side*34,180,2,Gold);}
        if(routeView.panel==P::Harbour||routeView.panel==P::Conclusion){
            uiButton(53,192,101,23,tr("F  窗页","F  Windows"),true);
        }else if(!showPrint)centre(103,195,clipped(r,w(d.name),110),Muted);
        txt(166,76,name,Teal);ln(165,94,575,94,0x3b4147);
        wrapLines(r,166,104,403,main,White,5,14);
        if(!extra.empty())wrapLines(r,166,181,403,extra,Gold,3,14);
        int size=int(buttons.size());
        if(routeView.panel==P::Fireside){
            uiButton(81,244,478,23,buttons[0],false);uiButton(81,274,478,23,buttons[1],true);
        }else for(int i=0;i<size;i++)uiButton(81,304-(size-i)*27,478,24,buttons[i],routeView.selection==i);
    }
    void panel(){
        if(g.mode!=Mode::Playing)return;
        switch(routeView.panel){
        case P::Atlas:atlas();break;
        case P::Ledger:ledger();break;
        case P::Lightbox:prints();break;
        case P::Device:machine();break;
        case P::Crests:crests();break;
        case P::Table:boardGame();break;
        case P::Post:mailDesk();break;
        case P::Windows:streetView();break;
        case P::Talk:case P::Evidence:case P::Answer:case P::Investigation:
        case P::Victory:case P::Reunion:case P::Echo:case P::Verify:case P::Signed:people();break;
        case P::None:break;
        default:letter();break;
        }
    }
};
