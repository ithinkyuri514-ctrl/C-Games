    // A blue willow jar is built from a turning profile. In the second
    // reflection one of the carp swims through a crack in the glaze.
    void jar(int u,int v,int size,int seed,bool big=false)const{
        if(!on(u,2*size))return;
        C celadon=soul?0x6d9eac:0xa1aaa1,blue=soul?0x224064:0x345364;
        if(seed%3==1)celadon=mix(celadon,0x427e78,.43f);
        int h=size*9/4;
        for(int j=0;j<h;j++){
            float f=j/float(h);
            float r0=.48f+.51f*std::sin((f-.2f)*3.36f);
            if(f<.19f)r0=.41f;
            if(f<.05f||f>.94f)r0=.55f;
            int w=std::max(1,int(r0*size));
            int q=v+j-h;
            C clay=std::abs(f-.06f)<.02f||std::abs(f-.21f)<.037f||std::abs(f-.88f)<.032f?blue:celadon;
            b(u-w-1,q,w*2+3,1,shadow);
            b(u-w,q,w*2+1,1,mix(clay,undertone,.52f));
            b(u-w+1,q,w*13/8,1,mix(clay,undertone,.24f));
            b(u-w+w/4,q,w*5/6,1,clay);
            if(j%4!=1)p(u-w/2,q,mix(clay,0xd6dbc5,.59f));
            if(big&&j%9==1)for(int k=-w+6;k<w-7;k+=11)
                b(u+k,q,3,1,mix(clay,shadow,.16f));
        }
        oval(u,v-h,size/2,std::max(1,size/12),celadon);
        oval(u,v-h,size*3/7,std::max(1,size/15),blue);
        if(!big)return;
        for(int side:{-1,1}){
            Scrawl f=frame(u,v-h,1,side);
            f.pen(blue,{{size*2/5,h/8},{size*3/4,h/13},{size*4/5,h/5},{size*3/5,h/3}},7);
            f.pen(celadon,{{size*2/5,h/8},{size*3/4,h/13},{size*4/5,h/5},{size*3/5,h/3}},3);
        }
        int q=v-size;
        nimbus(u-3,q,size*2/3,size*2/3,blue,2);
        nimbus(u-3,q,size*2/3-4,size*2/3-4,blue);
        for(int i=-5;i<=5;i++){
            int x0=u+i*6;
            for(int a=0;a<3;a++)b(x0-4,q+23+a*4-std::abs(i),4,1,blue);
        }
        pen(blue,{{u+4,v-h},{u+13,v-h+11},{u+5,v-h+24},{u+20,v-h+42},{u+9,v-h+66},{u+20,v-h+72}});
        pen(blue,{{u+20,v-h+42},{u+33,v-h+48},{u+62,v-h+46}});
    }
    void koi(int u,int v,float a,int w,bool inked,int dir)const{
        Scrawl f=frame(u,v,w,dir);
        C c=inked?0x274e63:0x5ca5a7,s=inked?0x39637c:0xacddd1,l=inked?0x91a192:0xecc689;
        int wave=inked?-3:int(4*std::sin(a));
        for(int side:{-1,1}){
            f.fill(c,{{-7,1},{-12,wave},{-21,5*side+wave},{-12,1+4*side}});
            f.pen(s,{{-9,1},{-14,wave+3*side},{-20,wave+5*side}});
        }
        f.fill(c,{{-3,-4},{-7,-10},{2,-8},{8,-3}});
        for(int k=-10;k<=12;k++){
            int h=int(6*std::sqrt(std::max(0.f,1-(k-2)*(k-2)/144.f)));
            int j=k<0?-wave*k/13:0;
            f.b(k,j-h,1,h*2+1,c);f.b(k,j,1,h,s);
            f.p(k,j-h,l);
            if(k%3==0&&k<7)f.b(k,j-2,1,2,l);
        }
        f.fill(s,{{2,0},{-5,7+wave/2},{-3,2}});
        f.oval(8,-2,2,2,l);f.p(9,-2,shadow);
        f.pen(l,{{12,1},{14,0},{16,1}});
        if(!inked)f.gleam(3,0,19,0x6aeace,.16f);
    }
    void porcelain(){
        C wood=soul?0x244662:0x3b4047,rail=soul?0x41728a:0x736151;
        // Several generations of round climbing kilns, beyond the
        // catwalks. Each flue has a capped collar and fan of firebricks.
        for(int k=0;k<7;k++){
            int u=94+177*k,v=158+int(hash(k,4)%102);
            if(!on(u,129))continue;
            C c=mix(undertone,shadow,.55f);
            b(u-72,v,145,270,c);oval(u,v,72,64,c);b(u-19,v-192,38,152,c);
            for(int j=0;j<5;j++)b(u-23,v-190+j*28,46,6,mix(c,rail,.37f));
            for(int j=-6;j<=6;j++)seg(u+j*9,v-36+std::abs(j*3),u+j*11,v+9,mix(c,rail,.27f),2);
            oval(u,v+52,29,32,shadow);b(u-29,v+56,59,77,shadow);
            if(free)for(int j=-2;j<=2;j++){
                b(u+j*8,v+37,4,55,0x82463c);
                gleam(u+j*8,v+66,34,0xea793a,.24f);
            }
        }
        for(int k=0;k<3;k++){
            int u=226+362*k;
            for(int j=0;j<2;j++){
                int a=u+(j?127:-127);
                b(a-6,-15,13,444,shadow);b(a-4,-14,2,442,rail);
                seg(a,91,a+(j?-1:1)*64,29,wood,7);
            }
            for(int j=0;j<4;j++){
                int v=103+j*71+(k%2?22:0);
                b(u-148,v,296,12,shadow);b(u-145,v+1,288,6,wood);b(u-148,v,296,2,rail);
                for(int i=-3;i<=3;i++){
                    unsigned n=hash(i+31,k*14+j);
                    int x0=u+i*34;
                    if(n%7>1)jar(x0,v-2,10+int(n%6),int(n%11));
                    else for(int q=0;q<3;q++){
                        int y0=v-q*5;
                        fill(0x688889,{{x0-12,y0-9},{x0+12,y0-9},{x0+5,y0},{x0-6,y0}});
                        b(x0-13,y0-9,26,2,0x9abaa4);
                    }
                }
            }
        }
        screen(0,0,1280,421,mix(undertone,shadow,.38f),.52f);
        shafts(677,230,375,-71,0x8cf0cd,.125f);
        for(int k=0;k<3;k++){
            int u=k==0?545:k==1?758:972;
            int v=k==0?239:k==1?211:297;
            catenary(u-94,26,u+86,18,21,rail,37);
            oval(u,v+3,99,13,shadow);b(u-13,v,27,216,wood);
            for(int j=0;j<3;j++)oval(u,v+9-j*6,90-j*5,9,j==2?0x936f52:wood);
            oval(u,v-4,77,6,shadow);
            jar(u,v-7,61,k,true);
            float phase=t*1.29f+k;
            int a=soul?int(80*std::cos(.48f*phase)):0;
            int q=soul?int(38*std::sin(.78f*phase))-32:0;
            koi(u-2+a,v-68+q,phase,soul?3:2,!soul,k==1?-1:1);
            if(soul)for(int i=0;i<4;i++)koi(u-105+i*49,v-158+int(15*std::sin(i+phase)),i+phase,1,false,1);
        }
        if(lit){
            for(int i=0;i<4;i++){
                int v=234-8*i;oval(263,v,20,7,0x718c91);b(241,v-5,43,2,0xf3d69c);
            }
            catenary(263,225,527,47,24,opal,32);
        }
    }
