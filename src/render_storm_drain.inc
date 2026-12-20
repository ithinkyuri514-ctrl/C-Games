struct StormDrain:Scrawl {
    void draw(const Game& g){
        if(g.roomId||g.cameraY>706||g.cameraY+r.height<404)return;
        for(int i=0;i<3;i++)if(g.cameraX<2472+i*2560&&g.cameraX+r.width>2080+i*2560)flight(g,i);
    }
    void flight(const Game& g,int i){
        int left=int(g.cameraX),top=int(g.cameraY);
        C metal=g.spirit?0x32657b:0x9b6340,light=g.spirit?0xa3fff4:0xffcd72,black=0x151425;
        for(int j=0;j<=28;j++){
            int v=448+j*8,xx=int(stairs::drainX(float(v),i))-left,yy=v-top;
            for(int q:{-1,1}){
                seg(xx+q*11,yy,xx+q*11+7,yy-8,black,5);
                seg(xx+q*11,yy,xx+q*11+7,yy-8,metal,2);
            }
            b(xx-14,yy,29,3,black);b(xx-14,yy,29,1,metal);
            b(xx-12,yy,7,1,light);b(xx+10,yy,2,1,light);
            if(j%6==0||j==28){
                oval(xx+19,yy-10,5,7,black);oval(xx+19,yy-10,4,6,metal);
                oval(xx+19,yy-10,2,5,light);b(xx+14,yy-12,10,1,black);
                gleam(xx+19,yy-10,23,light,.35f);
            }
        }
        for(int j=0;j<5;j++){
            int v=448+j*48,u=int(stairs::drainX(float(v),i))-left,v0=v-top;
            if(!j&&g.save.bosses[i])continue;
            int low=((j==0?148:j==1?146:j==2?143:j==3?141:139)+i*160)*16-left;
            int width=j==0?64:48;
            b(low,v0,width,7,black);b(low,v0,width,1,light);b(low,v0+5,width,1,metal);
            for(int m=2;m<width;m+=5)b(low+m,v0+1,2,4,metal);
            if(!j){
                for(int j0=-1;j0<=1;j0++){
                    int u0=low+32+j0*15;
                    pen(black,{{u0-4,v0+9},{u0,v0+13},{u0+4,v0+9}},3);
                    pen(light,{{u0-4,v0+9},{u0,v0+13},{u0+4,v0+9}});
                }
            }else b(u-7,v0,14,1,light);
        }
    }
};
