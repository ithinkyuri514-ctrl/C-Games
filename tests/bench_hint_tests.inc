// Exhaust every reachable dial board, not just the initial arrangement.
// Apply one move at a time. A stale hint may not strand an edited puzzle.
void hintChecks(){
    using namespace bell;
    int checked=0;
    for(int type:{Drain,Mirror,Choir,Roots,Boiler}){
        int base=type==Drain?4:type==Choir?5:type==Boiler?6:2;
        int pieces=type==Drain||type==Mirror?6:3,total=1;
        for(int k=0;k<pieces;k++)total*=base;
        for(int code=0;code<total;code++){
            State s;s.item=type;s.examined=true;
            int value=code;
            for(int i=0;i<pieces;i++){s.val[i]=value%base;value/=base;}
            if(type==Boiler&&s.val[0]+s.val[1]+s.val[2]!=6)continue;
            for(int move=0;;move++){
                CHECK(move<=18);
                auto h=suggest(s);
                if(h.index==-2)break;
                int k=h.index;
                CHECK(k>=0&&k<pieces&&h.change);
                if(type==Boiler){
                    int next=(k+1)%3;
                    CHECK(s.val[k]>0&&s.val[next]<5);
                    --s.val[k];++s.val[next];
                }else s.val[k]=(s.val[k]+base+(h.change>0?1:-1))%base;
            }
            if(type==Boiler)for(int i=0;i<3;i++){CHECK(s.val[i]==2);}
            if(type==Roots)CHECK(filter(s)==63);
            if(type==Choir)for(int i=0;i<3;i++){CHECK(s.val[i]==target(i));}
            if(type==Drain||type==Mirror)CHECK(flows(s));
            ++checked;
        }
    }
    std::cout<<"PASS one-step hints from "<<checked<<" edited mechanisms\n";
    Game g;g.newGame();g.spirit=false;
    for(int id=0;id<count;id++){
        open(g,id);
        auto& s=g.investigation;
        auto vals=s.val;
        edge(g,&Input::healPressed);
        CHECK(s.help&&!s.shade&&!s.examined&&!g.spirit&&s.val==vals&&!g.save.bell.fixed(id));
        if(id==Fork||id==Cam)CHECK(suggest(s).index==-1);
        edge(g,&Input::shiftPressed);
        CHECK(s.help&&s.shade&&s.examined&&s.val==vals&&!g.spirit);
        CHECK(!hintText(g).empty()&&suggest(s).index>=0);
        if(id==Choir){
            edge(g,&Input::downPressed);CHECK(s.val[0]==1);
            click(g,106,111);CHECK(s.val[0]==0);
            click(g,106,195);CHECK(s.val[0]==1);
            edge(g,&Input::upPressed);CHECK(s.val[0]==0);
        }
        click(g,210,298);CHECK(!s.help&&s.shade);
        edge(g,&Input::escPressed);CHECK(s.page==Page::None);
    }
}
