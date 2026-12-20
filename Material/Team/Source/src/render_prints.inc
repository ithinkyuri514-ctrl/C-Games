// Fifty-eight by thirty-eight colour cells on linen. The same die fits
// in a letter's margin, on the road shrine and under the larger reading glass.
struct Relief: Figure {
    using P=city::Print;
    const int page;
    const bool shade,chinese;
    const float time;
    const P form;
    C dark,coal,patina,steel,rust,oak,brass,flax,paper,ink,silk,salt,red,glint;
    Relief(Renderer& canvas,const Game& g,int x0,int y0,int unit,int index,bool spirit):
        Figure{canvas,x0,y0,unit,1},page(index),shade(spirit),chinese(g.language==Language::Chinese),time(g.reducedMotion?1.f:g.time),
        form(city::impression(index).form){
        dark=shade?0x0a1226:0x171322; coal=shade?0x202543:0x322439;
        patina=shade?0x257d99:0x41676c; steel=shade?0x75cdca:0x9bb8b9;
        rust=shade?0x345378:0x8a4b39; oak=shade?0x303b5d:0x5d3630;
        brass=shade?0x55cac8:0xe89d4f; flax=shade?0x8eded3:0xd99969;
        paper=shade?0x75b2c2:0xf6d997; ink=shade?0x233458:0x603445;
        silk=shade?0x456bad:0xede7c8; salt=shade?0xd9fce3:0xffedbf;
        red=shade?0xbd92eb:0xd05245; glint=shade?0x8cfce1:0xffcd68;
    }
    void p(int a,int b,C c){pin(a,b,c);}
    void q(int a,int b,int w,int h,C c){patch(a,b,w,h,c);}
    void l(int a,int b,int u,int v,C c){thread(a,b,u,v,c);}
    void o(int a,int b,int w,int h,C c){bead(a,b,w,h,c);}
    void edge(int a,int b,int w,int h,C c,C shine){
        q(a-1,b-1,w+2,h+2,dark);q(a,b,w,h,c);q(a,b+h-1,w,1,shine);q(a,b,1,h,shine);
        p(a+1,b+h-2,salt);
    }
    void nut(int a,int b){
        o(a,b,2,2,dark);o(a,b,1,1,brass);p(a,b+1,salt);p(a+1,b,rust);
    }
    void ribbon(int a,int b,int n,int sway,C c){
        for(int j=0;j<=n;j++){
            int u=a+int(std::sin(time*1.8f+j*.44f)*sway);
            q(u-1,b-j,3,1,ink);p(u,b-j,c);if(j%4==2)p(u+1,b-j,glint);
        }
    }
    void textRows(int a,int b,int width,int rows,C c){
        for(int i=0;i<rows;i++){
            int n=width-int(hash(page+i,31)%4);
            for(int k=0;k<n;k++)if(hash(k+i*11,page+2)%7>0){
                p(a+k,b-3*i,c);if(hash(i,k)%3==1)p(a+k,b+1-3*i,c);
            }
        }
    }
    void circleRim(int a,int b,int w,int h,C trim,C core){
        o(a,b,w+1,h+1,dark);o(a,b,w,h,trim);o(a,b,w-2,h-2,core);
        q(a-w/2,b+h,w/2,1,salt);p(a-w,b+1,salt);
    }
    void tendril(int a,int b,int length,int d,C c){
        for(int i=0;i<length;i++){
            int x0=a+d*int(1.9f*std::sin(i*.34f));
            q(x0-1,b+i,2,1,oak);p(x0,b+i,c);
            if(i%6==3){int e=i%12<6?1:-1;l(x0,b+i,x0+3*e,b+i+3,c);p(x0+2*e,b+i+1,patina);}
        }
    }
    void stamp(int a,int b){
        for(int d:{-1,1})for(int i=1;i<=8;i++)q(a+d*i/2-1,b-i,3,1,i%3?red:ink);
        circleRim(a,b,5,5,ink,red);l(a-2,b+1,a+1,b-2,flax);l(a+1,b-2,a+2,b+2,salt);
    }
    void hand(int a,int b,bool metal,bool missing){
        C surface=metal?brass:page==36||page==94?ink:shade?steel:flax;
        o(a,b,9,8,dark);o(a,b,8,7,surface);
        edge(a-6,b-10,13,6,metal?patina:rust,surface);
        for(int k=0;k<4;k++){
            int u=a-7+k*4,h=k==3?5:k==1?9:7;
            q(u-1,b+3,5,h+4,dark);q(u,b+3,3,h+3,surface);
            q(u,b+5,1,h,salt);q(u+1,b+6,2,1,rust);
            if(metal)q(u-1,b+8,5,1,patina);
        }
        int offset=missing?1:7;
        for(int k=0;k<=offset;k++){
            q(a+5+k,b-1+k,3,6,dark);q(a+5+k,b+k,3,4,surface);p(a+7+k,b+k,salt);
        }
        if(missing)q(a+8,b+1,2,4,red);
        l(a-6,b+2,a+3,b-4,rust);l(a-3,b-4,a+5,b+3,oak);
        if(metal){q(a-7,b-7,16,2,brass);nut(a+3,b-6);nut(a-5,b-6);}
    }
    void toothwheel(int a,int b,int radius,int n,float spin,bool chip=false){
        for(int k=0;k<n;k++){
            if(chip&&k==2)continue;
            float angle=6.2831853f*k/n+spin;
            int u=a+int((radius+1)*std::cos(angle)),v=b+int((radius+1)*std::sin(angle));
            q(u-2,v-2,5,5,dark);q(u-1,v-1,3,4,brass);q(u-1,v+2,3,1,salt);
        }
        circleRim(a,b,radius,radius,brass,oak);
        for(int k=0;k<6;k++){
            int u=a+int((radius-2)*std::cos(1.0472f*k+spin)),v=b+int((radius-2)*std::sin(1.0472f*k+spin));
            l(a,b,u,v,rust);l(a-1,b,u-1,v,flax);
        }
        nut(a,b);
    }
    // When a wax print is turned, show the traces that were erased or
    // rubbed off. Only the act leaves a mark. A living owner never appears.
    void sign(int a,int b,const char* zh,const char* en,C c){
        const char* label=chinese?zh:en;
        int width=(r.textWidth(label)+1)/2;
        r.text(x+s*(a-width),y-s*(b+(chinese?6:4)),label,c,s);
    }
    void recorder(){
        // The figure to the right is a flywheel. The irregular line is the
        // groove itself. Two spikes after the speech are the damaged fork.
        int bar=int(std::fmod(time*7,32.f))-16;
        toothwheel(17,-5,8,11,-time*.4f);
        edge(-24,-13,44,4,oak,flax);
        for(int a:{-19,16}){
            edge(a-2,-10,5,16,rust,brass);
            circleRim(a,1,5,5,brass,patina);nut(a,1);
        }
        o(-14,1,5,10,ink);o(13,1,5,10,ink);
        for(int j=-8;j<=10;j++){
            C fill=j<-5?ink:j<0?oak:j<5?rust:j<9?flax:brass;
            q(-16,j,32,1,fill);
        }
        for(int a:{-16,-13,11,14}){
            q(a,-8,2,19,brass);q(a,4,2,3,salt);q(a,-8,2,4,rust);
        }
        q(-12,-4,23,10,coal);q(-12,5,23,1,oak);
        for(int a=-11;a<=10;a++){
            bool click=(a==5||a==9);
            int h=click?4:a>1?0:int(hash(a+20,page)%4);
            l(a,1-h,a,1+h,click?(shade?salt:brass):patina);
        }
        if(page==0){l(-4,-8,-3,-3,red);l(-3,-3,-4,4,red);l(-4,4,-2,10,red);}
        if(page==101){q(-8,-7,16,1,salt);p(-9,-7,brass);}
        if(page==73){ribbon(-14,-5,19,1,red);stamp(-15,-9);}
        nut(-20,14);l(-20,14,bar,14,brass);l(bar,14,bar-1,8,salt);
        l(bar-1,8,bar-1,0,glint);jewel(bar-1,1,glint);
        if(shade)answer(17,11,2);
    }
    void fork(){
        q(-19,-2,18,5,dark);q(-18,-1,15,3,brass);q(-19,-1,3,4,rust);
        q(-18,1,15,1,glint);
        int d=int(1.7f*std::sin(time*15));
        for(int dir:{-1,1}){
            for(int w=-2;w<2;w++){
                l(-6,0+w,-1,dir*7+w,w>0?brass:rust);
                l(-1,dir*7+w,21,dir*(7+d)+w,w>0?brass:rust);
            }
            l(-1,7*dir+1,21,dir*(7+d)+1,salt);
        }
        l(14,-5-d,13,-8-d,ink);p(14,-9-d,glint);
        q(-17,-15,37,3,ink);q(-17,-12,37,1,brass);nut(-11,-13);
        if(shade){jewel(15,-11,glint);answer(-22,10,2);}
    }
#include "render_residue.inc"
    void draw(){
        r.glow(x,y,s*28,shade?Teal:brass,.15f);
        o(0,-16,22,1,dark);
        switch(form){
        case P::Cylinder:recorder();break;
        case P::Flag:{
            edge(-17,-14,3,29,oak,flax);nut(-16,15);
            C fabric=page==1?red:silk;
            for(int i=0;i<=37;i++){
                int u=i-13,k=12+int(2*std::sin((shade?-1.f:1.f)*time+i*.21f));
                int h=page==1?17-i*17/37:19-int(hash(i,8)%4);
                q(u,k-h-1,1,h+3,dark);q(u,k-h,1,h+1,(i/7)%2?mix(fabric,coal,.25f):fabric);
                p(u,k,salt);if(h>5)p(u,k-h+2,brass);
            }
            l(-16,12,5,-11,rust);l(5,-11,14,-12,brass);
            if(page==91){l(-15,15,20,15,brass);l(21,14,14,-10,brass);q(-23,-14,48,3,patina);}
            if(page==65){q(-20,-11,45,4,oak);for(int a:{-10,17})circleRim(a,-13,4,3,brass,ink);}
            break;}
        case P::Bell:
            circleRim(0,11,5,5,brass,coal);
            if(page==2){
                o(0,-11,4,5,silk);for(int i=-2;i<=2;i+=2)l(-4,-11+i,4,-12+i,rust);
            }else{l(-2,-10,-4,-13,rust);p(-4,-14,brass);}
            for(int i=0;i<19;i++){
                int w=5+int(std::sqrt(i*2.f))+std::max(0,i-12);
                q(-w-1,10-i,2*w+3,1,dark);q(-w,10-i,2*w+1,1,oak);
                q(-w+2,10-i,w+5,1,rust);q(-w+4,10-i,4,1,brass);p(-w+5,10-i,salt);
                if(i==4||i==15)q(-w,10-i,2*w+1,1,brass);
            }
            edge(-19,-10,39,3,rust,brass);jewel(1,-1,salt);break;
        case P::Sheet:case P::Book:case P::Slate:{
            bool open=form==P::Book,stone=form==P::Slate;
            int w=open?23:17;
            edge(-w-2,-14,5+2*w,29,stone?patina:open?ink:oak,brass);
            for(int d=0;d<=(open?1:0);d++){
                int a=d?1:-w,u=open?w:2*w+1;
                C sheet=stone?coal:page==18?(d?steel:red):paper;
                q(a,-12,u,26,sheet);q(a,13,u,1,salt);q(a,-12,u,2,stone?dark:flax);
                if(open){q(0,-13,1,28,oak);q(1,-11,1,24,rust);}
                if(page!=88)textRows(a+2,9,u-4,7,stone?steel:ink);
                if(page==114||page==96)q(a+1,-10,u-2,2,salt);
                if(page==34||page==70)q(a+u-6,-10,2,24,red);
                if(page==104){p(0,-3,dark);p(2,-3,dark);}
            }
            if(page==3){
                for(int i=-15;i<16;i++)q(i,-10,1,7+(i/2)%2,steel);
                textRows(-14,-5,17,2,red);
            }
            if(page==13){q(-16,-10,20,21,flax);sign(-6,0,"西","W",oak);}
            if(page==20){q(-16,-9,14,21,silk);tendril(-10,-9,19,1,patina);o(-5,7,2,2,red);}
            if(page==25){edge(-24,-7,13,14,flax,salt);l(-24,6,-12,-5,red);l(-24,-5,-12,6,red);}
            if(page==34){q(-21,-8,18,18,silk);sign(-12,1,"检","FIX",oak);q(-20,-7,12,1,paper);}
            if(page==43){for(int k=0;k<4;k++)o(4*(k%2),-3+4*(k/2),2,2,silk);nut(2,-1);}
            if(stone){l(17,13,12,8,coal);l(12,8,16,6,ink);l(16,6,11,2,dark);}
            else if(!open&&page!=88&&page!=104)stamp(10,-5);
            else if(open){ribbon(-2,-6,10,1,red);q(2,-13,10,1,brass);}
            if(page==48){for(int i=0;i<3;i++){edge(-22+i*10,-10,7,13,steel,salt);nut(-19+i*10,-1);}}
            if(page==56){for(int i=0;i<4;i++)edge(-24,-11+i*6,13,4,patina,steel);}
            if(page==70){for(int i=0;i<15;i++){int a=4+i%3*5,b=-7+i/3*4;q(a,b,4,3,oak);p(a+1,b+1,salt);}}
            if(page==75){for(int i=0;i<3;i++)l(-11+5*i,-10,-9+5*i,5,red);}
            if(page==76){q(-15,-8,20,16,flax);o(-9,0,3,4,ink);o(-9,-1,2,3,dark);p(-7,4,salt);}
            if(page==79){q(-17,-10,35,22,coal);sign(0,1,"廿一","21",glint);}
            if(page==96||page==114){
                q(-21,-11,19,22,paper);
                for(int j=0;j<7;j++)l(-18,9-j*3,-6+j%3,8-j*3,ink);
                if(page==96)p(-15,-10,dark);
                else{q(2,-10,19,23,paper);sign(11,1,"停","STOP",red);}
            }
            if(page==104){l(1,-3,-14,-11,red);l(2,-3,-18,-8,red);q(-23,-9,13,1,steel);p(-22,-9,salt);}
            if(page==108){q(-15,-9,19,19,red);o(-6,0,6,6,ink);l(-6,0,-6,5,glint);l(-6,0,-2,-2,glint);}
            if(page==88||page==3||page==113||page==38){
                for(int k=0;k<20;k++)q(5+k,-8+k,2,1+(k>5?1+(19-k)/3:0),steel);
                l(2,-11,24,11,oak);p(2,-11,dark);
            }
            break;}
        case P::Bolt:{
            for(int d:{-17,14})edge(d-3,-13,6,28,oak,rust);
            int count=page==116?12:3;
            for(int i=0;i<count;i++){
                int a=count==3?i*9-9:i*2-10;
                edge(-23,a,47,count==3?5:1,oak,count==3?rust:flax);
                if(count==3){textRows(-10,a+2,19,1,flax);nut(-19,a+2);nut(19,a+2);}
            }
            if(page==4){edge(-17,-5,37,5,patina,steel);edge(10,-10,4,10,rust,brass);p(1,-5,salt);}
            break;}
        case P::Cuff:case P::Sock:{
            bool sock=form==P::Sock;
            C fabric=sock?red:page==72?steel:page==69?silk:ink;
            int a=sock?-11:-16,b=sock?14:10;
            int w=sock?17:32;
            edge(a,-10,w,b+10,fabric,mix(fabric,salt,.2f));
            for(int j=0;j<w;j+=4)q(a+j,-10,1,b+9,mix(fabric,coal,.18f));
            if(sock){
                edge(a,-14,26,9,red,red);o(16,-10,5,4,red);o(17,-10,4,4,silk);
                o(-8,-11,4,4,flax);q(-7,-9,13,2,red);
            }else{
                q(-17,-12,31,4,rust);q(-12,-11,25,2,paper);
                if(page==5||page==32){edge(-7,4,19,12,paper,flax);textRows(-4,14,11,3,ink);}
                if(page==92)circleRim(-2,-3,7,7,brass,steel);
                if(page==69){o(-3,-5,4,3,rust);for(int j=0;j<4;j++)q(-7+j*2,-3,1,5+j%2,rust);}
            }
            edge(a-2,b-6,w+4,7,sock?silk:page==72?patina:flax,brass);
            for(int k=0;k<w+3;k+=3){p(a+k-2,b-4,dark);p(a+k-1,b-4,salt);}
            nut(a+w-3,b-2);
            if(!sock&&page!=69)ribbon(a+w-1,b-1,page==110?6:18,2,page==72?steel:red);
            if(page==81){l(13,5,21,12,red);l(14,6,22,5,red);nut(17,6);}
            if(page==110){l(19,-5,22,-11,red);q(20,-12,6,1,red);}
            break;}
        case P::Tag:{
            bool doublet=page==95||page==74;
            if(doublet)edge(-20,-9,33,20,patina,steel);
            int a=doublet?-9:-16;
            C base=page==6||page==22||page==80?rust:page==74?paper:brass;
            edge(a,-12,32,21,base,glint);
            q(a+1,-10,30,1,oak);
            for(int j=0;j<3;j++)l(a+3+j*5,8,a+3+j*5-2,3,mix(base,salt,.47f));
            o(a+6,2,3,3,oak);o(a+6,2,2,2,coal);
            l(a+6,2,a-3,16,flax);l(a-3,16,a-11,13,brass);l(a-11,13,a-9,5,flax);
            textRows(a+11,5,17,4,ink);

            if(page==6){q(-9,-7,1,4,flax);q(-11,-4,5,1,salt);}
            if(page==22){tendril(17,-13,22,1,patina);o(17,10,3,3,silk);p(17,10,red);}
            if(page==74)for(int j=0;j<7;j++)p(-5+4*j,-8,dark);
            if(page==59)nut(3,-3);
            if(page==80)for(int k=-2;k<2;k++)o(k*3+6,9,1,2,dark);
            if(doublet)o(18,-8,2,2,dark);
            break;}
        case P::Mirror:case P::Goggles:{
            bool pair=form==P::Goggles;
            if(pair){edge(-24,-4,49,10,oak,rust);q(-17,1,34,3,brass);}
            for(int d=0;d<=int(pair);d++){
                int a=pair?(d?11:-11):0,b=pair?0:3,h=pair?8:12,w=pair?9:17;
                circleRim(a,b,w,h,brass,patina);
                o(a,b+1,w-3,h-3,steel);o(a+1,b+2,w-5,h-5,shade?patina:0x6381a0);
                for(int n:{0,3})l(a-w+4+n,b,a-2+n,b+h-3,salt);
                if(!pair){
                    edge(-2,-16,5,8,rust,brass);nut(0,-11);
                    if(page==8){q(-5,0,11,1,coal);q(-4,-2,8,2,salt);p(1,-2,coal);p(2,-2,coal);}
                    if(page==64){l(-8,-13,13,-13,steel);edge(-16,-16,30,3,patina,steel);}
                    if(page==89){l(-9,9,7,-6,dark);l(3,-2,12,4,salt);}
                    if(page==90)for(int k=0;k<5;k++)p(10+k,6-k*2,brass);
                    if(page==111)for(int i=0;i<3;i++)l(1+i*3,-3,3+i*3,4,brass);
                }else if(!d)p(a-1,b,dark);
            }
            break;}
        case P::Glove:case P::Palm:
            if(page==36||page==87||page==94){edge(-17,-14,35,27,page==36?paper:patina,steel);textRows(-14,11,26,2,ink);}
            hand(-1,-2,page==10||page==93,page==57);
            if(page==10){l(-6,8,-16,13,salt);l(-16,13,-22,-11,steel);}
            if(page==85||page==87)for(int j=0;j<14;j++)o(12+int(hash(j,2)%8),-15+int(hash(j,5)%6),1,1,flax);
            if(page==14){edge(-24,-7,11,14,oak,flax);q(-21,-3,4,5,dark);}
            if(page==53){edge(12,-14,8,26,rust,brass);ribbon(8,0,13,1,steel);}
            if(page==85){q(-8,-5,14,1,red);q(-5,-8,9,3,red);}
            if(page==87){q(15,-12,5,7,brass);q(14,-13,7,2,flax);p(16,-7,salt);}
            if(page==93)nut(9,-3);
            break;
        case P::Net:{
            for(int i=-2;i<=2;i++)for(int j=-3;j<3;j++){
                int u=i*8+(j%2==0?0:4),v=j*5;
                l(u,v,u-4,v+5,flax);l(u,v,u+4,v+5,rust);
                if(page==11&&(i+j)%2==0)nut(u,v);
            }
            if(page==58){ribbon(16,12,26,2,red);l(16,5,21,10,brass);}
            break;}
        case P::Brick:{
            for(int i=0;i<6;i++){
                int a=(i%3)*14-21+(i<3?3:0),b=(i/3)*10-10;
                edge(a,b,12,9,oak,rust);
                l(a+3,b+6,a+6,b+8,dark);p(a+9,b+4,flax);
            }
            edge(-13,-4,26,11,brass,glint);
            for(int i=0;i<27;i++)p(-11+i%9*2,-1+i/9*2,coal);
            nut(9,1);break;}
        case P::Pipe:{
            for(int i=0;i<2;i++){
                int a=4+i*15;
                if(page==17){
                    edge(a-3,-15,7,30,rust,flax);edge(a-5,-15,11,4,patina,steel);
                }
            }
            edge(-23,-6,47,13,rust,flax);
            q(-21,2,43,2,brass);q(-22,-4,45,2,oak);
            if(page==17){l(4,-11,19,11,brass);l(5,-10,20,12,salt);}
            for(int d:{-20,16}){edge(d,-9,5,19,patina,steel);nut(d+2,-3);}
            if(page==15){ribbon(-23,4,17,2,red);q(-26,-1,5,6,silk);}
            if(page==50){q(-7,-2,8,4,flax);q(-9,-3,12,1,salt);o(-3,1,3,3,brass);p(-3,-4,salt);}
            if(page==44){l(-9,3,-10,-8,steel);nut(-10,-10);}
            break;}
        case P::Float:{
            circleRim(-18,1,6,5,brass,coal);
            o(3,0,19,11,dark);o(3,0,18,10,red);o(7,0,14,10,silk);
            o(11,0,9,8,red);o(13,0,6,6,ink);
            for(int a:{-8,5})edge(a,-10,4,21,rust,flax);
            l(-6,5,7,-3,brass);l(-6,3,7,-5,salt);
            l(-22,-1,-25,-11,flax);l(-25,-11,-16,-15,rust);break;}
        case P::Helm:{
            int w=page==19?17:14;
            circleRim(0,2,w,13,rust,steel);
            edge(-13,-11,27,14,patina,steel);edge(-13,-15,27,3,rust,brass);
            if(page==19){
                circleRim(0,1,10,10,brass,coal);
                for(int v=-6;v<=6;v+=4)l(v,-5,v,7,brass);
                l(-7,0,7,0,flax);
                for(int d:{-1,1})nut(d*13,0);
            }else{
                edge(-13,0,27,5,dark,brass);q(-1,0,3,13,flax);
                for(int k=-8;k<=9;k+=4)q(k,-9,2,6,coal);
                l(-16,3,-11,15,red);l(-11,15,5,15,red);l(12,-8,26,-6,steel);
            }
            break;}
        case P::Branch:case P::Root:case P::Bloom:{
            l(-12,-13,-2,-5,rust);l(-12,-14,-1,-5,flax);
            l(-1,-5,9,12,brass);l(-2,-5,-11,10,flax);
            for(int d:{-1,1}){
                for(int k=0;k<4;k++){
                    int u=d*(5+3*k),v=k*3;
                    o(u,v,4,2,patina);l(u-2*d,v,u+3*d,v+1,steel);
                }
                if(form==P::Root){
                    tendril(12*d,-13,22,d,flax);
                    o(12*d,-9,4,4,paper);q(12*d-3,-15,2,5,salt);q(12*d+1,-14,2,4,salt);
                }
            }
            if(form==P::Bloom){
                for(int j=0;j<9;j++){
                    int a=int(std::sin(j*.698f)*9),b=3+int(std::cos(j*.698f)*9);
                    o(a,b,4,4,j%2?red:flax);o(a,b,3,3,j%2?flax:silk);
                }
                o(0,3,5,5,rust);nut(0,3);
                edge(-4,-10,9,3,patina,steel);
            }else if(form==P::Branch){q(-6,-7,11,4,silk);l(-5,-6,4,-3,red);nut(10,12);}
            break;}
        case P::Flask:{
            bool sap=page==24;
            edge(-4,4,9,9,patina,steel);edge(-6,11,13,2,brass,salt);edge(-3,13,7,3,oak,flax);
            circleRim(0,-5,11,10,patina,ink);
            for(int i=-8;i<=8;i++){
                int n=int(std::sqrt(82.f-i*i)*.82f);
                q(i,-5-n,1,n+2,sap?red:coal);p(i,-4,brass);
            }
            q(-8,-4,1,4,steel);q(-7,0,1,3,salt);jewel(6,-9,salt);
            if(sap){
                l(0,16,15,16,rust);q(14,6,3,11,brass);edge(13,4,5,2,oak,flax);
                int drop=2-int(std::fmod(4.f*time,12.f));
                o(15,drop,1,2,red);p(15,drop+1,salt);
            }else{edge(-4,-11,8,15,paper,salt);textRows(-3,1,6,4,ink);q(-4,-6,8,1,red);}
            break;}
        case P::Bed:{
            for(int d:{-1,1}){
                edge(19*d-1,-12,3,d>0?16:23,oak,flax);nut(d*19,d>0?5:12);
                q(d*19-2,-13,5,3,rust);
            }
            edge(-17,-4,35,4,rust,brass);edge(-17,0,35,4,silk,salt);
            o(-11,5,6,2,paper);q(-14,6,8,1,salt);
            edge(-6,-7,19,12,patina,steel);
            for(int j=0;j<5;j++){q(-5+j*4,-6,1,10,steel);p(-4+j*4,-8,paper);}
            q(-6,-4,19,1,flax);nut(-14,-3);nut(16,-3);
            edge(-26,-16,9,3,coal,steel);edge(-15,-16,10,3,coal,steel);
            break;}
        case P::Band:{
            circleRim(0,2,20,10,rust,dark);
            for(int j=-19;j<=19;j++){
                int b=-14+j*j/46;
                q(j,b,1,9,ink);q(j,b+1,1,7,silk);p(j,b+8,salt);
                if(j%3==0)p(j,b+2,red);
            }
            edge(-7,-12,15,9,oak,flax);q(-5,-10,11,5,rust);
            for(int i=-4;i<=4;i+=3)l(i,-10,i+1,-6,flax);
            l(-7,-10,-5,-12,paper);l(5,-5,7,-7,paper);
            tendril(2,-5,18,1,steel);o(6,12,3,2,red);p(5,13,salt);break;}
        case P::Shears:{
            for(int d:{-1,1}){
                circleRim(-15,7*d,7,5,brass,dark);
                for(int k=-10;k<=23;k++){
                    int h=-d*k/2;
                    q(k,h-1,1,3,k<0?rust:steel);p(k,h+d,k<0?flax:salt);
                    if(k>=0&&k<16)q(k,h-2*d,1,2,patina);
                }
                l(9,-4*d,13,-6*d,ink);
            }
            nut(0,0);stamp(16,1);break;}
        case P::Block:{
            edge(-22,-10,32,18,oak,rust);edge(-19,-8,27,14,dark,steel);
            for(int i=0;i<4;i++){int a=-16+i*6;edge(a,-6,4,10,i%2?steel:patina,salt);q(a+1,-4,2,5,ink);}
            edge(-4,-12,24,24,patina,steel);edge(-2,-10,20,20,coal,flax);
            if(page==31){
                for(int d:{-1,1}){l(3,6*d,3,0,brass);l(0,5*d,6,-4*d,paper);}
                l(1,0,6,0,salt);l(13,6,13,-7,salt);l(8,-2,16,0,flax);p(9,5,paper);p(10,3,paper);
            }else{
                l(1,6,3,4,flax);l(1,1,3,1,paper);l(3,1,3,-5,salt);l(3,-5,5,-3,salt);
                for(int i:{2,4,6})q(7,i,9,1,paper);
                q(11,2,1,6,salt);q(8,-7,1,8,paper);q(14,-7,1,8,paper);
                for(int i:{0,-2,-4})q(8,i,7,1,flax);
                p(13,-7,salt);
            }
            if(page==61)nut(8,14);
            else if(page==30)stamp(-13,9);
            else for(int i=0;i<7;i++)p(-15+i*2,-12+int(hash(page,i)%3),red);
            break;}
        case P::Wax:{
            edge(-20,-9,36,18,paper,salt);textRows(-18,5,25,4,ink);
            q(-21,-3,38,3,red);l(-14,-8,-10,-2,rust);l(-12,8,-7,4,rust);
            for(int j=0;j<13;j++)o(8+int(std::cos(.48f*j)*9),int(std::sin(.48f*j)*10),3,3,ink);
            circleRim(8,0,10,10,red,rust);o(8,0,7,7,red);
            for(int j=0;j<3;j++)for(int k=0;k<15;k++){
                int a=8+int((3+j*2)*std::cos(.33f*k)),b=int((4+j*2)*std::sin(.33f*k));
                p(a,b,j%2==1?ink:brass);
            }
            if(page==107){for(int i=0;i<10;i++)q(13+i,9-i,2,8,dark);}
            else for(int i=0;i<14;i++)p(2+int(hash(i,30)%14),-7+int(hash(i,21)%14),salt);
            break;}
        case P::Arrow:{
            edge(-24,-14,11,27,oak,flax);
            for(int i=0;i<7;i++)q(-22+int(hash(3,i)%9),-12+i*3,1,5,rust);
            for(int i=-18;i<25;i++){
                int b=i/3;
                q(i,b-1,1,3,i<-10?coal:oak);p(i,b,i<-10?steel:flax);
                if(i<-9)q(i,b-(i+18)/2,1,i+18,patina);
                if(i>=11&&i<22)for(int d:{-1,1}){
                    int n=(i%3==0?4:5)*d;
                    l(i,b+d,i+3,b+n,d==1?red:paper);p(i+3,b+n,salt);
                }
            }
            for(int i:{-9,-7,-5,7,9})q(i,i/3-1,1,4,brass);
            break;}
        case P::Lamp:{
            circleRim(0,10,6,6,brass,coal);
            int left=page==71?-7:-11;
            if(page!=71)edge(-10,-14,21,3,oak,brass);
            for(int d:{-1,1}){
                l(d*9,6,d*10,left,brass);l(d*10,5,d*11,left,rust);
                l(d*6,6,d*7,left,steel);
                o(d*5,-3,2,6,patina);p(d*6,-2,paper);
            }
            q(-4,left,9,3,rust);
            int n=left+4;
            if(page==63){
                l(-6,-7,6,3,steel);l(-6,-9,6,1,salt);l(-6,-8,6,2,glint);
                l(-24,-3,0,-3,brass);l(1,-3,10,14,brass);
            }else{
                o(0,n,4,4,red);o(0,n+1,2,4,glint);q(0,n,1,4,salt);
                l(1,n+2,int(std::sin(5.f*time)*2),n+6,brass);
            }
            edge(-12,5,25,2,rust,salt);
            for(int i=0;i<5;i++)q(-9+i,7+i,19-2*i,1,i%2?brass:rust);
            if(page==46)for(int j=-8;j<=8;j+=2)q(j,6,1,j%4==0?3:1,ink);
            else if(page==63)jewel(-5,1,salt);
            break;}
        case P::Wheel:{
            circleRim(-4,0,15,15,oak,dark);circleRim(-4,0,13,13,rust,coal);
            for(int k=0;k<12;k++){
                float a=.523599f*k;
                int u=-4+int(14*std::cos(a)),v=int(14*std::sin(a));
                l(-4,0,u,v,flax);l(-3,0,u+1,v,oak);p(u,v,steel);
            }
            circleRim(-4,0,5,5,rust,brass);nut(-4,0);
            for(int j=0;j<3;j++)q(14+4*j,-13,2+j,22,rust);
            for(int i=-11;i<7;i+=3)q(23,i,2,1,flax);
            break;}
        case P::Bellows:{
            for(int d:{-1,1})for(int i=-10;i<=23;i++){
                int b=(3+(i+10)/3)*d;
                if(i<15){q(i,d<0?b:0,1,std::abs(b),i%4==0?ink:red);p(i,b-2*d,flax);}
                q(i,b-1,1,3,oak);p(i,b+d,brass);
            }
            edge(-17,-2,6,5,patina,steel);edge(-26,-1,8,3,steel,salt);nut(-11,0);
            l(19,12,19,-12,steel);l(19,0,26,3,salt);
            circleRim(4,0,5,5,brass,oak);nut(4,0);break;}
        case P::Kettle:{
            circleRim(0,4,13,12,brass,dark);
            for(int i=0;i<=12;i++){
                int h=i/2; q(-12-i,-6+i-h/3,1,10-h,patina);p(-12-i,3+i-h-h/3,steel);
            }
            q(-25,5,6,3,silk);p(-24,3,salt);p(-22,4,paper);
            circleRim(14,-2,7,6,rust,coal);o(0,-5,16,10,dark);o(0,-5,15,9,rust);
            o(0,-3,14,7,brass);o(2,-5,11,7,oak);o(4,-3,9,6,rust);q(-13,-8,26,1,flax);
            q(-11,-2,2,3,salt);edge(-10,4,21,2,oak,flax);nut(0,8);
            for(int j=0;j<6;j++)p(-23+int(std::cos(j+time)*2),9+j,silk);
            break;}
        case P::Pedal:{
            edge(-21,-14,43,4,patina,steel);
            for(int d:{-1,1}){
                int a=d*11;edge(a-2,-10,5,19,oak,flax);
                edge(a-5,-7,11,18,rust,brass);q(a-4,3,9,6,coal);
                for(int j=0;j<5;j++)q(a-4,-5+2*j,9,1,steel);
                nut(a,6);q(a,-14,1,4,red);
            }
            edge(-4,-1,9,4,coal,brass);nut(0,1);break;}
        case P::Chest:{
            int h=page==84?4:10;
            edge(-21,-h,43,h*2,oak,flax);edge(-22,h-1,45,3,rust,brass);
            for(int d:{-1,1}){
                edge(d*15-1,-h,3,h*2+2,patina,steel);nut(d*15,1-h);nut(d*15,h-1);
            }
            edge(-5,-3,11,7,rust,brass);q(-3,-1,7,2,dark);q(-2,-2,5,1,steel);
            if(page==77)for(int i=-10;i<11;i+=2)q(i,-10,1,2+int(hash(9,i)%4),paper);
            if(page==55)for(int k=-1;k<2;k++)
                for(int i=0;i<4;i++)p(8+i,k*4,glint);
            break;}
        case P::Kite:{
            for(int i=-14;i<=14;i++){
                int w=i<4?(i+14):int((14-i)*1.8f);
                q(-w,i,1+w*2,1,i>4?silk:red);q(-w,i,w,1,i>4?rust:flax);
                p(-w,i,salt);p(w,i,oak);
            }
            l(0,-15,0,15,brass);l(-19,4,19,4,oak);nut(0,4);
            for(int d:{-1,1}){
                ribbon(d*16,3,17,d*2,red);o(7*d,7,3,2,ink);p(6*d,8,salt);
            }
            l(0,4,9,-17,salt);break;}
        case P::Cord:{
            for(int j=0;j<128;j++){
                float t=j*.049087f;
                int a=int(18*std::sin(t)),b=int(10*std::sin(2*t));
                C dye=page==62?(j<42?patina:j<84?red:brass):page==112?red:flax;
                o(a,b,2,2,dark);o(a,b,2,1,dye);p(a,b-1,rust);p(a,b+1,j%3?paper:oak);
            }
            for(int d:{-1,1}){
                l(d*13,6*d,d*24,6*d,brass);l(d*13,6*d+1,d*24,6*d+1,flax);
                q(d*22-1,6*d-1,3,4,ink);p(d*22,6*d,glint);
            }
            if(page==67)circleRim(0,4,5,6,brass,dark);
            if(page==112)edge(-3,-5,7,11,patina,steel);
            break;}
        case P::Hinge:{
            for(int d:{-1,1}){
                edge(d*12-8,-10,17,21,patina,steel);
                edge(d*12-7,-9,15,19,rust,brass);
                for(int h:{-5,5}){nut(d*16,h);nut(d*8,h);}
                l(d*9,0,d*15,0,oak);
            }
            for(int i=-2;i<=2;i++)edge(-3,5*i-2,7,5,(i&1)?patina:coal,steel);
            q(-2,13,5,2,brass);q(-2,-14,5,2,brass);break;}
        case P::Swallow:{
            for(int i=0;i<=20;i++){
                q(1-i,-3+i/3,1,3+i*2/5,steel);
                q(1-i,1-i/3,1,2+i/2,silk);p(1-i,2+i/6,salt);
            }
            for(int i=-12;i<=19;i++){
                int h=i<0?i+13:13-i*2/3;
                q(i,i/4-h/2,1,h,paper);p(i,i/4+h/2,salt);
                if(i<-2)p(i,i/4,ink);
            }
            l(-13,-2,-23,2,silk);l(-13,-4,-23,-10,silk);
            l(10,1,16,7,ink);p(13,5,coal);l(18,4,21,-11,brass);
            for(int i=0;i<13;i++)q(8+i,-8,1,2+i/3,red);
            q(16,-7,1,4,salt);break;}
        case P::Key:{
            circleRim(-14,0,10,9,brass,oak);circleRim(-14,0,7,6,flax,dark);
            q(-15,-8,3,17,brass);nut(-14,0);
            edge(-5,-2,27,5,rust,brass);
            for(int i=0;i<4;i++){
                int n=4+int(hash(i,page)%6);edge(6+4*i,-n,2,n-2,brass,salt);
            }
            if(page==78)q(10,-6,2,1,red);
            if(page==99){q(3,0,2,1,paper);q(7,0,2,1,paper);}
            if(page==117)for(int i=0;i<5;i++)circleRim(-21+i*5,7+i*2,3,2,brass,coal);
            break;}
        case P::Step:{
            for(int d:{-1,1}){
                int a=d*12;
                for(int i=-9;i<=9;i++){
                    int b=d*4+6-std::abs(i)*std::abs(i)/8;
                    q(a+i,b-4,1,6,oak);q(a+i,b-2,1,4,flax);p(a+i,b+2,salt);
                    if(std::abs(i)>6)q(a+i,d*4-9,1,6,rust);
                }
                for(int j:{-8,8}){nut(a+j,d*4-8);q(a+j,d*4-4,2,1,salt);}
                q(a+4,d*4+2,3,6,dark);p(a+4,d*4+2,red);
            }
            break;}
        case P::Whistle:{
            if(page==7){fork();break;}
            circleRim(-7,0,12,11,brass,rust);circleRim(-17,-5,6,5,brass,dark);
            edge(-6,-4,27,11,patina,steel);edge(20,-3,5,9,rust,brass);
            o(-6,0,8,8,brass);o(-5,0,6,6,ink);o(-5,1,4,4,coal);
            q(6,1,7,4,dark);q(5,-2,12,2,steel);
            l(7,2,12,5,salt);l(11,3,9,1,steel);jewel(8,3,salt);break;}
        case P::Skiff:{
            for(int j=0;j<=9;j++){
                int n=15+j;
                q(-n,j-12,2*n+1,1,j%3?oak:rust);p(-n,j-12,flax);
                if(j>4){p(n,j-12,brass);p(1-n,j-12,salt);}
            }
            edge(-25,-4,51,2,rust,salt);
            for(int i=-13;i<18;i+=6){p(i,-6,salt);q(i,-10,1,5,flax);}
            if(page==102){edge(-8,-2,17,12,paper,salt);textRows(-6,7,12,3,ink);stamp(9,4);}
            else{nut(-19,-2);l(-19,-2,-12,15,paper);q(7,-1,2,6,oak);q(16,-1,2,6,oak);}
            for(int i=-12;i<16;i+=8)q(i,-15,5,1,patina);
            break;}
        case P::Abacus:{
            edge(-23,-13,47,27,oak,brass);edge(-21,-11,43,23,dark,rust);
            for(int i=-4;i<=4;i++){
                int a=4*i;
                q(a,-10,1,21,steel);
                for(int j=0;j<5;j++){
                    if(i==4&&page==100&&j==4)continue;
                    int h=j<4?-9+j*3+int((hash(i,page)%5)<=unsigned(j))*3:7+i%2*2;
                    q(a-1,h,3,2,(i+j)%2?brass:red);p(a,h+1,salt);
                }
            }
            q(-21,5,43,1,rust);nut(21,5);nut(-21,5);break;}
        case P::Scales:{
            edge(-1,-13,3,26,rust,brass);edge(-9,-15,19,3,oak,brass);
            for(int d:{-1,1}){
                int a=d*16,h=8+d*2;
                l(0,8,a,h,brass);l(0,7,a,h-1,rust);nut(a,h);
                l(a,h-1,a-8,h-14,salt);l(a,h-1,a+8,h-14,paper);
                for(int i=0;i<4;i++)q(a-8+i*2,h-15-i,17-4*i,1,i%2?rust:brass);
                if(d>0){q(a-4,h-13,7,2,red);q(a-2,h-10,6,1,flax);}
            }
            circleRim(0,8,4,4,brass,ink);nut(0,8);nut(-3,-3);nut(-4,-10);break;}
        case P::Gear:{
            toothwheel(-8,1,11,13,time*.16f,page==109);
            toothwheel(11,-6,7,8,-time*.26f);
            toothwheel(10,10,5,6,-time*.35f);
            if(page==119){
                for(int k=0;k<4;k++){
                    int h=k==1?13:k==2?11:8;
                    edge(1+k*3,-2,2,h+1,steel,salt);p(2+k*3,3,ink);
                }
                edge(1,-8,11,7,rust,brass);nut(5,-5);l(0,-4,-4,2,steel);
            }else {q(-20,-14,6,3,brass);l(-18,-15,-17,-12,salt);}
            break;}
        case P::Chair:{
            edge(-11,-2,23,16,oak,flax);edge(-8,0,17,12,ink,rust);
            for(int j=-2;j<=2;j++){l(j*3,2,j*3,11,red);p(j*3,8,brass);}
            edge(-14,-6,29,5,red,flax);
            for(int d:{-1,1}){
                edge(11*d-1,-15,4,13,oak,flax);edge(13*d-2,-5,4,11,rust,brass);
                edge(13*d-4,4,9,3,oak,flax);nut(d*11,15);
                q(d*13-2,6,5,1,ink);p(d*13,5,salt);
            }
            break;}
        case P::Press:{
            for(int d:{-1,1}){
                edge(d*18-2,-14,5,26,patina,steel);nut(18*d,8);nut(18*d,-8);
            }
            edge(-23,-15,47,4,oak,brass);edge(-22,11,45,4,rust,brass);
            edge(-5,4,11,8,coal,steel);
            for(int j=5;j<12;j+=2)l(-5,j,5,j+2,brass);
            edge(-14,1,29,4,rust,flax);
            if(page==118){
                for(int j=-3;j<=3;j++){
                    q(j*4-1,-3,3,4,patina);l(j*4-1,0,j*4,-6,salt);
                }
            }else {
                for(int j=-2;j<=2;j++){edge(j*5-1,-4,4,5,steel,salt);p(j*5+1,-3,ink);}
                p(-6,-4,red);
            }
            q(-13,-10,27,3,paper);textRows(-9,-9,20,1,ink);toothwheel(20,9,4,6,time*.2f);
            break;}
        case P::Count:break;
        }
        if(shade){
            reveal();
            for(int k=0;k<9;k++){
                int a=(k%2?1:-1)*(21+int(hash(k,page)%9u));
                int b=int(std::fmod(6.f*time+float(hash(page,k)%33u),33.f))-16;
                if(k%4==1&&b>=-14&&b<=14)jewel(a,b,steel);
                else p(a,b,k%3?steel:salt);
            }
        }
    }
};
