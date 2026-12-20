void towSurvey(bool verbose){
    using namespace tow;
    Game g;g.newGame();g.save.seed=g.rng=3468;
    int problems=0;
    auto check=[&](bool condition,int k,int u,int v,const char* note){
        if(!condition){problems++;std::cerr<<note<<" route "<<k<<" at "<<u<<" "<<v<<"\n";}
    };
    auto inspect=[&](int k){
        auto& m=g.room();int i=0;
        for(auto& a:m.spans){
            if(verbose)std::cout<<" "<<i<<"/"<<a.latch<<" : "<<a.a.x/16<<","<<a.a.y/16<<" <> "<<a.b.x/16<<","<<a.b.y/16<<"\n";
            for(bool b:{false,true}){
                g.spirit=b;auto p=a.end(b);int u=p.x/16,v=p.y/16;
                check(!g.blocked({p.x-6.f,p.y-22.f,12,22}),k,u,v,"solid at a socket");
                if(k<0){
                    for(int gate:{158,318,442,478})
                        check((a.a.x<gate*16)==(a.b.x<gate*16),k,u,v,"seal bypass");
                }else if(i<stations(k)){
                    check(i==a.latch,k,u,v,"missing latch");
                    if(!b){
                        g.player.x=float(p.x);g.player.y=float(floorAt(k,u)*16);
                        check(tow::select(g,0,0)==i,k,u,v,"cannot catch from ground");
                    }
                }
            }
            ++i;
        }
        if(k<0)return;
        int wet=0;
        for(int y=0;y<m.h;y++)for(int x=0;x<m.w;x++)if(m.at(x,y)==TileKind::Water){
            wet++;
            for(int dx:{-1,0,1}){
                auto tile=m.at(x+dx,y+(dx==0));
                check(tile==TileKind::Stone||tile==TileKind::Water,k,x,y,"unsupported water");
            }
        }
        check(wet>0,k,0,0,"missing water");
        for(auto& e:g.enemies)for(bool s:{false,true}){
            g.spirit=s;
            if(g.blocked(e.rect()))std::cerr<<"enemy "<<e.kind<<" xy "<<e.x<<","<<e.y<<" tile "<<int(m.at(int(e.x/16),int(e.y/16)-1))<<" "<<int(m.at(int(e.x/16),int(e.y/16)-2))<<"\n";
            check(!g.blocked(e.rect()),k,int(e.x/16),int(e.y/16),"buried enemy");
        }
        for(auto& o:m.objects){
            g.spirit=(o.targetRoom==int(tow::Sign::Summit));
            check(!g.blocked({o.x-6,o.y-22,12,22}),k,int(o.x/16),int(o.y/16),"buried fixture");
        }
        check(int(m.spans.size())>=stations(k),k,0,0,"too few lines");
    };
    inspect(-1);
    for(int k=0;k<tow::count;k++){
        auto& p=place(k);
        if(verbose)std::cout<<"course "<<k<<" "<<p.name.en<<"\n";
        for(auto v:{tow::Point{p.tx,p.ty},tow::Point{p.outX,p.outY}}){
            g.enterRoom(0,float(v.x*16+8),float(v.y*16));g.spirit=false;
            check(g.player.x==v.x*16+8&&!g.blocked(g.player.rect()),k,v.x,v.y,"buried access");
            check(g.tileSolid(g.room().at(v.x,v.y),false)||g.room().at(v.x,v.y)==TileKind::Platform,k,v.x,v.y,"access over air");
        }
        g.enterRoom(0,float(p.tx*16+8),float(p.ty*16));g.update(tick,{});
        check(g.nearObject>=0&&g.room().objects[g.nearObject].kind==ObjectKind::Towpath,k,p.tx,p.ty,"no prompt");
        enter(g);if(!active(g)){std::cerr<<"failed entrance "<<k<<"\n";tow::enter(g,k);problems++;}
        inspect(k);
        leave(g,false);
    }
    CHECK(!problems);
    std::cout<<"PASS 12 towpath surfaces, 24 access points, all catches, no additional gate bypass, closed pools\n";
}
void towPilgrim(){
    using namespace tow;
    int n=0;
    auto check=[&](bool condition,const Game& g,int to,int line){
        if(condition)return;
        auto& p=g.player;
        std::cerr<<"stopped "<<id(g)<<" target="<<to<<" x="<<p.x/16<<" y="<<p.y/16
            <<" realm="<<g.spirit<<" hook="<<g.line.cast.hooked<<" at test "<<line<<"\n";
        int tx=int(p.x/16),ty=int(p.y/16);
        for(int j=ty-8;j<=ty+3;j++){
            std::cerr<<j<<" ";for(int i=tx-11;i<=tx+11;i++)std::cerr<<(i==tx&&j==ty?'@':".#=MS~^oBGCW"[int(g.room().at(i,j))]);std::cerr<<"\n";
        }
        throw std::runtime_error("Physical crossing failed");
    };
    for(int k=0;k<12;k++){
        Game g;g.newGame();g.save.seed=3468;tow::enter(g,k);
        auto& p=g.player;
        CHECK(p.body==Body::Vessel&&g.save.traits.empty());
        auto update=[&](const Input& in){g.update(tick,in);n++;};
        auto idle=[&](int steps){while(steps-->0)update({});};
        // Test terrain independently from damage and loot. Verify enemy
        // respawn persistence against the same record before we set out.
        int foes=int(g.enemies.size());
        CHECK(foes>=5);
        for(auto& e:g.enemies)g.damageEnemy(e,20000);
        g.writeSave();g.continueGame();CHECK(g.enemies.empty()&&active(g)&&id(g)==k);
        auto walkTo=[&](int x){
            auto& p=g.player;
            int stuck=0;bool jump=false;
            for(int step=0;step<4400;step++){
                float dx=x-p.x;
                if(p.grounded&&std::abs(dx)<6.f&&std::abs(p.vx)<24)return;
                Input u;u.right=dx>5;u.left=dx< -5;
                if(p.grounded){
                    jump=false;
                    if(stuck>4&&std::abs(dx)>6){
                        jump=true;u.jumpPressed=true;stuck=0;
                    }
                }
                if(p.inWater&&p.grounded){jump=true;u.jumpPressed=true;}
                u.jump=jump;float old=p.x;
                update(u);stuck=std::abs(old-p.x)<.36f?stuck+1:0;
            }
            check(false,g,x/16,__LINE__);
        };
        auto visit=[&](tow::Sign kind){
            for(auto& o:g.room().objects)if(o.targetRoom==int(kind)){
                walkTo(int(o.x));check(g.nearObject>=0&&g.room().objects[g.nearObject].targetRoom==int(kind),g,int(o.x)/16,__LINE__);
                enter(g);return;
            }
            CHECK(false);
        };
        idle(58);
        visit(tow::Sign::Mooring);
        check(g.save.bell.towpath.rest==1,g,0,__LINE__);
        g.continueGame();CHECK(g.enemies.empty()&&active(g)&&id(g)==k&&g.save.bell.towpath.rest);
        for(int step=0;step<4;step++){
            int i=next(g);if(i<0)break;
            if(g.spirit){idle(28);edge(g,&Input::shiftPressed);idle(80);}
            auto a=g.room().spans[i];
            walkTo(a.a.x);
            if(g.spirit){edge(g,&Input::shiftPressed);idle(60);}
            check(!g.spirit,g,i,__LINE__);
            idle(38);
            edge(g,&Input::linePressed);check(g.line.cast.hooked==i,g,i,__LINE__);
            if(k==6){
                idle(23);
                for(int k0=0;k0<400&&!aligned(k,i,g.line.clock+tick);k0++)idle(1);
            }
            edge(g,&Input::shiftPressed);
            idle(40);
            check(g.spirit&&g.line.cast.hooked<0,g,i,__LINE__);
            if(direction(k,i)==1){
                idle(26);
                edge(g,&Input::linePressed);check(g.line.cast.hooked==i,g,i,__LINE__);
                idle(21);edge(g,&Input::shiftPressed);idle(37);
                check(!g.spirit,g,i,__LINE__);
            }
            check(fixed(g,i),g,i,__LINE__);
            if(g.spirit){edge(g,&Input::shiftPressed);idle(46);}
        }
        check(ready(g),g,0,__LINE__);
        visit(tow::Sign::Exit);
        check(done(g,k)&&g.investigation.page==bell::Page::Keepsake,g,0,__LINE__);
        enter(g);
        CHECK(g.roomId==0&&!g.spirit&&g.player.x==place(k).outX*16+8);
        g.continueGame();CHECK(done(g,k));
        tow::enter(g,k);CHECK(g.enemies.empty()&&ready(g));
        int shards=g.save.shards;
        visit(tow::Sign::Exit);
        check(g.investigation.page==bell::Page::Keepsake&&g.save.shards==shards,g,0,__LINE__);
        edge(g,&Input::escPressed);idle(5);
        visit(tow::Sign::Back);
        CHECK(g.roomId==0&&g.player.x==place(k).tx*16+8);
    }
    std::cout<<"PASS 12 Vessel-only crossings via movement, jump, Z/Q, altar, camp, return & reload, "<<n<<" ticks\n";
}
