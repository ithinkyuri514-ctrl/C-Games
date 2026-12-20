    void duel(int a,int end,int u,int v){
        int i=arc::Falcon;
        if(!soul){
            // A flying buttress with a narrow drill walk on top.
            for(int nx=a;nx<=end;nx++){
                int y0=walk(i,nx);
                float q=(nx-u)/64.f;
                int h=19+int(112*(1-std::sqrt(std::max(0.f,1-q*q))));
                int count0=std::min(grade(nx),y0+h);
                for(int j=0;j<count0-y0;j++){
                    C c=mix(roof,iron,.38f+.14f*((nx+j*2)/11%2));
                    if(j>h-15)c=(nx+j/3)%15==0?iron:dust;
                    else if(j%9==1)c=ash;
                    else if((nx+(j/9)%2*10)%21==0)c=ash;
                    else if(j%9==2)c=mix(c,trim,.25f);
                    p(nx,y0+j,c);
                }
                if(h<grade(nx)-y0){p(nx,y0+h-16,trim);p(nx,y0+h-2,gleamEdge);}
            }
            for(int n=0;n<6;n++){
                int x0=a+11+n*21,y0=walk(i,x0);
                wall(x0,y0+2,6,17,24+n,true);band(x0,y0-16,8,trim);
                if(n%2==0)stud(x0,y0-4,2,amber);
            }
            pennons(a+13,v+53,-1,0xb23931,83,3);
            pennons(end-11,v-23,1,0xbe4933,76,4);
            light(u,v+19,19,true);
            int perch=end-26;
            falcon(perch,walk(i,perch)-17,-1);
        }else{
            int h=walk(i,u)-45;
            for(int s:{-1,1}){
                for(int j=0;j<8;j++){
                    int nx=u+s*j*8,e=walk(i,nx);
                    int extent=24+int(32*std::sin(.43f*j+t*.55f));
                    fill(0x1b385d,{{nx,e},{nx+s*12,e-4},{nx+s*8,e+23},{nx-s*5,e+34+extent},{nx-s*11,e+27}});
                    pen(0x467a9d,{{nx+s*8,e},{nx+s*4,e+18},{nx-s*5,e+34+extent}},2);
                    seg(nx+s*5,e+3,nx-s*5,e+29+extent,0x6dc1ce);
                }
                pen(glassBlue,{{u,v+6},{u+s*46,h},{u+s*57,h-42}},3);
                pen(lamp,{{u,v+6},{u+s*46,h},{u+s*57,h-42}});
                falcon(u+s*46,h-58+int(std::cos(t*2+s)*8),-s);
            }
            gleam(u,v+37,62,lamp,.24f);wheel(u,v+25,18,-t*.31f,trim,6);
        }
    }
    void viaduct(int a,int end,int u,int v){
        constexpr int i=arc::Channel;
        if(!soul){
            // Each feeder pipe enters a real abutment and turns towards
            // the cistern. The intervening pointed openings remain hollow.
            for(int j=0;j<=4;j++){
                int nx=a+56*j,e=walk(i,nx);
                int bottom=grade(nx);
                int high=std::max(29,bottom-e);
                if(j!=0&&j!=4){
                    wall(nx,bottom,13,high,41+j,true);
                    for(int side:{-1,1}){
                        duct(nx+12*side,e,high,4,0x2b6263);
                        for(int ny=e+21;ny<bottom;ny+=48)band(nx+12*side,ny,6,trim);
                    }
                    if(high>137)glass(nx,e+124,6,43,true,true);
                    wheel(nx,e+42,13,(j%2==0?t:-t)*.24f,trim,7);
                    pin(nx,e+42,4,true);
                }
                if(j==4)continue;
                int nx2=nx+56,e2=walk(i,nx2);
                for(int x0=nx;x0<nx2;x0++){
                    int y0=walk(i,x0);
                    int h=31+int(1.38f*std::abs(x0-nx-28));
                    b(x0,y0,1,h,ash);
                    b(x0,y0+13,1,13,(x0-nx)%13==0?iron:plaster);
                    b(x0,y0+h-18,1,14,(x0-nx)%6==0?iron:mix(trim,glassBlue,.53f));
                    b(x0,y0+h-13,1,2,glassBlue);
                    b(x0,y0+h-3,1,2,trim);
                }
                int mid=nx+28;
                pin(mid,walk(i,mid)+34,5,true);
                if(j%2==1)light(mid,walk(i,mid)+38,20,true,4);
                for(int h:{9,13})seg(nx,e+h,nx2,e2+h,dust);
            }
            handline(i,a,end,17,28,false);
            // Two thin spires pinpoint the high-pressure joint.
            for(int side:{-1,1}){
                int nx=u+side*27,e=walk(i,nx);
                duct(nx,e-41,43,4,0x266270);
                tiles(nx,e-37,10,19,roof);
                seg(nx,e-58,nx,e-67,gleamEdge);
                pin(nx,e-68,3,true);
            }
            wheel(u,v-27,26,-t*.43f,trim,10,true);pin(u,v-27,4,true);
        }else{
            // The water is gone. What used to ride the current still moves.
            for(int m=0;m<4;m++){
                int last=0,old=0;
                for(int j=a;j<=end;j++){
                    int y0=walk(i,j);
                    float phi=t*2.5f+(j-a)*.066f+m*1.78f;
                    int h=9+int((6+m*5)*(1+std::sin(phi)));
                    if(j!=a){
                        C light0=m==0?0x75eed9:m==2?0x5782ad:0x326580;
                        seg(last,old,j,y0+h,light0,2);
                    }
                    last=j;old=y0+h;
                }
            }
            for(int n=0;n<8;n++){
                int nx=a+(n*33+int(39*t))%(end-a),e=walk(i,nx);
                int y0=e-37+int(std::sin(n+3*t)*19);
                Scrawl q{r,nx,y0};
                q.fill(0x357788,{{-16,3},{-26,-6},{-22,8},{-11,4},{4,9},{15,2},{6,-4},{-4,-9}});
                q.pen(lamp,{{-24,-5},{-14,3},{-1,-6},{7,-2},{14,2}});
                q.b(8,0,3,2,iron);q.p(9,0,pale);
                q.seg(-2,-4,-10,-16,glassBlue,3);
                gleam(nx,e-6,23,lamp,.18f);
            }
        }
    }
    #include "render_quay_papers.inc"
