    // Arms, tools and edge light share one wrist. Hits are resolved by
    // the simulation immediately. The first visible frame is the contact
    // pose, followed by travel, a short hold and a return into guard.
    void sleeve(P root,P hand,bool nearArm)const{
        P elbow=acting::bend(root,hand,8.3f,9.1f,1);
        P knot=acting::move(elbow,hand,.71f);
        pen(ink,{root,elbow,hand},7);
        pen(nearArm?denim:low,{root,elbow,hand},5);
        seg(root.u-2,root.v-1,elbow.u-2,elbow.v-1,nearArm?edge:iron,2);
        seg(elbow.u-2,elbow.v-2,knot.u,knot.v-2,nearArm?iron:bark);
        oval(root.u,root.v,4,4,ink);
        oval(root.u,root.v,3,3,low);
        pen(edge,{{root.u-3,root.v-1},{root.u-1,root.v-3},{root.u+1,root.v-3},{root.u+3,root.v-1}});
        b(root.u-1,root.v,2,2,brass);p(root.u-1,root.v,fire());
        oval(knot.u,knot.v,3,3,ink);oval(knot.u,knot.v,2,2,silk);
        b(knot.u-1,knot.v-2,3,1,light);
    }
    void knuckles(P hand,bool open)const{
        int u=hand.u,v=hand.v;
        oval(u,v,3,3,ink);oval(u,v,2,2,clay);
        b(u-1,v-2,3,2,flesh);p(u,v-2,light);
        if(open){
            for(int j=-1;j<2;j++){
                seg(u+1,v+j,u+5-std::abs(j),v+j*3,ink,2);
                seg(u+1,v+j,u+4-std::abs(j),v+j*3,flesh);
                p(u+4-std::abs(j),v+j*3,light);
            }
            seg(u,v-1,u-1,v-4,flesh,2);
        }else{
            seg(u+1,v-2,u+2,v+1,light);
            b(u-2,v,4,1,flesh);p(u-1,v+1,saddle);
        }
    }
    void sweep(P hand,float length,float height,int direction,int side,C color)const{
        using namespace acting;
        if(!blade||progress>.66f||game->reducedMotion)return;
        auto point=[&](float angle,float spread){
            return P{hand.u+side*px(std::cos(angle)*(length-spread)),
                     hand.v+direction*px(std::sin(angle)*(height-spread*.3f))};
        };
        float finish=-.04f+.91f*ease(progress,-.04f,.38f);
        float start=finish-1.24f*(1-ease(progress,.09f,.66f));
        for(int j=0;j<24;j++){
            float u=j/24.f,k=start+(finish-start)*u;
            P a=point(k,0),b0=point(k+(finish-start)/24,0);
            C shine=mix(color,chalk,u);
            if(j>5||j%2)seg(a.u,a.v,b0.u,b0.v,shine,j>14?2:1);
            if(j>7&&j%3){
                P inside=point(k,4+u*5);
                p(inside.u,inside.v,color);
            }
        }
    }
    void held(P hand,float angle,C glow)const{
        using namespace acting;
        const float ca=std::cos(angle),sa=std::sin(angle);
        auto at=[&](float a,float v){
            return P{hand.u+px(a*ca-v*sa),hand.v+px(a*sa+v*ca)};
        };
        auto line=[&](float a,float v,float h,float k,C color,int width=1){
            P from=at(a,v),to=at(h,k);
            seg(from.u,from.v,to.u,to.v,color,width);
        };
        auto pin=[&](float a,float v,int rad,C color){
            P c=at(a,v);oval(c.u,c.v,rad,rad,color);
        };
        C bladeEdge=shade?glass:0xfff1cb;
        C bronze=shade?0x669aa4:saddle;
        int reverseCut=reverse?-1:1;
        auto grip=[&](float a,float h){
            line(a,0,h,0,ink,4);line(a,0,h,0,bronze,2);
            line(a,-1,h,-1,brass);pin(a,0,2,brass);
        };
        switch(tool){
        case Weapon::Shardblade:{
            sweep(hand,26,15,reverseCut,1,glow);
            grip(-6,6);
            line(3,-5,4,4,ink,3);line(3,-5,4,4,brass,2);pin(4,0,1,fire());
            line(6,0,22,0,ink,5);line(20,0,26,-2,ink,3);
            line(6,0,21,0,iron,3);line(7,-1,21,-1,bladeEdge);line(21,-1,26,-2,bladeEdge);
            line(7,1,20,1,shade?lagoon:denim);
            line(9,0,12,0,glow);line(14,0,16,0,glow);pin(25,-2,1,White);
            break;}
        case Weapon::Bellglaive:{
            sweep(hand,48,20,1,1,glow);
            grip(-14,29);
            line(25,4,33,1,brass,3);line(28,-3,37,-3,ink,6);
            line(36,-2,48,2,ink,4);line(28,-2,38,-2,iron,4);
            line(36,-2,47,2,iron,3);line(28,-4,38,-4,bladeEdge);
            line(37,-4,49,2,bladeEdge,2);line(30,0,42,2,glow);
            line(30,-3,28,5,brass,2);pin(29,0,2,fire());
            break;}
        case Weapon::ThreadSickle:{
            float turn=blade?(1-ease(progress,0,1))*6.28318f:0;
            sweep(hand,16,13,1,1,glow);sweep({1,-14},28,12,-1,-1,glow);
            grip(-7,10);
            for(int j=-4;j<10;j++){
                float q=j*.267f+turn;
                P k=at(16+7*std::sin(q),-3-7*std::cos(q));
                oval(k.u,k.v,2,2,ink);oval(k.u,k.v,1,1,j%3?bladeEdge:glow);
            }
            P knot=at(-6,0);
            pen(iron,{knot,{1,-7},{-13,-10},{-15,-14}});
            if(blade){
                int v=-13-px(11*std::sin(progress*6.28f));
                seg(-13,-10,-27,v,glow);oval(-27,v,2,2,bladeEdge);
            }
            break;}
        case Weapon::AshHammer:{
            grip(-9,21);
            line(20,-7,20,7,ink,12);line(20,-7,20,7,0x895451,9);
            for(float j:{-1.f,1.f}){
                line(15,8*j,25,8*j,iron,4);line(15,9*j,25,9*j,bladeEdge);
            }
            line(18,-6,18,6,brass,2);line(23,-6,23,6,brass);
            pin(21,0,3,bark);pin(21,0,2,glow);
            if(blade&&progress<.48f){
                float q=ease(progress,0,.48f);
                for(int i=0;i<9;i++){
                    int u=hand.u+22+px((i-4)*4*q),v=-3-px(std::sin(3.14f*q)*(3+i%5*3));
                    seg(u,v,u+(i>4?1:-1),v-2,i%3?brass:chalk);
                }
            }
            break;}
        case Weapon::Lance:case Weapon::Harpoon:{
            bool hook=tool==Weapon::Harpoon;
            float length=hook?22.f:35.f+27.f*drive;
            grip(-14,length-7);
            for(int k=0;k<3;k++)line(6+k*4.f,-1,7+k*4.f,1,low);
            if(!(hook&&blade&&progress<.63f)){
                line(length-11,-2,length+3,0,ink,4);line(length-11,2,length+3,0,ink,4);
                line(length-11,-2,length+3,0,bladeEdge,2);line(length-10,2,length+3,0,edge,2);
                line(length-9,0,length+2,0,glow);
                if(hook)line(length-4,0,length-11,7,iron,2);
            }
            if(!hook){
                for(int j=0;j<13;j++){
                    P q=at(length-11-j,2+3*std::sin(t*9-j*.29f)+.32f*j);
                    b(q.u,q.v,2,3,j%3?silk:brass);
                }
                if(drive>.7f)line(19,-4,65,-1,chalk);
            }
            break;}
        case Weapon::Talons:{
            for(float side:{-1.f,0.f,1.f}){
                float len=17-std::abs(side)*3;
                line(0,side*2,len,side*5,ink,3);line(0,side*2,len,side*5,side?glow:bladeEdge);
                line(len,side*5,len+2,side*4,bladeEdge);
            }
            sweep(hand,20,11,reverseCut,1,glow);break;}
        case Weapon::GraveBow:{
            // Stave at the grip. As the arrow leaves the hand the string
            // overshoots once, then settles, without another visible arrow.
            float spring=blade?std::sin(progress*17)*(1-progress)*6:0;
            for(float side:{-1.f,1.f}){
                line(0,0,-2,10*side,ink,4);line(-2,10*side,-8,18*side,ink,3);
                line(0,0,-2,10*side,bronze,2);line(-2,10*side,-8,18*side,bladeEdge,2);
                line(-8,18*side,-9+spring,0,glow);pin(-8,18*side,1,brass);
            }
            if(!blade){
                line(-10,0,11,0,bronze);line(11,0,8,2,bladeEdge);line(11,0,8,-2,bladeEdge);
            }
            break;}
        case Weapon::ChainWhip:case Weapon::Censer:{
            bool lamp=tool==Weapon::Censer;
            grip(-6,6);
            P prev=at(6,0);
            // The trail and the last link use the same orbital path.
            // A hanging loop opens out to the reach of the blow, then
            // shortens under its own weight as the wielder recovers.
            auto link=[&](float time,float u){
                float spin=lamp?time*6.28318531f:0.f;
                float free=blade?1-ease(time,lamp?.76f:.36f,.97f):0.f;
                float slack=1-free;
                float reach=lamp?68.f-(hand.u+4)*std::cos(spin):82.f;
                float chain=free*reach*u;
                int sag=px(slack*(u*6+7*std::sin(3.14159f*u)));
                int wave=lamp?px(chain*.192f*std::sin(spin)):px(free*std::sin(7*u-11*time)*6);
                return P{hand.u+px(4+std::cos(spin)*chain+slack*std::sin(u*4.7f)*8),
                         hand.v+sag+wave};
            };
            if(lamp&&blade&&!game->reducedMotion){
                P tail=link(progress,1);
                for(int j=1;j<=18;j++){
                    float age=progress-.012f*j;
                    if(age<0)break;
                    P ember=link(age,1);
                    C hue=j>12?rust:j>6?brass:gold;
                    if(j<10&&progress<.79f)seg(ember.u,ember.v,tail.u,tail.v,hue);
                    else p(ember.u,ember.v-j%4,hue);
                    if(j%3==0)p(ember.u+2,ember.v-j/2,gold);
                    tail=ember;
                }
            }
            for(int j=1;j<=31;j++){
                P q=link(progress,j/31.f);
                seg(prev.u,prev.v,q.u,q.v,ink,2);seg(prev.u,prev.v,q.u,q.v,j%2?bladeEdge:iron);
                prev=q;
            }
            int radius=lamp?5:3;
            oval(prev.u,prev.v,radius,radius,bark);
            oval(prev.u,prev.v,radius-1,radius-1,glow);
            if(lamp)for(int j:{-2,2})seg(prev.u+j,prev.v-3,prev.u+j,prev.v+4,ink);
            p(prev.u,prev.v,White);gleam(prev.u,prev.v,13,glow,.42f);
            break;}
        case Weapon::Scattergun:{
            line(-8,3,6,0,ink,7);line(-8,3,5,0,bronze,4);
            line(2,-3,19,-3,ink,7);line(2,-3,19,-3,iron,5);
            line(3,-5,19,-5,bladeEdge);line(3,-2,19,-2,low);
            line(15,-6,15,0,brass,2);pin(3,-3,2,glow);
            if(blade&&progress<.24f){
                float q=1-ease(progress,.03f,.24f);
                line(20,-3,20+10*q,-3,fire(),px(4*q)+1);
                P end=at(21,-3);gleam(end.u,end.v,23,brass,q*.6f);
            }
            break;}
        case Weapon::StormRod:{
            grip(-8,18);
            for(float side:{-1.f,1.f}){
                line(16,0,21,5*side,edge,2);line(21,5*side,26,3*side,bladeEdge);
            }
            pin(23,0,4,low);pin(23,0,3,glow);pin(23,0,1,White);
            if(drive>.58f)for(int i=0;i<4;i++)line(25,0,30+i*4.f,3*std::sin(t*36+i),glow);
            break;}
        case Weapon::Sunwheel:
            if(game->kit.sling<=0)for(int j=0;j<7;j++){
                float q=j*.8976f+t*1.5f;
                P prev=at(5+8*std::cos(q),8*std::sin(q));
                P end=at(5+8*std::cos(q+.89f),8*std::sin(q+.89f));
                seg(prev.u,prev.v,end.u,end.v,brass,3);seg(hand.u,hand.v,end.u,end.v,glow);
                p(end.u,end.v,bladeEdge);
            }
            break;
        case Weapon::BellShield:
            forgedWeapon(r,tx(hand.u),ty(hand.v+3),tool,d,false);
            if(drive>.61f)for(int j=-10;j<=10;j++){
                float q=j*.12f;
                p(hand.u+px(17*std::cos(q)),hand.v+px(14*std::sin(q)),glow);
            }
            break;
        }
    }
    void action()const{
        using namespace acting;
        P hand{11-px(2*step),-14-px(2*std::abs(step))};
        P off{-4+px(7*step),-12-px(5*std::abs(step))};
        if(fall){hand={11,-19+px(vertical*3)};off={-12,-22-px(vertical*6)};}
        if(water){hand={9+px(6*step),-16-px(6*push)};off={-5-px(8*step),-17+px(6*push)};}
        if(dash){off={-16,-18};hand={9,-19};}
        if(bell){off={1,-17};hand={9,-16};}
        if(hanging)off={-10,-36};
        if(!game){
            sleeve({4,-21},hand,false);knuckles(hand,false);
            sleeve({-5,-22},off,true);knuckles(off,false);
            return;
        }
        const auto& motion=game->actorMotion;
        const bool thrust=tool==Weapon::Lance||tool==Weapon::Harpoon;
        const bool heavy=tool==Weapon::Bellglaive||tool==Weapon::AshHammer||thrust;
        const bool shot=tool==Weapon::Scattergun||tool==Weapon::GraveBow||tool==Weapon::StormRod;
        const bool rising=reverse&&(tool==Weapon::Shardblade||tool==Weapon::Talons);
        const float aim=motion.aim*(motion.aim<0?.42f:.32f);
        float angle=heavy?-1.04f:shot?-.51f:-.84f;
        if(tool==Weapon::GraveBow){angle=-.63f;hand.u+=2;hand.v-=2;}
        if(tool==Weapon::ChainWhip||tool==Weapon::Censer)angle=-.42f;
        angle+=.09f*step+.06f*vertical+.12f*land;
        if(dash&&!heavy)angle=-.18f;
        if(heavy&&!blade)hand.v-=2;
        float through=ease(progress,0,.42f);
        float pull=beat(progress,.02f,.28f,.8f);
        if(blade){
            P target{15,-17};
            float cut=(rising?-1:1)*(-.09f+through*.49f);
            if(shot||tool==Weapon::Harpoon){
                int recoil=tool==Weapon::Scattergun?6:tool==Weapon::GraveBow?1:3;
                cut=aim-.039f*recoil*pull;
                target={15-px(recoil*pull),-15+motion.aim*5-px(2*pull)};
            }else if(thrust){
                cut=-.05f+.08f*through;
                target={17-px(through*3),-16};
            }else if(tool==Weapon::BellShield||tool==Weapon::Sunwheel){
                target={16-px(through*4),-16-px(pull*2)};cut=0;
            }else if(tool==Weapon::AshHammer){
                target={14,-14+px(3*through)};cut=.11f+.19f*through;
            }else if(tool==Weapon::Bellglaive){
                target={14,-18+px(4*through)};cut=-.13f+.29f*through;
            }else if(tool==Weapon::ChainWhip||tool==Weapon::Censer){
                target={13,-16-px(3*pull)};cut=-.11f;
            }else{
                target.v+=px((rising?-1:1)*(6*through-3));
            }
            hand=arc(hand,target,drive,2);
            angle+=(cut-angle)*drive;
        }
        if(heavy||tool==Weapon::Scattergun){
            const int back=tool==Weapon::Scattergun?6:tool==Weapon::AshHammer?8:12;
            P support{hand.u-px(back*std::cos(angle)),hand.v-px(back*std::sin(angle))};
            float reach=std::max(drive,run?.1f:0.f);
            off=move(off,support,reach);
        }else if(tool==Weapon::GraveBow){
            off=move(off,{3-px(8*pull),-15+motion.aim*3},drive);
        }else off=move(off,{-16,-18+px(4*through)},drive);
        if(stun>0&&!blade){
            hand=move(hand,{9,-19},stun);off=move(off,{-4,-18},stun);
            angle+=.25f*stun;
        }
        // The other hand remains independent. A soul can be fired while
        // a blade is still recovering. Both effects have their own clock.
        if(casting>0)off=arc(off,{10,-15+motion.channel*7},casting,4.f);
        sleeve({4,-21},hand,false);
        if(!bell||blade)held(hand,angle,pack::gear(pack::Group::Arms,int(tool)).color);
        knuckles(hand,blade&&(tool==Weapon::Sunwheel&&game->kit.sling>0));
        sleeve({-5,-22},off,true);
        knuckles(off,casting>.26f||(tool==Weapon::GraveBow&&drive>.3f));
        if(casting>.05f){
            C radiance=pack::gear(pack::Group::Spirit,int(game->player.soul)).color;
            int u=off.u+6,v=off.v;
            gleam(u,v,16,radiance,casting*.58f);
            for(int j=0;j<6;j++){
                float q=j*1.0472f+motion.cast*11.f;
                p(u+px(6*casting*std::cos(q)),v+px(7*casting*std::sin(q)),radiance);
            }
            p(u,v,White);
        }
    }
