#include "render.h"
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
void weaponSprite(Renderer&r,int x,int y,Weapon weapon,int facing,bool attacking=false){
 const int f=facing;uint32_t blade=0xc4e4d6,steel=0x647e89,leather=0xa1876b;
 if(weapon==Weapon::Shardblade){int ex=x+f*(attacking?24:11),ey=y-(attacking?1:10);r.line(x,y,ex,ey,steel);r.line(x,y-1,ex,ey-1,blade);r.line(x-f*3,y-3,x+f*3,y+3,Gold);r.line(x-f*4,y+4,x,y,leather);r.pixel(ex+f,ey-2,White);}
 else if(weapon==Weapon::Bellglaive){int dx=attacking?29:8,dy=attacking?0:-29;r.line(x-f*10,y+9,x+f*dx,y+dy,0x6d5d55);r.line(x-f*10,y+10,x+f*dx,y+dy+1,0xbea980);for(int i=0;i<10;i++){int bx=x+f*(dx-i/3),by=y+dy+i;r.line(bx,by,bx+f*(6-i/2),by,blade);}r.line(x+f*(dx-3),y+dy+11,x+f*(dx+5),y+dy+9,Gold);r.rect(x-f*5,y+3,3,3,0xeee0b0);}
 else {r.line(x-f*4,y+4,x+f*8,y-7,leather);r.line(x+f*8,y-7,x+f*10,y-12,steel);r.line(x+f*10,y-12,x+f*17,y-14,blade);r.line(x+f*17,y-14,x+f*21,y-9,blade);r.line(x+f*21,y-9,x+f*17,y-5,blade);r.line(x-f*2,y+3,x-f*12,y+8,0x758d92);r.line(x-f*12,y+8,x-f*17,y+5,0x758d92);r.pixel(x+f*19,y-10,White);}
}
void npcSprite(Renderer&r,int x,int y,int id,float time,int scale=1){
 const int s=scale;auto R=[&](int a,int b,int w,int h,uint32_t c){r.rect(x+a*s,y+b*s,w*s,h*s,c);};auto L=[&](int a,int b,int aa,int bb,uint32_t c){for(int k=0;k<s;k++)r.line(x+a*s+k,y+b*s,x+aa*s+k,y+bb*s,c);};
 const uint32_t coats[]={0x57798a,0x88694f,0x3f8588,0x7e6b98,0x627c58,0x9ba2a2,0x445d56,0x858d8a};uint32_t coat=coats[std::clamp(id,0,7)];int breath=int(std::sin(time*2+id)*.7f);
 R(-8,-22,17,20,0x0b1823);R(-6,-21,13,17,coat);R(-7,-4,5,4,0x27323e);R(3,-4,5,4,0x27323e);R(-6,-2,4,1,0x8c9791);R(4,-2,4,1,0x8c9791);R(-4,-20,2,15,mix(coat,White,.25f));R(4,-19,2,13,mix(coat,Ink,.35f));R(-5,-30+breath,11,10,0x1a2934);R(-4,-29+breath,9,8,0xc8bfa8);R(-6,-20,13,3,0x9b8069);R(-8,-18,3,10,coat);R(7,-18,3,10,coat);R(-8,-9,3,3,0xc8bfa8);R(7,-9,3,3,0xc8bfa8);R(-2,-26+breath,1,2,0x1f3443);R(3,-26+breath,1,2,0x1f3443);
 if(id==0){R(-5,-32,12,4,0xc4cbbe);R(-7,-34,5,6,0xb0baac);R(-6,-27,2,6,0xbfc7b5);R(-5,-27,11,3,0xb9b6a4);L(-5,-25,6,-26,0x818a7e);R(-7,-26,2,7,0x9d9d8b);R(-6,-15,13,9,0x6b4a42);R(-4,-14,10,6,0xc9be9e);L(1,-14,1,-9,0x826c62);R(-1,-20,2,3,Gold);}
 else if(id==1){R(-5,-32,11,10,0xa58f77);R(-3,-32,7,2,0xccc1a1);R(-4,-30,3,5,0x75594d);R(1,-28,5,3,0x75594d);R(-2,-26,1,2,0x26343a);R(3,-26,1,2,0x26343a);R(-14,-13,8,7,0x747a71);R(-15,-7,10,2,0x9b947c);R(-10,-22,7,5,0x9b8b72);R(5,-22,7,5,0x9b8b72);L(-4,-15,5,-15,0xd0b17d);R(-3,-13,7,6,0x4c5056);L(13,-37,13,-1,0xa8987f);R(10,-36,7,6,0xa58c66);R(8,-30,11,2,0xc7ac77);R(12,-28,3,2,Gold);}
 else if(id==2){R(-7,-33,14,4,0x2e5b6c);R(-7,-30,3,12,0x2e5b6c);R(6,-30,3,12,0x2e5b6c);R(-5,-32,11,3,0x68a9a2);R(-3,-29,8,7,0x9cbca6);L(-9,-24,-13,-21,0x80c5b8);L(9,-24,13,-21,0x80c5b8);R(-4,-17,2,10,0xb0c2a5);R(1,-17,2,10,0xb0c2a5);R(10,-14,7,4,0xd8c9a0);R(9,-15,2,6,0x8b9d8c);R(16,-15,2,6,0x8b9d8c);R(-9,-10,2,3,Teal);}
 else if(id==3){R(-5,-31,11,4,0xd0ced2);R(-7,-28,2,8,0xb5b5c7);R(6,-28,2,8,0xb5b5c7);R(-4,-27,9,7,0xf0e5d2);R(-2,-25,1,2,0x665488);R(3,-25,1,2,0x665488);R(-1,-19,3,4,0xd8bfd3);L(-5,-13,6,-13,0xb7a0c4);R(12,-25,7,11,0x8d85a5);R(13,-24,5,8,0x263d51);R(14,-23,2,6,0xa6c4cf);L(15,-14,11,-8,0xaaa0b5);}
 else if(id==4){R(-11,-22,23,17,0x52604a);R(-12,-25,8,7,0x7d8163);R(6,-25,8,7,0x7d8163);R(-7,-36,15,15,0x777b62);R(-6,-35,5,12,0xb3b199);R(2,-35,5,12,0xb3b199);R(-4,-30,3,3,0x263832);R(3,-30,3,3,0x263832);R(-1,-29,3,8,0x9d9e80);L(-6,-34,-11,-40,0x788369);L(6,-34,12,-39,0x788369);L(-10,-38,-15,-37,0x788369);L(-8,-20,-10,-7,0x899171);L(8,-20,10,-7,0x899171);R(-3,-18,7,14,0x625941);R(-2,-13,3,3,0x9e976a);L(-6,-19,4,-10,0x9e976a);L(13,-29,13,-6,0x93846a);R(9,-5,8,5,0x7b9b9a);R(10,-1,6,2,0x4e6f79);R(-10,-13,3,4,0x96b485);}
 else if(id==5){R(-6,-33,13,13,0x485967);R(-5,-32,11,11,0xe0d9bd);R(-3,-30,7,7,0x21333d);R(-2,-29,5,5,0x8ce0d4);R(-1,-28,3,3,0x2b5361);R(-7,-35,2,6,0xc4b390);R(6,-35,2,6,0xc4b390);R(-5,-20,11,12,0xced0bb);R(-3,-18,7,7,0x354b57);R(-1,-17,3,5,Gold);R(-9,-16,3,3,Gold);R(7,-16,3,3,Gold);R(-5,-7,3,5,0xb4a37e);R(4,-7,3,5,0xb4a37e);}
 else if(id==6){R(-7,-33,15,13,0x273d3e);R(-5,-35,11,4,0x48605a);R(-4,-30,9,9,0x111e28);R(-3,-28,7,5,0xb0b49c);R(-2,-27,2,2,0x1d2b30);R(3,-27,1,2,0x1d2b30);R(-7,-21,15,2,0x9a8b6c);for(int i=0;i<4;i++)L(-5+i*3,-18,-7+i*4,-3,0x6a7b66);L(14,-43,14,1,0xb0a68a);R(11,-43,7,13,0x969b86);R(12,-42,2,11,0xd1c5a0);L(-10,-10,-14,-15,0x938b70);L(-14,-15,-14,-8,0x938b70);R(-18,-8,9,7,0x72674f);R(-16,-7,5,4,0xe9c27b);R(-18,-1,9,2,0x9f8d65);}
 else {R(-7,-35,15,15,0x98a092);R(-6,-33,13,13,0x323f43);R(-5,-32,11,12,0x929a90);R(-4,-31,9,10,0xbfc0ab);R(-3,-30,7,1,0x4b595b);L(-2,-28,-2,-22,0x697975);L(2,-28,2,-21,0x697975);R(-8,-20,18,3,0xb6af95);for(int i=0;i<4;i++)L(-5+i*4,-17,-7+i*5,-3,0x9b9c8a);R(-11,-13,21,3,0xc2b899);R(-12,-15,3,7,0x7e8a7b);R(9,-15,3,7,0x7e8a7b);for(int j=0;j<13;j+=3){R(12,-30+j,2,2,0xa19b81);R(-11,-25+j,2,2,0xa19b81);}R(-1,-18,3,3,0x546f75);}
}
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
void architecture(Renderer&r,const Game&g){
 const Room&room=g.room();int cx=int(g.cameraX),cy=int(g.cameraY),biome=g.biome();
 bool natural=biome==4||biome==6||biome==10||biome==12;
 const uint32_t masonry[]={0x303a3d,0x3c3533,0x233c3e,0x393540,0x2c3d30,0x40343e,0x293c32,0x3b3c34,0x303847,0x44352c,0x233b36,0x494849,0x4f5f4b};
 uint32_t base=masonry[std::clamp(biome,0,12)];if(g.spirit)base=mix(base,0x393247,.45f);
 // Architecture is a remnant within bedrock, never a repeating wallpaper.
 if(!natural)for(int wx=144;wx<room.w*Tile;wx+=512){int x=wx-int(g.cameraX*.86f),y=94-int(g.cameraY*.83f);if(x<-190||x>r.width+190)continue;
  int h=242+int(hash(wx,biome)%74);r.rect(x,y,19,h,base);r.rect(x+2,y,2,h,mix(base,White,.12f));r.rect(x+16,y,3,h,mix(base,Ink,.3f));
  for(int row=0;row<h/26;row++){int yy=y+row*26;r.line(x+1,yy,x+17,yy,mix(base,White,.13f));if(row%4==0)r.rect(x-4,yy+2,27,4,mix(base,White,.15f));}
  r.line(x+5,y+66,x+11,y+89,0x15242a);r.line(x+11,y+89,x+7,y+111,0x15242a);
  if((wx/512)%3==0){uint32_t cloth=biome==1?0x604448:biome==5?0x654958:biome==9?0x6c4d37:0x3a5359;r.line(x+44,y+12,x+101,y+12,0x8d8068);for(int i=0;i<87;i++){int wave=int(std::sin(g.time*.8f+i*.09f+wx)*1.2f);int w=42-(i>71?(i-71)/2:0);r.rect(x+51+wave,y+15+i,w,1,i%12?cloth:mix(cloth,White,.07f));}diamond(r,x+72,y+43,9,mix(Gold,cloth,.55f));diamond(r,x+72,y+43,5,cloth);r.line(x+72,y+32,x+72,y+69,mix(Gold,cloth,.5f));}
 }
 // Decorations grow from actual exposed surfaces, including the new lower caves.
 for(int tx=2;tx<room.w-2;tx++){int wx=tx*Tile+8;if(wx<cx-45||wx>cx+r.width+45)continue;
  for(int ty=2;ty<room.h-1;ty++){auto k=room.at(tx,ty);unsigned h=hash(tx+biome*31,ty*3+9);int x=wx-cx,y=ty*Tile-cy;if(y<-50||y>r.height+50)continue;
   if(k==TileKind::Stone&&room.at(tx,ty+1)==TileKind::Air&&h%3==0){int len=5+int(h%15);for(int j=0;j<len;j++)r.rect(x-3+j/5,y+16+j,std::max(1,6-j/3),1,mix(base,0x8b8b6b,.17f));if(natural){for(int j=0;j<len+7;j++){int xx=x+int(std::sin(j*.16f+tx)*2);r.pixel(xx,y+16+j,0x4b6650);if(j%6==0)r.line(xx,y+16+j,xx+3,y+13+j,0x6c7b55);}}}
   if((k!=TileKind::Stone&&k!=TileKind::Platform)||room.at(tx,ty-1)!=TileKind::Air||h%7!=0)continue;
   bool clear=true;for(const auto&o:room.objects)if(std::abs(o.x-wx)<29&&std::abs(o.y-ty*Tile)<32){clear=false;break;}if(!clear)continue;
   int prop=int((h>>7)%7);if(natural)prop=prop%3==0?4:prop%3==1?5:6;if(biome==2||biome==11)prop=prop%3==0?1:prop;
   smallProp(r,x,y,prop,biome,g.time);
   if(natural&&h%21==0)branch(r,x,y,-1.7f,19+int(h%12),3,0x4c5f48);
   if(g.save.endingOutcome==4||biome==12){r.line(x+8,y,x+8,y-9,0x80925d);diamond(r,x+8,y-11,2,0xdbcea2);r.pixel(x+8,y-11,0xffead1);}
   else if(g.save.endingOutcome==3&&h%14==0){diamond(r,x,y-20,3,0xd0a063);r.glow(x,y-20,20,0xba804b,.1f);}
  }
 }
 // A few grounded monuments remain; their foundations follow the terrain.
 if(!natural)for(int n=std::max(0,(cx-245)/306);n<(cx+r.width+65)/306+1;n++){int wx=180+n*306,x=wx-cx;if(wx>=room.w*Tile-30||x<-65||x>r.width+65)continue;int ground=-1;for(int ty=20;ty<room.h-1;ty++)if(room.at(wx/16,ty)==TileKind::Stone&&room.at(wx/16,ty-1)==TileKind::Air){ground=ty*Tile;break;}if(ground<0)continue;int y=ground-cy;
  if(n%2==0){r.rect(x-15,y-4,31,4,0x455355);r.rect(x-10,y-9,21,5,0x62726e);r.rect(x-8,y-34,17,25,0x4b5d60);r.line(x-7,y-33,x-10,y-11,0x84928b);for(int f=0;f<3;f++)r.line(x-4+f*4,y-28,x-6+f*5,y-11,0x687b76);r.rect(x-6,y-44,13,10,0x6a7a74);r.rect(x-4,y-44,9,6,0x939c88);r.line(x-4,y-40,x+4,y-35,0x334b51);r.line(x-9,y-30,x-15,y-20,0x73827a);}
  else {int ly=y-134-int(hash(n,biome)%60);for(int yy=ly-78;yy<ly;yy+=5){r.pixel(x-1,yy,0x647078);r.pixel(x+1,yy+2,0x46515e);}r.rect(x-6,ly,13,3,0x8c8475);r.line(x-5,ly+3,x-3,ly+17,0x7b7e75);r.line(x+5,ly+3,x+3,ly+17,0x7b7e75);r.rect(x-2,ly+7,5,7,0xe3bc80);r.rect(x-5,ly+17,11,3,0x696e68);r.glow(x,ly+10,33,g.spirit?Violet:0xe4b579,.15f);}
 }
 // Narrow spring-fed falls end in real pools instead of pretending to be solid columns.
 if(biome==2||biome==10)for(int tx=12;tx<room.w-8;tx+=23){int water=-1;for(int ty=10;ty<room.h-1;ty++)if(room.at(tx,ty)==TileKind::Water){water=ty*Tile;break;}if(water<0)continue;int x=tx*Tile+8-cx,baseY=water-cy,topY=std::max(-10,baseY-102);for(int yy=topY;yy<baseY;yy++){int sway=int(std::sin(yy*.08f+g.time)*1.5f);r.blend(x+sway,yy,5,1,0x6bafb3,.25f);if((yy+int(g.time*75))%12<3)r.line(x+sway,yy,x+sway+3,yy,0x80a9a9);}for(int i=-2;i<=2;i++)r.pixel(x+i*4,baseY-1+std::abs(i),0xa3c5bc);}
 if(g.save.endingOutcome==2||g.save.endingOutcome==4)for(int i=0;i<10;i++){int x=int(hash(i,17)%unsigned(room.w*Tile))-cx,y=150+int(hash(i,29)%300)-cy+int(std::sin(g.time*.7f+i)*9);r.glow(x,y,14,0xc0dfc7,.08f);diamond(r,x,y,1,0xb7d1b5);}
 if(biome==0)for(const auto&o:room.objects)if(o.kind==ObjectKind::Forge){int x=int(o.x)+62-cx,y=int(o.y)-cy;if(x<-80||x>r.width+80)continue;for(int row=0;row<39;row++){int w=4+row*2;r.rect(x-w,y-45+row,w*2,1,row%10?0x384e4b:0x56655a);}r.line(x-77,y-7,x-3,y-45,0x8a8c71);r.line(x-3,y-45,x+76,y-7,0x8a8c71);r.rect(x-2,y-48,3,47,0x716b53);r.line(x-76,y-7,x-82,y,0x635f4c);r.line(x+76,y-7,x+81,y,0x635f4c);r.rect(x-38,y-9,26,8,0x725f4c);r.line(x-36,y-8,x-14,y-8,0xb69a6d);r.rect(x+18,y-7,31,6,0x3f5b59);r.line(x+19,y-7,x+46,y-7,0x7d9790);smallProp(r,x+61,y,2,biome,g.time);}
}

