#include "game.h"

namespace sf::arc {
bool onBank(const Game& game,float x,float y){
    if(game.roomId||y>358||y<16||!loft::enabled(game.room()))return false;
    int ward=zone(x);
    for(int j=first[ward];j<first[ward+1];j++){
        const auto& walk=bridges[j];
        if(x>=walk.start()-4&&x<=walk.end()+4&&std::abs(y-walk.at(x,game.spirit))<=.85f)return true;
    }
    return false;
}
bool landing(const Game& game,float fromX,float fromY,float x,float& dest){
    if(game.roomId||fromY>362||dest<22||!loft::enabled(game.room()))return false;
    int ward=zone(x);
    for(int j=first[ward];j<first[ward+1];j++){
        const auto& walk=bridges[j];
        if(x<walk.start()-4||x>walk.end()+4)continue;
        float was=walk.at(fromX,game.spirit);
        if(fromY>was+.63f)continue; // can pass upwards from under the bridge
        float now=walk.at(x,game.spirit);
        if(dest>=now-.01f){
            dest=now;return true;
        }
        // Carry planted feet down a slope. If a flat landing overlaps the
        // final few pixels it can catch the actor one small step earlier.
        if(std::abs(fromY-was)<.66f&&now<=fromY+std::abs(x-fromX)*1.91f+.16f){
            dest=now;return true;
        }
    }
    return false;
}
}
