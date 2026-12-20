    void rib(ferry::Point q){
        int u=q.x,v=std::abs(q.y),f=q.y<0?-1:1,edge=f==1?12:237;
        C stone=ghost?0x193560:0x273344;
        if(!ghost){
            seg(u,v,u,edge,wall,2);return;
        }
        for(int j=0;j<std::abs(edge-v);j++){
            int w=5+std::min(9,j*8/100),y0=v-j*f;
            int dx=sine(j*.083f+u,2);
            b(u-w+dx-2,y0,w*2+5,1,ink);
            b(u-w+dx,y0,w*2+1,1,stone);
            b(u+dx-w+1,y0,2,1,trim);
            b(u+w+dx-2,y0,1,1,brick);
            if(j%19==0){
                seg(u-w+1,y0,u+w-1,y0+f*5,iron,3);
                seg(u-w+1,y0+1,u+w-2,y0+f*5+1,trim);
            }
        }
        for(int j:{-1,1}){
            int tip=u+j*6,v0=v-f*15;
            fill(brick,{{u,v0},{tip+j*3,v0-f*18},{tip+j*6,v0+f*4},{u,v+f*2}});
            pen(mist,{{tip+j*3,v0-f*15},{tip+j*6,v0+f*4},{u,v+f*2}});
        }
        seg(u-3,v-13*f,u+1,v+4*f,trim,3);
        seg(u-3,v-13*f,u+1,v+4*f,mist);
        star(u+1,v,1,shine);
        gleam(u,v,17,mist,.2f);
    }
    void reef(int u){
        if(ghost){
            for(int j=-2;j<=2;j++)b(u+4*j,level-4+std::abs(j),3,1,trim);
            return;
        }
        C vein=0xec6841;
        fill(ink,{{u-17,178},{u-13,146},{u-6,155},{u,140},{u+7,153},{u+13,145},{u+15,173}});
        for(int j=-1;j<=1;j++){
            int x0=u+10*j,y0=143+std::abs(j)*6;
            fill(wall,{{x0-5,165},{x0+j*2,y0},{x0+6,164}});
            seg(x0-5,162,x0+j*2,y0,vein,2);
            seg(x0+j*2,y0,x0+3,157,trim);b(x0+j*2-2,y0,3,2,light);
        }
        arc(u,167,18,3,mist);seg(u-13,166,u+9,167,foam);
        if(std::abs(a.boat.x-u)<86){
            int h=133+sine(t*5,2);
            pen(ink,{{u-6,h+3},{u,h-3},{u+6,h+3}},4);
            pen(amber,{{u-6,h+3},{u,h-3},{u+6,h+3}},2);
        }
    }
    void barrier(){
        int u=ferry::gate,v=170-int(a.open*127);
        if(ghost){
            for(int j:{-1,1})for(int k=0;k<15;k++)b(u+9*j,27+k*11,1,6,trim);
            arc(u,171,11,3,trim);
        }else{
            for(int j:{-1,1}){
                int xx=u+j*9;
                chain(xx,0,v-13,trim);
                b(xx-3,0,7,v-7,iron);b(xx-2,0,2,v-7,brick);
                fill(iron,{{xx-3,v-10},{xx,v+3},{xx+4,v-10}});
                seg(xx-1,v-8,xx,v,trim);
                for(int i=0;i<v-12;i+=18){
                    b(xx-5,i,11,5,roof);b(xx-4,i+1,9,2,trim);p(xx-2,i+1,shine);
                }
            }
            b(u-17,v-21,35,12,ink);
            b(u-16,v-19,33,8,brick);b(u-16,v-18,33,2,trim);
            b(u-15,v-14,31,1,iron);
            oval(u,v-16,10,10,iron);arc(u,v-16,9,9,trim);
            C button=ferry::open(a)?ice:a.boss()?danger:amber;
            pen(button,{{u-5,v-16},{u,v-21},{u+5,v-16},{u,v-11},{u-5,v-16}},2);
            oval(u,v-16,2,2,button);gleam(u,v-16,19,button,.28f);
        }
        if(ferry::open(a)&&!ghost){
            int p0=443+sine(t*4,2);
            for(int j:{-1,1})pen(j<0?0x43cfa8:foam,{{p0+j*5-4,132},{p0+j*5+2,137},{p0+j*5-4,142}},2);
        }
        if(!c.weight)return;
        int x0=c.screen;
        if(ghost&&a.patience<.98f&&!a.latched){
            int v0=223-int(a.patience*204);
            chain(x0,0,v0,trim);
            for(int j=26;j<v0;j+=14){
                seg(x0-4,j-8,x0+4,j+1,iron,3);seg(x0-4,j-8,x0+4,j+1,amber);
                seg(x0+4,j-8,x0-4,j+1,iron,3);seg(x0+4,j-8,x0-4,j+1,amber);
            }
            arc(x0,122,8,8,iron,4);arc(x0,122,8,8,amber);
            seg(x0-4,122,x0+4,122,amber,3);
        }else if(!ghost){
            link(c.weight,185,x0,188,9,trim);
            bearing(x0,191,10,a.patience*1.95f,true,false);
        }
        int x1=c.weight;
        bool yes=ferry::onScale(a);
        C ring=ghost?(yes?ice:glass):yes?light:amber;
        arc(x1,165,20,6,ink,5);arc(x1,165,20,6,ring,2);
        arc(x1,165,22,8,ring,1,1,31);
        chain(x1-17,172,194,trim);chain(x1+17,172,194,trim);
        b(x1-21,190,43,8,iron);b(x1-19,191,39,2,ring);
        if(yes)gleam(x1,165,34,amber,.39f);
        else if(!ghost){
            int m=173;
            pen(amber,{{x1-4,m+4},{x1,m+8},{x1+4,m+4}},2);
        }
    }
    void structures(){
        for(auto j:c.ribs)if(j.x)rib(j);
        for(auto j:c.reefs)if(j)reef(j);
        barrier();
        if(c.key!=K::Duel)for(int j=0;j<c.count();j++){
            auto p0=c.locks[j];int u=p0.x,v=p0.y;
            bool thread=c.key==K::Thread;
            bool done=a.latched||(thread?ferry::touch(a,j):a.lit>j);
            bool next=j==a.lit&&!done;
            C key=done?light:thread?ice:c.key==K::Chord&&!next?0x6badec:ice;
            if(!thread&&!ghost){
                arc(u,v,9,9,trim);oval(u,v,2,2,glass);continue;
            }
            if(thread){
                arc(u,v,10,10,ink,6);arc(u,v,11,11,key,2);arc(u,v,8,8,trim);
                for(int h=0;h<4;h++){
                    float theta=h*1.5708f+(done?0:t*.72f);
                    b(u+cosine(theta,13)-1,v+sine(theta,13)-1,3,3,key);
                }
                if(a.seal>0)arc(u,v,14,14,pearl,1,-16,-16+int(64*a.seal));
            }else if(c.key==K::Nest){
                arc(u,v,17,17,ink,4);arc(u,v,17,17,key,2);
                arc(u,v,21,21,key,1,2,13);arc(u,v,21,21,key,1,34,45);
                if(!done){
                    fill(key,{{u-8,v},{u-2,v-4},{u+4,v-4},{u+9,v},{u+4,v+4},{u-2,v+4}});
                    fill(key,{{u-6,v},{u-12,v-5},{u-12,v+6}});p(u+5,v-1,iron);
                }
            }else{
                oval(u,v+3,13,12,ink);
                arc(u,v-4,7,8,key,2,32,64);
                for(int l:{-1,1})seg(u+l*7,v-4,u+l*10,v+7,key,2);
                b(u-11,v+6,23,3,key);oval(u,v+9,3,3,key);
                if(!done)for(int n=0;n<=j;n++)b(u-j*3+n*6-1,v-5,3,8,j==a.lit?light:key);
                else pen(light,{{u-4,v},{u-1,v+3},{u+5,v-4}},2);
                if(next)arc(u,v,17+sine(t*4,1),17+sine(t*4,1),a.douse>0?danger:ice);
            }
            gleam(u,v,21,key,.22f);
        }
        if(!game.save.bell.river.seen(a.id)){
            int u=c.paper.x,v=c.paper.y+sine(t*2,2);
            if(ghost){
                arc(u,v+6,13,3,trim);arc(u,v+7,16,3,light,1,6,25);
                paper(u,v,pearl,0xe39357);star(u+8,v-7,2,light);
                gleam(u,v,23,0xffbc56,.51f);
            }else star(u,v,2,trim);
        }
    }