void foreground(Renderer&r,const Game&g){
 bool natural=g.biome()==4||g.biome()==6||g.biome()==12;const Room&room=g.room();int cx=int(g.cameraX),cy=int(g.cameraY);
 for(int n=std::max(0,(cx-80)/437);n<(cx+r.width+80)/437+1;n++){int wx=96+n*437,x=wx-cx;if(x>78&&x<r.width-78)continue;if(x<-60||x>r.width+60||wx<0||wx>=room.w*Tile)continue;int ground=-1;for(int ty=24;ty<room.h-1;ty++)if(room.at(wx/16,ty)==TileKind::Stone&&room.at(wx/16,ty-1)==TileKind::Air){ground=ty*16;break;}if(ground<0)continue;int y=ground-cy;
  if(natural){branch(r,x,y,-1.6f,38,4,0x162a25);r.line(x,y,x+2,y-30,0x3f5942);}
  else {r.rect(x-10,y-14,22,14,0x203033);r.rect(x-6,y-22,13,8,0x2a3c3f);r.line(x-5,y-22,x+4,y-22,0x697469);r.line(x-9,y-13,x+3,y-9,0x465a55);r.rect(x+13,y-7,10,7,0x203033);}
 }
}

void landmarks(Renderer&r,const Game&g){
 const Room&room=g.room();if(room.districts.empty())return;
 for(const auto&d:room.districts){
  int x=d.x+610-int(g.cameraX),y=398-int(g.cameraY*.87f);if(x<-190||x>r.width+190)continue;
  uint32_t shadow=g.spirit?0x303546:0x303f3e,edge=g.spirit?0x62637a:0x687469,bronze=0x8b7e60;
  if(d.biome==1){
   for(int side:{-1,1}){r.rect(x+side*98-6,y-271,13,271,shadow);r.line(x+side*98-4,y-270,x+side*98-4,y-1,edge);r.line(x+side*98,y-260,x+side*19,y-312,edge);}
   r.rect(x-104,y-271,209,8,shadow);r.rect(x-5,y-267,10,45,bronze);for(int row=0;row<112;row++){int half=35+row*row/260;r.rect(x-half,y-225+row,half*2,1,row%17==0?edge:shadow);}r.rect(x-88,y-113,176,11,edge);r.rect(x-80,y-109,160,5,shadow);r.line(x-6,y-217,x+13,y-171,bronze);r.line(x+13,y-171,x-6,y-121,bronze);r.circle(x,y-96,11,bronze);r.circle(x+2,y-98,7,shadow);
  }else if(d.biome==2){
   r.circle(x,y-146,100,shadow);r.circle(x,y-146,88,0x152c34);for(int a=0;a<12;a++){float ang=a*.5236f;r.line(x+int(std::cos(ang)*87),y-146+int(std::sin(ang)*87),x+int(std::cos(ang)*99),y-146+int(std::sin(ang)*99),edge);}r.rect(x-119,y-52,239,13,shadow);for(int i=-2;i<=2;i++){r.rect(x+i*47-5,y-205,10,166,shadow);r.line(x+i*47-4,y-204,x+i*47-4,y-43,edge);}for(int k=0;k<11;k++){int yy=y-229+k*16;r.line(x-77,yy,x+77,yy,0x344d4f);}r.glow(x,y-142,77,0x76a29d,.06f);
  }else if(d.biome==3){
   for(int i=-1;i<=1;i++){int xx=x+i*63,yy=y-213+std::abs(i)*18;r.rect(xx-24,yy,49,98,shadow);for(int j=0;j<29;j++)r.rect(xx-24+j/2,yy+98+j,49-j,1,shadow);r.rect(xx-20,yy+3,41,69,edge);r.rect(xx-13,yy+27,9,6,0x1a2832);r.rect(xx+5,yy+27,9,6,0x1a2832);r.line(xx,yy+29,xx-3,yy+49,shadow);r.line(xx-10,yy+58,xx+10,yy+58,shadow);for(int a=-1;a<=1;a++)r.line(xx+a*14,yy+73,xx+a*21,yy+153,edge);}for(int i=0;i<9;i++){int xx=x-102+i*26;r.line(xx,y-300,xx,y-231,0x515d60);r.pixel(xx,y-228,bronze);}
  }else if(d.biome==5){
   r.rect(x-104,y-140,209,27,shadow);r.line(x-103,y-140,x+103,y-140,bronze);for(int i=-3;i<=3;i++){int xx=x+i*29,h=40+(3-std::abs(i))*14;r.line(xx-13,y-141,xx,y-141-h,edge);r.line(xx,y-141-h,xx+13,y-141,edge);diamond(r,xx,y-143-h,4,bronze);}for(int i=-2;i<=2;i++){int xx=x+i*34;r.line(xx,y-107,xx+i*9,y-36,shadow);r.line(xx,y-83,xx-i*10,y-68,edge);}r.circle(x,y-102,13,bronze);r.circle(x,y-102,9,shadow);
  }else if(d.biome==9){
   r.rect(x-112,y-277,225,263,shadow);r.rect(x-100,y-265,201,240,0x262c30);for(int side:{-1,1})for(int j=0;j<12;j++){int yy=y-254+j*18;diamond(r,x+side*87,yy,3,j%3?edge:bronze);}r.glow(x,y-130,104,0xd38e4f,.14f);for(int i=0;i<7;i++){int xx=x-63+i*21;r.rect(xx,y-222,8,183,0x6b5847);r.line(xx,y-221,xx,y-40,bronze);}r.rect(x-102,y-95,205,9,bronze);
  }else if(d.biome==12){
   for(int side:{-1,1}){r.rect(x+side*96-9,y-236,19,235,shadow);for(int j=0;j<18;j++)r.rect(x+side*(96-j*3)-9,y-236-j*2,19,4,edge);}r.glow(x,y-230,131,0xc2c5a6,.10f);r.line(x-103,y-237,x-72,y-256,bronze);r.line(x+103,y-237,x+72,y-256,bronze);
  }else{
   for(int side:{-1,1}){r.rect(x+side*71-16,y-154,33,122,shadow);r.rect(x+side*71-10,y-176,21,24,edge);r.line(x+side*70,y-141,x+side*28,y-116,edge);r.line(x+side*28,y-116,x,y-124,bronze);}r.rect(x-46,y-97,92,17,edge);r.rect(x-24,y-80,49,44,shadow);r.rect(x-61,y-36,123,10,shadow);
  }
 }
}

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

