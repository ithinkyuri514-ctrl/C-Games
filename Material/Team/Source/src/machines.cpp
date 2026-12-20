#include "chronicle.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace sf::city {
namespace {
constexpr int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};
int nextCell(int p,int dir,int n){
    int x=p%n+dx[dir],y=p/n+dy[dir];
    return x<0||x>=n||y<0||y>=n?-1:y*n+x;
}
int turn(int pipe){return ((pipe<<1)&15)|((pipe&8)>>3);}
}
int MachineBoard::period()const{
    switch(kind){
    case Machine::Circuit:case Machine::Dial:return 4;
    case Machine::Tide:return n;
    default:return 2;
    }
}
void MachineBoard::build(Machine type,unsigned key,int difficulty){
    *this=MachineBoard{};
    seed=key;kind=type;
    unsigned stream=key;
    auto rng=[&](int bound){stream=stream*1664525u+1013904223u;return int((stream>>8)%unsigned(bound));};
    n=std::clamp(3+difficulty/3,3,6);
    if(type==Machine::Loom)n=difficulty>=8?6:4;
    if(type==Machine::Tide)n=std::min(n,5);
    const int len=n*n;
    switch(kind){
    case Machine::Circuit:{
        // A spanning tree has exactly len-1 edges. Victory accepts any connected
        // wiring of the fixed pieces, including alternative correct solutions.
        std::vector<int> tree{0};
        while(int(tree.size())<len){
            int a=tree[rng(int(tree.size()))],d=rng(4);
            int b=nextCell(a,d,n);
            if(b<0||b==0||board[b])continue;
            board[a]|=1<<d;board[b]|=1<<((d+2)%4);
            tree.push_back(b);
        }
        goal=board;
        for(int i=0;i<len;i++)for(int k=rng(4);k>0;--k)board[i]=turn(board[i]);
        break;
    }
    case Machine::Lens:{
        // The entrance is left of row 1. Inside, a beam is reflected by
        // movable mirrors. Generate a guaranteed eastward exit across every
        // column and random decoy mirrors along the path.
        for(int i=0;i<len;i++)goal[i]=rng(2);
        int y=0;
        for(int x=0;x<n-1;x++){
            if((x%2)!=0)continue;
            int step=y==0?1:y==n-1?-1:rng(2)?1:-1;
            goal[y*n+x]=step>0?1:0;
            y+=step;
            goal[y*n+x]=step>0?1:0;
        }
        // Transparent facets let some columns run straight through.
        int row=0;
        for(int x=0;x<n;x++){
            if((x%2)!=0||x==n-1){goal[row*n+x]=2;continue;}
            row+=goal[row*n+x]==1?1:-1;
        }
        targetBeam=row;board=goal;
        for(int i=0;i<len;i++)if(board[i]!=2&&rng(3)!=0)board[i]^=1;
        break;
    }
    case Machine::Loom:{
        for(int i=0;i<len;i++)board[i]=goal[i]=i/2;
        for(int i=len-1;i>0;i--)std::swap(board[i],board[rng(i+1)]);
        goal=board;
        break;
    }
    case Machine::Dial:case Machine::Runes:case Machine::Tide:{
        for(int i=0;i<len;i++)board[i]=goal[i]=kind==Machine::Dial?rng(4):
            kind==Machine::Tide?(i+i/n)%n:0;
        int turns=kind==Machine::Tide?n+1+difficulty/2:n*2+difficulty;
        for(int i=0;i<turns;i++){
            int q=kind==Machine::Tide?rng(n*2):rng(len);
            act(q,false);
            inverse.push_back(q);
        }
        break;
    }
    default:break;
    }
    if(solved()){
        act(0,false);
        if(type!=Machine::Circuit&&type!=Machine::Lens)inverse.push_back(0);
    }
    initial=board;
    history.clear();
    first=miss=help=-1;moves=cursor=0;
}

