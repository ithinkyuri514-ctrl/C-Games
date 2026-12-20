struct Carving:Scrawl {
    static constexpr C outline=0x351527,burn=0x7b313a,rust=0xb95543,
        flesh=0xd47951,cream=0xffbe78,butter=0xffefad,steel=0x416479,blue=0x20354f;
    void token(bool worn=false,bool soul=false)const{
        C glint=soul?0xb6fff0:butter,rich=soul?0x62d8c1:0xf6ad4a;
        C shade=soul?0x27546c:0x9f4939;
        gleam(0,0,24,rich,.25f);
        pen(outline,{{6,2},{15,-2},{20,-9},{19,-13},{15,-14},{13,-12}},5);
        pen(shade,{{6,2},{15,-2},{20,-9},{19,-13},{15,-14},{13,-12}},3);
        pen(rich,{{7,0},{15,-3},{20,-10},{18,-14},{15,-14},{13,-12}});
        fill(shade,{{-16,0},{-9,-5},{-2,-8},{5,-7},{2,-4},{10,0},{15,0},{14,9},{10,5},{7,4},{-2,9},{-4,7},{-10,5}});
        fill(rich,{{-16,0},{-10,-5},{-3,-6},{6,-2},{10,0},{13,2},{8,2},{0,5},{-9,4}});
        pen(glint,{{-16,0},{-10,-5},{-5,-6},{1,-5},{6,-3}},2);
        pen(shade,{{-7,-4},{-5,-1},{-6,3}});
        for(int i=0;i<3;i++)for(int j=0;j<2;j++){
            int a=-3+3*i+j;
            pen(j==0?glint:shade,{{a,-4+j*4+i/2},{a+1,-3+j*3+i/2},{a,-2+j*3+i/2}});
        }
        b(-11,-2,3,3,outline);
        if(!worn){b(-11,-2,2,2,glint);p(-11,-2,0xffffff);}
        if(!soul)p(1,4,cream);
    }
    // His right hand is upturned across a workbench, thumb behind the palm.
    void open(int bend,bool older,bool light)const{
        C base=light?0xe48656:0xb7654d,hi=light?0xffc57c:0xe3905e;
        C pale=light?0xffe19c:0xffb277;
        // Thumb joint opens at the root, not across the knuckles.
        fill(outline,{{84,54},{107,48},{126,34},{145,30},{163,21},{169,21},{174,25},{171,32},{153,49},{139,62},{118,72},{89,67}});
        fill(rust,{{90,55},{115,47},{130,35},{146,31},{163,23},{169,23},{171,26},{168,31},{138,57},{115,70}});
        fill(base,{{97,53},{124,39},{145,32},{162,24},{170,24},{166,31},{149,42},{130,54}});
        pen(pale,{{108,49},{129,35},{146,32},{163,23},{169,23}},2);
        pen(hi,{{138,35},{142,38},{144,41}});
        pen(burn,{{139,39},{143,41},{144,44}});
        // Four different lengths. The tips fold half a beat after the wrist.
        for(int k=0;k<4;k++){
            int a=166-k*2,v=42+k*13,len=64-(k==0?6:k==2?8:k==3?26:0);
            int u=a+len-bend*(1+k/2),e=v-(k==0?15:k==1?9:k==2?4:2)-bend*(k+1)/2;
            int joint=a+len/2,mid=(v+e)/2+(k?2:-2);
            pen(outline,{{a,v},{joint,mid},{u,e}},15);
            oval(u,e,9,7,outline);
            pen(burn,{{a,v},{joint,mid},{u,e}},13);
            oval(u,e,8,6,burn);
            pen(base,{{a,v-2},{joint,mid-1},{u,e-1}},10);
            oval(u,e-1,7,5,base);
            pen(hi,{{a,v-5},{joint,mid-5},{u,e-5}},3);
            pen(pale,{{joint+3,mid-6},{u,e-6},{u+5,e-5},{u+7,e-2}});
            pen(rust,{{joint,mid-1},{joint+2,mid+2},{joint+1,mid+4}},2);seg(joint-2,mid,joint-2,mid+2,hi);
            pen(hi,{{u-9,e-4},{u-7,e-2},{u-8,e+1}});
        }
        fill(outline,{{-7,86},{61,56},{105,47},{142,43},{171,34},{177,53},{170,80},{155,96},{134,105},{95,104},{68,110},{41,130},{-7,130}});
        fill(burn,{{0,86},{65,55},{114,48},{177,36},{180,58},{164,84},{155,94},{127,103},{93,102},{71,106},{33,126},{0,126}});
        fill(base,{{16,83},{55,65},{119,44},{154,41},{170,34},{175,42},{167,54},{179,63},{166,66},{170,79},{156,88},{127,99},{96,99},{66,105},{31,115}});
        fill(hi,{{48,69},{95,52},{135,41},{170,35},{158,45},{139,47},{98,61},{84,68}});
        fill(hi,{{106,74},{118,71},{123,73},{115,87},{97,93},{79,94},{95,89}});
        fill(0xb45948,{{131,79},{145,83},{166,69},{161,82},{141,93},{118,98}});
        pen(cream,{{105,56},{117,60},{126,72},{122,78}});
        pen(rust,{{108,56},{120,60},{129,71},{127,81}},2);
        pen(burn,{{160,44},{158,47},{161,51}});
        pen(rust,{{138,57},{151,54},{160,56},{174,53}});
        pen(rust,{{138,67},{153,67},{171,61}});
        pen(rust,{{161,66},{162,68},{161,72}});
        pen(hi,{{138,76},{153,74},{163,70}});
        pen(burn,{{130,96},{143,92},{153,84}});
        if(older){
            pen(cream,{{88,63},{96,70},{98,82},{108,97}},2);
            pen(rust,{{88,63},{94,69},{97,82},{106,97}});
            for(int j=0;j<7;j++)seg(86+j*2,69+4*j,96+j*2,65+4*j,burn,1);
            for(int i=0;i<30;i++){
                int u=145+int(hash(i,11)%22),v=44+int(hash(11,i)%24);
                p(u,v,i%3?rust:cream);
            }
        }
        // Faded wool sleeve, linen inside, brass loop and uneven stitches.
        fill(0x131326,{{0,77},{51,53},{71,47},{80,52},{79,69},{89,92},{103,107},{96,124},{0,142}});
        fill(0x875042,{{66,52},{76,52},{79,77},{98,107},{86,113},{65,94}});
        pen(butter,{{71,51},{75,54},{77,73},{82,86},{94,104}},2);
        fill(0x27354d,{{0,79},{50,58},{65,51},{73,82},{95,116},{0,144}});
        fill(steel,{{0,81},{43,60},{62,54},{59,61},{61,67},{32,70}});
        fill(0x151e35,{{0,112},{31,85},{55,72},{37,88},{26,105},{59,92},{35,117}});
        pen(0x162237,{{49,59},{53,86},{76,121}},4);
        pen(0x527084,{{46,59},{49,84},{71,117}},2);
        for(int i=0;i<8;i++)seg(54+i+i*i/6,58+i*6,58+i+i*i/6,58+i*6,0xe2994c);
        oval(40,75,6,6,burn);oval(40,74,5,5,0xc27c41);oval(40,74,3,3,outline);
        seg(36,71,39,69,butter);
    }
    // The second wrist pivots at the knuckle and follows the drawn path.
    void tracing(int dx,int dy,bool floured)const{
        Scrawl a{r,tx(dx),ty(dy),z,d};
        C skin=floured?0xe59768:0xf39a60,hi=floured?0xffddb2:cream;
        a.fill(outline,{{-5,-7},{0,-18},{26,-44},{45,-52},{62,-55},{89,-94},{155,-75},{99,-19},{74,-15},{56,-9},{39,-16},{33,-26},{13,-14},{7,-2},{3,2},{-3,1}});
        a.fill(burn,{{-4,-7},{3,-18},{28,-42},{62,-54},{90,-92},{145,-74},{97,-20},{71,-17},{54,-10},{36,-18},{33,-29},{11,-13},{5,-2},{-1,0}});
        a.fill(skin,{{-4,-7},{0,-16},{28,-42},{60,-53},{86,-87},{112,-49},{86,-29},{68,-25},{54,-14},{39,-20},{34,-31},{23,-24},{8,-14},{3,-3},{-3,-2}});
        a.fill(hi,{{-3,-9},{3,-18},{29,-41},{52,-48},{37,-38},{34,-32},{27,-32},{7,-16}});
        a.pen(butter,{{0,-15},{3,-20},{28,-42},{55,-51}},2);
        a.pen(rust,{{13,-23},{17,-24},{19,-22}});
        a.pen(rust,{{30,-36},{36,-35},{37,-32}});
        for(int j=2;j>=0;j--){
            int u=40+j*12,v=-29+3*j;
            a.pen(outline,{{u-3,v+5},{u+1,v+15},{u+9,v+18},{u+9,v+7}},12);
            a.pen(rust,{{u-3,v+3},{u+1,v+15},{u+9,v+17},{u+9,v+6}},10);
            a.pen(skin,{{u-4,v},{u-1,v+11},{u+6,v+15}},8);
            a.seg(u-3,v+8,u,v+12,hi,2);
        }
        a.fill(0xffd3a1,{{1,-14},{6,-12},{4,-5},{0,-4},{-2,-6}});
        a.seg(0,-13,4,-12,butter);a.p(-3,-3,butter);
        if(floured){
            for(int i=0;i<80;i++){
                int f=int(hash(i,9)%55)+2;
                a.b(f,-std::min(37,f)-8+int(hash(9,i)%11),2,2,butter);
            }
        }
        a.fill(0x171426,{{50,-63},{97,-116},{206,-96},{206,-25},{104,-11},{76,-20}});
        a.fill(floured?0x996b5a:blue,{{62,-68},{103,-99},{196,-86},{201,-31},{109,-14},{84,-23}});
        a.pen(floured?hi:steel,{{73,-67},{83,-45},{98,-24},{117,-19}},6);
        a.pen(floured?0xc4a699:burn,{{55,-58},{69,-34},{80,-21},{93,-18}},8);
        a.pen(hi,{{54,-61},{70,-36},{81,-24},{90,-21}},2);
        for(int j=0;j<5;j++)a.b(60+4*j,-57+6*j,3,2,butter);
    }
    void apricotName(float t)const{
        open(2,true,true);
        // Seven strokes in the order she would write them on his palm.
        // Tremor in the first horizontal, then her hand grows steadier.
        struct Trace {P a,b;float time;bool start;};
        constexpr Trace name[]={
            {{146,51},{177,51},1.46f,true},{{162,45},{162,61},.42f,true},
            {{160,52},{146,62},.58f,true},{{163,52},{177,62},.55f,true},
            {{153,63},{153,71},.31f,true},{{153,63},{170,63},.35f,true},
            {{170,63},{170,71},.32f,false},{{153,71},{170,71},.65f,true}
        };
        float left=std::max(0.f,t-.3f);
        int a=146,e=51;
        for(int i=0;i<int(std::size(name));i++){
            auto& n=name[i];
            if(n.start&&i){
                float jump=std::clamp(left/.106f,0.f,1.f);
                a+=int((n.a.u-a)*jump);e+=int((n.a.v-e)*jump);
                left-=.106f;if(left<0){e-=2;break;}
            }
            float f0=std::clamp(left/n.time,0.f,1.f);
            a=n.a.u+int((n.b.u-n.a.u)*f0);e=n.a.v+int((n.b.v-n.a.v)*f0);
            if(i==0){
                for(int j=n.a.u;j<=a;j++){
                    int y1=e+int(1.58f*std::sin((j-146)*.64f));
                    b(j,y1-1,1,3,0xb45e43);p(j,y1,0xc3ffdf);
                }
                e+=int(1.58f*std::sin((a-146)*.64f));
            }else{
                seg(n.a.u,n.a.v,a,e,0xa35442,3);
                seg(n.a.u,n.a.v,a,e,0xc3ffdf);
            }
            left-=n.time;if(left<0)break;
        }
        int lift=int(36.f*std::clamp((t-5.6f)*1.74f,0.f,1.f));
        gleam(a,e,13,0x6fead9,.37f);tracing(a+lift,e-lift/2,false);star(a,e,2,butter);
    }
    void touch(float progress,bool older,bool flour,bool draw=true)const{
        open(int(4*std::sin(progress*2.8f)),older,true);
        static constexpr P path[]={{137,60},{144,54},{155,52},{167,55},{175,61},{184,60},{189,56},{191,49},{187,45},{182,47},{184,50},{188,48},{186,55},{177,60},{169,62},{156,69},{144,66},{137,60}};
        float u=std::clamp(progress,0.f,.9998f)*(std::size(path)-1);
        int j=int(u);
        auto a=path[j],b=path[j+1];
        int x1=a.u+int((b.u-a.u)*(u-j)),y1=a.v+int((b.v-a.v)*(u-j));
        if(draw){
            for(int k=0;k<=j;k++){
                auto m=path[k],n=k==j?P{x1,y1}:path[k+1];
                seg(m.u,m.v,n.u,n.v,0xae4c3e,3);
                seg(m.u,m.v,n.u,n.v,older?0xa6ffe3:butter);
            }
            if(u>1.6f)oval(146,59,2,2,butter);
        }
        gleam(x1,y1,13,older?0x7effe5:butter,.4f);
        tracing(x1,y1,flour);
        star(x1,y1,2,butter);
    }
};
