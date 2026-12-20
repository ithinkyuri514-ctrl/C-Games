#include "grade.h"
#include "liquids.h"
#include "roots.h"
#include "stairs.h"
#include "render.h"
#include "street.h"
#include "cjk_font.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cctype>
#include <sstream>

namespace sf {
namespace {
constexpr uint32_t Ink=0x080f19,White=0xe4e9dc,Muted=0x869fa8,Gold=0xe5bb77,Teal=0x76e0cf,Violet=0xbda5ef;
uint32_t mix(uint32_t a,uint32_t b,float t){t=std::clamp(t,0.f,1.f);int r=int(((a>>16)&255)*(1-t)+((b>>16)&255)*t),g=int(((a>>8)&255)*(1-t)+((b>>8)&255)*t),bl=int((a&255)*(1-t)+(b&255)*t);return uint32_t((r<<16)|(g<<8)|bl);}
unsigned hash(int x,int y){unsigned n=unsigned(x)*374761393u+unsigned(y)*668265263u;n=(n^(n>>13))*1274126177u;return n^(n>>16);}
std::array<uint8_t,5> glyph(char c){
 switch(std::toupper(static_cast<unsigned char>(c))){
 case 'A':return{0x7e,0x11,0x11,0x11,0x7e};case 'B':return{0x7f,0x49,0x49,0x49,0x36};case 'C':return{0x3e,0x41,0x41,0x41,0x22};case 'D':return{0x7f,0x41,0x41,0x22,0x1c};case 'E':return{0x7f,0x49,0x49,0x49,0x41};case 'F':return{0x7f,0x09,0x09,0x09,0x01};case 'G':return{0x3e,0x41,0x49,0x49,0x7a};case 'H':return{0x7f,0x08,0x08,0x08,0x7f};case 'I':return{0,0x41,0x7f,0x41,0};case 'J':return{0x20,0x40,0x41,0x3f,0x01};case 'K':return{0x7f,0x08,0x14,0x22,0x41};case 'L':return{0x7f,0x40,0x40,0x40,0x40};case 'M':return{0x7f,0x02,0x0c,0x02,0x7f};case 'N':return{0x7f,0x04,0x08,0x10,0x7f};case 'O':return{0x3e,0x41,0x41,0x41,0x3e};case 'P':return{0x7f,0x09,0x09,0x09,0x06};case 'Q':return{0x3e,0x41,0x51,0x21,0x5e};case 'R':return{0x7f,0x09,0x19,0x29,0x46};case 'S':return{0x46,0x49,0x49,0x49,0x31};case 'T':return{0x01,0x01,0x7f,0x01,0x01};case 'U':return{0x3f,0x40,0x40,0x40,0x3f};case 'V':return{0x1f,0x20,0x40,0x20,0x1f};case 'W':return{0x3f,0x40,0x38,0x40,0x3f};case 'X':return{0x63,0x14,0x08,0x14,0x63};case 'Y':return{0x07,0x08,0x70,0x08,0x07};case 'Z':return{0x61,0x51,0x49,0x45,0x43};
 case '0':return{0x3e,0x51,0x49,0x45,0x3e};case '1':return{0,0x42,0x7f,0x40,0};case '2':return{0x62,0x51,0x49,0x49,0x46};case '3':return{0x22,0x41,0x49,0x49,0x36};case '4':return{0x18,0x14,0x12,0x7f,0x10};case '5':return{0x27,0x45,0x45,0x45,0x39};case '6':return{0x3c,0x4a,0x49,0x49,0x30};case '7':return{0x01,0x71,0x09,0x05,0x03};case '8':return{0x36,0x49,0x49,0x49,0x36};case '9':return{0x06,0x49,0x49,0x29,0x1e};
 case '^':return{0x08,0x04,0x02,0x04,0x08};case 34:return{0,3,0,3,0};case '~':return{0x08,0x04,0x08,0x10,0x08};
 case '.':return{0,0x60,0x60,0,0};case ',':return{0,0x40,0x20,0,0};case ':':return{0,0x36,0x36,0,0};case ';':return{0,0x56,0x36,0,0};case '!':return{0,0,0x5f,0,0};case '?':return{0x02,0x01,0x59,0x09,0x06};case '-':return{0x08,0x08,0x08,0x08,0x08};case '+':return{0x08,0x08,0x3e,0x08,0x08};case '/':return{0x20,0x10,0x08,0x04,0x02};case '\\':return{0x02,0x04,0x08,0x10,0x20};case '[':return{0,0x7f,0x41,0x41,0};case ']':return{0,0x41,0x41,0x7f,0};case '(':return{0,0x1c,0x22,0x41,0};case ')':return{0,0x41,0x22,0x1c,0};case '=':return{0x14,0x14,0x14,0x14,0x14};case '>':return{0,0x41,0x22,0x14,0x08};case '<':return{0x08,0x14,0x22,0x41,0};case '&':return{0x36,0x49,0x55,0x22,0x50};case 39:return{0,0,0x03,0,0};case '%':return{0x63,0x13,0x08,0x64,0x63};case '*':return{0x14,0x08,0x3e,0x08,0x14};case '#':return{0x14,0x7f,0x14,0x7f,0x14};case '_':return{0x40,0x40,0x40,0x40,0x40};case '|':return{0,0,0x7f,0,0};default:return{0,0,0,0,0};
 }
}
struct Utf8Unit {uint32_t cp;std::string bytes;};
std::vector<Utf8Unit> utf8(const std::string&s){std::vector<Utf8Unit> out;for(size_t i=0;i<s.size();){size_t start=i;unsigned char lead=static_cast<unsigned char>(s[i++]);uint32_t cp=lead;int count=lead<0x80?0:lead>=0xc2&&lead<0xe0?1:lead>=0xe0&&lead<0xf0?2:lead>=0xf0&&lead<0xf5?3:-1;if(count<0){out.push_back({'?',"?"});continue;}if(count){cp=lead&((1u<<(6-count))-1);bool valid=i+size_t(count)<=s.size();for(int n=0;n<count&&valid;n++){unsigned char c=static_cast<unsigned char>(s[i+n]);if((c&0xc0)!=0x80)valid=false;else cp=(cp<<6)|(c&0x3f);}if(!valid){out.push_back({'?',"?"});continue;}i+=count;}out.push_back({cp,s.substr(start,i-start)});}return out;}
bool hasCjk(const std::string&s){for(unsigned char c:s)if(c>=0x80)return true;return false;}
int rawWidth(const std::string&s,int scale=1){int widest=0,current=0;for(const auto&u:utf8(s)){if(u.cp=='\n'){widest=std::max(widest,current);current=0;}else current+=(u.cp<128?6:12)*scale;}return std::max(widest,current)-(s.empty()?0:scale);}
std::vector<std::string> wrapped(Renderer&r,int width,const std::string&source){
 // textWidth omits the final glyph's advance gap. Permit that same final
 // column here so an exactly fitted toast does not acquire a spurious line.
 width+=1;
 std::string s=r.localized(source);auto units=utf8(s);std::vector<std::string> lines;std::string line;int lineWidth=0;
 auto flush=[&](){while(!line.empty()&&line.back()==' ')line.pop_back();lines.push_back(line);line.clear();lineWidth=0;};
 auto closing=[](uint32_t c){switch(c){case 0x3002:case 0x3001:case 0xff0c:case 0xff1b:case 0xff1a:case 0xff01:case 0xff1f:case 0xff09:case 0x3009:case 0x300b:case 0x3011:case 0x300d:case 0x300f:case 0x201d:case 0x2019:return true;default:return false;}};
 for(size_t i=0;i<units.size();){if(units[i].cp=='\n'){flush();i++;continue;}std::string token;int tokenWidth=0;
  if(units[i].cp<128&&units[i].cp!=' '){while(i<units.size()&&units[i].cp<128&&units[i].cp!=' '&&units[i].cp!='\n'){token+=units[i++].bytes;tokenWidth+=6;}}
  else {token=units[i].bytes;tokenWidth=units[i].cp<128?6:12;i++;}
  // A closing CJK mark travels with its preceding glyph. This prevents lone
  // punctuation lines while keeping every paragraph inside its original box.
  while(i<units.size()&&closing(units[i].cp)){token+=units[i++].bytes;tokenWidth+=12;}
  if(token==" "&&line.empty())continue;
  if(lineWidth+tokenWidth>width&&!line.empty())flush();
  if(token==" "&&line.empty())continue;
  if(tokenWidth>width){for(const auto&u:utf8(token)){int advance=u.cp<128?6:12;if(lineWidth+advance>width&&!line.empty())flush();line+=u.bytes;lineWidth+=advance;}}
  else {line+=token;lineWidth+=tokenWidth;}
 }
 if(!line.empty())flush();
 return lines;
}
void wrap(Renderer&r,int x,int y,int width,const std::string&s,uint32_t color,int step=12){const std::string translated=r.localized(s);if(hasCjk(translated))step=std::max(step,14);for(const auto&line:wrapped(r,width,translated)){r.text(x,y,line,color);y+=step;}}
std::string clipped(Renderer&r,const std::string&s,int width){std::string value=r.localized(s);if(rawWidth(value)<=width)return value;std::string out;int used=0;for(const auto&u:utf8(value)){int advance=u.cp<128?6:12;if(used+advance>width-18)break;out+=u.bytes;used+=advance;}return out+"...";}
int wrapLines(Renderer&r,int x,int y,int width,const std::string&s,uint32_t color,int limit,int step=14){auto lines=wrapped(r,width,s);int count=std::min(limit,int(lines.size()));for(int i=0;i<count;i++){std::string value=lines[i];if(i==count-1&&count<int(lines.size()))value=clipped(r,value+"...",width);r.text(x,y+i*step,value,color);}return count*step;}
const char*questStateName(QuestState state){switch(state){case QuestState::Active:return "ACTIVE";case QuestState::Ready:return "READY TO TURN IN";case QuestState::Completed:return "COMPLETED";default:return "AVAILABLE";}}
uint32_t questStateColor(QuestState state){return state==QuestState::Ready?Teal:state==QuestState::Completed?0x87ae89:state==QuestState::Active?Gold:Muted;}
void diamond(Renderer&r,int x,int y,int rad,uint32_t color){for(int i=-rad;i<=rad;++i)r.line(x-(rad-std::abs(i)),y+i,x+rad-std::abs(i),y+i,color);}
void branch(Renderer&r,int x,int y,float angle,int len,int depth,uint32_t color){if(depth<=0||len<2)return;int ex=x+int(std::cos(angle)*len),ey=y+int(std::sin(angle)*len);for(int i=0;i<std::max(1,depth-1);++i)r.line(x+i,y,ex+i,ey,color);branch(r,ex,ey,angle-0.58f,int(len*.7f),depth-1,color);branch(r,ex,ey,angle+.48f,int(len*.73f),depth-1,color);}
void meter(Renderer&r,int x,int y,int w,int h,float value,uint32_t color){r.rect(x,y,w,h,0x02080d);r.rect(x+1,y+1,w-2,h-2,0x25313b);int fill=std::clamp(int((w-4)*value),0,w-4);r.rect(x+2,y+2,fill,h-4,mix(color,0,0.25f));r.rect(x+2,y+2,fill,std::max(1,(h-4)/2),color);r.rect(x+2,y+2,fill,1,mix(color,White,.35f));}
void closeButton(Renderer&r,int x,int y){r.rect(x,y,18,18,0x26373e);r.line(x+5,y+5,x+12,y+12,Gold);r.line(x+12,y+5,x+5,y+12,Gold);}
#include "render_tools.inc"
void weaponSprite(Renderer&r,int x,int y,Weapon weapon,int facing,bool attacking=false){
 if(int(weapon)>=6){forgedWeapon(r,x,y,weapon,facing,attacking);return;}
 const int f=facing;uint32_t blade=0xc4e4d6,steel=0x647e89,leather=0xa1876b;
 if(weapon==Weapon::Shardblade){int ex=x+f*(attacking?24:11),ey=y-(attacking?1:10);r.line(x,y,ex,ey,steel);r.line(x,y-1,ex,ey-1,blade);r.line(x-f*3,y-3,x+f*3,y+3,Gold);r.line(x-f*4,y+4,x,y,leather);r.pixel(ex+f,ey-2,White);}
 else if(weapon==Weapon::Bellglaive){int dx=attacking?29:8,dy=attacking?0:-29;r.line(x-f*10,y+9,x+f*dx,y+dy,0x6d5d55);r.line(x-f*10,y+10,x+f*dx,y+dy+1,0xbea980);for(int i=0;i<10;i++){int bx=x+f*(dx-i/3),by=y+dy+i;r.line(bx,by,bx+f*(6-i/2),by,blade);}r.line(x+f*(dx-3),y+dy+11,x+f*(dx+5),y+dy+9,Gold);r.rect(x-f*5,y+3,3,3,0xeee0b0);}
 else if(weapon==Weapon::ThreadSickle){r.line(x-f*4,y+4,x+f*8,y-7,leather);r.line(x+f*8,y-7,x+f*10,y-12,steel);r.line(x+f*10,y-12,x+f*17,y-14,blade);r.line(x+f*17,y-14,x+f*21,y-9,blade);r.line(x+f*21,y-9,x+f*17,y-5,blade);r.line(x-f*2,y+3,x-f*12,y+8,0x758d92);r.line(x-f*12,y+8,x-f*17,y+5,0x758d92);r.pixel(x+f*19,y-10,White);}
 else if(weapon==Weapon::AshHammer){int hx=x+f*(attacking?24:9),hy=y-(attacking?3:22);r.line(x-f*4,y+6,hx,hy,leather);r.line(x-f*3,y+6,hx+1,hy,Gold);r.rect(hx-9,hy-6,19,12,0x28363e);r.rect(hx-8,hy-6,17,3,steel);r.rect(hx-5,hy-3,11,6,0x796957);r.line(hx-3,hy-4,hx+2,hy+3,0xf4bd74);r.pixel(hx+3,hy+4,0xffe1a0);}
 else if(weapon==Weapon::GraveBow){for(int i=0;i<29;i++){float a=-1.3f+i*.093f;r.pixel(x+f*int(std::cos(a)*12),y+int(std::sin(a)*18),blade);}r.line(x+f*3,y-17,x+f*(attacking?-5:3),y,0xa8a18b);r.line(x+f*(attacking?-5:3),y,x+f*3,y+17,0xa8a18b);r.line(x-f*8,y,x+f*18,y,leather);r.line(x+f*18,y,x+f*14,y-3,blade);r.line(x+f*18,y,x+f*14,y+3,blade);}
 else {r.line(x-f*3,y+5,x+f*6,y-7,leather);int length=attacking?51:24;for(int i=0;i<length;i+=3){int yy=y-7+(attacking?int(std::sin(i*.18f)*4):i/2);r.rect(x+f*(6+i),yy,2,2,i%6?steel:blade);}int endY=y-7+(attacking?int(std::sin(length*.18f)*4):length/2);diamond(r,x+f*(6+length),endY,3,0xb9b59b);}
}
#include "render_paint.inc"
#include "render_acting.inc"
#include "render_wayfarer.inc"
#include "render_folk.inc"
#include "render_revenants.inc"
#include "render_street_sitters.inc"
#include "render_anchors.inc"
#include "render_prints.inc"
#include "render_entrances.inc"
#include "render_custody.inc"
void smallProp(Renderer&r,int x,int y,int kind,int biome,float t){
 uint32_t c=biome==4||biome==6?0x586e59:0x62676c,light=biome==4?0x99ab7b:0xa9a594;
 if(kind==0){r.rect(x-6,y-10,12,9,0x514b4b);r.rect(x-8,y-8,16,5,0x6f5d53);r.rect(x-5,y-12,10,3,0x9b8170);r.rect(x-3,y-11,6,1,0x3b3b42);r.line(x-4,y-8,x-4,y-3,0x9b8170);r.line(x+3,y-6,x+1,y-2,0x3b3b42);}
 else if(kind==1){r.rect(x-9,y-6,18,3,0x735a51);r.rect(x-7,y-9,13,3,0x7f8b79);r.rect(x-6,y-11,14,2,0x4e6670);r.line(x-7,y-4,x+7,y-4,0xc3b397);r.line(x-5,y-7,x+3,y-7,0xc3b397);r.pixel(x+6,y-10,Gold);}
 else if(kind==2){r.rect(x-7,y-2,15,2,c);r.rect(x-4,y-4,9,2,light);r.rect(x-1,y-13,3,10,0xbdb49a);r.pixel(x,y-10,0xe4d1a4);r.rect(x-1,y-16,3,3,0xc68655);r.pixel(x,y-17-int(std::sin(t*8+x)*1.5f),0xf9dea0);r.glow(x,y-15,19,0xe6b56f,.18f);}
 else if(kind==3){r.line(x-9,y-2,x+7,y-6,0x91978c);r.line(x-8,y-6,x+9,y-1,0x6c7771);r.rect(x-3,y-9,8,7,0x9da396);r.rect(x-2,y-8,6,5,0xb4b6a2);r.rect(x-1,y-6,2,2,0x384b52);r.pixel(x+3,y-6,0x384b52);r.line(x-1,y-3,x+4,y-3,0x53656a);}
 else if(kind==4){r.rect(x-8,y-5,17,5,0x53636b);r.rect(x-5,y-10,11,5,0x6c7c7e);r.line(x-4,y-10,x+3,y-10,0x9aa997);r.line(x-2,y-9,x+2,y-6,0x3b505b);r.rect(x+9,y-3,6,3,0x53636b);}
 else if(kind==5){for(int k=-1;k<2;k++){int yy=y-9-std::abs(k)*5;r.line(x+k*6,y,x+k*6,yy,0x4f7567);r.circle(x+k*6,yy,4,0x608b78);r.rect(x+k*6-5,yy+1,10,6,0x132c30);r.line(x+k*6-3,yy,x+k*6+3,yy,0xa3c6a0);r.pixel(x+k*6-1,yy-2,0xc5d5a3);}}
 else {r.rect(x-11,y-3,22,3,0x4d5358);r.rect(x-8,y-5,15,2,0x7d7e75);r.line(x-7,y-4,x+7,y-3,0xa1a28d);r.line(x-7,y-1,x+3,y-10,0x4d5358);r.rect(x+7,y-8,4,6,0x5b696b);}
}
void forgeSprite(Renderer&r,const Game&g,const Object&o,int x,int y){
 bool lit=o.id>=0&&o.id<int(g.save.checkpoints.size())&&g.save.checkpoints[o.id];bool current=g.save.checkpointRoom==g.roomId&&std::abs(g.save.checkpointX-o.x)<12&&std::abs(g.save.checkpointY-o.y)<12;
 uint32_t ember=g.spirit?0xa8c9e7:0xffbd6e;r.glow(x,y-24,77,ember,.21f);r.rect(x-29,y-3,59,6,0x26333a);r.rect(x-25,y-7,51,5,0x5b6060);r.line(x-25,y-7,x+25,y-7,0xa29b82);
 for(int row=0;row<3;row++)for(int col=0;col<4;col++){int xx=x-20+col*10+(row%2)*2,yy=y-10-row*7;r.rect(xx,yy,9,6,0x45494d);r.line(xx,yy,xx+8,yy,0x6b6b60);}
 r.rect(x-8,y-23,17,17,0x171e27);r.rect(x-6,y-20,13,13,0x9b5439);for(int i=0;i<4;i++){int h=5+int((std::sin(g.time*7+i*1.7f)+1)*4);r.rect(x-5+i*3,y-7-h,2,h,i%2?ember:0xffdc98);}for(int i=-5;i<=5;i+=5)r.rect(x+i,y-22,2,16,0x353b3d);
 r.rect(x-21,y-31,43,5,0x2b343c);r.rect(x-19,y-32,39,2,0xc0ab7d);r.rect(x-15,y-28,31,2,0x7d7460);for(int i=0;i<12;i++){int h=8+int((std::sin(g.time*5+i*2)+1)*6);r.rect(x-12+i*2,y-32-h,2,h,i%3?0xc77948:ember);}r.rect(x-10,y-35,21,2,0xffd49a);
 for(int side:{-1,1}){r.line(x+side*29,y-8,x+side*29,y-45,0x6c6c60);r.line(x+side*29,y-45,x+side*16,y-61,0x6c6c60);r.line(x+side*28,y-45,x+side*15,y-61,0xb1a17d);for(int k=0;k<4;k++)r.rect(x+side*25-1,y-43+k*6,3,3,0x9f8b68);r.rect(x+side*26-4,y-14,9,5,0x4b4b46);r.pixel(x+side*16,y-61,Gold);}
 int by=y-56-int(std::sin(g.time*2)*2);diamond(r,x,by,7,0xa18963);diamond(r,x,by,4,ember);diamond(r,x,by,1,White);r.line(x-13,by,x-9,by,Gold);r.line(x+9,by,x+13,by,Gold);r.rect(x+36,y-12,16,3,0x8e8f81);r.rect(x+40,y-9,7,8,0x5d645c);r.line(x+33,y-25,x+42,y-14,0x9a8064);r.rect(x+29,y-29,10,5,0x727d7b);r.rect(x-42,y-6,10,5,0x5e5650);r.rect(x-40,y-15,6,10,0x867461);r.rect(x-41,y-16,8,2,Gold);
 for(int i=0;i<6;i++){int sy=y-38-int(std::fmod(g.time*14+i*9,44.f)),sx=x+int(std::sin(i*1.8f+g.time)*12);r.pixel(sx,sy,mix(ember,Ink,float(y-38-sy)/65));}
 if(lit){r.line(x-24,y+3,x+24,y+3,Gold);for(int i=0;i<3;i++)diamond(r,x-8+i*8,y-26,1,Teal);}if(current){r.circle(x+36,y-48,8,0x263c42);diamond(r,x+36,y-48,5,Gold);diamond(r,x+36,y-48,2,White);}
}
#include "render_scaffolds.inc"
#include "render_roots.inc"
#include "render_crossings.inc"
#include "render_town.inc"
#include "render_dais.inc"
#include "render_geology.inc"
#include "render_water.inc"
#include "render_distance.inc"
void underGlass(Renderer&,const Game&,int,uint32_t);
#include "render_tide.inc"
#include "render_neighbours.inc"
#include "render_city.inc"
#include "render_wild.inc"
#include "render_journal.inc"
#include "render_grafts.inc"
#include "render_vigil.inc"
#include "render_tram.inc"
#include "render_pack.inc"
#include "render_market.inc"
#include "render_title.inc"
#include "render_folio.inc"
#include "render_supper.inc"
#include "render_thresholds.inc"
#include "render_sitters.inc"
#include "render_inquiries.inc"
#include "render_portrait_book.inc"
#include "render_sluice.inc"
#include "render_alarm.inc"
#include "render_home.inc"
#include "render_tow.inc"
#include "render_duet.inc"
#include "render_rooftops.inc"
#include "render_palm.inc"
#include "render_arcades.inc"
#include "render_ferry.inc"
#include "render_fathoms.inc"
#include "render_storm_drain.inc"
#include "render_exposures.inc"
#include "render_bell.inc"
#include "render_crane.inc"
#include "render_west.inc"
#include "render_coda.inc"
#include "render_bell_combat.inc"
#include "render_ward_arms.inc"
#include "render_relay.inc"
#include "render_sui.inc"
#include "render_landing.inc"
#include "render_riverworks.inc"
#include "render_tower_foes.inc"
#include "render_street_foes.inc"
#include "render_cage.inc"

}
Renderer::Renderer():pixels(ScreenW*ScreenH),uiPixels(UiW*UiH),presentationWorld(ScreenW*ScreenH){}
void Renderer::beginUi(){pixels.swap(uiPixels);width=UiW;height=UiH;isUi=true;std::fill(pixels.begin(),pixels.end(),0u);}
void Renderer::endUi(){pixels.swap(uiPixels);presentationWorld=pixels;width=ScreenW;height=ScreenH;isUi=false;for(int y=0;y<height;y++){int uy=y*UiH/height;for(int x=0;x<width;x++){uint32_t src=uiPixels[uy*UiW+x*UiW/width];unsigned a=src>>24;if(!a)continue;auto&dst=pixels[y*width+x];if(a==255){dst=src&0xffffff;continue;}unsigned inv=255-a;unsigned rr=(((src>>16)&255)*a+((dst>>16)&255)*inv+127)/255,gg=(((src>>8)&255)*a+((dst>>8)&255)*inv+127)/255,bb=((src&255)*a+(dst&255)*inv+127)/255;dst=(rr<<16)|(gg<<8)|bb;}}}
void Renderer::clear(uint32_t c){std::fill(pixels.begin(),pixels.end(),isUi?(c|0xff000000u):c);}
void Renderer::pixel(int x,int y,uint32_t c){if(x>=0&&x<width&&y>=0&&y<height)pixels[y*width+x]=isUi?(c|0xff000000u):c;}
void Renderer::rect(int x,int y,int w,int h,uint32_t c){int x1=std::max(x,0),x2=std::min(x+w,width),y1=std::max(y,0),y2=std::min(y+h,height);if(x1>=x2||y1>=y2)return;if(isUi)c|=0xff000000u;for(int j=y1;j<y2;++j)std::fill(pixels.begin()+j*width+x1,pixels.begin()+j*width+x2,c);}
void Renderer::line(int x0,int y0,int x1,int y1,uint32_t c){int dx=std::abs(x1-x0),sx=x0<x1?1:-1,dy=-std::abs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;for(;;){pixel(x0,y0,c);if(x0==x1&&y0==y1)break;int e2=2*err;if(e2>=dy){err+=dy;x0+=sx;}if(e2<=dx){err+=dx;y0+=sy;}}}
void Renderer::circle(int x,int y,int r,uint32_t c){for(int j=-r;j<=r;++j){int w=int(std::sqrt(float(r*r-j*j)));rect(x-w,y+j,2*w+1,1,c);}}
void Renderer::blendAt(size_t index,uint32_t c,float a){a=std::clamp(a,0.f,1.f);auto&d=pixels[index];if(!isUi){d=mix(d,c,a);return;}float da=float(d>>24)/255.f,oa=a+da*(1-a);if(oa<=0){d=0;return;}float weight=a/oa;d=(uint32_t(std::min(255.f,oa*255.f+.5f))<<24)|mix(d,c,weight);}
void Renderer::blend(int x,int y,int w,int h,uint32_t c,float a){int x1=std::max(x,0),x2=std::min(x+w,width),y1=std::max(y,0),y2=std::min(y+h,height);for(int j=y1;j<y2;++j)for(int i=x1;i<x2;++i)blendAt(size_t(j)*width+i,c,a);}
void Renderer::glow(int x,int y,int radius,uint32_t c,float strength){if(radius<=0)return;int r2=radius*radius;for(int j=std::max(0,y-radius);j<std::min(height,y+radius);++j)for(int i=std::max(0,x-radius);i<std::min(width,x+radius);++i){int d=(i-x)*(i-x)+(j-y)*(j-y);if(d<r2){float a=(1.f-float(d)/r2);blendAt(size_t(j)*width+i,c,a*a*strength);}}}

void Renderer::text(int x,int y,const std::string&s,uint32_t c,int scale){const std::string translated=localized(s);const bool cjk=hasCjk(translated);int start=x;for(const auto&unit:utf8(translated)){if(unit.cp=='\n'){x=start;y+=(cjk?14:9)*scale;continue;}if(unit.cp<128){auto g=glyph(char(unit.cp));int baseline=cjk?2*scale:0;for(int col=0;col<5;++col)for(int row=0;row<7;++row)if(g[col]&(1<<row))rect(x+col*scale,y+row*scale+baseline,scale,scale,c);x+=6*scale;}else{auto found=std::lower_bound(CjkFont.begin(),CjkFont.end(),unit.cp,[](const CjkGlyph&g,uint32_t cp){return g.codepoint<cp;});if(found!=CjkFont.end()&&found->codepoint==unit.cp){for(int row=0;row<12;row++)for(int col=0;col<12;col++)if(found->rows[row]&(1u<<col))rect(x+col*scale,y+row*scale,scale,scale,c);}else {for(int col=1;col<11;col++){rect(x+col*scale,y+scale,scale,scale,c);rect(x+col*scale,y+10*scale,scale,scale,c);}for(int row=2;row<10;row++){rect(x+scale,y+row*scale,scale,scale,c);rect(x+10*scale,y+row*scale,scale,scale,c);}}x+=12*scale;}}}
int Renderer::textWidth(const std::string&s,int scale)const{return rawWidth(localized(s),scale);}
void Renderer::centered(int y,const std::string&s,uint32_t c,int scale){text((width-textWidth(s,scale))/2,y,s,c,scale);}
void Renderer::panel(int x,int y,int w,int h,const std::string& title){blend(x+4,y+5,w,h,0x000307,.65f);rect(x,y,w,h,0x0b1720);rect(x+1,y+1,w-2,h-2,0x172a34);rect(x+2,y+2,w-4,h-4,0x0c1822);line(x+10,y,x+w-11,y,0x5d6b66);for(int xx:{x,x+w-4})for(int yy:{y,y+h-4})rect(xx,yy,4,4,Gold);if(!title.empty()){text(x+14,y+13,title,Gold);line(x+14,y+26,x+w-15,y+26,0x293e46);}}

#include "render_passage.inc"

void Renderer::world(const Game&g){
 if(g.rooms.empty())return;
 const Room&r=g.room();const int cx=int(g.cameraX),cy=int(g.cameraY);const int bx=std::max(0,cx/Tile-1),ex=std::min(r.w,(cx+width)/Tile+2),by=std::max(0,cy/Tile-1),ey=std::min(r.h,(cy+height)/Tile+2);
 auto biomeAt=[&](int tx){
  if(g.roomId==0&&!r.districts.empty())return r.districts[std::clamp(tx/80,0,int(r.districts.size())-1)].biome;
  return r.biome;
 };
 auto palette=[&](int biome){
 uint32_t stone=g.spirit?0x34343e:0x343d3e,edge=g.spirit?0x82778c:0x828a7b,moss=g.spirit?0x706479:0x67796a;if(biome==2){stone=0x25434a;edge=0x799592;moss=0x557e73;}if(biome==3){stone=0x3f3b43;edge=0x969082;moss=0x776c76;}if(biome==4||biome==6){stone=0x374333;edge=0x84916d;moss=0x879c6b;}if(biome==5){stone=0x453b43;edge=0x9d8a81;moss=0x866b6d;}if(biome==7){stone=0x45483e;edge=0xa29c80;moss=0x787f68;}if(biome==8){stone=0x343d4a;edge=0x9b947d;moss=0x6e8185;}if(biome==9){stone=0x493b35;edge=0x9c7c60;moss=0x856a55;}if(biome==10){stone=0x2e403b;edge=0x7e998a;moss=0x6b8f69;}if(biome==11){stone=0x4d5250;edge=0xacae99;moss=0x828c79;}if(biome==12){stone=0x4b5745;edge=0xb2b69a;moss=0x96ad78;}if(g.save.endingOutcome==4){stone=mix(stone,0x69725b,.17f);edge=mix(edge,0xcec8a2,.2f);}
 return Earth(*this,g,stone,edge,moss,biome);
 };
 // Geology stays attached to the land, even while the player crosses a seam.
 const int west=biomeAt(bx),east=biomeAt(ex-1);
 Earth nearBank=palette(west),nextBank=palette(east);
 auto bed=[&](int tx,int ty)->Earth&{
    if(west==east)return nearBank;
    int fold=std::clamp(int(2*std::sin(.38f*ty))+int(hash(tx/2,ty/3)%3)-1,-3,3);
    return biomeAt(tx+fold)==west?nearBank:nextBank;
 };
 Subsoil(*this,g).draw();WestArt(*this,g).theatre();drawHearingDais(*this,g);LockArt(*this,g).draw(false);
 Crossings paths(*this,g);
 if(tow::active(g))TowArt(*this,g).shelves();else paths.draw();
 if(g.roomId==0&&cy+height>=1300)DiveArt(*this,g).lintels();
 for(int ty=by;ty<ey;++ty)for(int tx=bx;tx<ex;++tx){auto tile=r.at(tx,ty);if(tile==TileKind::Air)continue;auto& earth=bed(tx,ty);auto edge=earth.edge,stone=earth.stone;int x=tx*Tile-cx,y=ty*Tile-cy;unsigned h=hash(tx,ty);bool top=r.at(tx,ty-1)==TileKind::Air||r.at(tx,ty-1)==TileKind::Water;uint32_t c=mix(stone,0,(h%5)*.025f);if(ty>=40){uint32_t layer=ty<52?0x5d5145:ty<65?0x354b4c:0x283b4e;c=mix(c,layer,.4f);edge=mix(edge,ty<52?0xb09e7c:0x80b4b0,.22f);}
  if(tile==TileKind::Water)continue;
  if(tile==TileKind::Oil){rect(x,y+12,16,4,0x1b142b);line(x,y+12,x+15,y+12,0x6c4167);if(h%2==0)line(x+3,y+13,x+8,y+13,0x9c618c);continue;}
  if(tile==TileKind::Thorns){for(int i=0;i<4;i++){int a=x+i*4;line(a,y+15,a+2,y+3,0x6e444e);line(a+2,y+3,a+4,y+15,0xae7980);pixel(a+2,y+2,0xd6a291);}rect(x,y+14,16,2,0x46303e);continue;}
  if(tile==TileKind::Platform){
   if(roots::natural(r,tx,ty)||!paths.framed(tx,ty))continue;
   bool hoist=false;
   if(city::isActive(g))for(const auto& a:g.route.sites.back().walks)
       if(ty==a.row&&tx>=a.col&&tx<a.col+a.width)hoist=true;
   if(city::isActive(g))for(const auto& u:g.route.sites)if(u.chamber&&ty*16<u.deep&&
      ((ty*16>=u.upperWest&&std::abs(tx*16+8-u.west)<=64)||(ty*16>=u.upperEast&&std::abs(tx*16+8-u.east)<=64))){hoist=true;break;}
   if(hoist)continue;
   // Travelling boards and real floors share a warm rim and two brass pins.
   uint32_t rail=ty>=32?0x9a754e:0x8b6c57;
   rect(x,y,16,3,rail);line(x,y,x+14,y,mix(rail,0xffedac,.52f));pixel(x+2,y+1,0x3b292a);
   line(x,y+3,x+15,y+3,0x282134);if(h%3==0)line(x+4,y+2,x+8,y+2,0x634235);
   continue;
  }
  if(tile==TileKind::WardenGate||tile==TileKind::ChoirGate||tile==TileKind::CrownGate){
   if(g.roomId==0||!g.tileSolid(tile,g.spirit))continue;
   uint32_t seal=tile==TileKind::WardenGate?0xd8a172:tile==TileKind::ChoirGate?0xa0b7df:0xd1a2b3;
   rect(x,y,16,16,0x22252d);rect(x+2,y,3,16,0x655b56);rect(x+11,y,3,16,0x655b56);
   line(x,y+7,x+15,y+7,seal);line(x+7,y,x+7,y+15,mix(seal,Ink,.42f));
   if(ty%3==1){diamond(*this,x+8,y+7,5,mix(seal,Ink,.5f));diamond(*this,x+8,y+7,2,seal);glow(x+8,y+7,23,seal,.11f);}continue;
  }
  if(tile==TileKind::Material||tile==TileKind::Spirit)continue;
  if(tile==TileKind::Stone){earth.rock(tx,ty);continue;}
  rect(x,y,16,16,c);
  if(top)line(x,y,x+15,y,edge);
  for(int row=0;row<2;++row){
    int shift=((tx+ty+row*2)%3)*4+3;
    line(x+shift,y+8*row,x+shift,y+8*row+6,mix(c,Ink,.27f));
    line(x,y+7+8*row,x+15,y+7+8*row,mix(c,Ink,.32f));
  }
  if(tile==TileKind::Breakable){line(x+2,y+2,x+8,y+7,0xa28e79);line(x+8,y+7,x+5,y+14,0x9a836d);line(x+8,y+7,x+14,y+10,0x9a836d);pixel(x+9,y+4,Gold);}
 }
 if(g.roomId==0)Town(*this,g).sluiceFace();
 BasinArt(*this,g).draw(bx,ex,by,ey);
 for(int tx=bx;tx<ex;++tx)for(int ty=by;ty<ey;++ty)bed(tx,ty).lode(tx,ty);
 for(int tx=bx;tx<ex;++tx)for(int ty=std::max(0,by-4);ty<std::min(r.h,ey+3);++ty)bed(tx,ty).decorate(tx,ty);
 TideArt tideArt(*this,g);if(!g.dive.riding())tideArt.links();WestArt(*this,g).rooms();LockArt(*this,g).draw(true);CageArt(*this,g).shelter();HomePort{*this,g}.coast(cx,cy);workshops(*this,g,true);StormDrain{{*this}}.draw(g);
 for(const Object&o:r.objects){int x=int(o.x)-cx,y=int(o.y)-cy;if(x<-60||x>width+60||y<-80||y>height+80)continue;bool collected=o.id>=0&&o.id<int(g.save.collected.size())&&g.save.collected[o.id];float bob=std::sin(g.time*2+o.id)*2;int yy=y-int(bob);
  if(o.kind==ObjectKind::Ferry){PilotDock{{*this,x,y}}.post(g,o.id);continue;}
  if(o.kind==ObjectKind::Bedside){
   InnCot here(*this,g,x,y);
   if(o.id)here.linePost(o.id);else here.atInn();
   continue;
  }
  if(o.kind==ObjectKind::WindPost){
   Upwind art(*this,g,o.id);
   if(o.targetRoom)art.mailbox(x,y,loft::received(g,o.id));
   else art.spool(x,y,g.kite.unfolded&&loft::district(g.player.x)==o.id);
   continue;
  }
  if(o.kind==ObjectKind::Towpath){TowArt(*this,g,o.id).artifact(o,x,y);continue;}
  if(o.kind==ObjectKind::Marshal){
      if(!city::invisible(g,o)){
          SluiceFigure(*this,x,y,1,g.player.x>o.x?1:-1,g.time).draw(true,false);
          diamond(*this,x,y-53,5,Ink);diamond(*this,x,y-53,3,bell::deposed(g)?Teal:Gold);
      }
      continue;
  }
  if(o.kind==ObjectKind::Slipway)continue;
  if(o.kind==ObjectKind::Sluice){WestArt(*this,g).fixture(o,x,y);continue;}
  if(o.kind==ObjectKind::Receiver){CageArt(*this,g).fixture(x,y,o.id);continue;}
  if(o.kind==ObjectKind::Relay){LockArt(*this,g).plaque(x,y,o.id);continue;}
  if(o.kind==ObjectKind::Instrument){BenchArt(*this,g).prop(o,x,y);continue;}
  if(o.kind==ObjectKind::Vigil){
    if(o.targetRoom==int(wake::Sign::Entrance))Threshold(*this,g,x,y,wake::path(o.id).color).entrance(o.id,g.save.funerals.fallen[o.id]&wake::rulerBit);
    else VigilArt(*this,g).relic(o,x,y);
    continue;
  }
  if(o.kind==ObjectKind::Tram){TramArt(*this,g).station(x,y,o.id);continue;}
  if(o.kind>=ObjectKind::BellShell){tideArt.relic(o,x,y);continue;}
  if(o.kind>=ObjectKind::CityDoor){cityRelic(*this,g,o,x,y);continue;}
  if(o.kind==ObjectKind::Door){Threshold(*this,g,x,y,o.requirement==12?Teal:Gold).branch(o);}
  else if(o.kind==ObjectKind::Forge){forgeSprite(*this,g,o,x,y);}
  else if(o.kind==ObjectKind::Memory){if(collected)continue;glow(x,yy-16,34,Teal,.19f);for(int side:{-1,1}){line(x+side*3,yy-17,x+side*8,yy-13,0x77a89c);line(x+side*8,yy-13,x+side*4,yy-7,0x77a89c);line(x+side*4,yy-7,x+side*10,yy-2,0x466a67);}diamond(*this,x,yy-20,5,0x335e6d);diamond(*this,x,yy-21,3,0xbceee3);pixel(x,yy-23,White);for(int i=0;i<3;i++){float a=g.time+i*2.09f;pixel(x+int(std::cos(a)*12),yy-14+int(std::sin(a)*7),Teal);}rect(x-5,y-1,10,2,0x334849);}
  else if(o.kind==ObjectKind::Reliquary){rect(x-14,y-3,29,4,0x364047);rect(x-12,y-16,25,14,0x302d36);rect(x-10,y-15,21,12,0x6a4d43);for(int j=-8;j<10;j+=5){line(x+j,y-14,x+j,y-4,0x916f53);pixel(x+j,y-13,0xc1a577);}rect(x-13,y-18,27,4,collected?0x586363:0x9b7a52);rect(x-10,y-22,21,4,collected?0x34464b:0x645448);line(x-7,y-22,x+7,y-22,Gold);for(int side:{-1,1}){rect(x+side*8-1,y-18,3,15,0x9f9274);pixel(x+side*8,y-5,White);}diamond(*this,x,y-11,4,collected?Muted:Gold);diamond(*this,x,y-11,2,0x233944);if(!collected){glow(x,y-10,31,Gold,.13f);line(x-9,y-17,x+9,y-17,0xe2ce8a);pixel(x+6,yy-26,Gold);}else rect(x-9,y-20,19,3,0x101e27);}
  else if(o.kind==ObjectKind::BodyShrine||o.kind==ObjectKind::SoulShrine){uint32_t c=o.kind==ObjectKind::BodyShrine?Violet:Teal;rect(x-13,y-3,26,3,0x59636c);rect(x-7,y-8,14,5,0x34414c);if(!collected){glow(x,yy-22,32,c,.23f);diamond(*this,x,yy-22,7,mix(c,Ink,.5f));diamond(*this,x,yy-23,4,c);for(int a=0;a<4;a++){float angle=g.time+a*1.5708f;pixel(x+int(std::cos(angle)*12),yy-22+int(std::sin(angle)*12),c);}}else diamond(*this,x,y-13,3,0x58626d);}
  else if(o.kind==ObjectKind::Seal){rect(x-12,y-36,24,36,0x282536);line(x-12,y-36,x+12,y-36,Gold);for(int i=0;i<3;i++)diamond(*this,x+(i-1)*7,y-23,2,g.save.bosses[i]?Gold:0x64546b);rect(x-3,y-15,6,9,Violet);}
  else if(o.kind==ObjectKind::Sign){rect(x-1,y-14,2,14,0x6c6263);rect(x-9,y-24,18,11,0x293c45);rect(x-8,y-23,16,1,0x79897c);line(x-5,y-20,x+5,y-20,0x82978e);line(x-5,y-17,x+2,y-17,0x82978e);}
  else if(o.kind==ObjectKind::Npc&&veil::absent(g,o.id)){
      LocalPortrait(*this,g,x,y,o.id,1).draw();
      if(!(g.save.funerals.heard&(1<<o.id))){diamond(*this,x,yy-53,4,Ink);diamond(*this,x,yy-53,3,g.spirit?Teal:Gold);diamond(*this,x,yy-53,1,White);}
  }
  else if(o.kind==ObjectKind::Npc){glow(x,y-20,27,0xc4a87f,.065f);LocalPortrait(*this,g,x,y,o.id,1).draw();rect(x-5,yy-54,11,8,0x243842);line(x-4,yy-54,x+4,yy-54,0xa5b7aa);for(int i=-1;i<=1;i++)pixel(x+i*3,yy-51,Gold);pixel(x-2,yy-45,0x7a938f);}
  else if(o.kind==ObjectKind::OldMarket||o.kind==ObjectKind::Merchant){
      if(!city::invisible(g,o))MarketArt(*this,g).stall(x,y);
  }
  else if(o.kind==ObjectKind::Resonator){bool correctRealm=o.id==0?!g.spirit:g.spirit;bool lit=o.id>=0&&o.id<2&&g.save.storyFlags[13+o.id];uint32_t core=o.id==0?0xedbc73:0x83d8dc;uint32_t metal=correctRealm?0x9b8967:0x5e6461;rect(x-16,y-4,33,4,0x566263);rect(x-10,y-9,21,5,0x3f4e55);rect(x-3,y-24,7,17,metal);for(int ring:{13,18})for(int k=0;k<70;k++){float a=k*6.283185f/70;pixel(x+int(std::cos(a)*ring),y-29+int(std::sin(a)*ring),metal);}for(int k=0;k<6;k++){float a=k*1.0472f+g.time*(lit?.4f:.12f);diamond(*this,x+int(std::cos(a)*18),y-29+int(std::sin(a)*18),1,lit?core:metal);}line(x-20,y-23,x+20,y-35,metal);line(x-14,y-44,x+14,y-14,metal);glow(x,y-29,lit?38:24,core,lit?.22f:correctRealm?.09f:.025f);diamond(*this,x,y-29,7,correctRealm||lit?mix(core,0x1b313a,.3f):0x374851);diamond(*this,x,y-29,3,lit?White:correctRealm?core:0x596e72);if(lit){rect(x-7,y-8,3,2,core);rect(x+5,y-8,3,2,core);}}
 }
}

#include "render_smith.inc"

void Renderer::enemySprite(int x,int y,const Enemy&e,float t,bool shade){
 if(e.dead)return;
 if(e.breed>=0){wildSprite(*this,x,y,e,t);return;}
 if(e.kind==west::guardian){CraneArt{*this,x,y,e,t}.draw();return;}
 if(e.kind>=wake::firstBoss){Executor(*this,x,y,e,t).draw();return;}
 if(e.kind>=13){custodian(*this,x,y,e,t);return;}
 if(e.kind>=10)TowerFoe(*this,x,y,e,t,shade).draw();
 else StreetFoe(*this,x,y,e,t,shade).draw();
}

void Renderer::actors(const Game&g){
 int warningCx=int(g.cameraX),warningCy=int(g.cameraY);
 for(const Enemy& e:g.enemies)if(e.kind>=10&&!e.dead){
    int a=int(e.x)-warningCx,h=int(e.y)-warningCy;
    if(a>-90&&a<width+90&&h>-50&&h<height+80)glow(a,h-31,71,0x040610,.68f);
 }
 for(const Enemy& foe:g.enemies)if(foe.rite.active)pressure(*this,g,foe);
 for(const Enemy& e:g.enemies)if(!e.dead&&city::arms::running(e))RelicArt{*this,g,e}.draw();
 for(const Enemy&e:g.enemies)if(!e.dead&&e.telegraph>0&&!city::arms::running(e)){int ex=int(e.x)-warningCx,ey=int(e.y)-warningCy,ax=int(e.aimX)-warningCx,ay=int(e.aimY)-warningCy;if(ex<-160||ex>width+160||ey<-120||ey>height+120)continue;uint32_t warning=e.kind>=10?0xe7b17b:0xd5c08e;float pulse=.12f+.06f*std::sin(g.time*17);glow(ex,ey-30,37,warning,pulse);diamond(*this,ex,ey-(e.kind>=10?76:(e.breed<0?52:43)),5,warning);diamond(*this,ex,ey-(e.kind>=10?76:(e.breed<0?52:43)),2,Ink);
  if(e.breed>=0){beastWarning(*this,e,ex,ey,ax,ay,g.spirit);continue;}
  if(e.kind>=10){
   auto groundMark=[&](int center,int ground,int reach){for(int k=-reach/2;k<=reach/2;k+=7)line(center+k,ground-2,center+k+3,ground-2,warning);line(center-reach/2,ground-5,center-reach/2,ground+1,warning);line(center+reach/2,ground-5,center+reach/2,ground+1,warning);};
   auto ray=[&](float a,int reach){for(int k=19;k<reach;k+=8)pixel(ex+int(std::cos(a)*k),ey-28+int(std::sin(a)*k),warning);};
   float angle=std::atan2(float(ay-ey-10),float(ax-ex));int pattern=e.attackPattern;
   if(bell::isCopy(e)||(e.kind>=10&&e.kind<=12&&pattern>=4))Forewarning{*this,g,e,ex,ey}.preview();
   else if(e.kind==west::guardian)CraneArt{*this,ex,ey,e,g.time}.warn(g);
   else if(e.kind>=wake::firstBoss){Executor(*this,ex,ey,e,g.time).warning(g,warning);}
   else if(e.kind>=13){
    if(pattern==0||pattern==9||pattern==13||pattern==16){int size=pattern==0?90:210;groundMark(ex+e.facing*size/2,ey,size);}
    else if(pattern==11||pattern==5||pattern==17){
        for(int i=-2;i<=2;i++){
            int x=pattern==17?ex+(i+2)*42*e.facing:ax+i*(pattern==11?69:49);
            for(int v=ay-113;v<=ay-12;v+=8)line(x,v,x,v+3,warning);
            diamond(*this,x,ay-12,3,warning);
        }
    }else if(pattern==4||pattern==15){
        for(int i=0;i<12;i++)ray(i*.5236f,111);
    }else if(pattern==14){
        groundMark(ax,ay-12,436);groundMark(ax,ay-61,436);
    }else if(pattern==2||pattern==8||pattern==1){
        groundMark(pattern==8?ax:ex,ey,188);
    }else{ray(angle,234);if(pattern==3||pattern==7){ray(angle+.31f,188);ray(angle-.31f,188);}}
   }else if((e.kind==10||e.kind==12)&&pattern==0){groundMark(ex+e.facing*78,ey,156);line(ex+e.facing*153,ey-3,ex+e.facing*143,ey-8,warning);}
   else if(e.kind==10&&pattern==1){groundMark(ax,ay,84);line(ax-5,ay-15,ax+5,ay-15,warning);line(ax,ay-20,ax,ay-10,warning);}
   else if((e.kind==11&&pattern==2)||(e.kind==12&&pattern==1)){int spacing=e.kind==11?44:48;for(int i=-2;i<=2;i++){int xx=ax+i*spacing;for(int yy=ay-95;yy<ay-12;yy+=10)line(xx,yy,xx,yy+3,warning);line(xx-3,ay-15,xx,ay-10,warning);line(xx+3,ay-15,xx,ay-10,warning);}groundMark(ax,ay,spacing*4+12);}
   else if(e.kind==10&&pattern==2){groundMark(ex,ey,290);for(int side:{-1,1})line(ex+side*124,ey-5,ex+side*134,ey-2,warning);}
   else if(e.kind==10&&pattern==3){for(int i=0;i<3;i++)ray(-1.4f+i*.25f+(e.facing<0?-1.1f:0.f),76);}
   else if(e.kind==11&&pattern==0){for(int i=-2;i<=2;i++)ray(angle+i*.23f,105);}
   else if(e.kind==11&&pattern==1){ray(-1.57f-e.facing*.5f,73);}
   else if((e.kind==11&&pattern==3)||(e.kind==12&&pattern==2)){int count=e.kind==11?12:10;for(int i=0;i<count;i++){float a=e.kind==11?i*6.283185f/12:angle+.32f+i*.6283185f;if(e.kind==11&&std::abs(std::atan2(std::sin(a-angle),std::cos(a-angle)))<.65f)continue;ray(a,60);}}
   else{for(int side:{-1,1}){diamond(*this,ex+side*60,ey-75,8,warning);diamond(*this,ex+side*60,ey-75,6,Ink);}}
  }
  else streetTell(*this,g,e,ex,ey,ax,ay);
 }
 int cx=int(g.cameraX),cy=int(g.cameraY);for(const Enemy&e:g.enemies){if(e.dead)continue;int x=int(e.x)-cx,y=int(e.y)-cy;if(x<-80||x>width+80||y<-80||y>height+80)continue;rect(x-(e.kind>=10?20:8),y-1,e.kind>=10?40:16,3,0x14222a);if(e.breed>=0)wildSprite(*this,x,y,e,g.time,1,g.spirit);else enemySprite(x,y,e,g.time,g.spirit);
 if(e.kind==west::guardian)CraneArt{*this,x,y,e,g.time}.weight(g);
 if(e.kind==10)Forewarning{*this,g,e,x,y}.weight();
 if(e.tethered)twinKnot(*this,g,e,x,y);
 if(e.bound>0){
    for(int d:{-1,1})for(int j=0;j<19;j++)pixel(x+d*int(10*std::sin(.26f*j)),y-2-j,Teal);
    diamond(*this,x,y-20,2,Gold);
 }
 if(e.kind<10&&(city::marked(g,e.id)||(wake::active(g)&&(e.id==wake::firstFoe+9||e.id==wake::firstFoe+10)))){diamond(*this,x,y-46,5,0x451c2a);diamond(*this,x,y-46,4,0xff6b63);diamond(*this,x,y-46,2,Ink);}if(e.kind<10&&e.hp<e.maxHp)meter(*this,x-12,y-(e.breed<0?44:(e.kind==3?40:31)),24,4,e.hp/e.maxHp,0xb7838b);if(e.statusTime>0){uint32_t c=e.status==1?0xe49c65:e.status==2?0xb39ae4:0x91d9e2;for(int i=0;i<3;i++){int px=x+int(std::sin(g.time*6+i*2)*10),py=y-8-i*7;pixel(px,py,c);pixel(px,py-1,c);}}}
 if(g.route.seenPet&&g.save.city.familiar>=0){
  int fx=int(g.route.followerX)-cx,fy=int(g.route.followerY)-cy;
  glow(fx,fy-7,24,0x94d9ff,.15f);
  if(g.spirit)bondMark(*this,fx,fy+5,g.save.city.familiar,g.reducedMotion?0:g.time,1,g.player.facing);
  else familiarSprite(*this,fx,fy+5,g.save.city.familiar,g.time,1,g.player.facing);
 }
 if(g.roomId==0&&cy+height>=1300)DiveArt(*this,g).lead();
 const Player&p=g.player;int px=int(p.x)-cx,py=int(p.y)-cy;
 PilotDock{{*this,px,py}}.escort(g);glow(px,py-14,38,g.spirit?0xa38bd9:0x93c6ba,.1f);if(p.dashTime>0){for(int i=3;i>=1;i--){int xx=px-p.facing*i*9;blend(xx-5,py-22,11,22,g.spirit?Violet:Teal,.16f*(4-i));}}rect(px-7,py,14,2,0x102029);if(p.invuln>0)glow(px,py-13,26,Teal,.12f+.06f*std::sin(g.time*10));{playerSprite(px,py,p.body,p.facing,g.time,std::abs(p.vx)>10&&p.grounded,g.spirit,&g);}
 if(g.dive.riding()){DiveArt(*this,g).hull(px,py,true);}
 for(const Projectile&shot:g.projectiles){int x=int(shot.x)-cx,y=int(shot.y)-cy;uint32_t c=shot.element<0?0xd8d3b4:shot.element==0?0xf7ad70:shot.element==1?0xb9affb:shot.element==2?0x98dfea:shot.element==3?0xa3c67b:shot.element==4?0xddd2b2:0xb98acb;if(shot.hostile)c=mix(c,0xe78491,.4f);
 if(shot.plane){bolt(*this,shot,x,y,g.spirit);continue;}
 if(shot.special==5){circle(x,y,5,Ink);circle(x,y,4,0xb27a3b);circle(x,y,3,Gold);rect(x-1,y-2,2,5,0x825531);continue;}
 if(shot.special==6){diamond(*this,x,y,5,0x65553a);diamond(*this,x,y,3,0xbff366);line(x,y-9,x-3,y-14,Teal);line(x,y-9,x+3,y-14,Teal);continue;}
 glow(x,y,shot.element==5?22:13,c,.25f);int r=std::max(2,int(shot.radius));int tail=shot.vx<0?1:-1;if(shot.element<0){line(x+tail*12,y,x-tail*3,y,c);line(x-tail*3,y,x+tail*2,y-3,c);line(x-tail*3,y,x+tail*2,y+3,c);}else if(shot.element==5){circle(x,y,r,c);circle(x,y,std::max(1,r-2),0x171c2d);pixel(x-r+1,y-2,White);}else if(shot.element==4){rect(x-4,y-4,9,7,c);rect(x-2,y-2,2,2,Ink);pixel(x+2,y-2,Ink);line(x-2,y+4,x+2,y+4,c);}else{diamond(*this,x,y,r,c);diamond(*this,x,y,std::max(1,r-2),0xfff1d6);}for(int i=1;i<4;i++)line(x+tail*i*4,y-1,x+tail*i*4,y+1,mix(c,0x233745,i*.2f));}
 for(const Particle&flake:g.particles){float a=flake.maxLife>0?flake.life/flake.maxLife:1;int x=int(flake.x)-cx,y=int(flake.y)-cy;if(a>.2f)rect(x,y,flake.size,flake.size,flake.color);else pixel(x,y,mix(flake.color,Ink,.5f));}
 for(const FloatText&t:g.floatTexts){int x=int(t.x)-cx-textWidth(t.text)/2,y=int(t.y)-cy;text(x+1,y+1,t.text,Ink);text(x,y,t.text,t.color);}
}

void Renderer::hud(const Game&g){
 if(g.route.panel==city::Panel::None&&!g.kit.open){JournalArt(*this,g).hud();PackArt(*this,g).hud();LedgerArt(*this,g).skill();if(tow::active(g))TowArt(*this,g).gauge();}
}
void Renderer::questOverlay(const Game&g){
 panel(34,27,572,305,"QUESTS");closeButton(*this,580,35);const auto quests=questEntries(g);
 if(quests.empty()){centered(145,"NO QUEST TRACKED",Muted);return;}
 int selected=std::clamp(g.selected,0,int(quests.size())-1),first=selected/6*6;
 text(466,42,std::to_string(selected+1)+" / "+std::to_string(quests.size()),Muted);line(254,76,254,316,0x354b4c);
 for(int i=0;i<6&&first+i<int(quests.size());i++){
  const QuestView&q=quests[first+i];int y=82+i*34;bool active=first+i==selected;
  rect(48,y,194,30,active?0x30413e:0x162a31);if(active)line(48,y,48,y+29,Gold);
  bool tracked=g.save.trackedQuest==q.id;diamond(*this,57,y+9,tracked?3:2,tracked?Teal:questStateColor(q.state));
  text(66,y+3,clipped(*this,q.title,166),active?Gold:0xbbc5b8);text(66,y+18,questStateName(q.state),questStateColor(q.state));
 }
 rect(48,294,90,22,0x24383e);rect(152,294,90,22,0x24383e);text(57,300,"< PREVIOUS",first?Gold:Muted);text(163,300,"NEXT >",first+6<int(quests.size())?Gold:Muted);
 const QuestView&q=quests[selected];text(271,78,q.main?"MAIN JOURNEY":"SIDE STORIES",Teal);text(575-textWidth(questStateName(q.state)),78,questStateName(q.state),questStateColor(q.state));wrapLines(*this,271,97,304,q.title,Gold,2);line(271,132,575,132,0x42524b);
 text(271,140,"OBJECTIVE",Muted);bool cjkObjective=hasCjk(localized(q.objective));wrapLines(*this,271,158,304,q.objective,White,cjkObjective?4:5,cjkObjective?14:10);
 int targetRoom=q.targetRoom;float targetX=q.targetX,targetY=q.targetY;if(targetRoom>=0)g.resolveLocation(targetRoom,targetX,targetY);
 std::string destination="UNEXPLORED";if(targetRoom>=0&&targetRoom<int(g.rooms.size())){const Room&target=g.rooms[targetRoom];destination=target.name;for(const auto&d:target.districts)if(targetX>=d.x&&targetX<d.x+d.width){destination=d.name;break;}}
 if(q.realm)destination=localized(destination)+city::tr(g,q.realm==2?" · 灵界":" · 物质",q.realm==2?" / Spirit":" / Matter");
 text(271,216,"DESTINATION",Muted);text(575-textWidth(clipped(*this,destination,190)),216,clipped(*this,destination,190),Teal);
 text(271,237,"REWARD",Muted);wrapLines(*this,271,253,304,q.reward,0xd3c5a5,2);
 bool tracked=g.save.trackedQuest==q.id;rect(271,282,304,28,tracked?0x28453f:0x3a4237);std::string action=tracked?"CURRENTLY TRACKED":"TRACK THIS QUEST";text(423-textWidth(action)/2,290,action,tracked?Teal:Gold);
 centered(343,"CLICK / ARROWS TO CHOOSE  ENTER TO TRACK",Muted);
}

void Renderer::mapOverlay(const Game&g){
 if(g.mapPortrait){PortraitBook(*this,g).draw();return;}
 if(g.roomId==0&&g.zoom==-2&&loft::enabled(g.room())){
    JournalArt(*this,g).windChart();return;
 }
 if(tow::active(g)&&g.zoom<0){TowArt(*this,g).map();return;}
 if(g.roomId==west::room&&g.zoom<0){
    panel(40,43,560,276,"THE WEST INFIRMARY");closeButton(*this,574,51);
    JournalArt art(*this,g);art.previewSwitch(395,50);
    art.uiButton(205,50,160,21,city::tr(g,"TAB   查看大地图","TAB   MAIN ROAD"),false);
    art.terrainStrip(g.room(),0,g.room().w,55,98,530,141,2,true,true);
    auto q=west::quest(g);
    auto label=[&](int col,int y,const std::string& title){
        int x=55+col*530/g.room().w;
        art.centre(x,y,title,g.atlasSpirit?Teal:Gold);
    };
    label(18,78,city::tr(g,"疗所","WARD"));label(54,78,city::tr(g,"绞盘","WINCH"));
    label(117,78,city::tr(g,"值夜炉","STOVE"));label(151,78,city::tr(g,"吊机","CRANE"));
    label(189,78,city::tr(g,"东岸","PIER"));
    label(80,220,city::tr(g,"检修廊","UNDERCROFT"));
    if(q.realm==0||g.atlasSpirit==(q.realm==2)){
        int x=55+int(q.targetX*530/(g.room().w*Tile)),y=98+int(q.targetY*141/(g.room().h*Tile))-18;
        for(int d:{-1,1})line(x,y,x+5*d,y-6,Gold);
        rect(x-1,y-9,3,8,Gold);
    }
    art.txt(56,245,q.title,Gold);
    wrapLines(*this,56,263,522,q.objective,White,2,14);
    art.centre(320,298,city::tr(g,"青白为你所在的位置    离开疗所后仍可返回","White marks your position. You can return through the archive."),Muted);
    return;
 }
 panel(40,43,560,276,"THE LONG ROAD");closeButton(*this,574,51);JournalArt art(*this,g);art.previewSwitch(395,50);
 if(g.roomId==0&&loft::enabled(g.room()))art.uiButton(535,50,36,21,"W",false);
 art.uiButton(469,325,130,26,city::tr(g,"J   留影册","J   Portraits"),false);
 bool cards=g.zoom>=0&&g.showMeetings;
 art.uiButton(200,50,116,21,cards?city::tr(g,"F   地区概况","F   Region"):city::tr(g,"F   人物与遗物","F   Encounters"),cards);
 art.uiButton(319,50,73,21,g.zoom<0?city::tr(g,"Tab 放大","Tab Zoom"):city::tr(g,"Tab 总览","Tab All"),false);
 if(g.rooms.empty())return;
 const Room&mainland=g.rooms[0];constexpr int mapX=59,mapY=124,mapW=522,mapH=88;
 auto visited=[&](int id){return id>=0&&id<int(g.save.visited.size())&&g.save.visited[id];};
 const uint32_t colors[]={0x68796e,0x817263,0x4f8587,0x827881,0x71835c,0x8c747d,0x6d936b,0x8a8d70,0x6c829b,0x9a7b59,0x588975,0x969c8c,0x9ca98b};
 struct MapBox {int room,x,y,w,h;};std::vector<MapBox> boxes{{0,mapX,mapY,mapW,mapH}};
 auto drawTerrain=[&](const Room&r,const MapBox&b){
  rect(b.x,b.y,b.w,b.h,0x0c2029);
  for(int tx=0;tx<r.w;tx++){
   int biome=r.biome;bool seen=visited(r.id);for(const auto&d:r.districts)if(tx*Tile>=d.x&&tx*Tile<d.x+d.width){biome=d.biome;seen=visited(d.sourceRoom);break;}if(!seen)continue;
   int xx=b.x+tx*b.w/r.w,tw=std::max(1,(tx+1)*b.w/r.w-tx*b.w/r.w);
   for(int ty=0;ty<r.h;ty++){auto tile=r.at(tx,ty);if(tile==TileKind::Air||tile==TileKind::Oil||(tile==TileKind::Material&&g.atlasSpirit)||
       (tile==TileKind::Spirit&&!g.atlasSpirit))continue;
    uint32_t c=colors[std::clamp(biome,0,12)];
    if(tile==TileKind::Water)c=0x3a7580;else if(tile==TileKind::Material)c=0xd6a263;else if(tile==TileKind::Spirit)c=0x5caebf;else if(tile==TileKind::Thorns)c=0x936d73;
    else if(tile==TileKind::WardenGate||tile==TileKind::ChoirGate||tile==TileKind::CrownGate){if(!g.tileSolid(tile,g.spirit))continue;c=0xc0918b;}
    else c=mix(c,0x132b31,float(ty)/r.h*.35f);
    int yy=b.y+ty*b.h/r.h,th=std::max(1,(ty+1)*b.h/r.h-ty*b.h/r.h);rect(xx,yy,tw,th,c);
   }
  }
  line(b.x,b.y+b.h,b.x+b.w-1,b.y+b.h,0x365252);
 };
 if(g.zoom<0){
    for(int k=0;k<int(mainland.districts.size());k++){
        auto& d=mainland.districts[k];
        const int a=mapX+k*mapW/7,b=mapX+(k+1)*mapW/7;
        bool seen=visited(d.sourceRoom);
        art.terrainStrip(mainland,k*80,k*80+80,a,mapY,b-a,mapH,d.biome,seen,false);
        if(seen)continue;
        for(int v=0;v<mapH;v++){
            int u=mapY+v;
            for(int x=a;x<b;x++){
                int z=int(7*std::sin(x*.063f)+4*std::cos(x*.14f));
                int i=(v+z+83)%33;
                int q=(i<3&&hash(x,v)%6==0)?47:0;
                pixel(x,u,mix(0x0c1522,0x2c3d51,.22f+(19+z+q+i)*.009f));
            }
        }
        int x=(a+b)/2,y=mapY+39;
        diamond(*this,x,y,10,0x364655);diamond(*this,x,y,8,0x0e1c2a);
        text(x-2,y-3,"?",0x67707c);
    }
 }
 for(const auto&d:mainland.districts){int left=mapX+int(float(d.x)*mapW/(mainland.w*Tile)),right=mapX+int(float(d.x+d.width)*mapW/(mainland.w*Tile)),center=(left+right)/2;bool seen=visited(d.sourceRoom),current=g.zoom>=0?g.zoom==d.x/1280:g.roomId==0&&g.regionId()==d.sourceRoom;if(g.zoom<0)line(left,mapY-5,right-2,mapY-5,current?Gold:0x324a50);std::string name=seen?localized(d.name):"???";if(language==Language::English&&name.rfind("THE ",0)==0)name=name.substr(4);auto lines=wrapped(*this,std::max(38,right-left-3),name);int yy=80;for(size_t i=0;i<lines.size()&&i<3;i++){text(center-textWidth(lines[i])/2,yy,lines[i],current?Gold:seen?Muted:0x465e68);yy+=hasCjk(lines[i])?14:10;}}
 if(g.zoom>=0&&g.zoom<int(mainland.districts.size())){
    art.survey(mainland,g.zoom);return;
 }
 std::vector<const Object*> entrances;for(const auto&o:mainland.objects)if(o.kind==ObjectKind::Door&&o.targetRoom>0&&o.targetRoom<int(g.rooms.size())&&g.rooms[o.targetRoom].playable){bool duplicate=false;for(auto existing:entrances)if(existing->targetRoom==o.targetRoom)duplicate=true;if(!duplicate)entrances.push_back(&o);}
 std::sort(entrances.begin(),entrances.end(),[](const Object*a,const Object*b){return a->x<b->x;});
 for(size_t i=0;i<entrances.size()&&i<4;i++){
  const Object&entry=*entrances[i];const Room&side=g.rooms[entry.targetRoom];int xx=59+int(i)*133;MapBox box{side.id,xx,240,123,24};boxes.push_back(box);bool seen=visited(side.id);
  if(seen){int from=mapX+int(entry.x*mapW/(mainland.w*Tile)),to=xx+61;line(from,mapY+mapH+2,from,228,0x47656b);line(from,228,to,228,0x47656b);line(to,228,to,239,0x47656b);
   for(const auto&exit:side.objects)if(exit.kind==ObjectKind::Door&&exit.requirement==12){int room=exit.targetRoom;float x=exit.targetX,y=exit.targetY;g.resolveLocation(room,x,y);if(room!=0)continue;int dest=mapX+int(x*mapW/(mainland.w*Tile));for(int k=std::min(to+4,dest);k<std::max(to+4,dest);k+=4)line(k,235,k+1,235,0x849267);for(int yy=216;yy<236;yy+=4)line(dest,yy,dest,yy+1,0x849267);line(dest-2,219,dest,216,0xb6bf8c);line(dest+2,219,dest,216,0xb6bf8c);}
  }
  if(seen)drawTerrain(side,box);
  else{
    for(int v=0;v<box.w;v++){
        int y=box.y+11+int(std::sin(v*.091f)*5);
        pixel(box.x+v,y,0x28414e);
        if(v%6==0)pixel(box.x+v,y+3,0x21404c);
    }
    diamond(*this,xx+61,252,4,0x304451);diamond(*this,xx+61,252,2,Ink);
  }
  if(g.roomId==side.id)line(xx,238,xx+122,238,Gold);
  std::string name=seen?localized(side.name):"???";if(language==Language::English&&name.rfind("THE ",0)==0)name=name.substr(4);int yy=272;for(const auto&label:wrapped(*this,123,name)){if(yy>287)break;text(xx+61-textWidth(label)/2,yy,label,g.roomId==side.id?Gold:seen?Muted:0x465e68);yy+=hasCjk(label)?14:10;}
 }
 auto marker=[&](int room,float x,float y,int kind){if(room<0)return;g.resolveLocation(room,x,y);for(const auto&b:boxes)if(b.room==room){const Room&r=g.rooms[room];int xx=b.x+int(x*b.w/(r.w*Tile)),yy=b.y+int(y*b.h/(r.h*Tile))-2;if(kind==0){glow(xx,yy,10,Teal,.3f);diamond(*this,xx,yy,3,Teal);pixel(xx,yy,White);}else if(kind==1){rect(xx-3,yy-4,7,7,Ink);rect(xx-2,yy-3,5,5,Gold);pixel(xx,yy-5,Gold);}else if(kind==2){diamond(*this,xx,yy-4,5,Violet);diamond(*this,xx,yy-4,3,Ink);pixel(xx,yy-4,Violet);}else{rect(xx-4,yy-5,9,9,Gold);rect(xx-3,yy-4,7,7,Ink);diamond(*this,xx,yy-1,2,Gold);}break;}};
 for(const auto&b:boxes)for(const auto&o:g.rooms[b.room].objects)if(o.kind==ObjectKind::Forge&&o.id>=0&&o.id<int(g.save.checkpoints.size())&&g.save.checkpoints[o.id])marker(b.room,o.x,o.y,1);
 marker(g.save.checkpointRoom,g.save.checkpointX,g.save.checkpointY,3);QuestView tracked=trackedQuest(g);if(tracked.id>=0&&tracked.state!=QuestState::Completed)marker(tracked.targetRoom,tracked.targetX,tracked.targetY,2);marker(g.roomId,g.player.x,std::max(0.f,g.player.y),0);
 if(g.kit.pin>=0&&g.kit.pinX>=0)for(const auto& b:boxes)if(b.room==g.roomId){
    int x=b.x+g.kit.pinX*b.w/g.room().w,y=b.y+g.kit.pinY*b.h/g.room().h;
    diamond(*this,x,y,4,Ink);diamond(*this,x,y,3,pack::item(g.kit.pin).color);diamond(*this,x,y,1,Ink);
 }

 diamond(*this,63,308,2,Teal);text(71,302,"YOU",Muted);rect(111,305,5,5,Gold);text(123,302,"RESPAWN",Muted);diamond(*this,213,308,3,Violet);text(222,302,"TRACKED GOAL",Muted);rect(350,306,8,3,0xd6a263);text(364,302,"MATERIAL PATH",Muted);rect(466,306,8,3,0x5caebf);text(480,302,"SPIRIT PATH",Muted);centered(337,"M / ESC  RETURN",Gold);
}

void Renderer::overlay(const Game&g){
 if(g.mode==Mode::Playing)return;
 if(g.mode==Mode::Title){
  Frontispiece(*this,g).menu();return;
 }
 blend(0,0,640,360,0x030811,.79f);rect(0,336,640,24,Ink);
 if(g.mode==Mode::Settings){
  using Menu=SettingsMenu;
  panel(90,60,460,262,"SETTINGS");closeButton(*this,524,68);
  const char* labels[Menu::Count]={"LANGUAGE","AUDIO","SCREEN SHAKE","FULLSCREEN","MOTION DETAIL","RETURN"};
  const char* values[Menu::Count]={language==Language::Chinese?"中文":"English",g.muted?"OFF":"ON",
      g.screenShake?"ON":"OFF",g.fullscreen?"ON":"OFF",g.reducedMotion?"REDUCED":"FULL",""};
  for(int i=0;i<Menu::Count;i++){
   int y=Menu::y(i);
   bool active=g.selected==i;
   rect(Menu::left,y,Menu::width,Menu::height,active?0x35423f:0x172932);
   if(active)diamond(*this,122,y+13,2,Gold);
   text(138,y+7,labels[i],active?Gold:Muted);
   text(508-textWidth(values[i]),y+7,values[i],Teal);
  }
  const char* hint=g.selected==Menu::Shake?"CAMERA ONLY. DOES NOT CHANGE FACES.":
                   g.selected==Menu::Motion?"FACES, GESTURES AND AMBIENT EFFECTS":"CLICK / LEFT / RIGHT TO CHANGE";
  centered(301,hint,Muted);centered(332,"CLICK / ENTER TO CHOOSE",Gold);return;
 }
 if(g.mode==Mode::Forge){
  panel(54,43,532,311,"THE SOULFORGE");closeButton(*this,560,56);text(387,61,"SHARDS "+std::to_string(g.save.shards),Gold);const char*tabs[]={"01  VESSEL","02  SOUL","03  LINEAGE","04  ARSENAL"};for(int i=0;i<4;i++){int x=70+i*126;bool sel=g.forgeTab==i;rect(x,84,118,21,sel?0x293d42:0x14242d);text(x+10,91,tabs[i],sel?Gold:Muted);if(sel)line(x,104,x+117,104,Gold);}if(g.forgeTab==2)line(257,118,257,260,0x2b4048);
  JournalArt(*this,g).uiButton(254,51,120,24,g.language==Language::Chinese?"B  熔铸配方":"B  Workshop",false);
  if(g.forgeTab!=2)PackArt(*this,g).forge();
  else if(g.forgeTab==2){text(74,119,"INHERITED MEMORIES",Teal);const auto&tc=traitCatalog();if(g.save.traits.empty()){wrap(*this,74,142,167,"Your lineage is unwritten. Open reliquaries to inherit a memory.",Muted);}for(size_t i=0;i<g.save.traits.size()&&i<3;i++){int id=g.save.traits[i];if(id<0||id>=int(tc.size()))continue;int y=140+int(i)*37;text(76,y,std::to_string(i+1)+". "+tc[id].name,Gold);wrap(*this,279,128+int(i)*45,274,tc[id].description,0xb4c5c3);}text(279,265,"THREE MEMORIES. ONE BLOODLINE.",0x718993);}
  line(70,279,570,279,0x30434b);text(74,289,"CLICK OR ARROWS TO CHOOSE  ENTER EQUIP  E/ESC CLOSE",Muted);text(74,307,"RESPAWN POINT SET - YOUR SOUL RETURNS HERE",Teal);rect(70,329,490,22,0x242738);text(76,334,g.save.upgrades>=5?"VESSEL FULLY TEMPERED / +50 MAXIMUM VITALITY":"R TEMPER: "+std::to_string(30+20*g.save.upgrades)+" SHARDS / +10 VITALITY  ("+std::to_string(g.save.upgrades)+"/5)",Gold);return;
 }
 if(g.mode==Mode::Shop){
  MarketArt stall(*this,g);
  if(g.spirit||g.marketVisit.desk){stall.tickets();return;}
  panel(54,48,532,280,city::tr(g,"玛拉    /    灰烬行商","Mara    /    The Ash Merchant"));
  stall.uiButton(405,53,147,22,city::tr(g,"Q   探看旧摊","Q   Old stall"),false);
  stall.uiButton(64,294,203,28,city::tr(g,"Tab   修补遗物","Tab   Lost goods"),false);
  closeButton(*this,560,56);text(70,86,"SHARDS "+std::to_string(g.save.shards),Gold);text(320,86,market::returned(g)>=3?city::tr(g,"旧摊的谢礼   /   已打八折","Old stall   /   20% off"):"TRADE IN MEMORIES",Teal);line(308,108,308,307,0x354b4c);const auto&items=shopCatalog();int selected=std::clamp(g.selected,0,int(items.size())-1);
  for(size_t i=0;i<items.size();i++){const auto&item=items[i];int yy=112+int(i)*26;bool sel=selected==int(i),owned=g.shopOwned(int(i)),locked=g.bossCount()<item.requiredBosses;rect(70,yy,230,24,sel?0x35423f:0x172932);if(sel)diamond(*this,77,yy+12,2,Gold);std::string price=owned?localized("OWNED"):std::to_string(market::price(g,int(i)));int priceWidth=textWidth(price);text(87,yy+6,clipped(*this,item.name,192-priceWidth-12),locked?Muted:sel?Gold:White);text(290-priceWidth,yy+6,price,owned?Teal:g.save.shards>=market::price(g,int(i))?Gold:0xc58a83);}
  const auto&item=items[selected];bool owned=g.shopOwned(selected),locked=g.bossCount()<item.requiredBosses;glow(347,132,26,Gold,.12f);if(item.category==0)weaponSprite(*this,341,143,Weapon(item.item),1);else if(item.category==1){diamond(*this,347,133,9,Teal);diamond(*this,347,133,4,White);}else{rect(340,126,15,18,0x9cb89d);rect(344,121,7,6,0xcab78d);rect(343,131,9,11,0x558e87);line(343,130,351,130,0xb4ded2);}wrapLines(*this,380,118,178,item.name,Gold,2);text(380,150,owned?"OWNED":locked?"SEALED STOCK":"FOR SALE",owned?Teal:Muted);wrapLines(*this,320,180,243,item.description,0xb4c5c3,5,14);if(locked)wrapLines(*this,320,256,243,"GUARDIANS REQUIRED: "+std::to_string(item.requiredBosses),Muted,2);else wrapLines(*this,320,256,243,owned?"ALREADY REMEMBERED":g.save.shards<market::price(g,selected)?"NOT ENOUGH SHARDS":"ENTER / CLICK TO PURCHASE",owned?Teal:Gold,2);text(354,301,"E / ESC  LEAVE SHOP",Muted);return;
 }
 if(g.mode==Mode::Quests){questOverlay(g);return;}
 if(g.mode==Mode::Map){mapOverlay(g);return;}
 if(g.mode==Mode::Codex){
  const auto entries=journalEntries(g);int page=std::clamp(g.lorePage,0,int(entries.size()));
  FolioArt folio(*this,g);
  if(g.loreIndex){folio.directory(entries);return;}
  if(page>0){folio.record(entries[page-1],page,int(entries.size()));return;}
  panel(34,27,572,305,"THE FORGEMASTER'S JOURNAL");text(50,68,"01  THE BODY IS A KEY",Gold);wrap(*this,50,84,255,"Defeat guardians to claim new bodies. Visit a forge to fuse a body with an elemental soul and three inherited memories.",0xb4c5c3,12);text(50,139,"02  TWO WORLDS, ONE WOUND",Gold);wrap(*this,50,155,255,"Press Q to cross the veil. Some floors exist in only one realm. Ghost bridges lead to secrets beyond the map.",0xb4c5c3,12);text(50,211,"03  THE WORLD FIGHTS WITH YOU",Gold);wrap(*this,50,227,255,"Fire ignites oil. Lightning chains to a nearby foe and deals extra damage to wet targets. Fire and frost create thermal shock.",0xb4c5c3,12);line(320,68,320,292,0x2a414a);text(338,68,"THE ART OF SURVIVING",Teal);
  const char*keys[]={"A / D, ARROWS","SPACE","J","K","SHIFT / L","Q","E","R","M / TAB","F10 / F11"};const char*actions[]={"MOVE","JUMP / HOLD TO GLIDE","MELEE ATTACK","CAST SOUL","DODGE","CROSS THE VEIL","INTERACT / FORGE","HEALING FLASK","MAP / JOURNAL","AUDIO / FULLSCREEN"};for(int i=0;i<10;i++){int y=90+i*17;text(338,y,keys[i],Gold);text(457,y,actions[i],0xa4b9bb);}wrap(*this,338,271,246,"Resting at a forge restores flasks and saves your journey.",0x76949c,12);closeButton(*this,580,35);text(465,41,"0 / "+std::to_string(entries.size()),Muted);folio.footer(false);return;
 }
 if(g.mode==Mode::Dialogue){
  InterviewArt(*this,g).draw();return;
 }
 if(g.mode==Mode::Pause){panel(178,88,284,190,"A MOMENT BETWEEN WORLDS");closeButton(*this,436,96);const char*items[]={"RETURN TO THE JOURNEY","OPEN THE JOURNAL","SETTINGS","SAVE AND RETURN TO TITLE"};for(int i=0;i<4;i++){int y=147+i*31;if(i==g.selected){rect(193,y-7,254,23,0x253a40);diamond(*this,204,y+3,2,Gold);}centered(y,items[i],i==g.selected?Gold:Muted);}centered(291,"ESC TO RETURN",Muted);return;}
 if(g.mode==Mode::Choice){
  centered(48,"A MEMORY SEEKS A VESSEL",Gold,language==Language::Chinese?1:2);centered(74,"THE DEAD ARE GONE. THEIR GIFTS REMAIN.",Muted);const auto&tc=traitCatalog();for(int i=0;i<3;i++){int x=27+i*198;bool sel=g.selected==i;panel(x,105,190,174);if(sel){line(x+7,109,x+182,109,Gold);line(x+7,274,x+182,274,Gold);}glow(x+95,145,28,sel?Gold:Violet,.15f);diamond(*this,x+95,145,10,sel?0x9f8765:0x5e5e83);diamond(*this,x+95,145,6,sel?Gold:Violet);diamond(*this,x+95,145,2,White);int id=g.choices[i];if(id>=0&&id<int(tc.size())){wrap(*this,x+15,172,160,tc[id].name,sel?Gold:White,12);wrap(*this,x+15,203,160,tc[id].description,Muted,12);}text(x+15,254,"["+std::to_string(i+1)+"] INHERIT",sel?Gold:0x7e98a0);}
  centered(298,g.save.traits.size()>=3?"THREE MEMORIES MAXIMUM. THE OLDEST WILL BE REPLACED.":"CHOOSE ONE MEMORY TO CARRY IN YOUR LINEAGE.",Muted);centered(320,"CLICK / ARROWS TO CHOOSE    ENTER TO INHERIT",Gold);return;
 }
 if(g.mode==Mode::Dead){panel(144,99,352,165);centered(123,"THE VESSEL BREAKS",0xc59bb2,language==Language::Chinese?1:2);centered(157,"BUT A SOUL IS NOT SO EASILY LOST.",Muted);centered(184,"YOUR MEMORIES ENDURE AT THE LAST FORGE.",0x809ba2);rect(206,214,228,23,0x2a3a43);centered(222,"ENTER  REKINDLE",Gold);return;}

}

void Renderer::characterAtlas(const Game&g){
 language=g.language;clear(0x0a111d);
 auto tr=[&](const char* a,const char* b){return city::tr(g,a,b);};
 auto row=[&](int y,std::string title,uint32_t col){
    int w=textWidth(title);
    line(21,y+6,459-w/2,y+6,mix(col,Ink,.66f));line(501+w/2,y+6,938,y+6,mix(col,Ink,.66f));
    for(int d:{-1,1})diamond(*this,480+d*(w/2+13),y+6,2,col);
    centered(y,title,col);
 };
 centered(12,tr("灵 魂 熔 炉","S O U L F O R G E"),Gold,2);
 row(50,tr("八具肉身","THE EIGHT VESSELS"),0xe8c38c);
 row(205,tr("物质界   /   生者与遗物","MATTER   /   PEOPLE AND KEEPSAKES"),Gold);
 row(369,tr("灵魂界   /   亡者的回声","SPIRIT   /   ECHOES OF THE DEAD"),Teal);
 Renderer stamp(64,60);
 for(int i=0;i<8;i++){
    int x=74+116*i;
    for(int j=0;j<3;j++){
        auto accent=j==2?Teal:j==1?Gold:0xc2b187u;
        int bottom=j==2?496:j==1?329:162;
        rect(x-54,bottom-88,109,119,j==2?0x101c2a:0x191c29);
        for(int u=-49;u<=49;u++){
            int v=bottom-61-int(std::sqrt(float(2500-u*u))*.61f);
            rect(x+u,v,1,bottom-v,0x0b1220);
            pixel(x+u,v,mix(accent,Ink,.53f));
        }
        glow(x,bottom-35,45,accent,.12f);
        line(x-47,bottom+1,x+47,bottom+1,mix(accent,Ink,.64f));
        if(j==0){
            std::fill(stamp.pixels.begin(),stamp.pixels.end(),0u);
            stamp.playerSprite(29,49,Body(i),1,3.2f,false,false);
            constexpr int tools[]={0,7,2,13,6,3,11,9};
            weaponSprite(stamp,37,38,Weapon(tools[i]),1);
            for(int v=0;v<53;v++)for(int u=5;u<58;u++){
                auto c=stamp.pixels[v*64+u];if(c>>24)blend(x+2*(u-31),bottom+2*(v-49),2,2,c&0xffffff,(c>>24)/255.f);
            }
        }else LocalPortrait(*this,g,x,bottom,i,2).inRealm(j==2);
        std::string name=j==0?pack::name(g,pack::Group::Flesh,i):veil::occupant(g,i,j==2);
        auto words=wrapped(*this,106,name);
        int yy=bottom+(words.size()>1?5:10);
        for(auto& word:words){text(x-textWidth(word)/2,yy,word,accent);yy+=language==Language::Chinese?13:10;}
    }
 }
}

void Renderer::render(const Game&g){
 language=g.language;
 if(g.investigation.page==bell::Page::Opening&&g.investigation.item!=harbor::Alarm){
    HomeFilm movie(*this,g);movie.draw();beginUi();movie.caption();endUi();return;
 }
 if(g.investigation.page==bell::Page::Ferry){
    ChannelLog ferry(*this,g);ferry.draw();beginUi();ferry.display();endUi();return;
 }
 if(g.investigation.page==bell::Page::Palm){
    TouchArt scene(*this,g);scene.draw();beginUi();scene.caption();endUi();return;
 }
 if(g.investigation.page==bell::Page::Letter){
    AirLetter scene(*this,g);scene.draw();beginUi();scene.caption();endUi();return;
 }
 if(g.investigation.page==bell::Page::Keepsake){
    PastLife scene(*this,g);scene.draw();beginUi();scene.captions();endUi();return;
 }
 if(g.mode==Mode::Ending){Coda(*this,g).ending();return;}
 if(g.investigation.page==bell::Page::Rescue){
  CageArt lifeline(*this,g);lifeline.draw();beginUi();lifeline.overlay();endUi();return;
 }
 if(g.investigation.page==bell::Page::Hearing){Coda(*this,g).hearing();return;}
 if(g.investigation.page==bell::Page::Replay){
  PlateArt memory(*this,g);memory.draw();beginUi();memory.overlay();endUi();return;
 }
 if(g.investigation.page==bell::Page::Opening){
  AlarmArt film(*this,g);film.scene();beginUi();film.caption();endUi();return;
 }
 if(g.mode==Mode::Title){hasPlace=false;Frontispiece(*this,g).landscape();beginUi();overlay(g);endUi();return;}
 if(tow::active(g))TowArt(*this,g).background();
 else{background(g);Riverworks(*this,g).draw();drawRoof(*this,g);if(wake::active(g))VigilArt(*this,g).vista();TramArt(*this,g).lineService();TideArt(*this,g).deep();drawHoists(*this,g);drawQuays(*this,g,false);Town(*this,g).draw();drawQuays(*this,g,true);workshops(*this,g,false);drawMines(*this,g);}
 world(g);if(wake::active(g))VigilArt(*this,g).pedals();PackArt(*this,g).resources();renderLegacy(*this,g);
 if(!g.room().spans.empty())TowArt(*this,g).rings();
 drawRefrain(*this,g);drawSail(*this,g);actors(g);PackArt(*this,g).action();
 if(g.screenShake&&g.shake>.4f&&g.mode==Mode::Playing){int sx=int(std::sin(g.frameCount*7.3f)*g.shake),sy=int(std::cos(g.frameCount*5.7f)*g.shake*.6f);std::vector<uint32_t> prior=pixels;for(int y=0;y<height;y++)for(int x=0;x<width;x++){int ox=x+sx,oy=y+sy;pixels[y*width+x]=(ox>=0&&ox<width&&oy>=0&&oy<height)?prior[oy*width+ox]:Ink;}}
 for(int i=0;i<18;i++){blend(i,0,1,height,0x030a13,(18-i)*.012f);blend(width-1-i,0,1,height,0x030a13,(18-i)*.012f);}
 if(g.flash>0)blend(0,0,width,height,g.spirit?0x9272c9:0xb2ddd0,std::min(g.reducedMotion?.08f:.35f,g.flash));
 cross(g);hasPlace=true;
 beginUi();if(g.investigation.page==bell::Page::Testimony)WestArt(*this,g).dialogue();else if(g.investigation.page!=bell::Page::None)BenchArt(*this,g).display();else if(g.vigil.page==wake::Page::Threshold)InterlockArt(*this,g).draw();else if(g.vigil.page==wake::Page::Supper)SupperArt(*this,g).draw();else if(g.vigil.page!=wake::Page::None)LedgerArt(*this,g).show();else if(g.tramRide.page!=tram::Page::Closed)TramArt(*this,g).show();else if(g.logbook.open)JournalArt(*this,g).fieldGuide();else if(g.kit.open)PackArt(*this,g).bag();else{hud(g);overlay(g);JournalArt(*this,g).panel();}endUi();
}

}
