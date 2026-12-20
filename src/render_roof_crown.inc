    void belfry(int u,int v){
        tower(u,v+31,46,8);
        for(int s:{-1,1}){
            int a=u+99*s;
            for(int j=0;j<3;j++){
                int x0=a-s*14*j,y0=v-131-j*24;
                wall(x0,y0+139+j*24,8,149+j*24,87+j,true);
                duct(x0,y0+17,80,5,trim);
                pin(x0,y0-15,3,true);
                fill(trim,{{x0-10,y0-13},{x0,y0-59},{x0+10,y0-13}});
                seg(x0-8,y0-14,x0,y0-61,gleamEdge,2);
                band(x0,y0-15,11,amber);
            }
            pennons(a+s*5,v-72,s,roof,119,7+s);
            plank(a,v+7,u+35*s,v+66,7);
            light(a-s*29,v-165,29,true);
            for(int i=0;i<22;i++){
                int x0=u+s*(53-i),y0=v-209+i*4;
                rim(x0,y0,i%2?3:2,5,iron,3);
                rim(x0,y0,i%2?3:1,5,i%2?trim:gleamEdge);
            }
        }
        rim(u,v-132,67,75,iron,10,0,32,64);
        rim(u,v-132,67,75,trim,6,0,32,64);
        rim(u,v-132,69,77,gleamEdge,1,0,32,64);
        for(int j=1;j<=3;j++)band(u,v+j*6,117-13*j,trim);
        int left=u+int((soul?13:2)*std::sin(t*1.8f));
        duct(u,v-207,58,6,trim);
        int end=v-41;
        if(soul){
            for(int j=0;j<3;j++){
                int phase=int((t*43)+j*32)%96;
                rim(left,end,51+phase,15+phase/3,mix(lamp,dust,phase*.009f));
            }
            seg(left,end-44,2*left-u,end+10,dust,5);
            pin(2*left-u,end+12,8,true);
        }
        oval(left,end,55,10,iron);rim(left,end,55,11,trim,4);
        for(int i=0;i<=103;i++){
            int a=u+(left-u)*i/103;
            float q=i/103.f;
            int w=15+int(15*std::sqrt(std::min(1.f,i/17.f))+7*q+18*q*q*q*q);
            for(int j=-w;j<=w;j++){
                float curve=j/float(w);
                C c=mix(dust,gleamEdge,.4f-.35f*curve+.19f*std::sin(j*.51f));
                if(i<6||i==9||i==25||i==26||i==88||i==89||i>98)c=i%2?trim:amber;
                if(std::abs(j)==w)c=iron;
                int h=8-int(curve*curve*8);
                p(a+j,end-103+i+h,c);
            }
        }
        if(!soul){
            pen(iron,{{left+22,end+7},{left+8,end-14},{left+15,end-23},{left-4,end-41},{left,end-51}},4);
            pen(iron,{{left+15,end-23},{left+27,end-29},{left+29,end-36}},2);
        }else gleam(left,end-31,64,lamp,.27f);
        for(int j=-2;j<=2;j++){
            int a=left+j*12,e=end-58-j*j;
            diamond(r,a,e,5,iron);diamond(r,a,e,3,soul?lamp:trim);
        }
    }
    void copper(int u,int v){
        tower(u,v+37,39,11);
        for(int s:{-1,1}){
            int a=u+s*59,e=v-139-s*24;
            C hot=soul?0x5af9e3:0xff8839;
            for(int j=0;j<27;j++){
                int lift=(int(t*49)+int(hash(j,s)%101))%101;
                int nx=a+int(std::sin(j*1.9f+lift*.04f)*(12+lift*.16f))+lift/3;
                int y0=e-lift;
                if(j%4){
                    int w=4+lift/6;
                    r.blend(nx-w,y0-w/2,w*2,w+1,plaster,(1-lift*.0099f)*.27f);
                }else star(nx,y0,1+(j%3),hot);
            }
            fill(iron,{{a-29,v},{a-17,e},{a+17,e},{a+29,v}});
            for(int j=e;j<v;j+=7){
                int w=16+(j-e)/19;
                for(int n=-w+1;n<w;n+=11){
                    C c=mix(roof,iron,.1f+int(hash(n,j)%5)*.13f);
                    b(a+n,j,10,6,c);
                    b(a+n,j,9,1,mix(c,trim,.41f));
                }
            }
            for(int j=e;j<v-12;j+=27)band(a,j,21+(j-e)/19,j==e?hot:trim);
            gleam(a,e-4,45,hot,.39f);
            for(int h:{-1,1}){
                duct(a+h*15,e+32,v-e-27,5,trim);
                glass(a+h*6,v-19,4,38,true,false);
            }
            duct(u,v-71,53,8,dust,false);
            duct(u-53,v-71,53,8,dust,false);
            int pos=int(17*std::sin(t*2.6f));
            plank(a,v+9,u+s*34,v+63,7);
            duct(u+37*s,v-79+s*pos,70,6,trim);
            wheel(a,v+11,28,s*t*1.18f,trim,10,true);
            pin(a,v+11,6,true);
            seg(a+int(17*std::cos(t*2.6f)),v+11+pos*s,u+37*s,v-21+pos*s,gleamEdge,3);
        }
        for(int j=0;j<4;j++)band(u,v+j*6,97-11*j,trim);
        if(soul){
            // Heat in the standing flues re-forms the blades lost to the fire.
            for(int n=-3;n<=3;n++){
                int a=u+n*8,e=v-106-std::abs(n)*6+int(9*std::sin(t+n));
                seg(a-3,e,a+3,e,lamp);seg(a,e+6,a,e-34,lamp,2);
                b(a+1,e-33,2,25,glassBlue);star(a,e-34,2,pale);
            }
        }else{
            rim(u,v-81,26,25,iron,5);rim(u,v-81,26,25,trim,3);
            seg(u,v-81,u+8+int(4*std::sin(t*2)),v-101,amber,2);
            pin(u,v-81,4,true);
        }
    }
    #include "render_roof_garden.inc"
