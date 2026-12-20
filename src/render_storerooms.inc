    // Far bays are deliberately lower in contrast than the eaves and props
    // you can reach. History survives on the other side of each bay.
    void fittings(int u,int ground,int k){
        if(u<-155||u>ScreenW)return;
        const unsigned roll=hash(k,73+id);
        const int pattern=(k+32+id)%5;
        const int a=u+int(roll%31)+59;
        const C edge=mix(wall,lit,.56f),rim=mix(wall,lit,.29f),iron=mix(wall,shade,.65f);
        auto rope=[&](int x,int v){
            ln(x,ground-148,x,v,iron);ln(x+1,ground-148,x+1,v,edge);
        };
        auto packing=[&](int x,int y,int w,int h){
            box(x,y-h,w,h,shade);box(x+1,y+1-h,w-2,h-2,iron);
            for(int i=2;i<h-2;i+=6)ln(x+1,y-h+i,x+w-2,y-h+i,rim);
            ln(x+1,y-1,x+w-2,y-h,wall);ln(x+2,y-1,x+w-1,y-h,edge);
            for(int b:{3,w-5})box(x+b,y-h,2,h,shade);
            ln(x+1,y-h,x+w-2,y-h,edge);
        };
        if(id==0){
            if(pattern==0||pattern==4){
                int r0=pattern==0?36:23;
                int low=ground-r0-5;
                for(int d:{-1,1}){
                    ln(a+10*d,ground-158,a+(r0-2)*d,low,iron);
                    ln(a+12*d,ground-158,a+r0*d,low,rim);
                }
                cog(a,low,r0,other?-t*.19f:t*.19f,false);
                if(pattern==4)packing(a-60,ground,32,24);
            }else if(pattern==2){
                int v=ground-86;
                rope(a,v);int dy=5+int(3*std::sin(t*.57f));
                ln(a-35,v-dy,a+35,v+dy,shade);ln(a-35,v-dy-1,a+35,v+dy-1,edge);
                dot(a,v,4,iron);dot(a,v,2,lit);
                for(int d:{-1,1}){
                    int x=a+d*34,y=v+d*dy;
                    ln(x,y,x+15,y+27,iron);ln(x,y,x-15,y+27,iron);
                    orb(x,y+27,16,5,shade);ln(x-16,y+26,x+16,y+26,edge);
                    if(d>0)packing(x-10,y+26,19,18);
                }
                packing(a-26,ground,46,25);packing(a+18,ground,29,23);
            }else{
                int tiers=2+int(roll%3);
                for(int d:{-1,1})box(u+72+d*48,ground-tiers*26-4,6,tiers*26+5,iron);
                for(int j=0;j<tiers;j++){
                    int y=ground-j*26-3;
                    box(u+18,y,116,5,shade);box(u+18,y,116,1,edge);
                    for(int i=0;i<5;i++){
                        unsigned n=hash(k*9+i,j+61);
                        if(n%6==3&&j>0)continue;
                        int x=u+37+i*19;
                        orb(x,y-9,9,10,shade);orb(x,y-10,7,9,n%3?rim:wall);
                        ln(x-5,y-15,x-4,y-6,edge);box(x-3,y-21,7,4,iron);
                        ln(x-4,y-18,x+4,y-18,edge);diamond(r,x+1,y-9,2,iron);
                    }
                }
            }
        }else if(id==2){
            if(pattern==0||pattern==3){
                int v=ground-73+int(roll%31);
                for(int d:{-1,1}){
                    rope(a+32*d,v);ln(a+32*d,v,a+21*d,v+15,edge);
                }
                for(int i=-48;i<=48;i++){
                    int lift=i*i/154;
                    int ht=23-i*i/115;
                    box(a+i,v-lift,1,ht,iron);px(a+i,v-lift,edge);
                    for(int j=3;j<ht;j+=5)px(a+i,v-lift+j,j==3?rim:wall);
                }
                ln(a-43,v-2,a+7,v-31,iron);ln(a-42,v-1,a+5,v-29,edge);
                for(int i=0;i<2;i++)packing(a-32+i*31,ground,31,21);
            }else{
                int v=ground-128+int(roll%28);
                for(int i=-42;i<=42;i+=7){
                    int x=u+74+i,y=v+23-i*i/81;
                    if(std::abs(i)==42)rope(x,y);
                    int end=44+(42-std::abs(i))/3;
                    ln(x,y,x+i/6,y+end,iron);
                    for(int j=1;j<end-3;j+=7){
                        int dx=x+i*j/280;
                        ln(dx-4,y+j+3,dx,y+j,rim);ln(dx,y+j,dx+4,y+j+4,rim);
                    }
                    dot(x+i/6,y+end,2,iron);
                }
                int n=2+int(roll%3);
                for(int j=0;j<n;j++)packing(u+17+j*29,ground,29,20+int(hash(j,k)%15));
            }
        }else if(id==5){
            pipe(u,ground-112,u+152,ground-112,5,rim,edge);
            pipe(a,ground-112,a,ground-12,6,rim,edge);
            if(pattern==1){
                cog(a,ground-50,35,t*.38f,false);
                cog(a+43,ground-15,16,-t*.8f,false);
            }else{
                int rad=19+int(roll%11),v=ground-57-int(roll%32);
                orb(a,v,rad,12,shade);orb(a,v,rad-2,10,rim);
                box(a-rad,v,rad*2+1,ground-v,shade);box(a-rad+2,v,rad*2-3,ground-v,iron);
                box(a-rad+4,v,5,ground-v,rim);box(a-rad+5,v,1,ground-v,edge);
                for(int j:{v+5,ground-9}){
                    box(a-rad-2,j,2*rad+5,7,shade);ln(a-rad,j,a+rad,j,edge);
                    for(int i=-rad+2;i<rad;i+=7)px(a+i,j+3,lit);
                }
                int y=v+26;
                dot(a,y,11,rim);dot(a,y,9,shade);
                ln(a,y,a+int(7*std::sin(t*.79f+k)),y-5,lit);
                for(int j=-1;j<=1;j++)px(a+j*6,y-8+std::abs(j)*3,edge);
                pipe(a+rad,ground-23,u+146,ground-23,4,rim,edge);
                for(int j=0;j<7;j++){
                    int rise=(int(t*11)+9*j)%52;
                    int x=a+rad+5+int(std::sin(t*.61f+j)*rise*.21f);
                    dot(x,ground-29-rise,1+rise/17,mix(rim,wall,rise*.019f));
                }
                if(pattern==0)packing(u+17,ground,32,23);
            }
        }else{
            int shelves=1+int(roll%4);
            if(pattern==1||pattern==4)shelves=1;
            for(int d:{-1,1}){
                box(u+73+d*50,ground-shelves*23-5,6,shelves*23+6,iron);
                box(u+74+d*50,ground-shelves*23-5,1,shelves*23+6,rim);
            }
            for(int j=0;j<shelves;j++){
                int v=ground-j*23-3;
                for(int i=30;i<123;){
                    unsigned n=hash(k*150+i,j);
                    int w=3+int(n%6),h=10+int(n%10);
                    if(n%11!=5){
                        box(u+i,v-h,w,h,iron);
                        box(u+i+1,v-h+1,w-2,h-1,n%3?rim:wall);
                        box(u+i+1,v-4,w-2,1,edge);
                    }
                    i+=w;
                }
                box(u+20,v,112,5,shade);box(u+20,v,112,1,edge);
            }
            if(pattern==1||pattern==4){
                for(int i=-1;i<=1;i++){
                    int x=u+75+i*34,y=ground-51-std::abs(i)*18;
                    for(int j=-11;j<=11;j++){
                        int end=y-std::abs(j)+int(hash(j,k)%5);
                        box(x+j,ground-146,1,end-ground+146,std::abs(j)==9?edge:iron);
                        if(j%5==2)ln(x+j,end,x+j,end+8,rim);
                    }
                    diamond(r,x,y-29,6,rim);diamond(r,x,y-29,4,iron);
                    ln(x,y-42,x,y-20,edge);
                }
            }
            int v=ground-shelves*23-5;
            for(int j=0;j<2;j++){
                int x=a+11*j,h=8+int(hash(j,k)%10);
                box(x,v-h,4,h,edge);dot(x+2,v-h-2,2,lit);
                halo(x+2,v-h-2,12,hot,.12f);
            }
        }
        if(!other)return;
        for(int i=0;i<5;i++){
            float f=t*.075f+float(hash(i,k)%99)*.01f;
            float s=f-std::floor(f);
            int x=u+23+int(hash(i,k+7)%100)+int(std::sin(f*18.f)*8);
            int y=ground-23-int(s*132.f);
            C paper=mix(wall,lit,std::sin(s*3.14159f));
            if(id==2){
                ln(x-3,y,x+3,y,paper);box(x-1,y-1,4,1,paper);
                px(x-4,y+1,paper);px(x-4,y-1,paper);
            }else{
                box(x,y,4,7,paper);box(x+1,y+2,2,1,wall);px(x+1,y+4,wall);
            }
        }
    }
