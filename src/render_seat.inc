    void pinnacle(int u,int v,int len,int dir,int width,C c)const{
        // Two perspectives on the drowned court. In one, the marble
        // spires descend from the cornice. In the other, the same
        // openings carry an upright assembly of windows in the mist.
        if(!on(u,width*2))return;
        Scrawl f=frame(u,v);
        C rim=mix(c,opal,.42f);
        for(int i=0;i<len;i++){
            float a=i/float(len);
            int w=std::max(1,int((1-std::max(.0f,(a-.61f)/.39f))*width));
            if(a>.28f&&a<.36f)w+=width/5;
            C face=(i%24==2&&a<.6f)?mix(c,shadow,.25f):c;
            f.b(-w,i*dir,w*2+1,1,shadow);
            f.b(-w+1,i*dir,w*13/8,1,face);
            if(a>=.6f&&w>1)f.b(-w/2,i*dir,w/2,1,rim);
            f.p(-w,i*dir,rim);
        }
        for(int i=0;i<3;i++)f.b(-width-5,(int(len*.59f)-i*6)*dir,2*width+11,4,i?c:rim);
        for(int i=-1;i<2;i++){
            int a=i*width/2;
            for(int k=0;k<width/4;k++){
                int h=int(len*.32f)-2*std::abs(k-width/8);
                int y0=dir>0?len/5:-(len/5+h);
                f.b(a-width/8+k,y0,1,h,shadow);
                f.b(a-width/8+k,y0+3,1,h-7,(i==0||free)?rim:0x272640);
            }
            if(lit)f.gleam(a,int(len*.36f)*dir,24,rim,.18f);
        }
        f.oval(0,len*dir,4,4,shadow);f.oval(0,len*dir,2,2,opal);
        f.seg(0,len*dir,0,(len+17)*dir,rim);
    }
    void inverted(){
        int u=330,v=174;
        C marble=soul?0x394870:0x593955,trim=soul?0x75b2ae:0xba7f57;
        int dir=soul?-1:1;
        gleam(312,v,194,soul?0x93dbe5:0xe98163,.34f);
        for(int i=0;i<11;i++){
            int a=37+i*57,h=172+int(hash(i,565)%131);
            pinnacle(a,soul?346:3,h,dir,26,marble);
            int b0=soul?9:376;
            pinnacle(a+10,b0,h*3/4,-dir,31,mix(marble,shadow,.18f));
        }
        screen(0,-26,639,460,mix(shadow,undertone,.38f),.58f);
        // A regent's chair on the wrong side of gravity. Its circlet
        // mends only in the reflection. All seven points carry a lamp.
        for(int i:{-1,1}){
            int a=u+i*194;
            pinnacle(a,soul?370:-16,219,dir,37,marble);
            int q=u+i*131;
            pinnacle(q,soul?363:-9,136,dir,29,mix(marble,shadow,.16f));
            for(int k=0;k<4;k++){
                int l=q+k*14*i;
                seg(l,soul?360:-9,u+i*55,v+dir*22,shadow,4);
                seg(l,soul?360:-9,u+i*55,v+dir*22,k%3?0x635469:trim);
            }
        }
        rose(u,v,115,free||soul);
        nimbus(u,v,121,121,trim,3);
        nimbus(u,v,127,127,0x755369);
        for(int i=0;i<36;i++){
            float a=i*.17453293f;
            int l=u+int(131*std::cos(a)),n=v+int(131*std::sin(a));
            oval(l,n,i%3==0?5:3,i%3==0?5:3,shadow);
            p(l,n,trim);
        }
        screen(131,0,388,370,shadow,.22f);
        Scrawl f=frame(u,v);
        auto level=[&](int h){return dir*h;};
        for(int i=0;i<7;i++){
            int a=(i-3)*17,h=74+std::abs(i-3)*5-(i%2)*20;
            f.seg(a,level(-54),a,level(h),shadow,17);
            f.seg(a,level(-54),a,level(h),marble,12);
            f.seg(a-5,level(-52),a-5,level(h),trim,2);
            f.oval(a,level(h),7,7,shadow);f.oval(a,level(h),5,5,trim);
            if(lit||free||i==3){
                f.oval(a,level(h),3,3,opal);
                f.gleam(a,level(h),19,opal,.24f);
            }
        }
        for(int i=-3;i<=3;i++)f.seg(-66,level(-44+i),66,level(-44+i),std::abs(i)==3?trim:shadow,2);
        for(int k:{-1,1}){
            int a=56*k;
            f.seg(a,level(-41),a,level(-5),shadow,12);
            f.seg(a-3,level(-41),a-3,level(-6),trim,3);
            f.oval(a,level(-2),12,12,shadow);f.oval(a,level(-2),9,9,trim);
            f.oval(a,level(-2),6,6,marble);f.oval(a-1,level(-2),3,3,trim);
            f.seg(46*k,level(-48),59*k,level(-109),shadow,11);
            f.seg(46*k,level(-48),59*k,level(-109),trim,3);
        }
        for(int k=-2;k<=2;k++){
            int a=16*k;
            int h=28+8*std::abs(k)+(k==0?13:0);
            fill(0xb28156,{{u+a-13,v+dir*7},{u+a-5,v+dir*22},{u+a,v+dir*h},{u+a+13,v+dir*7}});
            oval(u+a,v+dir*h,3,3,opal);
        }
        b(u-46,v+dir*7-2,93,5,trim);oval(u,v+dir*13,6,7,soul?0x66d6e3:0xdb645b);
        gleam(u,v+dir*14,39,opal,.23f);
        shafts(248,102,342,70,opal,.118f);
        // A chalk arrow towards the shaft has no last stroke in Matter.
        for(int i=0;i<3;i++){
            int l=484-68*i;
            seg(l,288,l-33,288,0xb6afa2,2);
            if(i<2||soul)pen(0xb6afa2,{{l-26,281},{l-34,288},{l-26,296}},2);
        }
    }