void Renderer::background(const Game&g){
 int biome=g.rooms.empty()?0:g.biome();bool natural=biome==4||biome==6||biome==10||biome==12;
 const uint32_t tops[]={0x10191c,0x1c1518,0x091c26,0x191923,0x121e18,0x21171f,0x132820,0x1c1d1d,0x111a2a,0x25191c,0x091c1f,0x1d2124,0x506160};
 const uint32_t bases[]={0x35473e,0x4a3d37,0x284b50,0x41424b,0x3b4b35,0x51434d,0x405b42,0x4a4c3e,0x3c495d,0x654639,0x244b46,0x4f5352,0x8b9680};
 uint32_t top=tops[std::clamp(biome,0,12)],base=bases[std::clamp(biome,0,12)];
 if(g.save.endingOutcome==4){top=mix(top,0x697c7b,.45f);base=mix(base,0xb1ac8d,.25f);}else if(g.save.endingOutcome==3)base=mix(base,0x77583d,.2f);
 if(g.spirit){top=mix(top,0x0d1830,.45f);base=mix(base,0x4b4860,.4f);}
 for(int y=0;y<height;y++){float depth=float(y)/height;uint32_t c=mix(top,base,depth*.66f);if(y+g.cameraY>460)c=mix(c,0x101d22,std::min(.66f,(y+g.cameraY-460)/460));rect(0,y,width,1,c);}
 for(int i=0;i<110;i++){unsigned h=hash(i,biome+5);int x=(int(h%unsigned(width+200))-int(g.cameraX*.07f))%(width+200);if(x<0)x+=width+200;int y=int((h>>10)%300)-int(g.cameraY*.06f);pixel(x,y,mix(base,0xbccac0,float(h%37)/100));}
 int moonX=width*3/4-int(g.cameraX*.06f),moonY=92-int(g.cameraY*.09f);
 if(biome!=10&&biome!=11){glow(moonX,moonY,103,g.spirit?0x9782ba:0x9cbbad,.13f);circle(moonX,moonY,31,mix(base,0xd1d0b5,g.save.endingOutcome==4?.57f:.28f));if(g.save.endingOutcome!=4&&biome!=12)circle(moonX+11,moonY-9,29,mix(top,base,.18f));}
 // Continuous distant ridgelines provide geological scale instead of a tiled
 // wall. Each layer has independent parallax, erosion and an irregular skyline.
 for(int layer=0;layer<3;layer++){float par=.10f+layer*.14f;uint32_t c=mix(base,top,.21f+layer*.21f);for(int x=0;x<width;x++){float wx=x+g.cameraX*par;int ridge=285+layer*58-int(g.cameraY*par)+int(std::sin(wx*.011f+layer)*37+std::sin(wx*.028f+layer*3)*16+std::sin(wx*.071f)*4);rect(x,ridge,1,height-ridge,c);}
  if(!natural)for(int wx=-200;wx<width+350;wx+=223){int x=wx-int(g.cameraX*par)%223,foot=315+layer*58-int(g.cameraY*par),h=80+int(hash(wx,layer)%100);rect(x,foot-h,39,h,c);for(int j=0;j<26;j++)rect(x+19-(26-j)/2,foot-h-j,26-j,1,c);rect(x+18,foot-h-37,3,13,c);if(layer==0){rect(x+9,foot-h+26,6,22,mix(c,base,.25f));rect(x+25,foot-h+26,5,22,mix(c,base,.25f));}}
 }
 if(natural){for(int n=-1;n<8;n++){int x=n*182-int(g.cameraX*.5f)%182,y=440-int(g.cameraY*.55f);uint32_t bark=biome==10?0x18342f:0x20372b;branch(*this,x,y,-1.66f,84+int(hash(n,biome)%31),6,bark);rect(x-3,y-110,3,90,mix(bark,base,.15f));if(biome==10)branch(*this,x+70,-int(g.cameraY*.35f),1.3f,76,5,0x1a3934);else if(biome==6||biome==12)for(int i=0;i<4;i++){int xx=x-45+i*28,yy=y-100-int(hash(i,n)%40);int spread=18+int(hash(n,i)%10);for(int row=-10;row<=10;row++){int reach=spread-std::abs(row)*spread/15;for(int col=-reach;col<=reach;col++){unsigned leaf=hash(xx+col,yy+row);if(leaf%9<7)pixel(xx+col,yy+row,mix(bark,base,row<-5?.24f:.13f));}}}}
  for(int n=0;n<12;n++){int x=n*103-int(g.cameraX*.73f)%103,y=463-int(g.cameraY*.78f);for(int yy=0;yy<45;yy++)pixel(x+int(std::sin(yy*.12f+n)*3),y-yy,0x3d5e43);if(biome==6||biome==12||g.save.endingOutcome==4){diamond(*this,x,y-43,3,0xb7bb88);pixel(x,y-43,0xe6d9ad);}}
 }
 int off=int(g.cameraX*.69f),floor=448-int(g.cameraY*.75f);
 if(biome==2){for(int n=-1;n<6;n++){int x=n*212-off%212;rect(x,floor-209,143,209,0x1b3035);rect(x+5,floor-204,133,198,0x10272f);for(int level=0;level<6;level++){int y=floor-199+level*31;rect(x+5,y+26,134,4,0x49605a);for(int b=0;b<17;b++){int h=12+int(hash(n*19+b,level)%14);uint32_t c=b%3?0x3e5654:0x63584b;rect(x+9+b*7,y+26-h,5,h,c);pixel(x+11+b*7,y+29-h,0x83917a);}}}}
 if(biome==3||biome==5){for(int n=-1;n<4;n++){int x=n*348+110-off%348,y=190-int(g.cameraY*.5f),rad=biome==5?66:53;circle(x,y,rad+5,0x57515a);circle(x,y,rad,0x1e2935);for(int i=0;i<12;i++){float a=i*6.283185f/12;line(x,y,x+int(std::cos(a)*rad),y+int(std::sin(a)*rad),0x75646b);diamond(*this,x+int(std::cos(a)*rad*.66f),y+int(std::sin(a)*rad*.66f),4,0x8a787b);}circle(x,y,11,0x776b71);diamond(*this,x,y,5,biome==5?0xc4b28a:0xb1a2ae);}}
 if(biome==7){for(int n=-1;n<7;n++){int x=n*174-off%174;for(int row=0;row<4;row++){int y=143+row*67-int(g.cameraY*.6f);rect(x,y,138,50,0x3b463d);rect(x+5,y+5,128,40,0x1b2d2e);for(int s=0;s<8;s++){int xx=x+12+s*15,yy=y+27+(s%2)*5;rect(xx,yy,8,7,0x8b8e74);rect(xx+1,yy+2,2,2,0x293b39);rect(xx+5,yy+2,2,2,0x293b39);}line(x+2,y+49,x+136,y+49,0x7f8470);}}}
 if(biome==8){int x=width*2/3-int(g.cameraX*.28f),y=232-int(g.cameraY*.45f);for(int radius:{59,87,115})for(int k=0;k<210;k++){float a=k*6.283185f/210;int xx=x+int(std::cos(a)*radius),yy=y+int(std::sin(a)*radius*.82f);pixel(xx,yy,radius==87?0x9a886b:0x65777f);if(k%15==0)line(xx,yy,x+int(std::cos(a)*(radius+5)),y+int(std::sin(a)*(radius+5)*.82f),0xb1a178);}line(x-125,y+42,x+125,y-42,0x9f8967);circle(x,y,12,0xa49170);circle(x,y,8,0x2c4353);diamond(*this,x,y,4,0xd0c697);rect(x-5,y+90,11,99,0x6b6451);}
 if(biome==9){for(int n=-1;n<5;n++){int x=n*259-off%259,y=188-int(g.cameraY*.55f);rect(x+11,-30,37,y+218,0x4f3e30);rect(x+15,-30,5,y+218,0x7c5b40);for(int yy=0;yy<y+218;yy+=41)rect(x+6,yy,47,6,0x876c4d);rect(x+71,y,132,194,0x594336);rect(x+78,y+9,118,173,0x1f2528);glow(x+137,y+143,79,0xcf7b45,.2f);for(int j=0;j<13;j++){int h=45+int(std::sin(g.time*2+j)*20);rect(x+82+j*8,y+179-h,6,h,j%2?0xa56537:0xd78c4d);}for(int k=0;k<6;k++)rect(x+82+k*21,y+10,6,172,0x66503c);rect(x+73,y+112,127,6,0x93734f);}}
 if(biome==10){for(int n=-1;n<8;n++){int x=n*159-off%159;for(int j=0;j<30;j++){int w=35-j;rect(x-w,70-int(g.cameraY*.45f)+j*3,w*2,3,0x183b36);}branch(*this,x+40,40-int(g.cameraY*.45f),1.4f,92,5,0x24463a);}for(int y=280;y<height;y+=47)blend(0,y,width,16,0x315951,.08f);}
 if(biome==11){for(int n=-1;n<5;n++){int x=n*261-off%261,y=131-int(g.cameraY*.55f);rect(x,y,127,190,0x555b57);rect(x+5,y+5,117,180,0x2b3b3e);for(int lineN=0;lineN<16;lineN++){int yy=y+14+lineN*10;for(int w=0;w<7;w++){int len=3+int(hash(w+n,lineN)%8);line(x+11+w*15,yy,x+11+w*15+len,yy,0x858f82);if((lineN+w)%4==0)pixel(x+12+w*15,yy-2,0xa6afa0);}}}}
 for(int i=0;i<45;i++){int x=(int(hash(i,19)%unsigned(width+180))-int(g.cameraX*.2f))%(width+180);if(x<0)x+=width+180;int y=(int(hash(i,9)%unsigned(height+40)+g.time*(4+i%3*2))%(height+40))-20;pixel(x,y,g.spirit?0x8291a4:g.save.endingOutcome==4?0xc4c5a0:0x65817b);}
}

