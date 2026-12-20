    // Small tableaux for the seven glass negatives. Draw with deterministic
    // pigments and no clock, so the moving world never creates false clues.
    void tableau(int id,bool pale){
        C black=0x151623,ash=0x483343;
        C iron=pale?0x578193:0x826274,bronze=pale?0xc09a86:0xb37348;
        C light=pale?0xb5ffed:0xffcb7f,ember=pale?0x65c5eb:0xfe713b;
        auto board=[&](int x,int y,int w,int h,C c){
            box(x,y,w,h,black);box(x+1,y+1,w-2,h-2,c);box(x+1,y+1,w-2,1,mix(c,Gold,.4f));
            box(x+2,y+h-2,w-4,1,mix(c,Ink,.6f));
        };
        auto flame=[&](int x,int y,int h){
            for(int i=0;i<h;i++){
                int a=x+int(std::sin(x+i*.38f)*i/5);
                int d=(h-i)/3;box(a-d,y-i,2*d+1,1,ember);
                if(i<h*.6f)box(a-d/2,y-i,d+1,1,light);
            }
            r.glow(x,y-h/2,h+6,ember,.36f);
        };
        auto chain=[&](int x,int y,int n){
            for(int i=0;i<n;i++){
                int v=y+i*6;arch(x,v,3,5,black);arch(x,v,2,4,iron);
                box(x-1,v-3,3,6,ash);ln(x,v+1,x,v+5,Gold);
            }
        };
        auto kettle=[&](int x,int y,int size){
            arch(x,y,size,size*4/5,black);arch(x,y,size-2,size*4/5-2,ash);
            for(int i=-1;i<=1;i++)arch(x+i,y+3,size-6,size/2,iron);
            arch(x+2,y+2,size-6,size/2,ash);
            board(x-size,y-size/2-3,size*2,5,bronze);
            arch(x,y-size/2-4,size-2,4,black);
            arch(x,y-size/2-4,size-5,2,ember);
            for(int d:{1,-1}){
                arch(x+d*size,y-2,5,5,black);arch(x+d*size,y-2,3,3,bronze);
                for(int i=0;i<23;i++){
                    int j=x+d*8+int(3*std::sin(i*.3f));
                    if(i%8<6)r.pixel(j,y-size/2-8-i,light);
                }
            }
        };
        auto vessel=[&](int x,int y,C c,int h){
            arch(x,y-5,8,6,black);arch(x,y-6,7,6,c);
            box(x-3,y-h,7,h-8,c);board(x-5,y-h-1,11,4,bronze);
            box(x-4,y-8,9,5,0xd8b589);gem(x,y-6,1,0x783042);r.pixel(x-5,y-9,White);
        };
        auto vine=[&](int x,int y,int length,int seed){
            for(int j=0;j<length;j++){
                int a=x+int(5*std::sin(j*.19f+seed));
                r.pixel(a,y+j,0x53684d);
                if(j%6)continue;
                int d=(j/6)%2?1:-1;
                arch(a+d*4,y+j,5,2,pale?0x439882:0x638447);
                ln(a,y+j,a+d*8,y+j-2,0xa6ad65);
                if(hash(j,seed)%3==1){
                    gem(a,y+j+3,3,0xfa8199);gem(a,y+j+3,1,light);
                }
            }
        };
        auto fan=[&](int x,int y,int z,C c){
            r.circle(x,y,z+2,Ink);r.circle(x,y,z+1,bronze);r.circle(x,y,z,black);
            for(int k=0;k<12;k++){
                float q=k*.523599f;
                int dx=int(std::cos(q)*z*.65f),dy=int(std::sin(q)*z*.65f);
                r.circle(x+dx,y+dy,z/6,k%2?c:iron);
                ln(x,y,x+int((z-1)*std::cos(q+.26f)),y+int((z-1)*std::sin(q+.26f)),bronze);
                gem(x+dx,y+dy,2,light);
            }
            r.circle(x,y,z/3,ash);sigil(r,x,y,id,Gold,z/4);
        };
        auto bricks=[&](int x,int y,int w,int h,C c){
            box(x,y,w,h,black);
            for(int j=0;j<h/9;j++)for(int i=0;i<=w/18;i++){
                int a=x+i*18-9*(j%2);
                int u=std::max(x,a),n=std::min(x+w,a+17)-u;
                if(n<2)continue;
                box(u,y+j*9,n,8,mix(c,Ink,float(hash(i,j)%38)*.01f));
                box(u,y+j*9,n,1,mix(c,bronze,.27f));
                r.pixel(u+1,y+j*9+1,iron);
            }
        };
        if(id==0){
            // Public kitchen, a real oven in the wall and a fire below it.
            bricks(257,92,126,144,ash);
            arch(320,160,42,39,black);box(278,160,84,69,black);
            for(int k=-6;k<=6;k++){
                float q=k*.245f;
                int a=320+int(45*std::sin(q)),v=160-int(43*std::cos(q));
                board(a-5,v-5,10,10,iron);
            }
            board(246,103,149,9,0x774437);
            for(int j=0;j<3;j++)board(284+j*3,214-j*5,66-j*4,10,0x53332c);
            for(int j=-4;j<=4;j++)flame(320+j*8,215,14+int(hash(j,88)%22));
            chain(302,118,5);chain(338,118,5);
            kettle(320,171,26);r.glow(320,208,49,ember,.34f);
            // Braids of garlic and strings of smoked sausages.
            for(int x:{118,139,507,528}){
                ln(x,89,x,146,bronze);
                for(int j=0;j<4;j++){
                    int a=x+(j%2?3:-2),v=110+j*11;
                    arch(a,v,6,7,black);arch(a,v,5,6,x<200?0x983238:0xccb795);
                    ln(a-3,v-3,a-3,v,light);
                }
            }
            kettle(174,174,15);vessel(214,188,0x728848,30);vessel(404,187,0x9a533a,28);
            for(int x:{174,461})for(int j=0;j<4;j++){
                arch(x,229-j*6,20,6,0x9d8179);arch(x,227-j*6,19,5,0xc6af8a);
                arch(x,224-j*6,17,3,ash);
            }
        }else if(id==1){
            // Cubbies, mailbags and the counterweight of a pneumatic lift.
            for(int k=0;k<3;k++)for(int j=0;j<5;j++)for(int i=0;i<4;i++){
                int a=153+k*144+29*i,v=116+j*14;
                if(std::abs(a-464)<32&&v<137)continue;
                board(a,v,29,14,0x6b4140);box(a+3,v+3,23,9,0x251727);
                if(hash(j+k,i)%3==0)continue;
                box(a+4,v+4,19,8,0xcfaa79);ln(a+4,v+4,a+15,v+8,0x936054);
                ln(a+15,v+8,a+22,v+4,0x936054);gem(a+14,v+8,2,0x8f3031);
            }
            for(int i=0;i<5;i++){
                int a=121+i*14,v=210+i%3*5;
                arch(a,v,11,18,black);arch(a,v,9,16,0x986549);
                box(a-6,v-10,13,2,Gold);gem(a,v+3,4,0xa03a34);
            }
            for(int a:{393,460,532}){
                int h=int(hash(a,id)%12);
                board(a-28,204-h,55,30+h,0x885239);box(a-5,206-h,7,26+h,0xbf8b55);
                box(a-26,211-h,51,4,0xe3b97d);gem(a,213-h,5,0x993643);
                box(a+4,218-h,15,10,0xc8b88f);box(a+6,221-h,9,2,ash);
            }
            cog(325,125,24,bronze);chain(300,97,14);chain(350,98,13);
            board(277,169,81,6,bronze);board(294,141,43,29,0x59333a);
            box(311,143,5,24,Gold);box(296,153,39,4,Gold);
        }else if(id==2){
            // A line of submerged portholes. The fish face the broken bridge.
            for(int x:{175,320,464}){
                arch(x,143,53,47,black);arch(x,143,50,44,bronze);
                arch(x,143,46,40,0x12384a);arch(x,145,42,34,pale?0x206879:0x1a4a63);
                for(int j=0;j<14;j++){
                    float q=j*.4488f;
                    gem(x+int(48*std::cos(q)),143+int(42*std::sin(q)),1,Gold);
                    int a=x+int(hash(j,x)%61)-30,v=127+int(hash(x,j)%33);
                    if(j%3){r.pixel(a,v,0x99dcd6);r.pixel(a+1,v,0x87c1bd);}
                    else if(x!=320||v<143){
                        arch(a,v,6,2,0x78bdb6);
                        ln(a+5,v,a+9,v-4,0x80c5bd);ln(a+5,v,a+9,v+3,0x80c5bd);r.pixel(a-3,v,White);
                    }
                }
            }
            for(int a:{104,245,392,535}){
                board(a-7,136,15,85,0x395060);
                for(int j:{141,178,210})board(a-10,j,21,5,bronze);
                cog(a,167,16,Gold);cog(a,167,13,bronze);
            }
            board(77,226,486,9,0x43596b);
            for(int i=0;i<500;i++)for(int j=0;j<3;j++){
                int y=218+8*j+int(5*std::sin(i*.071f+j));
                if(i%12>2)r.pixel(71+i,y,0x86d6d9);
            }
            for(int a:{164,189,340})vessel(a,227,0x3b989b,28);
        }else if(id==3){
            // Organ pipes and a rose window, with seven keys left pressed.
            for(int j=0;j<2;j++)for(int k=0;k<14;k++){
                int x=73+10*k+j*292,v=105+int(45*std::sin(k*.22f));
                board(x,v,9,192-v,iron);box(x+2,v+2,1,185-v,Gold);
                board(x-1,v-3,11,5,bronze);box(x+1,v+8,7,3,black);
            }
            fan(248,141,40,0xa45172);fan(458,130,31,0x9b487b);
            board(215,193,283,43,0x5c3932);
            for(int k=0;k<34;k++){
                int a=222+8*k;
                box(a,203,7,k%5?25:19,k%5?0xe1c79c:0x8d715b);
                if(k%7!=3&&k%7!=6)box(a+5,203,5,14,Ink);
            }
            for(int a:{88,114,351,368,479}){
                int h=int(hash(a,22)%17)+17;box(a-3,189-h,7,h,0xf1d2a6);flame(a,189-h,11);
            }
        }else if(id==4){
            bricks(70,138,498,54,0x4a3742);
            for(int a:{138,274,496}){
                arch(a,156,42,38,black);box(a-42,157,85,33,black);
                for(int j=0;j<9;j++)flame(a-32+8*j,187,15+int(hash(j,a)%32));
                for(int j=0;j<8;j++)board(a-37+j*10,143,5,49,ash);
                board(a-45,135,90,10,iron);r.glow(a,172,43,ember,.31f);
            }
            for(int j=0;j<6;j++)chain(227+39*j,91,6-j%3);
            for(int a:{258,336,472}){cog(a,116,23,iron);cog(a,116,18,Gold);}
            for(int x:{138,297}){
                board(x-36,197,76,10,iron);
                for(int i=0;i<27;i++){
                    int u=19+std::abs(12-i);box(x-u,207+i,u*2,1,ash);
                    r.pixel(x-u,207+i,bronze);r.pixel(x-u+1,207+i,iron);
                }
                for(int i=0;i<31;i++)box(x-67+i,197,i+1,2+i/3,iron);
            }
        }else if(id==5){
            // The inspector's scales and a throne made of shuttered mirrors.
            for(int a:{99,331,538}){
                int first=a==538?131:96;
                for(int j=-21;j<=21;j++){
                    int h=193-first-std::abs(j);
                    box(a+j,first,1,h,mix(0x763159,0x391931,.5f+.35f*std::sin(j*.5f)));
                    r.pixel(a+j,first+h,Gold);
                }
                sigil(r,a,first+22,5,Gold,12);
            }
            fan(180,133,31,0xc781a5);fan(405,119,26,0x9c4860);
            board(327,128,7,98,bronze);
            board(241,122,179,5,bronze);
            for(int d:{-1,1}){
                int a=330+d*79,v=179+d*7;
                for(int m:{-1,1})ln(a,127,a+21*m,v,Gold);
                arch(a,v,23,6,bronze);arch(a,v-2,21,4,0x49313c);
            }
            for(int i=0;i<26;i++){
                int a=382+int(hash(i,5)%162),v=208+int(hash(i,7)%25);
                arch(a,v,7,4,0xa35623);arch(a,v-2,6,3,Gold);r.pixel(a,v-2,White);
            }
            board(286,225,86,10,bronze);board(302,216,54,10,iron);
        }else{
            for(int k=0;k<31;k++)vine(84+15*k,89,22+int(hash(k,id)%38),k);
            for(int a:{111,237,315,454,534}){
                int v=182;
                for(int i=0;i<18;i++){
                    int n=a+int(hash(a,i)%44)-22,y=v-int(hash(i,a)%49);
                    ln(a,v,n,y,0x688444);
                    arch(n,y,6,4,i%3?0x668e56:0x556442);
                    if(i%3==1){gem(n,y-4,4,i%2?0xe38fa9:0xffc469);gem(n,y-5,1,White);}
                }
                board(a-17,v-7,35,16,0x80423c);board(a-22,v-10,45,6,bronze);
                for(int j=-1;j<=1;j++)vine(a+j*13,190,22+int(hash(a,j)%23),j);
            }
        }
    }
