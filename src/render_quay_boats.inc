    void slip(int a,int end,int v){
        const int i=arc::Slip;
        if(!soul){
            // A rescue cutter hanging in the last pair of slings. It has
            // a raked bow, bilge strakes and a visibly unfinished stern.
            int post=end-26,base=grade(post);
            plank(post,base,post,v-133,8);
            plank(post-21,base,post,v-9,5);
            plank(post-7,v-87,a+29,v-145,8,true);
            plank(post,v-49,a+29,v-145,5);
            plank(post+13,v-103,a+51,v-137,5);
            wheel(post,v-83,24,.82f,trim,12);
            pin(post,v-83,5,true);
            wheel(post,v-34,15,t*.26f,trim,8);
            pennant(post,v-131,-1,roof,43);
            for(int j=0;j<3;j++){
                int nx=a+30+52*j,e=v-133+23*j,deck=walk(i,nx);
                blockAndTackle(nx,e,7,deck-31);
                for(int s:{-1,1})seg(nx,deck-28,nx+s*16,walk(i,nx+s*16)+2,trim,2);
            }
            for(int pos=a;pos<=end;pos++){
                int y0=walk(i,pos);
                float q=float(pos-a)/(end-a);
                int h=6+int(28*std::sin(q*3.141593f));
                int gap=std::max(0,13-int(q*170));
                h-=gap;
                for(int j=6;j<h;j++){
                    C c=mix(roof,iron,.06f+j*.017f);
                    if(j%7==1)c=iron;
                    if(j%7==2)c=trim;
                    if((pos-a+2*j/3)%28==3)c=plaster;
                    p(pos,y0+j,c);
                }
                b(pos,y0+h,1,5,iron);p(pos,y0+h+1,trim);
            }
            for(int n=1;n<=6;n++){
                int nx=a+(end-a)*n/7;
                int e=walk(i,nx);
                int h=int(26*std::sin(n*3.14159f/7));
                plank(nx,e,nx+(3-n)*3,e+h+6,4);
                stud(nx,e+4,2,gleamEdge);
                if(n%2==1)light(nx,e+h+7,10,true,3);
            }
            for(int s:{-1,1}){
                int nx=s==1?end-11:a+9;
                int e=walk(i,nx);
                pen(iron,{{nx,e+8},{nx+s*15,e-10},{nx+s*12,e-19},{nx+s*7,e-21}},7);
                pen(trim,{{nx,e+8},{nx+s*15,e-10},{nx+s*12,e-19},{nx+s*7,e-21}},4);
                stud(nx+s*8,e-21,3,amber);
            }
            // Offcuts and discarded staves on the incline.
            for(int n=0;n<7;n++){
                int x0=a+9+14*n,y0=grade(x0);
                int dx=n%3==1?7:-15;
                if(n<4)plank(x0,y0-1,x0+dx,y0-18-int(hash(n,47)%22),3,n==0);
                if(n==4)wheel(x0,y0-19,16,.4f,dust,9);
                if(n==1||n==5){
                    int nx=x0+(n==1?-13:12),e=grade(nx);
                    for(int q=0;q<(n==1?1:2);q++){
                        int h=e-11-17*q;
                        oval(nx,h,12,11,iron);oval(nx,h,10,9,plaster);
                        rim(nx,h,8,7,trim);rim(nx,h,5,4,dust);
                        p(nx-2,h-4,gleamEdge);
                    }
                    rope(nx,e-13,x0+26,grade(x0+26)-6,6,trim,2);
                }
                if(n==6){
                    plank(x0,y0,x0+29,y0-39,3);
                    light(x0+22,y0-40,21,true,3);
                }
            }
        }else{
            // At the seam the same ribs are lifted into a fish skeleton.
            // No flat board floats where the warm hull used to be.
            for(int j=0;j<15;j++){
                int nx=a+j*13+4,e=walk(i,nx);
                int h=9+int(27*std::sin(3.14159f*j/15));
                pen(iron,{{nx,e},{nx+3,e+19},{nx-4,e+h+20},{nx-17,e+h+26}},6);
                pen(0x458396,{{nx,e},{nx+3,e+19},{nx-4,e+h+20},{nx-17,e+h+26}},3);
                pen(0x95dcd3,{{nx-2,e+18},{nx-8,e+h+19},{nx-17,e+h+26}});
                oval(nx,e+4,4,4,dust);p(nx,e+2,pale);
                if(j%3==0){
                    int tip=e-16-int(11*std::cos(j+t*1.8f));
                    seg(nx,e,nx-17,tip,glassBlue,3);star(nx-17,tip,2,lamp);
                }
            }
            int eyeX=end-23,eyeY=walk(i,eyeX)+18;
            fill(0x204860,{{end-49,eyeY+9},{end-17,eyeY-17},{end,eyeY-22},{end+1,eyeY+6},{end-37,eyeY+35}});
            pen(0x6fbcbe,{{end-30,eyeY+27},{end-6,eyeY+1},{end,eyeY-20}},4);
            oval(eyeX,eyeY,8,8,iron);pin(eyeX,eyeY,5,true);
            gleam(eyeX,eyeY,43,lamp,.31f);
            for(int n=0;n<9;n++){
                int nx=a+int(hash(n,24)%(end-a)),e=v+123-int(std::fmod(n*42+t*21,142.f));
                if(on(nx,5))star(nx,e,2,glassBlue);
            }
        }
    }
    void stalls(int a,int end){
        int i=arc::Store;
        if(!soul){
            // A sailcloth awning hung above a gutted fish shop.
            for(int n=0;n<2;n++){
                int nx=n==0?a+19:end-13;
                int h=walk(i,nx),bottom=grade(nx);
                plank(nx,h,nx,bottom,5);plank(nx,h+29,nx+(n==0?26:-26),h,4);
                if(n==0)light(nx+12,h+15,16,true,3);
                else light(nx-12,h+15,16,false,4);
            }
            for(int j=a;j<end;j++){
                int nx=j-a,h=walk(i,j);
                float turn=(nx%19-9)*.105f;
                int len=11+int(6*(1-turn*turn));
                C cloth=mix(nx/19%2==0?0xe6bc75:0xb34439,iron,.25f+.18f*turn);
                b(j,h+4,1,len,cloth);b(j,h+len,1,2,gleamEdge);p(j,h+4+len,iron);
            }
            for(int n=0;n<6;n++){
                int nx=a+37+13*n,e=walk(i,nx)+19;
                int ny=e+7+int(hash(n,25)%13);
                seg(nx,e,nx,ny,dust);
                oval(nx,ny+8,3,6,n%2?0x555667:0x7c6c63);
                seg(nx-3,ny-3,nx+3,ny+3,gleamEdge);
                p(nx-1,ny+10,pale);
            }
        }else{
            for(int n=0;n<13;n++){
                int nx=a+n*11,e=walk(i,nx)+10;
                int h=int(5*std::sin(n+t*1.5f));
                fill(glassBlue,{{nx-2,e},{nx-18,e+7+h},{nx,e+4},{nx+7,e+5}});
                seg(nx-19,e+7+h,nx+4,e+3,0x76c6d3);
                seg(nx-4,e-6,nx-4,e+12,trim);
                pin(nx-1,e+1,2,n%3==1);
                if(n%3==0)gleam(nx-8,e+4,17,0x66e5db,.13f);
            }
        }
    }
