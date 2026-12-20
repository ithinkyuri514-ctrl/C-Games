#include "game.h"
#include "liquids.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>

namespace sf::city {
void saveJournal(std::ostream& out,const Journal& j){
    out<<"\nCHIMES2 "<<j.current<<' '<<j.unlocked<<' '<<j.rest<<' '<<j.returnRoom<<' '
       <<j.returnX<<' '<<j.returnY<<' '<<j.inside<<' '<<j.archiveDrained<<' '
       <<int(j.outcome)<<' '<<j.owned<<' '<<j.ticks<<' '<<j.solved<<' '<<j.freed<<' '<<j.oldStreets<<'\n';
    for(auto stamp:j.stamps)out<<stamp<<' ';
    out<<'\n';
    for(int a:j.crests)out<<a<<' ';
    for(int a:j.verdict)out<<a<<' ';
    out<<'\n';
    out<<"HEARTH "<<j.familiar<<'\n';
    for(const auto& a:j.friends)
        out<<int(a.found)<<' '<<a.accepted<<' '<<a.resolved<<' '<<a.wins<<'\n';
    // Optional, so that a pre-rubbing V7 ledger stays readable. Compact and
    // explicitly sized so a truncated line cannot swallow the next record.
    out<<"PRINTS ";
    for(int k=0;k<=j.unlocked;k++)out<<char('0'+j.book[k].rubbing);
    out<<'\n';
    // Only write records that the player has opened.
    for(int k=0;k<=j.unlocked;k++){
        const auto& q=j.book[k];
        out<<q.visited<<' '<<q.found<<' '<<q.accepted<<' '<<q.complete<<' ';
        for(auto s:q.sites){
            uint32_t value=s.flags|(uint32_t(s.dead)<<16)|(uint32_t(s.decisions)<<24);
            out<<value<<' ';
        }
        out<<'\n';
    }
}
bool loadJournal(std::istream& in,Journal& j){
    std::string magic;
    int result=-1;
    in>>magic>>j.current>>j.unlocked>>j.rest>>j.returnRoom>>j.returnX>>j.returnY>>j.inside
      >>j.archiveDrained>>result>>j.owned>>j.ticks>>j.solved>>j.freed;
    if(!in||(magic!="CHIMES"&&magic!="CHIMES2")||j.current<0||j.current>j.unlocked||j.unlocked>=caseCount||
       j.rest<0||j.rest>=siteCount||j.returnRoom!=0||!std::isfinite(j.returnX)||
       !std::isfinite(j.returnY)||j.returnX<16||j.returnX>560*Tile-16||j.returnY<0||j.returnY>84*Tile||
       result<0||result>4||j.owned>=(1u<<crestCount)||j.solved<0||j.solved>caseCount*siteCount*6||
       j.freed<0||j.freed>caseCount*siteCount*6)return false;
    j.stamps.fill(-1);
    if(magic=="CHIMES2"){
        if(!(in>>j.oldStreets)||j.oldStreets<0||j.oldStreets>j.unlocked+1)return false;
        for(int& stamp:j.stamps)if(!(in>>stamp)||stamp< -1||stamp>=512)return false;
    }else j.oldStreets=j.unlocked+1;
    j.outcome=uint8_t(result);
    unsigned used=0;
    for(int& c:j.crests){
        if(!(in>>c)||c< -1||c>=crestCount)return false;
        if(c>=0){
            if(!(j.owned&(1u<<c))||(used&(1u<<c)))return false;
            used|=1u<<c;
        }
    }
    for(auto& v:j.verdict){
        int decision;
        if(!(in>>decision)||decision<0||decision>2)return false;
        v=uint8_t(decision);
    }
    if(!(in>>magic>>j.familiar)||magic!="HEARTH"||j.familiar< -1||j.familiar>=districtCount)return false;
    for(auto& a:j.friends){
        int found=-1;
        if(!(in>>found>>a.accepted>>a.resolved>>a.wins)||found<0||found>7||a.wins>=1024)return false;
        if((found&&!a.accepted)||(a.resolved&&found!=7))return false;
        a.found=uint8_t(found);
    }
    if(j.familiar>=0&&!j.friends[j.familiar].resolved)return false;
    std::string prints(j.unlocked+1,'0');
    in>>std::ws;
    if(in.peek()=='P'){
        if(!(in>>magic>>prints)||magic!="PRINTS"||int(prints.size())!=j.unlocked+1||
            prints.find_first_not_of("012")!=std::string::npos)return false;
    }
    constexpr int bound=(1<<siteCount)-1;
    for(int k=0;k<=j.unlocked;k++){
        auto& q=j.book[k];
        if(!(in>>q.visited>>q.found>>q.accepted>>q.complete)||q.visited>bound||q.found>bound)return false;
        q.rubbing=uint8_t(prints[k]-'0');
        if(q.rubbing&&!q.accepted&&!q.complete)return false;
        if(q.complete&&!q.rubbing)q.rubbing=1;
        for(auto& s:q.sites){
            uint32_t value;
            if(!(in>>value))return false;
            s.flags=uint16_t(value);s.dead=uint8_t(value>>16);s.decisions=uint8_t(value>>24);
            if(s.decisions>2)return false;
        }
    }
    for(int ch=0;ch<districtCount;ch++)if(j.stamps[ch]>=0){
        int page=ch*casesPerDistrict+mailCase;
        if(page>j.unlocked)return false;
        const auto& letter=j.book[page];
        if(!letter.complete&&(page<j.oldStreets||(letter.sites[mailStop].flags&7)!=7))return false;
    }
    return true;
}

void refreshArchive(Game& g){
    if(g.rooms.empty()||g.rooms[0].w<ArchivePool.right+1||g.rooms[0].h<=ArchivePool.bed)return;
    fillBasin(g.rooms[0],ArchivePool,g.save.city.archiveDrained?ArchivePool.bed:ArchivePool.surface);
}

std::string tr(const Game&g,const char* zh,const char* en){
    return g.language==Language::Chinese?zh:en;
}
std::string playTime(uint64_t ms){
    std::ostringstream v;v<<ms/3600000<<"h "<<std::setfill('0')<<std::setw(2)<<ms/60000%60<<"m";
    return v.str();
}
bool isActive(const Game& g){return g.roomId==roomIndex&&g.save.city.inside;}
}
