// High vaults lit by lamps in Matter and by the old trial lights in Spirit.
// Architectural silhouettes stay fixed to the traversable gallery.
struct WestArt:BenchArt {
    int cx,cy;
    C base,wall,trim,beam,floor,fire,mist,dusk,wood;
    WestArt(Renderer& rr,const Game& game):BenchArt(rr,game),cx(int(g.cameraX)),cy(int(g.cameraY)){
        bool z=g.spirit;
        base=z?0x0a1325:0x180f21;wall=z?0x1d2b49:0x312636;
        trim=z?0x375d7e:0x614044;beam=z?0x101a36:0x25192a;
        floor=z?0x405886:0x744646;fire=z?0x70ecdf:0xffb45b;
        mist=z?0xabcde7:0xeab882;dusk=z?0x293c5b:0x412738;wood=z?0x203951:0x673a36;
        key=fire;bright=mist;shade=beam;
    }
    bool done(int flag)const{return west::has(g,flag);}
    bool seen(int x,int pad=96)const{return x>-pad&&x<ScreenW+pad;}
    int X(int col)const{return col*16+8-cx;}
    int Y(int row)const{return row*16-cy;}
    void lantern(int x,int y,int len,bool on=true){
        if(!seen(x))return;
        int h=x+(g.reducedMotion?0:int(std::cos(t*1.7f+(x+cx)*.021f)*2));
        ln(x,y-len,h,y-9,trim);ln(x+1,y-len,h+1,y-9,base);
        box(h-5,y-11,11,2,trim);box(h-3,y-9,7,11,base);box(h-5,y,11,2,base);
        box(h-2,y-8,5,7,on?fire:wall);box(h,y-7,1,4,on?White:floor);
        if(!on)return;
        r.glow(h,y-4,48,fire,.2f);r.glow(h,y-4,19,fire,.53f);
        r.pixel(h+1,y-6,White);
    }
    void arch(int x,int y,int radius,int height){
        if(!seen(x,radius+32))return;
        int b=y-height+radius;
        for(int n:{12,10,8,6,3,1,0}){
            C c=n==12?base:n==10?trim:n==8?beam:n==6?wall:n==3?trim:n==1?0x091524:base;
            r.circle(x,b,radius+n,c);
            box(x-radius-n,b,2*(radius+n)+1,y-b,c);
        }
        for(int j=0;j<=17;j++){
            float a=.1848f*j;
            int u=int(std::cos(a)*radius),v=int(std::sin(a)*radius);
            ln(x+u,b-v,x+int(std::cos(a)*(radius+11)),b-int(std::sin(a)*(radius+11)),beam);
        }
        for(int d:{-1,1}){
            int a=x+d*(radius+8);
            box(a-4,b,9,y-b,wall);box(a-4,b,2,y-b,trim);box(a+3,b,2,y-b,base);
            for(int k=b;k<y;k+=23){box(a-5,k,10,3,beam);ln(a-5,k+3,a+4,k+3,trim);}
            box(a-8,b,16,5,trim);box(a-10,b+4,21,2,base);
        }
    }
    void pane(int x,int y,int radius,int h,int seed){
        if(!seen(x,125))return;
        arch(x,y,radius,h);
        int a=y-h,b=a+radius;
        for(int j=1;j<h-4;j++){
            int u=radius-2;
            if(j<radius)u=std::max(0,int(std::sqrt(float(radius*radius-(j-radius)*(j-radius))))-2);
            float ph=float(j)/h;
            C sky=mix(g.spirit?0x365174:0x78404a,g.spirit?0x6ebece:0xd08e61,ph);
            if(j>h*3/5)sky=mix(sky,wall,2.18f*(ph-.6f));
            box(x-u,a+j,u*2+1,1,sky);
        }
        r.glow(x,b,75,fire,.15f);
        for(int j=0;j<11;j++){
            int v=x-radius+4+j*(radius*2-9)/10;
            int length=13+int(hash(seed,j)%32);
            int rj=std::min(5,radius/6);
            box(v-rj,y-length,2*rj,length-4,wall);
            for(int k=1;k<=rj;k++)box(v-rj+k,y-length-2*k,2*rj+1-2*k,2,wall);
            for(int k=1;k<length/9;k++)if(hash(v+cx,k)%4==1)r.pixel(v,y-k*8,fire);
            if(j%4==1)ln(v,y-length-19,v,y-length,beam);
        }
        for(int d:{-1,0,1})box(x+radius*d/2-1,b-2,3,h-radius,beam);
        for(int j=b+12;j<y;j+=28)box(x-radius,j,2*radius+1,3,beam);
        for(int d:{-1,1}){
            ln(x,b+14,x+d*(radius-2),b,beam);ln(x,b-10,x+d*radius/2,b,beam);
            ln(x,b+8,x+d*radius/2,b,beam);
        }
        gem(x,b-1,6,beam);gem(x,b-1,3,fire);
        box(x-radius-5,y-4,2*radius+11,5,trim);
        if(!g.reducedMotion)for(int i=0;i<13;i++){
            int y1=(i*913+int(t*(7+i%4)))%(h-32);
            int x1=(i*127+int(std::sin(t+i)*4))%(radius*2-10)-radius+5;
            r.pixel(x+x1,a+25+y1,mist);
        }
    }
    void brace(int x,int y,int u,int v,int n){
        int a=std::abs(x-u)<std::abs(y-v);
        for(int i=-n;i<=n;i++){
            C c=i==-n?trim:i==n?base:i==1?wall:beam;
            ln(x+i*a,y+i*(1-a),u+i*a,v+i*(1-a),c);
        }
        for(int i=0;i<6;i++){
            int px=x+i*(u-x)/5,py=y+i*(v-y)/5;
            r.circle(px,py,2,base);r.pixel(px,py,floor);
        }
    }
    void rail(int left,int right,int y){
        box(left,y-25,right-left,3,base);box(left,y-26,right-left,1,trim);
        for(int j=left;j<right;j+=22){box(j-1,y-24,3,26,beam);ln(j-1,y-23,j-1,y,trim);}
    }
    void pulley(int x,int y,int d,float angle,C c){
        r.circle(x,y,d+3,base);r.circle(x,y,d+2,c);r.circle(x,y,d,beam);
        r.circle(x,y,d-3,base);
        for(int i=0;i<10;i++){
            float a=angle+i*.62832f;int u=int(std::cos(a)*d),v=int(std::sin(a)*d);
            ln(x,y,x+u,y+v,wall);ln(x+1,y,x+u+1,y+v,c);
            box(x+u-1,y+v-1,3,3,trim);
        }
        r.circle(x,y,6,base);r.circle(x,y,4,c);r.circle(x,y,2,beam);
    }
#include "render_headland.inc"
    void theatre(){
        if(g.roomId!=west::room)return;
        int y=Y(32);
        box(0,0,ScreenW,ScreenH,base);
        for(int j=cy/12;j<(cy+ScreenH)/12+2;j++)for(int i=cx/32-1;i<(cx+ScreenW)/32+2;i++){
            int x=i*32-cx+(j%2)*16,b=j*12-cy;
            C c=mix(base,wall,.36f+.08f*(hash(i,j)%7));
            box(x,b,31,11,c);box(x,b,31,1,mix(c,trim,.16f));box(x+1+int(hash(j,i)%17),b+4,6,1,beam);
        }
        for(int k=0;k<5;k++)pane(X(6+k*6),y-64,31,153+(k%2)*23,k);
        if(seen(X(35))){
            int x=X(35);
            brace(x-54,y-256,x+48,y-256,5);
            for(int k=0;k<61;k++){
                int h=153-std::abs(k-30)/2+int(5*std::cos(k*.22f));
                box(x-30+k,y-248,1,h,mix(g.spirit?0x2d4866:0x832636,wall,.25f+.13f*(k%5)));
                r.pixel(x-30+k,y-249+h,mist);
            }
            gem(x,y-182,23,trim);gem(x,y-182,20,wall);
            box(x-3,y-200,7,36,light);box(x-14,y-186,29,7,light);
            lantern(x+27,y-69,184);
        }
        for(int i=0;i<4;i++)if(seen(X(9+6*i))){
            int x=X(9+6*i);
            lantern(x,y-75,132);
            brace(x-48,y-42,x+48,y-42,3);
            for(int k=0;k<8;k++){
                C glass=k%2?trim:0x36515b;
                int a=x-29+k*8,b=y-46-2*(k%3);
                box(a,b,5,y-45-b,glass);box(a+2,b-3,2,3,glass);
                r.pixel(a+1,b+1,mist);
            }
        }
        for(int k=0;k<3;k++){
            int x=X(14+8*k);
            for(int i=0;i<26;i++){
                int h=110+i/2+int(4*std::sin(i*.4f+t*.3f));
                int a=x-16+i;
                C cloth=g.spirit?0x383657:0x722c3e;
                box(a,y-135,1,h,mix(cloth,beam,(i%6)*.12f));
                r.pixel(a,y-138+h,trim);
            }
            ln(x-16,y-135,x+10,y-135,mist);
        }
        // West scaffold, skeins of chain and old counterweights.
        for(int k:{39,49,58,66,94,104,114,124}){
            int x=X(k),top=y-(k==49||k==58?350:258);
            brace(x,y,x,top-120,6);
            if(k!=66&&k!=124){
                brace(x,y-89,x+68,y-155,4);brace(x+60,y-152,x+136,y-69,3);
                brace(x,y-153,x+143,y-153,5);
            }
            if(seen(x)){
                pulley(x,top+71,18,0,floor);
                for(int d:{-1,1})for(int j=top+70;j<y-16;j+=6){
                    int a=x+d*19;ln(a,j,a,j+6,beam);box(a-1,j,3,3,j%4?trim:wall);
                }
                lantern(x+32,y-84,67);
            }
        }
        if(seen(X(80),370)){
            int a=X(80);
            arch(a,y+54,184,417);
            pane(a,y-116,107,188,7);
            r.blend(a-199,y-323,399,370,base,.30f);
            for(int i=-1;i<=1;i++){
                int c=a+167*i;
                brace(c,y-360,c,y-420,7);
                pulley(c,y-342,25+7*(1-std::abs(i)),0,floor);
                for(int j=y-342;j<y+61;j+=7){
                    box(c+18,j,2,7,beam);box(c+17,j,4,4,trim);
                }
            }
            for(int d:{-1,1}){
                int x=a+178*d;
                ln(x,y-186,a,y-32,trim);ln(x,y-183,a,y-29,beam);
                brace(x,y,x,y+218,7);
            }
            for(int i=0;i<2;i++){
                int x=X(72+i*16);
                box(x-12,y+48,3,240,wood);box(x+12,y+48,3,240,wood);
                for(int j=0;j<23;j++)box(x-12,y+56+j*10,24,2,trim);
            }
            if(done(west::Fitted)){
                brace(X(70),y+7,X(91),y+7,5);
                for(int j=0;j<8;j++)brace(X(70)+42*j,y+7+(j%2)*18,X(70)+42*(j+1),y+7+((j+1)%2)*18,2);
            }else if(!g.spirit)for(int d:{-1,1}){
                int x=a+162*d;
                brace(x,y,x-33*d,y-100,5);brace(x,y,x-4*d,y-100,4);
                for(int i=0;i<8;i++)ln(x-d*4,y-i*12,x-i*4*d,y-i*12,floor);
                lantern(x-23*d,y-14,80);
            }
        }
        // Three tall bays with strong vertical frame marks in the arena.
        for(int k=0;k<6;k++){
            int x=X(132+8*k);
            pane(x,y-21,47,k==2?268:194+26*(k%2),k+10);
            lantern(x-59,y-92,140);
            if(k<6)rail(x-63,x+64,y);
        }
        hubClock();headland();
        brace(X(127),y-246,X(174),y-246,6);
        for(int x=X(128);x<=X(173);x+=48)if(seen(x))box(x,y-248,4,4,trim);
        for(const auto& e:g.enemies)if(e.kind==west::guardian&&!e.dead){
            int x=int(e.x)-cx;
            for(int d:{-1,1}){
                int u=x+16*d;pulley(u,y-246,9,e.x/9,trim);
                ln(u,y-236,x+7*d,y-39,trim);ln(u+1,y-236,x+7*d+1,y-39,beam);
            }
        }
        if(ScreenH>Y(40)){
            int lower=Y(48);
            for(int k=0;k<10;k++){
                int x=X(46+8*k);
                if(k<3||k>6)arch(x,lower+2,41,108);
                if(k==4||k==5)continue;
                pipe(x-69,lower-61,x+69,lower-61,trim,5);
                pipe(x+6,lower-61,x+6,lower-32,trim,6);
                pulley(x+6,lower-46,14,.3f,wood);
                lantern(x-36,lower-32,86);
            }
            if(seen(X(81),170))for(int j=0;j<36;j++){
                int x=X(81)+(j*71%73)-42,b=lower+21-(j*19+int(t*19))%168;
                ln(x,b,x+2,b+5,mix(wall,fire,(j%7)*.056f));
            }
        }
        for(int i=0;i<132;i++){
            int x=(i*83-cx%1031+1031)%1031,y0=(i*137+cy*13+int(t*6))%559;
            r.pixel(x,y0,mix(base,fire,.12f+.11f*(i%4)));
        }
    }

