// A surface reader can turn back to earlier impressions of the wards.
// Never re-enter an old case or overwrite its decisions just to inspect it.
namespace {
struct WindowText { Words street,whisper,first,second; };
constexpr WindowText panes[]={
#include "window_letters.inc"
};
struct Duet {Words live,echo;};
constexpr Duet mornings[]={
#include "mornings.inc"
};
constexpr Duet beyond[]={
#include "beyond_fire.inc"
};
static_assert(std::size(panes)==districtCount&&std::size(mornings)==4&&std::size(beyond)==4);
}
int windowCount(const Game& g){
    auto& j=g.save.city;
    if(j.outcome&&g.save.endingOutcome)return districtCount+1;
    int last=std::clamp(j.unlocked/casesPerDistrict,0,districtCount-1);
    if(last>0&&!j.book[last*casesPerDistrict].accepted&&!j.verdict[last])--last;
    return last+1;
}
int windowVersion(const Game&g){
    int i=g.route.windowPage;
    if(i==districtCount)return 3;
    return g.route.windowPast?0:g.save.city.verdict[i];
}
std::string windowLine(const Game& g){
    int i=g.route.windowPage;
    auto w=[&](Words line){return std::string(line.get(g.language));};
    if(i==districtCount){
        int a=std::clamp(int(g.save.city.outcome)-1,0,3),b=std::clamp(g.save.endingOutcome-1,0,3);
        return g.spirit?w(mornings[a].echo)+" "+w(beyond[b].echo):
                        w(mornings[a].live)+" "+w(beyond[b].live);
    }
    const auto& part=panes[i];
    int version=windowVersion(g);
    if(!version)return w(g.spirit?part.whisper:part.street);
    if(g.spirit)return w(version==1?part.first:part.second);
    const auto& d=district(i);
    return w(version==1?d.aftermathMercy:d.aftermathOath);
}
std::string windowVoice(const Game&g){
    int i=g.route.windowPage;
    if(i==districtCount)return g.spirit?tr(g,"阿禾 · 十三年前","Ahe / 13 years ago"):tr(g,"穗的手记","Sui's notes");
    if(!g.spirit)return std::string(district(i).witness.get(g.language))+tr(g,"  ·  手记","  /  Notes");
    if(!(g.save.funerals.witnessed&mask(i)))return tr(g,"窗下 · 十三年前","Below / 13 years ago");
    return std::string(testimony(i).voice.get(g.language))+tr(g,"  ·  十三年前","  /  13 years ago");
}
namespace {
bool readingWindows(Game&g,const Input&in){
    auto& u=g.route;
    auto hit=[&](int x,int y,int w,int h){
        return in.mousePressed&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;
    };
    if(u.panel!=Panel::Windows){
        if(u.panel!=Panel::Harbour&&u.panel!=Panel::Conclusion)return false;
        if(!(in.harvestPressed||hit(54,66,101,152)))return false;
        u.windowReturn=u.panel;
        u.windowPast=false;
        int last=windowCount(g)-1;
        u.windowPage=last==districtCount||u.panel==Panel::Harbour?last:
            std::min(last,g.save.city.current/casesPerDistrict);
        u.panel=Panel::Windows;g.sound(11,.53f);return true;
    }
    if(in.escPressed||in.enterPressed||in.interactPressed||in.harvestPressed||
       in.rightMousePressed||hit(578,34,22,22)||hit(470,287,118,26)){
        u.panel=u.windowReturn;u.windowReturn=Panel::None;g.sound(11,.48f);
        return true;
    }
    int delta=int(in.rightPressed||hit(122,287,61,26))-int(in.leftPressed||hit(52,287,62,26));
    if(delta){
        u.windowPage=step(u.windowPage,delta,windowCount(g));
        u.windowPast=false;g.sound(11,.4f);return true;
    }
    if(in.shiftPressed||hit(191,287,124,26)||hit(53,64,536,117)){
        if(!veil::listenAcross(g))g.notify(tr(g,"窗的另一边被岩石挡住了。","Rock blocks the other side here."),2);
        return true;
    }
    if((in.upPressed||in.downPressed||hit(323,287,139,26))&&
        u.windowPage<districtCount&&g.save.city.verdict[u.windowPage]){
        u.windowPast=!u.windowPast;g.sound(11,.4f);
    }
    return true;
}
}