void Renderer::world(const Game&g){
 if(g.rooms.empty())return;
 const Room&r=g.room();const int biome=g.biome();const int cx=int(g.cameraX),cy=int(g.cameraY);const int bx=std::max(0,cx/Tile-1),ex=std::min(r.w,(cx+width)/Tile+2),by=std::max(0,cy/Tile-1),ey=std::min(r.h,(cy+height)/Tile+2);
 uint32_t stone=g.spirit?0x34343e:0x343d3e,edge=g.spirit?0x82778c:0x828a7b,moss=g.spirit?0x706479:0x67796a;if(biome==2){stone=0x25434a;edge=0x799592;moss=0x557e73;}if(biome==3){stone=0x3f3b43;edge=0x969082;moss=0x776c76;}if(biome==4||biome==6){stone=0x374333;edge=0x84916d;moss=0x879c6b;}if(biome==5){stone=0x453b43;edge=0x9d8a81;moss=0x866b6d;}if(biome==7){stone=0x45483e;edge=0xa29c80;moss=0x787f68;}if(biome==8){stone=0x343d4a;edge=0x9b947d;moss=0x6e8185;}if(biome==9){stone=0x493b35;edge=0x9c7c60;moss=0x856a55;}if(biome==10){stone=0x2e403b;edge=0x7e998a;moss=0x6b8f69;}if(biome==11){stone=0x4d5250;edge=0xacae99;moss=0x828c79;}if(biome==12){stone=0x4b5745;edge=0xb2b69a;moss=0x96ad78;}if(g.save.endingOutcome==4){stone=mix(stone,0x69725b,.17f);edge=mix(edge,0xcec8a2,.2f);}
 const uint32_t normalEdge=edge;
 for(int ty=by;ty<ey;++ty)for(int tx=bx;tx<ex;++tx){edge=normalEdge;auto tile=r.at(tx,ty);if(tile==TileKind::Air)continue;int x=tx*Tile-cx,y=ty*Tile-cy;unsigned h=hash(tx,ty);bool top=r.at(tx,ty-1)==TileKind::Air||r.at(tx,ty-1)==TileKind::Water;uint32_t c=mix(stone,0,(h%5)*.025f);
  if(tile==TileKind::Water){blend(x,y,16,16,g.spirit?0x7969b1:0x277e8a,.44f);if(r.at(tx,ty-1)!=TileKind::Water){line(x,y+2,x+15,y+2,0x63bab8);for(int i=0;i<16;i+=4)pixel(x+i,y+int(std::sin(g.time*3+tx+i)*1.6f)+1,0x9ce3d5);}if(h%4==0)line(x+3,y+9,x+8,y+9,0x4b989f);continue;}
  if(tile==TileKind::Oil){rect(x,y+12,16,4,0x1b142b);line(x,y+12,x+15,y+12,0x6c4167);if(h%2==0)line(x+3,y+13,x+8,y+13,0x9c618c);continue;}
  if(tile==TileKind::Thorns){for(int i=0;i<4;i++){int a=x+i*4;line(a,y+15,a+2,y+3,0x6e444e);line(a+2,y+3,a+4,y+15,0xae7980);pixel(a+2,y+2,0xd6a291);}rect(x,y+14,16,2,0x46303e);continue;}
  if(tile==TileKind::Platform){rect(x,y,16,3,edge);rect(x,y+3,16,3,0x273640);rect(x+2,y+6,3,3,0x34454d);rect(x+11,y+6,3,3,0x34454d);pixel(x+3,y+1,Gold);pixel(x+12,y+1,Gold);line(x,y+2,x+15,y+2,moss);continue;}
  if(tile==TileKind::WardenGate||tile==TileKind::ChoirGate||tile==TileKind::CrownGate){
   if(!g.tileSolid(tile,g.spirit))continue;
   uint32_t seal=tile==TileKind::WardenGate?0xd8a172:tile==TileKind::ChoirGate?0xa0b7df:0xd1a2b3;
   rect(x,y,16,16,0x22252d);rect(x+2,y,3,16,0x655b56);rect(x+11,y,3,16,0x655b56);
   line(x,y+7,x+15,y+7,seal);line(x+7,y,x+7,y+15,mix(seal,Ink,.42f));
   if(ty%3==1){diamond(*this,x+8,y+7,5,mix(seal,Ink,.5f));diamond(*this,x+8,y+7,2,seal);glow(x+8,y+7,23,seal,.11f);}continue;
  }
  if(tile==TileKind::Material||tile==TileKind::Spirit){bool active=tile==TileKind::Spirit?g.spirit:!g.spirit;uint32_t phase=tile==TileKind::Spirit?0x79dce1:0xedbd78;
   if(!active){
    uint32_t trace=mix(phase,0x263d48,.62f);
    if(r.at(tx,ty-1)!=tile)for(int i=1;i<16;i+=6)line(x+i,y+1,x+i+2,y+1,trace);
    if(r.at(tx-1,ty)!=tile)for(int i=1;i<16;i+=7)line(x+1,y+i,x+1,y+i+2,trace);
    if(r.at(tx+1,ty)!=tile)for(int i=1;i<16;i+=7)pixel(x+14,y+i,trace);
    if(h%5==0&&r.at(tx,ty-1)!=tile){diamond(*this,x+8,y-5,2,trace);pixel(x+8,y-5,mix(phase,Ink,.3f));}
    continue;
   }
   c=mix(c,phase,.33f);edge=phase;
  }
  bool masonry=(biome==3||biome==5||biome==7||biome==9||biome==11)&&ty<26;
  bool phaseTile=tile==TileKind::Material||tile==TileKind::Spirit;
  if(masonry||phaseTile){rect(x,y,16,16,c);if(top)line(x,y,x+15,y,edge);if((tx+ty)%3==0)line(x,y+15,x+15,y+15,mix(c,Ink,.28f));if(tx%2==ty%2)line(x+15,y+2,x+15,y+14,mix(c,Ink,.2f));for(int j=0;j<6;j++){unsigned n=hash(tx*7+j,ty);pixel(x+int(n%15),y+int((n>>7)%14)+1,mix(c,edge,.12f));}}
  else {
   // Continuous strata and fine sediment use world coordinates, so the rock
   // reads as one excavated mass rather than a grid of outlined 16px blocks.
   for(int row=0;row<16;row++){int wy=ty*16+row;for(int col=0;col<16;col++){int wx=tx*16+col;unsigned n=hash(wx,wy);float band=(std::sin(wy*.145f+std::sin(wx*.018f)*2.3f)+1)*.035f;float light=band+float(n%11)*.0045f;uint32_t base=ty>29?mix(stone,0x272c2a,.14f):stone;pixel(x+col,y+row,mix(base,edge,light));}}
   if(r.at(tx-1,ty)==TileKind::Air||r.at(tx-1,ty)==TileKind::Water){for(int j=0;j<16;j++){int inset=int(hash(ty*16+j,tx)%2);pixel(x+inset,y+j,mix(c,edge,.43f));pixel(x+inset+1,y+j,mix(c,edge,.18f));}}
   if(r.at(tx+1,ty)==TileKind::Air||r.at(tx+1,ty)==TileKind::Water){for(int j=0;j<16;j++)pixel(x+15-int(hash(tx,j+ty)%2),y+j,mix(c,Ink,.3f));}
   if(r.at(tx,ty+1)==TileKind::Air){line(x,y+15,x+15,y+15,mix(c,Ink,.5f));line(x+2,y+14,x+12,y+14,mix(c,edge,.13f));}
   if(h%11==0){uint32_t mineral=biome==10?0x5c998b:biome==11?0xadaf9a:0x967c60;line(x+1,y+12,x+7,y+8,mix(c,mineral,.55f));line(x+7,y+8,x+11,y+9,mix(c,mineral,.55f));line(x+11,y+9,x+15,y+4,mix(c,mineral,.55f));pixel(x+7,y+8,mineral);}
  }
  if(top){for(int i=0;i<16;i++){int soil=2+int(hash(tx*16+i,ty)%4);line(x+i,y,x+i,y+soil,mix(c,moss,.6f));pixel(x+i,y,edge);}int stalks=(biome==4||biome==6||biome==10||biome==12)?4:1;for(int i=0;i<stalks;i++){int xx=x+int((h>>(i*4))%15),len=2+int((h>>(i*3))%6);line(xx,y-1,xx,y-len,moss);pixel(xx-1,y-len+1,mix(moss,edge,.4f));}if(h%4==0){int xx=x+int(h%9)+2;line(xx,y+3,xx-2,y+11,mix(moss,c,.3f));line(xx-2,y+11,xx+1,y+14,mix(moss,c,.4f));}if(h%7==0){rect(x+7,y-6,1,5,moss);rect(x+4,y-7,6,2,g.spirit?0xa48acc:0x9aa980);}}

  if(phaseTile){uint32_t phase=tile==TileKind::Spirit?0x79dce1:0xedbd78;if(r.at(tx,ty-1)!=tile){line(x,y,x+15,y,phase);line(x+2,y+1,x+13,y+1,mix(phase,White,.25f));if(tx%3==0){diamond(*this,x+8,y+6,2,phase);pixel(x+8,y+6,0x263c43);}}if(r.at(tx-1,ty)!=tile)line(x,y,x,y+15,phase);if(r.at(tx+1,ty)!=tile)line(x+15,y,x+15,y+15,mix(phase,Ink,.3f));}
  if(tile==TileKind::Breakable){line(x+2,y+2,x+8,y+7,0xa28e79);line(x+8,y+7,x+5,y+14,0x9a836d);line(x+8,y+7,x+14,y+10,0x9a836d);pixel(x+9,y+4,Gold);}
 }
 // Offset, fractured inclusions cross tile boundaries. Their clipped faces
 // add geological scale without introducing another visible block grid.
 const bool built=biome==3||biome==5||biome==7||biome==9||biome==11;
 for(int gy=std::max(0,(cy-34)/61);gy<=(cy+height+34)/61;gy++)for(int gx=std::max(0,(cx-46)/95);gx<=(cx+width+46)/95;gx++){
  unsigned seed=hash(gx+47,gy+113);int wx=gx*95+int(seed%53)+8,wy=gy*61+int((seed>>7)%37)+10;
  if((built&&wy<416)||r.at(wx/16,wy/16)!=TileKind::Stone)continue;
  int rx=16+int((seed>>13)%20),ry=7+int((seed>>19)%8),slope=int((seed>>23)%5)-2;
  uint32_t face=(seed&1)?mix(stone,0x26302b,.55f):mix(stone,0x93826b,.36f);
  if(biome==10)face=mix(face,0x304b41,.3f);
  if(biome==11)face=mix(face,0xb2b4a0,.16f);
  for(int yy=-ry;yy<=ry;yy++){
   int cut=std::max(0,std::abs(yy)-ry/3)*rx/(ry+2),left=-rx+cut+int(hash(seed,yy+ry)%3),right=rx-cut;
   for(int xx=left;xx<=right;xx++){
    int worldX=wx+xx,worldY=wy+yy+xx*slope/12,sx=worldX-cx,sy=worldY-cy;
    if(sx<0||sy<0||sx>=width||sy>=height||r.at(worldX/16,worldY/16)!=TileKind::Stone)continue;
    bool upper=yy==-ry||xx==left;float opacity=upper?.24f:.30f+float(hash(worldX,worldY)%7)*.012f;
    uint32_t tint=upper?normalEdge:yy>ry-2?mix(face,Ink,.2f):face;
    blendAt(size_t(sy)*width+sx,tint,opacity);
    if((seed%3)==0&&yy==((xx+rx)/9)%3-1&&xx>-rx+5&&xx<rx-6)blendAt(size_t(sy)*width+sx,0x17242a,.24f);
   }
  }
 }
 for(const Object&o:r.objects){int x=int(o.x)-cx,y=int(o.y)-cy;if(x<-60||x>width+60||y<-80||y>height+80)continue;bool collected=o.id>=0&&o.id<int(g.save.collected.size())&&g.save.collected[o.id];float bob=std::sin(g.time*2+o.id)*2;int yy=y-int(bob);
  if(o.kind==ObjectKind::Door){uint32_t c=o.requirement?Violet:Teal;glow(x,y-20,35,c,.12f);rect(x-12,y-27,24,27,0x08131d);circle(x,y-26,12,0x08131d);for(int k=-1;k<=1;k++){line(x-15+k,y-2,x-15+k,y-26,0x465964);line(x+15+k,y-2,x+15+k,y-26,0x465964);}for(int i=0;i<19;i++){float a=i*3.14159f/18;pixel(x+int(15*std::cos(a)),y-26-int(15*std::sin(a)),0x7e8f94);}rect(x-17,y,34,3,0x4d5d65);for(int i=0;i<6;i++){int py=y-5-i*5;line(x-7+i%2,py,x+7-i%2,py,mix(0x132936,c,.2f+.15f*std::sin(g.time*2+i)));}diamond(*this,x,y-31,2,c);}
  else if(o.kind==ObjectKind::Forge){glow(x,y-18,61,0xf8ac55,.25f);rect(x-19,y-2,38,4,0x29333d);rect(x-15,y-8,30,6,0x414750);rect(x-12,y-16,24,8,0x313943);rect(x-14,y-19,28,4,0x8d8978);rect(x-11,y-18,22,1,Gold);rect(x-3,y-11,6,8,0x1e2630);for(int i=0;i<9;i++){int xx=x-9+i*2,h=8+int((std::sin(g.time*5+i*2)+1)*4);rect(xx,y-19-h,2,h,mix(0xdf6a45,0xffdb8b,i%3*.3f));}diamond(*this,x,yy-37,5,Gold);diamond(*this,x,yy-37,2,0xfff0be);for(int s:{-1,1}){line(x+s*21,y-8,x+s*24,y-36,0x46505b);line(x+s*24,y-36,x+s*16,y-48,0x46505b);pixel(x+s*16,y-48,Gold);}bool lit=o.id>=0&&o.id<int(g.save.checkpoints.size())&&g.save.checkpoints[o.id];bool current=g.save.checkpointRoom==g.roomId&&std::abs(g.save.checkpointX-o.x)<12&&std::abs(g.save.checkpointY-o.y)<12;if(lit){line(x-18,y+3,x+18,y+3,Gold);for(int i=0;i<3;i++)pixel(x-6+i*6,y-9,0xf5d7a1);}if(current){circle(x+23,y-44,7,0x273f43);diamond(*this,x+23,y-44,4,Gold);diamond(*this,x+23,y-44,2,0xffe6af);glow(x,y-20,77,0xf5be76,.11f);} }
  else if(o.kind==ObjectKind::Memory){if(collected)continue;glow(x,yy-13,29,Teal,.16f);diamond(*this,x,yy-13,4,0x4e8e9d);diamond(*this,x,yy-14,2,0xbceee3);line(x-5,yy-8,x-8,yy-3,0x588888);line(x+4,yy-8,x+7,yy-4,0x588888);}
  else if(o.kind==ObjectKind::Reliquary){rect(x-10,y-10,20,10,0x37404a);rect(x-9,y-13,18,4,collected?0x46525c:0x7e5c4a);rect(x-8,y-11,16,2,collected?0x44555a:Gold);rect(x-2,y-10,4,5,collected?0x697379:0xe8c381);rect(x-11,y-1,22,2,0x718078);if(!collected){glow(x,y-10,25,Gold,.11f);pixel(x+6,y-17-int(bob),Gold);}}
  else if(o.kind==ObjectKind::BodyShrine||o.kind==ObjectKind::SoulShrine){uint32_t c=o.kind==ObjectKind::BodyShrine?Violet:Teal;rect(x-13,y-3,26,3,0x59636c);rect(x-7,y-8,14,5,0x34414c);if(!collected){glow(x,yy-22,32,c,.23f);diamond(*this,x,yy-22,7,mix(c,Ink,.5f));diamond(*this,x,yy-23,4,c);for(int a=0;a<4;a++){float angle=g.time+a*1.5708f;pixel(x+int(std::cos(angle)*12),yy-22+int(std::sin(angle)*12),c);}}else diamond(*this,x,y-13,3,0x58626d);}
  else if(o.kind==ObjectKind::Seal){rect(x-12,y-36,24,36,0x282536);line(x-12,y-36,x+12,y-36,Gold);for(int i=0;i<3;i++)diamond(*this,x+(i-1)*7,y-23,2,g.save.bosses[i]?Gold:0x64546b);rect(x-3,y-15,6,9,Violet);}
  else if(o.kind==ObjectKind::Sign){rect(x-1,y-14,2,14,0x6c6263);rect(x-9,y-24,18,11,0x293c45);rect(x-8,y-23,16,1,0x79897c);line(x-5,y-20,x+5,y-20,0x82978e);line(x-5,y-17,x+2,y-17,0x82978e);}
  else if(o.kind==ObjectKind::Npc){glow(x,y-20,27,0xc4a87f,.065f);npcSprite(*this,x,y,o.id,g.time);rect(x-5,yy-45,11,8,0x243842);line(x-4,yy-45,x+4,yy-45,0xa5b7aa);for(int i=-1;i<=1;i++)pixel(x+i*3,yy-42,Gold);pixel(x-2,yy-36,0x7a938f);}
  else if(o.kind==ObjectKind::Resonator){bool correctRealm=o.id==0?!g.spirit:g.spirit;bool lit=o.id>=0&&o.id<2&&g.save.storyFlags[13+o.id];uint32_t core=o.id==0?0xedbc73:0x83d8dc;uint32_t metal=correctRealm?0x9b8967:0x5e6461;rect(x-16,y-4,33,4,0x566263);rect(x-10,y-9,21,5,0x3f4e55);rect(x-3,y-24,7,17,metal);for(int ring:{13,18})for(int k=0;k<70;k++){float a=k*6.283185f/70;pixel(x+int(std::cos(a)*ring),y-29+int(std::sin(a)*ring),metal);}for(int k=0;k<6;k++){float a=k*1.0472f+g.time*(lit?.4f:.12f);diamond(*this,x+int(std::cos(a)*18),y-29+int(std::sin(a)*18),1,lit?core:metal);}line(x-20,y-23,x+20,y-35,metal);line(x-14,y-44,x+14,y-14,metal);glow(x,y-29,lit?38:24,core,lit?.22f:correctRealm?.09f:.025f);diamond(*this,x,y-29,7,correctRealm||lit?mix(core,0x1b313a,.3f):0x374851);diamond(*this,x,y-29,3,lit?White:correctRealm?core:0x596e72);if(lit){rect(x-7,y-8,3,2,core);rect(x+5,y-8,3,2,core);}}
 }
}

