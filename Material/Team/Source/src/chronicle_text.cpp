#include "game.h"
#include <algorithm>

namespace sf::city {
const DistrictText& district(int chapter){
    static constexpr DistrictText data[]={
#include "districts.inc"
    };
    static_assert(sizeof(data)/sizeof(*data)==districtCount,"Every region needs an ending");
    return data[std::clamp(chapter,0,districtCount-1)];
}
const Episode& episode(int n){
    static constexpr Episode pages[]={
#include "episodes.inc"
    };
    constexpr int count=int(sizeof(pages)/sizeof(*pages));
    static_assert(count==caseCount,"Add both languages for every episode");
    return pages[std::clamp(n,0,caseCount-1)];
}
#include "case_connections.inc"
std::string caseTitle(const Game&g,int c){
    return std::to_string(c/casesPerDistrict+1)+"."+std::to_string(c%casesPerDistrict+1)+"  "+episode(c).name.get(g.language);
}
}
#include "chronicle_labels.inc"
