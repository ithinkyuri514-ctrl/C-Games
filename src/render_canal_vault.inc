    void vault(){
        int centre=slot==3?316:219;
        for(int i=-1;i<=8;i++){
            int u=52+i*71-focus/2,high=110+int(hash(i,slot)%21);
            arc(u,high,36,89,wall,10,32,64);
            arc(u,high,30,81,brick,1,32,64);
            b(u+31,high-1,12,77,wall);b(u+35,high,4,76,brick);
            for(int j=-1;j<=1;j++){
                int v=high+std::abs(j)*9-35;
                attic(u+j*14,v,5,43,!ghost&&i%3,1);
                seg(u+j*14,v+45,u+j*14,v+81,wall,2);
            }
            arc(u,high-54,11,11,trim,2);arc(u,high-54,8,8,brick);
            for(int j=0;j<6;j++)oval(u+cosine(j*1.0472f,6),high-54+sine(j*1.0472f,6),2,2,mist);
        }
        r.blend(0,0,960,328,roof,.61f);
        if(slot==1||slot==4||slot==6){
            int u=centre,v=87;
            for(int i=0;i<40;i++){
                float theta=i*.15708f+t*.08f;
                int r0=i%2?66:53;
                fill(i%2?brick:trim,{{u+cosine(theta-.14f,r0),v+sine(theta-.14f,r0)},
                     {u+cosine(theta,92),v+sine(theta,92)},{u+cosine(theta+.14f,r0),v+sine(theta+.14f,r0)}});
            }
            oval(u,v,60,60,roof);arc(u,v,58,58,trim,2);
            bearing(u,v,52,-t*.09f,true,false);
            for(int j=0;j<3;j++){
                float angle=j*1.047f+t*.07f;
                arc(u,v,48,22,glass,3,0,64,angle);
                arc(u,v,48,22,shine,1,41,60,angle);
            }
            // A crown facing the wrong way beneath the dial.
            fill(iron,{{u-27,v-14},{u-9,v-3},{u,v-16},{u+8,v-3},{u+26,v-14},
                        {u+16,v+14},{u-17,v+14}});
            pen(trim,{{u-27,v-14},{u-10,v-3},{u,v-16},{u+8,v-3},{u+26,v-14}},2);
            b(u-18,v+9,36,3,trim);oval(u,v+2,4,5,glass);gleam(u,v+2,28,lamp,.4f);
            if(slot==6)for(int q:{-1,1}){
                int m=u+q*96;
                links(m,2,124,8);
                anchor(m,152);
            }
        }else if(slot==2||slot==5){
            for(int j=0;j<7;j++){
                int u=39+72*j,v=52+int(hash(j,35)%51);
                oval(u,v,32,22,wall);b(u-32,v,65,132,wall);
                arc(u,v,32,22,trim,2,32,64);b(u-32,v,3,92,brick);
                b(u-30,v+3,61,2,trim);
                if(slot==2){
                    for(int i=0;i<6;i++)for(int k=0;k<4;k++){
                        if(i==2&&j==3&&k==1){b(u-12,v+23,13,8,glass);continue;}
                        int w=u-27+k*14,h=v+8+i*8;
                        b(w,h,12,7,roof);
                        for(int l=0;l<3;l++)b(w+2,h+2+l,2+hash(i+k,l)%7,1,l==1?brick:trim);
                    }
                }else{
                    chain(u,0,v,trim);pearlLamp(u,v,!ghost||j==3,j==3?2:1);
                    for(int k=0;k<4;k++)attic(u+12*k-18,v+17,4,38,ghost,1);
                }
            }
        }else{
            for(int j=0;j<3;j++){
                int u=88+j*162,h=81+24*((j+slot)%2);
                arc(u,h,65,73,iron,17,32,64);arc(u,h,63,76,trim,2,32,64);
                for(int q:{-1,1})conduit(u+q*64-10,h,21,92,true);
                for(int n=-4;n<=4;n++){
                    int m=u+12*n;
                    b(m-2,24,5,h-23+6*(n%2),roof);b(m-2,28,1,h-27,trim);
                    fill(brick,{{m-2,h},{m,h+12},{m+3,h}});
                }
                b(u-60,h-14,121,7,brick);b(u-59,h-13,119,2,trim);
                for(int q:{-1,1})bearing(u+q*49,h-9,13,t*q*.36f,true,false);
            }
            if(slot==0)hulk(178,165,71,true,false);
            if(slot==3)link(0,98,435,121,44,trim,2);
        }
        // Deep holes in the vault make columns of dusty light.
        for(int j=0;j<3;j++){
            int u=46+157*j;
            for(int v=0;v<level;v++)r.blend((u+v/4)*2,v*2,(8+v/5)*2,2,shine,.09f*(level-v)/level);
        }
    }
    void paper(int u,int v,C sheet,C fold){
        fill(sheet,{{u-10,v-2},{u-5,v},{u,v-7},{u+5,v},{u+11,v-2},{u+6,v+4},{u-6,v+4}});
        fill(fold,{{u-6,v+3},{u+1,v-1},{u+11,v-2},{u+6,v+4}});
        pen(fold,{{u-8,v-1},{u-2,v+1},{u,v-6}});
        seg(u-6,v+4,u+6,v+4,iron);
    }
    void skyhall(){
        C mist2=mix(rush,lamp,.36f),high=mix(iron,roof,.68f);
        int u=run==1?191:238;
        for(int v=0;v<=level;v++){
            float h=v/172.f;
            b(0,v,480,1,mix(high,ghost?mist:mist2,h*h*(3-2*h)));
        }
        for(int j=0;j<25;j++){
            int m=21*j-focus/4,h=52+int(hash(63+slot,j)%77);
            b(m,h,18,112,brick);
            fill(brick,{{m,h},{m+8,h-31},{m+17,h}});
            for(int i=0;i<7;i++)b(m+2+i%3*5,h+i/3*8,2,5,trim);
        }
        gleam(u,96,142,shine,.36f);
    }
    void architecture(){
        if(!run)street();else if(run==1)shipyard();else vault();
        // The old buildings are silhouettes. Keep the keys, hazards and
        // characters legible against the most intricate stretch of masonry.
        r.blend(0,0,960,328,ink,ghost?.28f:.24f);
        r.blend(0,0,960,328,rush,.084f);
        for(int j=0;j<98;j++){
            int u=j*5,n=15+int(hash(j,slot)%13)+sine(j*.3f,5);
            fill(iron,{{u-5,0},{u+6,0},{u+4,n},{u+1,n+int(hash(j,9)%14)},{u-2,n}});
        }
        for(int j=0;j<84;j++){
            int u=int(hash(j,73)%480),v=26+int(hash(33,j)%132);
            u+=sine(t*.76f+j,6);v+=cosine(t+j,8);
            p(u,v,j%7?trim:shine);
        }
        if(ghost){
            for(int j=0;j<11;j++){
                int u=505-(int(hash(j,52)%530)+int(t*(4+j%5)))%530;
                int v=40+int(hash(53,j)%85)+sine(t+j,9);
                link(u,v,u+33,v+5,2,wall);
                if(j%2)paper(u,v,trim,wall);
                else{
                    oval(u,v,6,2,trim);p(u-4,v,mist);
                    seg(u+5,v,u+10,v+3,trim);seg(u+5,v,u+10,v-3,trim);
                }
            }
        }
    }
    void belowWater(){
        if(ghost){
            // In Spirit the underside of the surface is clear enough to see
            // another street, half buried, kept alight by the passing fish.
            for(int j=0;j<7;j++){
                int u=j*78+6,v=197+int(hash(j,slot)%42);
                arc(u,v,32,22,wall,7,32,64);
                b(u-36,v,8,72,wall);b(u+29,v,8,72,wall);
                for(int i=-1;i<=1;i++)attic(u+15*i,v,5,19,j%3==0,1);
            }
            for(int j=0;j<43;j++){
                int u=int(hash(65,j)%480),v=222-(int(t*11)+int(hash(j,63)%64))%64;
                if(j%5==0)arc(u+sine(t+j,3),v,1,1,mist);else p(u,v,trim);
            }
        }
        for(int j=0;j<480;j+=2){
            int v=224+cosine(j*.05f+a.id,6)+sine(j*.019f,5)+int(hash(j,3)%5);
            b(j,v,3,270-v,iron);
            if(j%14==0)for(int i=-2;i<=2;i++){
                int h=int(hash(j,i)%18)+5;
                link(j,v+5,j+i*4+sine(t*2+i,3),v-h,0,i%2?roof:iron,2);
            }
        }
        for(int j=0;j<49;j++){
            int u=(int(hash(j,233)%493)+int(t*9))%493-13;
            b(u,level,3+hash(j,9)%8,1,j%2?mist:glass);
        }
    }
