// The open palm has a counterpart in the water. Neither of the two
// living people appears here. The moving fish disturbs its own reflection.
struct StillWater:Scrawl {
    float t;
    int scene;
    StillWater(Renderer& rr,float now,int page):Scrawl{rr,0,0,2,1},t(now),scene(page){}
    void willow(int u,int e,int h,int side,bool near,int n){
        int last=u,old=e;
        C bark=near?0x09162b:0x123553;
        for(int j=0;j<h;j+=3){
            float wobble=std::sin(t*.61f+n+j*.033f);
            int a=u+int(.26f*side*j+9*wobble);
            int v=e+j;
            seg(last,old,a,v,bark,near?2:1);
            if(j%6==0){
                int hand=(j%12==0?-1:1)*side;
                int end=a+hand*(4+j%5+int(3*wobble));
                int tip=v+(near?13:7)+n%4;
                C leaf=near?0x125069:0x26637c;
                fill(bark,{{a,v},{end,v+3},{end+hand,tip},{end-hand*4,v+7}});
                seg(a,v,end,v+5,leaf);seg(end,v+5,end,tip-2,mix(leaf,bark,.37f));
                if(n%4==2)p(end,tip-2,0x5fbea9);
            }
            last=a;old=v;
        }
    }
    void koi(int u,int e,int scale,int face,int id){
        Scrawl f{r,u*2,e*2,scale,face};
        float now=t*(1.74f+id*.06f)+id;
        C line=0x0d253c,hi=id?0x83e9d3:0xffdd91,lit=id?0x4295ae:0xd06944;
        int axis[60]{};
        for(int j=0;j<60;j++)axis[j]=int(11*std::cos(.105f*j-now)*j*j/3600.f);
        int dx=-42,dy=axis[42],end=axis[59];
        f.fill(lit,{{dx+4,dy},{-51,end-10},{-65,end-15},{-58,end-4},{-53,end},{-64,end+13},{-52,end+9}});
        f.pen(hi,{{dx,dy},{-51,end-9},{-64,end-14},{-58,end-5}});
        f.pen(hi,{{dx+2,dy},{-52,end+8},{-64,end+13}});
        for(int s:{-1,1}){
            int a=axis[12],fin=a+s*int(17+std::sin(now*2)*2);
            f.fill(lit,{{-13,a+s*6},{-22,fin},{-29,fin},{-25,a+s*4}});
            f.pen(hi,{{-14,a+s*7},{-23,fin},{-29,fin}});
        }
        for(int j=44;j>=0;j--){
            int w=2+int(8*std::sin(std::pow((j+1)/45.f,.66f)*3.14159f));
            int v=axis[j];
            f.b(-j,v-w-1,1,w*2+3,line);
            for(int c=-w;c<=w;c++){
                float offset=(c+1)/float(w);
                C tint=mix(hi,lit,.08f+.93f*offset*offset);
                if((j-8)*(j-8)+(c-2)*(c-2)<16||
                   (j-19)*(j-19)+(c+2)*(c+2)<35||
                   (j-33)*(j-33)+(c-1)*(c-1)<19)tint=lit;
                if(j>16&&j%4==0&&(c+15+j/4%2)%3==0)tint=mix(tint,line,.37f);
                f.p(-j,v+c,tint);
            }
        }
        for(int s:{-1,1}){
            f.oval(-5,s*4,2,2,line);f.p(-4,s*4,hi);
            f.pen(line,{{-10,s*5},{-14,s*2},{-14,0}});
            f.pen(hi,{{-1,s*2},{5,s*3},{9,s*7}});
        }
        f.pen(hi,{{-17,0},{-27,axis[27]-1},{-38,axis[38]}},2);
        f.gleam(-13,0,33,hi,.19f);
    }
    void pool(){
        for(int j=14;j<211;j++){
            float v=(j-95.f)/164.f;
            C base=mix(0x143e57,0x0b152d,std::min(1.f,.43f+v*v*1.47f+.18f*std::sin(j*.04f)));
            b(0,j,480,1,base);
            for(int i=-1;i<18;i++){
                float wave=std::sin(j*.081f+i*.28f+t*.67f);
                int u=int(hash(j,i)%29)+i*29+int(3*wave);
                int w=int(hash(i,j)%16)+3;
                b(u,j,w,1,mix(base,0x38839b,.08f+.07f*wave));
            }
            // The old lanterns are reflected near the banks. Keep the
            // centre quiet so even two crossing strokes remain legible.
            for(int i:{-1,1}){
                float h=.5f+.5f*std::sin(j*.19f+i*t*1.31f);
                int a=236+i*(168+scene*3)+int(7*h+5*std::sin(t+j*.8f)+int(hash(i,j)%13)-6);
                int w=2+int(13*h);
                r.blend((a-w)*2,j*2,w*4,2,i==1?0x68ffd8:0xffb25e,.17f*h+.02f);
            }
        }
        int e=54+int(8*std::sin(t*1.08f));
        koi(121+int(25*std::sin(t*.52f)),e+5,3,1,0);
        koi(353+int(23*std::cos(t*.37f)),194-e,3,-1,1);
        for(int h=0;h<2;h++)for(int n=0;n<19;n++){
            int a=n%2?16:460;
            willow(a+int(hash(n,h)%94)-34,-36+int(hash(h,n)%29),41+int(hash(n+4,h)%76),
                   n%2?1:-1,h==1,n);
        }
        for(int j=0;j<32;j++){
            float phi=j+t*.74f;
            int a=(int(hash(j,44)%474)+int(t*3+j*.4f))%482;
            int v=38+int(hash(j,45)%152)+int(3*std::cos(phi));
            if(a>140&&a<336)continue;
            int sway=int(std::cos(phi)*4);
            pen(j%4?0x99745a:0xf8d7a0,{{a-1,v},{a+sway,v+1},{a+sway+1,v+3}},2);
            if(j%4==0)gleam(a,v,10,0xffcc6e,.22f);
        }
    }
};
