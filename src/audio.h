#pragma once
#include <memory>
namespace sf {
class Audio { public:Audio();~Audio();void play(int id,float volume=1);void setAmbient(bool spirit,int biome);void setMuted(bool mute);private:struct Impl;std::unique_ptr<Impl> impl;};
}
