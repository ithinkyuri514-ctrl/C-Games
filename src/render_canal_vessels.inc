    void lifeline(){
        int u=int(a.boat.x),v=int(a.boat.y)-15,xx=int(a.fish.x),yy=int(a.fish.y);
        if(c.key==K::Thread){
            seg(u,v,xx,yy,ink,3);seg(u,v,xx,yy,a.latched?light:foam);
            if(!a.latched)for(int i=0;i<6;i++){
                int k=(i*20+int(t*43))%120;
                star(u+(xx-u)*k/120,v+(yy-v)*k/120,1,0xffe1aa);
            }
        }else{
            int span=int(std::hypot(float(xx-u),float(yy-v)));
            float drop=std::min(12.f,span*.066f);
            for(int j=0;j<span;j+=5){
                float k=float(j)/span;
                b(int(u+(xx-u)*k),int(v+(yy-v)*k+4*drop*k*(1-k)),2,1,ghost?0xbb9f6b:0x41b9ae);
            }
        }
        if(!ghost){
            arc(xx,yy,7,7,ice,1,3,28);arc(xx,yy,7,7,ice,1,35,60);star(xx,yy,2,foam);
        }else{
            // The boat is a crease in the water here. The living pilot is
            // deliberately omitted, even during an attack or a jump.
            arc(u,v+15,22,3,ice,1,1,30);arc(u,v+15,26,5,trim,1,3,27);
            seg(u,v+9,u,v+3,amber);oval(u,v,2,2,light);gleam(u,v,18,amber,.21f);
        }
    }
    void vessel(){
        int u=int(a.hand().x),v=int(a.hand().y);
        int side=a.hand().face,hop=sine(t*3.5f,1);
        C hi=a.hurt>0?danger:ghost?ice:amber;
        if(!ghost){
            if(v<level)arc(u,level+2,27,4,trim);
            Scrawl art{r,u*2,(v+hop)*2,1,side};
            for(int k=0;k<12;k++){
                int j=(int(41*t)+13*k)%42;
                art.b(-43-j,-5-j/8+int(hash(k,22)%9),3+int(hash(j,k)%7),1,k%2?foam:mist);
            }
            art.fill(ink,{{-47,-23},{-26,-18},{18,-18},{43,-23},{54,-34},{51,-14},
                      {35,-1},{26,4},{-25,4},{-37,-2},{-45,-14}});
            art.fill(heart,{{-44,-21},{-20,-15},{31,-17},{51,-29},{45,-12},
                    {25,1},{-25,2},{-37,-6}});
            int stroke=int(std::sin(t*(std::abs(a.boat.vx)>2?9.f:2.6f))*15);
            art.seg(-23+stroke/2,-33,-31-stroke,7,ink,5);
            Riverman pilot(r,2*u-side*3,(v+hop)*2-8,1,-side,t);
            pilot.deckFigure(false,a.recoil>0);
            art.pen(ink,{{-47,-19},{-19,-14},{19,-15},{43,-20},{51,-29}},6);
            art.pen(sawn,{{-45,-21},{-20,-16},{20,-17},{41,-21},{52,-31}},3);
            art.pen(cut,{{-38,-14},{-19,-10},{19,-11},{47,-20}},3);
            art.pen(bark,{{-39,-7},{-18,-5},{24,-6},{42,-12}},5);
            for(int j=-3;j<=3;j++){
                int yy=-12-std::abs(j);
                art.b(10*j,yy,2,8,brick);art.b(10*j,yy,2,2,amber);
            }
            art.seg(-12+stroke/2,-30,-24-stroke,7,sawn,3);
            art.seg(-22-stroke,-2,-24-stroke,8,trim,6);
            art.seg(33,-21,33,-47,iron,4);art.seg(33,-45,45,-45,iron,3);
            art.oval(43,-37,6,7,bark);art.oval(43,-37,4,6,amber);
            art.oval(42,-38,2,4,pearl);
            art.gleam(43,-37,37,amber,.63f);
            if(a.recoil>0){
                art.seg(5,-34,40,-30,0xb0553b,6);
                art.seg(6,-36,40,-32,light,2);art.gleam(40,-30,18,amber,.57f);
            }
            if(v>=level){
                arc(u,v+1,24,3,foam,1,2,18);
                for(int j=0;j<4;j++)b(u-side*(27+j*4),v+3+j*2,8,1,j%2?trim:shine);
            }
        }else{
            // A thumb-sized brass fish becomes the keel of the second craft.
            Carving fish{{r,2*u,(v+hop)*2,1,-side}};
            for(int j=0;j<8;j++){
                int dx=12+j*3,dy=sine(t*6-j*.5f,4);
                fish.b(dx,dy,4,2,j>4?mist:ice);
            }
            fish.token(false,false);fish.oval(-10,-2,1,1,pearl);
            fish.gleam(-10,-2,29,ice,.4f);
            if(std::abs(a.fish.vx)+std::abs(a.fish.vy)>45)fish.star(21,1,2,pearl);
        }
        int y0=ghost?v:v-11;
        if(a.ward>0||a.immune>.3f){
            C outer=a.ward>0?pearl:hi;
            int size=ghost?17:30;
            arc(u,y0,size,size-3,outer,1,3,16);
            arc(u,y0,size,size-3,outer,1,36,53);
            if(a.ward>0){
                arc(u,y0,size+1,size-2,ice,2);
                for(int j=0;j<6;j++)star(u+cosine(t*5+j*1.047f,size),
                    y0+sine(t*5+j*1.047f,size-3),2,light);
            }
        }
        if(a.streak==3)gleam(u,y0,29,light,.34f);
    }
    void traces(){
        for(auto s:a.bolts)if(s.life>0&&(s.side&(ghost?2:1))){
            int u=int(s.x),v=int(s.y);
            C k=s.kind>=3?(s.kind==3?light:ghost?ice:amber):s.side==3?0xff7639:danger;
            if(s.kind==1){
                fill(ink,{{u-11,v+8},{u-6,v-7},{u,v-13},{u+7,v-12},{u+3,v-8},{u+11,v+8}});
                pen(k,{{u-9,v+4},{u-6,v-5},{u,v-11},{u+6,v-10}},3);
                pen(light,{{u-7,v+3},{u,v-7},{u+3,v-7}},2);
            }else{
                int sx=u-int(s.vx*.055f),sy=v-int(s.vy*.055f);
                seg(sx,sy,u,v,ink,4);seg(sx,sy,u,v,k,2);oval(u,v,4,4,ink);
                oval(u,v,3,3,k);star(u,v,s.kind==3?4:1,pearl);
            }
            gleam(u,v,s.kind==3?23:13,k,.44f);
        }
        for(auto q:a.rings)if(q.time>0){
            float spread=1-q.time/.48f;
            int u=int(q.x),v=int(q.y),n=int(29*spread);
            C k=mix(q.kind==3?danger:q.kind==2?shine:q.kind==1?ice:pearl,trim,spread);
            if(std::abs(v-level)<2&&q.kind==0)arc(u,v,n,n/5,k);
            else for(int j=0;j<8;j++){
                float theta=j*.7854f+spread*.88f;
                int x1=u+cosine(theta,n),y1=v+sine(theta,n);
                seg(x1,y1,x1+cosine(theta,3),y1+sine(theta,3),k,q.time>.33f?2:1);
            }
        }
    }
