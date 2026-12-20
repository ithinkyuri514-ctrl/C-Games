struct PilotDock:Scrawl {
    void post(const Game& g,int which){
        float t=g.reducedMotion?1.2f:g.time;
        bool other=g.spirit,done=g.save.bell.river.passed[which]==7;
        C rock=0x111727,oak=other?0x25455b:0x58303b,
          edge=other?0x498495:0xb76541,peg=other?0x84decf:0xffc36c;
        for(int i=0;i<3;i++){
            seg(-29,-2-i,31,-2-i,oak);
            seg(-29,-6-i*2,18,-6-i*2,i%2?edge:rock);
        }
        b(-16,-66,5,64,rock);b(-16,-65,2,61,edge);b(-15,-67,30,5,oak);
        seg(-16,-46,1,-64,rock,6);seg(-17,-46,1,-64,edge);
        b(-18,-68,34,2,edge);b(-17,-72,4,6,oak);
        pen(rock,{{10,-65},{11,-42},{-4,-42},{-4,-64}});
        Carving{{r,x+3,y-49,1,-1}}.token(false,other);
        if(other){
            for(int j=0;j<5;j++){
                int k=(int(t*30)+11*j)%59;
                star(22+int(std::sin(j+t*2)*4),-k-2,1,peg);
            }
        }else{
            int v=-12+int(std::sin(t*2));
            fill(rock,{{-33,v-8},{-13,v-3},{16,v-4},{31,v-12},{25,v+1},{9,v+6},{-27,v+5}});
            pen(edge,{{-31,v-7},{-14,v-2},{14,v-2},{30,v-10}},2);
            seg(-20,v+2,20,v+1,oak,3);
            seg(-24,v-2,7,v+9,peg,2);
            b(15,v-17,2,14,rock);b(10,v-19,10,8,oak);b(12,v-18,6,6,peg);
            b(14,v-18,2,5,0xffffc7);gleam(16,v-16,26,peg,.5f);
        }
        for(int j=0;j<7;j++)b(-12+j*5,-37,3,2,j<g.save.bell.river.passed[which]?peg:rock);
        if(done||!other)star(3,-77+int(2*std::cos(t*2)),3,done?0x91ffcb:peg);
    }
    void escort(const Game& g){
        if(!g.save.bell.river.stars())return;
        float t=g.reducedMotion?1.4f:g.time;
        int u=int(-g.player.facing*19),v=-25+int(std::sin(t*3)*3);
        if(g.fishFlight>0){
            float k=g.fishFlight/.64f;
            u+=int((g.fishX-g.player.x-u)*k);v+=int((g.fishY-g.player.y-v)*k-15*std::sin(k*3.14f));
            Carving{{r,x+u,y+v,1,g.player.facing}}.token(false,g.spirit);
        }else if(g.fishRest<=0){
            for(int j=0;j<7;j++)b(u+g.player.facing*j,v-std::min(j,6-j)/2,1,1+std::min(j,6-j),j==2?0xfff4b9:g.spirit?0x8eefd9:0xe9ae69);
            seg(u+5*g.player.facing,v,u+8*g.player.facing,v+2,0xb97553);
            seg(u+5*g.player.facing,v,u+8*g.player.facing,v-2,0xb97553);
        }
    }
};
