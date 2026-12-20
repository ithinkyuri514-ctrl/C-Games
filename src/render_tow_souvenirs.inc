// The boatwright's bench is a recurring location. The object laid on
// it, the sound and the little bit of conversation change at each slip.
struct PastLife:JournalArt {
    int k;
    float t;
    PastLife(Renderer& ink,const Game& game):JournalArt(ink,game),k(tow::id(g)),t(g.reducedMotion?2.8f:g.investigation.age){}
    void draw(){
        Shipyard yard(r,t);
        yard.table(false,true,false,false);
        int x0=480,y0=210;
        int pulse=int(4*std::sin(t*2));
        Scrawl f{r,x0,y0,3,1};
        constexpr C dark=0x160e1c,burn=0x732b2a,rust=0xc45b32,hot=0xff9147,
                    gold=0xffc969,white=0xffe7a9,teal=0x428e9a,sea=0x2a3a64;
        auto pull=[&](int l,int v,int len){
            f.seg(l,v+2,l+len,v-2,dark,8);f.seg(l,v,l+len,v-4,burn,6);
            f.seg(l,v-1,l+len,v-5,hot,3);
            f.b(l-3,v-5,7,12,burn);f.b(l-4,v-5,5,10,rust);f.b(l-3,v-5,3,6,gold);
            int a=l+len;
            f.fill(burn,{{a-24,v-3},{a,v-17},{a+31,v-17},{a+37,v-13},{a+37,v+6},{a+2,v+9}});
            f.fill(rust,{{a-23,v-5},{a-1,v-16},{a+33,v-16},{a+35,v+3},{a+6,v+4}});
            f.seg(a-17,v-5,a+34,v-7,hot,2);
            f.seg(a-3,v-15,a+31,v-16,gold);
            for(int j=0;j<6;j++)f.seg(l+31+3*j,v+2,l+30+3*j,v-5,j%2?teal:sea,3);
        };
        auto window=[&](int a,int v){
            f.oval(a,v-20,13,16,dark);f.oval(a,v-22,11,14,teal);
            f.oval(a,v-19,9,10,dark);
            f.b(a-17,v-17,35,36,burn);f.b(a-14,v-15,29,30,rust);
            f.b(a-12,v-14,25,28,0xf3872e);f.b(a-9,v-9,19,19,gold);
            f.oval(a,v-pulse/2,5,10,0xfff7cf);
            f.pen(teal,{{a-22,v-15},{a-13,v-23},{a+10,v-23},{a+23,v-15}},4);
            f.b(a-20,v+15,41,6,teal);f.b(a-20,v+15,41,1,white);
            for(int j:{-1,1})f.seg(a+13*j,v-14,a+6*j,v+15,sea,3);
            f.gleam(a,v,43,gold,.35f+.03f*pulse);
        };
        auto tear=[&](int u,int v){
            f.oval(u+4,v+24,22,5,dark);f.oval(u,v+6,20,18,burn);f.oval(u-3,v+3,18,17,rust);
            f.oval(u-5,v-6,11,17,rust);f.oval(u-9,v,8,12,hot);f.oval(u-13,v-5,3,4,gold);
            f.pen(burn,{{u-5,v-20},{u-5,v-28},{u,v-34}},4);
            f.fill(0x728547,{{u-5,v-28},{u-18,v-35},{u-25,v-33},{u-18,v-24},{u-7,v-22}});
            f.seg(u-5,v-25,u-22,v-32,gold);
        };
        f.oval(0,19,78,11,0x20101e);
        switch(k){
        case 0:pull(-88,-8,138);pull(-71,19,91);break;
        case 1:
        case 6:
            if(k==1)window(0,6);
            else{
                int off=g.reducedMotion?32:int(51*(.5f+.5f*std::cos(t*1.03f)));
                window(-off,6);window(off,6);
            }
            break;
        case 2:{
            TowArt a(r,g,k);a.wheel(x0,y0,75,t*.73f,0xbb7753,10,true);
            for(int i:{-1,1}){
                int l=i*61;
                f.fill(burn,{{l-15,-8},{l-6,-23},{l+12,-25},{l+14,15},{l-7,18},{l-13,10}});
                f.b(l-10,-19,22,31,rust);f.b(l-10,-22,22,4,gold);
                f.oval(l,12,13,10,hot);f.b(l-8,-19,15,27,burn);
                for(int j=0;j<3;j++)f.seg(l-6,-15+j*4,l+6,-10+j*4,gold);
            }
            break;}
        case 3:
            for(int i=-1;i<2;i++){
                int a=i*42,e=i?4:-8;
                f.oval(a,e,22,19,0x75525b);f.oval(a-2,e-5,20,15,0xfece98);
                f.oval(a-9,e-11,7,3,white);
                if(i)continue;
                for(int j:{-1,1})f.b(a+6*j,e-9,2,5,burn);
                f.pen(burn,{{a-9,e},{a-5,e+4},{a+3,e+4},{a+10,e-2}},2);
            }break;
        case 4:
            f.fill(0x99504b,{{-51,12},{-39,-32},{36,-28},{58,21},{-17,28}});
            f.fill(0xffca8c,{{-49,10},{-36,-32},{36,-28},{53,17},{-19,25}});
            f.seg(-17,-30,-9,20,hot);f.seg(-41,-8,43,-2,hot);
            f.pen(burn,{{-9,-5},{-6,-17},{4,-19},{11,-16},{24,-20},{32,-13},{30,-5},
                      {24,9},{17,13},{12,-1},{7,13},{2,11},{-3,2},{-9,-5}},2);
            f.pen(burn,{{-5,-18},{4,-13},{9,-16}});
            for(int j=0;j<7;j++)f.seg(-35,-12+j*4,-22-j,-10+j*4,burn);
            break;
        case 5:
            f.pen(teal,{{-36,-2},{-35,19},{-27,27},{-13,25},{4,12},{-3,-2},{-13,-3},{-22,6},{-19,16}},3);
            f.seg(-61,9,55,-8,burn,14);f.seg(-62,6,54,-11,hot,11);
            f.seg(-59,3,53,-14,gold,2);
            for(int j=0;j<3;j++)f.oval(j*16,0-3*j,3,3,dark);
            f.oval(54,-9,5,6,gold);f.oval(56,-9,3,4,burn);
            for(int i:{-40,-32,39})f.seg(i-1,-6-i/6,i+1,6-i/6,teal,5);
            for(int a=0;a<3;a++){
                int x1=66+7*a,y1=-12+int(std::sin(t*4+a)*3);
                f.seg(x1,y1-5,x1-2,y1+4,gold);
            }
            break;
        case 7:
        case 11:{
            if(k==11)pull(-87,-7,115);
            int v=k==7?-16:-8;
            for(int i=-49;i<=54;i++){
                int j=v+int(4*std::sin(i*.08f+t));
                f.b(i,j,1,34,i%20<10?0x31567d:0x366885);
                f.p(i,j,0x75cdcc);if(i%5)f.p(i,j+30,gold);
                if(i%4)f.p(i,j+2,white);
            }
            f.pen(white,{{-23,v+25},{-11,v+9},{2,v+23},{17,v+6},{28,v+17}},2);
            f.seg(27,21,73,-14,dark,3);f.seg(27,20,73,-15,white);
            f.pen(teal,{{73,-15},{81,-22},{87,-14},{72,9},{88,11}},2);
            break;}
        case 8:
            for(int d0:{-1,1}){
                Scrawl q{r,x0+d0*83,y0+12,3,d0};
                q.oval(0,7,13,12,0xc29784);
                q.oval(-4,7,8,10,white);
                for(int j=-2;j<=2;j++){
                    int dx=j*6,length=j==-2?6:25-std::abs(j-1)*5;
                    q.seg(dx,4,dx+j*3,-length,0xe9bd95,4);
                    q.b(dx+j*3-2,-length-2,4,4,gold);
                }
            }break;
        case 9:
            tear(-24,0);tear(20,4);
            for(int a=0;a<6;a++)for(int j=0;j<15;j++)f.p(-22+6*a+int(2*std::sin(j*.4f+t)),-13-j,0xd28b67);
            break;
        case 10:
            f.oval(-16,0,29,23,burn);f.oval(-19,-4,26,21,0xdf4724);f.oval(-33,-8,8,7,hot);
            f.pen(0x72904c,{{-10,-20},{-7,-30},{-16,-26},{-20,-33},{-24,-24},{-40,-20},{-24,-17},{-23,-11},{-16,-18},{-1,-16},{-12,-21}},4);
            Carving{{r,x0+103,y0+21,4,-1}}.token();break;
        }
        for(int i=0;i<28;i++){
            int dx=int(hash(i,427)%900)-450;
            int dy=86-(int(22*t+hash(i,3)%156))%156;
            f.r.rect(x0+dx,y0+dy,2,2,0xe48155);
        }
        r.blend(0,432,960,108,0x050c19,.87f);
    }
    void captions(){
        auto& route=tow::place(k);
        auto title=std::string(route.name.get(g.language))+"    /    "+std::to_string(tow::finished(g))+"   ·   12";
        centre(320,26,title,Gold);
        std::string value=harbor::memory(g,k);
        int e=231;
        for(auto& a:wrapped(r,528,value)){centre(320,e,a,White);e+=16;}
        auto reply=harbor::murmur(g,k);
        centre(320,e+1,reply,Teal);
        int n=tow::finished(g);
        std::string text=g.investigation.examined?
            tr("魂屑 +42    蓝糖 +1","42 SHARDS    1 BLUE SUGAR"):tr("已写进手记","IN THE JOURNAL");
        if(n>=12)text+=tr("    /    空中再跳","    /    AIR JUMP");
        else if(n>=8)text+=tr("    /    穿索回魂","    /    ENERGY ON CROSSING");
        else if(n>=4)text+=tr("    /    加长引船索","    /    LONG LINE");
        centre(320,297,text,Gold);
        uiButton(88,316,180,25,tr("Esc   留下探索","Esc   Stay"),false);
        uiButton(303,316,249,25,tr("E    沿河前往东岸","E   Take the east passage"),true);
    }
};
void tellAfternoon(Renderer& r,const Game& g,int k){
    PastLife memory(r,g);memory.k=k;memory.draw();
}
