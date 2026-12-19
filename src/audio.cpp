#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>
#include "audio.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <thread>
#include <vector>

namespace sf {
namespace {
constexpr int Rate=22050,Frames=256,BufferCount=4;
constexpr double Tau=6.2831853071795864769;
struct Voice {double phase=0;float frequency=440,target=440,duration=.2f,age=0,volume=.1f;int wave=0;float delay=0;};
struct Request {int id;float volume;};
}
struct Audio::Impl {
 HWAVEOUT device=nullptr;
 std::array<std::array<int16_t,Frames*2>,BufferCount> buffers{};
 std::array<WAVEHDR,BufferCount> headers{};
 std::atomic<bool> stop{false},muted{false},spirit{false};std::atomic<int> biome{0};
 std::thread worker;std::mutex requestMutex;std::vector<Request> requests;std::vector<Voice> voices;
 uint32_t noiseState=0x1f343b29;uint64_t clock=0;double padPhase[4]{};float currentVolume=0;
 Impl(){
  WAVEFORMATEX fmt{};fmt.wFormatTag=WAVE_FORMAT_PCM;fmt.nChannels=2;fmt.nSamplesPerSec=Rate;fmt.wBitsPerSample=16;fmt.nBlockAlign=4;fmt.nAvgBytesPerSec=Rate*4;
  if(waveOutOpen(&device,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)!=MMSYSERR_NOERROR){device=nullptr;return;}
  voices.reserve(64);requests.reserve(32);
  for(int i=0;i<BufferCount;++i){auto& h=headers[i];h.lpData=reinterpret_cast<LPSTR>(buffers[i].data());h.dwBufferLength=Frames*2*sizeof(int16_t);waveOutPrepareHeader(device,&h,sizeof(h));}
  worker=std::thread([this]{run();});
 }
 ~Impl(){
  stop=true;if(worker.joinable())worker.join();
  if(device){waveOutReset(device);for(auto& h:headers)waveOutUnprepareHeader(device,&h,sizeof(h));waveOutClose(device);}
 }
 void note(float frequency,float target,float duration,float volume,int wave=0,float delay=0){
  if(voices.size()<64)voices.push_back({0,frequency,target,duration,0,std::clamp(volume,0.f,.35f),wave,delay});
 }
 void event(Request r){
  float v=.16f*std::clamp(r.volume,0.f,1.5f);
  switch(r.id){
  case 0:note(240,540,.13f,v,1);break;
  case 1:note(150,55,.11f,v,2);note(270,80,.09f,v*.45f,1);break;
  case 2:note(780,230,.24f,v,1);note(1170,345,.22f,v*.35f,0);break;
  case 3:note(120,48,.16f,v,2);note(420,60,.12f,v*.5f,0);break;
  case 4:note(130,520,.65f,v*.7f,0);note(195,780,.65f,v*.4f,0);note(1040,260,.5f,v*.4f,1);break;
  case 5:note(110,35,.18f,v,2);note(75,30,.2f,v*.7f,0);break;
  case 6:note(180,40,.26f,v*.6f,2);note(320,80,.2f,v*.4f,1);break;
  case 7:note(523,523,.22f,v*.7f,1);note(659,659,.22f,v*.6f,1,.07f);note(1046,1046,.36f,v*.5f,0,.14f);break;
  case 8:note(130.8f,130.8f,.9f,v*.8f,0);note(261.6f,261.6f,.8f,v*.6f,1,.08f);note(392,392,.9f,v*.5f,0,.16f);break;
  case 9:note(196,196,1.2f,v*.8f,0);note(293.7f,293.7f,1.1f,v*.6f,0,.1f);note(392,392,1.f,v*.5f,1,.2f);note(587.3f,587.3f,1.f,v*.5f,0,.3f);break;
  case 10:note(196,40,1.1f,v,0);note(146.8f,30,1.2f,v*.6f,0,.08f);break;
  case 11:note(650,800,.045f,v*.45f,1);break;
  case 12:note(330,440,.5f,v*.7f,0);note(494,659,.6f,v*.5f,0,.07f);note(659,880,.7f,v*.4f,0,.14f);break;
  default:note(440,440,.1f,v*.4f);break;
  }
 }
 float noise(){noiseState^=noiseState<<13;noiseState^=noiseState>>17;noiseState^=noiseState<<5;return float(noiseState&65535)/32767.5f-1.f;}
 void fill(int index){
  std::vector<Request> fresh;{std::lock_guard<std::mutex> lock(requestMutex);fresh.swap(requests);}
  for(const auto& r:fresh)event(r);
  bool soul=spirit.load();int region=std::clamp(biome.load(),0,9);float targetVolume=muted.load()?0.f:1.f;
  // Sparse minor chords evolve over long measures; the spirit world adds a glassy fifth.
  static constexpr float roots[]{65.406f,58.270f,73.416f,61.735f,55.f,65.406f,82.407f,49.f,87.307f,51.913f};
  static constexpr float chord[]{1.f,1.189207f,1.498307f,2.f};
  const int measure=int((clock/Rate)/12)%4;const float progression[]{1.f,.890899f,.749154f,.890899f};
  for(int frame=0;frame<Frames;++frame){
   double t=double(clock)/Rate;float sound=0;
   for(int n=0;n<4;++n){
    double f=roots[region]*progression[measure]*chord[n]*(soul?1.498307:1.0);
    padPhase[n]+=Tau*f/Rate;if(padPhase[n]>Tau)padPhase[n]-=Tau;
    float breath=.55f+.45f*float(std::sin(t*.27+n*.9));
    sound+=float(std::sin(padPhase[n]))*.013f*breath;
    if(soul)sound+=float(std::sin(padPhase[n]*3))*.0025f*breath;
   }
   // A quiet distant bell, never a dense melody competing with attack cues.
   const double bellAge=std::fmod(t+region*.9,5.6);const int step=int((clock/Rate)/6)%5;
   static constexpr float bellNotes[]{1.f,1.498307f,1.189207f,2.f,1.498307f};
   sound+=float(std::sin(Tau*roots[region]*8*bellNotes[step]*t)*std::exp(-bellAge*2.8))*.009f;
   for(auto& voice:voices){
    if(voice.delay>0){voice.delay-=1.f/Rate;continue;}
    if(voice.age>=voice.duration)continue;
    float progress=voice.age/voice.duration;float freq=voice.frequency+(voice.target-voice.frequency)*progress;
    voice.phase+=Tau*freq/Rate;if(voice.phase>Tau)voice.phase=std::fmod(voice.phase,Tau);
    float wave=0;
    if(voice.wave==0)wave=float(std::sin(voice.phase));
    else if(voice.wave==1)wave=float(std::sin(voice.phase)+.25*std::sin(3*voice.phase))*.8f;
    else wave=noise()*.65f+float(std::sin(voice.phase))*.35f;
    float envelope=std::min(1.f,voice.age/.008f)*(1-progress)*(1-progress);
    sound+=wave*envelope*voice.volume;voice.age+=1.f/Rate;
   }
   currentVolume+=(targetVolume-currentVolume)*.002f;
   sound=std::clamp(sound*currentVolume,-.94f,.94f);int16_t value=int16_t(sound*26000);
   buffers[index][frame*2]=value;buffers[index][frame*2+1]=value;++clock;
  }
  voices.erase(std::remove_if(voices.begin(),voices.end(),[](const Voice& v){return v.delay<=0&&v.age>=v.duration;}),voices.end());
 }
 void run(){
  for(int i=0;i<BufferCount;++i){fill(i);waveOutWrite(device,&headers[i],sizeof(WAVEHDR));}
  while(!stop.load()){
   for(int i=0;i<BufferCount;++i)if(headers[i].dwFlags&WHDR_DONE){fill(i);waveOutWrite(device,&headers[i],sizeof(WAVEHDR));}
   std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }
 }
};
Audio::Audio():impl(std::make_unique<Impl>()){}
Audio::~Audio()=default;
void Audio::play(int id,float volume){if(!impl->device)return;std::lock_guard<std::mutex> lock(impl->requestMutex);if(impl->requests.size()<64)impl->requests.push_back({id,volume});}
void Audio::setAmbient(bool spirit,int biome){impl->spirit=spirit;impl->biome=biome;}
void Audio::setMuted(bool mute){impl->muted=mute;}
}
