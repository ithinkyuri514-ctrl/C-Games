        switch(page){
        case 0:{ // A boarding-house, three returned keys or a public bell.
            home(244,52,34,lit);home(458,47,33,first);home(531,44,25,lit);
            post(307,94,76);post(377,94,76);crossbar(300,92,86);
            for(int i=0;i<27;i++){
                int half=8+i/5+(i>23?5:0);
                box(342-half,101+i,2*half+1,1,i%10==5?gold:trim);
                box(338-i/6,101+i,2,1,gold);
            }
            disk(342+(second?shift*2:0),130,4,gold);
            ln(342,101,342,95,gold);crossbar(200,156,87);
            if(first)for(int n=0;n<3;n++){
                int a=218+24*n;ln(a,144,a,156,gold);r.circle(a,144,3,glow);disk(a,144,1,night);
                box(a,152,4,2,glow);spray(a+6,156,17,0x84c787);
            }
            if(second)for(int k=0;k<3;k++){
                int rad=23+((int(t*16)+k*11)%33);
                for(int j=-9;j<9;j++)for(int d:{-1,1})
                    r.pixel(342+d*(rad-j*j/22),119+j,glow);
            }
            if(past)banner(241,128,9,34,0x8a3640);
            break;}
        case 1:case 11:{ // Counterweights descend with the water, not through it.
            bool dry=second||(page==11&&lit);
            for(int n=0;n<3;n++){
                int a=239+n*117;post(a,85,88);crossbar(a-12,102,113);
                for(int i=0;i<4;i++)post(a+14+i*19,dry?105:122,dry?29:47);
                crossbar(a+9,dry?129:157,70);
                ln(a+44,88,a+44,dry?129:157,gold);
            }
            wheel(510,118,32,dry?t*.21f:0);
            flood(dry?158:past?133:145);
            if(page==11){
                crossbar(280,129,112);post(288,130,40);post(385,130,40);
                for(int i=0;i<(first?2:1);i++){
                    int a=first?317+39*i:337;
                    if(second){banner(a,116,14,46,trim);light(a,130,4,Teal);}
                    else{disk(a,114,9,gold);disk(a,114,6,night);box(a-2,119,4,32,gold);box(a,143,10,4,gold);}
                }
                if(lit)lamp(276,86,25);
            }else if(second){
                crossbar(275,146,91);
                for(int a:{292,349})wheel(a,155,11,t*.62f);
                for(int a:{292,318,344}){box(a-9,126,18,20,timber);box(a-9,128,18,2,gold);box(a-9,142,18,2,trim);}
            }else if(first){
                for(int i=0;i<4;i++){
                    int a=251+55*i+int(12*std::sin(t+i)),v=156+int(4*std::cos(t*2+i));
                    box(a,v,11,3,glow);box(a+2,v-1,8,5,gold);ln(a,v,a-4,v-4,glow);ln(a,v,a-4,v+4,glow);
                }
            }
            break;}
        case 2:{ // Branches move to families or congregate at the clinic.
            home(246,48,31,lit);home(461,58,41,lit);
            if(second){box(453,132,17,5,glow);box(459,126,5,17,glow);lamp(426,122,24);}
            for(int k=0;k<7;k++){
                int x=first?191+k*57:300+k*16;
                int h=29+int(hash(k,46)%32);
                post(x,166-h,h);
                for(int d:{-1,1}){
                    ln(x,164-h/2,x+13*d,154-h,trim);
                    disk(x+11*d,154-h,lit?10:5,lit?0x41795e:rock);
                    disk(x+13*d,152-h,lit?7:4,lit?0x73a86d:trim);
                    if(lit)gem(x+12*d,150-h,2,glow);
                }
                if(past)box(x+3,145,4,17,0xbd4743);
                spray(x+4,166,h/3,0x8fc781);
            }
            break;}
        case 3:{ // Foundry type, or the community press.
            home(482,46,46,lit);
            for(int i=0;i<3;i++){
                int y=162-i*23;
                crossbar(194,y,112);
                for(int k=0;k<8;k++){
                    int x=200+k*13,h=8+int(hash(i,k)%12);
                    box(x,y-h,11,h,timber);
                    if(!first||k%4==0){box(x+1,y-h+1,9,h-2,trim);box(x+3,y-h+4,4,1,glow);}
                }
            }
            post(324,89,76);post(403,89,76);crossbar(314,87,100);
            if(first){
                for(int i=0;i<5;i++){
                    int x=334+14*i,y=136+int(std::sin(t+i)*6);
                    ln(x,88,x,y,trim);disk(x,y,6,gold);disk(x,y,2,night);
                }
            }else{
                post(363,81,43+shift);wheel(361,89,14,t*.39f);crossbar(330,123+shift,67);
                crossbar(319,145,93);box(336,140,52,5,glow);
                banner(474,125,19,41,second?gold:0x783140);
                if(second)for(int i=0;i<7;i++)disk(463+4*i,146+i%3,1,night);
            }
            break;}
        case 4:{ // The meeting hall, or two rolls hung on the wall.
            for(int n=0;n<5;n++){
                int x=208+n*73,h=n%2?41:65;
                box(x-30,165-h,69,h,rock);
                for(int i=-2;i<=2;i++)box(x-3+12*i,159-h,7,11,trim);
                for(int i=165-h;i<162;i+=8)box(x-30,i,68,1,night);
                if(n%2==0)banner(x,165-h+4,11,46,second?gold:lit?0xcbbe96:0xa33140);
            }
            if(first){
                crossbar(238,140,234);post(251,145,22);post(461,145,22);
                for(int i=0;i<7;i++){box(266+i*31,138,15,2,glow);light(261+i*31,136,2,glow);}
            }else if(second){
                for(int x:{281,427}){
                    box(x-34,116,68,43,0xd7b978);
                    for(int i=0;i<8;i++){
                        box(x-28,121+i*4,23+int(hash(x,i)%31),1,timber);
                        if(i%2==0)gem(x+25,122+i*4,1,0x90323a);
                    }
                }
            }
            break;}
        case 5:{ // Oven or hot water, fed by one surviving pipe.
            home(247,50,38,first);home(473,54,39,second);
            for(int i=0;i<4;i++){int x=312+18*i;post(x,93+i*6,75-i*6);crossbar(x-7,93+i*6,15);}
            wheel(340,135,22,lit?t*.8f:0);
            crossbar(252,99,229);
            if(lit){
                int a=first?253:474;
                ln(a,100,339,100,glow);ln(a,100,a,142,glow);fog(a,117,8);
                r.glow(a,134,32,glow,.46f);
            }
            if(first)for(int i=0;i<4;i++){disk(223+17*i,157,7,gold);box(216+17*i,158,14,3,0xb46d3b);}
            else if(second){box(452,150,42,15,timber);box(452,150,42,4,Teal);fog(476,149,3);}
            break;}
        case 6:{
            for(int x:{223,502}){
                post(x,88,84);crossbar(x-27,88,57);wheel(x,101,11,t*.44f);
            }
            cord(220,88,504,88,past?45:24);
            int n=second?7:1;
            for(int i=0;i<n;i++){
                int u=(second?230+i*43:363)+shift,v=91+int(std::sin(t*1.38f+i)*5);
                ln(u,v,361,165,trim);
                gem(u,v,11,past?trim:glow);gem(u,v,8,second?0xbb474a:timber);ln(u,v-10,u,v+11,gold);
                for(int j=0;j<4;j++)gem(u+(j%2?shift:0),v+13+j*4,2,first?White:gold);
                if(lit)r.glow(u,v,19,glow,.2f);
            }
            wheel(361,151,14,t*.15f);
            break;}
        case 7:{
            for(int j=0;j<3;j++){
                int x=238+109*j;
                post(x-48,101,72);post(x+48,101,72);
                disk(x,123,43,rock);disk(x,123,39,night);
                for(int i=0;i<3;i++){
                    int v=108+i*19;
                    box(x-32,v,64,17,timber);box(x-31,v+1,62,2,trim);
                    if(first){box(x-8,v+6,17,6,gold);box(x-6,v+6,13,4,timber);}
                    if(second){box(x-27,v+6,52,8,0x496b80);box(x-28,v+4,15,7,glow);}
                }
                if(lit)lamp(x-44,86,38);
            }
            break;}
        case 8:{
            home(487,51,33,first);home(234,46,29,second);
            for(int x=182;x<529;x+=15)if(x<313||x>390||past){
                box(x,139,6,30,timber);box(x+1,136,3,30,trim);
            }
            crossbar(182,151,130);crossbar(395,151,140);
            for(int a:{315,391})post(a,117,49);
            if(past){crossbar(316,143,75);banner(351,126,13,31,0x97394b);}
            else{cord(315,117,391,117,11);lamp(351,126,12);}
            for(int i=0;i<26;i++)spray(188+i*14,169,6+int(hash(i,42)%14),0x647545);
            if(!echo){
                for(int i=0;i<3;i++){
                    int u=(past?296:first?389:242)+i*49+(lit?shift*2:0);
                    familiarSprite(r,u,164,0,t,1,first?1:-1);
                }
            }else for(int i=0;i<10;i++){int a=259+21*i;gem(a,153+i%2*5,2,Teal);gem(a+3,150+i%2*5,1,Teal);}
            break;}
        case 9:{
            post(219,94,74);post(508,86,82);cord(219,95,508,88,24);
            flood(146);
            for(int n=0;n<(first?5:1);n++){
                int x=first?255+n*54:355,rad=first?13:37;
                disk(x,116,rad+2,night);disk(x,116,rad,gold);
                disk(x,116,rad-3,echo?0x355979:0x688998);
                ln(x-rad/2,115+rad/2,x+rad/3,116-rad/2,White);
                if(second)banner(x,89,14,56,0x321e3e);
            }
            int a=383+int(28*std::sin(t*.63f));
            for(int i=-48;i<=48;i++)box(a+i,150-i*i/172,1,12-i*i/203,timber);
            if(lit)lamp(a-25,121,14);
            break;}
        case 10:{
            crossbar(223,149,263);post(235,154,17);post(467,154,17);
            post(357,83,66);
            int dip=past?16:0;ln(262,108-dip,452,108+dip,gold);
            for(int d:{-1,1}){
                int x=357+d*94,y=108+d*dip;
                ln(x,y,x+28,y+26,trim);ln(x,y,x-28,y+26,trim);
                box(x-30,y+26,60,4,gold);
                for(int j=0;j<3;j++)box(x-12,y+18-j*4,22,3,(first||d<0)?gold:trim);
                if(second&&d==1){fog(x,y+19,21);r.glow(x,y+20,24,glow,.51f);}
            }
            wheel(357,108,14,t*.32f);
            if(first)for(int j=0;j<6;j++)gem(326+13*j,145,4,glow);
            break;}
        default:{
            int dawn=g.save.endingOutcome,choice=casebook.outcome;
            home(238,51,37,true);home(468,58,38,true);
            if(dawn==1)for(int i=0;i<7;i++)crossbar(182+i%3*6,163-5*i,30);
            if(dawn==2){post(298,94,77);post(415,94,77);crossbar(293,93,127);cord(298,97,415,97,10);}
            if(dawn==3){fog(453,110,32);lamp(476,85,32);}
            if(dawn==4)for(int i=0;i<16;i++)spray(189+22*i,169,8+int(hash(i,13)%17),0x8baf65);
            if(choice==1){
                for(int a:{269,432,523}){lamp(a,102,24);disk(a,140,3,gold);box(a,142,2,9,gold);}
            }else if(choice==2){
                crossbar(293,144,120);for(int i=0;i<6;i++)lamp(304+19*i,110,19);
            }else if(choice==3){
                flood(153);for(int i=-42;i<=42;i++)box(358+i,153-i*i/160,1,11-i*i/166,timber);
                lamp(336,115,16);
            }else{
                int radius=26+shift;disk(357,131,radius+4,night);disk(357,131,radius+2,gold);
                disk(357,131,radius,trim);sigil(r,357,131,7,glow,21);
                for(int i=0;i<3;i++)light(310+i*45,89,2,glow);
            }
            break;}
        }
