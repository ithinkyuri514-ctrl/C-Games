bool over(const Input& i,int x,int y,int w,int h){
    return i.mouseX>=x&&i.mouseY>=y&&i.mouseX<x+w&&i.mouseY<y+h;
}
void menu(Game& g,const Input& i){
    auto& a=g.investigation.trip;
    auto& b=g.save.bell.river;
    bool back=i.escPressed||i.rightMousePressed;
    bool act=i.interactPressed||i.enterPressed;
    bool clicked=i.mousePressed;
    if(a.mode==Mode::Fold){
        a.pageTime+=g.dt;
        if(a.turned)a.litTime+=g.dt;
        if(a.queued==reaches-1&&!a.turned&&(act||i.shiftPressed||(clicked&&over(i,407,287,165,35)))){
            a.turned=true;a.litTime=0;g.sound(36,.65f);return;
        }
        if(act||back||i.mapPressed||(clicked&&over(i,407,287,165,35))){
            a.mode=a.browse?Mode::Chart:Mode::Row;g.sound(13,.28f);
        }else if(a.browse&&(i.leftPressed||i.rightPressed||
                 (clicked&&over(i,64,287,227,35)))){
            int direction=(i.leftPressed||(clicked&&i.mouseX<170))?-1:1;
            int index=a.queued-first(a.run());
            for(int j=0;j<locks;j++){
                index=(index+locks+direction)%locks;
                if(b.seen(first(a.run())+index))break;
            }
            a.cursor=index;a.turned=false;a.pageTime=a.litTime=0;a.queued=first(a.run())+index;g.sound(13,.32f);
        }
        return;
    }
    if(a.mode==Mode::Chart){
        int n=b.passed[a.run()];
        if(back||i.mapPressed||(clicked&&over(i,494,37,95,27))){
            a.mode=Mode::Row;g.sound(13,.28f);return;
        }
        int end=locks+int(n==locks);
        if(i.upPressed||i.leftPressed||i.downPressed||i.rightPressed){
            int direction=i.upPressed||i.leftPressed?-1:1;
            do{a.cursor=(a.cursor+end+1+direction)%(end+1);}
            while(a.cursor>n&&a.cursor<locks);
            g.sound(13,.25f);
        }
        bool read=i.shiftPressed;
        if(i.mouseMoved||clicked){
            for(int j=0;j<locks&&j<=n;j++)if(over(i,69+j*73,96,64,55)){
                a.cursor=j;act|=clicked;
            }
            if(clicked&&over(i,73,223,226,34))read=true;
            if(clicked&&over(i,338,223,226,34)&&a.cursor<locks)act=true;
            if(over(i,73,278,226,34)){a.cursor=locks;act|=clicked;}
            if(n==locks&&over(i,338,278,226,34)){a.cursor=end;act|=clicked;}
        }
        if(a.cursor<locks&&read&&b.seen(first(a.run())+a.cursor)){
            a.mode=Mode::Fold;a.browse=true;a.turned=false;a.pageTime=a.litTime=0;a.queued=first(a.run())+a.cursor;
            g.sound(34,.4f);return;
        }
        if(act){
            if(a.cursor>=locks)leave(g,a.cursor>locks&&n==locks);
            else if(a.cursor!=a.slot())embark(g,first(a.run())+a.cursor);
            else a.mode=Mode::Row;
        }else if(i.healPressed&&a.cursor<locks)embark(g,first(a.run())+a.cursor);
        return;
    }
    bool live=a.mode==Mode::Land;
    if(back||i.mapPressed){chart(g);return;}
    if(i.upPressed||i.leftPressed||i.rightPressed||i.downPressed){
        a.cursor^=1;g.sound(13,.26f);
    }
    if(i.mouseMoved||clicked)for(int j=0;j<2;j++)
        if(over(i,93+j*247,271,207,39)){a.cursor=j;act|=clicked;}
    if(act){
        if(a.cursor)leave(g,false);
        else if(live)leave(g,true);
        else embark(g,a.id);
    }
}
void play(Game& g,const Input& i){
    auto& a=g.investigation.trip;
    if(i.escPressed||i.mapPressed||i.rightMousePressed||(i.mousePressed&&over(i,552,5,85,32))){
        chart(g);return;
    }
    float dt=g.dt;
    a.time+=dt;
    for(auto x:{&a.cut,&a.immune,&a.hurt,&a.recoil,&a.ward,&a.reset,&a.flourish,
                &a.blink,&a.douse,&a.echo})
        *x=std::max(0.f,*x-dt);
    for(auto& q:a.rings)q.time=std::max(0.f,q.time-dt);
    if(a.crossing>0){
        a.crossing+=dt;
        if(a.crossing>.42f)moor(g);
        return;
    }
    if(i.shiftPressed||(i.mousePressed&&over(i,6,6,104,31)))turn(g);
    bool pull=i.mousePressed&&over(i,0,40,640,270);
    if((i.castPressed||i.skillPressed)&&a.reset<=0){
        a.ward=.42f;a.reset=1.57f;a.rebound=0;
        ring(a,a.hand().x,targetY(a),2);g.sound(4,.27f);
    }
    motion(g,i);
    if(a.ghost&&!g.save.bell.river.seen(a.id)){
        auto p=reach(a.id).paper;
        if(dist(a.fish.x,a.fish.y,float(p.x),float(p.y))<=15){collect(g);return;}
    }
    solve(g,i);
    if((i.attack||i.attackPressed||pull)&&a.recoil<=0)fire(g);
    foes(g);
    if(a.mode!=Mode::Row)return;
    if(!a.ghost&&open(a)&&a.boat.x>=cross){
        a.crossing=dt;g.sound(25,.38f);
    }
}
