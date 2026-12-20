struct PackArt:JournalArt {
    using G=pack::Group;
    const pack::Inventory& inventory;
    const pack::State& a;
    PackArt(Renderer& rr,const Game& gg):JournalArt(rr,gg),inventory(gg.save.bag),a(gg.kit){}
    void dot(int x,int y,int size,C c){r.circle(x,y,size,c);}
    void grain(int x,int y,C c){r.pixel(x,y,c);}
    void flower(int x,int y,C c){
        C green=mix(c,0x427951,.65f);
        for(int k=0;k<5;k++){
            float f=k*1.256637f;
            int u=x+int(3.6f*std::cos(f)),v=y+int(3.6f*std::sin(f));
            dot(u,v,2,mix(c,Ink,.38f));dot(u,v-1,1,c);grain(u,v-2,mix(c,White,.55f));
        }
        dot(x,y,2,green);gem(x,y-1,1,Gold);
    }
    void thing(int x,int y,int id,bool lit=true){
        using namespace pack;
        C c=item(id).color;
        if(!lit)c=mix(c,0x30394a,.74f);
        C hi=mix(c,White,lit?.56f:.18f),half=mix(c,Ink,.47f),lo=mix(c,Ink,.76f);
        C edge=lit?0xffefc0:0x716573;
        C leaf=lit?0x5a946c:0x394f4e;
        if(id==Timber){
            for(int j:{-4,3}){
                for(int k=-4;k<=4;k++)ln(x-7,y+j+k+3,x+7,y+j+k-3,k==-3?c:k==2||k==4?lo:half);
                dot(x+7,y+j-3,4,lo);dot(x+7,y+j-3,3,c);dot(x+7,y+j-3,2,half);grain(x+7,y+j-4,hi);
            }
            ln(x-4,y-6,x,y+7,edge);ln(x-2,y-7,x+2,y+7,half);return;
        }
        if(id==Flint||id==Copper||id==Iron||id==Silver||id==Jade||id==Crystal||id==Cinder){
            for(int d:{-1,1,0}){
                int h=d==0?15+(id==Crystal||id==Jade?4:0):10;
                int w=d==0?5:4;
                for(int k=0;k<h;k++){
                    int u=x+d*(5+k/4),v=y+7-k;
                    int z=std::max(0,std::min({w,h-k-1,3+k}));
                    box(u-z-1,v,2*z+3,1,lo);box(u-z,v,z+1,1,c);
                    if(z>0)box(u+1,v,z,1,half);
                    grain(u-z,v,hi);
                    if(k==h-w)ln(u-z,v,u+1,v+2,hi);
                }
            }
            if(id==Cinder){gem(x,y,5,lo);gem(x,y,3,c);gem(x,y-1,1,edge);}return;
        }
        if(id==Dew||id==Lily||id==Reed||id==Seed){
            for(int d:{-1,1,0}){
                int h=d?8:15;
                int u=x+d*6,v=y+8-h;
                ln(x,y+9,u,v,leaf);
                ln(x,y+7,x+7,y+4,leaf);ln(x+1,y+7,x+5,y+5,mix(leaf,hi,.34f));
                if(id==Reed){box(u-1,v-3,3,7,half);box(u-1,v-3,2,6,c);grain(u,v-3,hi);}
                else if(id==Seed){dot(x,y+5,5,half);dot(x,y+5,3,c);grain(x-1,y+4,hi);}
                else flower(u,v,c);
            }return;
        }
        if(id==Morel||id==Bread){
            if(id==Bread){
                for(int i=-10;i<=10;i++){
                    int h=int(std::sqrt(105.f-i*i)*.72f);
                    box(x+i,y-h+1,1,h+5,half);box(x+i,y-h,1,h+3,c);
                    grain(x+i,y-h,hi);
                }
                for(int k=-1;k<=1;k++)ln(x+4*k-1,y-4,x+4*k+1,y-1,half);
                return;
            }
            for(int i:{0,-1,1}){
                int v=y+(i?2:-5),u=x+6*i;
                box(u-1,v,3,y+9-v,edge);
                for(int j=-5;j<=5;j++){
                    int k=(25-j*j)/5;
                    box(u+j,v-k,1,k+2,half);box(u+j,v-k,1,k,c);grain(u+j,v-k,hi);
                }
                grain(u-2,v-2,edge);
            }return;
        }
        if(id==Flax||id==Fang||id==Wind){
            for(int k=-9;k<=9;k++){
                int w=std::min(7,(100-k*k)/12);
                int u=x+(id!=Flax?k*k/10-2:0),v=y+k;
                if(id!=Flax)w=(10-k)/3;
                box(u-w,v,2*w+1,1,half);box(u-w,v,w+1,1,c);
                grain(u-w,v,hi);if(id==Flax&&k%4==0)ln(u-w,v,u+w,v-3,hi);
            }
            if(id==Wind){dot(x+1,y-6,3,lo);for(int i=0;i<3;i++)grain(x-1,y-2+3*i,lo);}
            if(id==Fang)ln(x-8,y-6,x+3,y-5,0x93523e);
            return;
        }
        if(id==Torch){
            box(x-5,y-8,11,17,half);box(x-3,y-6,7,12,c);box(x-1,y-4,3,8,hi);
            for(int d:{-1,1})box(x-7,y+7*d,15,3,edge);
            if(lit)r.glow(x,y,15,c,.2f);
            return;
        }
        // Different stoppers, wax rings and liquid levels.
        int rad=id==Bomb?9:id==Salt?6:7;
        dot(x,y+2,rad+1,lo);dot(x,y+2,rad,half);dot(x-1,y+2,rad-2,c);
        box(x-3,y-8,7,6,half);box(x-2,y-8,2,5,hi);box(x-4,y-10,9,3,edge);
        box(x-5,y-4,11,1,lo);box(x-4,y-2,9,1,hi);
        ln(x-4,y,x-4,y+3,hi);
        if(id==Bomb){ln(x,y-9,x+6,y-11,edge);gem(x+6,y-11,2,c);gem(x,y+3,4,lo);}
        else{gem(x+1,y+3,3,half);grain(x+1,y+3,edge);}
    }
    void emblem(G group,int n,int x,int y,bool lit){
        if(group==G::Workshop){auto& v=pack::book()[n];group=v.group;n=v.result;}
        if(group==G::Tickets){ticketStamp(r,x,y,n,lit);return;}
        if(group==G::Goods){thing(x,y,n,lit);return;}
        C c=pack::gear(group,n).color;
        if(group==G::Spirit){
            r.glow(x,y,15,c,.14f);sigil(r,x,y,n,c,10);gem(x,y,2,White);
        }else if(group==G::Flesh){
            for(int d:{-1,1}){
                for(int j=0;j<7;j++)ln(x+d*(3+j),y-4,x+d*(4+j),y+5-j/2,mix(c,Ink,.38f));
                ln(x+d*6,y-4,x+d*(n==1?13:9),y-10,c);
                ln(x+d*5,y-2,x+d*2,y,Ink);
                grain(x+d*4,y-2,White);
            }
            gem(x,y-6,5,c);gem(x,y+3,5,c);gem(x,y+1,2,Ink);
            if(n==2||n==7)for(int j=-2;j<=2;j++)box(x+3*j,y-10,1,7-std::abs(j),Gold);
            if(n==6)flower(x+5,y+5,c);
        }else{
            int v=n%3;
            if(n==7||n==10||n==12){
                dot(x,y,10,c);dot(x,y,8,mix(c,Ink,.7f));
                sigil(r,x,y,n,c,7);gem(x,y,2,White);
            }else if(n==4){
                for(int i=-11;i<=11;i++)grain(x+7-i*i/10,y+i,c);
                ln(x-5,y-11,x-5,y+11,Muted);ln(x-10,y,x+11,y,Gold);
            }else{
                for(int j=-1;j<=1;j++)ln(x-9,y+9+j,x+7,y-7+j,j==0?c:0x5b5360);
                ln(x-8,y+2,x-1,y+9,Gold);
                if(n==3||n==8)for(int j=-2;j<=2;j++)ln(x+1+j,y-11,x+11+j,y-1,c);
                else if(n==5||n==11||n==2)gem(x+6,y-6,5,c);
                else{ln(x-2,y,x+10,y-11,c);ln(x,y+1,x+10,y-11,White);}
                if(v==0)ln(x-11,y+6,x+4,y-9,c);
            }
        }
        if(!lit)r.blend(x-14,y-13,29,27,0x0c1623,.55f);
    }
    bool equipped(G tab,int k){
        return tab==G::Flesh?int(g.player.body)==k:tab==G::Spirit?int(g.player.soul)==k:
               tab==G::Tickets?g.save.album.worn==k:tab==G::Arms&&int(g.player.weapon)==k;
    }
    void forge(){
        G t=g.forgeTab==0?G::Flesh:g.forgeTab==1?G::Spirit:G::Arms;
        int count=pack::slots(t);
        for(int k=0;k<count;k++){
            bool lit=pack::owns(g,t,k),sel=k==g.selected;
            int x=70+k/7*135,y=116+k%7*23;
            if(sel){box(x,y,132,22,0x30363a);box(x,y,2,22,Gold);}
            if(equipped(t,k))gem(x+7,y+11,2,Teal);
            txt(x+13,zh?y+5:y+7,clipped(r,(lit?"":"? ")+pack::name(g,t,k),115),sel?Gold:lit?White:Muted);
        }
        ln(344,116,344,267,0x3e4952);
        int n=std::clamp(g.selected,0,count-1);
        bool lit=pack::owns(g,t,n);
        C paint=pack::gear(t,n).color;
        r.glow(383,146,32,paint,.18f);
        if(t==G::Flesh)r.playerSprite(383,166,Body(n),1,g.time,false,g.spirit);
        else if(t==G::Arms)weaponSprite(r,376,152,Weapon(n),1);
        else sigil(r,382,145,n,paint,18);
        txt(411,127,pack::name(g,t,n),paint);
        txt(411,147,equipped(t,n)?tr("已装备","Equipped"):lit?tr("已解锁","Available"):tr("尚未取得","Unclaimed"),lit?Teal:Muted);
        wrapLines(r,358,181,206,pack::detail(g,t,n),White,5,13);
        bool made=pack::recipeFor(t,n)>=0;
        if(lit||made)uiButton(355,245,214,26,lit?tr("Enter   装备","Enter  Equip"):tr("Enter   查看此配方","Enter  See this recipe"),false);
        else txt(358,251,pack::source(g,t,n),Gold);
    }
    void bag(){
        auto tab=a.tab;
        int selected=std::clamp(a.selection,0,pack::slots(tab)-1);
        bool kiln=pack::forgeNear(g);
        frame(tr("铸魂师的行囊","The smith's pack"),tr("魂屑  ","Shards  ")+std::to_string(g.save.shards));
        std::string titles[]={tr("行囊","Satchel"),tr("配方","Workshop"),tr("肉体","Bodies"),tr("灵魂","Souls"),tr("武器","Weapons"),tr("车票","Tickets")};
        for(int i=0;i<pack::tabCount;i++)uiButton(50+i*90,61,87,23,titles[i],int(tab)==i);
        for(int i=0;i<pack::slots(tab);i++){
            int x=53+i%6*48,y=92+i/6*37;
            bool sel=i==selected;
            bool lit=pack::owns(g,tab,i);
            C ink=sel?0xf2c475:lit?0x4e6469:0x2b3341;
            box(x,y,45,34,ink);box(x+1,y+1,43,32,sel?0x34313a:0x141e2d);
            if(sel){
                box(x+2,y+2,41,1,0x8a5f46);gem(x+3,y+16,2,Gold);
            }
            if(tab==G::Workshop){
                const auto& v=pack::book()[i];
                bool make=!v.kiln||kiln;
                for(auto c:v.costs)if(c.amount>inventory.stock[c.id])make=false;
                if(v.group!=G::Goods&&lit)gem(x+5,y+6,2,Teal);
                else if(make)gem(x+5,y+6,2,Gold);
                lit=true;
            }else if(equipped(tab,i))gem(x+5,y+6,2,Teal);
            emblem(tab,i,x+21,y+16,lit);
            if(tab==G::Goods&&inventory.stock[i]>0){
                auto amount=std::to_string(inventory.stock[i]);
                int l=x+42-r.textWidth(amount);
                r.blend(l-2,y+23,r.textWidth(amount)+4,10,Ink,.83f);
                txt(l,y+24,amount,White);
            }
        }
        ln(348,90,348,301,0x3f4950);
        auto product=tab==G::Workshop?pack::book()[selected]:pack::Recipe{tab,selected,false,{}};
        C accent=pack::gear(tab,selected).color;
        r.glow(382,112,20,accent,.19f);
        emblem(tab,selected,382,111,true);
        std::string label=pack::name(g,tab,selected);
        if(product.count>1)label+="  x"+std::to_string(product.count);
        txt(404,96,clipped(r,label,175),accent);
        bool have=pack::owns(g,tab,selected);
        std::string sub;
        if(tab==G::Goods)sub=tr("持有  ","In pack  ")+std::to_string(inventory.stock[selected]);
        else if(tab==G::Workshop)sub=!product.kiln?tr("随身制作","Make anywhere"):
            kiln?tr("炉火可用","Forge in reach"):tr("需要炉火","Requires a forge");
        else if(equipped(tab,selected))sub=tr("当前装备","Equipped");
        else sub=have?tr("已取得","Available"):tr("未取得","Unclaimed");
        txt(404,115,sub,Muted);ln(359,134,575,134,0x424446);
        wrapLines(r,359,142,215,pack::detail(g,tab,selected),White,4,13);
        std::string action;
        if(tab==G::Workshop){
            for(int k=0;k<3;k++){
                auto c=product.costs[k];if(!c.amount)continue;
                int b=197+17*k;
                auto haveN=inventory.stock[c.id];C color=haveN>=c.amount?Teal:0xf1917c;
                gem(364,b+5,3,pack::item(c.id).color);
                txt(375,b,pack::name(g,G::Goods,c.id),color);
                std::string value=std::to_string(haveN)+" / "+std::to_string(c.amount);
                txt(572-r.textWidth(value),b,value,color);
            }
            action=have&&product.group!=G::Goods?tr("装备","Equip"):tr("制作","Make");
        }else if(tab==G::Goods){
            action=selected<pack::Tea?tr("查看配方","Find recipe"):tr("使用","Use");
            if(selected==pack::Seed)action=tr("查看用法","How to plant");
            if(selected<pack::Tea)
                uiButton(359,215,218,25,a.pin==selected?tr("F   取消追踪","F   Stop tracking"):
                    tr("F   寻找这种材料","F   Find this resource"),a.pin==selected);
            else centre(468,225,tr("按 1 至 4 放入快捷栏","1 - 4  Assign to belt"),Muted);
        }else if(tab==G::Tickets){
            action=have?tr("装备车票","Equip ticket"):tr("查看地点","View location");
            const auto& station=tram::at(selected);
            ticketStamp(r,112,195,selected,have,3);
            txt(166,174,w(station.name),Gold);
            wrapLines(r,166,193,168,w(station.place),White,3,13);
            ln(59,228,328,228,0x41414a);
            wrapLines(r,58,237,275,have?w(station.memory):w(station.lead),0xb5babc,5,13);
            wrapLines(r,359,206,215,tr("在楼上找旧照，修好车站后可以获得车票。每次装备一张。","Find a photo upstairs. Repair the stop, then wear one ticket at a time."),Muted,3,13);
        }else{
            bool recipe=pack::recipeFor(tab,selected)>=0;
            action=have?tr("装备","Equip"):recipe?tr("查看配方","View recipe"):tr("查看来源","Source");
            if(tab==G::Flesh)r.playerSprite(458,238,Body(selected),1,g.time,true,g.spirit);
            if(tab==G::Arms)weaponSprite(r,450,228,Weapon(selected),1,true);
            if(tab==G::Spirit)sigil(r,461,221,selected,accent,16);
        }
        uiButton(359,252,218,25,"Enter   "+action,true);
        if(tab==G::Goods){
            txt(54,242,tr("快捷栏   /   探索时按数字使用","Belt   /   use while exploring"),Muted);
            for(int i=0;i<4;i++){
                int k=inventory.hot[i],x=54+72*i;
                thing(x+33,271,k);box(x,282,69,19,0x202c37);
                txt(x+4,287,std::to_string(i+1),Gold);
                txt(x+23,287,"x"+std::to_string(inventory.stock[k]),inventory.stock[k]?Teal:Muted);
            }
        }else if(tab==G::Workshop){
            txt(55,285,tr("金点 可制作     青点 已铸成","Gold  Ready     Teal  Forged"),Gold);
        }
        if(a.notice>0)centre(467,287,clipped(r,a.note,223),Gold);
        else if(tab==G::Tickets)centre(467,287,tr("末班车    通车  ","Last tram   Reopened   ")+std::to_string(tram::restored(g.save.album))+" / 7",Teal);
        else if(tab==G::Workshop&&pack::shortage(g,selected)>=0)
            centre(467,287,tr("F  寻找缺料   或点击原料","F  Track missing or click ingredient"),Gold);
        else if(a.pin>=0)centre(467,287,tr("追踪   ","Tracking   ")+pack::name(g,G::Goods,a.pin),Teal);
        else if(g.save.funerals.meal>=0)centre(467,287,clipped(r,w(wake::setting(g.save.funerals.meal).dish)+"   "+w(wake::setting(g.save.funerals.meal).effect),224),Gold);
        else centre(467,287,tr("G  枝条搭桥    F  拆取","G  Grow step   F  Recover"),Muted);
        ln(53,305,588,305,0x32404b);
        centre(320,zh?308:311,tr("Q / Tab  换页     方向键选择     B / Esc  收起","Q / Tab  Pages      Arrows  Select      B / Esc  Close"),Muted);
    }
    void resources(){
        int cx=int(g.cameraX),cy=int(g.cameraY);
        if(a.pin>=0&&a.pinX>=0){
            int x=a.pinX*16+8-cx,y=a.pinY*16-24-cy;
            C c=pack::item(a.pin).color;
            for(int i=0;i<3;i++){
                ln(x-5,y-4*i,x,y+4-4*i,Ink);ln(x+5,y-4*i,x,y+4-4*i,Ink);
                ln(x-5,y-1-4*i,x,y+3-4*i,c);ln(x+5,y-1-4*i,x,y+3-4*i,c);
            }
            r.glow(x,y,21,c,.22f);
        }
        if(!inventory.changed.empty()){
            const auto& m=g.room();
            for(int ty=std::max(1,cy/Tile-1);ty<std::min(m.h-1,1+(cy+ScreenH)/Tile);ty++)
                for(int tx=std::max(1,cx/Tile-1);tx<std::min(m.w-1,1+(cx+ScreenW)/Tile);tx++){
                    if(m.at(tx,ty)!=TileKind::Air||!pack::handhold(g,tx,ty))continue;
                    int x=tx*16-cx,y=ty*16-cy;
                    for(int i=0;i<2;i++){
                        int k=hash(tx,ty+i)%4;
                        int u=x+2+k+i*5,v=y+3+i*8;
                        ln(u,v+1,u+5,v,0x100e1b);ln(u,v,u+4,v-1,g.spirit?0x77c1b8:0xb78752);
                        grain(u+1,v,Gold);
                    }
                }
        }
        for(size_t i=0;i<a.flora.size();i++){
            const auto& n=a.flora[i];
            int x=n.x-cx,y=n.y-cy;
            if(x< -32||x>=ScreenW+32||y< -28||y>ScreenH+45||n.gone)continue;
            auto c=pack::item(n.material).color;
            bool visible=pack::available(g,n);
            bool focus=a.aim.index==int(i);
            if(!visible){
                if(a.lamp>0||(casebook.familiar==0&&std::hypot(g.player.x-n.x,g.player.y-n.y)<146)){sigil(r,x,y-13,3,mix(c,Ink,.45f),8);gem(x,y-13,2,c);}
                continue;
            }
            C hi=mix(c,White,.62f),lo=mix(c,0x121528,.58f);
            unsigned seed=hash(n.col,n.row);
            if(n.draw==pack::Draw::Wood){
                // Broken bough with a pale cut face and late autumn sprigs.
                for(int j=0;j<3;j++){
                    int u=x-9+j*6,v=y-2-j;
                    for(int k=0;k<5;k++)ln(u-5,v-k,u+7,v-k-4,k?lo:c);
                    dot(u+7,v-6,3,c);dot(u+7,v-6,2,lo);grain(u+7,v-6,hi);
                }
                ln(x-8,y-7,x-15,y-23,c);ln(x-13,y-17,x-21,y-17,c);
                gem(x-20,y-18,2,Gold);gem(x-15,y-23,2,0xb9523c);
            }else if(n.draw==pack::Draw::Stone){
                for(int j=0;j<8;j++){
                    int u=x-13+int(hash(n.col,j)%24),v=y-3+int(hash(j,n.row)%11);
                    int h=3+int(hash(j,seed)%4);
                    for(int k=-h;k<=h;k++){
                        int w=(h-std::abs(k))*4/5;
                        box(u-w,v+k,2*w+1,1,k<0?c:lo);grain(u-w,v+k,hi);
                        if(k>0)grain(u+w,v+k,mix(lo,Ink,.38f));
                    }
                }
                ln(x-8,y+4,x-17,y+10,lo);ln(x+2,y+9,x+6,y+16,c);
            }else if(n.draw==pack::Draw::Pool){
                for(int j=-2;j<=2;j++){
                    int h=14+int(hash(j,n.row)%21),k=j*4;
                    ln(x,y,x+k,y-h,0x398b80);box(x+k-1,y-h,3,8,c);grain(x+k,y-h,hi);
                }
            }else{
                if(n.material==pack::Morel){thing(x-4,y-9,n.material);thing(x+8,y-12,n.material);}
                else if(n.draw==pack::Draw::Bud){ln(x-8,y,x,y-27,lo);ln(x+7,y,x,y-27,c);thing(x,y-16,n.material);}
                else thing(x,y-10,n.material);
            }
            float w=g.reducedMotion?.35f:.5f+.5f*std::sin(g.time*2+int(seed%23));
            int b=y-(n.draw==pack::Draw::Stone?9:24);
            r.glow(x,b+7,focus?30:19,c,focus?.31f:.12f+w*.08f);
            int u=x+3+int((seed%11))-6;
            grain(u,b-4,hi);
            if(w>.57f){ln(u-1,b-4,u+1,b-4,c);ln(u,b-6,u,b-2,c);grain(u,b-4,White);}
            if(focus||a.lamp>0){gem(x,b-9,4,Ink);gem(x,b-9,2,c);}
        }
        if(a.lamp>0)r.glow(int(g.player.x)-cx,int(g.player.y)-cy-16,139,0xf7cc72,.14f);
    }
    void action(){
        if(g.mode!=Mode::Playing||g.route.panel!=P::None||a.open)return;
        int cx=int(g.cameraX),cy=int(g.cameraY),x=int(g.player.x)-cx,y=int(g.player.y)-cy;
        if(a.aim.kind!=pack::Target::None){
            int u=int(a.aim.x)-cx,v=int(a.aim.y)-cy;
            bool ore=a.aim.kind==pack::Target::Node;
            C c=a.aim.kind==pack::Target::Protected?0xc5656e:Gold;
            if(!ore){
                for(int d:{-1,1})for(int e:{-1,1}){
                    ln(u+8*d,v+8*e,u+5*d,v+8*e,c);
                    ln(u+8*d,v+8*e,u+8*d,v+5*e,c);
                }
            }
            if(a.effort>0){
                box(u-17,v-26,35,5,Ink);box(u-16,v-25,int(33*a.effort),3,Gold);
                int f=u<x?-1:1;
                float t=std::clamp(a.stroke/.20f,0.f,1.f)*1.81f;
                int ox=x+f*8,oy=y-14,end=ox+int(f*22*std::cos(t)),h=oy-int(22*std::sin(t));
                ln(ox,oy,end,h,0xd6a96d);ln(ox,oy+1,end,h+1,0x7c4837);
                int dx=int(9*std::sin(t)),dy=int(9*std::cos(t));
                for(int i=-1;i<=1;i++)ln(end-dx*f+i,h-dy,end+dx*f+i,h+dy,i?0x7a8c9f:White);
            }
        }
        for(auto& e:g.enemies)if(!e.dead&&e.bound>0&&std::abs(e.x-g.player.x)<700){
            int u=int(e.x)-cx,v=int(e.y)-cy;
            for(int d:{-1,1})for(int i=0;i<24;i++){
                int k=int(9*std::sin(i*.18f+g.time*2));
                grain(u+k*d,v-i,0x72bb66);if(i%5==0)gem(u+k*d,v-i,2,0x9ac574);
            }
        }
        if(a.sling>0){
            int u=int(a.diskX)-cx,v=int(a.diskY)-cy;
            for(int j=0;j<6;j++){
                float t=g.time*14+1.047f*j;
                ln(u,v,u+int(std::cos(t)*11),v+int(std::sin(t)*11),Gold);
            }
            sigil(r,u,v,5,Gold,10);r.glow(u,v,21,Gold,.31f);
        }
        if(a.ward>0||a.retort>0){
            C hue=a.ward>0?Teal:Gold;
            int rad=a.retort>0?int(90*(1-a.retort/.28f)):33;
            for(int j=0;j<108;j++){
                float t=j*.0581776f+g.time*2;
                int u=x+int(rad*std::cos(t)),v=y-13+int(rad*std::sin(t));
                if(j%6==0)gem(u,v,2,hue);else grain(u,v,hue);
            }
        }
    }
    void hud(){
        if(g.mode!=Mode::Playing)return;
        r.blend(6,43,53,17,Ink,.8f);txt(11,zh?45:48,tr("B 背包","B Pack"),Gold);
        for(int i=0;i<4;i++){
            int x=61+i*32,k=inventory.hot[i];
            if(!inventory.stock[k])continue;
            r.blend(x,43,31,17,Ink,.77f);
            txt(x+2,48,std::to_string(i+1),Muted);gem(x+12,51,3,pack::item(k).color);
            txt(x+17,48,std::to_string(std::min(99,inventory.stock[k])),White);
        }
        auto& book=g.logbook;
        int ward=bell::latest(g);
        const bool waiting=city::isActive(g)&&bell::available(g,ward)&&!bell::examined(g,ward);
        auto label=waiting?tr("C 推断","C Clue"):tr("C 案卷","C Case");
        r.blend(6,81,53,17,Ink,.78f);txt(11,zh?83:86,label,waiting?Gold:Teal);
        std::string read=tr("H 图鉴","H Guide");
        if(book.announce>0&&book.newest>=0)read+="  +  "+w(wild::notes(book.newest).name);
        r.blend(6,62,r.textWidth(read)+12,17,Ink,.78f);txt(11,zh?64:67,read,book.announce>0?Teal:Muted);
        int v=g.save.funerals.seen?100:81;
        for(auto pair:{std::pair<int,float>{pack::Salve,a.armor},{pack::Wind,a.speed},{pack::Torch,a.lamp},{pack::MirrorOil,a.venom}}){
            if(pair.second<=0)continue;
            auto s=pack::name(g,G::Goods,pair.first)+" "+std::to_string(int(std::ceil(pair.second)));
            r.blend(6,v,r.textWidth(s)+13,17,Ink,.73f);txt(11,zh?v+2:v+5,s,pack::item(pair.first).color);
            v+=18;
        }
        if(a.pin>=0){
            std::string word=pack::name(g,G::Goods,a.pin);
            if(a.pinX>=0){
                int dx=a.pinX-int(g.player.x/16),dy=a.pinY-int(g.player.y/16);
                if(a.pinSide&&a.pinSide!=int(g.spirit)+1)word+=tr(" · Q 换界"," / Q Shift");
                if(std::abs(dx)>2)word+=(dx<0?"  < ":"  > ")+std::to_string(std::abs(dx));
                if(std::abs(dy)>2)word+=(dy<0?"  ^ ":"  v ")+std::to_string(std::abs(dy));
                if(a.pin==pack::Fang)word+=tr(" · 狩猎"," / Hunt");
            }else word+=tr("  ·  换区寻找"," / Try another ward");
            int w=r.textWidth(word);
            r.blend(6,v,w+17,19,Ink,.79f);gem(12,v+9,2,pack::item(a.pin).color);
            txt(18,zh?v+3:v+6,word,pack::item(a.pin).color);
        }
        bool climb=roots::climb(g)||pack::handhold(g,int(g.player.x/Tile),int((g.player.y-.25f)/Tile));
        if(climb||a.notice>0||(a.aim.kind!=pack::Target::None&&a.aim.kind!=pack::Target::Protected)){
            std::string t;
            C color=Teal;
            if(a.notice>0)t=a.note;
            else if(climb&&a.aim.kind==pack::Target::None)t=roots::climb(g)?tr("[W]  攀爬","[W]  Climb"):tr("[W]  沿凿痕爬升","[W]  Climb pick notches");
            else if(a.aim.kind==pack::Target::Node){
                int k=a.flora[a.aim.index].material;
                t=tr("[F]  采集  ","[F]  Gather  ")+pack::name(g,G::Goods,k);color=pack::item(k).color;
                if(a.flora[a.aim.index].draw==pack::Draw::Stone)t=tr("[F]  开采  ","[F]  Mine  ")+pack::name(g,G::Goods,k);
            }else if(a.aim.kind==pack::Target::Dig&&pack::mineral(g,a.aim.tx,a.aim.ty)>=0){
                int k=pack::mineral(g,a.aim.tx,a.aim.ty);
                color=pack::item(k).color;
                t=tr("[F]  ","[F]  ")+pack::name(g,G::Goods,k)+tr("    [Q] 换矿面","   [Q] Other face");
            }else t=a.aim.kind==pack::Target::Reclaim?tr("[F]  收回枝条","[F]  Reclaim branch"):
                tr("[F]  开采岩层    [G]  搭桥","[F]  Mine rock   [G]  Grow step");
            t=clipped(r,t,239);
            int l=9,b=307;
            r.blend(l,b,r.textWidth(t)+18,22,Ink,.83f);box(l,b,2,22,color);
            txt(l+9,zh?b+5:b+7,t,color);
        }
    }
};
