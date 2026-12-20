    void door(int u,int v,bool opened,bool completed,int style){
        int w=style==2?23:17;
        // Arched stone portal, exposed lintel or the split hull of a ferry.
        C light0=completed?Teal:soul?0x69dccc:lamp;
        C c=mix(iron,light0,.39f);
        b(u-w-5,v-38,2*w+11,38,iron);
        oval(u,v-39,w+5,w+4,iron);
        b(u-w+2,v-38,w*2-3,38,0x080e1a);
        oval(u,v-38,w-2,w,0x080e1a);
        if(style==2){
            pen(iron,{{u-w-8,v-31},{u,v-75},{u+w+8,v-31}},6);
            fill(iron,{{u-w-1,v-54},{u,v-77},{u+w+1,v-53}});
        }
        if(opened){
            for(int j=0;j<16;j++){
                int dx=w-3-j/2;
                b(u-dx,v-j,2*dx,1,mix(0x0b1221,c,(16-j)*.051f));
            }
            for(int j=0;j<14;j++){
                int lift=(j*7+int(t*16))%39;
                p(u-11+int(hash(j,k)%21),v-5-lift,light0);
            }
            gleam(u,v-19,38,light0,.23f);
        }else{
            for(int j=-2;j<=2;j++)b(u+6*j-1,v-43,3,41,trim);
            plank(u-18,v-12,u+18,v-29,4);plank(u-18,v-29,u+18,v-12,4);
            pin(u,v-21,7,false);
        }
        for(int side:{-1,1}){
            int a=u+side*(w+1);
            if(style==1)plank(a,v+1,a,v-49,8,true);
            else for(int j=0;j<4;j++){
                b(a-5,v-10*j-9,11,8,j%2?trim:plaster);
                b(a-4,v-10*j-9,9,1,j%2?gleamEdge:trim);
                if(j==3||!j)b(a-7,v-10*j-5,15,4,trim);
            }
            if(style==0)seg(u+side*28,v-32,u+side*38,v-8,plaster,5);
        }
        for(int j=0;j<=14;j++){
            float angle=j*3.14159265f/14;
            int a=u+int(std::cos(angle)*(w+1)),e=v-39-int(std::sin(angle)*(w+1));
            b(a-3,e-4,7,8,iron);b(a-3,e-3,6,6,j%3?plaster:trim);p(a-2,e-3,gleamEdge);
        }
        plank(u-w-7,v-1,u+w+7,v-1,3,true);
        if(style==1)tiles(u,v-56,34,17,roof);
        if(style==2){
            for(int side:{-1,1}){
                seg(u+side*(w+12),v-23,u,v-79,iron,6);
                seg(u+side*(w+13),v-25,u,v-79,trim,2);
            }
        }
        int y0=style==1?v-56:v-57;
        oval(u,y0,21,14,iron);
        Carving{{r,u,y0,1,1}}.token(!opened,completed||soul);
        if(completed){star(u-20,y0-4,2,Teal);star(u+17,y0+6,1,Teal);}
    }
    void coastEntry(int u,int v){
        bool done=tow::done(g,k);
        if(k==0){
            plank(u-41,v-4,u-36,v-57,6);
            plank(u-36,v-57,u-54,v-22,6);
            pennant(u-36,v-75,-1,0xa7482d,29);
            b(u-37,v-76,3,25,iron);
            wheel(u-36,v-50,12,t*.21f,trim);
        }
        if(k==1)for(int j:{-1,1}){
            int a=u+40*j,e=v-74;
            light(a,e-42,37,soul||!j,5);
        }
        if(k==2)wheel(u+33,v-23,19,done?t*1.9f:t*.36f,trim,10,true);
        if(k==3)for(int j:{-1,1})quartz(u+j*33,v-4,48+j*14,11*j,lamp,soul||done);
        if(k==4)for(int s:{-1,1}){
            int a=u+s*42;
            pen(iron,{{a,v},{a+s*4,v-38},{a-s*7,v-63},{u+s*6,v-75}},9);
            pen(0x887965,{{a,v},{a+s*4,v-38},{a-s*7,v-63},{u+s*6,v-75}},5);
            pen(0xc0b290,{{a-s*4,v},{a+s,v-38},{a-s*10,v-63},{u+s*6,v-75}});
        }
        if(k==5)canvas(u,v-54,40,0xb75332,-1,54);
        if(k==6)for(int s:{-1,1}){
            b(u+29*s-7,v-73+s*3,15,76,iron);
            glass(u+29*s,v-47+3*s,4,17,soul||done,true);
            pin(u+29*s,v-73+3*s,6,true);
        }
        if(k==7)for(int s:{-1,1}){
            int a=u+s*31;
            b(a-2,v-119,5,109,iron);
            for(int dy=0;dy<109;dy+=11)b(a-3,v-112+dy,7,5,trim);
            wheel(a,v-46,9,t*.24f,trim);
        }
        if(k==8)for(int side:{-1,1})light(u+side*29,v-62,18,true,6);
        if(k==9){
            b(u-36,v-93,16,94,iron);
            for(int j=0;j<=7;j++)b(u-35,v-92+j*10,14,8,plaster);
            gleam(u-29,v-88,33,lamp,.38f);
        }
        if(k==10){
            for(int j=0;j<14;j++){
                int q=j-7;
                oval(u+q*5,v-63+q*q/4,12,14,j%2?0x3f5341:0x4c6841);
                oval(u+q*5,v-55+q*q/4,3,2,0xd75d2e);
            }
        }
        if(k==11)for(int s:{-1,1}){
            b(u+31*s-1,v-91,3,84,plaster);
            pennant(u+31*s,v-89,s,soul?0x43b6b0:s==1?0xf1c66b:0xce5331,27,true);
        }
        door(u,v,true,done,k%3);
    }
    void artifact(const Object& o,int u,int v){
        switch(tow::Sign(o.targetRoom)){
        case tow::Sign::Entrance:coastEntry(u,v);return;
        case tow::Sign::Back:
            door(u,v,true,false,0);seg(u-9,v-25,u+9,v-25,amber);
            pen(amber,{{u-3,v-31},{u-9,v-25},{u-3,v-19}},2);return;
        case tow::Sign::Exit:{
            bool pass=tow::unlocked(g)||tow::done(g,k);
            door(u,v,pass,tow::done(g,k),2);
            for(int i=0;i<tow::stations(k);i++){
                int a=u+(2*i-tow::stations(k)+1)*11;
                pin(a,v-89,6,tow::fixed(g,i));
            }
            if(pass){
                pen(amber,{{u+3,v-31},{u+10,v-25},{u+3,v-19}},2);
                seg(u-9,v-25,u+9,v-25,amber);
            }
            return;
        }
        case tow::Sign::Mooring:{
            bool stay=g.save.bell.towpath.rest!=0;
            canvas(u,v-49,41,stay?0xbf492a:0x58667a,1,53);
            for(int i=-3;i<=3;i++)oval(u+i*5,v-3,5,4,mix(iron,0x89735c,(i+5)*.11f));
            for(int i=0;i<13;i++){
                int l0=(int(t*(stay?39:19))+i*14)%(stay?26:12);
                int h=u+(i%6)*3-8+int(2*std::cos(t*5+i*.45f));
                oval(h,v-l0-5,2,4,mix(0xfb4925,amber,l0/28.f));
            }
            gleam(u,v-16,47,0xfe8638,stay?.48f:.33f);
            plank(u-30,v-24,u-22,v+2,4,true);plank(u-27,v-25,u-6,v-25,3);
            light(u+17,v-45,15,true);break;
        }
        case tow::Sign::Plaque:
            plank(u,v-35,u,v+3,5,true);
            b(u-16,v-40,33,26,iron);b(u-14,v-38,29,22,trim);
            b(u-12,v-36,25,19,0xdab577);
            for(int i=0;i<5;i++)b(u-9,v-33+i*3,9+int(hash(i,23)%9),1,plaster);
            pin(u,v-40,2,true);break;
        case tow::Sign::Summit:{
            if(!soul){gleam(u,v-8,9,Teal,.22f);return;}
            bool empty=(g.save.bell.towpath.gift&tow::flag(k))!=0;
            C trim0=empty?trim:Gold;
            b(u-13,v-11,27,12,iron);b(u-12,v-9,25,8,plaster);
            b(u-10,v-9,3,9,trim0);b(u+8,v-9,3,9,trim0);
            b(u-13,v-(empty?23:17),27,6,iron);b(u-11,v-(empty?22:16),23,4,trim);
            b(u-2,v-12,5,5,trim0);if(!empty)gleam(u,v-9,17,Gold,.3f);
            break;
        }
        default:break;
        }
    }
