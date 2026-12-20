    // The workshop sits in the actual cut through the subsoil. The rock
    // layer clips its foundations and the water crosses the hull naturally.
    void pipe(int x,int y,int a,int b,int w,C shell,C shine){
        bool horizontal=std::abs(x-a)>std::abs(y-b);
        int dx=horizontal?0:1,dy=horizontal?1:0;
        for(int i=-w;i<=w;i++){
            C c=i==w||i==-w?shade:i==1-w?shine:i==0?mix(shine,shell,.55f):
                i>0?mix(shell,Ink,.39f):shell;
            ln(x+dx*i,y+dy*i,a+dx*i,b+dy*i,c);
        }
        int n=1+std::max(std::abs(x-a),std::abs(y-b))/36;
        for(int i=0;i<=n;i++){
            int u=x+(a-x)*i/n,v=y+(b-y)*i/n;
            box(u-dx*w-2,v-dy*w-2,5+dx*w*2,5+dy*w*2,shade);
            box(u-dx*w-1,v-dy*w-1,3+dx*w*2,3+dy*w*2,shell);
            ln(u-dx*w-1,v-dy*w-1,u+dx*w,v+dy*w,shine);
        }
    }
    void bakingRack(int x,int y,bool litUp){
        for(int k=-2;k<=2;k++){
            int u=x+k*29;
            timber(u-3,y-138,6,169,plank);px(u,y-137,bronzeLamp());
        }
        for(int l=0;l<4;l++){
            int v=y-122+35*l;
            timber(x-67,v,134,5,plank);
            for(int j=-2;j<=2;j++){
                int a=x+24*j;
                if(l==3||((j+l+5)%4==1)){sacks(a,v,j+l);continue;}
                if((litUp||other||l==2)&&hash(j,l+8)%6!=1){
                    orb(a,v-5,11,6,shade);orb(a,v-6,10,5,other?lit:0x9d5435);
                    orb(a,v-7,8,3,other?0x70b69d:0xc98748);
                    for(int n=-1;n<=1;n++){ln(a+n*4-2,v-8,a+n*4,v-10,bone);px(a+n*4,v-8,shade);}
                }
            }
        }
        for(int n=-1;n<=1;n++){
            int u=x+n*25;
            chainCurve(u-32,y-165,u+19,y-164,21,0);
            for(int d=-4;d<5;d++){
                int v=y-146-d*d/2;
                orb(u+d*4,v,2,4,d%2?brass:trim);
                ln(u+d*4,v-3,u+d*4+1,v-8,lit);
            }
        }
    }
    C bronzeLamp(){return other?0x75d8ce:0xefbc72;}
    void breadLift(int x,int y,bool on){
        for(int d:{-1,1}){
            bakingRack(x+d*233,y-4,on);
            mason(x+d*117-26,y-143,52,178,113+d);
            pier(x+d*82,y+15,143,9);
            chainCurve(x+90*d,y-170,x+d*206,y-135,38,10);
        }
        mason(x-76,y-174,153,197,65);
        curved(x,y-60,55,15,wall,trim);
        for(int k=-54;k<=54;k++){
            int h=59+int(std::sqrt(float(54*54-k*k))*.91f);
            box(x+k,y-h,1,h+4,0x130e1a);
            int f=16+int((12+9*std::sin(k*.28f+t*3)+7*std::cos(k*1.14f-t*2))*std::cos(k*.026f));
            C coal=other?0x417e91:on?0x9d3826:0x593039;
            box(x+k,y-27-f,1,f,coal);
            if((on||other)&&k%4==0)box(x+k,y-38-f/2,2,f/2,hot);
        }
        int top=y-43-(on?68:other?32:8);
        for(int k=0;k<5;k++)timber(x-53,top-k*10,107,9,woodTone());
        for(int d:{-1,1}){
            int u=x+d*41;
            ln(u,top,u,y-203,brass);box(u-3,top-42,6,51,shade);box(u-1,top-40,3,47,brass);
            for(int i=0;i<4;i++)px(u,top-i*11,bone);
            cog(u,y-141,14,t*d*.17f);
            cog(x+d*119,y-78,22,t*d*.32f);
            pipe(x+d*119,y-76,x+d*119,y-192,4,plank,trim);
        }
        halo(x,y-56,74,hot,on?.26f:.11f);
        for(int k=-5;k<=5;k++){
            int offset=(int(t*19)*(on?1:0)+400+k*36)%400-200;
            int v=y-23+int(5*std::sin(offset*.033f));
            if(k<1||on){
                orb(x+offset,v,14,4,shade);orb(x+offset,v-4,11,4,brass);
                for(int j=-4;j<=4;j+=4)ln(x+offset+j,v-6,x+offset+j+2,v-7,bone);
            }
        }
    }
    void watchers(int x,int y,bool on){
        for(int d:{-1,1}){
            int a=x+d*213;
            for(int i=-4;i<=4;i++){
                int u=a+i*13;
                int h=48+int(hash(i+3,id+d)%72);
                timber(u-6,y-h,12,h+29,woodTone());
                for(int j=0;j<7;j++)box(u-6+j,y-h-j,13-2*j,j+2,woodTone());
                if(i%2)ln(u-5,y-h,u-4,y-8,trim);
            }
            for(int k:{33,61})timber(a-65,y-k,131,7,plank);
            int u=x+d*143;
            timber(u-6,y-174,13,199,plank);timber(u-18,y-139,36,8,trim);
            for(int j=0;j<3;j++)ln(u-6,y-114-j*4,u+6,y-111-j*4,bone);
            cog(u,y-138,11,t*.31f*d);
            for(int k=0;k<3;k++){
                int b=u+d*(23+29*k),v=y-88+(k%2)*11;
                ln(b,y-163,b,v,trim);
                for(int z=-8;z<=8;z++){
                    int a0=3+std::abs(z);
                    box(b+z,v+a0,1,15-a0,mix(brass,shade,std::abs(z)*.085f));
                }
                ln(b-9,v+15,b+9,v+15,bone);dot(b,v+18,2,bronzeLamp());
                if(on)halo(b,v+18,19,hot,.19f);
            }
            int a0=x+67*d;
            for(int k=0;k<2;k++){
                int h=y-50-k*6;
                for(int i=0;i<=43;i++){
                    int prongX=a0+d*i;
                    int v=h-i-int(std::sin(i*.04f)*8);
                    box(prongX,v,2,7-i/9,k?lit:bone);
                    if(i==13||i==26||i==37){
                        stroke(prongX,v,prongX+d*5,v-15,2,k?lit:bone);
                        ln(prongX+d*5,v-15,prongX+d*7,v-26,bone);
                    }
                }
            }
        }
        chainCurve(x-141,y-142,x+141,y-142,on?70:30,0);
        for(int k=-3;k<=3;k++){
            int u=x+k*17,v=y-(on?13:105-k*k);
            ln(u,y-136,u,v,trim);
            timber(u-4,v,9,112,plank);box(u-4,v,9,3,brass);
            if(!on)for(int j:{31,59,75})ln(u-4,v+j,u+4,v+j,trim);
        }
        if(!on)for(int k:{29,77})timber(x-65,y-k,131,7,woodTone());
        else for(int k=0;k<9;k++){
            int u=x+int(hash(k,11)%118)-59,v=y-17-k*9;
            orb(u,v,4,2,lit);halo(u,v,12,hot,.09f);
        }
    }
    void ferry(int x,int y,bool on){
        for(int d:{-1,1}){
            int u=x+d*219;
            pier(u,y+43,136);timber(u-66,y-42,133,10,plank);
            for(int j:{-1,1}){
                timber(u+j*43-4,y-65,8,120,plank);
                for(int k=0;k<4;k++)ln(u+j*43-5,y-61+k*4,u+j*43+4,y-57+k*4,trim);
            }
            cask(u-22,y-42,32);cask(u+26,y-42,24);
            lantern(u,y-112,27);
            chainCurve(u,y-103,x+119*d,y-(on?9:38),28,0);
        }
        int hull=x+(on?int(18*std::sin(.65f*t))+28:0);
        int floor=y-5+int(2*std::sin(t*1.43f));
        for(int i=-123;i<=123;i++){
            int lip=(i*i)/331;
            int bottom=std::max(2,35-lip/2);
            int v=floor-23-lip/2;
            box(hull+i,v,1,bottom+6,woodTone());
            for(int k=0;k<bottom;k+=7){
                px(hull+i,v+k,plank);
                if(i%11==0)px(hull+i,v+k+3,bone);
            }
            box(hull+i,v,1,2,trim);px(hull+i,v-1,brass);
        }
        for(int d:{-1,1})timber(hull+d*49-3,floor-94,6,76,trim);
        for(int i=-64;i<=64;i++){
            int roof=floor-99+(i*i)/181;
            box(hull+i,roof,1,10,loom);px(hull+i,roof,brass);
            if(i%7==0)box(hull+i,roof,1,13,trim);
        }
        for(int k=0;k<7;k++)lantern(hull-45+15*k,floor-84,9,(on||other)?.8f:.25f);
        float a=.49f+.11f*std::sin(t*2);
        int u=hull+73,v=floor-31;
        stroke(u-54,v-36,u+int(std::cos(a)*74),v+int(std::sin(a)*74),1,bone);
        for(int n=44;n<75;n++)box(u+int(n*std::cos(a)),v+int(n*std::sin(a))-3,2,7,trim);
        if(on||other)for(int k=0;k<28;k++){
            int one=x+(k*41+int(t*8))%463-232;
            int h=floor-12-int(24*(.7f+.7f*std::sin(k*6.01f+t*.91f)));
            if(on)h-=int(hash(k,71)%58);
            dot(one,h,1,hot);halo(one,h,9,hot,.26f);
        }
    }
    void observatory(int x,int y,bool on){
        for(int d:{-1,1}){
            int u=x+197*d;
            pier(u,y+21,79,22);
            curved(u,y-94,37,7,wall,trim);
            for(int j:{-1,1})timber(u+j*37-3,y-98,7,94,trim);
            for(int j=-2;j<=2;j++){
                int a=u+j*12;
                ln(a,y-125,a,y-73,lit);
                ln(a-4,y-115,a+3,y-122,lit);
                px(a,y-72,bone);
            }
            int v=y-73;
            C light=on?hot:other?Teal:bone;
            float b=on?.58f*d:(-.39f+.13f*std::sin(t*.9f))*d;
            for(int j=31;j>19;j--)hoop(u,v,11,j,j<24?lit:j%3?brass:shade,b);
            hoop(u,v,7,18,light,b);
            int f=on?x:x+105*d;
            for(int k=-2;k<=2;k++)ln(u,v+k,f,y-(on?115:17)+k,k?lit:light);
            if(on||other)halo(u,v,32,light,.23f);
        }
        int c=y-108;
        for(int i:{-2,-1,0,1,2}){
            int u=x+i*32;
            timber(u-3,c+11,7,145,plank);
            cog(u,c+45+4*(i%2),12,t*(i%2?-.5f:.5f));
            ln(u,c+55,x,c,lit);
        }
        dot(x,c,52,shade);
        for(int i=0;i<3;i++)hoop(x,c,55-i*4,54-i*4,i?trim:brass);
        for(int k=0;k<36;k++){
            float a=k*.174533f;
            int r0=k%3==0?37:41;
            ln(x+int(44*std::sin(a)),c+int(44*std::cos(a)),x+int(r0*std::sin(a)),c+int(r0*std::cos(a)),k%3==0?bone:lit);
        }
        float move=on?t*1.65f:other?t*.35f:.89f;
        for(int d:{-1,1}){
            float b=d*move*(d>0?.23f:1);
            int u=x+int(31*std::cos(b)),v=c+int(31*std::sin(b));
            ln(x,c,u,v,bone);gemAt(u,v,3,hot,lit);
            hoop(x,c,34,13,trim,b);
        }
        int phase=int(t*9)%34;
        bool litNow=on&&phase<15&&phase%5<3;
        gemAt(x,c,10,litNow?White:hot,shade);
        halo(x,c,litNow?57:29,hot,litNow?.57f:.19f);
        if(on){
            ln(x,c,x+155,c-84,litNow?White:lit);
            ln(x,c+1,x+155,c-83,hot);
        }
    }
    void nursery(int x,int y,bool on){
        for(int d:{-1,1}){
            int u=x+d*206;
            // A greenhouse bench with exposed knees, drainage and a canopy.
            for(int side:{-1,1}){
                int edge=u+side*56;
                timber(edge-4,y-195,9,291,woodTone());
                ln(edge-2,y-193,edge-2,y+96,trim);
                for(int v0=0;v0<78;v0+=18)timber(edge-6,y+v0,13,4,plank);
                for(int h:{183,119,42,12})timber(edge-6,y-h,13,6,plank);
                stroke(edge,y-7,edge-side*31,y-37,4,woodTone());
                stroke(edge,y-157,edge-side*32,y-195,3,woodTone());
                ln(edge,y-8,edge-side*30,y-38,trim);
                ln(edge,y-157,edge-side*31,y-195,trim);
                for(int k=0;k<4;k++){
                    int v=y-12+4*k;
                    ln(edge-3-k,v,edge+4+k,v,lit);
                }
            }
            timber(u-66,y-199,133,9,plank);
            for(int k=-65;k<=65;k++){
                int z=(65*65-k*k)/181;
                box(u+k,y-197-z,1,4,k%7?woodTone():brass);
                if(k%14==0)box(u+k,y-196-z,2,z,shade);
            }
            for(int i=0;i<13;i++){
                int v=y-18-i*10;
                int a=u+int(std::sin(i*.42f)*31);
                stroke(u,y-19,a,v,8-i/2,woodTone());
                ln(u,y-19,a,v,trim);
            }
            timber(u-62,y-38,125,6,plank);
            for(int i=0;i<5;i++){
                int a=u-44+i*22;
                box(a-7,y-53,14,15,shade);box(a-6,y-55,12,13,lit);box(a-7,y-56,14,2,trim);
                int h=8+int(hash(i,8)%23);
                ln(a,y-56,a+d*6,y-56-h,0x6b987b);
                orb(a+5*d,y-57-h,4,2,on||other?0xafd380:0x75a289);
                orb(a,y-54-h/2,4,2,0x4c826a);
            }
            for(int j=-1;j<=1;j++){
                int a=u+j*33,v=y-109-(j+1)*11;
                ln(a,y-193,a,v,bone);
                orb(a,v,10,7,woodTone());orb(a,v-4,9,5,lit);
                ln(a-10,v-4,a+10,v-4,bone);gemAt(a,v+4,2,hot,brass);
            }
        }
        // A twisted root arch carries the two hanging gardens.
        for(int d:{1,-1}){
            for(int j=0;j<6;j++){
                int a=x+d*(j*11+10);
                int b=x+d*(27+j*17);
                ln(a,y-8-j*7,b,y+13+j*4,j%2?woodTone():trim);
                ln(a,y-9-j*7,b+1,y+17+j*4,woodTone());
            }
            for(int k=0;k<4;k++){
                int a=x+(19+k*20)*d,b=y-90-k*16;
                int dir=(k%2?1:-1)*d,tip=a+dir*17;
                stroke(a,b,tip,b-44,2,woodTone());
                ln(a,b,tip,b-43,trim);
                for(int n=-3;n<=3;n++){
                    int u=tip+int(hash(k+2*d,n+37)%21)-10;
                    int v=b-51+int(hash(n+k,k)%15);
                    orb(u,v,4,3,other?0x427779:0x536943);
                    ln(u-4,v-2,u+2,v-2,on?0xe8bb98:0x8b9873);
                }
                if(other||on)gemAt(tip,b-49,2,hot,bone);
                if(k!=0)ln(tip,b-40,tip,b-22,0x569886);
            }
            for(int j=-1;j<=1;j++){
                int ox=x+8*j,oy=y;
                for(int k=1;k<54;k++){
                    int a=x+8*j+d*int(.054f*k*k+5*std::sin(k*.24f+j)),v=y-3*k-6*j;
                    stroke(ox,oy,a,v,1+(53-k)/10,woodTone());
                    ln(ox,oy+1,a,v+1,j==1?lit:trim);
                    if(k>23&&k%3==0){
                        int t0=int(hash(k,j+12)%23);
                        int h=v-6-t0;
                        ln(a,v,a-8*d,h,woodTone());
                        orb(a-9*d,h,9,4,other?0x366474:0x416251);
                        for(int b=-3;b<=3;b++){
                            int xx=a-8*d+int(hash(k,b+3)%21)-10;
                            int yy=h+int(hash(b+8,k)%12)-7;
                            C leaf=on?(b%2?0xffac98:0xffe2ae):b%2?0x80a176:0x597869;
                            orb(xx,yy,2,2,leaf);
                            if(on)px(xx-1,yy-1,0xfff1cf);
                        }
                    }
                    ox=a;oy=v;
                }
            }
        }
        int a=x+(on?int(4*std::sin(t*1.4f)):0),v=y-63;
        for(int d:{-1,1})ln(x+d*39,y-138,a+d*31,v,bone);
        for(int j=-35;j<=35;j++){
            int dy=(j*j)/76;
            box(a+j,v-dy,1,15,woodTone());px(a+j,v-dy,brass);
            if(j%4==0)box(a+j,v+2-dy,1,9,trim);
        }
        orb(a,v-4,26,4,other?0x8babc2:0xd2a78f);ln(a-13,v-5,a+14,v-3,0xda6660);
        for(int d:{-1,1})gemAt(a+d*11,v-5,4,on?Gold:lit,shade);
        if(on)halo(a,v,47,hot,.22f);
    }
    void pump(int x,int y,int progress){
        for(int i=0;i<3;i++){
            int u=x+90*(i-1);
            C color=other?(i==1?0x51738a:0x54819c):i==0?0x934539:i==1?0x464258:0xa99f90;
            C gleam=other?0x9ddce0:i==2?0xf4e9c6:i==0?0xe7784d:0x877a79;
            int c=y-113+(i==1?22:0);
            pipe(x-311,y-168-i*16,u,y-168-i*16,6,color,gleam);
            pipe(u,y-168-i*16,u,c,11,color,gleam);
            pipe(u,c,u,y+12,11,color,gleam);
            pipe(u,c+41,x+317,c+41-i*9,6,color,gleam);
            bool awake=progress>i;
            int v=c+5;
            dot(u,v,29,shade);hoop(u,v,27,27,trim);
            cog(u,v,24,(awake?.95f:.08f)*t*(i%2?1:-1));
            dot(u,v,12,wall);hoop(u,v,10,10,awake?hot:brass);
            float b=awake?-.91f:.66f;
            ln(u,v,u+int(9*std::sin(b)),v-int(9*std::cos(b)),awake?hot:bone);
            if(awake){
                halo(u,v,34,hot,.22f);
                for(int k=0;k<18;k++){
                    int a=(int(t*26)+5*k)%81,xx=u+14+k%9+int(a*.13f*std::sin(k+t));
                    px(xx,c-14-a,mix(gleam,wall,a*.011f));
                }
            }
        }
        for(int d:{1,-1}){
            int u=x+d*196;
            mason(u-34,y-144,68,174,817+d);
            int v=y-87;
            orb(u,v,24,49,shade);orb(u,v,22,47,plank);
            for(int a=-19;a<=19;a++){
                int h=34+int(std::sqrt(float(400-a*a))*.6f);
                box(u+a,v-h,1,h*2,mix(wall,lit,.75f-.73f*std::abs(a)/20));
                int head=v+30-progress*19+int(std::sin(a*.25f+t*1.8f)*2);
                box(u+a,head,1,v+h-head,other?0x467194:0x916342);
                px(u+a,head,bone);
            }
            for(int j=-2;j<=2;j++)box(u-25,v+j*15,51,3,shade);
            pipe(u,v-83,u,v-49,5,brass,bone);
            cog(u,y-25,16,t*(progress==3?d*.74f:.07f));
        }
    }

    void archivePress(int x,int y,int step,bool final){
        for(int d:{-1,1}){
            int u=x+d*198;
            pier(u+49*d,y+22,204,9);
            for(int side:{-1,1}){
                int edge=u+side*43;
                timber(edge-3,y-158,7,254,plank);
                ln(edge-1,y-155,edge-1,y+96,trim);
                for(int v0=9;v0<78;v0+=21)timber(edge-5,y+v0,11,4,plank);
                timber(edge-6,y-17,13,16,shade);
                timber(edge-6,y-157,13,7,brass);
                stroke(edge,y-6,u,y-32,3,woodTone());
                ln(edge,y-8,u,y-34,lit);
            }
            timber(u-47,y-158,95,4,plank);
            chainCurve(u-46,y-155,u+46,y-154,7,0);
            for(int k=0;k<4;k++){
                int v=y-32-k*32;
                timber(u-44,v,89,7,plank);
                for(int b=0;b<11;b++){
                    unsigned n=hash(b+49*d,k);
                    int z=u-40+7*b,h=14+int(n%11);
                    if(n%9==0)continue;
                    C book=n%3==0?loom:n%3==1?trim:lit;
                    box(z,v-h,6,h,mix(book,shade,.33f));box(z,v-h,1,h,book);
                    ln(z,v-4,z+4,v-4,brass);if(n%2==1)ln(z,v-h+2,z+4,v-h+2,bone);
                }
            }
            int a=x+d*84;
            pier(a,y+9,192);
            if(!final)glass(a,y-74,9,54);
            else chainCurve(u,y-162,a,y-116,28,9);
            for(int k=0;k<6;k++){
                int b=x+d*(64+k*12);
                int v=y-63-k*7;
                ln(b,v-88,b,v,lit);
                orb(b,v,5,8,other?0x84a7b3:0xbe996e);
                ln(b-4,v-2,b+3,v-2,plank);px(b,v+9,hot);
            }
        }
        int h=y-93;
        curved(x,h+10,61,8,shade,brass);
        for(int k=-52;k<=52;k++){
            int v=32+int(20*std::cos(k*.03f));
            box(x+k,h-v,1,v+62,mix(wall,Ink,.31f+.29f*std::sin(k*.03f)));
            if(k%9==0)box(x+k,h-v,1,v+62,shade);
        }
        if(final){
            for(int k=0;k<8;k++){
                float a=k*.7854f+(step==3?.28f*t:.093f*t);
                int u=x+int(std::sin(a)*49),v=h+int(std::cos(a)*42);
                ln(x,h,u,v,trim);box(u-5,v-8,11,16,k==7?bone:lit);
                for(int j=0;j<3&&k!=7;j++)box(u-3,v-5+j*3,7,1,shade);
                gemAt(u,v+5,3,k==7?White:brass,plank);
            }
            hoop(x,h,49,42,bone);hoop(x,h,53,46,trim);
            cog(x,h,24,-t*.19f);
            gemAt(x,h,9,step==3?hot:bone,shade);
            if(step==3)halo(x,h,42,hot,.4f);
        }else{
            for(int d:{-1,1}){
                int u=x+d*(26-5*step);
                ln(u,h-31,u,h-79,trim);
                C paper=other?0x698da4:0xbda480;
                for(int i=-18;i<=18;i++){
                    int top=h-33+int(2*std::cos(i*.33f));
                    int a=(i+18)%13;
                    box(u+i,top,1,64,mix(paper,wall,.18f+a*.01f));
                    for(int k=0;k<8;k++)if(i<12+(k*3)%6&&i> -14&&a!=3)
                        px(u+i,h-25+5*k,k==3?loom:plank);
                }
                gemAt(u+d*6,h+23,4,0xad4451,woodTone());
                if(other||step>1)ln(u-14,h-8,u+14,h-12,0xf88771);
                for(int i=0;i<4;i++)px(u-12+i*7,h-11,bone);
            }
            box(x-65,h+29,131,7,plank);ln(x-63,h+31,x+63,h+31,brass);
            for(int k=-4;k<=4;k++)candle(x+13*k,h+30,5+int(hash(k,31)%9));
        }
    }
    void workshop(){
        int x=wake::middle(id)*16+8-cx,y=wake::vault(id)*16-cy;
        if(x< -398||x>ScreenW+398||y< -52||y>ScreenH+236)return;
        int step=wake::finished(m,id);
        bool on=wake::together(m,id);
        int a=wake::shaft(id)*16+8-cx,b=wake::mouth(id)*16+8-cx;
        for(int d:{-1,1}){
            int u=(d<0?a:b)-d*58;
            for(int j=0;j<3;j++){
                int p=u-d*j*49;
                int h=118+int(hash(j+16,id)%78);
                if(id==1||id==4) {
                    stroke(p,y+24,p+6*d,y-h,6,woodTone());
                    for(int i=0;i<9;i++){
                        int r0=p+int(hash(i,38)%41)-20,v=y-h/2-i*6;
                        ln(p,v+21,r0,v,woodTone());orb(r0,v,8,3,lit);
                    }
                }else pier(p,y+29,h,6);
                if(j==1)lantern(p+7,y-h+38,38,.76f);
            }
            chainCurve(u+37*d,y-144,x+72*d,y-153,40,16);
        }
        if(id==0)breadLift(x,y,on);
        if(id==1)watchers(x,y,on);
        if(id==2)ferry(x,y,on);
        if(id==3)observatory(x,y,on);
        if(id==4)nursery(x,y,on);
        if(id==5)pump(x,y,step);
        if(id>=6)archivePress(x,y,step,id==7);
        if(on){
            for(int k=0;k<35;k++){
                unsigned n=hash(k,id+77);
                int u=x+int(n%405)-202,v=y-9-int(t*(4+n%6)+k*11)%134;
                if(k%7==0)gemAt(u,v,2,hot,lit);
                else px(u,v,bone);
            }
        }
    }
    void pedals(){
        if(!wake::atWork(g))return;
        int k=wake::finished(m,id);
        bool worked=wake::together(m,id),ready=m.found&wake::mark(id);
        int col[2]={wake::socket(id,k,true),wake::socket(id,k,false)};
        int x[2],y[2];
        bool held=g.vigil.braced;
        for(int i=0;i<2;i++){
            x[i]=col[i]*16+8-cx;y[i]=wake::bed(g,col[i])-cy;
        }
        if(worked||held||other){
            int steps=std::abs(x[1]-x[0])/2;
            for(int n=0;n<=steps;n++){
                int u=x[0]+(x[1]-x[0])*n/steps;
                float u0=n/float(steps),curve=std::sin(u0*3.14159f);
                int v=y[0]+(y[1]-y[0])*n/steps-12-int(curve*(44+5*std::sin(u0*7+t*1.83f)));
                int d=(n+640-int(t*30)%32)%32;
                if((n%3||d<4)&&ready)px(u,v,d<4?(held?Gold:Teal):lit);
                if(!d&&ready){dot(u,v,1,held?Gold:Teal);halo(u,v,6,Teal,.26f);}
            }
        }
        for(int i=0;i<2;i++){
            int u=x[i],v=y[i];
            bool down=worked||(!i&&held)||(i&&held&&wake::atop(g,col[i]));
            bool active=ready&&!worked&&(i?held:other);
            C key=i?Gold:Teal,tone=active||down?key:lit;
            if(id==2||id==4||id==7){
                // Copper posts continue underwater to the visible floor.
                for(int d:{1,-1}){
                    int xx=u+11*d,len=0;
                    while(len<5&&g.room().at(col[i]+d,(v+cy)/16+len)==TileKind::Water)++len;
                    for(int chain=0;chain<len*16;chain+=4)box(xx-2,v+chain,4,3,chain%8?lit:shade);
                }
            }
            hoop(u,v-2,24,5,shade);hoop(u,v-3,22,5,trim);
            int lip=down?v-4:v-9;
            ln(u-16,v-3,u-8,lip,brass);ln(u+16,v-3,u+8,lip,brass);
            box(u-16,lip,33,4,shade);box(u-15,lip+1,31,1,tone);
            for(int j=-12;j<=12;j+=6)px(u+j,lip+2,bone);
            if(other&&!i&&ready){
                faded(r,u+int(x[1]>u?1:-1)*19,lip,graftVoice[id],t,1);
            }
            if(held&&!i){
                // The moving linkage can be seen in Matter. The person cannot.
                for(int j=0;j<4;j++)hoop(u,lip-1-j*3,13-j*3,3,j%2?Teal:lit);
            }
            if(active||worked){
                int yy=lip-44-int(2*std::sin(t*3));
                halo(u,lip,33,key,.27f);
                if(!worked){
                    for(int d:{-1,1})ln(u+8*d,yy-4,u,yy+4,tone);
                    gemAt(u,yy-7,8,key,shade);
                    diamond(r,u,yy-7,3,White);halo(u,yy-6,20,key,.35f);
                    for(int a=-11;a<=11;a++)px(u+a,lip-1,key);
                    for(int n=0;n<11;n++){
                        int h=(int(t*22)+n*5)%41;
                        px(u+(n%2?-1:1)*(16+n%5),lip-h,n%2?key:bone);
                    }
                }
            }
        }
    }
