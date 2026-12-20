    void aimLines(){
        for(auto& e:a.enemies)if(e.live()&&e.ghost==ghost&&e.wind>0){
            int u=int(e.x),v=int(e.y),tx0=int(e.tx),ty0=int(e.ty),style=e.attacks%3;
            int size=8+int(14*e.wind);
            C warn=e.wind<.22f?0xffdb72:0xff6151;
            auto lineOfFire=[&](int x0,int y0,int x1,int y1){
                int n=std::max(1,int(std::hypot(float(x1-x0),float(y1-y0)))/5);
                for(int k=0;k<n;k++)b(x0+(x1-x0)*k/n,y0+(y1-y0)*k/n,2,2,warn);
            };
            if((e.kind==F::Crab&&style!=1)||(e.kind==F::Eel&&style==2)||e.kind==F::Thorn){
                lineOfFire(u,level-4,tx0>u?477:4,level-4);
                pen(warn,{{tx0-8,level-1},{tx0,level-14},{tx0+8,level-1}},2);
            }
            if((e.kind==F::Eel&&style==1)||((e.kind==F::Kite||e.kind==F::Crab)&&style==2)){
                int count=e.kind==F::Kite?3:1+e.phase();
                for(int j=-count;j<=count;j++){
                    int m=tx0+j*(e.kind==F::Kite?42:e.kind==F::Eel?58:47);
                    lineOfFire(m,41,m,e.kind==F::Eel?214:ty0);
                    pen(warn,{{m-3,37},{m,41},{m+3,37}},2);
                }
            }else if((e.kind!=F::Crab||style==1)&&e.kind!=F::Thorn){
                lineOfFire(u,v,tx0,ty0);
                arc(tx0,ty0,size,size,warn);
                for(int j=0;j<4;j++){
                    float f=j*1.5708f;
                    seg(tx0+cosine(f,size-4),ty0+sine(f,size-4),tx0+cosine(f,size+3),ty0+sine(f,size+3),warn,2);
                }
            }
        }
    }
    void carapace(const ferry::Beast& e,int u,int v,C shell,C pale,C shadow){
        int stride=e.action>0?7:sine(t*5,3);
        for(int q:{-1,1})for(int j=0;j<4;j++){
            int m=u+q*(27+j*7),h=v+stride*(j%2?1:-1)+j*3;
            int foot=u+q*(19+j*12);
            pen(ink,{{u+q*11,v+7},{m,h-4},{foot,v+19},{foot+q*4,level}},7);
            pen(shell,{{u+q*11,v+7},{m,h-4},{foot,v+19},{foot+q*4,level}},4);
            seg(m,h-4,foot,v+17,pale);
            oval(m,h-4,4,4,shadow);b(m-2,h-6,4,2,pale);
        }
        // The lighthouse carried on its back tilts above the creature.
        int deck=v-16;
        for(int q:{-1,1}){
            int h=deck-19-(q>0?14:0);
            b(u+q*12-8,h,17,37,ink);b(u+q*12-6,h,13,34,shadow);
            for(int j=-1;j<=1;j++)b(u+q*12-1+j*4,h+3,2,q>0?13:6,j?lamp:light);
            fill(ink,{{u+q*12-13,h},{u+q*12+3,h-17},{u+q*12+12,h}});
            seg(u+q*12+3,h-17,u+q*12+11,h,pale);
            b(u+q*12-10,h-2,20,3,shell);
            chain(u+q*23,h,deck+3,trim);
        }
        b(u-4,deck-41,6,44,ink);seg(u-2,deck-51,u-2,deck-27,shell,2);
        pearlLamp(u-2,deck-46,!ghost);
        oval(u,v+2,32,22,ink);oval(u,v-1,30,20,shell);
        oval(u,v+4,25,15,shadow);
        for(int j=-3;j<=3;j++){
            int m=u+j*8,h=v-19+std::abs(j)*2;
            fill(ink,{{m-6,h+3},{m+1,h-7},{m+5,h+1},{m,h+14}});
            fill(pale,{{m-3,h+1},{m+1,h-5},{m+3,h+3},{m,h+9}});
            b(m-4,h+6,6,2,shell);
        }
        for(int q:{-1,1}){
            int xx=u+q*14,yy=v+2;
            oval(xx,yy,7,6,ink);oval(xx,yy-1,4,3,light);b(xx-1,yy-4,2,6,danger);
            pen(pale,{{u+q*21,v-5},{xx,v-6},{u+q*4,v-1}},2);
            int m=u+q*52,h=v-(e.wind>0?24+int(16*e.wind):6+sine(t*3+q,4));
            seg(u+q*25,v+8,m,h+7,ink,12);seg(u+q*25,v+8,m,h+7,shell,7);
            for(int j=1;j<5;j++){
                int x1=u+q*(25+5*j),y1=v+8+(h-v-1)*j*5/27;
                seg(x1-q*3,y1-3,x1+q*3,y1+2,shadow,2);
                seg(x1-q*2,y1-4,x1+q*2,y1-1,pale);
                oval(x1+q*2,y1+3,1,1,pale);
            }
            Scrawl claw{r,m*2,h*2,2,q};
            claw.fill(ink,{{-10,8},{-14,-7},{-8,-17},{-2,-3},{6,-7},
                {4,-20},{14,-14},{19,-5},{16,10},{5,15}});
            claw.fill(shell,{{-7,7},{-11,-6},{-8,-14},{-3,1},{10,-3},
                 {6,-17},{16,-7},{14,6},{5,12}});
            for(int j=0;j<3;j++){
                claw.pen(shadow,{{-6+j*5,2},{-2+j*5,6},{2+j*5,8}});
                claw.p(1+j*3,5,pale);
            }
            claw.seg(5,-16,14,-6,pale);claw.b(15,-5,1,5,pale);
            claw.pen(pale,{{-9,5},{-4,7},{9,3},{15,-6}},2);
        }
        for(int j=-3;j<=3;j++)b(u+j*4-1,v+10+std::abs(j),2,6,light);
        gleam(u,v,27,0xfc5223,.22f);
    }
    void wings(const ferry::Beast& e,int u,int v,C feathers,C edge,C shadow){
        int beat=e.action>0?-5:sine(t*3.1f,21);
        for(int q:{-1,1}){
            Scrawl w0{r,2*u,2*v,2,q};
            w0.fill(ink,{{0,-10},{22,-23},{53,-24+beat},{86,-30+beat},{66,10+beat},
                {53,5+beat},{17,20},{0,15}});
            w0.fill(feathers,{{0,-9},{18,-21},{55,-21+beat},{80,-25+beat},{60,5+beat},
                {45,13+beat/2},{17,10},{0,15}});
            for(int j=0;j<8;j++){
                int m=15+8*j,h=-13+beat*j/7,y1=29+beat*j/7-4*j;
                w0.fill(ink,{{m-8,h},{m+5,h-3},{m+16,y1-7},{m+13,y1+10},{m+7,y1+2}});
                w0.fill(j%2?shadow:feathers,{{m-6,h+2},{m+2,h},{m+12,y1-7},{m+11,y1+4}});
                w0.seg(m-2,h+1,m+10,y1-1,edge);
                w0.seg(m-3,h-3,m+3,h-4,shadow,3);
                if(j%2==0)w0.pen(edge,{{m+5,y1-7},{m+10,y1-3},{m+13,y1+3}});
                w0.p(m+6,h+6,shine);
            }
            w0.pen(shadow,{{3,-9},{20,-20},{58,beat-24},{84,beat-28}},6);
            w0.pen(edge,{{3,-9},{20,-20},{58,beat-24},{84,beat-28}},2);
            w0.oval(22,-18,5,5,shadow);w0.oval(22,-19,3,3,edge);
            w0.pen(shadow,{{10,4},{16,24},{11,36},{8,31}},3);
            w0.pen(light,{{16,21},{16,28},{19,32}});
        }
        for(int j=-2;j<=2;j++){
            int k=u+j*5,off=46-std::abs(j)*6+sine(t*3+j,2);
            fill(ink,{{k-4,v+10},{k+5,v+10},{k+j*3,v+off}});
            seg(k,v+13,k+j*3,v+off-4,j%2?feathers:edge,2);
        }
        oval(u,v,17,24,ink);oval(u,v,15,21,shadow);
        for(int j=-2;j<=2;j++)pen(edge,{{u+j*6,v},{u+j*5,v+5},{u+j*3,v+16-std::abs(j)*4}},2);
        Scrawl head{r,u*2,v*2,2,u>a.hand().x?1:-1};
        head.fill(ink,{{-19,-7},{-14,-21},{9,-19},{16,-27},{17,-12},{-6,-3},{-17,8}});
        head.fill(edge,{{-16,-8},{-10,-19},{8,-17},{14,-23},{11,-13},{-4,-8},{-16,3}});
        head.pen(edge,{{0,-16},{5,-24},{14,-28}},2);
        head.pen(shadow,{{1,-15},{9,-18},{17,-28}},2);
        head.pen(light,{{-16,-6},{-13,-13},{-5,-18}});
        head.oval(-6,-13,4,3,ink);head.oval(-7,-13,2,1,danger);
        head.pen(shadow,{{-8,-7},{1,-8},{7,-14}},2);
        gleam(u,v-12,17,0xff6930,.36f);
    }
    void serpent(const ferry::Beast& e,int u,int v,C scale,C bone,C shadow){
        // Lay in the whole spine before its scales, so the underside of a
        // forward link cannot paint a black seam across the previous one.
        constexpr int count=32;
        int facing=a.hand().x>=u?-1:1;
        P spine[count+1];int radii[count+1];
        for(int j=0;j<=count;j++){
            float theta=t*2.24f-j*.247f;
            int h=v+sine(theta,std::min(38,5*j))+sine(theta*.32f,12*j/count);
            h=std::clamp(h,52,204);
            spine[j]={u+facing*(j*4+sine(theta*.74f,j/2)),h};
            radii[j]=std::max(2,15-(j*j/93+j/9));
        }
        for(int j=count;j>0;j--){
            auto m=spine[j],n=spine[j-1];int w=radii[j];
            seg(n.u,n.v,m.u,m.v,ink,w*2+3);
            if(j%2==0){
                int tip=m.u+facing*(10+w/2);
                fill(shadow,{{m.u-3,m.v-w+2},{tip,m.v-w-6},{m.u+7,m.v-w+3}});
                seg(m.u,m.v-w,tip,m.v-w-6,bone);
            }
        }
        for(int j=count;j>0;j--){
            auto m=spine[j];int w=radii[j];
            oval(m.u,m.v,w,w,shadow);
            oval(m.u,m.v-2,w-1,std::max(2,w-2),j%4==0?mix(scale,shadow,.37f):scale);
            oval(m.u,m.v-w/2,w-1,std::max(1,w/3),mix(scale,bone,.43f));
            if(j%2==0){
                int h=cosine(t-j*.26f,3);
                pen(shadow,{{m.u+3*facing,m.v-w+2},{m.u+facing,m.v-1},{m.u+4*facing,m.v+w-1}});
                b(m.u,m.v-w+2,3,1,bone);b(m.u,m.v+h-1,2,2,shadow);
                if(j%6==0){
                    int x0=m.u+2*facing;
                    oval(x0,m.v,4,4,ink);oval(x0,m.v,2,2,bone);
                    star(x0,m.v,1,pearl);gleam(x0,m.v,14,ice,.36f);
                }
            }
        }
        auto tail=spine[count];int tu=tail.u,tv=tail.v,off=sine(t*2.5f,5);
        fill(scale,{{tu-facing*9,tv},{tu+facing*13,tv-13+off},{tu+facing*10,tv+off},{tu+facing*12,tv+12+off}});
        pen(bone,{{tu+facing*13,tv-13+off},{tu,tv-2},{tu+facing*12,tv+12+off}});
        int saveD=d,saveX=x;
        // Mirror the head independently of the rest of the scene.
        if(facing<0){d=-1;x=u*4;}
        int bite=e.wind>0?11:3+sine(t*4,2);
        for(int q:{-1,1}){
            pen(ink,{{u+2,v+q*10},{u+29,v+q*27},{u+52,v+q*22}},6);
            pen(bone,{{u+2,v+q*10},{u+29,v+q*27},{u+52,v+q*22}},2);
        }
        oval(u,v,22,19,ink);oval(u+1,v-2,20,16,scale);
        fill(ink,{{u+9,v-18},{u-11,v-20},{u-34,v-5},{u-29,v+6},{u-13,v+9},{u+17,v+12}});
        fill(scale,{{u+7,v-17},{u-11,v-17},{u-31,v-5},{u-22,v+1},{u+10,v-5}});
        fill(ink,{{u-31,v-3},{u-23,v+1},{u+8,v},{u+8,v+14},{u-28,v+bite+7}});
        pen(shadow,{{u+13,v+6},{u-3,v+13},{u-28,v+bite+4}},8);
        for(int j=0;j<6;j++){
            int m=u-26+5*j;
            fill(light,{{m-2,v},{m,v+4+j%2*3},{m+2,v-1}});
            fill(bone,{{m-1,v+bite+4},{m+1,v+bite+4},{m+1,v+bite}});
        }
        oval(u-8,v-9,6,6,shadow);oval(u-8,v-9,4,4,light);b(u-9,v-13,2,8,danger);
        arc(u+9,v,9,14,bone,2,-13,15);
        pen(bone,{{u-11,v-17},{u-5,v-27},{u+1,v-20},{u+10,v-32},{u+17,v-16}},3);
        for(int i=0;i<3;i++){
            link(u-24,v+1,u-61,v+14*i+sine(t*5+i*2,7),9,scale);
            star(u-61,v+14*i+sine(t*5+i*2,7),2,light);
        }
        x=saveX;d=saveD;
    }
    void guardians(){
        for(auto& e:a.enemies){
            if(!e.live())continue;
            int u=int(e.x),v=int(e.y);
            if(e.ghost!=ghost){
                // Just a wake across the veil, never a hittable silhouette.
                if(e.large()){
                    arc(u,level,38,6,trim);arc(u,level,27,4,mist);
                    for(int j=0;j<5;j++)star(u+12*(j-2),level-int((t+j*.3f)*27)%37,1,trim);
                }
                continue;
            }
            if(e.turn>0){
                for(int j=0;j<36;j++){
                    float theta=j*.17453f+e.turn;
                    star(u+cosine(theta,int(e.turn*45)),v+sine(theta,int(e.turn*27)),1,shine);
                }
                continue;
            }
            C tone=e.hurt>0?light:ghost?0x487cb4:0xae3b35;
            C high=e.hurt>0?pearl:ghost?0xa4faec:0xffa552;
            C base=ghost?0x242453:0x522335;
            if(e.large()){
                if(e.kind==F::Crab)carapace(e,u,v,tone,high,base);
                else if(e.kind==F::Kite)wings(e,u,v,tone,high,base);
                else serpent(e,u,v,tone,high,base);
            }else{
                int side=u>a.hand().x?-1:1;
                Scrawl f{r,u*2,v*2,2,side};
                int flap=sine(t*8,5);
                if(e.kind==F::Lamp){
                    f.oval(0,0,10,11,ink);f.oval(0,1,8,8,tone);
                    for(int j=-1;j<=1;j++)f.pen(high,{{j*5,4},{j*8,11},{j*7+flap,18}});
                    f.oval(0,0,6,4,ink);f.oval(1,0,4,3,danger);f.p(2,-1,light);
                    f.pen(high,{{-11,-2},{-6,-9},{5,-10},{11,-2}},2);
                }else if(e.kind==F::Leech){
                    for(int j=6;j>=0;j--){
                        int k=sine(t*6+j*.8f,j);
                        f.oval(-j*3,k,7-j,8-j,ink);f.oval(-j*3,k,6-j,7-j,j%2?tone:base);
                        f.p(-j*3,k,high);
                    }
                    f.oval(3,0,5,5,high);f.oval(4,0,4,4,ink);f.b(4,-2,2,4,danger);
                }else if(e.kind==F::Heron){
                    f.fill(ink,{{-16,4},{-12,-5},{-17,-19+flap},{0,-8},{11,-12+flap},{4,6},{-6,9}});
                    f.pen(tone,{{-13,3},{-4,1},{-7,-5},{-14,-15+flap}},4);
                    f.pen(high,{{-12,-13+flap},{-2,-4},{6,-3},{13,1},{4,0}},2);
                    f.oval(1,-4,2,2,danger);
                }else{
                    for(int j=-3;j<=3;j++){
                        int yy=-13+std::abs(j)*3;
                        f.seg(0,1,j*5,yy,ink,5);f.seg(0,1,j*5,yy,tone,2);f.b(j*5-1,yy,2,2,high);
                    }
                    f.oval(0,2,10,7,ink);f.oval(0,1,7,5,tone);
                    f.b(-5,-1,10,4,base);f.b(-2,0,5,2,light);
                }
                b(u-9,v-17,18,3,ink);b(u-8,v-16,16*e.hp/e.limit,1,danger);
            }
            if(e.wind>0)gleam(u,v,24,danger,.41f);
        }
    }
