    // The night sea can only be seen from the reverse of a memory. The
    // constellations are a distant reflection of the iron chimes in the city.
    void eclipse(int x,int y){
        C bright=0x93f3e9,sheen=0x5398be,disc=0x131735;
        float time=g.reducedMotion?1.f:g.time;
        for(int k=0;k<3;k++){
            int p=cx/(6+k*5)+19*k;
            int last=0;
            for(int i=0;i<ScreenW;i++){
                float t=(p+i)*.008f+time*.068f;
                int v=100+k*25+int(27*std::sin(t)+24*std::cos(t*1.6f+k))-cy/5;
                int h=9+int(46*(1+std::sin(2.1f*t+k))*0.5f+wobble(p+i,21,99)*9);
                C c=mix(k==1?0x954ec9:0x288d99,0x5dbebb,.5f+.42f*std::sin(t*3));
                for(int j=0;j<h;j+=5)r.blend(i,v-j,1,5,c,.089f*float(h-j)/h);
                if(i)ln(i-1,last,i,v,mix(night,c,.43f));
                last=v;
            }
        }
        r.glow(x,y,151,sheen,.37f);
        r.circle(x,y,50,mix(bright,night,.1f));
        r.circle(x+2,y-1,48,disc);
        for(int j=0;j<3;j++){
            int rad=j==0?57:j==1?69:85;
            int u=x+rad,v=y;
            for(int k=1;k<=496;k++){
                float f=k*6.2831853f/496;
                int a=x+int(rad*std::cos(f)),b=y+int(rad*std::sin(f));
                C c=mix(night,sheen,j==0?.72f:.40f);
                if(j!=2||k%8<2)ln(u,v,a,b,c);
                if(j==1&&k%31==0){
                    int l=a+int(std::cos(f)*10),h=b+int(std::sin(f)*10);
                    ln(a,b,l,h,sheen);diamond(r,l,h,2,bright);
                }
                u=a;v=b;
            }
        }
        // Orbiting relics follow the position of the vanishing moon.
        for(int k=0;k<7;k++){
            float f=time*.042f+6.283185f*k/7;
            int u=x+int(85*std::cos(f)),v=y+int(85*std::sin(f));
            diamond(r,u,v,4,sheen);diamond(r,u,v,2,disc);px(u,v,bright);
        }
        for(int k=0;k<4;k++){
            int u=x+(k-2)*11;
            int h=28+int(hash(k,biome)%37);
            ln(u,y+49,u,y+49+h,0x6380ae);
            diamond(r,u,y+48+h,3,bright);r.glow(u,y+48+h,13,sheen,.25f);
        }
        for(int j=-37;j<=37;j++){
            int a=int((37*37-j*j)/82);
            px(x+j,y+a,sheen);px(x+j,y-a,bright);
        }
        r.circle(x,y,13,sheen);r.circle(x,y,11,disc);
        for(int j=-14;j<=14;j++)box(x-3+std::abs(j)/5,y+j,7-2*(std::abs(j)/5),1,bright);
        r.glow(x,y,27,bright,.23f);
    }
    void shoal(){
        // A family of lantern rays follows an invisible current. Fins, ribs,
        // eye and two trailing pennants have independent phases.
        float t=g.reducedMotion?3.f:g.time;
        for(int n=0;n<4;n++){
            int a=(int(t*(9+n*1.8f))+n*415-cx/3+5200)%1310;
            if(a<0)a+=1310;
            int x=a-160;
            int y=124+int(hash(n,biome)%125)-cy/3+int(18*std::sin(t*.27f+n));
            int len=(n==0?92:32+int(hash(biome,n)%19));
            if(x< -len||x>ScreenW+2*len)continue;
            C body=0x25325b,face=0x4f83a2,dots=0x8ac8c8;
            for(int j=0;j<len;j++){
                float f=float(j)/len;
                int v=y+int(std::sin(t*.9f+f*4)*f*len*.10f);
                int z=int(std::sqrt(std::max(0.f,1-(f-.27f)*(f-.27f)*3.9f))*(1-f)*len*.2f);
                z=std::max(z,int((1-f)*len*.08f));
                int u=x-j;
                box(u,v-z,1,2*z+1,body);
                box(u,v+z/2,1,z/2+1,face);
                if(f>.18f&&f<.78f&&j%5==1)ln(u,v-z*2/3,u-3,v+z*2/3,face);
                if(j%7<3)px(u,v-z,dots);
                if(f>.28f&&f<.60f){
                    int h=int((f-.27f)*len*1.26f);
                    int w=int((.64f-f)*len*.55f);
                    int q=int(h*std::sin(t*1.1f+n));
                    box(u-h/3,v-q-w/2,2,w+1,body);
                    px(u-h/3,v-q-w/2,face);
                }
            }
            for(int d:{-1,1})for(int j=0;j<len*3/4;j++){
                int k=x-len-j;
                float f=float(j)/len;
                int v=y+int(std::sin(t*.9f+4+f*6)*len*.10f+d*(2+f*9));
                box(k,v,1,2,face);if(j%11==0)px(k,v+1,dots);
            }
            int u=x-len/9;diamond(r,u,y,2,0xcff2eb);r.glow(u,y,12,0x52ccc4,.28f);
            ln(u,y+4,x+5,y+len/4,face);
            diamond(r,x+5,y+len/4,2,dots);
        }
    }
