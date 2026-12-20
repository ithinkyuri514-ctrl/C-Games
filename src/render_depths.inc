    // Underground ridges are a shared pair of curves. Props stand on their
    // own floor, and stalactites grow out of its underside. Adjacent layers
    // share the very same boundary, even while the camera pans.
    struct Cavern {
        int roof,floor,scroll,index;
        C sky,light,rock,shade,glaze;
    };
    static constexpr int caveY[5]={462,700,975,1303,1740};

    int fold(int x,int k) {
        return caveY[k]-cy+int(wobble(x,147,k+44)*32+wobble(x,62,41+k)*19+
                   wobble(x,19,77+k)*8+wobble(x,6,k-2)*5);
    }
    void ribs(int x,int y,int len,unsigned seed,const Cavern& z){
        // Buried remains of a gulf pilgrim. The ribs curl back past the spine.
        int spine=y-5;
        int count=len/21;
        C far=mix(z.rock,z.sky,.46f),bone=mix(z.rock,z.glaze,.25f);
        for(int j=0;j<count;j++){
            int ribX=x+j*21;
            int h=int(std::sin(3.14159f*(j+.75f)/count)*67)+26;
            if((seed>>(j%21))%5==0)h-=18;
            int u=ribX,v=spine;
            for(int k=0;k<h;k++){
                u=ribX+k*k/(h*4);v=spine-k;
                int thick=2+(h-k)/16;
                box(u-thick,v,thick*2+1,1,far);
                if(k>h/2)px(u-thick,v,z.glaze);
            }
        }
        for(int j=0;j<count;j++){
            int ribX=x+j*21;
            int h=int(std::sin(3.14159f*(j+.75f)/count)*80)+50;
            if((seed>>(j%21))%5==0)h=h/2;
            for(int k=0;k<h;k++){
                float t=k/float(h);
                int u=ribX-int((.37f-t*.29f)*k),v=spine-k;
                int p=2+(h-k)/14;
                box(u-p,v,p*2+1,1,z.shade);
                box(u-p,v,p+1,1,bone);
                if(k>h/5)px(u-p,v,z.glaze);
            }
            r.circle(ribX,spine,13,z.rock);r.circle(ribX,spine,10,z.shade);
            box(ribX-3,spine-8,5,6,bone);
            if(j%5==0){diamond(r,ribX-7,spine-h+2,3,z.glaze);r.glow(ribX-7,spine-h,19,z.light,.16f);}
        }
        // A long tapering jaw, two horns and a hollow socket.
        x+=len-10;
        for(int j=0;j<64;j++){
            int p=x+j/2,q=y-j;
            int w=(63-j)/3;
            box(p-w,q,2*w,1,bone);px(p+w,q,z.glaze);
        }
        for(int j=0;j<83;j++){
            int a=x+10+j,b=y-j/5;
            int high=std::max(8,48-j*3/5)+int(hash(j/4,x+z.scroll)%4);
            box(a,b-high,1,high,z.rock);px(a,b-high,z.glaze);
            if(j%8<3)box(a,b,1,4+int(hash(j/8,23)%7),bone);
        }
        r.circle(x+27,y-24,12,z.shade);r.circle(x+26,y-25,9,z.sky);
        box(x+16,y-35,19,2,bone);diamond(r,x+27,y-25,3,z.glaze);
    }
    void windlass(int x,int y,int rad,const Cavern& z,int n){
        int b=y-rad+12;
        int a=x+4;
        for(int j:{-1,1}){
            for(int k=0;k<6;k++)ln(a+k-3,b,a+j*rad+k,y+23,z.shade);
            ln(a,b-3,a+j*rad,y+16,z.glaze);
        }
        r.circle(a,b,rad,z.shade);
        r.circle(a,b,rad-2,z.rock);
        r.circle(a,b,rad-7,z.sky);
        for(int j=0;j<14;j++){
            float angle=j*6.283185f/14+std::sin(g.time*.2f+n)*.08f;
            int p=a+int(std::cos(angle)*rad),q=b+int(std::sin(angle)*rad);
            ln(a,b,p,q,z.shade);ln(a+1,b,p+1,q,z.shade);ln(a-1,b,p-1,q,z.rock);
            box(p-4,q-4,8,9,z.shade);box(p-4,q-4,8,1,z.glaze);
        }
        r.circle(a,b,rad/4,z.shade);r.circle(a,b,rad/7,z.rock);r.circle(a-1,b-2,2,z.glaze);
    }
    void cryptWalk(int x,int y,int n,const Cavern& z){
        int span=56+int(hash(n,z.index)%26);
        int h=62+int(hash(91,n+z.index)%67),b=y-h;
        for(int j=0;j<4;j++){
            int p=x+j*span;
            int q=fold(p+z.scroll,z.index+1);
            int d=b+int(hash(n,j)%7)-4;
            bool ruin=j==3&&hash(n,16)%2==0;
            if(ruin)d+=h/2;
            box(p-8,d,16,std::max(0,q+15-d),z.rock);
            box(p+2,d,6,std::max(0,q+15-d),z.shade);
            box(p-7,d+6,1,std::max(0,q-d),z.glaze);
            for(int i=d+19;i<q;i+=16)box(p-8,i,16,1,z.shade);
            box(p-11,d,22,7,z.shade);box(p-11,d-1,22,1,z.glaze);
            int r0=span/2;
            if(j==3)break;
            for(int u=0;u<span;u++){
                int f=u-r0,v=b-int(std::sqrt(float(std::max(0,r0*r0-f*f))));
                if(j==2&&hash(n,16)%2==0&&u>int(hash(u/6,n)%8)+12)continue;
                box(p+u,v-11,1,14,u%8==0?z.shade:z.rock);
                px(p+u,v-11,z.glaze);
                if(hash((p+z.scroll+u)/4,z.index)%9==0)
                    box(p+u,v-12,1,3,z.rock);
            }
            if(j!=2&&hash(n-2,j)%4!=2){
                int u=p+r0,hang=b+14+int(hash(j,n)%23);
                ln(u,b-r0,u,hang,z.shade);
                box(u-3,hang-1,7,11,z.rock);box(u-2,hang,5,8,mix(z.sky,z.light,.69f));
                box(u-4,hang+8,9,2,z.rock);r.glow(u,hang+3,38,z.light,.23f);
            }
        }
    }
    void sporeTree(int x,int y,int h,int span,unsigned a,const Cavern& z){
        int dir=(a&1)?1:-1;
        C inside=mix(z.sky,z.light,.22f);
        for(int k=0;k<h;k++){
            float u=k/float(h);
            int t=x+int(dir*(u*u*20+6*std::sin(5*u)));
            int w=2+int((1-u)*(1-u)*8);
            box(t-w,y-k,w*2+1,1,z.rock);box(t-w,y-k,2,1,z.glaze);
        }
        x+=dir*14;y-=h;
        for(int u=-span;u<=span;u++){
            int p=x+u;
            float q=std::sqrt(std::max(0.f,1.f-u*u/float(span*span)));
            int k=y-int(q*span*.52f+2*wobble(u,9,int(a%163)));
            int v=y+int(q*4)+u/11;
            box(p,k,1,v-k,z.rock);
            int gill=2+int(q*6);
            box(p,v-gill,1,gill,(u+span)%6==0?z.sky:inside);
            px(p,k,z.glaze);px(p,v,z.glaze);
            if(hash(u,a)%16==0)box(p,k+3,2,1,z.glaze);
            if(hash(u,a+32)%11==0){
                int len=3+int(hash(u,a)%30);
                box(p,v+1,1,len,z.glaze);px(p,v+len+1,z.light);
            }
        }
        r.glow(x,y+8,span+22,z.light,.09f);
    }
    void cathedral(const Cavern& z,int n){
        // There is empty space between ruins. Some chambers are eroded to
        // bare rock, others still have a working wheel or a grove of caps.
        unsigned a=hash(n+241*z.index,biome*11+83);
        int x=n*360-z.scroll+int(a%39);
        auto floor=[&](int p){return fold(p+z.scroll,z.index+1);};
        int y=floor(x+140);
        int style=(int(a>>13)+biome*5+z.index)%7;
        if(z.index==0&&n%2==0)style=0;
        if(z.index==1&&n%3==0)style=2;
        if(z.index==2&&n%2==0)style=4;
        if(z.index==3&&n%2==0)style=5;
        if(style==0||style==3){
            cryptWalk(x,y,n,z);
            if(style==3&&z.index!=0)windlass(x+203,floor(x+203),36,z,n);
        }else if(style==2){
            int p=x+69;
            windlass(p,floor(p)-3,43+int(a%23),z,n);
            for(int i=0;i<3;i++){
                int t=x+148+int(hash(i,n)%112),b=floor(t);
                int h=66+int(hash(n,i)%60);
                int w=4+int(hash(i,n+58)%9);
                box(t-w,b-h,2*w,h+15,z.rock);box(t,b-h,w,h+10,z.shade);
                box(t-w-3,b-h-3,2*w+6,7,z.shade);
                for(int j=11;j<h;j+=27)box(t-w-2,b-h+j,2*w+4,3,z.shade);
                for(int j=0;j<29;j++){
                    int u=t+int(6*std::sin(j*.07f+.3f*g.time+i));
                    px(u,b-h-j*2,z.glaze);
                }
            }
        }else if(style==4||(z.index<2&&style==5)){
            for(int j=0;j<6;j++){
                unsigned b=hash(n+308,j);
                int p=x+j*47+int((b>>8)%25);
                int h=55+int(b%90);
                sporeTree(p,floor(p)+7,h,h/4+7,b,z);
            }
        }else if(style==5)ribs(x,y+4,214,a,z);
        else if(style==1||biome==9){
            for(int j=0;j<14;j++){
                int p=x+j*22,v=floor(p)+8;
                unsigned b=hash(j+49,n);
                int h=28+int(b%100);
                int dx=int((b>>8)%77)-38;
                int w=5+int((b>>5)%16);
                for(int k=0;k<h;k++){
                    int d=std::min(w,(h-k)/2),u=p+dx*k/h;
                    box(u-d,v-k,2*d+1,1,z.rock);
                    box(u-d,v-k,d,1,mix(z.rock,z.sky,.58f));
                    if(j%3==0)px(u-d,v-k,z.glaze);
                }
                if(j%3==1)r.glow(p+dx,v-h,24,z.light,.11f);
            }
        }
    }
    void hanging(const Cavern& z,int n){
        unsigned s=hash(n,biome+58+z.index);
        int x=n*31-z.scroll+int(s%15);
        int y=fold(x+z.scroll,z.index);
        int h=16+int((s>>12)%93);
        int w=4+int((s>>20)%17);
        int skew=int(s%17)-8;
        if(s%7<2){
            int t=y+10;
            for(int k=0;k<h;k++){
                int u=x+int(5*std::sin(.055f*k+n)+2*std::cos(.16f*k));
                box(u,t+k,2,1,z.rock);
                if((k+6)%23==0){diamond(r,u,t+k,2,z.glaze);r.glow(u,t+k,13,z.light,.12f);}
            }
            return;
        }
        for(int k=0;k<h;k++){
            int d=(h-k)*(h-k)*w/(h*h);
            int a=x+k*skew/55+int(wobble(k,14,n)*k*.033f);
            int v=y+7+k;
            box(a-d,v,2*d+1,1,z.shade);
            if(d>0)box(a-d,v,1+d/2,1,z.rock);
            if(d>3&&hash(n,k)%5==0)px(a-d,v,z.glaze);
        }
        if(s%9==1){int a=x+skew*h/55;px(a,y+h+8,z.light);r.glow(a,y+h+7,12,z.light,.12f);}
    }
    void depths(){
        if(cy+ScreenH<385)return;
        C pools[]={0x442f37,0x1d4654,0x1b3553,0x372540};
        C light[]={0xf09157,0x66c6a9,0x78bcff,0xf1b880};
        if(biome==9){pools[0]=0x41222a;pools[1]=0x3c2533;pools[2]=0x301d2b;light[2]=0xef6331;}
        if(biome==3||biome==5){pools[0]=0x2d2336;pools[1]=0x352741;light[1]=0xbb6b8f;}
        if(biome==4||biome==6){pools[0]=0x2d3940;pools[1]=0x1c434a;light[0]=0x8fb46e;}
        if(g.spirit)for(int k=0;k<4;k++){pools[k]=mix(pools[k],0x281749,.6f);light[k]=0xa49dea;}
        int scroll=int(cx*.56f);
        int rim=std::max(0,388-cy);
        for(int v=rim;v<ScreenH;v++){
            int j=v+cy;
            C c=mix(night,pools[0],(j-370)*.005f);
            for(int layer=1;layer<4;layer++)if(j>caveY[layer]-130)
                c=mix(c,pools[layer],(j-caveY[layer]+130)/240.f);
            if(v+cy>526)box(0,v,ScreenW,1,c);
            else if(v+cy>389){
                float strength=std::clamp((v+cy-390)/126.f,0.f,1.f);
                r.blend(0,v,ScreenW,1,c,strength*strength);
            }
        }
        for(int layer=0;layer<4;layer++){
            int top=caveY[layer]-cy,bottom=caveY[layer+1]-cy;
            if(top>ScreenH+94||bottom<-86)continue;
            C ambient=pools[layer],glow=light[layer];
            C rock=mix(ambient,Ink,.46f);
            C recess=mix(ambient,Ink,.63f);
            Cavern z{top,bottom,scroll,layer,ambient,glow,rock,recess,mix(ambient,glow,.18f)};
            // The far ridge moves behind the nearer pillars, with drifting
            // light in the hollow. Its shoulders always meet the next bank.
            for(int u=0;u<ScreenW;u++){
                int x=int(cx*.34f)+u;
                int b=fold(u+scroll,layer+1);
                int h=51+int(wobble(x,68,layer)*36+wobble(x,29,layer)*14+wobble(x,5,11)*6);
                int y=b-h;
                C c=mix(rock,ambient,.43f+.22f*wobble(x,47,2));
                box(u,y,1,b+7-y,c);
                if(x%22<4)box(u,y+4,1,b-y,mix(c,ambient,.22f));
            }
            for(int n=scroll/360-1;n<=(scroll+ScreenW)/360+1;n++){
                int x=n*360+164-scroll;
                r.glow(x,top+(bottom-top)*2/3,154,glow,.098f);
                cathedral(z,n);
            }
            for(int n=scroll/31-1;n<(scroll+ScreenW)/31+2;n++)hanging(z,n);
            for(int u=0;u<ScreenW;u++){
                int x=u+scroll,v=fold(x,layer);
                int h=int(wobble(x,57,39)*14+wobble(x,16,51)*8);
                int b=v+29+h;
                int a=v-21+int(wobble(x,38,67)*11+wobble(x,9,33)*4);
                C c=mix(rock,recess,.45f+.42f*wobble(x,11,layer+1));
                box(u,a,1,b-a,c);
                box(u,a,1,3,mix(rock,ambient,.38f));
                if(layer)px(u,a,z.glaze);
                int d=a+12+int(wobble(x,21,33)*6);
                if(hash(x/14,layer)%3==0)box(u,d,1,3,recess);
                if(layer==3&&bottom<ScreenH+85){
                    int bed=fold(x,4)-13;
                    box(u,bed,1,ScreenH-bed,rock);
                }
            }
        }
    }
