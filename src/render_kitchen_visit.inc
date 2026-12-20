    void stool(int u,int v){
        oval(u+7,v+4,41,5,dark);
        for(int s:{-1,1}){
            int a0=u+s*15;
            rail(a0-2,v-22,6,s<0?24:18,clay);
            b(a0-1,v-14,3,1,edge);
        }
        rail(u-19,v-14,35,4,plank);
        rail(u-25,v-27,52,7,wood);
        b(u-22,v-27,40,1,edge);
        for(int j:{-17,17})nail(u+j,v-24);
        rail(u+3,v-3,28,7,0x225163);
        b(u+6,v-1,23,3,0xe5af78);b(u+7,v,21,1,0xc1805d);
        b(u+3,v-4,29,2,0x357281);b(u+6,v-5,6,1,edge);
    }
    void fruit(int u,int v){
        for(int j=-1;j<2;j++){
            int nx=u+j*6,ny=v-6-3*(j==0);
            oval(nx,ny,5,6,line);oval(nx,ny,4,5,clay);
            oval(nx-1,ny-1,3,3,orange);p(nx-2,ny-2,edge);
            seg(nx,ny-5,nx+1,ny-8,dark);
        }
        fill(line,{{u-15,v-6},{u+15,v-6},{u+11,v+2},{u-11,v+2}});
        seg(u-13,v-6,u+13,v-6,trim,3);seg(u-11,v-7,u+12,v-7,edge);
    }
    void supper(bool served=false){
        for(int j:{196,288}){
            rail(j,132,11,38,wood);
            rail(j-2,156,15,9,plank);
            seg(j,158,j+10,158,trim);
            nail(j+5,143);
        }
        rail(196,150,100,4,plank);
        rail(173,126,151,10,wood);
        b(176,126,133,2,edge);rail(188,136,118,5,plank);
        // A deck runner, frayed tassels and stitched fish.
        fill(dusk?0x7e2b3d:0x245362,{{234,125},{280,125},{278,150},{268,154},{235,152}});
        for(int j=0;j<10;j++)b(236+j*4,150,1,3+int(hash(2,j)%5),j%2?trim:edge);
        for(int j:{128,146,149})b(235,j,43,1,gleam);
        pen(edge,{{243,136},{254,131},{262,131},{270,137},{261,143},{255,143},{242,135},{242,141},{249,138}});
        p(264,136,honey);
        if(today){
            if(!dusk)stool(226,172);
            rail(244,120,26,5,red);
            b(246,121,22,2,peach);
            if(dusk){
                if(g.save.bell.home.corner!=2)fruit(248,125);
            }else{
                b(281,111,7,14,dark);b(282,111,5,8,trim);
                b(279,111,11,2,0x8d5854);p(283,112,edge);
                seg(285,111,294,91,edge);
                pen(0xc4ad91,{{290,101},{298,87},{303,84},{302,95},{291,101}},2);
            }
        }else{
            if(!served){cup(217,125,-1,true);cup(274,125,1,true);}
            // Paper parcel under the table.
            fill(clay,{{209,149},{215,144},{225,146},{233,141},{243,151},{242,163},{210,163}});
            b(211,150,31,11,0xb56b49);
            b(225,147,2,14,red);seg(209,151,243,154,edge);
            pen(honey,{{226,148},{220,143},{217,145},{226,148},{234,143},{234,146},{226,148}});
        }
    }
    void chamber(bool now,bool late,bool people){
        palette(now,late);
        boards();door();picture();cabinet();
        for(int i=0;i<4;i++){
            int u=189+22*i;
            seg(u,21,u,35+i,trim);
            for(int j=0;j<6;j++)oval(u-3+j%2*5,33+j*2,3-j/3,3,j%2?0x435346:0x313f3f);
            seg(u-6,32,u+6,32,gleam);
        }
        // Crosslight thrown through the panes, using the actual sill.
        C fall=dusk?0xfe8a44:today?0x4b9ec7:0x893d4a;
        for(int j=0;j<145;j++){
            int nx=319+j;
            int h=37+int(std::abs(j-72)*.13f);
            int len=145-h;
            for(int q=0;q<3;q++){
                int u=nx-q*43;
                int top=h+q*len/3;
                r.blend(tx(u),ty(top),2,len*2/3,fall,.035f);
            }
        }
        for(int j=0;j<44;j++){
            int x0=305+int(std::fmod(t*7+hash(j,16)%153,155.f));
            int y0=41+int(std::fmod(t*5+hash(7,j)%122,122.f));
            p(x0,y0,j%3?trim:edge);
        }
        for(int i=0;i<4;i++){
            int j=i*18+28;
            oval(j,158+i,8,13,plank);oval(j-2,155+i,4,9,trim);oval(j,148,6,3,dark);
            b(j-7,147,13,2,trim);p(j-6,147,gleam);
        }
        if(!people)supper();
        else if(late)evening();
        else yesterday();
        for(int j=0;j<8;j++){
            int nx=420+j*8;
            int high=32+int(hash(j,19)%30);
            seg(nx,177,nx-2,177-high,dark,3);
            for(int h=0;h<3;h++){
                int u=nx+(h%2?3:-3);
                int m=177-high+8*h;
                oval(u,m,4,6,h==0?dark:plank);seg(u-2,m-1,u,m+2,trim);
            }
        }
        b(406,163,73,28,line);rail(406,162,74,8,plank);
        for(int j=0;j<6;j++)r.blend(j*8,34,18,364,line,.33f-.044f*j);
        Scrawl::gleam(372,75,94,fall,.13f);
        if(!today||dusk)Scrawl::gleam(165,135,123,0xbb522d,.12f);
    }
    void inspect(int i,bool now,bool pointer){
        constexpr int xx[]={109,226,393},yy[]={96,152,105};
        int u=xx[i],v=yy[i];
        C pearl=now?0xffd383:0x7ae5d6;
        int w=i==0?16:i==1?37:59,h=i==0?42:24;
        if(!pointer){Scrawl::gleam(u,v,58,pearl,.17f);return;}
        for(int s:{-1,1})for(int q:{-1,1}){
            int nx=u+s*w,ny=v+q*h;
            pen(line,{{nx-6*s,ny},{nx,ny},{nx,ny-5*q}},3);
            pen(pearl,{{nx-6*s,ny},{nx,ny},{nx,ny-5*q}});
        }
        int tip=v-h-10+int(2*std::sin(t*2.f));
        pen(line,{{u-5,tip},{u,tip+3},{u+5,tip}},3);
        pen(pearl,{{u-5,tip},{u,tip+3},{u+5,tip}});
        Scrawl::gleam(u,v,55,pearl,.13f);
    }
    void draw(harbor::Lens lens){
        using L=harbor::Lens;
        auto& s=g.investigation;
        if(lens==L::Teacup){passCup(t,s.scene==harbor::kitchen-2);return;}
        if(lens==L::Place){chamber(true,true,true);return;}
        if(lens==L::Kitchen){chamber(false,false,true);return;}
        if(lens==L::Later){chamber(true,false,false);inspect(viewing.corner,true,false);return;}
        float q=g.reducedMotion?(s.shade?1.f:0.f):viewing.fade;
        if(q<=0||q>=1)chamber(q>=1,false,false);
        else{
            chamber(false,false,false);
            std::vector<C> before=r.pixels;
            chamber(true,false,false);
            for(int j=0;j<387;j++){
                int edge0=std::clamp(int((r.width+110)*q)-55+int(17*std::cos(.052f*j+5*t)+9*std::cos(j*.117f)),0,r.width);
                for(int i=edge0;i<r.width;i++)r.pixels[r.width*j+i]=before[r.width*j+i];
                r.blend(edge0-2,j,4,1,0x8eebdd,.7f);
            }
        }
        inspect(s.selection,s.shade,true);
    }
