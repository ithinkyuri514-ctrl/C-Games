#pragma once
#include <memory>
#include <cstdint>
namespace sf {
struct Game;
class Audio {
public:
    enum class Mode { Live, Offline };
    explicit Audio(Mode mode=Mode::Live);
    ~Audio();
    void play(int id,float volume=1);
    void setAmbient(const Game&);
    void setMuted(bool mute);
    void renderStereo(int16_t* output,int frames);
private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};
}
