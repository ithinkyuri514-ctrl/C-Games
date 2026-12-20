    void glass(int u,int v,int w,int h,bool lit,bool tall=false){
        int top=v-h;
        C c=lit?lamp:mix(iron,roof,.36f);
        b(u-w-3,top,w*2+7,h+3,iron);
        oval(u,top,w+3,w+3,iron);
        oval(u,top,w+1,w+1,trim);
        b(u-w-1,top,w*2+3,h+1,plaster);
        oval(u,top,w,w,c);b(u-w,top,w*2+1,h,c);
        for(int i=0;i<h;i+=3)b(u-w,top+i,2*w+1,3,mix(c,iron,i*.56f/h));
        if(lit){
            gleam(u,top+3,29,lamp,.25f);
            b(u-2,top-w+3,4,h/2,amber);
            b(u-w+1,v-3,2*w-1,2,amber);
        }
        b(u,top-w+1,1,h+w,iron);b(u-w,top+1,2*w+1,2,iron);
        if(tall){
            b(u-w,top+h/2+2,2*w+1,2,iron);
            for(int d0:{-1,1})seg(u,top+1,u+d0*w,top+h/2,iron);
        }
        b(u-w-4,v,w*2+9,3,iron);b(u-w-4,v,w*2+9,1,trim);
    }
    // Curved courses of slate and their broken clay end caps.
    void tiles(int u,int v,int w,int h,C c,bool dormer=false){
        for(int row=0;row<h;row++){
            int a=w*row/h;
            int b0=a+int(float(a*a)/w*.15f);
            b(u-b0-3,v-h+row,2*b0+7,3,iron);
            b(u-b0,v-h+row,2*b0+1,1,mix(c,plaster,.37f));
            b(u,v-h+row,b0+1,1,mix(c,iron,.42f));
            if(row%6==4){
                b(u-b0,v-h+row,2*b0+1,1,mix(c,iron,.69f));
                for(int f=-b0;f<b0;f+=9){
                    b(u+f,v-h+row-1,6,1,mix(c,gleamEdge,.33f));
                    seg(u+f,v-h+row-2,u+f+1,v-h+row-5,mix(c,plaster,.8f));
                }
            }
        }
        int width0=w+w*15/100;
        for(int s:{-1,1}){
            pen(iron,{{u,v-h},{u+s*w/2,v-h/2-2},{u+s*width0,v-3},{u+s*(width0+4),v-7}},5);
            pen(s>0?trim:gleamEdge,{{u,v-h},{u+s*w/2,v-h/2-2},{u+s*width0,v-3},{u+s*(width0+4),v-7}});
            b(u+s*width0-1,v-7,3,5,trim);
        }
        b(u-width0,v-1,width0*2,6,iron);b(u-width0,v+1,width0*2,1,trim);
        for(int f=-width0+4;f<width0-2;f+=9)b(u+f,v+2,4,6,plaster);
        if(dormer){
            fill(plaster,{{u-15,v},{u,v-33},{u+15,v}});
            glass(u,v-3,5,10,true);
            pen(iron,{{u-19,v-9},{u,v-34},{u+19,v-9}},4);
            seg(u-17,v-12,u,v-35,gleamEdge);
        }
        b(u-2,v-h-7,5,11,iron);pin(u,v-h-6,2,false);
    }
    void wall(int u,int v,int w,int h,unsigned seed,bool brick=false){
        b(u-w-2,v-h,2*w+5,h,iron);
        for(int n=0;n<h;n+=11){
            int l=-w;
            for(int j=0;l<w;j++){
                unsigned q=hash(int(seed%357)+j,n);
                int width0=std::min(w-l,brick?13+int(q%14):42+int(q%23));
                C base=mix(plaster,iron,float(q%11)*.027f);
                b(u+l,v-n-10,width0-1,10,base);
                b(u+l,v-n-10,width0-1,1,mix(base,brick?gleamEdge:trim,.36f));
                int start=l+int(q%5);
                if(width0>10)b(u+start,v-n-4,width0/2,1,mix(base,trim,.43f));
                if(!brick&&j%2==1)p(u+l+2,v-n-6,iron);
                l+=width0;
            }
        }
        for(int d0:{-1,1}){
            int a=u+d0*(w-2);
            b(a-3,v-h,7,h,iron);b(a-3,v-h,2,h,trim);
            for(int j=0;j<h-11;j+=40){
                b(a-5,v-13-j,11,7,plaster);b(a-5,v-12-j,11,1,trim);
                p(a,v-j-9,gleamEdge);
            }
        }
    }
    // These buildings stand either in front of the horizon or on an
    // actual slope. Run stilts below the backdrop water line, even when
    // the camera looks down from a roof. The hanging quay uses chains.
    void trestle(int u,int v,int w,int depth=0){
        if(v>=550||!on(u,w+16))return;
        int foot=depth?depth:560;
        if(foot<=v)return;
        for(int s:{-1,1}){
            int a=u+(w-6)*s;
            b(a-5,v,11,foot-v,iron);b(a-4,v,5,foot-v,plaster);b(a-4,v,1,foot-v,trim);
            for(int j=v;j<foot;j+=58){
                plank(a-s*2,j+4,u-s*(w-7),j+52,4);
                b(a-7,j+6,15,5,iron);b(a-7,j+6,15,1,trim);
                b(a-7,j+11,15,2,plaster);
            }
        }
    }
    void wharfHouse(int u,int v,int w,int levels,int kind,bool lit){
        int h=levels*42;
        if(k!=1)trestle(u,v-4,w);
        wall(u,v,w,h,hash(u+cx,v+cy),kind==1);
        for(int j=0;j<levels;j++){
            int y0=v-42*j;
            plank(u-w-7,y0-1,u+w+7,y0-1,4);
            for(int side:{-1,1}){
                int a=u+(w-9)*side;
                seg(a,y0-40,u+side*6,y0-4,iron,4);
            }
            for(int a=-w+18;a<w-5;a+=25)
                glass(u+a,y0-10,6,16,lit&&((j+a+kind)%3!=0),true);
            if(j&&kind!=1){
                for(int a=-w;a<=w;a+=8)b(u+a,y0-15,2,14,iron);
                b(u-w-4,y0-15,w*2+9,3,iron);b(u-w-4,y0-16,w*2+9,1,trim);
            }
        }
        if(kind!=3)tiles(u,v-h-3,w+3,kind==2?68:39,roof,w>=33&&kind!=1);
        if(kind==1){
            b(u+w/2,v-h-50,11,38,plaster);b(u+w/2-3,v-h-51,17,4,iron);
            seg(u+w/2-2,v-h-52,u+w/2+12,v-h-52,trim);
        }
        if(kind==2)pennant(u,v-h-85,1,lamp,28);
        if(kind!=3)light(u-w-1,v-h+2,17,lit);
    }
    void crane(int u,int v,int d0,bool open,int size=1){
        int width0=108*size,top=v-133*size;
        trestle(u,v+48,23);
        plank(u-16,v+63,u,top,11);plank(u+17,v+69,u,top+7,9);
        for(int j=0;j<3*size;j++)plank(u-10,top+54+34*j,u+9,top+74+34*j,5);
        int tip=u+d0*width0;
        int y0=top+(open?-21:21);
        plank(u-d0*32,top+37,tip,y0,7,true);
        plank(u,top+99,u+d0*66,y0+15,7);
        rope(u,top-29,tip,y0,6,iron,3);
        seg(u,top-30,u+1,top+12,iron,4);
        pennant(u,top-30,-d0,roof,33,true);
        wheel(u,top+31,19,(open?1.8f:0),trim);
        wheel(tip,y0,9,.28f,gleamEdge);
        int endY=y0+(open?45:74);
        for(int a:{-6,6})seg(tip+a,y0+3,tip+a,endY,iron,2);
        pin(tip,endY,7,open);seg(tip,endY+5,tip,endY+16,trim,4);
        pen(gleamEdge,{{tip,endY+13},{tip+d0*3,endY+17},{tip+d0*7,endY+13}},2);
        if(open||soul){
            seg(tip-51,endY+39,tip,endY+15,trim);seg(tip+49,endY+39,tip,endY+15,trim);
            Shipyard(r,t).skiff(tip,endY+39,1,d0,false,false);
        }else{
            plank(tip-24,endY+12,tip+20,endY+12,4);light(tip,endY+15,13,false);
        }
        light(u-16,top+49,28,true);
    }
    void mill(int u,int v,int d0,bool turning,int stage){
        int a=u+57*d0,y0=v-76;
        wharfHouse(u-d0*36,v+45,51,3,1,true);
        plank(u-86*d0,y0-38,u+132*d0,y0-38,11);
        for(int j=0;j<=6;j++){
            int n=u+(j*31-72)*d0;
            b(n-3,y0-47,7,16,iron);b(n-2,y0-48,4,17,trim);
        }
        int e=turning?y0-86:y0-52;
        wall(a,e+12,19,30,hash(stage,33));pin(a,e-7,6,turning);
        if(turning){
            for(int i=0;i<29;i++){
                C c=i%4==0?lamp:soul?0x318aaf:0x458997;
                int x0=a+d0*(30+i),h=147-int(hash(i,stage)%33);
                int cy0=y0-40;
                b(x0,cy0,1,h,mix(c,iron,.33f));
                int s=(int(t*124)+int(hash(i,stage)%h))%h;
                b(x0,cy0+s,1,h/6,mix(c,0xddffea,.37f));
                b(x0+i/3,cy0+h+4+int(4*std::sin(t*3+i)),2,2,c);
            }
        }
        wheel(a,y0+28,61,turning?t*1.48f*d0:.56f,trim,12,true);
        wheel(u-4*d0,y0+41,18,turning?-t*3.7f*d0:.11f,gleamEdge,6);
        plank(a-58,y0+137,a,y0+28,8);plank(a+56,y0+137,a,y0+28,8);
        pin(a,y0+28,9,true);
    }
    void canvas(int u,int v,int w,C dye,int d0,int drop){
        C pale=mix(dye,0xffd892,.65f);
        int rim=w*2/3;
        plank(u,v-46,u,v+drop,6);plank(u-rim,v-9,u-rim,v+drop,4);plank(u+rim,v-9,u+rim,v+drop,4);
        for(int j=-w;j<=w;j++){
            int depth=std::abs(j)*31/w,extra=6*int(std::sin((w+j)*.207f)*.5f+.5f);
            int start=v-35+depth;
            C color=((j+w)/15)%2?dye:pale;
            b(u+j,start,1,v-start+2,mix(color,iron,float(depth)*.011f));
            b(u+j,v,1,4+extra,mix(color,iron,.42f));
            p(u+j,start,gleamEdge);p(u+j,v+extra+3,gleamEdge);
        }
        pennant(u,v-46,d0,lamp,22);
    }
    void reedStall(int u,int v,int length,bool on0){
        int h=length==0?31:length==1?57:86;
        for(int j=0;j<7;j++){
            int a=u-33+j*10,level=h-std::abs(3-j)*4;
            b(a-4,v-46-level,9,level+43,iron);
            b(a-3,v-45-level,7,level+42,mix(trim,0xdb9852,.44f));
            b(a-2,v-44-level,2,level+38,gleamEdge);
            b(a-3,v-42-level,7,4,iron);
            b(a-3,v-37-level,7,1,on0?amber:trim);
            for(int y0=0;y0<level;y0+=17)b(a-3,v-25-y0,7,2,plaster);
            if(on0){
                int q=(int(t*28)+j*11)%40;
                int y0=v-49-level-q;
                if(j%3)star(a+int(3*std::cos(t+j)),y0,1,mix(lamp,iron,q*.02f));
                gleam(a,v-41-level,20,lamp,.21f);
            }
        }
        canvas(u,v-28,68,on0?0x25a28b:0xa43749,-1,67);
        for(int i=0;i<5;i++){
            b(u-45+i*20,v-8,17,21,plaster);
            b(u-45+i*20,v-9,18,2,trim);
            for(int j=0;j<7;j++)oval(u+i*20-41+int(hash(i,j)%13),v-9-int(hash(j,i)%5),2,2,(i+j)%3?0xb94727:0xe79840);
        }
        light(u+37,v-22,8,true);
    }
    void beacon(int u,int v,int height,bool on0,bool fallen=false){
        int top=v-height;
        trestle(u,v,45);
        for(int dy=0;dy<height;dy++){
            int w=20+24*dy/height;
            C a=dy%10<1?iron:(dy/30)%2?plaster:mix(roof,0xddb483,.26f);
            b(u-w,top+dy,2*w+1,1,a);
            b(u+3,top+dy,w-3,1,mix(a,iron,.42f));
            if(dy%10==0)b(u-w-1,top+dy,2*w+3,2,iron);
            if(dy%4)b(u-w+1,top+dy,1,1,trim);
        }
        for(int j=1;j<height/47;j++)glass(u-3,top+j*45,5,14,on0);
        for(int j=-2;j<=2;j++)b(u+14*j-1,top-14,3,14,iron);
        plank(u-32,top,u+32,top,4,true);
        if(fallen){
            seg(u-26,top-8,u+17,top-19,iron,5);light(u-27,top,27,false);return;
        }
        b(u-19,top-43,39,40,iron);
        b(u-15,top-41,31,34,on0?lamp:plaster);
        if(on0){
            b(u-9,top-37,16,27,0xffffdc);gleam(u,top-23,82,lamp,.59f);
        }
        for(int i=-2;i<=2;i++)b(u+i*8-1,top-43,2,40,iron);
        b(u-23,top-24,48,2,iron);
        tiles(u,top-47,23,38,roof);
        pennant(u,top-110,1,lamp,26);b(u-1,top-108,2,20,iron);
    }
    void kiln(int u,int v,bool burning,int stage){
        C heat=soul?0x31a0c2:0xd94123,flame=soul?0xc9ffff:0xffeca0;
        trestle(u,v,42);
        wall(u-29,v-38,14,132,8,true);
        wall(u+24,v-41,12,180,7,true);
        for(int i=0;i<3;i++){
            plank(u-48,v-155+i*9,u-11,v-155+i*9,3);
            plank(u+8,v-204+i*9,u+40,v-204+i*9,3);
        }
        for(int j=0;j<120;j++){
            int w=49+int(std::sin(j*.032f)*33)-std::abs(j-78)/3;
            b(u-w-2,v-120+j,2*w+4,1,iron);
            int start=-w;
            while(start<w){
                unsigned a=hash(j/8+stage,start+w);
                int len=std::min(w-start,10+int(a%21));
                C brick=mix(roof,iron,.26f+.035f*(a%10));
                if(j%8)b(u+start,v-120+j,len-1,1,brick);
                start+=len;
            }
        }
        oval(u,v-36,32,38,iron);b(u-32,v-36,65,40,iron);
        if(burning||stage==0){
            for(int j=-26;j<27;j++){
                int a=int(52-std::abs(j)*1.6f+6*std::sin(t*5+j*.63f));
                b(u+j,v-a,1,a,heat);b(u+j,v-a/2,1,a/2,flame);
            }
            gleam(u,v-29,124,heat,.59f);
            for(int i=0;i<39;i++){
                int q=int(t*46+int(hash(i,47)%175))%175;
                b(u+int(44*std::sin(i*2.61f+q*.022f)),v-q-26,2,2,mix(flame,heat,q/190.f));
            }
        }
        for(int i=-2;i<=2;i++)b(u+11*i,v-54,3,54,iron);
        plank(u-72,v-95,u+71,v-95,5);
        pin(u,v-96,8,burning);
    }
