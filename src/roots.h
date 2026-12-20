#pragma once
#include "game.h"
#include <algorithm>

namespace sf::roots {
struct Run {
    int left,lip,bed,genus;
    int count()const{return (bed-1-lip)/3+1;}
    int x()const{return (left+4)*Tile;}
};

inline Run get(int district,int j){
    constexpr int x[]={9,48,21,61};
    // Salt fans, trees, fossil spines, scarlet fungi, mine engines, glass
    // coral and hanging seed pods. Both passages of each ward are distinct.
    constexpr int kinds[][4]={{1,3,5,2},{2,0,4,6},{5,1,0,3},{6,2,1,0},
                               {4,2,3,5},{2,4,6,0},{3,1,5,6}};
    return {district*80+x[j],j<2?42:58,j<2?62:81,kinds[district][j]};
}
inline int sector(int col,int row){
    if(row<42||row>79||col<0||col>=560)return -1;
    int j=(row%3==0&&row<=60)?0:(row>=58&&(row-58)%3==0)?2:-1;
    if(j<0)return -1;
    int t=col%80;
    if(t<39)return j;
    return j+1;
}
inline bool natural(const Room& m,int col,int row){
    if(m.id!=0||m.w!=560)return false;
    int j=sector(col,row);
    if(j<0)return false;
    auto a=get(col/80,j);
    int left=col-a.left,level=(row-a.lip)/3;
    if(!level&&j<2)return left>=-1&&left<(j==1?11:8);
    if(level==0)return left>=0&&left<8;
    return (level%2?left>=5&&left<=9:left>=-2&&left<3);
}
inline int rim(const Game& g){
    if(g.roomId!=0||g.room().w!=560)return 0;
    int d=std::clamp(int(g.player.x/1280),0,6);
    for(int j=0;j<4;j++){
        auto shaft=get(d,j);
        if(std::abs(g.player.x-shaft.x())<=18&&g.player.y>shaft.lip*16-2&&g.player.y<=shaft.bed*16+1)
            return shaft.lip*16;
    }
    return 0;
}
inline bool climb(const Game& g){return rim(g)!=0;}
}
