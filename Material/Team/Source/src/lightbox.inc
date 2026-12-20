// A travelling press takes a salt rubbing of the physical object at stop
// five. Two of the seals are reflected by the transfer. The third is the
// hand of the original owner. This optional comparison reveals that page's
// caches, including on a later visit. It never touches the combat RNG.
const Impression& impression(int page){
    static constexpr Impression impressions[]={
#include "rubbings.inc"
    };
    static_assert(std::size(impressions)==caseCount,"One rubbing per investigation");
    return impressions[std::clamp(page,0,caseCount-1)];
}
bool canInspect(const Game&g,int page){
    const auto& j=g.save.city;
    if(page<0||page>j.unlocked||page>=caseCount)return false;
    auto& v=j.book[page];
    return v.complete||v.rubbing||(page==j.current&&v.accepted&&isActive(g)&&g.route.fieldFound);
}
bool traced(const Game&g,int page){
    return canInspect(g,page)&&g.save.city.book[page].rubbing==2;
}
namespace {
unsigned emboss(const Game&g,int page){
    unsigned n=(g.save.seed*17u+unsigned(page)*104729u+3947u);
    n^=n>>13;n*=0xb39a835du;n^=n>>16;
    return n;
}
}
int sharedSign(const Game&g,int page){return int(emboss(g,page)%3u);}
int glyph(const Game&g,int page,int position,bool echo){
    auto n=emboss(g,page);
    int keep=sharedSign(g,page);
    int p=echo&&position!=keep?3-position-keep:position;
    int stride=1+2*int((n>>10)%4u);
    return (int((n>>7)%8u)+stride*p)%8;
}
bool inspectPrint(Game&g,const Input&in){
    auto& u=g.route;
    auto hit=[&](int x,int y,int w,int h){
        return in.mousePressed&&in.mouseX>=x&&in.mouseX<x+w&&in.mouseY>=y&&in.mouseY<y+h;
    };
    auto& b=u.plate;
    if(u.panel!=Panel::Lightbox){
        const bool letter=u.panel==Panel::Memory;
        if(!letter&&u.panel!=Panel::Ledger)return false;
        if(!in.healPressed&&!(letter?hit(52,69,104,148):hit(486,93,93,23)))return false;
        int page=letter?g.save.city.current:u.tab*casesPerDistrict+u.selection;
        if(!canInspect(g,page))return false;
        b={};b.page=page;b.echo=g.spirit;
        if(traced(g,page)){b.focus=sharedSign(g,page);b.compared=true;}
        u.printReturn=u.panel;u.panel=Panel::Lightbox;
        g.sound(7,.40f);return true;
    }
    if(in.escPressed||in.questPressed||in.healPressed||in.rightMousePressed||
        hit(578,34,22,22)||hit(476,284,110,26)){
        u.panel=u.printReturn;u.printReturn=Panel::None;g.sound(11,.43f);return true;
    }
    const int right=sharedSign(g,b.page);
    bool viewed=traced(g,b.page);
    if(in.shiftPressed||hit(55,284,125,26)||hit(55,65,285,156)){
        b.echo=!b.echo;b.compared=true;
        g.sound(b.echo?4:7,.38f);return true;
    }
    if(viewed)return true;
    if(in.harvestPressed||hit(185,284,105,26)){
        b.hint=true;b.miss=-1;b.focus=right;g.sound(10,.37f);return true;
    }
    int dx=int(in.rightPressed||in.downPressed)-int(in.leftPressed||in.upPressed);
    if(dx){b.focus=step(b.focus,dx,3);b.hint=false;b.miss=-1;g.sound(11,.38f);}
    bool answer=in.interactPressed||in.enterPressed||hit(295,284,176,26);
    for(int k=0;k<3;k++)if(hit(57+k*95,222,91,52)){
        b.focus=k;answer=true;
    }
    if(answer){
        if(!b.compared){b.miss=-2;g.sound(5,.23f);return true;}
        if(b.focus!=right){b.miss=b.focus;b.hint=false;g.sound(5,.26f);return true;}
        auto& page=g.save.city.book[b.page];
        page.rubbing=2;
        b.miss=-1;g.sound(8,.65f);g.writeSave();
    }
    return true;
}
