    // Break out of the gallery into the bay seen in Lin's charcoal sketch.
    // Peaks, ferry lights and reflections scroll at different depths.
    void headland(){
        int left=X(173),y=Y(32);
        if(left>=ScreenW)return;
        int a=std::max(0,left),b=ScreenW,horizon=y-52;
        bool blue=g.spirit;
        C deep=blue?0x0d1731:0x241c37,zenith=blue?0x295e87:0x7d4957,
          cloud=blue?0x8bdeeb:0xffb870,ridge=blue?0x355076:0x754458;
        int dx=(cx-2496)/5;
        for(int j=0;j<ScreenH;j++){
            float u=std::clamp((horizon-j)/335.f,0.f,1.f);
            C c=u>.42f?mix(zenith,deep,(u-.42f)/.58f):mix(cloud,zenith,u/.42f);
            if(j>=horizon)c=mix(blue?0x31566a:0x423042,base,std::min(1.f,(j-horizon)/82.f));
            box(a,j,b-a,1,c);
        }
        int moon=left+286+dx*3,sky=horizon-175;
        if(moon>a-30){
            r.glow(moon,sky,112,cloud,.27f);r.circle(moon,sky,33,mist);
            r.circle(moon,sky,31,blue?0xdafff2:0xffe6ad);
            if(blue)r.circle(moon+10,sky-4,29,0x335881);
            for(int j=-27;j<=27;j+=6)if(!blue)box(moon-14+j/5,sky+j,19,1,0xffdfa6);
        }
        for(int i=0;i<62;i++){
            int v=int(hash(i,5)%870),u=left+v+(dx*2)%97;
            int j=horizon-int(hash(v,1)%256)-48;
            if(i<48)r.pixel(u,j,mix(zenith,White,(i%4+1)*.19f));
            else{
                int width=int(hash(i,7)%111)+16;
                for(int n=0;n<4;n++)r.blend(u+n*11,j-2*n,width-13*n,2,cloud,.17f);
            }
        }
        for(int layer=0;layer<3;layer++)for(int x=a;x<b;x++){
            int u=x+cx-(cx-2496)*(4-layer)/5;
            auto peak=[&](int x0,int h,float m){return h-int(std::abs(u-x0)*m);};
            int main=std::max({peak(2810,109,.76f),peak(2935,149,1.16f),peak(3001,92,1.32f),peak(3101,123,.7f),
                peak(3250,78,.91f),peak(3445,109,.64f)});
            float rough=std::sin(u*.075f+layer)*5+std::sin(u*.15f+layer)*3+std::sin(u*.38f)*1.4f;
            int z=layer==0?std::max(52,main)+int(rough):layer==1?
                29+int(std::cos(u*.024f)*15+rough*1.8f):13+int(5*std::sin(u*.05f)+rough*.55f);
            C m=layer?mix(ridge,beam,layer*.37f):mix(ridge,cloud,.14f+float(hash(u/7,8)%7)*.013f);
            box(x,horizon-z,1,z,m);
            if(layer==0&&z>68){
                int d=int(std::min(19.f,(z-60)*(.15f+.17f*(1.f+std::sin(.135f*u)))))+int(hash(u,3)%3);
                box(x,horizon-z,1,d,mix(cloud,ice,.38f+float(u%7)*.02f));
                if(hash(u,5)%4==1)box(x,horizon-z+d+2,1,5,mix(m,cloud,.5f));
            }
            if(layer==2&&u%5==0){
                int h=int(hash(u/5,21)%17);box(x-2,horizon-z-h,5,h+5,m);
                for(int j=0;j<4;j++)box(x-3+j,horizon-z-h-j*2,7-2*j,2,m);
                if(u%3==1)r.pixel(x+1,horizon-z-h+4,fire);
            }
        }
        for(int k=0;k<220;k++){
            int x=left+int(hash(k,112)%980)+int(std::sin(t*1.2f+k)*4);
            int z=horizon+int(hash(3,k)%52);
            if(k%3==2)box(x,z,4+k%13,1,mix(base,cloud,.13f+.07f*(k%6)));
        }
        if(!blue){
            for(int j=0;j<7;j++){
                int x=X(185)+j*66+int(t*5+j*2)%54,v=horizon+5+(j%3)*13;
                if(!seen(x,30))continue;
                box(x-15,v,30,2,beam);box(x-12,v+2,24,2,beam);box(x,v-22,1,22,beam);
                for(int i=0;i<12;i++)box(x+1,v-20+i,2+i/2,1,trim);
                if(done(west::Safe))lantern(x-5,v-1,12);
            }
        }else for(int i=0;i<48;i++){
            int x=left+int(hash(i,83)%822);int v=horizon-13-(int(t*8)+i*451)%206;
            if(i%9==0)gem(x,v,2,Teal);else box(x,v,1,3,mist);
        }
        // The last buttress frames the open sky, not a hard screen cut.
        for(int i=0;i<50;i++){
            int u=left-47+i;
            box(u,0,1,y-72-int(std::sqrt(float(52*52-i*i))),i<9?base:wall);
        }
        brace(left,y+19,left,y-411,12);brace(left-21,y-258,left+100,y-258,7);
        brace(left+3,y-174,left+92,y-255,6);
        pulley(left+90,y-258,14,.42f,trim);lantern(left+87,y-154,105);
        box(left+7,y-246,7,246,beam);
        int last=left;
        for(int k=0;k<5;k++){
            int x=left+k*78;
            int h=y-47-(k%2)*7;
            box(x-3,h,7,y-h,wood);box(x-4,h,9,4,base);
            if(k)for(int j=0;j<78;j++){
                int v=(last-h)*(78-j)/78+h+int(std::sin(3.14159f*j/78)*14);
                box(x-78+j,v,1,2,beam);r.pixel(x-78+j,v+2,trim);
            }
            last=h;
        }
    }
    void hubClock(){
        int a=X(150),y=Y(32)-136;
        if(!seen(a,160))return;
        int b=y-56;
        brace(a-110,b-71,a-110,y+141,7);brace(a+110,b-71,a+110,y+141,7);
        for(int d:{-1,1}){
            brace(a+110*d,b+60,a+153*d,b-12,5);
            int x=a+108*d;
            for(int k=0;k<17;k++)box(x-4,b+7*k,7,3,wood);
            box(x-14,b+104,29,47,base);
            for(int k=0;k<8;k++)box(x-12,b+106+5*k,25,4,k==2?trim:wall);
        }
        r.circle(a,b,92,base);r.circle(a,b,88,trim);r.circle(a,b,87,beam);r.circle(a,b,82,wall);
        for(int j=0;j<24;j++){
            float t0=j*.261799f;
            int u=int(std::cos(t0)*70),v=int(std::sin(t0)*70);
            ln(a,b,a+u,b+v,base);
            r.circle(a+u,b+v,9,base);
            r.circle(a+u,b+v,7,j%3?trim:fire);
            r.circle(a+u,b+v,5,j%3?wall:floor);
            gem(a+u,b+v,2,g.spirit?mist:j%3?trim:Gold);
        }
        pulley(a,b,58,done(west::Cleared)?0:t*.04f,trim);
        r.circle(a,b,32,base);r.circle(a,b,29,floor);r.circle(a,b,27,beam);
        for(int d:{-1,1})for(int k=0;k<4;k++)ln(a+d*19,b+11+k,a+d*8,b-13+k,trim);
        ln(a,b-20,a,b+12,mist);gem(a,b-3,7,trim);gem(a,b-3,4,fire);
        for(int k=0;k<3;k++)ln(a-19,b+13+k,a+19,b+13+k,trim);
        r.glow(a,b,79,fire,g.spirit?.17f:.095f);
    }
