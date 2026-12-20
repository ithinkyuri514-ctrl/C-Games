    void windChart(){
        using namespace loft;
        int d=loft::district(g.player.x);
        const Reach& lane=place(d);
        r.panel(40,43,560,276,tr("航图   /   风路","Wind chart"));closeButton(r,574,51);
        uiButton(205,50,160,21,tr("Tab   看街道","Tab   Main road"),false);
        previewSwitch(395,50);uiButton(535,50,36,21,"W",true);
        constexpr int left=61,skyHigh=100,width=516,height=150;
        auto X=[&](int a){return left+a*width/1280;};
        auto Y=[&](int e){return std::clamp(skyHigh+(e+744)*height/1200,skyHigh,skyHigh+height);};
        C gold=0xffbc65,sea=0x6ae6d3,ash=0x293445;
        for(int h=0;h<=height;h++)box(left,skyHigh+h,width,1,
            mix(g.atlasSpirit?0x131932:0x1a162c,g.atlasSpirit?0x234765:0x5b383f,h/float(height)));
        for(int j=1;j<10;j++)box(left+j*width/10,skyHigh,1,height,ash);
        for(int y=-40;y<=20;y+=10)for(int x=left;x<left+width;x+=7)box(x,Y(y*16),3,1,ash);
        for(int j=0;j<80;j++){
            int a=X(j*16),w=X(j*16+16)-a;
            for(int y=0;y<29;y++){
                auto tile=g.room().at(d*80+j,y);
                if(tile==TileKind::Air||!g.tileSolid(tile,g.atlasSpirit))continue;
                int v=Y(y*16);
                box(a,v,w,std::max(1,Y(y*16+16)-v),tile==TileKind::Stone?ash:0x91746c);
                if(tile==TileKind::Stone)box(a,v,w,1,0x605969);
            }
        }
        for(auto& span:g.room().buildings){
            if(span.buried)continue;
            int local=span.x-d*80;
            if(local<0||local>=80)continue;
            int a=X(local*16),w=span.width*width/80;
            int base=Y(span.floor*16),e=Y(span.floor*16-span.levels*96);
            box(a,e,w,base-e,0x1b1a2b);
            for(int i=0;i<=span.levels;i++)box(a,Y(span.floor*16-i*96),w,1,0x87766b);
            for(int i=3;i<w-2;i+=7)box(a+i,e+4,2,4,i%3?0x966a4a:0x534251);
            ln(a,e,a+w/2,e-6,Muted);ln(a+w/2,e-6,a+w,e,Muted);
        }
        for(int j=arc::first[d];j<arc::first[d+1];j++){
            auto& bridge=arc::bridges[j];int old=Y(bridge.shape(g.atlasSpirit).from);
            for(int px=bridge.left+1;px<=bridge.right;px++){
                int v=Y(int(bridge.at(float(px+d*1280),g.atlasSpirit)));
                ln(X(px-1),old,X(px),v,g.atlasSpirit?0x5291a7:0xb78567);old=v;
            }
        }
        auto col=[&](Air wind){return wind==Common?White:wind==Sun?gold:sea;};
        for(auto& wind:lane.air){
            int h=Y(wind.low*16),e=Y(wind.high*16);
            int a=X(wind.col*16+8),b=X((wind.col+wind.twist)*16+8);
            bool live=wind.in(g.atlasSpirit);
            C ink=col(wind.wind);
            for(int yy=e;yy<=h;yy++){
                int x0=b+(yy-e)*(a-b)/std::max(1,h-e);
                if(live)r.blend(x0-7,yy,15,1,ink,.11f);
                if(!live&&(yy-e)%7>=4)continue;
                box(x0-1,yy,live?2:1,1,live?ink:mix(ash,ink,.67f));
            }
            ln(b-3,e+4,b,e,ink);ln(b,e,b+3,e+4,ink);
            if(live){ln(b-3,e+8,b,e+4,ink);ln(b,e+4,b+3,e+8,ink);}
        }
        auto decks=[&](const Shelf& deck){
            int u=X(deck.col*16+8),v=Y(deck.row*16);
            int w=width*(16*deck.radius+8)/1280;
            C c=col(deck.wind);
            if(deck.wind==Common||(deck.wind==Moon)==g.atlasSpirit){
                box(u-w-1,v-1,2*w+2,5,Ink);box(u-w,v,2*w,2,c);
                ln(u-w,v+2,u-w+6,v+5,Muted);ln(u+w,v+2,u+w-6,v+5,Muted);
            }else for(int j=-w;j<w;j+=5)box(u+j,v,3,1,c);
        };
        for(auto& perch:lane.roofs)decks(perch);
        decks(lane.nest);
        int a=X(lane.nest.col*16+8),e=Y(lane.nest.row*16);
        box(a-9,e-14,19,12,Ink);
        box(a-7,e-12,15,8,received(g,d)?0x706b71:Gold);
        ln(a-7,e-12,a,e-7,Ink);ln(a+7,e-12,a,e-7,Ink);
        int pos=X(int(g.player.x)-d*1280),at=Y(int(g.player.y))-3;
        gem(pos,at,6,Ink);gem(pos,at,4,0xff866a);gem(pos,at,2,White);
        txt(64,81,placeName(g,d),Gold);
        auto letters=tr("旧航图   ","Charts   ")+std::to_string(total(g))+" / 7";
        txt(574-r.textWidth(letters),81,letters,Teal);
        gem(73,269,4,0xff866a);txt(84,263,tr("所在","You"),White);
        txt(166,263,tr("金   物质界","Gold   Matter"),gold);
        txt(289,263,tr("青   灵魂界","Jade   Spirit"),sea);
        txt(414,263,tr("虚线   在另一界","Dashes   Other realm"),Muted);
        centre(320,291,tr("空格   张帆    /    S   降落    /    高处的航图背面有字","Hold Space to sail    /    S to dive    /    Look for a letter high above the roofs"),White);
    }
