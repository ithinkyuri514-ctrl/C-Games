// Sets use the 480-column art grid. Water reflects the actual architecture,
// so the light of a moving window / boat is in the right channel.
struct Waterline:Scrawl {
    static constexpr C night=0x0b1020,deep=0x151935,gold=0xffc56b,
        honey=0xffedac,reed=0x116573,fog=0x75daca,aqua=0xc4ffeb;
    float t;
    int pan;
    Waterline(Renderer& surface,float clock,int shift=0):Scrawl{surface,0,0,2,1},t(clock),pan(shift){}
    void sky(C top,C bottom,int horizon,int sun,bool warm,bool storm=false){
        C sand=warm?0xff9a61:0x61baca;
        for(int row=0;row<=horizon;row++){
            float f=float(row)/horizon;
            b(0,row,480,1,mix(top,bottom,f*f*(3-2*f)));
            for(int xx=int(hash(0,row)%16);xx<480;xx+=19){
                unsigned k=hash(xx,row);
                if(k%3)b(xx,row,1+k%9,1,mix(top,bottom,f*f*(3-2*f)+(int(k%13)-6)*.0027f));
            }
        }
        int u=sun-pan/12,v=horizon-(storm?52:62);
        gleam(u,v,141,sand,.43f);
        gleam(u,v,87,warm?0xffbd72:0xacece2,.34f);
        if(!storm){
            for(int i=0;i<155;i++){
                unsigned h=hash(i,151);
                int a=(int(h%480)+480-(pan/17)%480)%480,e=int(hash(46,i)%(horizon-26))+2;
                if(i%29==0)star(a,e,1,mix(top,honey,.5f+.28f*std::sin(i+t)));
                else p(a,e,mix(top,aqua,.5f+.19f*std::sin(i+t)));
            }
            int radius=warm?31:24;
            oval(u,v,radius+1,radius+1,warm?0xffb566:0x91e4dd);
            oval(u,v,radius,radius,warm?0xffe29e:0xb3ebd5);
            oval(u-1,v-1,radius-2,radius-2,warm?0xffefc0:0xc9ffe7);
            if(!warm){
                for(int i=0;i<42;i++){
                    int a=int(hash(i,83)%37)-18,e=int(hash(i,390)%33)-16;
                    if(a*a+e*e<350)b(u+a,v+e,1+int(hash(i,36)%4),1,0xa9e5d8);
                }
            }
        }
        // A scattering of torn, layered stratus. Use the lighting rather
        // than pure grey as it approaches the bright part of the sky.
        for(int j=0;j<23;j++){
            unsigned h=hash(j,92);
            int xx=(int(h%674)+6740+int(t*(j%4+1)*.65f)-pan/9)%674-102;
            int yy=12+int(hash(j,39)%(horizon-27));
            float near=std::clamp(1.f-std::abs(xx-u)*.0045f,0.f,1.f);
            C shade=mix(top,bottom,.12f+float(yy)/horizon*.68f);
            C ray=mix(shade,warm?0xffc076:0x91d5e0,.21f+near*.47f);
            for(int k=0;k<8;k++){
                int a=xx+k*6+int(hash(k,j)%9), len=15+int(hash(j,k)%31);
                int lift=std::min(k,7-k)*2-1+int(hash(j,k+3)%5);
                b(a,yy-lift,len,lift+1,shade);
                b(a+len/4,yy,len,1,ray);
                if(k%3==0)b(a-14,yy-2,len/2,1,shade);
            }
            b(xx-16,yy+3,47,1,ray);
        }
        for(int j=0;j<2;j++){
            C ridge=mix(bottom,top,.34f+.15f*j);
            for(int a=0;a<480;a++){
                float q=float(a+pan/(9-j*2));
                int ofs=int(16*std::sin(q*.024f+2*j)+6*std::sin(q*.088f)+4*std::cos(q*.19f+j));
                int high=23+ofs-j*4+int(hash(a/3,6)%4);
                b(a,horizon-high,1,high,ridge);
            }
        }
        // Lift bridges in the distance, then the broken spires of Vesper.
        for(int j=0;j<2;j++){
            C lit=mix(bottom,top,.45f+j*.19f),shade=mix(lit,night,.21f);
            int y0=horizon-12+10*j;
            for(int i=-3;i<33;i++){
                unsigned h=hash(i+6,12+j);
                int a=i*21-(pan/(7-3*j))%21, wid=9+int(h%15);
                int btm=y0-5-int(hash(i,93)%18),high=7+int(h%16);
                if(i%6==0)high+=20;
                b(a,btm,wid,horizon-btm,shade);
                b(a+(a<u?wid-4:0),btm,4,horizon-btm,lit);
                if(i%4){
                    int spire=btm-high;
                    if(i%5==0){b(a+2,btm-12,wid-3,16,shade);btm-=12;spire=btm-high;}
                    fill(shade,{{a-2,btm},{a+wid/2-1,spire},{a+wid+1,btm}});
                    if(i%2==0)seg(a+wid/2,spire-7,a+wid/2,spire+8,shade);
                    if(i%5==0)oval(a+wid/2,btm+6,3,3,lit);
                }else{
                    for(int k=0;k<wid;k+=5)b(a+k,btm-2,3,4,shade);
                }
                for(int k=3;k<wid-1;k+=4)for(int l=3;l<12;l+=5)
                    if(hash(i+k,l)%6==0)b(a+k,btm+l,1,2,mix(shade,warm?gold:aqua,.47f));
            }
        }
        for(int row=0;row<36;row++)r.blend(0,2*(horizon-35+row),960,2,bottom,row*.012f);
    }
    void tower(int u,int v,int w,int h,C base,C lit,C lamp,bool ruined=false){
        int roof=v-h;
        C shadow=mix(base,night,.54f),edge=mix(base,lit,.42f);
        b(u-w,roof,2*w,h,base);b(u-w,roof,w/3,h,shadow);
        b(u+w*2/3,roof,w/3,h,edge);
        for(int i=1;i<h;i+=5){
            int shift=(i/5)%2*4;
            for(int j=-w+shift;j<w-3;j+=9)if(hash(i,j)%4==0)b(u+j,roof+i,4,1,edge);
        }
        for(int j:{roof,roof+h/3,v-9}){
            b(u-w-3,j,2*w+6,3,shadow);b(u-w-2,j,2*w+4,1,edge);
        }
        if(!ruined){
            fill(shadow,{{u-w-4,roof},{u-6,roof-w},{u,roof-3*w},{u+6,roof-w},{u+w+4,roof}});
            fill(base,{{u,roof-2*w},{u+w,roof-1},{u-4,roof-1}});
            seg(u+4,roof-w*2,u+w+1,roof-3,edge);
            seg(u,roof-4*w,u,roof-2*w,base);
            star(u,roof-3*w,2,lamp);
            for(int j=0;j<3;j++){
                int y1=roof-w-j*w/2;
                b(u-8+j*2,y1,16-j*4,2,shadow);
            }
        }else{
            for(int j=-w;j<w-2;j+=5){
                int a=int(hash(j,u)%8)+6;
                b(u+j,roof-a,4,a,base);
            }
            b(u-2,roof-4*w,2,5*w,shadow);
            for(int j=0;j<28;j++){
                int a=roof-4*w+int(std::sin(j*.23f+t*2)*1.5f);
                b(u+j,a,1,11-j/3,0x883742);
            }
        }
        for(int j=4;j<h-8;j+=17)for(int k=-w+5;k<w-2;k+=7){
            int a=roof+j;
            b(u+k-1,a,5,9,shadow);
            if((!ruined||j>18)&&hash(j,k)%4){
                b(u+k,a+2,3,5,lamp);b(u+k+1,a,1,7,lamp);
                b(u+k,a+4,3,1,base);gleam(u+k+1,a+4,9,lamp,.16f);
            }
        }
    }
    void water(int v,C top,C bottom,int sun,C sunTone,float speed=1)const{
        for(int row=v;row<270;row++){
            int j=row-v,off=int(t*speed*29);
            int wave=int((1.f+j*.08f)*std::sin(j*1.3f+t*speed*2));
            int y1=std::max(2,v-1-int(j*1.23f)+int(hash(j+off/9,75)%4));
            C base=mix(top,bottom,std::min(1.f,j/60.f));
            b(0,row,480,1,base);
            for(int col=0;col<480;){
                unsigned k=hash(col,j);
                int len=1+int(k%7)+j/21;
                int u=std::clamp(col+wave+int(k%3)-1,0,479);
                C above=r.pixels[y1*2*r.width+2*u];
                C ripple=mix(above,base,.39f+.28f*std::min(j,50)/50.f);
                float glow=1.f-std::abs(col-sun+wave*2)*1.f/(31+j);
                if(glow>0&&int((k+off/9)%5)==0)ripple=mix(ripple,sunTone,glow*.87f);
                b(col,row,len,1,ripple);col+=len;
            }
            if(j%2)for(int i=0;i<5;i++){
                int a=(int(hash(i,j)%540)+540+off/4+wave)%540-35;
                b(a,row,4+int(hash(j,i)%19),1,mix(base,sunTone,.24f));
            }
        }
    }
    void rain(float wind,bool warm=false)const{
        for(int j=0;j<323;j++){
            int x0=(int(hash(j,16)%580)+5800-int(t*wind*(6+j%5)))%580-40;
            int y0=(int(hash(j,109)%250)+int(t*(101+j%5*25)))%250-15;
            int dist=3+j%4;
            seg(x0,y0,x0-dist,y0+dist*2,warm?0xdf8963:j%3==0?0x467795:0x30516f);
        }
    }
    void seeds(int count,bool warm=false)const{
        for(int j=0;j<count;j++){
            int x0=(int(hash(j,41)%520)+int(t*(4+j%5))+5200-pan)%520-16;
            int y0=(int(hash(j,201)%250)+25000-int(t*(6+j%3)))%250+int(std::sin(j+t)*5);
            if(j%9==0)gleam(x0,y0,5,warm?gold:fog,.36f);
            b(x0,y0,1+j%2,1,warm?gold:j%4?aqua:fog);
        }
    }
    void post(int u,int v,int h,bool lit,bool warm)const{
        C shade=0x241b2c,mid=warm?0x6f3933:0x36354b,beam=warm?0xbe6242:0x5d5c66;
        b(u-6,v-h,13,h,night);b(u-5,v-h,10,h,mid);
        b(u-5,v-h,4,h,shade);b(u+4,v-h,1,h,beam);
        for(int j=0;j<6;j++)b(u-3+j,v-h+int(hash(u,j)%(h/2)),1,3+int(hash(j,u)%(h/2)),j%3?shade:beam);
        for(int j:{v-h+5,v-8}){
            b(u-7,j,15,6,night);b(u-6,j+1,13,2,beam);p(u+4,j+1,gold);
        }
        oval(u,v-h,6,2,beam);b(u-4,v-h,7,1,mid);
        if(lit){
            C core=warm?gold:aqua;
            b(u-4,v-h-16,9,15,shade);b(u-3,v-h-13,7,10,core);
            b(u-1,v-h-10,3,6,honey);b(u-5,v-h-15,11,2,night);
            b(u-3,v-h-7,7,1,mid);b(u-1,v-h-18,3,4,shade);
            gleam(u,v-h-8,23,core,.46f+.045f*std::sin(t*5));
        }
    }
    void dock(int start,int end,int v,int gap,bool lit,bool warm)const{
        C wood=warm?0x784544:0x353046,litEdge=warm?0xe18857:0x799aa0;
        int last=-999;
        for(int j=0;j<32;j++){
            int a=start+j*gap;
            if(a>end)break;
            if(a<-50||a>540)continue;
            seg(a,v+42,a+31,v+2,night,6);seg(a+1,v+42,a+32,v+4,wood,2);
            if(last>-110)for(int i=0;i<gap;i++){
                int h=int(13*std::sin(i*3.14159f/gap));
                b(last+i,v-23+h,1,2,night);p(last+i,v-24+h,wood);
            }
            post(a,v+44,76,lit&&j%2==0,warm);
            last=a;
        }
        b(start,v,end-start,14,night);
        b(start,v+7,end-start,2,wood);
        for(int j=start;j<end;j+=20){
            int high=int(hash(j,8)%2);
            b(j,v+high,19,5,wood);b(j,v+high,19,1,litEdge);
            p(j+3,v+high+2,night);p(j+16,v+high+2,night);
        }
    }
    void gulls(int u,int v,C c)const{
        for(int i=0;i<7;i++){
            int a=u+int(hash(7,i)%79)+int(t*3)%64,e=v+int(hash(43,i)%19);
            int y1=e+int(3*std::sin(3*t+i));
            pen(c,{{a-5,y1},{a-2,e-1},{a,e+1},{a+2,e-1},{a+5,y1}});
        }
    }
    void rushes(int v,C body,C edge,int density=30)const{
        for(int j=0;j<density;j++){
            int a=j%2?int(hash(2,j)%85):478-int(hash(3,j)%63);
            int h=int(hash(45,j)%44)+19,u=a+int(5*std::sin(t*1.4f+j))+h/6;
            pen(body,{{a,v},{a+h/11,v-h/2},{u,v-h}},2);
            seg(a,v-14,u-16,v-h*2/3,body,2);
            if(j%2){b(u-1,v-h,3,11,body);b(u+1,v-h,1,5,edge);}
            else seg(u,v-h,u+3,v-h-5,body);
        }
    }
};