void Renderer::playerSprite(int x,int y,Body b,int facing,float t,bool moving,bool spirit){
 const int f=facing;int stride=moving?int(std::sin(t*16)*3):0,bob=moving?int(std::abs(std::sin(t*16))):0;
 uint32_t bone=0xd6cbb2,bronze=0x9b8060,soot=0x202a2c,rag=0x51444b,edge=0x8c7273;
 if(spirit){rag=0x52475e;edge=0x96829d;}if(b==Body::Revenant){rag=0x3e4149;edge=0x82756b;}if(b==Body::Eel){rag=0x526768;edge=0x99aaa0;}
 // Asymmetric, fraying wings are relics of a dead insect rather than a familiar.
 if(b==Body::Moth){int flap=int(std::sin(t*11)*3);for(int side:{-1,1}){int reach=side<0?20:16;for(int i=0;i<17;i++){int width=std::max(1,reach-std::abs(i-4));int xx=x+side*(5+i/8),yy=y-23+i;line(xx,yy,x+side*(width+flap),yy-4,0x433f46);}line(x-5,y-19,x-21-flap,y-27,0x9a8778);line(x+4,y-18,x+17+flap,y-24,0x928574);line(x-5,y-16,x-17,y-8,0x766c63);line(x+5,y-15,x+14,y-7,0x766c63);for(int k=0;k<5;k++){line(x-8-k*2,y-21+k,x-18-k%3,y-17+k*2,0x6d615b);pixel(x+10+k,y-22+k,0xb5a18b);}rect(x-18,y-13,4,5,0x101e26);rect(x+14,y-15,3,6,0x101e26);}rag=0x5a4d4d;edge=0x9e8778;}
 // Ragged cloak follows the walk cycle and direction; layered hems preserve a strong outline.
 for(int i=0;i<16;i++){int flutter=int(std::sin(t*7-i*.3f)*(moving?2.4f:.8f));int left=x-6-f*(3+i/5)+flutter;rect(left,y-20+i-bob,11+i/4,1,i%5==0?edge:rag);}
 for(int i=0;i<4;i++)line(x-7-f*3+i*4,y-9-bob,x-8-f*5+i*4,y-2+(i%2)*2,0x302b34);
 rect(x-6+stride,y-6,5,6,0x16222b);rect(x+1-stride,y-6,5,6,0x16222b);rect(x-6+stride,y-2,6,2,0x677675);rect(x+1-stride,y-2,6,2,0x677675);
 rect(x-5,y-20-bob,11,13,soot);rect(x-4,y-19-bob,9,9,0x58636a);line(x-4,y-18-bob,x+4,y-14-bob,bronze);line(x+4,y-18-bob,x-4,y-14-bob,bronze);rect(x-4,y-12-bob,9,3,0x75604c);rect(x-1,y-12-bob,3,3,0xc6aa76);
 rect(x-f*8-1,y-20-bob,6,5,0x26353c);line(x-f*7,y-20-bob,x-f*3,y-20-bob,bronze);rect(x+f*6-1,y-17-bob,4,7,0x76654e);rect(x+f*6-1,y-12-bob,4,3,0xb9aa89);rect(x+f*7-1,y-9-bob,3,3,bone);
 rect(x-5,y-28-bob,11,10,0x17252d);rect(x-4,y-29-bob,8,2,0x8a9994);rect(x-f*5,y-27-bob,3,8,0x8a9994);rect(x-3,y-27-bob,8,8,bone);rect(x-2,y-28-bob,6,1,0xf0dfbc);rect(x+f,y-24-bob,2,2,0x1b303b);pixel(x+f*4,y-25-bob,0x9b9a83);line(x-1,y-21-bob,x+2,y-20-bob,0x7c7769);
 if(b==Body::Revenant){rect(x-4,y-27-bob,9,8,0x3f454c);rect(x-3,y-26-bob,7,6,0x0c1b25);pixel(x-1,y-24-bob,0xa0d7ca);pixel(x+3,y-24-bob,0xa0d7ca);rect(x-5,y-29-bob,11,2,0x9d8266);line(x-5,y-28-bob,x-7,y-32-bob,0x9d8266);line(x+5,y-28-bob,x+7,y-31-bob,0x9d8266);for(int i=0;i<3;i++)line(x-3,y-18+i*3-bob,x+3,y-17+i*3-bob,0xb0b6a4);for(int i=0;i<3;i++)pixel(x-8+i*5,y+int(std::sin(t*3+i)*3),0x6e9d9c);}
 else if(b==Body::Eel){rect(x-4,y-27-bob,9,8,0xc4cebd);rect(x-3,y-29-bob,7,3,0x98b7ac);for(int side:{-1,1}){line(x+side*5,y-25-bob,x+side*9,y-28-bob,0x879e98);line(x+side*5,y-23-bob,x+side*10,y-24-bob,0x718e89);line(x+side*5,y-21-bob,x+side*8,y-20-bob,0x718e89);}rect(x+f,y-25-bob,2,1,0x263d45);for(int i=0;i<3;i++)line(x-f*3,y-18+i*3-bob,x+f*2,y-17+i*3-bob,0xb3c3b5);for(int i=0;i<12;i++)rect(x-f*(4+i),y-3+int(std::sin(t*6-i*.6f)*2),2,2,0x7d9b8d);}
 else{rect(x-6,y-20-bob,12,2,0xa07568);for(int i=0;i<8;i++)line(x-f*(5+i),y-18-bob+int(std::sin(t*7-i*.4f)),x-f*(5+i),y-16-bob+int(std::sin(t*7-i*.4f)),i<4?0x9b6b60:0x69515a);}
}

void Renderer::enemySprite(int x,int y,const Enemy&e,float t){
 if(e.dead)return;
 int f=e.facing,bob=int(std::sin(t*4+e.id));uint32_t bone=e.hitFlash>0?0xf4ebd5:0xb0aa93,iron=e.hitFlash>0?0xc5d5cc:0x585752,rust=0x8b6c52,rag=0x493b43;
 auto skull=[&](int xx,int yy,int size=1){rect(xx-3*size,yy-5*size,7*size,7*size,bone);rect(xx-2*size,yy-3*size,2*size,2*size,0x19262d);rect(xx+2*size,yy-3*size,size,2*size,0x19262d);pixel(xx,yy,0x4b4a43);line(xx-size,yy+size,xx+2*size,yy+size,0x585b52);};
 if(e.kind>=10){
  int v=e.kind-10;
  if(v==0){ // A bronze bell riveted to the charred remains of its keeper.
   for(int i=0;i<32;i++)rect(x-13-i/5,y-39+i,26+i*2/5,1,i%6==0?0x8f765b:iron);
   rect(x-22,y-12,44,5,0x2d3136);line(x-20,y-12,x+20,y-12,0xb4976c);
   rect(x-13,y-8,9,8,0x3a3e40);rect(x+5,y-8,9,8,0x3a3e40);line(x-13,y-1,x-3,y-1,0x9a8b70);line(x+5,y-1,x+15,y-1,0x9a8b70);
   rect(x-24,y-38,11,16,0x323c42);rect(x+14,y-38,11,16,0x323c42);for(int s:{-1,1}){line(x+s*14,y-37,x+s*23,y-33,rust);line(x+s*17,y-34,x+s*23,y-32,0xb39b70);for(int i=0;i<3;i++)pixel(x+s*19,y-28+i*3,0x99856b);}
   rect(x-9,y-53,19,15,0x292d32);rect(x-7,y-51,15,12,0x73644f);rect(x-8,y-49,17,2,0xa5916d);rect(x-6,y-45,13,3,0x131c23);for(int i=-4;i<6;i+=4)rect(x+i,y-45,2,1,0xe9b16e);rect(x-2,y-55,5,3,0x9a8865);
   for(int i=0;i<3;i++){line(x-8+i*8,y-36,x-6+i*7,y-15,0x282f36);pixel(x-7+i*8,y-28,0xd2b27f);}line(x-4,y-35,x+3,y-22,0xc6a270);
   int wx=x+f*29;line(wx,y-48,wx,y+1,0x9b8665);line(wx+1,y-48,wx+1,y+1,0x5e5147);rect(wx-12,y-45,24,14,0x333b40);rect(wx-10,y-45,20,3,0x9b815e);rect(wx-8,y-41,16,7,0x5a5a51);for(int a=-7;a<8;a+=7)pixel(wx+a,y-38,0xc6a67b);
  }else if(v==1){ // A funeral casket carried by a choir of empty masks.
   rect(x-14,y-50,29,42,0x1b252f);rect(x-12,y-49,25,39,0x544751);line(x-12,y-49,x+12,y-49,0x9b8b77);line(x-12,y-49,x-12,y-10,0x7f716b);line(x+12,y-49,x+12,y-10,0x7f716b);
   for(int i=0;i<38;i++)rect(x-19-i/7,y-39+i,39+i*2/7,1,i%8==0?0x7e717b:0x393340);
   for(int i=0;i<5;i++)line(x-18+i*9,y-34,x-23+i*11,y-3,0x5f5363);
   skull(x-7,y-47);skull(x+7,y-44);skull(x,y-34);rect(x-5,y-30,11,2,0x9a897c);
   for(int s:{-1,1}){line(x+s*17,y-32,x+s*29,y-23,bone);line(x+s*29,y-23,x+s*32,y-37,bone);line(x+s*32,y-37,x+s*36,y-39,bone);line(x+s*28,y-23,x+s*31,y-18,0x6d6661);diamond(*this,x+s*32,y-43-int(std::sin(t*3)*2),3,0xb3ced0);line(x+s*12,y-50,x+s*19,y-61,0x887a6a);}
   rect(x-1,y-22,3,12,0xa78b77);diamond(*this,x,y-26,3,0x91bbb9);
  }else{ // The sovereign's regalia hangs from a ribcage and a splintered antler crown.
   for(int i=0;i<40;i++)rect(x-11-i/3,y-40+i,23+i*2/3,1,i%9==0?0x7c5963:0x412f3d);
   for(int a=0;a<6;a++)line(x-10+a*4,y-29,x-23+a*9,y-1,0x624351);
   rect(x-8,y-41,17,27,0x1a242c);for(int a=0;a<5;a++){line(x-6,y-37+a*4,x-1,y-35+a*4,bone);line(x+6,y-37+a*4,x+1,y-35+a*4,bone);}line(x,y-40,x,y-14,0x8f917e);
   skull(x,y-48,1);rect(x-5,y-58,11,7,0x8a7757);rect(x-7,y-55,15,3,0xc0a572);
   for(int s:{-1,1}){line(x+s*5,y-56,x+s*15,y-67,0xa58b63);line(x+s*14,y-66,x+s*20,y-67,0xa58b63);line(x+s*10,y-61,x+s*10,y-69,0xa58b63);line(x+s*6,y-58,x+s*4,y-67,0xc2ac7c);line(x+s*10,y-34,x+s*20,y-20,bone);}
   int sx=x+f*26;line(sx,y-38,sx,y+1,0xa69d7e);line(sx-5,y-31,sx+5,y-31,Gold);rect(sx-1,y-39,3,5,0xd3c3a2);diamond(*this,x,y-21,3,0xc79c6e);
  }
  if(e.phase){glow(x,y-26,42,0xb36e5f,.15f);for(int side:{-1,1})line(x+side*28,y-34,x+side*33,y-40,0xe1b194);}return;
 }
 if(e.kind==2){ // Stitched bone moth: ribs and holes, not a colorful bat.
  int flap=int(std::sin(t*12)*4);for(int side:{-1,1}){for(int i=0;i<10;i++)line(x+side*4,y-15+i/2,x+side*(18-i),y-23+i+flap,0x4d454c);line(x+side*3,y-15,x+side*19,y-23+flap,0x9b927e);line(x+side*5,y-13,x+side*14,y-11+flap,0x9b927e);line(x+side*10,y-18+flap,x+side*9,y-11+flap,0x736f64);rect(x+side*12-1,y-17+flap,3,3,0x12212a);}rect(x-3,y-20,7,11,0x6b695f);for(int i=0;i<4;i++)line(x-3,y-18+i*2,x+3,y-18+i*2,bone);skull(x,y-20);line(x-2,y-25,x-5,y-29,0x8d8f80);line(x+2,y-25,x+5,y-29,0x8d8f80);return;
 }
 if(e.kind==3){ // An ossuary assembled around a living root mass.
  rect(x-13,y-28,27,23,0x30372f);circle(x,y-22,13,0x50594a);rect(x-14,y-24,28,15,0x5a5c4a);for(int i=0;i<4;i++){line(x-12+i*8,y-29,x-15+i*10,y-8,0x887c62);line(x-9+i*6,y-22,x-12+i*8,y-3,0x343b32);}rect(x-10,y-7,7,7,0x4e5548);rect(x+5,y-7,7,7,0x4e5548);skull(x-6,y-29);skull(x+5,y-32);skull(x+3,y-21);line(x-12,y-27,x-17,y-35,0x7b795d);line(x+10,y-28,x+17,y-33,0x7b795d);line(x-15,y-19,x-18,y-6,0x7b795d);return;
 }
 int stride=int(std::sin(t*7+e.id)*2);
 if(e.kind==1){for(int i=0;i<22;i++)rect(x-5-i/4,y-25+i,11+i/2,1,i%7==0?0x6b5a62:rag);rect(x-6,y-31,13,12,0x36313c);rect(x-4,y-29,9,8,0x0d1d27);rect(x-3,y-29,7,1,0x9b927f);pixel(x-1,y-26,0x779ba1);pixel(x+3,y-26,0x779ba1);line(x-5,y-21,x-9,y-13,bone);line(x+5,y-21,x+10,y-15,bone);int sx=x+f*13;line(sx,y-28,sx,y-1,0x9c8b70);skull(sx,y-29);for(int i=0;i<14;i+=3)pixel(sx+f*6,y-19+i,0x94917e);rect(sx+f*6-3,y-6,7,4,0x887059);pixel(sx+f*6,y-7,0xc2a27b);}
 else {rect(x-6,y-21+bob,13,16,rag);rect(x-4,y-20+bob,9,12,0x232d30);for(int i=0;i<3;i++){line(x-4,y-19+i*3+bob,x+4,y-18+i*3+bob,bone);}rect(x-7+stride,y-6,5,6,0x313737);rect(x+2-stride,y-6,5,6,0x313737);skull(x,y-26+bob);rect(x-5,y-30+bob,11,2,0x60534b);line(x-5,y-21,x-9,y-12,bone);line(x+5,y-21,x+9,y-12,bone);line(x+f*8,y-11,x+f*16,y-5,0x8d8c79);line(x+f*16,y-5,x+f*21,y-17,0x939d91);pixel(x+f*22,y-18,0xc8cbb3);}
}

