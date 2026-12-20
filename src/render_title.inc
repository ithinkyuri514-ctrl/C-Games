// A hand-lettered insignia. Coordinates are local to a 32-unit square.
// The four glyphs use weighted, tapered strokes instead of enlarging the UI.
struct Frontispiece {
    Renderer& r;
    const Game& g;
    using C=uint32_t;
    float t;
    Frontispiece(Renderer& rr,const Game& gg):r(rr),g(gg),t(gg.reducedMotion?4.9f:gg.time){}
    void lettering(int center,int top){
        static constexpr int w=486,h=92;
        static const auto mask=[]{
            std::array<unsigned char,w*h> layer{};
            int base=(w-4*97)/2+13;
            auto cut=[&](float x,float y,float a,float b,float thick=1.12f){
                float dx=a-x,dy=b-y;
                int n=std::max(1,int(std::hypot(dx,dy)*6));
                bool horizontal=std::abs(dy)<1.f;
                for(int i=0;i<=n;i++){
                    float f=i/float(n),j=x+dx*f,k=y+dy*f;
                    float weight=thick;
                    if(horizontal)weight*=.78f+std::max(0.f,f-.82f)*2;
                    else if(dx<-2)weight*=1.27f-.94f*f;
                    else weight*=.9f+.35f*f;
                    int u=base+int(j*2.31f),v=4+int(k*2.38f);
                    int d=std::max(1,int(2.16f*weight));
                    for(int l=-d;l<=d;l++)for(int z=-d;z<=d;z++){
                        int p=u+l-z/2,q=v+z;
                        if(p>=0&&p<w&&q>=0&&q<h&&l*l+z*z<=d*d+d)layer[p+q*w]=1;
                    }
                }
                if(horizontal&&dx>4){
                    int u=base+int((a-1.6f)*2.31f),v=int(b*2.38f)+4;
                    for(int j=1;j<=4;j++)for(int z=0;z<=5-j;z++)if(v-j>=0)
                        layer[(u+z-j/2)+(v-j)*w]=1;
                }
            };
            auto fire=[&](){
                cut(6,1,6,16,1.37f);cut(6,16,5,24,1.54f);cut(5,24,0,31,1.6f);
                cut(2,9,1,15,1.5f);cut(10,8,7,14,1.3f);cut(6,20,10,26,1.25f);
            };
            // 灵
            cut(5,2,26,2);cut(26,2,25,14,1.73f);cut(7,7,24,7);cut(4,13,25,13);
            cut(15,15,14,21,1.6f);cut(14,21,11,26,1.7f);cut(11,26,1,31,1.73f);
            cut(6,17,4,23,1.55f);cut(25,17,19,22,1.58f);
            cut(15,19,21,26,1.26f);cut(21,26,30,30,1.51f);
            base+=97;
            // 魂
            cut(2,6,11,6);cut(0,13,12,13);cut(7,14,1,25,1.52f);cut(1,25,10,22);
            cut(8,18,11,24);cut(22,0,19,5,1.61f);
            cut(14,5,28,5);cut(14,5,14,18,1.1f);cut(28,5,28,17);
            cut(14,11,28,11);cut(14,17,28,17);cut(21,6,20,18,1.55f);
            cut(20,18,17,25,1.64f);cut(17,25,9,31,1.8f);
            cut(22,18,22,29,1.32f);cut(22,29,30,29);cut(30,30,31,25,1.25f);
            cut(26,20,24,25);cut(24,25,29,23);cut(28,21,30,25);
            base+=97;
            // 熔
            fire();cut(19,0,22,3,1.51f);cut(12,5,30,5);
            cut(12,4,11,9,1.36f);cut(30,5,28,9,1.24f);
            cut(17,8,11,14,1.22f);cut(24,8,29,13);
            cut(21,12,16,18,1.43f);cut(16,18,9,22);
            cut(21,12,26,18);cut(26,18,31,21,1.18f);
            cut(15,22,27,22);cut(15,21,15,31,1.32f);cut(27,22,27,31,1.51f);
            cut(15,29,27,29);
            base+=97;
            // 炉
            fire();cut(18,0,23,5,1.54f);cut(14,8,30,8);
            cut(14,7,14,19,1.62f);cut(14,19,12,26,1.62f);cut(12,26,8,31,1.35f);
            cut(29,8,28,20,1.59f);cut(14,18,28,18,1.27f);
            return layer;
        }();
        int x=center-w/2;
        auto hit=[&](int i,int j){return i>=0&&j>=0&&i<w&&j<h&&mask[i+j*w];};
        for(int y=0;y<h;y++)for(int i=0;i<w;i++)if(hit(i,y)){
            r.rect(x+i-2,top+y,5,7,0x070d1d);
            r.rect(x+i,top+y+3,2,3,0x70432a);
        }
        for(int y=0;y<h;y++)for(int i=0;i<w;i++)if(hit(i,y)){
            C c=mix(0xfff7d1,0xd99151,float(y)/79);
            if(!hit(i,y-1)||!hit(i-1,y))c=0xffface;
            else if(!hit(i,y+1))c=0xa56940;
            else if(hash(i,y)%8==0)c=mix(c,0x87502d,.33f);
            r.pixel(x+i,top+y,c);
        }
    }
    void wordmark(){
        // Sun dial and the divided flame, in front of the distant castle.
        C a=0xd09a5e,b=0x72bcb3;
        int x=480,y=138;
        r.glow(x,y,237,Ink,.67f);r.glow(x,y,151,0x0a0819,.65f);
        for(int i=0;i<720;i++){
            float angle=i*.008726646f;
            int radius=101;
            int dx=int(radius*std::cos(angle)),dy=int(radius*std::sin(angle));
            if(std::abs(dy)<42)continue;
            C c=mix(0x24273d,dx>0?b:a,.54f);
            r.pixel(x+dx,y+dy,c);
            if(i%8==1)r.pixel(x+dx*92/100,y+dy*92/100,c);
            if(i%24==0)r.line(x+dx*98/100,y+dy*98/100,x+dx*108/100,y+dy*108/100,c);
        }
        for(int d:{-1,1}){
            C c=d==1?b:a;
            int u=x+d*211;
            r.line(u,y,x+d*267,y,c);
            for(int j=0;j<4;j++){
                int l=u+d*(10+9*j);
                for(int sign:{-1,1}){
                    r.line(l,y,l+16*d,y+sign*(11-j*2),c);
                    r.line(l+4*d,y+2*sign,l+12*d,y+sign*(9-j*2),c);
                }
            }
            diamond(r,x+d*271,y,4,c);diamond(r,x+d*271,y,2,Ink);
            r.line(x+13*d,51,x+52*d,51,c);diamond(r,x+58*d,51,2,c);
            r.line(x+13*d,222,x+d*119,222,c);diamond(r,x+d*122,222,2,c);
        }
        for(int y0:{51,222}){
            diamond(r,x,y0,12,a);diamond(r,x,y0,10,Ink);diamond(r,x,y0,6,b);
            diamond(r,x,y0,3,0xffedb9);r.glow(x,y0,22,Gold,.24f);
        }
        if(g.language==Language::Chinese){
            lettering(x,89);
            std::string word="SOULFORGE";
            for(int i=0;i<9;i++)r.text(396+i*20,188,std::string(1,word[i]),0xe5bc8b,2);
        }else{
            const std::string word="SOULFORGE";
            for(int i=0;i<9;i++){
                int l=x-202+46*i;
                auto shape=glyph(word[i]);
                for(int j=0;j<7;j++)for(int k=0;k<5;k++)if(shape[k]&(1<<j)){
                    for(int z=0;z<10;z++){
                        C col=j==0&&z==0?0xfffadd:mix(0xffecb5,0xcf8546,(j*10+z)/75.f);
                        r.rect(l+8*k,100+10*j+z,8,1,col);
                    }
                    if(j==0||j==6)r.rect(l+8*k-2,100+10*j+(j?7:0),12,3,j?0xba7443:0xfff2c2);
                }
            }
            const std::string subtitle="U N T I L   M O R N I N G";
            r.text(x-r.textWidth(subtitle)/2,187,subtitle,0xdfc199);
        }
    }
    void landscape(){
        Vista valley(r,g);
        valley.biome=0;valley.cx=3960;valley.cy=0;
        valley.night=0x090d24;valley.haze=0x705571;
        valley.sky();valley.ranges();
        r.glow(114,240,284,0xfe8745,.32f);
        r.glow(827,225,268,0x3a9ab2,.36f);
        for(int d:{-1,1}){
            int x=d<0?176:824;
            for(int j=0;j<7;j++)valley.pine(x+41*j-130,401+j*7,98+int(hash(d,j)%77),0x111827,j+17);
        }
        Town city(r,g);city.cx=city.cy=0;
        auto hall=[&](int x,int y,int w,int floors,Structure kind,int seed){
            Building b{kind,0,0,w/16,floors,unsigned(seed),false};
            city.palette(kind);
            for(int j=0;j<floors;j++)city.hall(b,x,y-96*j,w,j);
            city.rooftop(b,x,y-96*floors,w);
        };
        hall(50,398,124,3,Structure::Belfry,131);
        hall(-67,433,242,2,Structure::Inn,15);
        hall(817,410,222,2,Structure::Conservatory,19);
        // A single wing in profile behind the canopy.
        WhaleArt(r,t,true).draw(733,99,174,false);
        city.flameTree(815,413,161,201,true);
        for(int side:{-1,1}){
            int x=side<0?174:816;
            for(int j=0;j<107;j++){
                int a=x+side*int(j*1.6f),b=421-int(18*std::sin(j*.033f));
                r.line(x,427,a,b,0x15172a);
            }
            for(int i=0;i<53;i++)valley.pine(x+side*int(hash(i,side)%178),475,15+int(hash(i,12)%49),0x0e1725,i);
        }
        // The berms descend into a fog-filled valley beneath the two figures.
        for(int u=0;u<ScreenW;u++){
            float h=valley.wobble(u,34,19)*16+valley.wobble(u,8,43)*5+valley.wobble(u,4,84)*4;
            int edge=std::min(u,959-u);
            int floor=edge<=170?414:edge<273?420:420+int((edge-273)*.71f);
            int y=floor+int(h*(edge>164&&edge<271?.12f:1.f));
            C soil=u<480?0x392631:0x182635,rim=u<480?0xc06c3e:0x508985;
            r.rect(u,y,1,ScreenH-y,0x080e1a);
            int len=int(hash(u/6,19)%36);
            for(int v=0;v<len+10;v++){
                C c=mix(soil,Ink,v/59.f);
                r.pixel(u,y+v,c);
                if(v%8==0&&u%14<11)r.pixel(u,y+v,mix(c,Ink,.46f));
            }
            r.rect(u,y,1,2+int(hash(u,1)%4),mix(rim,Ink,.47f));r.pixel(u,y,rim);
            if(hash(u,34)%6==1){
                int k=4+int(hash(u,46)%12);
                r.line(u,y,u+int(hash(u,2)%9)-4,y-k,mix(rim,Ink,.23f));
            }
            if(edge>275&&hash(u,61)%13==1)city.chain(u,y,75);
        }
        city.palette(Structure::Cottage);
        city.lantern(163,306,44);city.lantern(86,310,28);
        Object altar;altar.id=99;
        forgeSprite(r,g,altar,193,415);
        r.glow(216,365,87,0xf49549,.21f);
        r.glow(731,369,80,0x52d5c3,.18f);
        r.playerSprite(247,418,Body::Vessel,1,t,false,false);
        weaponSprite(r,254,406,Weapon::Shardblade,1);
        r.playerSprite(723,419,Body::Moth,-1,t,false,true);
        for(int i=0;i<111;i++){
            unsigned seed=hash(i,48);int x=int(seed%960);
            int y=462-int(std::fmod(t*(7+i%9)+((seed>>9)%440),447.f));
            x+=int(7*std::sin(i+t*.7f));
            C c=x<480?0xfcbe72:0x83deda;
            r.pixel(x,y,c);if(i%3==0){r.pixel(x-1,y+1,c);r.glow(x,y,11,c,.23f);}
        }
        for(int j=0;j<53;j++){
            r.blend(0,ScreenH-1-j,ScreenW,1,Ink,.91f-.016f*j);
            for(int d:{0,1})r.blend(d?ScreenW-1-j:j,0,1,ScreenH,Ink,.67f-.012f*j);
        }
        r.glow(480,349,223,0x050918,.85f);
        for(int v=213;v<503;v++){
            float strength=std::clamp(std::min(v-213,503-v)/41.f,0.f,1.f);
            int half=193+int(16*std::sin(v*.013f));
            r.blend(480-half,v,2*half,1,Ink,.63f*strength);
            for(int j=0;j<15;j++){
                float f=.63f*(1-(j+1)/16.f)*strength;
                r.blend(480-half-j*5-5,v,5,1,Ink,f);
                r.blend(480+half+j*5,v,5,1,Ink,f);
            }
        }
        wordmark();
    }
    void menu(){
        const char* items[]={"BEGIN A NEW JOURNEY","CONTINUE JOURNEY","THE FORGEMASTER'S JOURNAL","SETTINGS","LEAVE THE FORGE"};
        bool zh=g.language==Language::Chinese;
        const auto slot=std::string(zh?"旅程 ":"Slot ")+std::to_string(g.saveSlot+1);
        if(g.confirmRestart){
            r.panel(174,169,292,111);
            r.centered(180,slot+(zh?"   /   重新点火":"   /   Begin again"),Gold);
            r.centered(201,zh?"新旅程将覆盖这里的存档。":"A new journey will replace this save.",White);
            r.centered(218,zh?"想保留它，可返回选择空栏。":"Go back and pick a free slot to keep it.",Teal);
            for(int i=0;i<2;i++){
                int x=210+117*i;
                r.rect(x,239,103,24,g.selected==i?(i?0x652937:0x3d4034):0x1a2939);
                C hue=g.selected==i?(i?0xff9d81:Gold):Muted;
                r.line(x,239,x+102,239,hue);
                std::string label=i?(zh?"覆盖存档":"Replace"):(zh?"返回":"Back");
                r.text(x+(103-r.textWidth(label))/2,zh?245:248,label,hue);
            }
            return;
        }
        for(int i=0;i<5;i++){
            int y=173+23*i,m=y+10;
            bool sel=g.selected==i,live=i!=1||g.hasSave;
            if(sel){
                for(int v=-10;v<=10;v++){
                    int w=120-std::abs(v);
                    r.blend(320-w,m+v,w*2+1,1,0x4f3a32,.66f);
                    r.pixel(320-w,m+v,0x72523b);r.pixel(320+w,m+v,0x72523b);
                }
                for(int s:{-1,1}){
                    int a=320+s*102;
                    diamond(r,a,m,5,Gold);diamond(r,a,m,3,0x493738);diamond(r,a,m,1,White);
                    r.line(a-s*7,m,a-s*17,m,0x6d523f);
                }
                for(int v:{y,y+20})r.line(216,v,424,v,0x72523b);
            }
            C color=!live?0x627183:sel?0xffdf99:0xd6d9d4;
            r.centered(m-(zh?5:3),items[i],Ink);
            r.centered(m-(zh?6:4),items[i],color);
        }
        std::string info=g.slotOccupied?(zh?"存档异常":"Unreadable"):(zh?"空栏":"Empty");
        if(g.hasSave){
            if(g.readBackup)info=zh?"已读取备份":"Backup";
            else if(west::has(g,west::Inside))info=zh?"西渠疗所":"West Infirmary";
            else if(g.save.city.inside)info=std::string(zh?"暮临下街  ":"City  ")+std::to_string(g.save.city.current+1)+"/120";
            else info=std::string(zh?"余烬  ":"Shards  ")+std::to_string(g.save.shards);
        }
        r.blend(198,295,244,24,Ink,.74f);
        r.centered(zh?301:303,slot+"   /   "+info,g.hasSave?Teal:g.slotOccupied?0xe77e73:Muted);
        for(int d:{-1,1}){
            int a=320+108*d;
            for(int j:{1,-1})r.line(a,307,a-6*d,307+j*5,Gold);
            r.pixel(a-1*d,307,White);
        }
        r.centered(325,zh?"左右换栏   /   上下选择   /   回车确认":"Left/right slot    Up/down select    Enter",0x849398);
        r.text(15,339,zh?"灵魂熔炉   /   明早见    0.8":"Soulforge   /   Until Morning   0.8",0xa49171);
        std::string keys=zh?"F11 全屏    F10 声音":"F11 Fullscreen    F10 Sound";
        r.text(625-r.textWidth(keys),339,keys,0x8da5a7);
    }
};
