// Three looks at one room on the landing. The joints of the door,
// window, floor and shelves match all the way through the tide wipe.
// The evening after the voyage uses the present-day furnishings.
struct LandingHouse:Waterline {
    const Game& g;
    const harbor::Play& viewing;
    static constexpr C line=0x110f1d,red=0xa33f35,wood=0x633039,
        clay=0x944039,orange=0xeb753d,peach=0xffab62;
    C dark,plank,trim,gleam,plaster,edge;
    bool today=false,dusk=false;
    LandingHouse(Renderer& ink,const Game& game,float clock):Waterline(ink,clock),g(game),viewing(game.investigation.film){}
    void palette(bool now,bool late){
        today=now;dusk=late;
        bool wait=now&&!late;
        dark=wait?0x171a31:0x241226;
        plank=wait?0x343552:0x552235;
        trim=wait?0x63506a:0x873938;
        gleam=wait?0xad8189:0xd76640;
        plaster=wait?0x355267:0x713039;
        edge=wait?0xf7c284:0xffbe66;
    }
    void rail(int u,int v,int w,int h,C tint){
        b(u-1,v-1,w+2,h+3,line);
        b(u,v,w,h,tint);b(u,v,w,1,gleam);
        int count=(w+h)/5;
        for(int j=0;j<count;j++){
            int dx=int(hash(j+w,h+7)%w),dy=int(hash(h+17,j+5)%h);
            b(u+dx,v+dy,std::min(w-dx,1+int(hash(j,w)%8)),1,j%2?trim:dark);
        }
        p(u+1,v+1,edge);
    }
    void nail(int u,int v){
        oval(u,v,2,2,line);p(u,v-1,edge);p(u-1,v,trim);p(u,v,gleam);
    }
    void boards(){
        b(0,0,481,226,dark);
        for(int j=0;j<10;j++){
            int v=19+j*15;
            for(int i=-1;i<14;i++){
                int u=i*40+j%2*22;
                C hue=mix(plaster,plank,.08f*(hash(i,j)%5));
                b(u,v,39,14,hue);
                b(u+2,v+1,34,1,mix(hue,gleam,.32f));
                for(int k=0;k<7;k++){
                    int dx=int(hash(k+j,i)%31),dy=int(hash(k,i+16)%11);
                    b(u+dx,v+2+dy,4,1,mix(hue,plank,.34f));
                }
            }
        }
        for(int u:{6,122,204,301,459})rail(u,18,15,141,plank);
        for(int j=0;j<3;j++)rail(0,18+j*5,480,5,j==2?dark:plank);
        for(int j=0;j<8;j++){
            int top=148+j*8;
            b(0,top,480,8,plank);b(0,top,480,1,line);b(0,top+1,480,1,trim);
            for(int i=0;i<60;i++){
                int x0=int(hash(j+36,i)%480),y0=top+2+int(hash(i,j)%6);
                b(x0,y0,int(hash(j,i)%16),1,i%4?dark:trim);
            }
        }
        for(int x0=-60;x0<558;x0+=69){
            seg(x0,214,(x0-244)/2+244,148,line);
            seg(x0+1,214,(x0-244)/2+245,148,trim);
        }
        if(!today||dusk){
            C rug=dusk?0x254655:0x822131;
            fill(rug,{{123,160},{342,160},{433,207},{39,207}});
            for(int j=0;j<6;j++)b(122-j*3,161+j*2,223+7*j,1,j==1?gleam:dark);
            for(int j=0;j<13;j++){
                int u=124+19*j;
                pen(j%3?gleam:trim,{{u,166},{u+6,170},{u+11,167}});
            }
        }
    }
    void door(){
        b(14,26,102,124,line);
        for(int j=0;j<7;j++){
            int u=22+j*11;
            rail(u,34,10,113,mix(plank,trim,.12f*(j%3)));
            if(j%3==0)seg(u+3,66,u+2,94,trim);
        }
        for(int j:{0,1}){
            int v=38+j*91;
            rail(20,v,79,7,plank);nail(28,v+3);nail(93,v+3);
            pen(line,{{21,v+2},{45,v+2},{50,v+3},{41,v+5},{21,v+5}});
        }
        seg(24,127,94,49,dark,7);seg(23,126,93,48,trim,2);
        b(87,94,10,23,line);b(89,95,5,19,trim);
        oval(91,104,5,5,line);oval(91,104,3,4,gleam);p(90,102,edge);
        b(90,110,2,2,line);
        for(int j:{16,102}){
            rail(j,31,12,120,plank);rail(j-2,141,16,9,dark);
            rail(j-2,31,16,6,plank);
        }
        rail(11,22,108,12,plank);rail(13,149,105,5,plank);
        // The smith's old raincoat gives way to a smaller satchel.
        b(32,47,39,2,line);b(33,47,38,1,gleam);
        for(int i:{37,51,65})nail(i,47);
        if(!today){
            fill(line,{{37,50},{51,45},{68,52},{76,84},{72,95},{69,91},{71,123},{58,119},{48,124},{27,117},{31,88},{23,92},{25,60}});
            fill(0x254255,{{38,52},{52,47},{66,52},{73,86},{66,89},{62,68},{68,118},{51,114},{46,120},{30,115},{38,66},{31,86},{25,84},{30,59}});
            pen(0x5e7b83,{{27,81},{35,55},{50,49},{60,51},{64,54}},2);
            pen(0x17233d,{{48,55},{44,84},{46,113}},4);
            pen(0xa77a57,{{58,51},{50,69},{37,53}});
            for(int j=0;j<4;j++)p(50,74+9*j,edge);
            int drop=int(std::fmod(t*33.5f,34.f));
            b(41,116+drop,1,2,0x80cce2);oval(44,151,7+drop/9,1,0x3e5471);
        }else{
            pen(0x191d33,{{48,87},{65,47},{79,80}},3);
            pen(gleam,{{48,87},{65,47},{79,80}});
            rail(45,79,33,23,clay);
            b(46,80,31,10,0xb9583a);b(47,90,29,1,edge);nail(61,91);
            for(int j=0;j<10;j++)b(105,125-j*5,5+j%4,1,j%3?edge:0xf9e6ac);
            b(96,125,18,1,peach);
            b(103,48,11,2,peach);
            p(103,50,edge);
        }
        b(102,61,13,2,line);b(104,61,11,1,edge);
    }
    #include "render_kitchen_window.inc"
    #include "render_kitchen_tea.inc"
    #include "render_kitchen_actors.inc"
    #include "render_kitchen_visit.inc"
};
