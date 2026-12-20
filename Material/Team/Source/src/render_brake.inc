    // A service niche is set into the tower behind the near pair of
    // balconies. Its rail has no walkable lip. Sui is always in Matter.
    void serviceNiche(){
        if(!city::brake::fitted(g))return;
        C red=0xff4e40,go=0x74f6cc,amber=0xffc454;
        const auto& job=g.route.brake;
        bool held=false;
        for(auto& e:g.enemies)if(e.kind==24&&!e.dead)held=city::brake::safe(g,e);
        int teeth=g.save.bell.teeth;
        bool locked=teeth==3||city::achieved(g,city::siteCount-1,0);
        float step=locked?3.f:teeth+job.travel/city::brake::stroke;
        bool pulling=held&&!locked;
        C lit=locked?go:pulling?amber:red;
        // Two lit aiming posts mark the edge of the space the handwheel
        // needs. Both posts remain visible from a moving platform.
        for(int d:{-1,1}){
            int a=d*int(city::brake::clearance);
            bend(a,42,d*29,81,13,locked?go:trim);
            bar(a,1,a,37,1);
            bar(a,18,a+d*9,27,1);
            ln(a,54,a-6,43,bright);ln(a-6,43,a,32,trim);
            ln(a,54,a+6,43,bright);ln(a+6,43,a,32,trim);
            gem(a,43,6,night);
            ball(a,43,3,lit);pt(a,44,0xffffdd);glow(a,43,19,lit,.48f);
            for(int i=0;i<3;i++)ln(a+5*d+3*i,43+i,a+7*d+3*i,43,lit);
        }
        // Faceted glass, viewed from outside the engine casing.
        box(-48,71,92,42,night);box(-45,75,86,38,under);
        for(int j=0;j<7;j++)ln(-42+13*j,76,-42+13*j,111,iron);
        bar(-49,73,-49,113,2);bar(44,73,44,113,2);
        bar(-51,112,46,112,2);bar(-52,72,47,72,3);
        int wheelX=0,wheelZ=92;
        float turn=-step*circle/3;
        ball(wheelX,wheelZ,17,night);
        drum(wheelX,wheelZ,14,9,turn);
        int palmX=int(10*std::cos(turn)),palmZ=92+int(10*std::sin(turn));
        if(!shade){
            box(-45,76,27,32,night);
            int u=locked?-31:pulling||free?-26:-36;
            int z=77+(locked?1:pulling?int(2*std::sin(turn)):0);
            auto p=[&](int a,int q,int w,int l,C c){box(a+u,q+z,w,l,c);};
            // Teal coat, plait, lamp and insulating gloves match the
            // service-line portrait. The head follows the crank handle.
            p(-4,0,4,9,0x1b202c);p(2,0,4,8,0x1b202c);
            p(-4,0,6,2,0x785142);p(2,0,6,2,0x9a6141);
            int lean=pulling?2:0;
            rail(u,7,u+lean,16,5,0x165252,0x31877f);
            p(-5,9,12,2,0x875138);p(4,9,2,2,0xc59554);
            p(-4+lean,15,10,3,0xba6a45);p(-5+lean,16,8,2,0xffbb70);
            ball(u+lean,22,6,0x45243a);
            for(int i=0;i<4;i++){
                ball(u+lean-6-(i%2),20-i*3,2,0x693641);
                pt(u+lean-6,21-i*3,0xb65b3f);
            }
            p(lean,18,6,6,0xda855c);p(lean+2,19,4,5,0xf9bd82);
            p(lean+4,21,2,2,night);
            p(lean-5,24,11,3,0x215765);p(lean-5,24,12,1,0x94c6a0);
            ball(u+lean+5,z+25,3,0xb77a39);ball(u+lean+5,z+25,2,0xffecad);
            glow(u+lean+5,z+25,13,amber,.24f);
            int reach=pulling?std::min(palmX,-8):u+9,height=pulling?palmZ:z+(locked?22:11);
            int elbow=(u+reach)/2;
            rail(u+lean+3,z+15,elbow,z+11,2,0x235d5b,0x58b49e);
            rail(elbow,z+11,reach,height,1,0x996039,0xffc978);
            ball(reach,height,2,0xf8bc6f);
        }else{
            for(int i=0;i<5;i++){
                int z=81+int(std::fmod(t*11+2*i,23.f));
                pt(-33+i*4,z,sky);
            }
        }
        for(int j=0;j<3;j++){
            int a=j*8+20,v=j<int(step)?87:94;
            int dip=j==int(step)?int(7*(step-j)):0;
            v-=dip;
            box(a-3,82,7,27,night);
            box(a-2,v-3,5,14,iron);
            box(a-2,v-3,5,2,bright);
            box(a-3,v+5,7,3,j<int(step)?go:j==int(step)?amber:grey);
            if(j<int(step))glow(a,v+6,11,go,.3f);
        }
        for(int d:{-1,1})for(int j=0;j<2;j++)pin(d*42,72+j*40,2);
        if(!shade&&!pulling&&!locked&&!free){
            for(int i=0;i<4;i++)box(-19+i*3,77,2,31,trim);
        }
        glow(0,86,43,lit,.09f+job.flash*.17f);
    }
