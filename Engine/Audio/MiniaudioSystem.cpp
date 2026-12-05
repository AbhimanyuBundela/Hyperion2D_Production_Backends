#define MINIAUDIO_IMPLEMENTATION
#include "MiniaudioSystem.h"
#include "Engine/Core/Log.h"
#include <miniaudio.h>
namespace h2d {
MiniaudioSystem::MiniaudioSystem(){engine_=new ma_engine;ma_engine_config c=ma_engine_config_init();if(ma_engine_init(&c,engine_)==MA_SUCCESS)ready_=true;else{Log(LogLevel::Error,"miniaudio engine initialization failed");delete engine_;engine_=nullptr;}}
MiniaudioSystem::~MiniaudioSystem(){for(auto& [id,s]:voices_){(void)id;ma_sound_uninit(s.get());}voices_.clear();if(engine_){ma_engine_uninit(engine_);delete engine_;}}
SoundHandle MiniaudioSystem::LoadSound(std::string_view p){if(!ready_)return{};uint64_t id=nextSound_++;sounds_[id]={std::string(p)};return{id};}
void MiniaudioSystem::UnloadSound(SoundHandle h){sounds_.erase(h.id);}
VoiceID MiniaudioSystem::PlayOneShot(SoundHandle h,float volume,AudioBus){auto it=sounds_.find(h.id);if(!ready_||it==sounds_.end())return 0;auto sound=std::make_unique<ma_sound>();if(ma_sound_init_from_file(engine_,it->second.path.c_str(),0,nullptr,nullptr,sound.get())!=MA_SUCCESS)return 0;ma_sound_set_volume(sound.get(),volume);if(ma_sound_start(sound.get())!=MA_SUCCESS){ma_sound_uninit(sound.get());return 0;}uint64_t id=nextVoice_++;voices_[id]=std::move(sound);return id;}
void MiniaudioSystem::Stop(VoiceID id){auto it=voices_.find(id);if(it!=voices_.end()){ma_sound_stop(it->second.get());ma_sound_uninit(it->second.get());voices_.erase(it);}}
void MiniaudioSystem::SetMasterVolume(float v){if(engine_)ma_engine_set_volume(engine_,v);}
}
