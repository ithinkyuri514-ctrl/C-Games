    // The district's casting works is both a foundry and a blast organ.
    // The three stacks breathe on different beats. Condensate is caught
    // in the sloping dark pipes under the walk.
    void casting(int u,int v,int width0,bool large){
        int n=large?5:3;
        int gap=large?44:39;
        int previous=0,prior=0;
        for(int j=0;j<n;j++){
            int nx=u+gap*(j-n/2);
            int height=45+(large?22:29)*(n/2-std::abs(j-n/2))+(j%2==1?16:0)+(large?0:35);
            int top0=v-height;
            int radius=large?(j%2?12:17):12;
            float blast=std::pow((1.f+std::sin(t*2.f-j*1.36f))*.5f,5.f);
            if(!soul){
                if(j>0){
                    int high=std::max(top0,prior)+19;
                    plank(previous,high,nx,v-14,6);
                    plank(previous,v-14,nx,high,6);
                    duct(previous,high,nx-previous,6,trim,false);
                    if(j==1||j==4)light(nx-gap/2,high,23,true);
                }
                for(int y0=0;y0<=height;y0++){
                    float q=float(y0)/height;
                    int h=top0+y0;
                    int w=radius+int(q*q*radius*.52f);
                    b(nx-w-2,h,2*w+5,1,iron);
                    for(int i=-w;i<=w;i++){
                        C base=i%6==0&&y0%4==1?plaster:0x713531;
                        float shade=.14f+std::abs(i+w*.29f)/w*.59f;
                        C tint=mix(base,iron,shade);
                        if((i+37+(y0/6%2)*7)%16==3)tint=ash;
                        if(y0%6==0)tint=ash;
                        if(y0%6==1)tint=mix(tint,trim,.34f);
                        if(i+w==3)tint=trim;
                        p(nx+i,h,tint);
                    }
                }
                for(int a0:{0,3,12,height/2,height-12})band(nx,top0+a0,radius+3+(a0==0?4:0),a0==0?gleamEdge:dust);
                oval(nx,top0,radius+5,5,iron);
                rim(nx,top0,radius+4,4,trim,2);
                oval(nx,top0-1,radius-2,2,mix(0x8e3829,0xffb23d,blast));
                gleam(nx,top0-1,22+int(blast*21),0xff5c29,.13f+blast*.32f);
                for(int m=0;m<17;m++){
                    float f=std::fmod(m*.073f+t*.39f,.9999f);
                    int ax=nx+int((24+12*std::sin(f*5+t*.76f+j))*f+6*std::sin(m*32.f));
                    int ay=top0-7-int(f*(53+19*blast));
                    if(g.reducedMotion&&m%3)continue;
                    int size=5+int(14*f);
                    C c=mix(0x72242a,0x352331,std::min(1.f,f*4));
                    for(int q=-size;q<=size;q+=2){
                        int w=int(std::sqrt(float(size*size-q*q)));
                        if(w>0)r.blend(ax-w,ay+q,w*2,2,c,(1-f)*.128f);
                    }
                    if(blast>.28f||m%3==1)b(ax-7,ay-4,1,1+m%2,mix(0xffcc64,0xa14531,f));
                }
                if(large&&j%2==0){
                    int h=top0+26;
                    for(int q=-1;q<2;q++){
                        b(nx+q*7-3,h,6,14,iron);b(nx+q*7-1,h+2,2,10,mix(0x933327,0xffce56,blast));
                    }
                }
            }else{
                // A cold mould suspended in blue wire, opened by the stroke.
                int tip=top0-13-int(11*std::cos(t*1.47f+j*.71f));
                int span=11+int(6*blast);
                for(int s:{-1,1}){
                    int a=nx+s*span;
                    pen(0x215572,{{nx+s*5,v},{a,tip+24},{a,tip}},5);
                    pen(0x74d4dc,{{nx+s*5,v},{a,tip+24},{a,tip}});
                    pen(0x54789b,{{a,tip+11},{nx+s*23,tip+2},{a,tip-25}},2);
                    thread(a,tip+15,(j%2?56:29),glassBlue,j);
                }
                rim(nx,tip,span,6,0x6dc9d6,2);
                star(nx,tip-29,3,lamp);pin(nx,tip+26,3,true);
                gleam(nx,tip,31,lamp,.25f);
                for(int i=0;i<18;i++){
                    int dy=int(std::fmod(i*19+t*17,67.f));
                    p(nx+int(6*std::sin(j+t*2+i)),tip+17-dy,i%3?0x4cdadf:pale);
                }
            }
            previous=nx;prior=top0;
        }
        if(!soul){
            for(int j=-1;j<=1;j++){
                int a=u+j*(width0*2/3),e=v-22-(j==0?18:0);
                int dx=width0/3;
                fill(iron,{{a-dx,v},{a-dx,e+8},{a+dx,e-6},{a+dx,v}});
                for(int m=1;m<dx*2;m++){
                    int top0=e+10-7*m/dx;
                    int x0=a-dx+m;
                    b(x0,top0,1,v-top0,m%8==0?iron:plaster);
                    if(m%8>1)b(x0,top0+3,1,5,mix(0x91332a,0xe4893d,float(m)/dx*.33f));
                }
                plank(a-dx,e+9,a+dx,e-6,3,true);
            }
            band(u,v,width0+5,dust);
            if(large){
                // Tappet, guide rails and the silhouette of a die.
                int h=v+44+int(20*std::sin(t*2.3f));
                int nx=u-21;
                for(int s:{-1,1}){
                    int a=nx+s*22;
                    duct(a,v+4,89,5,dust);band(a,h-2,7,trim);
                }
                duct(nx,v,h-v,9,trim);
                b(nx-19,h-9,39,20,iron);b(nx-16,h-7,32,15,0x693934);
                band(nx,h-6,20,gleamEdge);band(nx,h+5,18,dust);
                b(nx-16,v+84,32,11,iron);b(nx-11,v+80,22,5,trim);
                gleam(nx,v+81,25,0xff6120,.16f+(h-v)*.004f);
            }
        }else{
            for(int a=-2;a<=2;a++){
                int nx=u+17*a,e=v+62+int(9*std::sin(t*.93f+a));
                pen(dust,{{nx,v+8},{nx+4,e-10},{nx,e+6}},3);
                diamond(r,nx,e,8,glassBlue);diamond(r,nx,e,4,lamp);
                star(nx,e,2,pale);
            }
        }
    }
