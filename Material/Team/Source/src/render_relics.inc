    // The rail and both cables continue all the way through the cutaway.
    void cable(int col){
        int x=col*16+8-cx;
        if(x<-100||x>ScreenW+100)return;
        int y=wake::road(id,col)*16-cy,d=wake::vault(id)*16-cy;
        if(d<0||y-120>ScreenH)return;
        int top=y-78;
        for(int f:{-1,1}){
            int v=x+f*30,h=wake::road(id,col+2*f)*16-cy;
            timber(v-4,top,9,h-top+8,plank);
            box(v-4,top+15,9,5,brass);box(v-4,h-11,9,3,trim);
            for(int i=-2;i<=2;i++)ln(v+i,top+33,v+i-f*25,top+6,i==1?trim:plank);
            for(int i=h+2;i<d;i+=9){
                ln(v-2,i,v-2,i+8,shade);ln(v-1,i,v-1,i+8,lit);
                if((i-h)%45==2)box(v-4,i-1,8,3,brass);
            }
            for(int u:{-1,0,1})ln(x+f*11+u,top+3,x+f*11+u,d-9,u==0?trim:shade);
            for(int a=y+14;a<d;a+=96){
                box(v-6,a,13,6,wall);box(v-5,a,11,1,trim);
                if(f<0)lantern(v+7,a,13,.45f);
            }
        }
        timber(x-47,top,94,7,plank);
        for(int a=-2;a<3;a++)ln(x-44,top+a,x,top-18+a,a==-2?brass:plank);
        for(int a=-2;a<3;a++)ln(x+44,top+a,x,top-18+a,a==-2?brass:plank);
        cog(x,top+4,13,t*.24f);
        chainCurve(x-40,top+4,x-78,top+34,10,0);
        int h=wake::road(id,col-5)*16-cy;
        if(h>top+31){
            timber(x-80,top+31,6,h-top-30,plank);
            cog(x-77,top+32,8,-t*.52f);
        }
        vane(x,top-19,19,loom,false);lantern(x+42,top+5,21);
    }
    void ride(int x,int y,bool up){
        if(up){
            for(int f:{-1,1}){
                timber(x+f*14-2,y-43,5,43,plank);
                box(x+f*14-2,y-36,5,4,trim);
                ln(x+f*14,y-36,x,y-48,brass);
            }
            box(x-19,y-4,39,5,plank);box(x-19,y-4,39,1,Gold);
            box(x-19,y-42,39,5,plank);box(x-20,y-42,41,1,brass);
        }
        int a=y-(up?56:37);
        int dir=up?-1:1;
        C cl=other?Teal:Gold;
        gemAt(x,a,10,shade,brass);
        dot(x,a,6,shade);
        for(int f:{-1,1})for(int i:{0,1})
            ln(x+f*4,a-2*dir-i,x,a+2*dir-i,cl);
        halo(x,a,20,cl,.17f);
    }
    void relic(const Object&o,int x,int y){
        using Sg=wake::Sign;
        int bit=wake::mark(id);
        int floatY=y-int(2*std::sin(t*2));
        const C scar=0xf06a59;
        switch(Sg(o.targetRoom)){
        case Sg::Entrance:return;
        case Sg::Threshold:{
            if(city::invisible(g,o))return;
            int gate=o.id;bool done=wake::unlocked(m,gate);
            C l=other?Teal:Gold;
            if(other){
                faded(r,x,y,36+gate,t,1);
                for(int d:{-1,1})for(int k=0;k<9;k++){
                    int j=(int(t*11)+k*7)%49;
                    r.pixel(x+d*(9+int(6*std::sin(j*.15f+gate))),y-j,k%2?l:cool);
                }
            }else if(gate<2)bridgeGuest(r,x,y,gate,t,g.player.x<o.x?-1:1);
            else{
                r.rect(x-12,y-6,25,6,0x4d3139);r.rect(x-13,y-7,27,2,brass);
                for(int d:{-1,1}){
                    r.rect(x+d*5-3,y-12,6,5,0xdf6c53);r.rect(x+d*5-4,y-9,9,2,0xa75741);
                    ln(x+d*5-2,y-11,x+d*5+2,y-11,White);
                }
            }
            if(done){
                for(int u:{-21,21}){halo(x+u,y-20,24,l,.28f);gemAt(x+u,y-21,4,l,Ink);}
            }else{
                int a=gate>=2&&!other?y-25:y-54;
                gemAt(x,a,6,l,Ink);gemAt(x,a,3,Ink,l);r.pixel(x,a,White);
                halo(x,a,17,l,.21f);
            }
            return;
        }
        case Sg::Supper:{
            C amber=other?Teal:0xffc468;
            Threshold d(r,g,x,y,amber);
            d.trim(38,false);d.lamps(22,24);
            d.dot(0,41,12,shade);d.dot(0,41,10,brass);d.dot(0,41,9,other?0x232744:0x552030);
            d.b(-2,35,5,2,amber);d.b(-4,37,9,2,amber);d.b(-6,39,13,2,0xffecc2);
            d.l(2,40,6,45,amber);
            for(int j:{-3,0,3})for(int k=0;k<6;k++)
                d.p(j+int(std::round(std::sin(t*2.4f+j+k))),42+k,mix(amber,slate,k*.14f));
            d.glow(0,42,20,amber,.23f);
            return;
        }
        case Sg::Return:case Sg::Egress:{
            bool back=Sg(o.targetRoom)==Sg::Return;
            Threshold door(r,g,x,y,hot);
            door.trim(57,!back&&!free,!back);
            door.lamps(23,47);
            int f=back?-1:1;
            for(int i:{0,1}){
                C a=(!back&&!free)?scar:hot;
                int u=x+f*3,v=y-39+i;
                ln(u-f*8,v,u+f*3,v,a);
                ln(u-f,v-4,u+f*3,v,a);ln(u-f,v+4,u+f*3,v,a);
            }
            if(!back&&!free){
                for(int u:{-1,1})for(int v:{0,1})ln(x-14,y-11*u-20+v,x+14,y+11*u-20+v,v?brass:shade);
                gemAt(x,y-20,6,scar,shade);
            }
            return;
        }
        case Sg::Hatch:case Sg::Rope:ride(x,y,Sg(o.targetRoom)==Sg::Rope);return;
        case Sg::Witness:{
            timber(x-18,y-7,37,7,plank);box(x-19,y-9,39,3,brass);
            if(other){
                halo(x,y-30,55,Teal,.18f);faded(r,x,y-8,graftVoice[id],t);
            }else{
                // A coat, not a living stand-in. Its sleeve has been cut to
                // match the seam still visible on the player's body.
                int off=(id%2?1:-1);
                timber(x-2,y-47,5,39,plank);
                for(int a=-11;a<=11;a++){
                    int top=41-std::abs(a)*5/12;
                    int len=std::abs(a)<8?25+int(hash(a,id)%4):off*a>0?9:19;
                    box(x+a,y-top,1,len,mix(hot,shade,.61f+.2f*std::sin(a*.9f)));
                    px(x+a,y-top,trim);px(x+a,y-top+len,shade);
                }
                ln(x-7,y-40,x-1,y-34,bone);ln(x+7,y-40,x,y-34,bone);
                ln(x,y-34,x,y-17,shade);
                for(int h:{21,26,31})px(x+1,y-h,Gold);
                for(int a=0;a<10;a++)ln(x+off*(10+a),y-30+a*2,x+off*(11+a),y-28+a*2+(a%2),scar);
                gemAt(x,floatY-53,5,Teal,shade);
            }
            return;
        }
        case Sg::Trace:{
            bool known=m.found&bit;
            int top=y-11;
            mason(x-19,y-11,39,13,id);box(x-22,top,45,2,brass);
            if(other){
                halo(x,y-17,35,Teal,.14f);
                for(int j=-9;j<=9;j++){
                    int v=y-13-int(9*(1+std::cos(j*.28f)));
                    px(x+j,v,Teal);if(!(j%3))px(x+j,v-3,lit);
                }
            }else{
                exhibit(r,x,top,1,id);
                for(int f:{-1,1})candle(x+17*f,top,7);
            }
            if(!known){halo(x,top-13,38,hot,.24f);gemAt(x,floatY-45,5,hot,shade);}
            return;
        }
        case Sg::Offering:{
            C s=quiet?Teal:scar;
            mason(x-11,y-37,23,38,id);box(x-15,y-10,31,8,wall);
            for(int v:{5,10,21,36})box(x-14,y-v,29,2,brass);
            cog(x,y-36,19,quiet?0:t*.29f);
            orb(x,y-36,11,11,shade);hoop(x,y-36,12,12,s);
            for(int f:{-1,1}){
                ln(x+f*4,y-39,x,y-33,s);
                ln(x+f*7,y-38,x,y-29,s);
            }
            if(quiet)ln(x-5,y-37,x+4,y-35,shade);
            else gemAt(x,floatY-64,5,s,shade);
            halo(x,y-35,38,s,.19f);return;
        }
        case Sg::Refuge:{
            bool burning=m.rest&bit;
            C a=burning?hot:0xa29077;
            mason(x-21,y-27,42,28,id);
            curved(x,y-15,10,6,trim,brass);
            box(x-9,y-15,19,15,shade);
            for(int i=-6;i<=6;i++){
                int h=burning?7+int((6-std::abs(i))*(1.5f+std::sin(t*7+i))):1;
                box(x+i,y-h-1,1,h,mix(a,scar,.27f));px(x+i,y-h-2,Gold);
            }
            for(int i=-6;i<=6;i+=4)box(x+i,y-17,1,16,slate);
            for(int f:{-1,1}){
                int u=x+f*19;
                timber(u-2,y-49,5,48,plank);
                box(u-4,y-46,9,3,brass);ln(u,y-46,x+f*7,y-55,trim);
                candle(u,y-48,5);box(u-3,y-21,7,3,brass);
            }
            box(x-17,y-31,35,4,brass);
            gemAt(x,floatY-48,9,a,shade);gemAt(x,floatY-48,4,shade,Gold);
            halo(x,y-18,56,a,burning?.33f:.09f);return;
        }
        case Sg::Survivor:{
            mason(x-13,y-14,27,15,id);
            box(x-15,y-16,30,3,trim);
            for(int v=0;v<14;v++){
                int a=(v<2||v>11)?9:6;
                box(x-a,y-17-v,2*a+1,1,a==9?brass:free?mix(0x7e182e,scar,(v%4)*.28f):shade);
            }
            ln(x-6,y-18,x+6,y-48,bone);ln(x+6,y-48,x+8,y-53,White);
            if(free){
                int u=x+6,h=y-48;
                for(int j=0;j<48;j++){
                    int l=x+int(14*std::sin(j*.175f+t*.8f)),z=y-48+j/2;
                    ln(u,h,l,z,scar);u=l;h=z;
                }
                gemAt(x,floatY-60,5,scar,shade);halo(x,y-38,42,scar,.27f);
            }
            return;
        }
        }
    }
