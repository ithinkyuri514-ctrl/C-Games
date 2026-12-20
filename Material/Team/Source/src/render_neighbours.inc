// Uniforms, tools and scars do not change between the road, the fire and
// the portrait. An empty seat takes the place of an out-of-realm person.
struct RoadCompany {
    using C=uint32_t;
    Renderer& r;const Game& g;
    int i;
    float t;
    RoadCompany(Renderer& a,const Game& b,int site):r(a),g(b),i(site),t(b.reducedMotion?1.2f:b.time){}
    int chapter()const{return g.save.city.current/city::casesPerDistrict;}
    city::Trial trial()const{return g.route.sites[i].trial;}
    void tool(Figure a,int id){
        constexpr C hide=0x6f4538,dark=0x171b2a,iron=0x758696,white=0xffecd1;
        C c=g.spirit?Teal:Gold,edge=g.spirit?0x689ad9:0xc9854e;
        int h=12+int(std::sin(t*2+i)*1.3f);
        switch(id){
        case 0: // Oiled paper umbrella
            a.thread(9,11,8,42,edge);
            for(int u=-12;u<=12;u++){
                int k=2+(144-u*u)/23;
                a.patch(u+8,33+int(u%5==0),1,k,dark);
                a.patch(u+8,34+int(u%5==0),1,k-2,u%5==0?c:g.spirit?0x468487:0xb44937);
            }
            a.bead(8,41,1,1,c);break;
        case 1:
            a.thread(6,15,11,8,edge);a.thread(6,15,16,8,edge);
            a.patch(7,1,10,9,dark);a.patch(8,2,8,7,hide);a.patch(7,3,10,1,iron);a.patch(8,8,8,2,Teal);break;
        case 2:
            a.thread(11,2,12,25,0x608561);
            for(int j=0;j<4;j++){a.bead(j%2?9:14,13+3*j,2,2,0x70a562);a.pin(12,14+3*j,white);}
            a.bead(12,25,2,2,c);a.jewel(12,25,white);break;
        case 3:
            a.patch(4,10,9,8,white);a.patch(5,11,7,1,hide);a.patch(6,14,3,2,0xbc5646);
            a.thread(9,11,17,25,c);for(int j=0;j<6;j++)a.patch(13+j,18+j,2,3,iron);break;
        case 4:
            a.thread(10,0,10,38,edge);
            for(int j=0;j<11;j++)a.patch(11+j,27+int(1.5f*std::sin(t+j*.4f)),1,8,j%6==3?0xbeb6b0:white);
            break;
        case 5:
            a.thread(10,6,14,23,edge);a.patch(10,20,10,6,dark);a.patch(11,21,8,4,iron);a.patch(12,24,8,1,c);
            for(int j=0;j<4;j++)a.pin(11+2*j,28+(j*5+int(t*8))%8,c);
            break;
        case 6:
            a.thread(7,h,13,33,edge);a.thread(13,33,18,30,white);a.thread(13,33,9,30,c);
            a.thread(18,30,14,23,edge);a.thread(9,30,14,23,edge);a.patch(12,29,3,2,c);break;
        case 7:
            a.patch(6,6,5,9,hide);a.patch(9,6,2,8,edge);a.patch(7,4,9,4,iron);a.patch(6,4,10,1,c);break;
        case 8:
            a.bead(10,h,6,3,hide);a.patch(3,h+1,14,2,c);a.patch(5,h+3,10,1,white);
            for(int j=0;j<4;j++)a.pin(9+int(std::sin(t*3+j)),h+6+2*j,0xb1a59a);
            break;
        case 9:
            a.thread(10,10,12,23,hide);a.bead(12,21,5,7,edge);a.bead(12,21,4,6,0x57989e);a.thread(10,19,13,24,white);
            break;
        case 10:
            a.patch(3,h-4,11,13,dark);a.patch(4,h-3,9,11,white);
            for(int j=0;j<3;j++)a.patch(5,h-1+j*3,7-j,1,hide);
            a.patch(12,h-5,2,6,c);break;
        default:
            a.bead(11,19,4,4,c);a.bead(11,19,2,2,dark);a.patch(10,6,2,11,c);a.patch(11,7,5,2,c);a.patch(11,11,4,2,c);break;
        }
    }
    int family()const{return (chapter()+g.save.city.current%city::casesPerDistrict)%12;}
    void secondProp(Figure a){
        // The second survivor always carries the counterpart of the first
        // person's tool: pole and parasol, saucer and pail, glass and cord.
        constexpr C silk=0xf5ce81,cold=0x86d4d0,wood=0xab7441,white=0xddd9c6,red=0xc45957;
        switch(family()){
        case 0:
            a.thread(8,0,12,43,wood);a.thread(9,0,13,43,0x69543e);
            for(int tie=0;tie<5;tie++)a.patch(8+tie,1+tie*10,3,1,silk);
            a.bead(-5,31,4,4,white);a.patch(-6,25,3,6,0xaca396);a.pin(5,24,0x855635);
            break;
        case 1:
            a.bead(10,11,7,2,white);a.patch(3,13,15,1,silk);a.patch(5,14,11,1,cold);break;
        case 2:
            a.bead(11,13,4,6,0x824a32);a.patch(8,11,7,6,white);
            for(int j=0;j<3;j++)a.patch(8,11+j*2,7,1,0xc5997c);
            a.thread(11,12,13,4,white);a.thread(13,4,17,2,white);break;
        case 3:
            a.patch(3,9,13,12,0x775136);a.patch(4,10,11,10,white);
            a.thread(5,11,8,16,0x926947);a.thread(8,16,14,14,0x926947);a.pin(12,18,red);
            a.patch(15,11,1,13,wood);break;
        case 4:
            a.thread(6,18,15,15,silk);a.bead(10,14,4,4,wood);a.bead(10,14,2,2,Ink);
            a.thread(14,16,19,18,silk);a.patch(18,12,2,7,Gold);a.patch(20,12,1,7,wood);break;
        case 5:
            a.bead(11,6,6,4,Ink);a.bead(14,9,4,3,0x37313e);a.pin(14,11,0xee7e4d);
            for(int j=0;j<3;j++)a.patch(5+j,6-2*j,14-2*j,2,j==0?silk:wood);
            break;
        case 6:
            a.thread(7,21,14,8,0xc48d54);a.thread(14,8,20,20,0xc48d54);
            for(int j=0;j<4;j++)a.patch(8-j,2+2*j,10+j*2,2,j%2?wood:silk);
            break;
        case 7:
            a.patch(8,6,2,14,wood);a.thread(6,19,13,19,silk);a.patch(12,17,3,5,0x8099ac);break;
        case 8:tool(a,1);a.patch(7,8,10,2,white);break;
        case 9:
            a.patch(8,7,7,12,red);a.patch(9,6,4,12,0xa32d39);a.patch(7,12,9,2,silk);
            a.thread(12,13,16,2,silk);a.bead(16,2,2,2,wood);break;
        case 10:tool(a,3);a.thread(13,11,14,4,red);a.pin(14,4,Gold);break;
        default:
            a.thread(9,1,9,35,0x8c6256);a.patch(6,27,7,7,0x4b4d6d);a.patch(7,28,5,5,silk);a.pin(9,29,White);break;
        }
    }
    void correspondent(int x,int y,int scale=1){
        Figure a{r,x,y,scale,1};
        int ch=chapter();
        if(g.spirit)faded(r,x,y,32+ch%4,t,scale);
        else a.person((ch*7+5)%19,t,false,false);
        tool(a,ch);
        a.patch(-8,11,10,7,0x614036);
        a.patch(-7,12,8,5,g.spirit?0x90d5d2:0xf6d591);
        a.thread(-8,17,-3,14,0x956255);
        a.thread(-3,14,1,17,0x956255);
        a.bead(-3,14,1,1,g.spirit?Teal:0xce4c3b);
    }
    void actor(int x,int y,int k,int scale=1,int face=-1){
        auto& s=g.route.sites[i];if(k<0||k>=int(s.tasks.size()))return;
        if(s.tasks[k].realm!=1+int(g.spirit))return;
        if(s.trial==city::Trial::Relay&&g.save.city.current>=g.save.city.oldStreets){
            correspondent(x,y,scale);return;
        }
        int style=city::costume(g,i,k);
        bool local=s.trial==city::Trial::Refuge;
        constexpr int west[]={1,3,10,14,2,13,7,9,0,6,3,1};
        constexpr int east[]={10,6,5,14,13,11,2,3,5,12,0,8};
        Figure a{r,x,y,scale,g.spirit?1:face};
        if(g.spirit)faded(r,x,y,style,t,scale);
        else{
            constexpr int guest[]={3,8,4,6,10,9,14,5};
            int costume=guest[style-28];
            if(s.trial==city::Trial::Witness)costume=(chapter()*7+4)%12;
            if(s.trial==city::Trial::Pact)costume=(chapter()*5+2)%12;
            if(local)costume=(k?east:west)[family()];
            a.person(costume,t,false,false);tradeMark(a,style,t,0xe9b976,0x755756);
        }
        if(local){if(k==2)secondProp(a);else tool(a,family());}
    }
    void remains(int x,int y,int scale){
        Figure a{r,x-10*scale,y,scale,1};
        a.patch(0,0,21,3,0x473348);a.patch(1,3,19,1,Gold);
        a.patch(3,4,14,4,0x39506b);a.patch(6,8,9,1,Teal);
        if(trial()==city::Trial::Pact){
            a.thread(7,8,13,23,0x82a7c7);a.thread(5,9,11,24,Teal);
            a.bead(12,24,4,4,Teal);a.bead(12,24,2,2,Ink);
        }else tool(a,chapter());
        for(int j=0;j<7;j++){
            int p=(j*7+int(t*7))%32;
            a.pin(11+(j%2?12:-12)+int(std::sin(t+j)*4),7+p,j%3?0x4c8984:Teal);
        }
        r.glow(x,y-16*scale,27*scale,Teal,.19f);
    }
    void together(int x,int y,int scale=1){
        if(trial()==city::Trial::Relay){correspondent(x,y,scale);return;}
        if(trial()==city::Trial::Refuge){
            if(g.spirit)actor(x-4*scale,y,1,scale);
            else{
                actor(x-13*scale,y,0,scale,-1);
                actor(x+13*scale,y,2,scale,1);
            }
        }else if(g.spirit)remains(x,y,scale);
        else actor(x,y,trial()==city::Trial::Pact?0:2,scale);
    }
    void washing(int x,int y,C cloth){
        for(int d:{-1,1}){
            r.rect(x+d*41-1,y-59,3,59,0x553d35);
            r.line(x+d*41,y-57,x+d*41,y-2,0xa17752);
            r.line(x+d*41,y-10,x+d*35,y-1,0x976844);
            r.rect(x+d*41-2,y-54,5,2,Gold);
        }
        for(int k=-40;k<=40;k++){
            int a=x+k,b=y-48-k*k/180;
            r.pixel(a,b,0xc89d63);r.pixel(a,b+1,0x543832);
            if(k%8==0&&std::abs(k)<=32){
                int n=k/8;
                int u=int(1.5f*std::sin(t+n*.3f));
                C fabric=(n+4)%3==0?cloth:n%2==0?0xdabda0:0x7da09e;
                r.rect(a-2,b+1,5,6,fabric);r.rect(a-2+u,b+6,5,3,fabric);
                r.rect(a-4+u,b+8,6,2,mix(fabric,Ink,.19f));
                r.rect(a-1,b-1,2,4,0x96705a);r.pixel(a-1,b-1,Gold);
                if(int(t*8+n+27)%16<8)r.pixel(a-2+u,b+11+int(t*8+n+27)%16,0x92ceed);
            }
        }
    }
    void signsOfLife(int x,int y){
        int id=family();
        if(!id){washing(x,y,0xe66b50);return;}
        Figure a{r,x-10,y-5,1,1};
        if(id==1){
            for(int d:{4,18}){
                a.bead(d,5,5,1,0xbcbcc1);a.patch(d-4,7,8,1,0xebdab4);
                if(d==18){a.thread(16,4,20,8,0xca513f);a.thread(16,8,20,4,0xca513f);}
            }
        }else if(id==2){
            for(int blade=-7;blade<8;blade++){
                int h=3+int(2*std::cos(float(blade)));a.patch(blade+10,5,1,h,0x738c52);
                if(blade%4==0)a.pin(blade+10,5+h,Teal);
            }
            a.thread(1,8,20,7,0xfbf1dc);
        }else if(id==3||id==10){
            a.patch(5,6,11,13,0xcdb594);a.patch(6,7,9,11,0xffe0b8);
            a.bead(10,13,3,4,id==3?0xc28f72:0xb04b35);
            a.thread(14,11,18,4,0xbe513d);a.pin(16,5,Gold);
        }else if(id==4)a.thread(-12,0,-10,39,0xfae9ce);
        else if(id==5)for(int j=0;j<3;j++){
            a.patch(2,2+j*3,17,2,0x9d5748);a.patch(6,2+j*3,6,2,0xf99e56);a.pin(15,3+j*3,Gold);
        }else if(id==6||id==11)secondProp(a);
        else if(id==7){
            for(int n:{-5,14}){
                a.patch(n,-4,7,3,0xb06645);a.patch(n,-2,4,3,0x935542);a.pin(n+2,-2,Gold);
            }
        }else if(id==8)a.patch(6,9,10,1,0xa5e6e7);
        else if(id==9){tool(a,9);a.patch(7,15,4,14,0xa64d60);}
    }
    void camp(int x,int y){
        if(!city::homeReady(g,i))return;
        bool duo=trial()==city::Trial::Refuge&&!g.spirit;
        auto color=g.spirit?Teal:Gold;
        int a=duo?x:x+25;
        for(int j=0;j<2;j++){
            int b=a-9+j*18;
            r.rect(b,y-6,3,6,0x543a34);r.rect(b+1,y-6,1,5,0xa88457);
            r.line(b,y-10,b+(j?-5:5),y-20,0x895b41);
        }
        r.rect(a-11,y-9,24,4,0x543539);r.rect(a-10,y-9,22,1,0xb9936c);
        r.rect(a-6,y-13,13,4,0x9b6550);r.rect(a-7,y-14,15,2,0x302332);
        for(int j=0;j<5;j++){
            int u=a+int(2*std::sin(t*1.7f+j*.4f)),v=y-17-(j*6+int(t*8))%25;
            r.pixel(u,v,j%2==0?color:0xad9182);
        }
        r.glow(a,y-14,28,color,.21f);
        if(duo){signsOfLife(x,y);actor(x-26,y,0,1,1);actor(x+26,y,2);}
        else together(x,y);
        int u=duo?x:x+1;
        int v=y-(duo&&family()==0?69:53)-int(std::sin(t*2)*2);
        r.rect(u-7,v-5,15,9,Ink);r.line(u-6,v-5,u+6,v-5,color);
        for(int j=-1;j<=1;j++)r.pixel(u+4*j,v-1,color);
        r.pixel(u-2,v+4,color);
    }
};