    void passenger(int x,int y,int portrait,int scale,int sign=1){
        Figure p{r,x,y,scale,sign};
        if(portrait==2){
            p.person(17,t,true,false);
            p.patch(-6,13,10,5,0x7cabc2);p.patch(-5,17,9,1,0xb9f0db);
            p.patch(2,8,5,3,ice);p.pin(6,9,beam);p.pin(5,10,Teal);
            p.patch(-8,3,7,4,0x264662);p.patch(-7,5,7,2,0x51aab0);
            for(int i=0;i<10;i++)p.pin((i*13+9)%21-10,(i*9+int(t*8))%38,Teal);
        }else if(portrait==1){
            p.person(14,t,false,false);
            p.patch(-4,7,10,10,0xf4d7ae);p.patch(-4,7,2,9,0xbc946e);
            p.patch(-5,16,10,2,0x984132);
            p.patch(-6,28,11,3,0xfbd99f);p.patch(-6,31,9,1,0xd8be9f);
            p.patch(-4,32,6,1,0xfcd593);p.patch(-2,28,3,3,0x893b37);p.pin(-1,29,Gold);
            p.patch(5,9,4,6,0x9a7155);p.patch(6,10,3,5,0x64afa6);p.patch(6,15,2,1,Gold);
        }else{
            p.person(13,t,false,false);
            p.thread(-9,2,-13,34,0xdc9353);p.thread(-8,2,-12,34,wood);
            p.patch(-7,27,14,2,0x754639);p.patch(-5,29,9,2,0xa66342);
            p.patch(-8,27,17,1,Gold);p.patch(-8,15,4,3,0xf9b16a);
        }
    }
    void cot(int x,int y,int n,bool occupied){
        if(!seen(x,48))return;
        C cloth=g.spirit?0x44718a:0xa9493d,pillow=g.spirit?ice:0xe4c99f;
        for(int d:{-1,1}){
            box(x+18*d-1,y-17,3,14,base);r.circle(x+18*d,y-3,3,base);r.circle(x+18*d,y-3,2,trim);
            r.pixel(x+18*d,y-3,Gold);
            box(x+22*d,y-(d<0?24:19),2,d<0?20:11,0xb0794d);
            r.circle(x+22*d+1,y-(d<0?25:20),1,mist);
        }
        box(x-23,y-13,48,4,base);box(x-22,y-12,46,2,0xb37948);
        box(x-20,y-17,41,4,0x937e68);box(x-20,y-16,39,2,pillow);
        box(x-20,y-21,14,4,pillow);box(x-20,y-18,13,1,0x97746e);
        if(occupied){
            int k=int(std::sin(t*2+n)>.1f);
            r.circle(x-14,y-20-k,4,0x3b2227);box(x-14,y-23-k,6,5,0xc68662);
            box(x-12,y-22-k,3,1,base);box(x-9,y-20-k,3,2,0xefcea5);
            for(int i=-7;i<=19;i++){
                int d=4+int(1.8f*std::sin(i*.23f))+k;
                box(x+i,y-19-d,1,d+7,(i+8)%5==0?0x803740:cloth);
                if((i+7)%2==0)r.pixel(x+i,y-18-d,0xe89a74);
            }
        }else{
            box(x+3,y-20,15,7,cloth);box(x+3,y-18,14,1,pillow);
        }
        box(x+6,y-14,12,4,cloth);ln(x+6,y-11,x+16,y-11,0xdda678);
    }
    void paperBoat(int x,int y){
        for(int j=0;j<6;j++){box(x-12+j,y+j,24-2*j,1,j==1?trim:mist);box(x-5,y-j,7,1,Gold);}
        ln(x,y-12,x,y,base);ln(x+1,y-12,x+8,y-4,light);
    }
    void rooms(){
        if(g.roomId!=west::room)return;
        int y=Y(32);
        for(int i:{11,20,24,29}){
            int x=X(i);
            if(i==24||!done(west::Safe)||g.spirit)cot(x,y,i,!g.spirit&&i!=24);
            if(i==24){
                box(x-9,y-60,19,13,base);box(x-8,y-59,17,11,trim);txt(x-5,y-56,"17",light);
            }
        }
        if(!g.spirit&&done(west::Safe)){
            for(int x:{X(11),X(20),X(29)})if(seen(x)){
                box(x-10,y-3,24,2,wall);box(x+12,y-8,2,6,trim);r.circle(x+14,y-7,3,0x986144);
            }
        }
        if(g.spirit){
            for(int i=0;i<12;i++){
                int x=X(29)+i*23,b=Y(west::surface(29+23*i/16))-4-(i%2)*3;
                box(x,b,6,2,0x4f869c);r.pixel(x+5,b-1,ice);
            }
        }
        if(seen(X(150),408)){
            for(int i=0;i<12;i++){
                int x=X(132+3*i);
                box(x,y,46,3,base);box(x,y+3,46,1,trim);box(x+4,y+1,3,2,mist);
            }
            if(done(west::Cleared)){
                int x=X(154);box(x-32,y-7,71,7,base);pulley(x+18,y-10,7,.7f,trim);
                pulley(x-23,y-15,12,.65f,trim);brace(x-2,y-18,x+29,y-4,2);
                r.glow(x-11,y-12,21,fire,.16f);
            }
        }
        if(!g.spirit&&done(west::Safe)){
            float u=g.clinic.driving&&!g.reducedMotion?std::min(1.f,g.clinic.wheels/6.5f):1;
            int x=X(184),b=int(2*std::sin(t*2));
            if(u<1){
                int f=X(145)+int(u*(X(181)-X(145)));
                passenger(f-31,y,1,1);cot(f,y,2,true);
            }
            // Shallow-draft skiff and a lighted canvas canopy.
            int q=X(198);ln(x+58,y-6,q-17,y-1+b,trim);
            for(int k=0;k<17;k++)box(q-57+k,b+y-12+k,114-k*2,1,k%4==0?trim:wood);
            ln(q-55,b+y-11,q+52,b+y-11,Gold);
            box(q-26,y-44+b,2,33,wood);box(q+27,y-44+b,2,33,wood);
            for(int j=0;j<12;j++)box(q-35+j,y-39-j+b,70-2*j,1,j%2?0xbb8346:0xe7ad68);
            lantern(q+16,y-14+b,28);if(u>=1)cot(q-3,y-10+b,1,true);
            if(done(west::Farewell))paperBoat(q+48,y+b+2);
        }
    }
    void fixture(const Object& a,int x,int y){
        using namespace west;
        if(hidden(g,a.id))return;
        bool own=false;
        switch(a.id){
        case Hatch:case Back:{
            bool open=g.save.bell.fixed(bell::Drain);
            arch(x,y,17,48);
            for(int d:{-1,1})box(x+10*d,y-35,3,34,floor);
            for(int i=0;i<5;i++)box(x-9,y-4-7*i,19,3,open?trim:0x874837);
            if(!open){ln(x-14,y-36,x+15,y-3,edge);ln(x-14,y-4,x+15,y-37,edge);nut(x,y-20,Gold);}
            lantern(x-22,y-26,24);own=open;
            break;}
        case Nurse:passenger(x,y,1,1);break;
        case Last:passenger(x,y,5,1,-1);own=done(Farewell);break;
        case Bed:passenger(x+2,y-12,2,1);r.glow(x,y-35,43,Teal,.2f);own=done(Bedside);break;
        case Wall:{
            box(x-35,y-58,71,45,wall);
            for(int i=0;i<62;i++)r.pixel(x-31+i,y-58+(i%3),trim);
            for(int j=0;j<62;j++){
                int k=std::abs(31-j);
                int h=16+int(std::cos(j*.21f)*6)-k/3;
                box(x-31+j,y-31-h,1,h,trim);box(x-31+j,y-32-h,1,j%3+1,light);
            }
            ln(x-31,y-27,x+30,y-27,mist);ln(x-25,y-27,x-31,y-32,mist);
            ln(x+17,y-27,x+23,y-45,mist);ln(x+20,y-44,x+28,y-45,mist);
            for(int i:{-1,1}){box(x+7*i,y-30,2,9,mist);r.circle(x+7*i,y-32,2,mist);}
            own=done(Mural);break;}
        case Upper:case Catch:{
            own=done(a.id==Upper?Fitted:Released);
            for(int d:{-1,1}){
                box(x+18*d-2,y-32,5,32,wood);box(x+18*d,y-32,2,31,trim);
            }
            ln(x-18,y-8,x+18,y-24,light);pulley(x,y-23,16,own?.28f:.08f,own?0x64ac97:0xbf864a);
            if(a.id==Catch){
                for(int i=0;i<2;i++)box(x+25+i*4,y-27,2,9,0xea7762);
                shaftPin(x-22,y-6,own?x-28:x-10,y-19);
            }
            break;}
        case Spool:
            for(int d:{-1,1})ln(x+7*d,y-44,x+11*d,y-13,Teal);
            ln(x-10,y-13,x,y-9,ice);ln(x,y-9,x+10,y-13,ice);gem(x,y-10,4,Gold);
            own=done(Cut);break;
        case Lower:
            for(int i=0;i<3;i++){
                box(x-15+i*13,y-37,7,6,0x519eaa);
                for(int j=0;j<4;j++)box(x-15+i*13+2*j,y-40-j%2,1,7,ice);
            }
            gem(x+14,y-33,11,Teal);r.glow(x+13,y-33,17,Teal,.53f);own=done(Witness);break;
        case Stove:
            box(x-16,y-28,33,28,base);box(x-18,y-30,36,5,floor);box(x-12,y-22,24,17,wood);
            for(int i=0;i<5;i++){
                int h=9+int(4*std::sin(i*3+t*6));
                box(x-9+i*4,y-6-h,4,h,fire);box(x-9+i*4,y-7-h/2,3,h/2,White);
            }
            for(int i=0;i<6;i++)box(x-11+i*4,y-22,1,18,beam);
            r.glow(x,y-14,41,fire,.39f);own=done(Camp);break;
        case Siren:
            box(x-4,y-54,8,54,beam);box(x-1,y-57,2,55,mist);
            box(x-18,y-50,38,5,wood);
            for(int d:{-1,1})lantern(x+16*d,y-21,27,done(Safe)||(done(Cleared)&&d==1));
            nut(x,y-22,Gold);own=done(Safe);break;
        case west::Relief:case Ferry:
            box(x-3,y-33,6,32,wood);box(x-17,y-34,34,19,base);
            box(x-16,y-33,32,17,trim);
            if(a.id==Ferry){paperBoat(x,y-22);own=done(Safe);}
            else{
                for(int d:{-1,1}){ln(x+9*d,y-30,x+9*d,y-19,Gold);ln(x+9*d,y-19,x+4*d,y-23,Gold);}
                own=done(Fitted);
            }
            break;
        default:break;
        }
        int u=y-62+(g.reducedMotion?0:int(1.6f*std::sin(t*2.4f)));
        if(a.id==Bed||a.id==Wall)u-=10;
        if(a.id==Lower||a.id==Spool||a.id==Nurse||a.id==Last)u+=12;
        gem(x,u,5,base);gem(x,u,4,own?0x6da896:fire);gem(x,u,2,base);
        if(!own)r.pixel(x,u,White);
    }
    void shaftPin(int x,int y,int a,int b){ln(x,y,a,b,light);ln(x+1,y,a+1,b,edge);nut(a,b,Gold);}


