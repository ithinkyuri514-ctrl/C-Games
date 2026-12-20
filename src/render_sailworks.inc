    void capstan(int u,int v,int z1,float a)const{
        Scrawl f=frame(u,v,z1);
        C wood=soul?0x385872:0x784344,edge=soul?0x61969d:0xae7251;
        f.b(-18,6,36,202,shadow);
        f.pen(shadow,{{-53,118},{-9,0},{9,0},{59,118}},8);
        f.pen(wood,{{-53,118},{-9,0},{9,0},{59,118}},4);
        nimbus(u,v,29*z1,29*z1,shadow,7);nimbus(u,v,28*z1,28*z1,wood,4);
        nimbus(u,v,26*z1,26*z1,edge);
        for(int i=0;i<8;i++){
            float p0=i*.7854f+a;
            int x0=int(std::cos(p0)*41),y0=int(std::sin(p0)*41);
            f.seg(0,0,x0,y0,shadow,5);f.seg(0,0,x0,y0,wood,3);
            f.seg(0,0,x0,y0,edge,1);
            f.oval(x0,y0,2,2,edge);
        }
        f.oval(0,0,12,12,shadow);f.oval(0,0,9,9,wood);f.oval(0,0,5,5,edge);
        f.b(-2,-2,5,5,shadow);
    }
    void shroud(int u,int v,int w,int h,int seed,bool red)const{
        if(!on(u+w/2,w/2+60))return;
        C madder=soul?0x475687:0xbc5040,sand=soul?0x669bb0:0xc19a6c;
        C primary=red?madder:sand,accent=red?sand:madder;
        for(int k:{0,w}){
            int a=u+k;b(a-4,-19,9,421,shadow);b(a-2,-19,2,421,mix(shadow,accent,.4f));
            for(int j=0;j<6;j++)b(a-6,v+j*3-9,14,2,j%3==1?accent:shadow);
            seg(a,v,u+w/2,v-99,0x373345);
            seg(a,v+5,u+w/2,v+h+50,0x313147);
        }
        catenary(u,v,u+w,v-11,13,shadow);
        for(int i=0;i<w;i++){
            float f=i/float(w);
            int u0=u+i,top=v+int(50*f*(1-f)-11*f),rip=i*6/w;
            float force=std::sin(f*6.28f+t*.68f+seed*.6f);
            int len=h+int(force*12+21*std::sin(f*3.142f))-std::abs(rip-3)*5;
            if(!free&&(rip+seed)%4==1)len-=15+int(hash(i/2,seed)%17);
            if(!soul&&i%61<4)len-=int(hash(i,seed)%41);
            float fold=.21f+.22f*force+.145f*std::sin(24*f+std::sin(t*.56f));
            C c=mix(primary,shadow,std::clamp(fold,.05f,.7f));
            int a=top+len;
            b(u0,top,1,len,c);
            b(u0,top,1,6,accent);b(u0,top+8,1,2,mix(accent,shadow,.22f));
            if(i%21==10)b(u0,top+10,1,len-10,mix(c,shadow,.3f));
            b(u0,a-8,1,4,mix(c,accent,.72f));p(u0,a-1,accent);
            if(i%9==1)b(u0,a,1,int(hash(i,seed)%15),c);
            if(i%13==1){b(u0,top-5,1,12,shadow);b(u0+1,top-4,1,9,0xac9268);}
            // A great split sun with two pennants, sewn onto each sail.
            int radius=w/5,del=i-w/2;
            if(std::abs(del)<radius){
                int q=int(std::sqrt(float(radius*radius-del*del)));
                int mid=top+h*2/5+int(6*force);
                b(u0,mid-q,1,2*q,mix(accent,shadow,std::max(.02f,fold*.8f)));
                b(u0,mid+q/3-int(6*std::sin(f*23)),1,4,c);
                if(del%4)b(u0,mid-q-7,1,2,accent);
            }
        }
    }
    void veilMedusa(int u,int v,int w,float age)const{
        float tide=.58f+.42f*std::sin(age);
        int z0=int(w*(.76f+.24f*tide)),h=int(w*(.5f+.29f*(1-tide)));
        for(int k=-6;k<=6;k++){
            int a=u+k*z0/7,x0=a;
            int n=w*(13-std::abs(k))/6;
            for(int i=0;i<n;i++){
                float f=i/float(n);
                int x1=a+int(w*f*(.36f*std::sin(3*f+age*.3f)+.158f*std::sin(9*f-age+k*.35f)));
                seg(x0,v+i,x1,v+i+1,k%3?0x50899c:0x96c2c7,k%3?1:3);
                x0=x1;
                if(i%19==11&&k%2==0)p(x1+2,v+i,0xf3cfac);
            }
            if(k%3==1)oval(x0,v+n,2,3,0xe4b38e);
        }
        gleam(u,v-h/3,w*2,0x68ebd6,.17f);
        for(int k=-z0;k<=z0;k++){
            float f=k/float(z0);
            int q=int(std::sqrt(1-f*f)*h);
            int low=v+int(3*std::sin(k*.32f+t));
            C tint=mix(0x4d748b,0xb5e8ce,.29f+.26f*std::cos(16*f)+.21f*std::sin(6*f+age));
            b(u+k,v-q-4,1,q+4+low-v,tint);
            p(u+k,v-q-5,0xc0f0d1);b(u+k,low-3,1,4,0x84b9b6);
            p(u+k,low+1,0xd6ebcc);
            if(k%7==0)b(u+k,low,1,7,0xd9b193);
        }
        oval(u-z0/4,v-h*3/4,z0/5,4,0xabe3d3);
        for(int i=-2;i<=2;i++)oval(u+i*z0/4,v-h/3,3,4,i%2?0xd9c6bd:0xe6ad86);
    }
    void sailworks(){
        for(int k=0;k<6;k++){
            int u=k*217;
            for(int h=-4;h<=4;h++){
                int t0=h*26+u;
                seg(u,28,t0,345,shadow);
            }
            b(u-6,-13,13,440,shadow);
            catenary(u,41,u+216,41,61,shadow,24);
            catenary(u,232,u+216,232,77,shadow);
        }
        screen(0,0,1280,430,undertone,.48f);
        for(int i=0;i<5;i++)
            shroud(205+187*i,24+14*(i%3),172,120+32*((i+2)%3),5+i,i%3!=0);
        catenary(133,290,533,196,55,shadow,21);
        catenary(549,197,876,268,52,shadow,29);
        catenary(877,269,1090,153,39,shadow,33);
        screen(0,0,1280,430,shadow,soul?.6f:.34f);
        for(int i=0;i<12;i++){
            int a=194+i*78,v=190+int(57*std::sin(i+1.f));
            seg(a,v,a-10,19,0x4f4651);
            for(int j=0;j<42;j++){
                int u=a+int(j*.11f*std::sin(j*.17f+t+i));
                b(u-2,v+j,5,1,lit?0xddd7b7:0x9c8781);p(u-2,v+j,0x847877);
            }
        }
        capstan(296,244,1,t*.1f);capstan(714,259,2,-t*.06f);capstan(984,193,1,t*.15f);
        shafts(601,223,380,94,opal,.13f);
        if(soul)for(int k=0;k<6;k++){
            int u=246+k*156+int(38*std::sin(.62f*t+k));
            int v=106+(k%3)*31+int(14*std::cos(.91f*t+k));
            veilMedusa(u,v,k==2?72:k==4?49:32,t*1.2f+k);
        }
    }
