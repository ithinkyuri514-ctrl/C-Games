    void tower(int u,int v,int w,int end){
        int cap=gy(end);
        if(cap<=v||v>r.height||cap<0)return;
        C grey=mix(plaster,iron,.28f);
        // Continue piers down to a building in the same screen space. Each
        // course is indexed from the roof so that crossing a scroll boundary
        // never changes the stonework.
        for(int j=v;j<cap;j+=88){
            if(j>565||j<-119)continue;
            int row=(j-v)/88;
            int span=w+(row%3==1?4:0);
            if(k==4){
                for(int n=-2;n<=2;n++){
                    int a=u+n*18;
                    duct(a,j,99,8,n%2?trim:plaster);
                    if(row%2==0)light(a,j+21,11,n==0,2);
                }
                for(int s:{-1,1})plank(u+s*span,j+4,u-s*span,j+89,5,false);
                band(u,j,span+6,trim);
                if(row%2==1)wheel(u,j+45,29,t*.46f,trim,8);
            }else if(k==2||k==3||k==1){
                wall(u,j+91,span,92,167+row,true);
                for(int n=-1;n<=1;n++){
                    int x1=u+n*(w/2+3);
                    if(row%3==0&&n==0){
                        wheel(x1,j+48,15,t*.03f,dust,10);
                        pin(x1,j+48,4,true);
                    }else glass(x1,j+69,5,37,n==0&&row%3==1,true);
                }
                band(u,j+1,span+5,trim);
                if(k==3)for(int n:{-1,1})duct(u+n*(span+9),j,91,6,grey);
            }else{
                for(int s:{-1,1}){
                    int x1=u+s*(w-4);
                    plank(x1,j-2,x1,j+91,9);
                    plank(x1,j,u,j+49,5);
                    plank(x1,j+92,u,j+49,5);
                }
                wheel(u,j+48,21,(row%2?-1:1)*t*.48f,trim,10);
                b(u-1,j,3,88,iron);
                pin(u,j+48,3,soul||row%3==0);
                band(u,j,w,trim);
            }
            if(k==1&&row%2==0)for(int s:{-1,1})pennons(u+s*(span-8),j+2,s,soul?glassBlue:roof,73,s);
        }
    }
    void frigate(int u,int v){
        // A top-heavy mail cutter lifted by two separately tethered envelopes.
        for(int s:{-1,1}){
            int a=u+s*68,e=v-166+(s>0?17:-13);
            balloon(a,e,61,48,s==1?roof:mix(roof,gleamEdge,.33f),soul);
            for(int j:{-1,1})seg(a+37*j,e+99,a+19*j,v,trim,2);
            light(a-15,e+100,19,true,3);
        }
        plank(u-11,v-196,u-11,v+9,7);
        pennant(u-11,v-202,1,soul?glassBlue:0xc74432,72,true);
        plank(u-71,v-104,u+48,v-111,4,true);
        for(int i=0;i<63;i++){
            int w=52+int(8*std::sin(i*.05f));
            int l=u-12-w,ny=v-101+i;
            for(int n=0;n<w*2;n++){
                float fold=.16f*std::cos(n*.19f+t*1.7f)+.23f;
                C cloth=(n<6||n>w*2-6||i<4||i>57)?roof:soul?0x67bdd6:0xffca87;
                p(l+n,ny-n*7/(w*2)+int(3*std::sin(n*.049f)),mix(cloth,iron,fold));
            }
        }
        palm(u-30,v-71,-1,false,roof);palm(u+7,v-71,1,true,glassBlue);
        for(int i:{-1,1}){
            int dx=i>0?0:23;
            rope(u-12,v-159,u+i*(111+dx),v-12,14,iron,2);
            plank(u+86*i,v,u+129*i,v-31,5);
            pin(u+127*i,v-30,3,true);
        }
        gondola(u,v,103,56,roof);
        for(int j=-1;j<=1;j++){
            int a=u+j*28;
            b(a-5,v+47,11,30,dust);wheel(a,v+65,15,(j?1:-1)*t,trim,5);
        }
    }
    void falcon(int u,int v,int side){
        // The weather birds leave their old plinths only in the Veil.
        Scrawl f{r,u,v,1,side};
        int beat=soul?int(std::sin(4*t)*15):0;
        C vein=soul?0x80f9ed:0xe9bc76,bronze=soul?0x5a9ec1:0x93664a;
        f.fill(iron,{{-6,0},{-21,-29},{-59,-55+beat},{-32,-58+beat},{-13,-52},{6,-30},{10,-24},{22,-20},{26,-13},{15,-14},{12,-5},{2,-1},{-18,19}});
        f.fill(bronze,{{-6,-2},{-19,-30},{-55,-55+beat},{-29,-55+beat},{-15,-50},{5,-29},{9,-22},{20,-18},{11,-16},{9,-6}});
        for(int j=0;j<5;j++){
            f.pen(j%2?vein:dust,{{1-j*4,-8-j*4},{-18-j*4,-30-j*4},{-53+j*6,-54+beat-j}},2);
        }
        f.fill(vein,{{0,-2},{3,-24},{10,-25},{19,-20},{9,-17},{7,-7}});
        f.seg(19,-19,25,-14,gleamEdge,2);
        f.oval(11,-21,2,2,iron);f.p(12,-21,pale);
        f.seg(1,-3,-17,15,dust,4);f.seg(-5,-1,-23,12,vein,2);
        if(soul)f.gleam(0,-15,47,lamp,.33f);
    }
    void rookery(int u,int v){
        tower(u,v+38,41,16);
        for(int s:{-1,1}){
            int a=u+66*s;
            int rise=soul?int(23*std::sin(t*2+4*s)):0;
            wall(a,v+18,23,129,35+s,true);
            glass(a,v-38,8,48,soul||s<0,true);
            band(a,v-116,29,gleamEdge);
            falcon(a,v-125-(soul?34+rise:0),s);
            plank(a,v-14,u+s*38,v+77,7);
            pennons(a+s*9,v+3,s,roof,94,s+7);
        }
        rim(u,v-29,58,76,iron,11,0,32,64);
        rim(u,v-28,58,76,trim,7,0,32,64);
        rim(u,v-29,57,73,gleamEdge,2,0,32,64);
        for(int i=-4;i<=4;i++){
            int x1=u+i*11,y1=v-106+i*i*2;
            b(x1-1,y1,3,26+((i&1)?11:0),iron);
            b(x1,y1,1,21,trim);
            if(i%2==0)pin(x1,y1+26,2,i!=0);
        }
        light(u,v-102,34,true,6);
        for(int j=-3;j<=3;j++)if(std::abs(j)>1){
            int a=u+j*24;
            b(a-7,v-14,15,16,iron);b(a-6,v-12,13,13,plaster);band(a,v-15,8,dust);
        }
        for(int j=1;j<=4;j++)band(u,v+j*6,84-j*6,dust);
    }
    void books(int u,int v,int n){
        for(int j=0;j<n;j++){
            int a=u+int(hash(j,91)%138)-69;
            int e=v-34-int(hash(j,33)%125);
            if(soul){a+=int(11*std::cos(t*.8f+j));e+=int(14*std::sin(t*1.1f+j));}
            C paper=soul?0x91ccdb:0xc09e6d;
            if(j%3==0){
                fill(dust,{{a-12,e-7},{a,e-4},{a+12,e-10},{a+9,e+3},{a,e+6},{a-9,e+5}});
                fill(paper,{{a-11,e-7},{a,e-5},{a+11,e-10},{a+8,e+1},{a,e+4},{a-8,e+3}});
                seg(a,e-5,a,e+4,ash);
            }else{
                b(a-4,e-6,8,12,iron);b(a-3,e-6,7,11,paper);
                for(int h=-4;h<4;h+=3)b(a-2,e+h,4,1,dust);
            }
        }
    }
    void library(int u,int v){
        tower(u,v+25,37,7);
        for(int s:{-1,1}){
            int a=u+74*s;
            plank(a,v-152,a,v,6);
            plank(a,v-91,u+36*s,v-124,5);
            for(int j=0;j<4;j++){
                int e=v-9-27*j;
                b(a-26,e-26,52,27,iron);
                for(int h=0;h<12;h++){
                    int tall=8+int(hash(h,j)%13);
                    C hue=h%3==0?glassBlue:h%3==1?0x894749:0xa87750;
                    b(a-23+h*4,e-tall-3,3,tall,hue);
                    b(a-23+h*4,e-8,3,1,gleamEdge);
                }
                band(a,e-3,27,trim);
            }
            light(a+s*30,v-115,45,true);
        }
        for(int j=0;j<2;j++)rim(u,v-127,98-j*9,71-j*12,j?gleamEdge:trim,j?2:6,0,32,64);
        if(!soul)stars(u,v-99,57);
        else{
            for(int i=0;i<4;i++)rim(u,v-97,23+12*i,21+8*i,mix(lamp,dust,.6f),1,i%2?9:-11);
            books(u,v,21);gleam(u,v-97,62,lamp,.38f);
        }
        for(int j=-2;j<=2;j++)plank(u+j*47,v,u+j*19,v+44,7);
        band(u,v+12,93,trim);
    }
    #include "render_roof_crown.inc"
