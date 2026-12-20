#include "chronicle.h"
#include <algorithm>
#include <numeric>

namespace sf::city {
// Two pawns, one set of keys. A wall can pin either pawn while the other
// continues. Changing realm changes both the passable floor and the mirror.
// Input numbers are clockwise from north. 4 is the realm change.
Lanterns::Position Lanterns::step(Position p,int action)const{
    if(action<0||action>4)return p;
    auto allowed=[&](int cell,int realm){
        int t=board[cell];
        return t==0||t==2+realm;
    };
    if(action==4){
        if(allowed(p.girl,1-p.world)&&allowed(p.dog,1-p.world))p.world=1-p.world;
        return p;
    }
    static constexpr int moveX[]={0,1,0,-1},moveY[]={-1,0,1,0};
    auto walk=[&](int id,int dx,int dy){
        int a=id%dim+dx,b=id/dim+dy;
        if(a<0||b<0||a>=dim||b>=dim)return id;
        int to=a+b*dim;
        return allowed(to,p.world)?to:id;
    };
    int dx=moveX[action],dy=moveY[action];
    p.girl=walk(p.girl,dx,dy);
    p.dog=walk(p.dog,p.world?dx:-dx,p.world?-dy:dy);
    for(int i=0;i<3;i++)if(wick[i]==p.girl||wick[i]==p.dog)p.lit|=1<<i;
    return p;
}
bool Lanterns::goal(Position p)const{
    return p.lit==7&&p.girl==hearth&&p.dog==hearth;
}
namespace {
int code(Lanterns::Position p){
    return ((p.lit*2+p.world)*Lanterns::count+p.girl)*Lanterns::count+p.dog;
}
struct SearchNode {Lanterns::Position p;int first,len;};
}
int Lanterns::solution(int* hint)const{
    if(hint)*hint=-1;
    if(goal(now))return 0;
    // State space has only 38,416 nodes. Search from the *current* position,
    // so the hint is still useful after an arbitrary mistake or undo.
    std::array<bool,16*count*count> seen{};
    std::vector<SearchNode> queue;
    queue.reserve(1024);queue.push_back({now,-1,0});seen[code(now)]=true;
    for(size_t at=0;at<queue.size();at++){
        SearchNode n=queue[at];
        for(int k=0;k<5;k++){
            Position q=step(n.p,k);
            if(seen[code(q)])continue;
            int first=n.len?n.first:k;
            if(goal(q)){
                if(hint)*hint=first;
                return n.len+1;
            }
            seen[code(q)]=true;
            queue.push_back({q,first,n.len+1});
        }
    }
    return -1;
}
bool Lanterns::apply(int action){
    if(goal(now))return false;
    Position p=step(now,action);
    if(code(p)==code(now))return false;
    history.push_back(now);now=p;helper=-1;return true;
}
void Lanterns::undo(){
    if(!history.empty()){now=history.back();history.pop_back();}
    helper=-1;
}
void Lanterns::reset(){
    history.clear();now=start;helper=-1;
}
void Lanterns::make(int page,unsigned seed){
    owner=page;
    unsigned state=seed*131u+unsigned(page)*0x9e3779b9u+0x17afb07du;
    auto roll=[&](int limit){
        state=state*1664525u+1013904223u;
        return int((state>>8)%unsigned(limit));
    };
    std::array<int,count> deck{};
    std::iota(deck.begin(),deck.end(),0);
    for(int t=0;t<32;t++){
        for(int i=count-1;i>0;--i)std::swap(deck[i],deck[roll(i+1)]);
        board.fill(0);
        start={deck[0],deck[1],0,0};
        hearth=deck[2];
        for(int i=0;i<3;i++)wick[i]=deck[3+i];
        int walls=6+std::min(6,page/18);
        for(int i=0;i<walls;i++)board[deck[i+6]]=1;
        for(int i=0;i<6;i++)board[deck[6+walls+i]]=2+i%2;
        // Two wicks live on different shores. At least one switch is needed.
        board[wick[0]]=2;board[wick[1]]=3;
        reset();
        need=solution();
        if(need>=9+page/24&&need<=32)return;
    }
    // Even a pathological seed leaves a fully solvable, hand-set board.
    board.fill(0);hearth=24;start={42,48,0,0};wick={7,13,3};
    board[7]=2;board[13]=3;board[10]=1;
    reset();need=solution();
}
} // namespace sf::city
