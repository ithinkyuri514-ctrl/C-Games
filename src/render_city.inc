void sigil(Renderer& r,int x,int y,int kind,uint32_t color,int rad){
    int n=3+kind%6;
    for(int i=0;i<n;i++){
        float a=6.2831853f*i/n-1.5708f,b=a+6.2831853f/n;
        int x1=x+int(std::round(rad*std::cos(a))),y1=y+int(std::round(rad*std::sin(a)));
        int x2=x+int(std::round(rad*std::cos(b))),y2=y+int(std::round(rad*std::sin(b)));
        if(kind%3!=1)r.line(x1,y1,x2,y2,mix(color,Ink,.36f));
        if(kind%3!=0)r.line(x1,y1,x,y,color);
        else r.line(x1,y1,x+int(std::sin(b)*rad*.42f),y+int(std::cos(b)*rad*.42f),color);
        diamond(r,x1,y1,1,color);
    }
    if(kind&1)diamond(r,x,y,3,color);
    diamond(r,x,y,1,Ink);
}

void cityRelic(Renderer&r,const Game&g,const Object&o,int x,int y){
    using namespace city;
    using O=ObjectKind;
    if(o.kind==O::Neighbours){RoadCompany(r,g,o.id).camp(x,y);return;}
    bool used=invisible(g,o);
    bool wheel=o.kind==O::Waterwheel;
    int idx=o.kind==O::CaseTask?o.id/16:0;
    int k=o.id%16;
    Town t(r,g);
    auto post=[&](int height){
        t.timber(x-12,y-5,25,5,0x454350);t.timber(x-5,y-height,11,height-5,0x47374a);
        r.rect(x-2,y-height+3,1,height-12,0x94785a);
        r.rect(x+2,y-height+3,2,height-12,0x292738);
    };
    float phase=g.time*2.6f+x*.039f;
    int dy=int(2*std::sin(phase));
    auto lozenge=[&](int a,int b,uint32_t c){
        if(used)return;
        r.glow(a,b,26,c,.16f);
        diamond(r,a,b-3+dy,5,0x121628);diamond(r,a,b-3+dy,4,c);diamond(r,a,b-3+dy,2,0x382a33);
        r.pixel(a,b-3+dy,White);
    };
    if(o.kind==O::CityDoor){
        // The inn's register, splayed pages and suspended bronze seal.
        t.timber(x-9,y-17,4,17,0x5f4037);t.timber(x+6,y-17,4,17,0x5f4037);
        t.timber(x-13,y-19,27,4,0x744537);
        r.rect(x-8,y-15,17,10,0x692f40);r.rect(x-7,y-7,15,1,0xea9e56);
        for(int d:{-1,1}){
            for(int j=0;j<=11;j++){
                int v=y-20-j/5;
                r.rect(x+d*j,v-6,1,6,j==0?0x9f6d42:j>9?0xaf7b48:0xe2c78f);
                if(j%7<3)r.pixel(x+d*j,v-4,0x785343);
            }
            r.line(x,y-20,x+d*12,y-22,0x612a37);
        }
        r.line(x+4,y-24,x+14,y-40,0xa6b4ae);
        for(int j=0;j<4;j++)r.line(x+11,y-34-j,x+16,y-40-j,0x9ab8c0);
        // Each ruling leaves a copper or blue bead on the crosspiece.
        // A verified statement puts a tiny silver rivet under that bead.
        const auto& ledger=g.save.city;
        uint32_t light=g.spirit?Teal:0xffbc5a;
        for(int i=0;i<districtCount;i++){
            int a=x-11+i*2;
            auto verdict=ledger.verdict[i];
            if(!verdict)continue;
            int h=1+(i%3==1);
            r.rect(a,y-17,1,h+1,verdict==1?Gold:Teal);
            if(g.save.funerals.verified&(1<<i))r.pixel(a,y-17+h+2,White);
        }
        if(ledger.outcome&&g.save.endingOutcome){
            for(int side:{-1,1})r.line(x+side*11,y-16,x+side*8,y-9,light);
            diamond(r,x,y-10,3,Ink);diamond(r,x,y-10,2,light);
        }
        r.glow(x,y-23,33,light,.19f);
        lozenge(x,y-47,light);
        if(o.id==0&&g.mode==Mode::Playing&&g.route.panel==Panel::None){
            r.line(x-9,y-55+dy,x+9,y-55+dy,0xaa6845);
            r.line(x-6,y-58+dy,x+6,y-58+dy,0xc69553);
        }
        return;
    }
    if(o.kind==O::Waystone){
        bool lit=g.save.city.page().visited&(1u<<o.id);
        post(27);
        t.timber(x-13,y-29,27,4,0x545364);
        for(int d:{-1,1})r.line(x+d*11,y-31,x+d*6,y-24,0xb29471);
        if(lit){
            for(int i=-8;i<=8;i++){
                int h=18-std::abs(i)*2+int(2.4f*std::sin(phase+i*2));
                r.rect(x+i,y-29-h,1,h,0xde5d26);
                r.rect(x+i,y-29-h/2,1,h/2,0xffcc66);
            }
            r.glow(x,y-35,41,0xff923f,.39f);
            diamond(r,x,y-15,3,Gold);
        }else lozenge(x,y-35,Muted);
        return;
    }
    if(o.kind==O::CaseExit){
        bool done=doneCount(g)==siteCount;
        for(int d:{-1,1})t.timber(x+d*23-3,y-78,7,78,0x544453);
        t.timber(x-31,y-80,63,7,0x55363d);
        t.spire(x,y-82,36,37,3);
        t.bell(x,y-73,37);
        lozenge(x,y-126,done?Gold:Violet);
        if(done)r.glow(x,y-36,86,0xffb152,.35f);
        return;
    }
    if(o.kind==O::CaseVault){
        t.timber(x-13,y-8,27,8,0x673d3c);
        for(int i=-12;i<=12;i++){
            int h=std::max(1,8-i*i/21);
            r.rect(x+i,y-h-(used?15:9),1,h,0x604235);
            r.pixel(x+i,y-h-(used?15:9),Gold);
        }
        for(int d:{-1,1})r.rect(x+d*8,y-14,2,14,0xb3834b);
        diamond(r,x,y-7,3,used?Muted:Gold);
        if(!used)lozenge(x,y-28,Violet);
        return;
    }
    if(o.kind==O::Witness){
        int chapter=g.save.city.current/casesPerDistrict;
        if(g.spirit){
            absentChair(r,x-11,y,g.time);
            faded(r,x+1,y,witnessBase+chapter,g.time);
            if(!(g.save.funerals.witnessed&(1<<chapter)))lozenge(x,y-49,Teal);
            return;
        }
        witnessSprite(r,x,y,chapter,g.time,1,false,g.player.x>x?1:-1);
        auto& f=g.save.city.local();
        if(f.resolved&&g.save.city.familiar!=chapter)familiarSprite(r,x+23,y-2,chapter,g.time,1,-1);
        lozenge(x,y-48,f.resolved?Teal:f.found==7?Gold:Violet);return;
    }
    if(o.kind==O::Trace){
        if(used)return;
        bool present=(o.id!=0)==g.spirit;
        auto hue=o.id?Teal:Gold;
        if(!present){
            for(int j=0;j<5;j++){
                float a=g.time*2+j*1.25664f;
                diamond(r,x+int(9*std::cos(a)),y-9+int(5*std::sin(a)),1,hue);
            }
            if(g.route.track==o.id)lozenge(x,y-28,hue);
            return;
        }
        r.glow(x,y-9,39,hue,.2f);
        r.rect(x-9,y-5,19,5,0x38272a);r.rect(x-9,y-6,19,2,0x896040);
        r.line(x-5,y-6,x+10,y-19,0xf8e7bd);
        r.rect(x-7,y-14+dy,11,9,0xf7d396);r.rect(x-6,y-13+dy,9,7,0xe0bd8d);
        for(int j=0;j<3;j++)r.line(x-5,y-12+j*2+dy,x,y-12+j*2+dy,0x82533f);
        diamond(r,x+4,y-7+dy,4,0x6b2738);diamond(r,x+4,y-7+dy,2,0xe15643);
        for(int n=0;n<4;n++)r.pixel(x-10+7*n,y-15-((n*5+int(g.time*9))%14),hue);
        lozenge(x,y-28,hue);return;
    }
    if(!wheel&&o.kind!=O::CaseTask)return;
    auto task=wheel?TaskPoint{Task::Valve}:g.route.sites[idx].tasks[k];
    auto accent=used?0x796657u:task.realm==2?0x75e5e7u:task.realm==1?0xffb955u:0xf4db90u;
    if(veil::person(task.kind)){
        if(!used){
            if(task.realm!=int(g.spirit)+1){absentChair(r,x,y,g.time);lozenge(x,y-37,accent);return;}
            RoadCompany(r,g,idx).actor(x,y,k);
            lozenge(x,y-43,accent);
        }
        else smallProp(r,x,y,2,g.biome(),g.time);
        return;
    }
    if(task.kind==Task::Valve){
        post(32);
        uint32_t tone=wheel&&g.save.city.archiveDrained?Teal:accent;
        r.circle(x,y-26,15,0x1f2330);r.circle(x,y-26,13,0x886153);r.circle(x,y-26,11,0x222236);
        for(int i=0;i<6;i++){
            float v=i*1.04719f+(used?.25f:0);
            int u=x+int(16*std::cos(v)),b=y-26+int(16*std::sin(v));
            r.line(x,y-26,u,b,0xd3a370);r.circle(u,b,2,tone);
        }
        r.circle(x,y-26,5,0x392933);diamond(r,x,y-26,3,tone);lozenge(x,y-49,tone);return;
    }
    if(task.kind==Task::Gong){
        for(int d:{-1,1})t.timber(x+d*15-2,y-50,4,50,0x603d33);
        t.timber(x-21,y-49,43,5,0x603d33);t.bell(x,y-44,17);lozenge(x,y-60,accent);return;
    }
    if(task.kind==Task::Grave){
        t.arch(x,y-24,10,24,0x444458);t.arch(x,y-23,8,23,0x2a2e41);
        sigil(r,x,y-19,k+1,accent,6);smallProp(r,x+11,y,2,g.biome(),g.time);
        lozenge(x,y-43,accent);return;
    }
    if(task.kind==Task::Console){
        post(27);
        t.roundel(x,y-35,13,unsigned(task.payload));r.circle(x,y-35,12,0x191a2a);
        sigil(r,x,y-35,task.payload,accent,9);lozenge(x,y-62,accent);
    }else if(task.kind==Task::Brazier||task.kind==Task::Heart||task.kind==Task::Beacon||task.kind==Task::Lantern){
        post(15);t.timber(x-10,y-18,21,4,0x745341);
        bool lit=task.kind==Task::Brazier?!used:used;
        if(lit)t.lantern(x,y-36,3);
        else {r.rect(x-5,y-26,11,7,0x383443);r.rect(x-6,y-27,13,2,accent);}
        lozenge(x,y-45,accent);
    }else{
        post(16);
        int v=y-25+dy;
        r.circle(x,v,10,0x282031);
        sigil(r,x,v,int(task.kind),accent,8);
        lozenge(x,y-45,accent);
    }
    if(!used)r.glow(x,y-23,34,accent,.15f);
}

#include "render_court.inc"
