    void mailTube(int u,int v,int end,int dest,bool right,int n)const{
        int s=right?1:-1;
        C steel=soul?0x315473:0x4a4e65,cap=soul?0x92aeac:0xb39776;
        int x0=u,y0=v;
        for(int k=1;k<=96;k++){
            float f=k/96.f,m=(1-f);
            int a=int(u+(end-u)*(3*f*f-2*f*f*f)+s*83*f*m),b0=int(v+(dest-v)*f+24*std::sin(f*6.28f));
            seg(x0,y0,a,b0,shadow,15);
            seg(x0,y0,a,b0,k%11==1?cap:steel,11);
            seg(x0-3,y0,a-3,b0,k%11?mix(steel,cap,.58f):opal,2);
            if((lit||soul)&&((k+17*n+int(t*13))%96<5))seg(x0,y0,a,b0,opal,5);
            x0=a;y0=b0;
        }
    }
    void sortingRack(int u,int v,int cols,int rows)const{
        int w=40*cols;
        b(u-4,v-8,w+9,31*rows+18,shadow);
        b(u-3,v-5,w+6,2,0x916a51);
        for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
            unsigned n=hash(i+cols*j,u+423);
            int a=u+i*40,k=v+j*31;
            C base=n%3==1?0x464563:0x494962;
            b(a,k,39,29,base);b(a,k,39,2,0x846c66);
            b(a+1,k+1,37,1,0xb39475);
            b(a+4,k+5,29,19,shadow);
            if(n%7==1){
                b(a+7,k+20,21,3,0x948270);
                b(a+10,k+18,20,2,0xc2ab8b);
                b(a+14,k+16,20,3,0xa27b5d);
            }else{
                b(a+1,k+5,36,22,n%2?0x4e3b4a:0x663f48);
                b(a+5,k+10,28,4,shadow);b(a+6,k+14,27,2,0x846a5b);
                b(a+9,k+18,13,5,0xa78162);b(a+11,k+19,9,3,0xcdb285);
                oval(a+28,k+19,2,2,n%8==1&&free?opal:0xb37c4b);
                if(n%4==1)b(a+11,k+8,15,5,0xb5a586);
            }
        }
        for(int k:{u-12,u+w+10}){
            b(k-5,v-26,10,411,shadow);b(k-2,v-22,2,417,0x76555a);
            oval(k,v-28,7,8,0x714e50);b(k-7,v-19,14,3,0xbc965f);
        }
    }
    void dispatch(int u,int v,int scale,float beat,int variant)const{
        Scrawl f=frame(u,v,scale,variant==1?-1:1);
        int flap=int(10*std::sin(beat));
        C paper=soul?0x95cfd1:0xb89475,lit0=soul?0xcee8d8:0xd3c29a;
        if(soul){
            f.fill(0x497696,{{-6,2},{-15,-5-flap},{-1,-1},{6,4}});
            f.pen(paper,{{-14,-5-flap},{-9,-2-flap/2},{1,0}});
            f.fill(paper,{{-6,3},{8,2},{17,-2},{11,-4},{8,-2},{5,-1},{-4,1},{-15,1}});
            f.fill(lit0,{{-2,1},{-9,-5-flap},{0,-3-flap},{6,0}});
            f.pen(0x4a8294,{{-7,-4-flap},{-4,-3-flap/2},{-2,1}});
            f.p(12,-3,shadow);f.seg(14,-2,18,-1,0xf6c592);
            f.gleam(2,0,11,0xb4f6ef,.28f);
        }else{
            f.b(-9,-6,19,12,paper);f.b(-9,-6,19,1,lit0);
            f.pen(0x794c45,{{-9,-6},{0,1},{9,-6}});
        }
        f.oval(0,1,2,2,0xa74746);f.p(-1,0,0xf3a168);
    }
    void post(){
        for(int i=0;i<17;i++)mailTube(190+i*59,-83,85+i*64,422,i%2,i);
        screen(0,0,1280,417,undertone,.56f);
        sortingRack(126,132,6,7);sortingRack(403,45,5,10);
        sortingRack(844,115,7,7);
        screen(0,0,1280,427,shadow,.29f);
        for(int k=0;k<2;k++){
            int dir=k?1:-1;
            for(int j=0;j<3;j++)mailTube(719+dir*(31+j*29),-54,719+dir*(118+j*21),347,k,j);
        }
        // The face of the old pneumatic switchboard. A small hand
        // advances when another of the recovered letters passes below.
        int m=762,v=154;
        b(m-87,v,175,296,shadow);
        for(int k=0;k<9;k++)b(m-77+18*k,v,11,245,k%2?0x53506a:0x363751);
        oval(m,v,96,96,shadow);oval(m,v,91,91,0x836450);oval(m,v,86,86,0x423647);
        oval(m,v,74,74,0x243652);
        for(int j=0;j<24;j++){
            float a=j*.2617994f;
            int x0=int(std::cos(a)*78),y0=int(std::sin(a)*78);
            b(m+x0-2,v+y0-2,4,4,j%3==0?opal:0x987257);
            if(j%3==0)seg(m+x0*5/6,v+y0*5/6,m+x0*4/5,v+y0*4/5,0xd6a366,2);
        }
        float angle=free?t*.27f:-.64f;
        seg(m,v,m+int(63*std::cos(angle)),v+int(63*std::sin(angle)),opal,3);
        dispatch(m,v,3,t*1.41f,0);
        for(int j=0;j<4;j++){
            int q=v+66+21*j;
            b(m-47,q,94,17,0x725353);b(m-40,q+2,80,9,shadow);b(m-41,q+11,82,3,0xbe8957);
        }
        catenary(182,178,622,26,95,shadow,28);
        catenary(822,42,1151,163,62,shadow,29);
        shafts(571,212,400,-71,opal,.13f);
        if(soul)for(int k=0;k<18;k++){
            float a=k*.97f+t*.29f;
            int u=611+int((400+k*3)*std::cos(a));
            int v0=158+int(98*std::sin(2*a)+k*.84f+18*std::cos(a*3));
            dispatch(u,v0,1+k%2,t*3.5f+k,std::sin(a)>0);
        }
        if(lit)gleam(m,v,80,opal,.15f);
    }