void Renderer::actors(const Game&g){
 int cx=int(g.cameraX),cy=int(g.cameraY);for(const Enemy&e:g.enemies){if(e.dead)continue;int x=int(e.x)-cx,y=int(e.y)-cy;if(x<-80||x>width+80||y<-80||y>height+80)continue;rect(x-(e.kind>=10?20:8),y-1,e.kind>=10?40:16,3,0x14222a);enemySprite(x,y,e,g.time);if(e.kind<10&&e.hp<e.maxHp)meter(*this,x-12,y-(e.kind==3?40:31),24,4,e.hp/e.maxHp,0xb7838b);if(e.statusTime>0){uint32_t c=e.status==1?0xe49c65:e.status==2?0xb39ae4:0x91d9e2;for(int i=0;i<3;i++){int px=x+int(std::sin(g.time*6+i*2)*10),py=y-8-i*7;pixel(px,py,c);pixel(px,py-1,c);}}}
 const Player&p=g.player;int px=int(p.x)-cx,py=int(p.y)-cy;glow(px,py-14,38,g.spirit?0xa38bd9:0x93c6ba,.1f);if(p.dashTime>0){for(int i=3;i>=1;i--){int xx=px-p.facing*i*9;blend(xx-5,py-22,11,22,g.spirit?Violet:Teal,.16f*(4-i));}}rect(px-7,py,14,2,0x102029);bool showPlayer=p.invuln<=0||int(g.time*25)%2==0;if(showPlayer){playerSprite(px,py,p.body,p.facing,g.time,std::abs(p.vx)>10&&p.grounded,g.spirit);if(!p.grounded){line(px-5,py-5,px-8,py-2,0x6b7c7c);line(px+3,py-6,px+7,py-4,0x6b7c7c);}weaponSprite(*this,px+p.facing*8,py-11,p.weapon,p.facing,p.attackAnim>0);}
 if(p.attackAnim>0){int reach=p.weapon==Weapon::Bellglaive?51:29;for(int side:{1,-1}){if(side<0&&p.weapon!=Weapon::ThreadSickle)continue;for(int i=0;i<22;i++){float a=-1.3f+i*.115f;int xx=px+p.facing*side*int(std::cos(a)*reach),yy=py-12+int(std::sin(a)*23);rect(xx,yy,2,2,i%3==0?0xf5efd4:0x9ee0c8);if(i>5&&i<18)pixel(xx-p.facing*side*2,yy,0x3f8a84);}}glow(px+p.facing*20,py-12,22,Teal,.14f);}
 for(const Projectile&p:g.projectiles){int x=int(p.x)-cx,y=int(p.y)-cy;uint32_t c=p.element==0?0xf7ad70:p.element==1?0xb9affb:0x98dfea;if(p.hostile)c=mix(c,0xe78491,.4f);glow(x,y,13,c,.25f);int r=std::max(2,int(p.radius));diamond(*this,x,y,r,c);diamond(*this,x,y,std::max(1,r-2),0xfff1d6);int tail=p.vx<0?1:-1;for(int i=1;i<4;i++)line(x+tail*i*4,y-1,x+tail*i*4,y+1,mix(c,0x233745,i*.2f));}
 for(const Particle&p:g.particles){float a=p.maxLife>0?p.life/p.maxLife:1;int x=int(p.x)-cx,y=int(p.y)-cy;if(a>.2f)rect(x,y,p.size,p.size,p.color);else pixel(x,y,mix(p.color,Ink,.5f));}
 for(const FloatText&t:g.floatTexts){int x=int(t.x)-cx-textWidth(t.text)/2,y=int(t.y)-cy;text(x+1,y+1,t.text,Ink);text(x,y,t.text,t.color);}
}

void Renderer::hud(const Game&g){
 const Player&p=g.player;blend(0,0,640,43,0x07101a,.86f);line(0,42,639,42,0x28404a);diamond(*this,16,16,6,0x827460);diamond(*this,16,16,3,Gold);text(30,language==Language::Chinese?5:9,"VITALITY",0xb5c5c5);meter(*this,30,20,126,9,p.hp/p.maxHp,0xc28283);text(164,21,std::to_string(std::max(0,int(p.hp)))+"/"+std::to_string(int(p.maxHp)),0xa9bcba);text(231,language==Language::Chinese?5:9,"SOUL",0xb5c5c5);meter(*this,231,20,99,9,p.energy/p.maxEnergy,g.spirit?Violet:Teal);
 for(int i=0;i<3;i++){rect(343+i*10,20,6,8,i<p.flasks?0xa8cbb7:0x293e47);rect(345+i*10,17,2,3,i<p.flasks?0xd8e2c4:0x334b52);pixel(345+i*10,22,0xe0edce);}text(343,8,"R",Muted);diamond(*this,396,24,3,Gold);text(405,21,std::to_string(g.save.shards),Gold);std::string realm=g.spirit?"SPIRIT REALM":"MATERIAL REALM";text(640-textWidth(realm)-15,9,realm,g.spirit?Violet:Teal);text(640-textWidth("Q  REVEAL THE OTHER PATH")-15,24,"Q  REVEAL THE OTHER PATH",0x738b96);
 if(g.roomId!=0){int remaining=0;for(const auto&e:g.enemies)if(!e.dead)remaining++;std::string status=g.cleared(g.roomId)?localized("SIDE CHAMBER CLEARED"):localized("FOES REMAINING: ")+std::to_string(remaining);int w=textWidth(status);blend(624-w,49,w+8,20,Ink,.82f);text(628-w,53,status,g.cleared(g.roomId)?Teal:Muted);}
 blend(0,336,640,24,0x07101a,.94f);line(0,335,639,335,0x31444a);text(12,344,bodyName(p.body),Gold);int labelX=12+textWidth(bodyName(p.body))+12;line(labelX-5,342,labelX-5,352,0x526066);text(labelX,344,soulName(p.soul),Teal);text(166,344,weaponName(p.weapon),0xa8aaa0);text(320,344,"J STRIKE  K SOUL  V QUESTS  M MAP",Muted);
 bool hasBoss=false;for(const Enemy&e:g.enemies)if(e.kind>=10&&!e.dead&&std::abs(e.x-p.x)<570){hasBoss=true;std::string name=e.kind==10?"THE CINDER WARDEN":e.kind==11?"THE VEILED CHOIR":"THE HOLLOW SOVEREIGN";if(e.phase>0)name+=" / EXPOSED";else if(e.enraged)name+=" / UNBOUND";int w=310;blend(153,49,334,28,Ink,.76f);text((640-textWidth(name))/2,language==Language::Chinese?50:52,name,e.phase>0?Gold:0xddb8ab);meter(*this,(640-w)/2,64,w,7,e.hp/e.maxHp,e.phase>0?Gold:e.enraged?0xbf6571:0xb47887);break;}
 if(g.roomBanner>0&&!hasBoss){std::string name=g.regionName();int scale=language==Language::Chinese?1:2,w=textWidth(name,scale);blend((640-w)/2-20,65,w+40,40,Ink,.6f);centered(71,name,White,scale);centered(91,g.regionSubtitle(),Muted);line(278,105,362,105,0x8e8370);diamond(*this,320,105,2,Gold);}
 else if(!hasBoss){
  auto quests=questEntries(g);QuestView main;for(const auto&q:quests)if(q.main&&q.state!=QuestState::Completed){main=q;break;}QuestView tracked=trackedQuest(g);
  if(main.id<0){blend(8,48,260,22,Ink,.8f);text(18,53,"EXPLORE THE FORGOTTEN PATHS",Gold);}
  int y=49;
  auto goal=[&](const QuestView&q,bool primary){int count=std::min(2,int(wrapped(*this,268,q.objective).size())),h=22+count*14;blend(8,y,292,h,Ink,.82f);diamond(*this,17,y+9,2,primary?Gold:Teal);text(26,y+3,primary?"MAIN JOURNEY":"SIDE STORIES",primary?Gold:Teal);if(primary)text(278-textWidth("V  QUESTS"),y+3,"V  QUESTS",Muted);wrapLines(*this,18,y+21,268,q.objective,0xc0c8b5,2);y+=h+3;};
  if(main.id>=0)goal(main,true);
  if(tracked.id>=0&&tracked.id!=main.id&&tracked.state!=QuestState::Completed)goal(tracked,false);
 }
 if(g.nearObject>=0&&g.nearObject<int(g.room().objects.size())&&g.mode==Mode::Playing){const Object&o=g.room().objects[g.nearObject];std::string s="[ E ]  "+o.label;int w=textWidth(s);int x=std::clamp(int((o.x-g.cameraX)*UiW/ScreenW)-w/2,8,632-w),y=std::clamp(int((o.y-g.cameraY)*UiH/ScreenH)-62,82,293);blend(x-6,y-4,w+12,language==Language::Chinese?19:15,Ink,.9f);text(x,y,s,Gold);}
 if(g.messageTime>0&&!g.message.empty()){int width=std::min(560,std::max(240,textWidth(g.message))),step=hasCjk(localized(g.message))?14:11,lines=int(wrapped(*this,width-24,g.message).size());int h=18+lines*step,y=328-h;panel((640-width)/2,y,width,h);wrap(*this,(640-width)/2+12,y+10,width-24,g.message,0xd6ddca,step);}
 if(g.questNoticeTime>0&&!g.questNotice.empty()){int w=std::min(590,std::max(260,textWidth(g.questNotice)+24));int h=16+std::min(3,int(wrapped(*this,w-24,g.questNotice).size()))*14;panel((640-w)/2,156,w,h);wrapLines(*this,(640-w)/2+12,164,w-24,g.questNotice,Teal,3);}
 else if(g.toastTime>0&&!g.toast.empty()){int w=std::min(600,textWidth(g.toast)+24);blend((640-w)/2,157,w,29,Ink,.9f);wrap(*this,(640-w)/2+12,164,w-24,g.toast,Gold,11);}
 if(g.muted)text(576,323,"MUTED",Muted);
 if(g.debug){text(8,304,"ROOM "+std::to_string(g.roomId)+" POS "+std::to_string(int(p.x))+","+std::to_string(int(p.y)),White);}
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
 text(271,216,"DESTINATION",Muted);text(575-textWidth(clipped(*this,destination,190)),216,clipped(*this,destination,190),Teal);
 text(271,237,"REWARD",Muted);wrapLines(*this,271,253,304,q.reward,0xd3c5a5,2);
 bool tracked=g.save.trackedQuest==q.id;rect(271,282,304,28,tracked?0x28453f:0x3a4237);std::string action=tracked?"CURRENTLY TRACKED":"TRACK THIS QUEST";text(423-textWidth(action)/2,290,action,tracked?Teal:Gold);
 centered(343,"CLICK / ARROWS TO CHOOSE  ENTER TO TRACK",Muted);
}

