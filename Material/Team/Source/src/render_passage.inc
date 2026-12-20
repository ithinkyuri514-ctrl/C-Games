// Luminance-preserving 8-bit blend. A weight of 256 reproduces b exactly.
static uint32_t knit(uint32_t a,uint32_t b,unsigned w){
 constexpr uint32_t pair=0xff00ffu;
 return ((((a&pair)*(256-w)+(b&pair)*w)>>8)&pair)|
        ((((a&0xff00u)*(256-w)+(b&0xff00u)*w)>>8)&0xff00u);
}
void Renderer::background(const Game&g){
 // Each visible column belongs to its own district. Only a narrow band of
 // atmospheric perspective mixes their silhouettes. One seam fits the lens.
 if(!g.rooms.empty()&&g.roomId==0&&g.room().districts.size()>1){
  auto& d=g.room().districts;
  int cx=int(g.cameraX),center=cx+width/2,bank=std::clamp(center/1280,0,int(d.size())-1);
  constexpr int mist=150;
  for(int i=1;i<int(d.size());i++){
   int edge=d[i].x-cx;
   if(edge<=-mist||edge>=width+mist)continue;
   if(d[i-1].biome==d[i].biome)break;
   Vista(*this,g,d[i-1].biome).draw();
   farBank.resize(pixels.size());pixels.swap(farBank);
   Vista(*this,g,d[i].biome).draw();
   const int start=std::clamp(edge-mist,0,width),end=std::clamp(edge+mist,0,width);
   int light[2*mist+1]{};
   for(int x=start;x<end;x++){
    float f=(x-edge+mist)/(2.f*mist);
    light[x-start]=int(f*f*(3-2*f)*256);
   }
   for(int y=0;y<height;y++){
    auto* left=farBank.data()+y*width;
    auto* row=pixels.data()+y*width;
    std::copy_n(left,start,row);
    for(int x=start;x<end;x++)row[x]=knit(left[x],row[x],light[x-start]);
   }
   return;
  }
  Vista(*this,g,d[bank].biome).draw();
 }else Vista(*this,g).draw();
}

void Renderer::cross(const Game&g){
 const auto& t=g.crossing;
 if(g.reducedMotion||t.age>=t.duration||t.duration<=0||g.mode!=Mode::Playing){
  lastPassage=t.serial;return;
 }
 if(t.serial!=lastPassage){
  lastPassage=t.serial;
  if(!hasPlace){previousPlace.clear();return;}
  previousPlace=presentationWorld;
 }
 if(previousPlace.size()!=pixels.size())return;
 // The player and the centre of the new scene are already live on frame 1.
 // HUD and input sit entirely outside the dissolve. No black frame.
 const float p=std::clamp(t.age/t.duration,0.f,1.f);
 const float ease=p*(2-p);
 const int X=std::max(t.x,width-t.x),Y=std::max(t.y,height-t.y);
 const int reach=53+int((X+130)*ease);
 const int radius=67+int((std::sqrt(float(X*X+Y*Y))+124)*ease);
 const int inner=radius*radius,outer=(radius+75)*(radius+75);
 const int rim=int(256*std::min(.96f,(1-p)*4));
 const auto glint=g.spirit?0x9579b7u:0x83cdcbu;
 for(int y=0;y<height;y++){
  int dy=y-t.y,cut=reach-std::max(0,-dy-30)*std::max(0,-dy-30)/(reach*2);
  int flow=int(11*std::sin(y*.076f-p*5)+4*std::cos(y*.17f+p*3));
  int rough=int(18*std::sin(y*.049f)+11*std::sin(y*.084f)+4*std::sin(y*.33f));
  int move=int((width+98)*ease)-38;
  for(int x=0;x<width;x++){
   int dx=x-t.x,v=0;
   switch(t.kind){
    case Passage::Threshold:v=(cut-std::abs(dx))*4+128;break;
    case Passage::Traverse:v=(move-(t.direction>0?width-1-x:x)+flow)*2+128;break;
    case Passage::Tunnel:case Passage::Undertow:case Passage::Veil:{
     int u=dx+(t.kind==Passage::Tunnel?rough:t.kind==Passage::Undertow?flow:0);
     int d=u*u+dy*dy;
     v=d<inner?256:d>=outer?0:((outer-d)<<8)/(outer-inner);
     break;
    }
   }
   if(v>=256)continue;
   int k=y*width+x;
   unsigned w=unsigned(std::clamp(std::max(v,256-rim),0,256));
   auto col=knit(previousPlace[k],pixels[k],w);
   if(t.kind==Passage::Veil&&v>20&&v<225)col=knit(col,glint,unsigned(122-std::abs(v-122)));
   if(t.kind==Passage::Threshold&&v>=120&&v<128)col=knit(col,0xefbd71,100);
   pixels[k]=col;
  }
 }
}
