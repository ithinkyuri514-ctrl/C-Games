namespace {
template<class Actor> void moveOnGrade(Game& game,Actor& p,float dx,float dy,bool ghost,bool drop){
 const auto& map=game.room();
 auto upper=[&](TileKind t,int y){
    return y<0&&loft::enabled(map)&&(t==TileKind::Material||t==TileKind::Spirit);
 };
 auto solid=[&](int x,int y){auto t=map.at(x,y);return !upper(t,y)&&game.tileSolid(t,game.spirit,ghost);};
 auto query=[&](Rect b,auto&& collision){
    for(int ty=int(std::floor(b.y/Tile));ty<=int(std::floor((b.y+b.h-.01f)/Tile));ty++)
        for(int tx=int(std::floor(b.x/Tile));tx<=int(std::floor((b.x+b.w-.01f)/Tile));tx++)
            collision(tx,ty);
 };
 int steps=std::max(1,int(std::ceil(std::max(std::abs(dx),std::abs(dy))/4)));
 float sx=dx/steps,sy=dy/steps;
 for(int i=0;i<steps;++i){
    float oldX=p.x,oldY=p.y;
    bool follow=false;
    if(sx!=0){
        Rect foot=p.rect();
        if(sy>=0){
            foot.y=p.y-.05f;foot.h=.5f;
            query(foot,[&](int tx,int ty){
                if(map.at(tx,ty)==TileKind::Stone&&std::abs(footHeight(map,foot,tx,ty)-p.y)<.5f)follow=true;
            });
        }
        p.x+=sx;
        Rect b=p.rect();
        float rise=0,limit=p.x;
        bool hits=false;
        query(b,[&](int tx,int ty){
            if(!solid(tx,ty)||!hitsMatter(map,b,tx,ty))return;
            float lift=p.y-footHeight(map,b,tx,ty);
            if(map.at(tx,ty)==TileKind::Stone&&lift<=std::abs(sx)+.6f&&p.vy>=0){
                rise=std::max(rise,lift);return;
            }
            hits=true;
            limit=sx>0?std::min(limit,tx*Tile-b.w/2):std::max(limit,(tx+1)*Tile+b.w/2);
        });
        if(hits){
            p.x=sx>0?std::max(oldX,limit):std::min(oldX,limit);
            p.vx=0;sx=0;
        }else if(rise>0){
            p.y-=rise;
            b=p.rect();
            query(b,[&](int tx,int ty){if(solid(tx,ty)&&hitsMatter(map,b,tx,ty))hits=true;});
            if(hits){p.x=oldX;p.y=oldY;p.vx=0;sx=0;}
        }
    }
    float from=p.y;
    p.grounded=false;
    p.y+=sy;
    Rect b=p.rect();
    // Follow a falling grade for at most the distance travelled horizontally.
    // Never stick to the lip of a hole or pull a jumping actor down.
    if(follow&&sy>=0)b.h+=std::abs(sx)+.06f;
    float dest=b.y+b.h;
    bool hit=false;
    query(b,[&](int tx,int ty){
        auto tile=map.at(tx,ty);
        bool deck=!drop&&sy>=0&&from<=ty*Tile+.5f&&(tile==TileKind::Platform||
            (upper(tile,ty)&&game.tileSolid(tile,game.spirit))||
            (game.roomId==0&&wake::rail(game.save.funerals,tx,ty,game.spirit))||stairs::grate(game,tx,ty));
        if(!deck&&(!solid(tx,ty)||!hitsMatter(map,b,tx,ty)))return;
        float floor=footHeight(map,b,tx,ty);
        if(sy>=0){
            if(floor>p.y+.01f&&(!follow||tile!=TileKind::Stone))return;
            dest=std::min(dest,floor);
        }else dest=std::max(dest,(ty+1)*Tile+b.h);
        hit=true;
    });
    if(!drop&&sy>=0&&game.roomId==0&&p.y<365.f){
        float contact=hit?dest:p.y;
        if(arc::landing(game,oldX,oldY,p.x,contact)&&(!hit||contact<dest)){
            dest=contact;hit=true;
        }
    }
    if(hit){p.y=dest;p.vy=0;p.grounded=sy>=0;sy=p.grounded?.02f:0.f;}
 }
}
}
void Game::movePlayer(float dx,float dy){
 moveOnGrade(*this,player,dx,dy,player.body==Body::Revenant&&player.dashTime>0,player.dropTime>0);
 if(player.grounded){player.jumps=0;player.flight=0;}
 player.x=std::clamp(player.x,22.f,float(room().w*Tile-22));
}
void Game::moveEnemy(Enemy&e,float dx,float dy){
 // Edge stones mark the two open shafts. A charge can reach the lip
 // but cannot carry a main guardian off the road and into a buried shop.
 if(roomId==0&&e.kind>=10&&e.kind<=12&&e.homeX>0){
  int road=int(e.homeX/1280.f)*1280;
  float from=road+(e.kind==12?44:12)*16.f+15,until=road+68*16.f-16;
  if(e.homeX>=from&&e.homeX<=until){
   float next=std::clamp(e.x+dx,from,until);
   if(next!=e.x+dx)e.vx=0;
   dx=next-e.x;
  }
 }
 moveOnGrade(*this,e,dx,dy,false,false);
 e.x=std::clamp(e.x,28.f,float(room().w*Tile-28));
 if(e.y>room().h*Tile+50)e.dead=true;
}