void MachineBoard::act(int p,bool record){
    if(p<0||p>=n*n||kind==Machine::Count)return;
    if(kind==Machine::Tide&&p>=2*n)return;
    if(kind==Machine::Loom&&(board[p]<0||(p==first&&miss<0)))return;
    if(kind==Machine::Lens&&board[p]==2)return;
    if(record){history.push_back(p);moves++;help=-1;}
    switch(kind){
    case Machine::Circuit:board[p]=turn(board[p]);break;
    case Machine::Dial:{
        board[p]=(board[p]+1)%4;
        for(int d:{3,1}){
            int q=nextCell(p,d,n);
            if(q>=0)board[q]=(board[q]+3)%4;
        }
        break;}
    case Machine::Runes:{
        board[p]^=1;
        for(int d=0;d<4;d++){int q=nextCell(p,d,n);if(q>=0)board[q]^=1;}
        break;}
    case Machine::Tide:{
        bool row=p<n;int base=row?p*n:p-n,delta=row?1:n;
        int temp=board[base+(n-1)*delta];
        for(int i=n-1;i>0;i--)board[base+i*delta]=board[base+(i-1)*delta];
        board[base]=temp;
        break;}
    case Machine::Lens:board[p]^=1;break;
    case Machine::Loom:
        if(miss>=0)first=miss=-1;
        if(first<0)first=p;
        else if(board[first]==board[p]){board[first]=board[p]=-1;first=-1;}
        else miss=p;
        break;
    default:break;
    }
}

uint64_t MachineBoard::flow()const{
    if(kind==Machine::Circuit){
        uint64_t lit=1;int queue[36]={},head=0,tail=1;
        while(head<tail){
            int p=queue[head++];
            for(int d=0;d<4;d++){
                if(!(board[p]&(1<<d)))continue;
                int q=nextCell(p,d,n);
                if(q<0||lit&(1ull<<q)||!(board[q]&(1<<((d+2)%4))))continue;
                lit|=1ull<<q;queue[tail++]=q;
            }
        }
        return lit;
    }
    if(kind==Machine::Lens){
        uint64_t path=0;
        int p=0,dir=1;
        for(int i=0;i<n*n*4&&p>=0;i++){
            path|=1ull<<p;
            if(board[p]<2)dir^=board[p]?3:1;
            if(dir==1&&p==targetBeam*n+n-1){path|=1ull<<60;break;}
            p=nextCell(p,dir,n);
        }
        return path;
    }
    return 0;
}
bool MachineBoard::illuminated(int p)const{
    return (flow()&(1ull<<p))!=0;
}
bool MachineBoard::solved()const{
    if(kind==Machine::Circuit)return flow()==(1ull<<(n*n))-1;
    if(kind==Machine::Lens)return flow()>>60;
    if(kind==Machine::Loom)return std::all_of(board.begin(),board.begin()+n*n,[](int x){return x<0;});
    return board==goal;
}
void MachineBoard::reset(){
    board=initial;history.clear();moves=0;first=miss=help=-1;
}
void MachineBoard::undo(){
    if(history.empty())return;
    int p=history.back();history.pop_back();moves--;help=-1;
    if(kind==Machine::Loom){
        board=initial;first=miss=-1;
        for(int step:history)act(step,false);
    }else for(int k=1;k<period();k++)act(p,false);
}
int MachineBoard::hint()const{
    if(solved())return -1;
    const int len=n*n;
    if(kind==Machine::Circuit||kind==Machine::Lens){
        auto path=flow();
        for(int pass=0;pass<2;pass++)for(int i=0;i<len;i++){
            if(!pass&&!(path&(1ull<<i)))continue;
            if(board[i]!=goal[i])return i;
        }
    }
    if(kind==Machine::Loom){
        for(int i=0;i<len;i++)if(board[i]>=0&&(miss>=0||first<0||(board[i]==board[first]&&i!=first)))return i;
    }
    if(kind==Machine::Runes||kind==Machine::Dial){
        std::array<int,36> count{};
        for(int i:inverse)++count[i];
        for(int i:history)++count[i];
        for(int i=0;i<len;i++)if(count[i]%period()!=0)return i;
    }
    if(kind==Machine::Tide){
        std::vector<int> word;
        auto add=[&](int p){
            word.push_back(p);int start=int(word.size())-n;
            if(start>=0&&std::all_of(word.begin()+start,word.end(),[&](int x){return x==p;}))word.resize(start);
        };
        for(int p:inverse)add(p);
        for(int p:history)add(p);
        if(!word.empty())return word.back();
    }
    return -1;
}
}
