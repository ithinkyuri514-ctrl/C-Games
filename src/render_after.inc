    // Impressions in the inn register. The left figure is always a hand
    // that wrote the page in Matter, or a separate voice in Spirit.
    void streetView(){
        int page=routeView.windowPage,version=city::windowVersion(g);
        bool future=page==city::districtCount,first=version==1,second=version==2,past=version==0;
        int ward=future?11:page;
        bool echo=g.spirit;
        int total=city::windowCount(g);
        float t=g.reducedMotion?3.5f:g.time;
        const auto& district=city::district(ward);
        std::string title=future?tr("最后一扇窗   /   天亮以后","Last window   /   After daybreak"):
             tr("借宿簿   /   ","Windows   /   ")+w(district.name);
        frame(title,std::to_string(page+1)+" / "+std::to_string(total));
        constexpr C tint[]={0x995044,0x396b83,0x638957,0x714166,0x61434a,0x994428,0x475f85,
                           0x646489,0x6d795b,0x547b83,0x775134,0x925048,0xc59966};
        C top=echo?0x11142f:0x19192b,sky=echo?0x285477:tint[page];
        if(past)sky=mix(sky,0x182131,.46f);
        if(future&&g.save.endingOutcome==4)sky=echo?0x526795:0xe8c48b;
        const C glow=echo?Teal:0xffcd83;
        const C gold=echo?0x70aeb9:0xc88e53;
        const C trim=echo?0x436487:0x765657;
        const C timber=echo?0x253458:0x402937;
        const C night=echo?0x11132e:0x191322;
        const C rock=echo?0x243357:0x353042;
        auto disk=[&](int x,int y,int size,C color){r.circle(x,y,size,color);};
        auto light=[&](int x,int y,int size,C color){
            gem(x,y,size+1,night);gem(x,y,size,color);
            r.glow(x,y,5*size+3,color,.21f);
        };
        auto crossbar=[&](int x,int y,int wide){
            box(x,y,wide,5,night);box(x,y+1,wide,2,timber);box(x+1,y,wide-2,1,trim);
            for(int j=2;j<wide;j+=13)r.pixel(x+j,y+1,gold);
        };
        auto post=[&](int x,int y,int h){
            box(x-4,y,8,h,night);box(x-3,y,5,h,timber);box(x-2,y,1,h,trim);
            for(int k=5;k<h;k+=16)box(x-3,y+k,6,1,trim);
        };
        auto cord=[&](int x,int v,int u,int y,int dip){
            int last=v;
            for(int a=x+1;a<=u;a++){
                int j=a-x,n=u-x;
                int h=v+(y-v)*j/n+4*dip*j*(n-j)/(n*n);
                ln(a-1,last,a,h,night);r.pixel(a,h-1,gold);last=h;
            }
        };
        auto fog=[&](int x,int y,int n){
            for(int j=0;j<12;j++){
                int rise=(int(12*t)+j*3+n)%42;
                int drift=int(std::sin(.22f*rise+n)*4+rise*.27f);
                r.blend(x+drift,y-rise,3+rise/5,2,glow,.5f-.011f*rise);
            }
        };
        auto wheel=[&](int x,int y,int rad,float spin){
            disk(x,y,rad+2,night);disk(x,y,rad,gold);disk(x,y,rad-2,timber);disk(x,y,rad-4,rock);
            for(int i=0;i<8;i++){
                float a=spin+i*.7854f;
                int u=x+int(std::cos(a)*(rad-3)),v=y+int(std::sin(a)*(rad-3));
                ln(x,y,u,v,trim);ln(x+1,y,u+1,v,gold);r.pixel(u,v,glow);
            }
            disk(x,y,4,night);disk(x,y,2,glow);
        };
        auto banner=[&](int x,int y,int w0,int h,C fabric){
            for(int j=-w0;j<=w0;j++){
                int tail=h-std::abs(j)+int(1.7f*std::sin(j*.35f+t));
                box(x+j,y,1,tail,mix(fabric,night,.22f*(1.f+std::cos(t+j*.35f))));
                r.pixel(x+j,y+tail,trim);
            }
            gem(x,y+h/2-3,5,gold);gem(x,y+h/2-3,3,timber);
        };
        auto home=[&](int x,int height,int radius,bool lit){
            const int y=168-height;
            box(x-radius,y,2*radius+1,height,night);box(x-radius+2,y,2*radius-3,height,timber);
            for(int i=4;i<height;i+=6)box(x-radius+2,y+i,2*radius-3,1,rock);
            int rise=radius*2/3;
            for(int i=0;i<=rise;i++){
                int half=radius+5-i*(radius+5)/rise;
                box(x-half,y-i,2*half+1,1,i%4?rock:trim);
                r.pixel(x-half,y-i,gold);
            }
            crossbar(x-radius-4,y,2*radius+9);
            for(int d:{-1,1}){
                int u=x+d*(radius-9);
                box(u-6,y+7,13,18,night);box(u-4,y+9,9,14,lit?glow:trim);
                ln(u,y+8,u,y+24,timber);ln(u-5,y+14,u+5,y+14,timber);
                if(lit)r.glow(u,y+15,20,glow,.22f);
                post(x+radius*d,y+3,height-3);
            }
            box(x-7,145,15,23,night);box(x-5,147,10,21,lit?trim:timber);
            r.pixel(x+3,157,glow);box(x-7,165,15,2,trim);
        };
        auto flood=[&](int y){
            for(int b=y;b<=174;b++)box(177,b,370,1,mix(echo?0x437699:0x33526b,night,(b-y)/float(175-y)));
            for(int a=0;a<41;a++){
                int u=183+int(hash(a,61)%347);
                int b=y+int(hash(a,42)%unsigned(174-y));
                int dx=int(std::sin(t+a)*4);
                box(u+dx,b,2+a%9,1,a%6?0x49718c:glow);
            }
            ln(177,y,546,y,0x7cacca);
        };
        auto spray=[&](int x,int y,int h,C leaf){
            for(int i=0;i<h;i++){
                int u=x+int(std::sin(t*.72f+i*.14f)*i*.09f);
                box(u,y-i,2,1,i%4?leaf:glow);
                if(i%4==0){
                    int d=i%8?-1:1;
                    ln(u,y-i,u+d*5,y-i-4,leaf);ln(u,y-i+1,u+d*4,y-i-2,leaf);
                }
            }
        };
        auto lamp=[&](int x,int y,int drop){
            ln(x,y,x,y+drop,trim);
            int a=y+drop;
            box(x-5,a-6,11,12,night);box(x-4,a-5,9,9,glow);box(x-2,a-5,1,9,gold);
            box(x-6,a-6,13,2,gold);box(x-5,a+5,11,2,trim);light(x,a+7,1,glow);
            r.glow(x,a,18,glow,.26f);
        };
        for(int y=64;y<181;y++)box(53,y,535,1,mix(top,sky,float(y-64)/115));
        for(int i=0;i<66;i++){
            int u=61+int(hash(i,page)%512),v=66+int(hash(page,i)%63);
            r.pixel(u,v,mix(glow,sky,.5f+.4f*std::sin(t+i)));
        }
        // Far roof layers. The nearer street sits on its own foundation.
        int sunX=468+int(hash(page,12)%70);
        disk(sunX,91,18,echo?0x728dc0:past?0xb29177:0xf1ca94);
        if(echo||!future)disk(sunX+7,86,16,mix(top,sky,.20f));
        r.glow(sunX,91,45,glow,.12f);
        for(int i=0;i<33;i++){
            int x=60+16*i,y=120+int(hash(i,page)%28);
            C c=mix(rock,sky,.48f);
            box(x,y,16,168-y,c);
            for(int j=0;j<9;j++)box(x+j,y-j,17-2*j,1,c);
            if(i%4==0)ln(x+8,y,x+8,y-18,c);
            for(int j=0;j<3;j++)if(hash(i,j)%3==0)box(x+4*j+2,y+5,1,3,gold);
        }
        for(int x=58;x<563;x+=25){
            box(x,163,24,14,night);box(x,164,23,11,timber);
            ln(x,164,x+22,164,trim);box(x+1,169,19,1,rock);
        }
        const bool lit=!past;
        const int shift=int(std::sin(t)*2);
#include "render_after_wards.inc"
        // No living outline crosses the glass. Even a companion leaves
        // only its bond mark behind.
        post(68,67,105);post(166,67,105);
        cord(68,76,166,73,10);
        lamp(82,78,23);
        if(!echo){
            witnessSprite(r,120,165,ward,t,2,false,1);
            if(casebook.friends[ward].resolved)familiarSprite(r,147,162,ward,t,1,-1);
        }else{
            faded(r,120,165,witnessBase+ward,t,2);
            if(casebook.friends[ward].resolved)bondMark(r,147,162,ward,t,1,-1);
            for(int i=0;i<41;i++){
                int x=85+int(hash(i,ward)%469);
                int y=171-(i*11+int(t*(3+i%8)))%96;
                gem(x,y,i%9==1?1:0,mix(sky,glow,.55f));
            }
        }
        for(int d:{0,1}){
            int a=d?568:72;
            for(int i=0;i<=15;i++)
                box(a-1+(d?-i:i),65,2,25-3*i/2,night);
            post(a,65,112);
        }
        crossbar(52,62,536);crossbar(52,174,536);
        box(52,66,5,111,night);box(583,66,5,111,night);
        for(int x:{56,584})for(int y:{65,176})gem(x,y,3,gold);
        txt(55,188,city::windowVoice(g),echo?Teal:Gold);
        std::string state=future?tr("两条归路","Two roads home"):past?tr("当初","Before"):
            w(first?district.mercy:district.oath);
        state=clipped(r,state,286);
        txt(585-r.textWidth(state),188,state,Muted);
        ln(55,204,585,204,0x3c3d4f);
        wrapLines(r,56,211,527,city::windowLine(g),White,5,14);
        uiButton(52,287,62,26,"<   A",false);uiButton(122,287,61,26,"D   >",false);
        uiButton(191,287,124,26,echo?tr("Q  读手记","Q  Notes"):tr("Q  听余音","Q  Echo"),true);
        if(!future&&casebook.verdict[page])uiButton(323,287,139,26,echo?(past?tr("W  另一段","W  Fragment"):tr("W  原先那段","W  First")):(past?tr("W  看后来","W  After"):tr("W  看当初","W  Before")),false);
        else centre(393,zh?294:296,future?tr("阿禾与穗","Ahe and Sui"):tr("尚未裁决","Undecided"),Muted);
        uiButton(470,287,118,26,tr("E  合上窗页","E  Close"),false);
    }
