    void conduit(int u,int v,int w,int h,bool vertical){
        b(u,v,w,h,iron);
        if(vertical){
            b(u+1,v,w-4,h,wall);b(u+w-6,v,4,h,brick);b(u+w-5,v,1,h,trim);
            for(int j=6;j<h;j+=26){
                b(u-3,v+j-1,w+6,6,roof);b(u-3,v+j,w+6,2,brick);b(u+w-6,v+j,5,2,trim);
            }
        }else{
            b(u,v+1,w,h-4,wall);b(u,v+2,w,4,brick);b(u,v+3,w,1,trim);
            for(int j=5;j<w;j+=38){b(u+j,v-3,6,h+6,roof);b(u+j,v-3,3,h+4,brick);b(u+j+1,v,2,3,trim);}
        }
    }
    void hulk(int u,int v,int w,bool split,bool sails){
        int stem=u+w*3/4;
        fill(roof,{{u-w-2,v-19},{u-w/3,v-8},{u+22,v-7},{u+w,v-12},{u+w+10,v-24},
                   {u+w+6,v+5},{u+w-17,v+23},{u+17,v+36},{u-w+21,v+28},{u-w-6,v}});
        for(int i=0;i<4;i++){
            link(u-w+i*6,v-15+9*i,stem+17-i*3,v-11+i*9,11,wall,6);
            link(u-w+i*6,v-15+9*i,stem+17-i*3,v-11+i*9,11,brick);
        }
        for(int j=-4;j<=4;j++){
            int x0=u+w*j/6,y0=v+5-std::abs(j)*2;
            oval(x0,y0,5,5,trim);oval(x0,y0,4,4,iron);oval(x0,y0,2,2,ghost?mist:brick);
        }
        link(u-w-4,v-20,u+w+4,v-17,12,trim,3);
        int mast=u-(split?33:-9),top=v-(split?91:107);
        seg(u,v-6,mast,top,roof,5);seg(u+1,v-8,mast+1,top,trim);
        for(int q:{-1,1})link(mast,top+4,u+q*(w-9),v-13,11,wall,2);
        seg(mast-44,top+17,mast+43,top+9,iron,4);
        if(sails){
            int drift=sine(t*1.6f,4);
            fill(brick,{{mast-41,top+18},{mast+38,top+11},{mast+47,top+47},
                {mast+28,top+36},{mast+24,top+66},{mast+11,top+54},{mast-5,top+77},
                {mast-12,top+38},{mast-16,top+64},{mast-41+drift,top+57}});
            pen(trim,{{mast-41,top+18},{mast+38,top+11},{mast+47,top+47}},2);
            for(int j=0;j<4;j++)seg(mast-32+18*j,top+21,mast-29+j*19,top+39,wall);
        }
        if(split){
            fill(iron,{{u-13,v+30},{u-25,v+6},{u-11,v+8},{u-16,v-12},{u+3,v-12},{u-9,v+4},{u,v+3}});
            seg(u-11,v-10,u-5,v+3,trim);
        }
    }
    void links(int u,int v,int y2,int w){
        bool thick=false;
        for(int j=v;j<y2;j+=w*2+1){
            int rr=thick?w:2;
            arc(u,j,rr,w+5,iron,5);arc(u,j,rr,w+5,brick,2);
            arc(u,j,rr,w+5,trim,1,38,51);
            thick=!thick;
        }
    }
    void anchor(int u,int v){
        links(u,13,v-34,4);
        arc(u,v-35,5,6,iron,3);seg(u,v-30,u,v+5,roof,5);
        seg(u,v-30,u,v+5,trim);
        b(u-17,v-23,35,3,roof);
        pen(iron,{{u-24,v-10},{u-13,v+2},{u,v+7},{u+12,v+1},{u+23,v-10}},5);
        for(int q:{-1,1}){
            int a0=u+q*23;
            fill(brick,{{a0-q*3,v+1},{a0+q*4,v-17},{a0-q*11,v-11}});
            seg(a0+q*4,v-17,a0-q*11,v-11,trim);
        }
    }
    void shipyard(){
        for(int i=-1;i<=9;i++){
            int u=i*66-focus,yy=42+int(hash(i,slot)%44);
            conduit(u-8,yy,17,141,true);
            arc(u+33,yy,33,39,wall,13,32,64);
            arc(u+33,yy,32,40,brick,4,32,64);
            link(u,yy,u+67,yy-16,24,roof);
            for(int k=0;k<3;k++)attic(u+19+k*14,yy+4,4,43,k%2==slot%2,1);
        }
        r.blend(0,0,960,level*2,roof,.61f);
        for(int l=0;l<2;l++)conduit(0,24+l*18,480,11+l*4,false);
        if(slot==1||slot==3||slot==4){
            for(int j=0;j<4;j++){
                int u=47+j*137;
                conduit(u-11,0,22,179,true);
                bearing(u,96+19*(j%2),37+j*3,t*(j%2?.37f:-.48f),true,false);
                int h=125+sine(t*2+j,18),pin=u+48;
                b(pin-11,0,23,h-18,wall);b(pin-9,0,8,h-18,brick);
                b(pin-4,0,2,h-18,trim);b(pin-15,h-22,31,21,iron);
                b(pin-15,h-19,30,5,brick);b(pin-13,h-19,18,2,trim);
                b(pin-14,h-3,29,3,slot==1?lamp:trim);
            }
            if(slot==3){
                for(int j=0;j<4;j++){
                    int u=24+j*138;
                    b(u-8,106,17,7,iron);
                    for(int i=0;i<16;i++)seg(u-8+i,113,u-9+i+sine(t*5+i,2),169,
                                              i%3?rush:mist);
                }
            }
            if(slot==4){
                bearing(223,102,62,t*.13f,true,false);
                hulk(212,130,87,false,false);
                link(105,56,343,60,97,trim,4);
            }
        }else{
            bool many=slot==6||slot==2;
            for(int i=0;i<3;i++)if(i!=1||many)hulk(63+i*182,148+(i%2?13:2),77+i*6,i%2||slot==2,many);
            if(slot==5){
                for(int j=0;j<6;j++)anchor(24+84*j,114+sine(2.f*j,19));
            }else if(slot==0){
                bearing(209,148,56,t*.3f,true,true);
                washing(245,371,70);
            }else{
                links(23,-17,170,6);links(440,3,170,7);
                link(-10,78,269,38,39,iron);link(274,38,490,112,17,iron);
            }
        }
        if(slot==1||ghost){
            for(int i=0;i<124;i++){
                int u=int(hash(i,33)%480),v=(int(hash(95,i)%160)+int(t*(60+i%41)))%166;
                b(u,v,1,1+i%5,i%3?trim:shine);
            }
        }
    }
