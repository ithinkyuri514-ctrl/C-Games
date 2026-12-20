    // The last conservatory was built against a fruit tree. Every
    // pane is a separate leaded leaf, never an opaque walkable block.
    void nursery(int u,int v){
        for(int s:{-1,1}){
            int a=u+68*s;
            int end=v+192;
            for(int j=0;j<4;j++){
                int h=end-42-39*j;
                int nx=a+int(12*std::sin(j*2.f));
                pen(soul?0x225779:0x473035,{{a,end},{nx,h},{nx+31*s,h-21},{nx+39*s,h-42}},7-j);
                pen(soul?0x87e1d3:0x85653f,{{a,end},{nx,h},{nx+31*s,h-21},{nx+39*s,h-42}});
                for(int m=0;m<9;m++){
                    int x0=nx+24*s+int(hash(m+22*s,j)%33)-7;
                    int y0=h-28+int(hash(m,j+17)%31)-13;
                    C c=soul?mix(0x185470,0x6cebd9,.129f*(m%7)):mix(0x264036,0x90ad44,.113f*(m%7));
                    fill(c,{{x0-9,y0+2},{x0-2,y0-5},{x0+12,y0-6},{x0+3,y0+2}});
                    seg(x0-6,y0+1,x0+10,y0-6,mix(c,pale,.17f));
                    if(m==j+3||m==2){
                        int e=y0+8+int(4*std::sin(t*2+j+m));
                        seg(x0,y0,x0,e,trim);
                        oval(x0,e,5,6,iron);
                        oval(x0,e,4,5,soul?0x4cbecc:0xce642e);
                        oval(x0-1,e-1,3,3,soul?0x83e9ea:0xeaa345);
                        p(x0-2,e-2,pale);
                        if(soul)gleam(x0,e,20,lamp,.26f);
                    }
                }
            }
        }
        if(soul){
            // A ring of fireflies waits under the still unpruned branches.
            for(int j=0;j<32;j++){
                float phi=t*.55f+j*.196349f;
                int a=u+int(98*std::cos(phi));
                int m=v-58+int(std::sin(phi*2)*18+15*std::cos(phi));
                if(m>v-53)star(a,m,2,lamp);
                else p(a,m,lamp);
                if(j%3==0)gleam(a,m,17,lamp,.21f);
            }
            return;
        }
        for(int j=-2;j<=2;j++){
            int h=99-14*j*j;
            int a=u+32*j;
            int mid=v-h/2,dx=j*13;
            int end=a+dx;
            int radius=24-std::abs(j);
            for(int n=0;n<h;n++){
                float q=float(n)/h;
                int m=v-2-n;
                int x0=a+int(q*q*dx);
                int w=1+int(radius*std::sqrt(1.f-q*q));
                C c=mix(0x225441,0x63a381,.39f*(.85f-q)+.31f);
                b(x0-w-2,m,2*w+5,1,iron);
                b(x0-w,m,2*w,1,mix(0x152f31,c,.81f-.22f*std::cos(n*.31f)));
                if(n%12==1)b(x0-w+1,m,2*w-1,1,iron);
                if(n%12==2)b(x0-w+1,m,2*w-1,1,0x558562);
                for(int l=-1;l<=1;l++){
                    int r0=x0+w*l/2;
                    p(r0,m,iron);p(r0+1,m,0x82a57d);
                }
                p(x0-w,m,0x98b571);p(x0+w-1,m,0x638358);
                if(q>.35f&&q<.47f)b(x0-4,m,3,1,0x9dc19a);
            }
            seg(a,v,end,v-h,trim,2);
            glass(a,mid+18,6,23,j==1||j==-1);
            pin(end,v-h,3,true);
            if(j%2==0){
                seg(end,v-h,end+j*9,v-h,dust,2);
                light(end+j*9,v-h,17,true,3);
            }
        }
        band(u,v-5,77,trim);
        int top0=v-99;
        seg(u,top0,u,top0-27,dust,3);
        railFish(u,top0-27,1,1,trim,gleamEdge);
    }