void Renderer::mapOverlay(const Game&g){
 panel(40,43,560,276,"THE LONG ROAD");closeButton(*this,574,51);text(391,57,"EMBERS "+std::to_string(g.bossCount())+" / 3",Gold);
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
   for(int ty=0;ty<r.h;ty++){auto tile=r.at(tx,ty);if(tile==TileKind::Air||tile==TileKind::Oil)continue;uint32_t c=colors[std::clamp(biome,0,12)];
    if(tile==TileKind::Water)c=0x3a7580;else if(tile==TileKind::Material)c=0xd6a263;else if(tile==TileKind::Spirit)c=0x5caebf;else if(tile==TileKind::Thorns)c=0x936d73;
    else if(tile==TileKind::WardenGate||tile==TileKind::ChoirGate||tile==TileKind::CrownGate){if(!g.tileSolid(tile,g.spirit))continue;c=0xc0918b;}
    else c=mix(c,0x132b31,float(ty)/r.h*.35f);
    int yy=b.y+ty*b.h/r.h,th=std::max(1,(ty+1)*b.h/r.h-ty*b.h/r.h);rect(xx,yy,tw,th,c);
   }
  }
  line(b.x,b.y+b.h,b.x+b.w-1,b.y+b.h,0x365252);
 };
 drawTerrain(mainland,boxes[0]);
 for(const auto&d:mainland.districts){int left=mapX+int(float(d.x)*mapW/(mainland.w*Tile)),right=mapX+int(float(d.x+d.width)*mapW/(mainland.w*Tile)),center=(left+right)/2;bool seen=visited(d.sourceRoom),current=g.roomId==0&&g.regionId()==d.sourceRoom;line(left,mapY-5,right-2,mapY-5,current?Gold:0x324a50);std::string name=seen?localized(d.name):"???";if(language==Language::English&&name.rfind("THE ",0)==0)name=name.substr(4);auto lines=wrapped(*this,std::max(38,right-left-3),name);int yy=80;for(size_t i=0;i<lines.size()&&i<3;i++){text(center-textWidth(lines[i])/2,yy,lines[i],current?Gold:seen?Muted:0x465e68);yy+=hasCjk(lines[i])?14:10;}}
 std::vector<const Object*> entrances;for(const auto&o:mainland.objects)if(o.kind==ObjectKind::Door&&o.targetRoom>0&&o.targetRoom<int(g.rooms.size())&&g.rooms[o.targetRoom].playable){bool duplicate=false;for(auto existing:entrances)if(existing->targetRoom==o.targetRoom)duplicate=true;if(!duplicate)entrances.push_back(&o);}
 std::sort(entrances.begin(),entrances.end(),[](const Object*a,const Object*b){return a->x<b->x;});
 for(size_t i=0;i<entrances.size()&&i<4;i++){
  const Object&entry=*entrances[i];const Room&side=g.rooms[entry.targetRoom];int xx=59+int(i)*133;MapBox box{side.id,xx,240,123,24};boxes.push_back(box);bool seen=visited(side.id);
  if(seen){int from=mapX+int(entry.x*mapW/(mainland.w*Tile)),to=xx+61;line(from,mapY+mapH+2,from,228,0x47656b);line(from,228,to,228,0x47656b);line(to,228,to,239,0x47656b);
   for(const auto&exit:side.objects)if(exit.kind==ObjectKind::Door&&exit.requirement==12){int room=exit.targetRoom;float x=exit.targetX,y=exit.targetY;g.resolveLocation(room,x,y);if(room!=0)continue;int dest=mapX+int(x*mapW/(mainland.w*Tile));for(int k=std::min(to+4,dest);k<std::max(to+4,dest);k+=4)line(k,235,k+1,235,0x849267);for(int yy=216;yy<236;yy+=4)line(dest,yy,dest,yy+1,0x849267);line(dest-2,219,dest,216,0xb6bf8c);line(dest+2,219,dest,216,0xb6bf8c);}
  }
  drawTerrain(side,box);if(g.roomId==side.id)line(xx,238,xx+122,238,Gold);std::string name=seen?localized(side.name):"???";if(language==Language::English&&name.rfind("THE ",0)==0)name=name.substr(4);int yy=272;for(const auto&label:wrapped(*this,123,name)){if(yy>287)break;text(xx+61-textWidth(label)/2,yy,label,g.roomId==side.id?Gold:seen?Muted:0x465e68);yy+=hasCjk(label)?14:10;}
 }
 auto marker=[&](int room,float x,float y,int kind){if(room<0)return;g.resolveLocation(room,x,y);for(const auto&b:boxes)if(b.room==room){const Room&r=g.rooms[room];int xx=b.x+int(x*b.w/(r.w*Tile)),yy=b.y+int(y*b.h/(r.h*Tile))-2;if(kind==0){glow(xx,yy,10,Teal,.3f);diamond(*this,xx,yy,3,Teal);pixel(xx,yy,White);}else if(kind==1){rect(xx-3,yy-4,7,7,Ink);rect(xx-2,yy-3,5,5,Gold);pixel(xx,yy-5,Gold);}else if(kind==2){diamond(*this,xx,yy-4,5,Violet);diamond(*this,xx,yy-4,3,Ink);pixel(xx,yy-4,Violet);}else{rect(xx-4,yy-5,9,9,Gold);rect(xx-3,yy-4,7,7,Ink);diamond(*this,xx,yy-1,2,Gold);}break;}};
 for(const auto&b:boxes)for(const auto&o:g.rooms[b.room].objects)if(o.kind==ObjectKind::Forge&&o.id>=0&&o.id<int(g.save.checkpoints.size())&&g.save.checkpoints[o.id])marker(b.room,o.x,o.y,1);
 marker(g.save.checkpointRoom,g.save.checkpointX,g.save.checkpointY,3);QuestView tracked=trackedQuest(g);if(tracked.id>=0&&tracked.state!=QuestState::Completed)marker(tracked.targetRoom,tracked.targetX,tracked.targetY,2);marker(g.roomId,g.player.x,g.player.y,0);
 diamond(*this,63,308,2,Teal);text(71,302,"YOU",Muted);rect(111,305,5,5,Gold);text(123,302,"RESPAWN",Muted);diamond(*this,213,308,3,Violet);text(222,302,"TRACKED GOAL",Muted);rect(350,306,8,3,0xd6a263);text(364,302,"MATERIAL PATH",Muted);rect(466,306,8,3,0x5caebf);text(480,302,"SPIRIT PATH",Muted);centered(337,"M / ESC  RETURN",Gold);
}

