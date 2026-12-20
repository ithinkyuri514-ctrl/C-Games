void drawRefrain(Renderer& r,const Game& g){
    const auto& a=g.refrain;
    if(a.remaining<=0)return;
    const auto& note=a.play;
    int u=int(note.x-g.cameraX),v=int(note.y-g.cameraY);
    if(u< -200||u>r.width+200||v< -12||v>r.height+62)return;
    bool wait=a.waiting;
    float f=std::clamp(1.f-a.remaining/(wait?duet::delay:.33f),0.f,1.f);
    float power=wait?.38f+f*.41f:1-f*f;
    Scrawl ink{r};
    using C=uint32_t;
    C vivid=note.shade?0x8af3eb:0xffc674;
    C bright=note.shade?0xf4fffa:0xffefbd;
    C dark=note.shade?0x4a6dc0:0xb55b40;
    // Composite only the remembered figure, never the living actors around it.
    // Different bodies retain their own outlines, including wings and horns.
    Renderer imprint(86,65);
    imprint.playerSprite(42,48,Body(note.body),note.dir,g.time,false,note.shade);
    weaponSprite(imprint,42+note.dir*8,37,Weapon(note.weapon),note.dir,!wait);
    for(int j=1;j<64;j++){
        int sway=!g.reducedMotion&&wait?int(std::sin(j*.68f+g.time*20)*2):0;
        for(int i=1;i<85;i++){
            int index=j*86+i;
            auto pixel0=imprint.pixels[index];
            int x1=u+i-42+sway,y1=v+j-48;
            if(!pixel0||x1<0||x1>=r.width||y1<0||y1>=r.height)continue;
            auto& under=r.pixels[x1+y1*r.width];
            int grey=((pixel0>>16)&255)+((pixel0>>8)&255)+(pixel0&255);
            bool rim=!imprint.pixels[index+1]||!imprint.pixels[index-1]||!imprint.pixels[index-86];
            C c=rim?vivid:mix(dark,bright,grey/765.f);
            under=mix(under,c,power*(j%3==1&&!rim?.59f:.93f));
        }
    }
    ink.gleam(u,v-14,36,vivid,.34f*power);
    ink.x=u;ink.y=v-15;ink.d=note.dir;
    if(wait){
        for(int i=0;i<15;i++){
            float phi=i*.419f+f*.49f;
            int radius=22+int((1.f-f)*14);
            ink.p(int(std::cos(phi)*radius),int(std::sin(phi)*radius),i%3?vivid:bright);
        }
        return;
    }
    C edge=mix(dark,vivid,power);
    bool ranged=duet::projectile(note.weapon),both=duet::sweep(note.weapon);
    for(int dir:{1,-1}){
        if(dir<0&&!both)break;
        ink.d=note.dir*dir;
        int maxReach=duet::extent(g,note,ink.d);
        if(!maxReach)continue;
        if(ranged){
            int at=int(maxReach*(.22f+.78f*f));
            ink.seg(std::max(0,at-42),1,at,1,edge,2);
            ink.seg(std::max(0,at-17),0,at,0,bright);
            ink.star(at,0,3,bright);ink.gleam(at,0,14,vivid,.5f*power);
        }else{
            int start=int(-19+12*f),end=std::min(14,int(f*78)-7);
            for(int row=start;row<=end;row++){
                int a1=int(maxReach*(.98f-float((row+1)*(row+1))*.00165f));
                int w=std::max(1,3+int((row-start)*.2f)-int(7*f));
                ink.b(a1-w,row,w,1,edge);ink.p(a1,row,bright);
            }
        }
    }
}
