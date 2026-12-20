    // The last flood still passes the windows at night. Lock the contents to
    // the house rather than the camera, including windows in side rooms.
    void pane(int x,int y,int h,int w,bool warm){
        unsigned seed=hash(x+cx,y+cy);
        int floor=y+h-3,half=w-2;
        float t=game.reducedMotion?3.f:game.time;
        if(game.spirit){
            int mark=y+6+int(seed%8);
            for(int j=0;j<2;j++){
                for(int i=-half;i<=half;i++){
                    if((i+half+j*3)%7==2)continue;
                    px(x+i,mark+int(1.5f*std::sin(t*.7f+i*.4f))+j*2,j?0x518097:0x94c4bc);
                }
            }
            int n=h>=33?3:1;
            for(int j=0;j<n;j++){
                float phase=t*.54f+j*2+int(seed%19);
                int a=x+int((half-4)*std::sin(phase)),v=mark+6+j*5+int(std::cos(phase));
                int d=std::cos(phase)>0?1:-1;
                C s=j==1?0x97a7cb:0xe0ce96;
                if(v+1>floor)continue;
                box(a-2,v,5,1,s);box(a-1,v-1,3,1,s);
                px(a-d*3,v-1,s);px(a-d*3,v+1,s);px(a+d*3,v-3,0x99dfdc);
            }
            return;
        }
        C shadow=warm?0x4b2b2e:0x1c3940;
        if(!warm){
            int a=x+int(seed%5)-2;
            int v=y+int(seed%7)+4;
            ln(a,y-3,a,v,shadow);
            for(int j=-2;j<=2;j++){
                int b=a+j*2+int(std::sin(t*.75f+j)*1.4f),end=v+8+int(hash(j,seed)%8);
                ln(a,v,b,end,shadow);
                for(int i=v+4;i<=end;i+=4){
                    int u=a+(b-a)*(i-v)/(end-v);
                    ln(u,i,u-2,i-1,0x365b50);ln(u,i,u+2,i-2,0x254b49);
                }
                if(j%2)dot(b,end,1,0xd7985f);
            }
            return;
        }
        int d=seed%2?1:-1;
        // A cup on the sill, or the profile of someone mending a net.
        box(x-half,floor-2,half*2+1,3,shadow);
        int a=x+4*d;
        box(a-1,floor-5,3,3,shadow);px(a+2*d,floor-4,shadow);
        for(int i=0;i<7;i+=2)px(a+int(1.6f*std::sin(i+t*1.2f)),floor-7-i,0xffdf9b);
        if(seed%5<3){
            int b=x-4*d,head=floor-13+int(std::cos(t*.8f+int(seed%8))*.97f+.5f);
            dot(b,head,3,shadow);px(b+3*d,head+1,shadow);
            dot(b-d*2,head-2,1,shadow);
            box(b-1,head+2,3,3,shadow);
            dot(b,floor-6,3,shadow);box(b-3,floor-6,7,4,shadow);
            int end=floor-6+int(1.5f*std::sin(t*2.f));
            ln(b,floor-5,x+d,end,shadow);ln(x+d,end,x+d*3,end-4,shadow);
        }else{
            for(int i=-1;i<=1;i+=2)for(int j=0;j<h-2;j++){
                int width=1+(h-j)*3/h;
                box(x+i*half-(i>0?width-1:0),y+j,width,1,j%9==1?0x935646:0x743c39);
            }
            box(x-4,floor-4,5,2,shadow);dot(x-2,floor-5,2,shadow);
        }
    }