void Renderer::overlay(const Game&g){
 if(g.mode==Mode::Playing)return;
 if(g.mode==Mode::Title){
  // A bespoke title composition: the forge is a tiny warm refuge in a cold world.
  for(int y=0;y<360;y++)rect(0,y,640,1,mix(0x080e1b,0x193b40,float(y)/360));
  glow(323,110,155,0x5da7a2,.16f);circle(320,104,53,0x355357);circle(335,91,51,0x11252f);
  for(int layer=0;layer<3;layer++){uint32_t c=layer==0?0x1a333b:layer==1?0x132a34:0x0c1b27;for(int i=0;i<8;i++){int x=i*103-50+layer*21,h=55+int(hash(i,layer)%100),base=300+layer*17;rect(x,base-h,43,h+70,c);for(int j=0;j<25;j++)rect(x+21-(25-j)/2,base-h-j,25-j,1,c);rect(x+20,base-h-39,2,20,c);rect(x+11,base-h+20,5,24,mix(c,0x4b6567,.25f));rect(x+29,base-h+20,5,24,mix(c,0x4b6567,.25f));}}
  for(int i=0;i<60;i++){unsigned h=hash(i,47);int x=int(h%640),y=int((h>>10)%320);pixel(x,y,0x426364);if(i%5==0)pixel(x,y-1,0x597a78);}
  branch(*this,-12,339,-.92f,99,6,0x091722);branch(*this,632,342,-2.06f,91,6,0x091722);rect(0,329,640,31,0x09131e);for(int i=0;i<640;i+=8)rect(i,322+int(hash(i,2)%8),8,14,0x09131e);
  glow(516,294,73,0xe3a767,.26f);rect(497,320,41,5,0x626363);rect(503,310,29,11,0x414955);rect(499,307,37,4,0x96917a);for(int i=0;i<12;i++){int h=9+int((std::sin(g.time*6+i)*.5f+.5f)*13);rect(504+i*2,307-h,2,h,i%3==0?0xf7d99c:0xd89b6c);}diamond(*this,516,272+int(std::sin(g.time*2)*3),5,Gold);playerSprite(480,325,Body::Vessel,1,g.time,false,false);
  centered(40,"A DARK FANTASY OF BODY, SOUL & MEMORY",0x93a9a6);centered(79,"SOULFORGE",0x07121c,hasCjk(localized("SOULFORGE"))?3:5);centered(76,"SOULFORGE",0xdfd5b9,hasCjk(localized("SOULFORGE"))?3:5);centered(119,"F O R G E   W H A T   Y O U   B E C O M E",0x8ea7a4);line(228,146,304,146,0x506765);line(336,146,412,146,0x506765);diamond(*this,320,146,4,Gold);diamond(*this,320,146,1,0xffeac6);
  const char*items[]={"BEGIN A NEW JOURNEY","CONTINUE JOURNEY","THE FORGEMASTER'S JOURNAL","SETTINGS","LEAVE THE FORGE"};for(int i=0;i<5;i++){int y=180+i*23;bool sel=g.selected==i;uint32_t c=i==1&&!g.hasSave?0x50656b:sel?Gold:0x9bb0ae;if(sel){blend(196,y-7,248,21,0x13272e,.93f);line(207,y+11,433,y+11,0x4c5d58);diamond(*this,208,y+3,2,Gold);diamond(*this,432,y+3,2,Gold);}centered(y,items[i],c);}
  centered(307,"CLICK OR ARROWS TO CHOOSE    ENTER TO BEGIN",0x728d91);text(16,344,"SOULFORGE  /  FIRST EMBER",0x557078);text(444,344,"F11 FULLSCREEN   F10 AUDIO",0x557078);return;
 }
 blend(0,0,640,360,0x030811,.79f);rect(0,336,640,24,Ink);
 if(g.mode==Mode::Settings){panel(90,60,460,250,"SETTINGS");closeButton(*this,524,68);const char*labels[]={"LANGUAGE","AUDIO","SCREEN SHAKE","FULLSCREEN","RETURN"};for(int i=0;i<5;i++){int y=108+i*32;bool active=g.selected==i;rect(112,y,416,26,active?0x35423f:0x172932);if(active)diamond(*this,122,y+13,2,Gold);text(138,y+7,labels[i],active?Gold:Muted);std::string value=i==0?(language==Language::Chinese?"中文":"English"):i==1?(g.muted?"OFF":"ON"):i==2?(g.reducedMotion?"OFF":"ON"):i==3?(g.fullscreen?"ON":"OFF"):"";text(508-textWidth(value),y+7,value,Teal);}centered(283,"CLICK / LEFT / RIGHT TO CHANGE",Muted);centered(326,"CLICK / ENTER TO CHOOSE",Gold);return;}
 if(g.mode==Mode::Forge){
  panel(54,48,532,280,"THE SOULFORGE");closeButton(*this,560,56);text(387,61,"SHARDS "+std::to_string(g.save.shards),Gold);const char*tabs[]={"01  VESSEL","02  SOUL","03  LINEAGE","04  ARSENAL"};for(int i=0;i<4;i++){int x=70+i*126;bool sel=g.forgeTab==i;rect(x,84,118,21,sel?0x293d42:0x14242d);text(x+10,91,tabs[i],sel?Gold:Muted);if(sel)line(x,104,x+117,104,Gold);}line(257,118,257,260,0x2b4048);
  if(g.forgeTab==0){const char*desc[]={"A balanced vessel with a swift, invulnerable dodge. Reliable in every realm.","Jump again in midair. Hold jump while falling to glide across gaps.","The dead remember paths that stone has swallowed. Dash through material barriers and survive the veil.","A river spirit made flesh. Swim freely through flooded chambers and breathe beneath the surface."};for(int i=0;i<4;i++){int y=119+i*32;bool sel=g.selected==i;if(sel)rect(70,y,173,27,0x26383e);text(80,y+10,std::string(g.save.bodies[i]?"":"? ")+bodyName(Body(i)),g.save.bodies[i]?(sel?Gold:White):0x5e7580);if(int(g.player.body)==i)diamond(*this,232,y+13,2,Teal);}int s=std::clamp(g.selected,0,3);playerSprite(302,173,Body(s),1,g.time,false,false);text(330,134,bodyName(Body(s)),g.save.bodies[s]?Gold:Muted);text(330,151,g.save.bodies[s]?"VESSEL AVAILABLE":"SEALED MEMORY",g.save.bodies[s]?Teal:Muted);wrap(*this,279,190,275,desc[s],0xb4c5c3);text(279,248,g.save.bodies[s]?"ENTER  EMBODY THIS FORM":"EXPLORE TO FIND THIS BODY",g.save.bodies[s]?Gold:0x718993);}
  else if(g.forgeTab==1){const char*desc[]={"Cast searing embers. Fire ignites oil and burns living targets. Cold enemies suffer thermal shock.","A lightning bolt leaps to a nearby foe. Wet targets take extra damage.","Launch a shard of winter. Chill slows enemies and opens safer attack windows. Fire shatters the cold."};for(int i=0;i<3;i++){int y=123+i*39;bool sel=g.selected==i;if(sel)rect(70,y,173,30,0x26383e);text(81,y+11,std::string(g.save.souls[i]?"":"? ")+soulName(Soul(i)),g.save.souls[i]?(sel?Gold:White):Muted);if(int(g.player.soul)==i)diamond(*this,232,y+15,2,Teal);}int s=std::clamp(g.selected,0,2);uint32_t c=s==0?0xe4a178:s==1?Violet:0x8ccbdc;glow(302,152,24,c,.25f);diamond(*this,302,152,9,c);diamond(*this,302,152,4,White);text(330,139,soulName(Soul(s)),c);text(330,156,g.save.souls[s]?"SOUL AVAILABLE":"SEALED MEMORY",Muted);wrap(*this,279,190,275,desc[s],0xb4c5c3);text(279,248,g.save.souls[s]?"ENTER  FUSE THIS SOUL":"FIND THE ELEMENTAL SHRINES",Gold);}
  else if(g.forgeTab==2){text(74,119,"INHERITED MEMORIES",Teal);const auto&tc=traitCatalog();if(g.save.traits.empty()){wrap(*this,74,142,167,"Your lineage is unwritten. Open reliquaries to inherit a memory.",Muted);}for(size_t i=0;i<g.save.traits.size()&&i<3;i++){int id=g.save.traits[i];if(id<0||id>=int(tc.size()))continue;int y=140+int(i)*37;text(76,y,std::to_string(i+1)+". "+tc[id].name,Gold);wrap(*this,279,128+int(i)*45,274,tc[id].description,0xb4c5c3);}text(279,265,"THREE MEMORIES. ONE BLOODLINE.",0x718993);}
  else {const char*desc[]={"A fragment of the first kiln, honed to remember flesh. A quick, balanced strike for close quarters.","A funeral blade on a keeper's haft. Heavy reach rewards patient spacing and a deliberate hand.","A reaper's thread circles both sides of its bearer. Each struck enemy returns two soul energy."};const char*stats[]={"18 DAMAGE  /  0.31S  /  44 REACH","27 DAMAGE  /  0.48S  /  68 REACH","13 DAMAGE  /  0.23S  /  TWO SIDES"};for(int i=0;i<3;i++){int y=123+i*39;bool sel=g.selected==i;if(sel)rect(70,y,173,30,0x26383e);text(81,y+11,std::string(g.save.weapons[i]?"":"? ")+weaponName(Weapon(i)),g.save.weapons[i]?(sel?Gold:White):Muted);if(int(g.player.weapon)==i)diamond(*this,232,y+15,2,Teal);}int s=std::clamp(g.selected,0,2);glow(302,151,29,Gold,.1f);weaponSprite(*this,296,160,Weapon(s),1);text(337,137,weaponName(Weapon(s)),Gold);text(337,154,g.save.weapons[s]?"WEAPON REMEMBERED":"AN UNFINISHED STORY",Muted);wrap(*this,279,190,275,desc[s],0xb4c5c3);text(279,237,stats[s],Teal);text(279,257,g.save.weapons[s]?"ENTER / CLICK TO EQUIP":"SPEAK TO THE SURVIVORS",Gold);}
  line(70,279,570,279,0x30434b);text(74,289,"CLICK OR ARROWS TO CHOOSE  ENTER EQUIP  E/ESC CLOSE",Muted);text(74,307,"RESPAWN POINT SET - YOUR SOUL RETURNS HERE",Teal);text(76,338,g.save.upgrades>=5?"VESSEL FULLY TEMPERED / +50 MAXIMUM VITALITY":"R TEMPER: "+std::to_string(30+20*g.save.upgrades)+" SHARDS / +10 VITALITY  ("+std::to_string(g.save.upgrades)+"/5)",Gold);return;
 }
 if(g.mode==Mode::Quests){questOverlay(g);return;}
 if(g.mode==Mode::Map){mapOverlay(g);return;}
 if(g.mode==Mode::Codex){
  const auto entries=journalEntries(g);int page=std::clamp(g.lorePage,0,int(entries.size()));
  if(page>0){panel(34,27,572,305,"THE FORGEMASTER'S JOURNAL");closeButton(*this,580,35);text(465,41,std::to_string(page)+" / "+std::to_string(entries.size()),Muted);rect(50,69,107,224,0x16272f);line(158,70,158,292,0x42554f);text(62,82,"FRAGMENTS",Gold);text(62,96,"OF A WORLD",Muted);glow(103,167,43,0x9e8b6f,.13f);for(int i=0;i<7;i++){int yy=131+i*9;line(77,yy,127,yy+3,0x596a64);}rect(75,127,4,75,0x90826a);rect(126,130,4,75,0x90826a);diamond(*this,104,165,11,0x9f9274);diamond(*this,104,165,7,0x223a43);line(104,148,104,183,Gold);wrap(*this,64,224,80,"Memory is the last form of resistance.",0x99a99e,12);const auto&entry=entries[page-1];wrap(*this,179,77,396,entry.title,Gold,12);line(179,105,577,105,0x46584e);wrap(*this,179,121,396,entry.text,0xc8ceba,14);rect(50,308,90,18,0x24383e);rect(494,308,90,18,0x24383e);text(61,314,"< PREVIOUS",Gold);text(505,314,"NEXT >",Gold);centered(344,"CLICK / LEFT / RIGHT  TURN PAGE    TAB / ESC  CLOSE",Muted);return;}
  panel(34,27,572,305,"THE FORGEMASTER'S JOURNAL");text(50,68,"01  THE BODY IS A KEY",Gold);wrap(*this,50,84,255,"Defeat guardians to claim new bodies. Visit a forge to fuse a body with an elemental soul and three inherited memories.",0xb4c5c3,12);text(50,139,"02  TWO WORLDS, ONE WOUND",Gold);wrap(*this,50,155,255,"Press Q to cross the veil. Some floors exist in only one realm. Ghost bridges lead to secrets beyond the map.",0xb4c5c3,12);text(50,211,"03  THE WORLD FIGHTS WITH YOU",Gold);wrap(*this,50,227,255,"Fire ignites oil. Lightning chains to a nearby foe and deals extra damage to wet targets. Fire and frost create thermal shock.",0xb4c5c3,12);line(320,68,320,292,0x2a414a);text(338,68,"THE ART OF SURVIVING",Teal);
  const char*keys[]={"A / D, ARROWS","SPACE","J","K","SHIFT / L","Q","E","R","M / TAB","F10 / F11"};const char*actions[]={"MOVE","JUMP / HOLD TO GLIDE","MELEE ATTACK","CAST SOUL","DODGE","CROSS THE VEIL","INTERACT / FORGE","HEALING FLASK","MAP / JOURNAL","AUDIO / FULLSCREEN"};for(int i=0;i<10;i++){int y=90+i*17;text(338,y,keys[i],Gold);text(457,y,actions[i],0xa4b9bb);}wrap(*this,338,271,246,"Resting at a forge restores flasks and saves your journey.",0x76949c,12);closeButton(*this,580,35);text(465,41,"0 / "+std::to_string(entries.size()),Muted);rect(50,308,90,18,0x24383e);rect(494,308,90,18,0x24383e);text(61,314,"< PREVIOUS",Gold);text(505,314,"NEXT >",Gold);centered(344,"CLICK / LEFT / RIGHT  TURN PAGE    TAB / ESC  CLOSE",Muted);return;
 }
 if(g.mode==Mode::Dialogue){
  const DialogueView view=dialogueView(g);panel(25,70,590,250,view.speaker);closeButton(*this,589,78);rect(42,108,108,188,0x233339);rect(45,111,102,182,0x14262e);for(int yy=113;yy<290;yy+=11)line(47,yy,145,yy+8,0x1a2d34);glow(96,192,50,0xa98d68,.13f);npcSprite(*this,96,262,g.npcId,g.time,3);line(51,278,141,278,0x726e5c);text(58,284,"LIVING MEMORY",0x81968c);wrap(*this,166,102,414,view.title,Gold,12);wrap(*this,166,124,425,view.text,0xc7cebd,12);int count=std::min(4,int(view.options.size()));for(int i=0;i<count;i++){int y=216+i*22;bool selected=i==g.selected;rect(166,y,425,19,selected?0x35423f:0x172932);if(selected)diamond(*this,175,y+9,2,Gold);text(184,y+6,view.options[i],selected?0xe8cf98:0x9eafa8);}centered(334,"CLICK OR UP / DOWN TO CHOOSE   ENTER TO SPEAK   ESC TO LEAVE",Muted);return;
 }
 if(g.mode==Mode::Pause){panel(178,88,284,190,"A MOMENT BETWEEN WORLDS");closeButton(*this,436,96);const char*items[]={"RETURN TO THE JOURNEY","OPEN THE JOURNAL","SETTINGS","SAVE AND RETURN TO TITLE"};for(int i=0;i<4;i++){int y=147+i*31;if(i==g.selected){rect(193,y-7,254,23,0x253a40);diamond(*this,204,y+3,2,Gold);}centered(y,items[i],i==g.selected?Gold:Muted);}centered(291,"ESC TO RETURN",Muted);return;}
 if(g.mode==Mode::Choice){
  centered(48,"A MEMORY SEEKS A VESSEL",Gold,language==Language::Chinese?1:2);centered(74,"THE DEAD ARE GONE. THEIR GIFTS REMAIN.",Muted);const auto&tc=traitCatalog();for(int i=0;i<3;i++){int x=27+i*198;bool sel=g.selected==i;panel(x,105,190,174);if(sel){line(x+7,109,x+182,109,Gold);line(x+7,274,x+182,274,Gold);}glow(x+95,145,28,sel?Gold:Violet,.15f);diamond(*this,x+95,145,10,sel?0x9f8765:0x5e5e83);diamond(*this,x+95,145,6,sel?Gold:Violet);diamond(*this,x+95,145,2,White);int id=g.choices[i];if(id>=0&&id<int(tc.size())){wrap(*this,x+15,172,160,tc[id].name,sel?Gold:White,12);wrap(*this,x+15,203,160,tc[id].description,Muted,12);}text(x+15,254,"["+std::to_string(i+1)+"] INHERIT",sel?Gold:0x7e98a0);}
  centered(298,g.save.traits.size()>=3?"THREE MEMORIES MAXIMUM. THE OLDEST WILL BE REPLACED.":"CHOOSE ONE MEMORY TO CARRY IN YOUR LINEAGE.",Muted);centered(320,"CLICK / ARROWS TO CHOOSE    ENTER TO INHERIT",Gold);return;
 }
 if(g.mode==Mode::Dead){panel(144,99,352,165);centered(123,"THE VESSEL BREAKS",0xc59bb2,language==Language::Chinese?1:2);centered(157,"BUT A SOUL IS NOT SO EASILY LOST.",Muted);centered(184,"YOUR MEMORIES ENDURE AT THE LAST FORGE.",0x809ba2);rect(206,214,228,23,0x2a3a43);centered(222,"ENTER  REKINDLE",Gold);return;}
 if(g.mode==Mode::Ending){panel(79,54,482,253);int outcome=g.save.endingOutcome;if(!outcome)outcome=g.save.storyFlags[10]?2:g.save.storyFlags[11]?3:1;std::string title=outcome==4?"THE DAY AFTER THE FIRE":outcome==2?"THE OPEN DOOR":outcome==3?"KEEPER OF THE KILN":"THE FIRST EMBER";std::string ending=outcome==4?"The first kiln cools. Names return to living voices, and the Veil becomes a shore that anyone may cross. When the borrowed light fades, dawn rises without a furnace to command it. For the first time, the world is allowed to change.":outcome==2?"You break the last commandment of the kiln. Every soul may choose: return to flesh, take root in the garden, or finally rest. No crown decides for them. Somewhere beyond the ash, a promise made to a mirror child is kept.":outcome==3?"You take the keeper's seat. The kiln gives warmth again, and lost souls find a harbor in your keeping. Every life is now your responsibility. Beside the empty crown, you remember that the last king also began gently.":"The sovereign falls. Across the fractured realms, a thousand stolen memories remember their names. The forge becomes a refuge, tended by those who survived. Its oldest question remains: who has the right to decide what a soul becomes?";centered(78,title,Gold,language==Language::Chinese?2:3);centered(111,"YOU ARE THE SHAPE OF WHAT SURVIVES.",Teal);wrap(*this,111,141,418,ending,0xb7c8c4,13);const char*items[]={"CONTINUE EXPLORING","BEGIN A NEW CYCLE"};for(int i=0;i<2;i++){int y=226+i*30;if(g.selected==i)rect(135,y-6,370,22,0x283b41);centered(y,items[i],g.selected==i?Gold:Muted);}centered(319,"CLICK / ENTER TO CHOOSE  /  YOUR JOURNEY IS SAVED",Muted);return;}

}

void Renderer::characterAtlas(const Game&g){
 language=g.language;clear(0x101a22);beginUi();clear(0x101a22);centered(15,"FORMS OF THE FORGE",Gold,language==Language::Chinese?1:2);line(20,40,620,40,0x3a4a48);text(22,48,"BODIES",Muted);
 for(int i=0;i<4;i++){int x=80+i*160;glow(x,90,27,0x8d8a76,.08f);playerSprite(x,101,Body(i),1,3.2f,false,false);weaponSprite(*this,x+8,90,Weapon(i%3),1);std::string name=bodyName(Body(i));text(x-textWidth(name)/2,110,name,Gold);}
 line(20,131,620,131,0x3a4a48);text(22,139,"SURVIVORS",Muted);const char*names[]={"LYS","IVEN","NERIS","VEY","ORUN","WITNESS","MAL","SERA"};for(int i=0;i<8;i++){int x=44+i*78;npcSprite(*this,x,194,i,3.2f);text(x-textWidth(names[i])/2,203,names[i],0xbdbda8);}
 line(20,224,620,224,0x3a4a48);text(22,231,"CREATURES AND CUSTODIANS",Muted);for(int i=0;i<7;i++){int x=i<4?48+i*73:387+(i-4)*91;Enemy e;e.kind=i<4?i:10+i-4;e.facing=-1;e.id=i;e.hp=e.maxHp=100;enemySprite(x,322,e,3.2f);text(x-5,333,std::to_string(i+1),0x899d98);}endUi();
}

void Renderer::render(const Game&g){
 language=g.language;
 if(g.mode==Mode::Title){clear(Ink);beginUi();overlay(g);endUi();return;}
 background(g);landmarks(*this,g);architecture(*this,g);world(g);actors(g);foreground(*this,g);
 if(!g.reducedMotion&&g.shake>.4f&&g.mode==Mode::Playing){int sx=int(std::sin(g.frameCount*7.3f)*g.shake),sy=int(std::cos(g.frameCount*5.7f)*g.shake*.6f);std::vector<uint32_t> prior=pixels;for(int y=0;y<height;y++)for(int x=0;x<width;x++){int ox=x+sx,oy=y+sy;pixels[y*width+x]=(ox>=0&&ox<width&&oy>=0&&oy<height)?prior[oy*width+ox]:Ink;}}
 for(int i=0;i<18;i++){blend(i,0,1,height,0x030a13,(18-i)*.012f);blend(width-1-i,0,1,height,0x030a13,(18-i)*.012f);}
 if(g.flash>0)blend(0,0,width,height,g.spirit?0x9272c9:0xb2ddd0,std::min(.35f,g.flash));
 beginUi();hud(g);overlay(g);endUi();
}

}