    void dialogue(){
        using namespace west;
        auto a=speech(g);
        if(s.item==Upper&&done(Witness|Released)&&!done(Fitted)){
            frame(w(a.actor),tr("西渠   /   检修","GALLERY  /  REPAIR"));
            wrapLines(r,59,68,523,w(a.words),White,3,14);
            for(int i=0;i<2;i++){
                int x=239+i*162,y=178;
                C c=i==s.cursor?Gold:Muted;
                rim(x-73,y-66,146,133,i==s.cursor?c:line);
                C glow=i==s.cursor?Gold:Teal;
                r.glow(x,y,62,glow,.21f);
                centre(x,y-58,i==0?tr("西栏","WEST"):tr("东栏","EAST"),c);
                pulley(x,y,33,.62832f*s.val[i],i==s.cursor?0xbc8649:0x526471);
                int u=x+int(29*std::sin(s.val[i]*1.25664f)),v=y-int(29*std::cos(s.val[i]*1.25664f));
                shaftPin(x,y,u,v);r.circle(x,y,15,base);
                r.text(x-5,y-6,std::to_string(s.val[i]),c,2);
                centre(x,y+46,i==s.cursor?"-   S   /   W   +":"",White);
            }
            if(s.help)centre(320,256,tr("西爪的红漆在第二齿，东爪的手印停在第三齿。","West paint at 2. East handprints at 3."),Teal);
            else if(s.mark>0)centre(320,256,s.val[0]!=2?tr("西栏顶住了床架。","The west rail touches the bed."):tr("东栏还会夹住手。","The east rail still traps a hand."),0xf4956b);
            else centre(320,256,tr("A / D  选择轴      W / S  转动","A / D   PICK AXLE       W / S   TURN"),Muted);
            uiButton(55,289,244,25,tr("R  回想刻度      ESC  离开","R   RECALL       ESC   LEAVE"),false);
            uiButton(366,289,218,25,"E   "+w(a.next),true);return;
        }
        int x=44,y=184;
        r.blend(0,0,UiW,UiH,base,.32f);
        box(x+2,y+3,552,154,base);rim(x,y,552,153,g.spirit?Teal:edge);
        box(x+4,y+4,544,145,navy);box(x+8,y+8,111,137,wall);
        r.glow(x+63,y+79,55,fire,.2f);
        if(a.image==1||a.image==2||a.image==5)passenger(x+61,y+130,a.image,3);
        else if(a.image==4){
            pulley(x+61,y+72,37,.34f,trim);shaftPin(x+61,y+72,x+87,y+41);pulley(x+40,y+102,18,.3f,edge);
        }else{
            for(int i=0;i<86;i++){
                int h=22+int(13*std::sin(.12f*i)+9*std::cos(.18f*i));
                box(x+20+i,y+84-h,1,h,trim);box(x+20+i,y+84-h,1,2,mist);
            }
            ln(x+22,y+95,x+102,y+95,light);for(int j=32;j<100;j+=12)box(x+j,y+95,2,12,edge);
        }
        txt(x+134,y+15,w(a.actor),fire);
        txt(x+462,y+15,g.spirit?tr("灵界","SPIRIT"):tr("物质界","MATTER"),Muted);
        ln(x+132,y+35,x+529,y+35,line);
        wrapLines(r,x+134,y+46,398,w(a.words),White,4,15);
        uiButton(x+134,y+113,399,24,"E    "+w(a.next),true);
    }
};
