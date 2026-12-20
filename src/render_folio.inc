// Recovered records can be revisited from the contents. A relief shows a
// keepsake or trade mark, never an actor from the other plane on the street.
struct FolioArt : JournalArt {
    using JournalArt::JournalArt;
    std::string heading(int i)const{
        constexpr city::Words captions[]={
            {"暮临城","Vesper"},{"拾遗","Fragments"},{"隔界捎信","Letters"},
            {"双界证词","Statements"},{"七人之名","Seven Names"}
        };
        return w(captions[std::clamp(i,0,loreSections-1)]);
    }
    void footer(bool index){
        auto button=[&](int x,int width,const std::string& label){
            box(x,308,width,18,0x263b43);
            ln(x,308,x+width-1,308,0x916743);
            centre(x+width/2,zh?310:313,label,Gold);
        };
        button(50,90,tr("<  上一页","< PREVIOUS"));
        button(494,90,tr("下一页  >","NEXT >"));
        button(237,166,index?tr("F    回到书页","F    Close index"):tr("F    手记目录","F    Contents"));
        centre(320,zh?341:344,index?tr("左右换栏    上下选篇    E 翻阅    Tab 关闭","Left or right to switch   Up or down to select   E read   Tab close"):
            tr("左右翻页    F 目录    Tab 关闭","Left or right to turn   F index   Tab close"),Muted);
    }
    void header(int page,int length){
        r.panel(34,27,572,305,tr("铸魂师的手记","THE FORGEMASTER'S JOURNAL"));
        closeButton(r,580,35);
        txt(469,zh?39:41,std::to_string(page)+" / "+std::to_string(length),Muted);
    }
    void directory(const std::vector<LoreEntry>& entries){
        auto rows=lorePages(entries,g.loreSection);
        int total=int(rows.size());
        int cursor=std::clamp(g.loreCursor,0,std::max(0,total-1));
        int first=cursor/loreRows*loreRows;
        header(total?cursor+1:0,total);
        for(int i=0;i<loreSections;i++){
            bool active=g.loreSection==i;
            int x=55+i*106;
            box(x,68,104,24,active?0x354443:0x1e303a);
            centre(x+52,zh?73:76,heading(i),active?Gold:Muted);
            ln(x,91,x+103,91,active?Gold:0x455055);
        }
        if(!total){
            sigil(r,320,154,g.loreSection,0x678c8c,26);
            centre(320,200,tr("这里还没有记录","No record yet"),Gold);
            std::string hint=g.loreSection==2?tr("在熟人停留的地方，去另一界看看。","Look across the Veil at a familiar meeting place."):
                g.loreSection==3?tr("在暮临下街的椅子旁，听一听亡者的证词。","Listen at a witness chair in Downbell."):
                g.loreSection==4?tr("留意面包架背后的火光。","Look for firelight behind the bread rack."):
                tr("寻找留在路旁的记忆。","Gather lost memories along the road.");
            centre(320,226,hint,Muted);
        }
        for(int row=0;row<loreRows&&first+row<total;row++){
            int k=first+row,n=rows[k],y=100+row*25;
            bool focus=k==cursor;
            C accent=focus?Gold:0x6e9699;
            box(56,y,528,23,focus?0x354347:row%2?0x16242d:0x1c2931);
            if(focus)box(56,y,3,23,Gold);
            if(n==g.lorePage)gem(71,y+11,4,Teal);
            else gem(71,y+11,2,accent);
            std::string title=n?entries[n-1].title:tr("随身记事","Field notes");
            txt(85,y+(zh?5:8),clipped(r,title,424),focus?0xffdfa6:0xc2cdc6);
            txt(526,y+8,std::to_string(n),accent);
        }
        footer(true);
    }
    void record(const LoreEntry& a,int page,int total){
        header(page,total);
        C accent=a.section==2||a.section==3?Teal:Gold;
        box(50,68,107,230,0x151e2b);
        for(int i=0;i<4;i++){
            C c=i==3?0x57434b:0x253440;
            ln(51+i*2,73+i,51+i*2,290-i,c);ln(155-i*2,73+i,155-i*2,290-i,c);
        }
        ln(158,70,158,295,0x42554f);
        centre(103,84,heading(a.section),accent);
        ln(64,106,141,106,0x72564e);gem(103,106,3,Gold);
        r.glow(104,178,51,accent,.15f);
        if(a.section==4&&a.picture>=0){
            if(g.save.funerals.found&(1<<a.picture))exhibit(r,103,218,3,a.picture);
            else sigil(r,103,178,a.picture,accent,28);
        }else if(a.section==2){
            int i=a.picture;
            if(!veil::shade(i))sigil(r,103,171,i,0x456764,30);
            LocalPortrait(r,g,102,219,i,2).inRealm(!veil::shade(i));
        }else if(a.section==3){
            sigil(r,103,171,a.picture,0x456764,30);
            faded(r,102,215,12+a.picture,g.time,2);
        }else if(a.picture>=215&&a.picture<215+palm::scenes){
            int id=a.picture-215;
            bool shade=palm::choice(g.save,id)==2;
            C glow=shade?Teal:Gold;
            auto& sign=palm::glyph(id,shade);
            for(int j=1;j<sign.count;j++){
                auto src=sign.path[j-1],dst=sign.path[j];
                ln(src.x-52,src.y+115,dst.x-52,dst.y+115,glow);
            }
            auto cursor=sign.point(g.reducedMotion?sign.length:std::fmod(g.time*.23f,1.f)*sign.length);
            gem(cursor.x-52,cursor.y+115,2,White);
            r.glow(cursor.x-52,cursor.y+115,14,glow,.35f);
        }else if(a.picture>=200&&a.picture<=207){
            box(70,151,65,45,0x5a302d);box(71,150,63,43,0xffcf84);
            for(int j=0;j<=1;j++){
                ln(71,151+j,103,176+j,0x85422e);
                ln(103,176+j,133,151+j,0x85422e);
            }
            ln(70,191,94,168,0xb77445);ln(133,191,111,168,0xb77445);
            gem(103,175,8,0xab3323);gem(103,175,4,0xee7441);
            gem(103,174,1,Gold);
        }else{
            sigil(r,103,173,a.picture<0?page%12:a.picture%12,accent,29);
            gem(103,173,7,0x2e2733);gem(103,173,4,accent);gem(103,173,1,White);
            for(int k=0;k<16;k++){
                int x=70+int(hash(k,page)%66);
                int y=227-int(g.time*8+hash(page,k)%100)%104;
                r.pixel(x,y,k%4?0x93715b:Gold);
            }
        }
        std::string seal=tr("暮临城","VESPER");
        if(a.picture>=215&&a.picture<215+palm::scenes)seal=tr("掌心","Touch");
        if(a.picture>=200&&a.picture<=207)seal=tr("明早","Tomorrow");
        if(a.section==2)seal=(g.save.funerals.relayed&(1<<a.picture))?tr("已送达","Delivered"):tr("待送达","In hand");
        if(a.section==3)seal=(g.save.funerals.verified&(1<<a.picture))?tr("已核实","Verified"):tr("待核实","Unverified");
        if(a.section==4)seal=(g.save.funerals.farewell&(1<<a.picture))?tr("已道别","Farewell"):tr("追索中","Following");
        centre(103,249,seal,accent);ln(66,270,139,270,0x59474b);gem(103,270,3,accent);
        auto title=wrapped(r,405,a.title);
        for(int i=0;i<int(title.size());i++)txt(172,73+i*14,title[i],Gold);
        int top=std::max(98,83+int(title.size())*14);
        ln(172,top,580,top,0x735747);
        auto lines=wrapped(r,406,a.text);
        int step=std::clamp(194/std::max(1,int(lines.size())),zh?13:9,15);
        int y=top+10;
        for(auto& line:lines){
            if(line.empty()){y+=step/2;continue;}
            txt(172,y,line,0xcbdbcf);y+=step;
        }
        footer(false);
    }
};
