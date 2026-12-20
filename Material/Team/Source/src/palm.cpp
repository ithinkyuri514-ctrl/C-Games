#include "game.h"
#include <algorithm>
#include <cmath>

namespace sf::palm {
namespace {
#include "palm_lines.inc"
#include "palm_glyphs.inc"
using city::tr;
bool hit(const Input& in,int x,int y,int w,int h){
    return in.mousePressed&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;
}
int place(const Game& g){
    if(g.save.bell.home.launched)return 4;
    if(g.save.bell.home.returned||g.save.bosses[2])return 3;
    return g.save.bosses[1]?2:g.save.bosses[0]?1:0;
}
void next(Game& g){
    auto& s=g.investigation;
    s.age=0;s.scene++;s.pulse=.35f;
    if(s.scene==4){
        s={};g.attackBuffer=g.jumpBuffer=0;g.player.invuln=1.25f;
        g.sound(25,.4f);
    }
}
void answer(Game& g){
    auto& s=g.investigation;
    int index=s.item;
    if(!choice(g.save,index)){
        // The first answer stays in the journal. Revisiting the bedside
        // is safe even after an ending or a change of language.
        g.save.bell.touches|=(1+int(s.shade))<<(2*index);
        g.player.energy=g.player.maxEnergy;
        g.progressDirty=true;g.writeSave();
    }
    next(g);s.trace.guided=false;
    g.sound(s.shade?26:27,.66f);
}
}
Mark Stroke::point(float pos)const{
    for(int n=1;n<count;n++){
        auto a=path[n-1],b=path[n];float len=distance(a,b);
        if(pos<=len&&len>.01f){
            float f=std::max(0.f,pos/len);
            return {int(std::lround(a.x+(b.x-a.x)*f)),int(std::lround(a.y+(b.y-a.y)*f))};
        }
        pos-=len;
    }
    return path[count-1];
}
const Stroke& glyph(int scene,bool shade){return pictures[std::clamp(scene,0,scenes-1)*2+int(shade)];}
const Moment& entry(int scene){return messages[std::clamp(scene,0,scenes-1)];}
int chapter(const Game& g,int id){
    int now=place(g);
    // Touching a copper line by either gate brings back that precise
    // bedside instant, even if it passed on an earlier play session.
    return id==0?now:std::clamp(id,0,now);
}
int choice(const Save& save,int chapter){
    if(chapter<0||chapter>=scenes)return 0;
    return (save.bell.touches>>(2*chapter))&3;
}
std::string caption(const Game& g,int stage,int page,bool shade){
    auto& moment=entry(stage);
    auto& reply=moment.reply(shade);
    return (page==0?moment.calling:page==1?reply.sign:page==2?reply.answer:reply.after).get(g.language);
}
std::string label(const Game& g,int location){
    int moment=chapter(g,location);
    if(g.spirit)return location==0?tr(g,"床单上的褶痕","A crease in the sheet"):tr(g,"铜鱼在发抖","A trembling fish");
    if(location&&choice(g.save,moment))return entry(moment).title.get(g.language);
    if(location)return tr(g,"引船索   /   听见旅店","Pilot line   /   Hear the inn");
    return moment>=3?tr(g,"坐到杏的身边","Sit with Apricot"):tr(g,"杏   /   另一只手","Apricot   /   My other hand");
}
bool hidden(const Game& g,int id){return id>0&&(id>2||!g.save.bosses[id-1]);}
bool valid(const Save& save){
    int bits=save.bell.touches;
    if(bits<0||bits>=1<<(scenes*2))return false;
    for(int i=0;i<scenes;i++){
        int n=choice(save,i);
        if(n==3)return false;
        if(n&&i>0&&i<=3&&!save.bosses[i-1])return false;
        if(n&&i==4&&!save.bell.home.launched)return false;
    }
    return true;
}
city::Words bedsideWords(const Game& g){
    // One sentence in the reunion changes to recall what she actually felt.
    for(int i=2;i>=0;i--){
        int n=choice(g.save,i);if(!n)continue;
        if(i==2)return n==1?
          city::Words{"「师傅，你动了一下！你醒了我就把那颗眼珠子还给你。……你睁眼看看呀。」",
               "“Your hand moved! I'll give it back, I promise. ... Open your eyes and see.”"}:
          city::Words{"「你拇指又动了。这回我可没砸你啊。……师傅，再动一下。」",
               "“Your thumb moved again. I didn't hit it this time. ... Could you do that again?”"};
        if(i==1)return n==1?
          city::Words{"「师傅，我还坐在你旁边呢。我鞋都没穿。你再握一下我的手，好吗？」",
               "“I'm still here on the bed. I don't even have my shoes on. Could you squeeze once more?”"}:
          city::Words{"「我把被子都给你了。还冷吗？……不冷了就握一下。」",
               "“You've got all the blankets now. Still cold? ... Squeeze my hand if you're warm.”"};
        return n==1?
          city::Words{"「床单又动了！师傅，我知道是你。再握一下，好吗？」",
               "“The sheet moved again! I know it's you. Could you squeeze once more?”"}:
          city::Words{"「我没走。你勾的那根线，还在我围裙上呢。」",
               "“I stayed. That little thread on my apron is still caught around your finger.”"};
    }
    return {};
}
std::string bedside(const Game& g){return bedsideWords(g).get(g.language);}
void begin(Game& g,const Object& o){
    if(hidden(g,o.id))return;
    auto& s=g.investigation;
    s={};s.page=bell::Page::Palm;s.item=chapter(g,o.id);s.group=o.id;
    int first=choice(g.save,s.item);
    s.shade=first?first==2:g.spirit;
    s.returnFile=first!=0;
    g.attackBuffer=g.jumpBuffer=0;g.sound(24,.45f);
}
#include "palm_input.inc"
}
