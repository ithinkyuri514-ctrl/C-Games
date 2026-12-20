void input(Game& g,const Input& in){
    auto& s=g.investigation;
    auto& trace=s.trace;
    if(in.escPressed||in.rightMousePressed||hit(in,562,7,64,25)){
        s={};g.player.invuln=1.f;g.attackBuffer=g.jumpBuffer=0;return;
    }
    const bool act=in.interactPressed||in.enterPressed||hit(in,431,315,181,34);
    if(s.scene!=1){
        if(act||in.rightPressed||in.mousePressed||in.jumpPressed){
            next(g);
            if(s.scene==1)g.sound(s.shade?22:21,.4f);
        }
        return;
    }
    if(in.shiftPressed||hit(in,28,315,181,34)){
        s.shade=!s.shade;s.pulse=.46f;trace.guided=false;
        g.sound(s.shade?22:21,.43f);return;
    }
    if(act)trace.guided=!trace.guided;
    auto& ink=trace.ink[int(s.shade)];
    auto& path=glyph(s.item,s.shade);
    auto cursor=path.point(ink);
    bool held=in.attack||in.attackPressed||in.jump||in.jumpPressed||
        (in.mouseHeld&&in.mouseY>=315&&in.mouseY<349&&in.mouseX>=215&&in.mouseX<425);
    // Sliding over the thread works with a mouse, regardless of window
    // scaling. Only look locally along it so crossings don't skip a loop.
    bool dragging=(in.mousePressed||in.mouseHeld)&&in.mouseY>25&&in.mouseY<250;
    float step=0;
    if(held||trace.guided){
        step=g.dt*std::max(23.f,path.length/(held?3.35f:4.9f));
    }else if(dragging){
        int px=in.mouseX*3/2,py=in.mouseY*3/2;
        auto delta=[&](Mark p){
            return std::hypot(float(px-onScreenX(p.x)),float(py-onScreenY(p.y)));
        };
        float error=delta(cursor);
        if(error<52)step=std::min(path.length*.08f,4.4f)*g.dt;
        for(float j=1;j<=14;j+=1.f){
            float d=delta(path.point(ink+j));
            if(d<error&&d<36){step=j;error=d;}
        }
    }
    trace.rise=std::clamp(trace.rise+g.dt*(step>0?6.f:-4.f),0.f,1.f);
    if(step==0)return;
    int before=int(ink*6/path.length);
    ink=std::min(path.length,ink+step);
    int after=int(ink*6/path.length);
    if(ink>=path.length){answer(g);return;}
    if(after>before)g.sound(24+(after%3),.22f);
}
