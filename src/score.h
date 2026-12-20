#pragma once
#include <array>
#include <cstdint>

namespace sf {
struct Game;
namespace score {
constexpr int rate=22050;
enum Place { Open, Hearth, Archive, Shore, Below, Branch, Hall, Dawn, Crossing, Last };
struct Stereo {float l=0,r=0;};
struct Cue {
    unsigned region=0;
    Place place=Open;
    bool spirit=false,combat=false,rage=false,reading=false;
    unsigned tone=0;
    unsigned code()const;
    static Cue decode(unsigned value);
};
Cue scene(const Game&);
class Ensemble {
public:
    Ensemble();
    void conduct(Cue c);
    Stereo sample();
    unsigned long long time()const{return frames;}
private:
    enum Voice {Bow,Lute,Glass,Pipe,Drum,Reed,Hammer};
    enum Part {Common,Lamp,Echo,Guard};
    struct String {
        Voice voice=Bow;
        Part part=Common;
        int age=0,length=0;
        float phase=0,step=0,volume=0,left=1,right=1,attack=0;
    };
    std::array<String,44> strings{};
    std::array<float,4097> waves{};
    std::array<float,5701> leftRoom{};
    std::array<float,7319> rightRoom{};
    unsigned long long frames=0;
    int leftIndex=0,rightIndex=0,countdown=0;
    unsigned pulse=0,rng=27183;
    float air=0,low=0,swirl=0,chime=0,tension=0,shade=0,hush=0,fade=0;
    Cue cue{};
    void pick(Part,Voice,int key,float seconds,float strength,float pan,float offset=0);
    void beat();
    float wave(float x)const;
    float grain();
};
}
}
