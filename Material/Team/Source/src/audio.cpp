#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>
#include "audio.h"
#include "score.h"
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
constexpr int Rate=score::rate,Frames=256,BufferCount=4;
constexpr double Tau=6.2831853071795864769;
struct Voice {double phase=0;float frequency=440,target=440,duration=.2f,age=0,volume=.1f;int wave=0;float delay=0;};
struct Request {int id;float volume;};
}
struct Audio::Impl {
 HWAVEOUT device=nullptr;
 std::array<std::array<int16_t,Frames*2>,BufferCount> buffers{};
 std::array<WAVEHDR,BufferCount> headers{};
 std::atomic<bool> stop{false},muted{false};std::atomic<unsigned> cue{0};
 score::Ensemble music;
 std::thread worker;std::mutex requestMutex;std::vector<Request> requests;std::vector<Voice> voices;
 uint32_t noiseState=0x1f343b29;float currentVolume=0;
 bool offline;
 explicit Impl(Mode mode):offline(mode==Mode::Offline){
  if(offline)return;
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
  // The boatwright calls on a brass bell. The reply resolves his three
  // taps into a phrase of its own, with a faint overtone from the whale.
  case 13:case 14:{
   for(float delay:{0.f,.54f,.72f}){
    float hz=delay>0?661.f:496.f;
    note(hz*1.018f,hz,delay>0?.22f:.46f,v*.68f,0,delay);
    note(hz*2.42f,hz*2.37f,.16f,v*.26f,0,delay);
    note(170,85,.05f,v*.19f,2,delay);
   }
   if(r.id==14){note(330,330,1.03f,v*.36f,0,1.f);note(496,496,1.2f,v*.4f,0,1.13f);note(83,108,1.6f,v*.46f,0,1.f);}
   break;
  }
  case 15: // Tension leaves the two strings as the knot changes hands.
   note(613,332,.27f,v*.7f,1);note(442,664,.32f,v*.54f,0,.052f);break;
  case 16:note(566,105,.08f,v*.63f,2);note(840,838,.26f,v*.6f,0);note(1260,1257,.21f,v*.35f,0,.04f);break;
  case 17: // Low city alarm. The cracked fork makes two close, unequal hits.
    note(98,97.75f,2.6f,v*.72f,0);note(196,195.6f,2.38f,v*.48f,0);note(295,294,1.83f,v*.3f,0);
    note(449,448,1.4f,v*.18f,0);note(1320,930,.08f,v*.23f,2);break;
  case 18:case 21:case 22:{
    float delay=r.id==22?.48f:.177f;
    note(1290,1254,.18f,v*.55f,1);note(651,648,.34f,v*.34f,0);
    if(r.id!=21){note(1347,1288,.115f,v*.35f,1,delay);note(653,650,.4f,v*.27f,0,delay);}break;}
  case 19:note(147,62,.17f,v*.55f,2);note(280,190,.15f,v*.34f,1,.058f);break;
  case 24:case 25:case 30:{
    // Four notes scratched into brass. Tang's answer comes in a sixth
    // above the first. The full cadence is withheld until the launch.
    float start=r.id==25?1.5f:1.f;
    constexpr float notes[]={293.66f,440.f,493.88f,369.99f,329.63f,293.66f};
    constexpr float times[]={0,.29f,.74f,1.04f,1.65f,2.57f};
    for(int i=0;i<(r.id==30?6:r.id==24?3:4);i++){
        float pitch=notes[i]*start;
        note(pitch,pitch-.5f,i==5?3.f:1.57f,v*.44f,0,times[i]);
        note(pitch*2.005f,pitch*2,.58f,v*.17f,1,times[i]+.011f);
        note(pitch*3,pitch*2,.062f,v*.075f,2,times[i]);
    }
    break;}
  case 26:
    for(float d:{0.f,1.27f,2.52f}){
        note(93,41,.33f,v*.65f,0,d);note(71,40,.24f,v*.49f,0,d+.21f);
        note(162,48,.09f,v*.16f,2,d+.02f);
    }break;
  case 27:
    note(244,71,.27f,v*.58f,2);note(102,48,.51f,v*.62f,1,.11f);
    note(411,82,.25f,v*.33f,2,.28f);note(67,47,1.8f,v*.36f,0,.45f);break;
  case 28:case 29:
    for(int i=0;i<8;i++){
        note(62+i*8.f,41,.93f,v*.14f,2,.16f*i);
        if(r.id==28)note(240+i*117.f,716+i*13.f,.12f,v*.08f,0,.09f*i+.11f);
    }
    if(r.id==29)note(73,145,1.1f,v*.21f,1,.37f);
    break;
  case 34: // The kettle: lid, air drawn through the spout, two low harmonics.
    note(293,163,.12f,.13f*v,2);note(561,547,.24f,.1f*v,1,.076f);
    note(421,731,.77f,.14f*v,2,.08f);
    note(628,671,.84f,.205f*v,0,.13f);note(1263,1319,.48f,.063f*v,0,.19f);
    note(669,659,.69f,.09f*v,0,.55f);break;
  case 35: // One drop; no queued second sound if the reader turns the page.
    note(318,1054,.078f,.22f*v,0);note(1381,1202,.21f,.087f*v,0,.032f);
    note(117,72,.26f,.14f*v,2,.22f);break;
  case 36: // Apricot's knock, answered on a lower wooden surface.
    for(float d:{0.f,.21f,.67f}){
        note(78,60,.17f,v*.29f,2,d);note(280,171,.105f,v*.32f,1,d);
        note(671,466,.086f,v*.09f,0,d);
    }
    note(156,121,.45f,v*.19f,1,1.16f);
    note(298,242,.32f,v*.17f,2,1.22f);break;
  case 33:
    note(110,523,.39f,.28f*v,2);note(242,660,.61f,.21f*v,0,.05f);note(386,784,.63f,.19f*v,0,.13f);break;
  case 32:{
    // The engagement hymn, first on the four-foot stops, then a soft
    // bourdon a bar later. Only the launch will resolve the final E.
    constexpr float tune[]={293.66f,440,493.88f,369.99f,440,392,329.63f,293.66f,369.99f,440,293.66f,329.63f};
    constexpr float times[]={0,.33f,.9f,1.34f,1.84f,2.12f,2.67f,3.44f,3.78f,4.33f,4.88f,5.46f};
    for(int i=0;i<12;i++){
        float p=tune[i];
        note(p,p,1.25f,v*.38f,1,times[i]);
        note(p*2.001f,p*2,1.f,v*.15f,0,times[i]+.047f);
        if(i%3==0)note(p*.5f,p*.5f,2.27f,v*.39f,1,times[i]+.32f);
    }
    break;}
  case 31:
    note(136,65,.17f,v*.47f,2);note(285,190,.19f,v*.21f,1,.031f);break;
  case 23: // The boatwright's safe landing signal.
    for(float delay:{0.f,.91f,1.23f}){
        float ring=delay==0.f?.76f:.28f;
        note(734,731,ring,v*.51f,0,delay);
        note(1552,1548,ring*.53f,v*.28f,0,delay);
        note(2440,2430,.085f,v*.17f,1,delay);
    }break;
  case 20:note(490,485,.5f,v*.31f,1);note(330,326,.53f,v*.33f,1,.25f);break;
  case 12:note(330,440,.5f,v*.7f,0);note(494,659,.6f,v*.5f,0,.07f);note(659,880,.7f,v*.4f,0,.14f);break;
  default:note(440,440,.1f,v*.4f);break;
  }
 }
 float noise(){noiseState^=noiseState<<13;noiseState^=noiseState>>17;noiseState^=noiseState<<5;return float(noiseState&65535)/32767.5f-1.f;}
 void mix(int16_t* output,int frames){
  std::vector<Request> fresh;{std::lock_guard<std::mutex> lock(requestMutex);fresh.swap(requests);}
  for(const auto& r:fresh)event(r);
  music.conduct(score::Cue::decode(cue.load()));
  const float targetVolume=muted.load()?0.f:1.f;
  for(int frame=0;frame<frames;++frame){
   const auto song=music.sample();
   float sound=0;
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
   auto toSample=[&](float bed){
    float raw=(sound+bed)*currentVolume;
    return int16_t(std::clamp(raw,-.94f,.94f)*26000.f);
   };
   output[frame*2]=toSample(song.l);
   output[frame*2+1]=toSample(song.r);
  }
  voices.erase(std::remove_if(voices.begin(),voices.end(),[](const Voice& v){return v.delay<=0&&v.age>=v.duration;}),voices.end());
 }
 void fill(int index){mix(buffers[index].data(),Frames);}
 void run(){
  for(int i=0;i<BufferCount;++i){fill(i);waveOutWrite(device,&headers[i],sizeof(WAVEHDR));}
  while(!stop.load()){
   for(int i=0;i<BufferCount;++i)if(headers[i].dwFlags&WHDR_DONE){fill(i);waveOutWrite(device,&headers[i],sizeof(WAVEHDR));}
   std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }
 }
};
Audio::Audio(Mode mode):impl(std::make_unique<Impl>(mode)){}
void Audio::renderStereo(int16_t* out,int count){
 if(impl->offline&&out&&count>0)impl->mix(out,count);
}
Audio::~Audio()=default;
void Audio::play(int id,float volume){if(!impl->device&&!impl->offline)return;std::lock_guard<std::mutex> lock(impl->requestMutex);if(impl->requests.size()<64)impl->requests.push_back({id,volume});}
void Audio::setAmbient(const Game& g){impl->cue=score::scene(g).code();}
void Audio::setMuted(bool mute){impl->muted=mute;}
}
