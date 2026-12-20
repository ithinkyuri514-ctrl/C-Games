    void rose(int u,int v,int w,bool lit0)const{
        C brass=soul?0x668699:0x9f735c,gold=soul?0x97d3cf:0xd5a565;
        oval(u,v,w+8,w+8,shadow);oval(u,v,w+4,w+4,brass);
        oval(u,v,w,w,shadow);
        for(int k=0;k<16;k++){
            float phase=k*.392699f;
            int a=u+int((w*.75f)*std::cos(phase)),j=v+int((w*.75f)*std::sin(phase));
            int h=u+int((w*.91f)*std::cos(phase)),q=v+int((w*.91f)*std::sin(phase));
            C color=k%2?(soul?0x4c94b0:0xb3504e):(soul?0x536a9c:0x5f5686);
            seg(u,v,a,j,brass,w/5);seg(u,v,a,j,color,w/6);
            oval(a,j,w/8,w/8,color);oval(h,q,3,3,lit0?gold:brass);
            if(k%4==0)seg(u,v,a,j,gold,2);
        }
        oval(u,v,w/3,w/3,shadow);oval(u,v,w/3-4,w/3-4,brass);
        oval(u,v,w/3-7,w/3-7,0x486886);
        for(int k=0;k<8;k++){
            int h=u+int(w*.243f*std::cos(k*.785398f)),q=v+int(w*.243f*std::sin(k*.785398f));
            seg(u,v,h,q,lit0?gold:brass,3);
        }
        if(lit0){gleam(u,v,w*3/2,gold,.24f);star(u,v,7,0xffefac);}
    }
    void organ(int u,int v,int count,int dir)const{
        C pew=soul?0x48507a:0x634055,brass=soul?0x678494:0x997457;
        for(int j=0;j<count;j++){
            int h=70+(count-j)*14+int(13*std::sin(j*.7f));
            int a=u+j*dir*13;
            b(a-7,v-h,14,h+55,shadow);b(a-5,v-h,10,h,brass);
            b(a+1,v-h,4,h,pew);b(a-3,v-h,1,h,0xdbab85);
            for(int k=0;k<11;k++)b(a-5+k,v-h-k,1,k+1,k<6?brass:pew);
            seg(a-6,v-h,a+5,v-h-11,opal);
            b(a-5,v-34,11,10,shadow);b(a-5,v-23,11,3,opal);
            int note=(j+int(t*4))%count;
            if((lit||free)&&note<=2){
                b(a-3,v-32,7,3,opal);gleam(a,v-28,15,opal,.3f);
                b(a,v-h-note*9-17,1,8,opal);oval(a-2,v-h-note*9-10,2,2,opal);
            }
        }
        int a=dir<0?u-count*13:u;
        b(a-5,v,count*13+16,142,pew);b(a-4,v,count*13+11,5,brass);
        for(int j=0;j<count*2;j++){
            b(a+j*6,v+9,5,18,0xa18f83);if(j%7!=1&&j%7!=4)b(a+j*6+3,v+9,3,11,shadow);
        }
    }
    void ivory(){
        for(int k=0;k<6;k++){
            int u=122+k*188;
            b(u-12,-30,24,438,shadow);
            for(int j=0;j<=6;j++)nimbus(u+94,191,89+j,184+j,shadow);
            for(int j=-1;j<=1;j++)b(u+j*7,3,2,391,0x52445d);
            for(int j=0;j<=2;j++)b(u-19+j*2,79+j*6,38-j*4,5,j==2?0x946766:shadow);
            rose(u+94,95,69,free||lit||k%2);
        }
        screen(0,-16,1280,459,mix(shadow,undertone,.42f),.43f);
        organ(192,298,14,1);organ(1123,264,14,-1);
        for(int j=-1;j<=1;j++)shafts(633+247*j,119,360,-54,opal,.135f);
        catenary(170,76,458,17,91,shadow,19);catenary(855,53,1123,66,81,shadow,19);
        screen(0,-16,1280,444,shadow,.19f);
        int u=386+int((soul?52:3)*std::sin(.19f*t));
        int v=(soul?150:144)+int((soul?13:1)*std::sin(.46f*t+3));
        int length=419;
        WhaleArt(r,soul?t:.6f,soul).draw(tx(u),ty(v),length,free);
        if(!soul){
            for(int j=0;j<2;j++)for(int k=0;k<8;k++){
                int gap=length*7/100;
                int a=u+length*(22+7*k)/100,z0=v+16+int(5*std::sin(k*.8f))+11*j;
                if(k)catenary(a-gap,z0-1-int(4*std::cos(k*.8f)),a,z0,6,0x976d54);
                int blink=(k+8+2*j-int(t*3)%8)%8;
                if(free||lit)gleam(a,z0,13+int(blink==0)*11,Gold,blink==0?.32f:.11f);
                diamond(r,tx(a),ty(z0),3,0x4e3e39);
                diamond(r,tx(a),ty(z0),2,free||lit?(blink<=1?0xffd780:0xbe773f):0x8b7360);
                if(free||lit)p(a,z0,White);
            }
        }
    }
