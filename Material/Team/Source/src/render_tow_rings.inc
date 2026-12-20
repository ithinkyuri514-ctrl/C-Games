    void shelves(){
        // Each address of the dual ledge gets a continuous hull profile.
        // The upper lip remains exactly the top edge used for standing.
        int low=std::max(1,cx/16-12),high=std::min((cx+r.width)/16+14,g.room().w-1);
        auto& m=g.room();T active=soul?T::Spirit:T::Material;
        for(int u=low;u<high;u++)for(int v=1;v<m.h-1;v++){
            T a=m.at(u,v);
            int x0=u*16-cx,y0=v*16-cy;
            if(y0>r.height+43||y0< -110)continue;
            if(a==T::Platform){
                if(m.at(u-1,v)==a)continue;
                int end=u+1;while(end<m.w&&m.at(end,v)==a)++end;
                int width0=(end-u)*16;
                for(int e0:{x0+6,x0+width0-7}){
                    int base=ground(e0);
                    plank(e0,y0-7,e0,base+11,4);
                    seg(e0,y0+27,x0+width0/2,y0+3,plaster,6);
                    seg(e0,y0+26,x0+width0/2,y0+2,trim);
                    b(e0-3,y0-9,7,4,iron);b(e0-3,y0-9,7,1,gleamEdge);
                }
                rope(x0+6,y0-6,x0+width0-7,y0-6,4,trim);
                for(int d0=0;d0<width0;d0+=8){
                    int dx=x0+d0;
                    b(dx,y0,8,7,iron);b(dx,y0+1,7,4,trim);b(dx,y0,7,1,gleamEdge);
                    p(dx+2,y0+3,iron);
                }
            }
            if(a!=active||m.at(u,v-1)==a)continue;
            int end=v+1;while(m.at(u,end)==a)end++;
            int depth=(end-v)*16;
            C light0=soul?0x63eaca:0xffcb73;
            C scale0=soul?0x29698c:0x8a4541;
            int left=0,right=0;
            while(u-left>1&&m.at(u-left-1,v)==a)left++;
            while(u+right<m.w-1&&m.at(u+right+1,v)==a)right++;
            if(!left&&!right&&depth>20){
                plank(x0+6,y0+8,x0+6,ground(x0+6)+17,8);
            }
            int l0=m.at(u-1,v+1)!=a&&m.at(u-1,v)!=a&&m.at(u-1,v-1)!=a;
            int r0=m.at(u+1,v+1)!=a&&m.at(u+1,v)!=a&&m.at(u+1,v-1)!=a;
            for(int dx=0;dx<16;dx++){
                int i=x0+dx;
                int cut=(l0?15-dx:r0?dx:0);
                int start=std::max(0,(cut-9)/2);
                int len=std::max(3,depth-cut*2/3-int(hash(i+cx,k)%3));
                b(i,y0+start,1,len-start,iron);
                int n=(u*16+dx)%27;
                for(int j=2;j<len-3;j++){
                    bool rivet=((j%8)==3&&n==11);
                    int band=(j+(n-13)*(n-13)/47)%8;
                    C scale=mix(scale0,iron,.2f+j*.011f);
                    C c=rivet?gleamEdge:band==0?iron:band==1?mix(scale,light0,.33f):scale;
                    p(i,y0+j,c);
                }
                p(i,y0+start,light0);p(i,y0+start+1,scale0);
                if(dx%5==0)p(i,y0+len-2,scale0);
            }
            if((left+right)>=4&&left==right){
                int a0=x0+8;
                if(soul){
                    // These are pieces of vanished vessels, tied to the hook
                    // directly above the deck, or growing out of its keel.
                    bool hung=false;
                    for(auto& pair:m.spans)if(std::abs(pair.b.x-a0-cx)<8&&pair.b.y==y0+cy)hung=true;
                    if(hung){
                        rope(a0-41,y0,a0,y0-34,2,trim,2);
                        rope(a0+41,y0,a0,y0-34,2,trim,2);
                    }
                    for(int s:{-1,1}){
                        pen(iron,{{a0+39*s,y0+15},{a0+50*s,y0+9},{a0+56*s,y0-3},{a0+55*s,y0-8},{a0+51*s,y0-8}},4);
                        pen(light0,{{a0+39*s,y0+15},{a0+50*s,y0+9},{a0+56*s,y0-3},{a0+55*s,y0-8},{a0+51*s,y0-8}});
                    }
                    pin(a0,y0+10,5,true);
                    for(int i=0;i<14;i++){
                        int q=(int(t*19)+i*17)%64;
                        b(a0-56+i*8,y0-q-6,1,2,mix(light0,iron,q/70.f));
                    }
                }else{
                    int toe=std::max(y0+24,ground(a0));
                    if(k==3||k==4||k==10){
                        if(k==3)quartz(a0,toe+41,toe-y0+25,3,0xa982b1,true);
                        else{
                            C bark=k==4?0x76594c:0x51363b;
                            for(int s:{-1,1}){
                                pen(iron,{{a0+41*s,y0+11},{a0+16*s,y0+28},{a0+2*s,y0+75},{a0+23*s,toe+12}},11);
                                pen(bark,{{a0+41*s,y0+10},{a0+16*s,y0+28},{a0+2*s,y0+75},{a0+23*s,toe+12}},7);
                                pen(gleamEdge,{{a0+42*s,y0+11},{a0+17*s,y0+28},{a0+4*s,y0+75},{a0+24*s,toe+12}});
                            }
                            if(k==10)for(int j=0;j<17;j++){
                                int dx=int(hash(j,v)%92)-46;
                                int e0=y0+19+int(hash(v,j)%14);
                                oval(a0+dx,e0,6,4,j%3?0x48634b:0x7a8a38);
                            }
                        }
                    }else if(k==1||k==7){
                        for(int s:{-1,1}){
                            int a1=a0+31*s;
                            b(a1-1,-1,3,y0+4,iron);b(a1,-1,1,y0+4,trim);
                            for(int j=0;j<y0;j+=17)b(a1-2,y0-j,5,3,iron);
                            pin(a1,y0+6,4,false);
                        }
                        light(a0,y0+32,14,true);
                    }else if(k==11||k==6){
                        wall(a0,toe+46,25,toe+30-y0,u,true);
                        for(int j=54;j<toe-y0;j+=43)glass(a0,y0+j,9,19,true,true);
                        pennant(a0-28,y0-34,1,roof,32);
                        b(a0-29,y0-34,3,35,iron);
                    }else{
                        trestle(a0,y0+19,37,toe+34);
                        plank(a0-44,y0+14,a0+44,y0+14,4,true);
                        if(k==2)wheel(a0,y0+47,23,t*.39f,trim,10);
                        if(k==0||k==8){light(a0-41,y0+12,16,true);light(a0+41,y0+12,13,false);}
                    }
                }
            }
        }
    }
    void dial(int u,int v,int latch){
        bool catch0=tow::aligned(k,latch,g.line.clock);
        C spark=catch0?0xffffbc:0xffd56f;
        oval(u,v,24,24,iron);oval(u,v,22,22,trim);oval(u,v,21,21,0x0d1629);
        for(int j=0;j<102;j++){
            float a=6.2831853f*j/102;
            bool arc=std::cos(a)>.23f;
            if(arc||j%4==0)seg(u+int(std::sin(a)*15),v-int(std::cos(a)*15),
                   u+int(std::sin(a)*20),v-int(std::cos(a)*20),arc?spark:Muted,arc?2:1);
        }
        float a=g.line.clock*1.77f+latch*2.094f;
        int dx=int(18*std::sin(a)),dy=-int(18*std::cos(a));
        seg(u,v,u+dx,v+dy,0xfdfbfa,2);oval(u,v,3,3,White);
        if(catch0)gleam(u+dx,v+dy,20,Gold,.28f);
    }
    void key(int u,int v,const char* key0,C c){
        b(u-8,v-8,17,16,iron);b(u-7,v-7,15,13,c);
        b(u-6,v-6,13,11,Ink);r.text(u-2,v-4,key0,c);
    }
    void rings(){
        if(g.room().spans.empty())return;
        auto& cast=g.line.cast;
        int chosen=cast.hooked>=0?cast.hooked:cast.target;
        for(int i=0;i<int(g.room().spans.size());i++){
            auto& link=g.room().spans[i];
            auto a=link.end(soul),far=link.end(!soul);
            int u=a.x-cx,v=a.y-cy-35,w=far.x-cx,e=far.y-cy-35;
            bool hooked=cast.hooked==i,focus=i==chosen&&g.mode==Mode::Playing;
            bool crossing=cast.after>0&&cast.trail==i;
            bool m=link.latch>=0,done=tow::fixed(g,i);
            if(!on(u,59)&&!crossing)continue;
            if(v< -72||v>r.height+64)continue;
            C c=soul?0x68eedc:0xffbf5e;
            if(focus||crossing){
                if(crossing||hooked){
                    C trail=crossing?0xb0f7e4:0x6eafba;
                    if(crossing){
                        float mix0=std::clamp(cast.after*1.64f,0.f,1.f);
                        seg(w,e+22,u,v+22,mix(iron,c,mix0),1+int(3*mix0));
                        for(int j=0;j<22;j++){
                            int q=(j*11+int((1-mix0)*110))%110;
                            int a0=w+(u-w)*q/110;
                            int v0=e+22+(v-e)*q/110+int(13*std::sin(j*4+mix0*4));
                            star(a0,v0,1,mix(iron,trail,mix0));
                        }
                    }
                    for(int j=0;j<=28;j++){
                        int a0=u+(w-u)*j/28, v0=v+(e-v)*j/28+j*(28-j)/14;
                        b(a0,v0,2,1,j%4==0?White:trail);
                        if(j==(int(t*20)%28))star(a0,v0,2,0xffffff);
                    }
                    diamond(r,w,e,9,Ink);diamond(r,w,e,7,soul?Gold:Teal);
                    diamond(r,w,e,5,Ink);diamond(r,w,e,2,White);
                }
                if(hooked){
                    int x0=int(g.player.x)-cx,y0=int(g.player.y)-cy-14;
                    seg(x0,y0,u,v,iron,3);seg(x0,y0,u,v,c);
                }
                gleam(u,v,49,c,.32f);
            }
            int d0=far.x>a.x?1:-1;
            if(!m){
                int bob=int(std::sin(t*2.5f+i)*2);
                // A small free ring is a crossing, never a puzzle switch.
                v+=bob;
                if(focus){
                    Carving{{r,u,v,1,-d0}}.token(false,soul);
                    key(u,v-22,hooked?"Q":"Z",c);
                }else{
                    oval(u,v,7,5,iron);oval(u,v,5,3,mix(c,iron,.36f));
                    b(u+d0*2,v-1,2,1,c);
                    for(int s:{-1,1})seg(u-d0*4,v,u-d0*9,v+4*s,mix(c,iron,.18f),2);
                    p(u,v-3,c);
                }
                continue;
            }
            bool bright=focus||tow::next(g)==i;
            int n=tow::number(k,link.latch);
            seg(u,v-24,u,v-8,iron,3);seg(u,v-25,u,v-9,trim);
            oval(u,v,23,14,iron);oval(u,v,21,12,done?0x25635a:plaster);
            Carving{{r,u,v,1,-d0}}.token(!bright&&!done,soul);
            if(done){
                pin(u+19,v+7,5,true);
                pen(0xfffedf,{{u+16,v+7},{u+18,v+10},{u+22,v+4}},2);
            }
            if(k==6&&!done)dial(u,v-49,link.latch);
            else if(!done){
                int realm=tow::direction(k,link.latch);
                C hint0=realm==1?Gold:realm==2?Teal:bright?0xffe8ba:Muted;
                b(u-17,v-32,35,12,iron);
                if(realm){
                    int dest=realm==2?-1:1;
                    pen(hint0,{{u+8,v-26},{u+12,v-26+3*dest},{u+16,v-26}},2);
                }
                for(int j=0;j<=n;j++)seg(u-n*4+j*7-2,v-23,u-n*4+j*7,v-29,hint0,2);
            }
            if(focus)key(u+28*d0,v-12,hooked?"Q":"Z",c);
            if(g.line.last==i&&g.line.spark>0){
                int rad=21+int((1.4f-g.line.spark)*18);
                for(int n0=0;n0<12;n0++){
                    float angle=6.2831853f*n0/12+t*.42f;
                    star(u+int(rad*std::cos(angle)),v+int(rad*std::sin(angle)),1,g.line.signal>0?amber:0xff7349);
                }
            }
        }
    }
