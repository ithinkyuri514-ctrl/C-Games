    void attic(int u,int v,int w,int h,bool lit,int style=0){
        C sill=style?iron:roof;
        b(u-w-2,v-2,2*w+5,h+5,sill);
        if(style){
            oval(u,v,w+2,w+2,sill);oval(u,v,w,w,lit?glass:wall);
            arc(u,v,w+1,w+1,trim,1,32,64);
        }
        b(u-w,v,w*2+1,h,lit?glass:wall);
        for(int j=-w+1;j<=w-1;j+=3)seg(u+j,v,u+j,v+h-2,lit?shine:brick);
        if(lit){
            b(u-w+1,v+h/2,w*2-1,h/2-1,lamp);
            b(u-w+1,v+h-3,w*2-1,2,shine);
        }
        b(u,v-(style?w:0),1,h+(style?w:0),sill);
        b(u-w,v+h/3,2*w+1,1,sill);
        seg(u-w-3,v+h+2,u+w+3,v+h+2,trim);
        if(lit)gleam(u,v+h*2/3,w*4,lamp,.27f);
    }
    void washing(int left,int right,int v){
        link(left,v,right,v-2,9,trim);
        int mid=(left+right)/2;
        for(int j=-1;j<=1;j++){
            int u=mid+j*(right-left)/4,top=v+(j?5:8);
            int drift=sine(t*2+j,3);
            if(j){
                b(u-5,top,11,14,j==1?brick:trim);
                b(u-5,top,9,3,j==1?trim:brick);
                b(u-5,top+10,10,1,mist);
            }else{
                C cloth=ghost?0x78bdd5:0xffd7a3;
                fill(cloth,{{u-4,top},{u,top+2},{u+5,top},{u+12+drift,top+7},
                   {u+9+drift,top+10},{u+5,top+7},{u+6+drift,top+18},{u-6+drift,top+17},
                   {u-5,top+7},{u-10+drift,top+10},{u-12+drift,top+6}});
                seg(u-4,top+7,u-3+drift,top+16,trim,2);seg(u+3,top,u+5,top+6,shine);
                seg(u-6+drift,top+16,u+5+drift,top+17,mist);
            }
            for(int q:{-4,4})b(u+q,top-2,2,5,roof);
        }
    }
    void gable(int u,int v,int w,int height,int steep,int accent){
        // Narrow, waterlogged half-timbered dwellings. The cellar windows
        // disappear at the reflection line, except for the lantern upstairs.
        int top=v-height;
        C side=accent==1?wall:brick,slope=accent==2?glass:trim;
        b(u-w,top,2*w,height,side);
        b(u-w,top,2*w/3,height,mix(side,roof,.26f));
        for(int j=2;j<height;j+=4){
            unsigned z0=hash(u,j);
            b(u-w+int(z0%w),top+j,int(z0%9)+3,1,wall);
            b(u+int(z0%w),top+j,5,1,trim);
        }
        for(int q:{-1,1}){
            b(u+q*(w-1)-2,top,4,height+5,roof);
            seg(u+q*w,top+1,u+q*w,top+height-1,trim);
            b(u+q*(w-1)-1,top-3,2,10,iron);
        }
        for(int j=0;j<height/26;j++){
            int k=top+26*j;
            for(int q:{-1,1}){
                seg(u,k+23,u+q*(w-3),k+1,roof,2);
                attic(u+q*(w/2),k+6,std::max(2,w/4),13,(hash(j+q,u)%5<2)!=ghost,j==0);
            }
            b(u-w-3,k+22,2*w+7,4,roof);b(u-w-4,k+22,w*2+8,1,slope);
        }
        b(u+w-12,top-steep+1,7,steep,wall);b(u+w-13,top-steep,9,3,trim);
        fill(roof,{{u-w-8,top+3},{u-w/2,top-steep/2},{u+3,top-steep-6},{u+w,top-3},{u+w+7,top+2}});
        fill(slope,{{u-w-3,top},{u,top-steep-2},{u+w+2,top}});
        for(int k=3;k<steep;k+=4){
            int sw=w*k/steep;
            b(u-sw,top-steep+k,sw*2+1,2,wall);
            for(int j=-sw;j<sw;j+=6)b(u+j,top-steep+k,2,2,brick);
        }
        pen(mist,{{u-w-5,top},{u-w/2,top-steep/2-1},{u,top-steep-5},{u+w,top}});
        seg(u,top-steep-16,u,top-steep-3,roof,2);
        b(u-4,top-steep-12,9,1,trim);
        if(accent){
            oval(u,top-8,6,6,roof);oval(u,top-8,4,4,accent==2?shine:trim);
            seg(u,top-12,u,top-5,wall);seg(u-3,top-8,u+3,top-8,wall);
        }
    }
    void street(){
        int offset=slot*79-focus;
        for(int j=-2;j<11;j++){
            int u=(offset%50)+j*61;
            int h=26+int(hash(j+slot,9)%47);
            gable(u,173,28,h,h/3+4,(j+slot+6)%3);
        }
        r.blend(0,0,960,level*2,roof,.55f);
        r.blend(0,0,960,level*2,mist,.08f);
        int k=ghost?14:-14;
        if(slot==2||slot==4||slot==5){
            int u=slot==4?210:slot==2?320:116;
            for(int j=-2;j<=2;j++){
                int px=u+49*j,h=108+5*j;
                arc(px,h,25,38,roof,10,32,64);
                arc(px,h,23,38,trim,1,32,64);
                b(px-27,h,7,76,roof);b(px-23,h,2,72,brick);
                b(px-30,h-3,14,6,wall);b(px-30,h-3,14,1,trim);
                if(slot==4||!j){
                    fill(wall,{{px-19,h-13},{px-12,h-26},{px,h-31},{px+15,h-21},
                    {px+21,h+32},{px+8,h+17},{px,h+2},{px-9,h+22},{px-20,h+27}});
                    for(int l=-2;l<=2;l++)seg(px+l*6,h-16,px+l*7,h+std::abs(l)*7,brick,2);
                    link(px-20,h-12,px+17,h-12,13,trim);
                    pearlLamp(px,h+3,slot==4&&!ghost);
                }
            }
            if(slot==4){
                for(int i=0;i<7;i++){
                    b(u-98-i*4,138+i*4,198+i*8,6,wall);
                    b(u-98-i*4,138+i*4,198+i*8,1,trim);
                }
                for(int j=-2;j<=2;j++)pearlLamp(u+j*32,137,!ghost);
            }
        }
        for(int q:{-1,1}){
            int u=q<0?55:413;
            gable(u+k,180,43,ghost?117:104,27,1);
            gable(u+q*44,176,24,76,32,2);
            link(u-45,72,u+44,46,22,iron);
            if(slot==1||slot==3)bearing(q==1?376:113,139,q<0?39:27,t*(q==1?.39f:-.46f),false,true);
        }
        if(slot==0||slot==6||slot==1){
            int u=slot==1?287:219;
            gable(u,176,43,111,26,2);
            attic(u,82,11,21,!ghost,1);
            b(u-54,111,108,7,roof);b(u-52,111,104,2,trim);
            for(int q:{-1,1}){
                seg(u+47*q,94,u+47*q,131,iron,3);
                seg(u+47*q,119,u+32*q,145,roof,5);
            }
            washing(u-60,u+58,88);
            link(u-50,47,u-126,81,12,iron);
            link(u+47,47,u+138,70,12,iron);
        }else{
            washing(80,199,61);washing(324,439,74);
        }
        if(slot==5){
            for(int q:{-1,1})for(int i=0;i<6;i++){
                int u=240+q*29*(i+1),h=44+int(hash(q,i)%70);
                chain(u,0,h,wall);pearlLamp(u,h,ghost||i%2==0,i%4?1:2);
            }
        }
    }
