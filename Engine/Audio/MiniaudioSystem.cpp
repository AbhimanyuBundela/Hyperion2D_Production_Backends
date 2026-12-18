#define MINIAUDIO_IMPLEMENTATION
#include "MiniaudioSystem.h"
#include "Engine/Core/Log.h"
#include <miniaudio.h>
#include <algorithm>
#include <cmath>
namespace h2d {
MiniaudioSystem::MiniaudioSystem() {
    engine_=new ma_engine;
    ma_engine_config config=ma_engine_config_init();
    if(ma_engine_init(&config,engine_)==MA_SUCCESS) {
        ready_=true;
    } else {
        Log(LogLevel::Error,"miniaudio engine initialization failed");
        delete engine_;
        engine_=nullptr;
    }
}

MiniaudioSystem::~MiniaudioSystem() {
    for(auto& [id,sound]:voices_) {
        (void)id;
        ma_sound_uninit(sound.get());
    }
    voices_.clear();
    if(engine_) {
        ma_engine_uninit(engine_);
        delete engine_;
    }
}

SoundHandle MiniaudioSystem::LoadSound(std::string_view path) {
    if(!ready_||path.empty()) return {};
    const uint64_t id=nextSound_++;
    sounds_[id]={std::string(path)};
    return {id};
}

void MiniaudioSystem::UnloadSound(SoundHandle handle) {
    if(handle) sounds_.erase(handle.id);
}

VoiceID MiniaudioSystem::PlayOneShot(SoundHandle handle,float volume,AudioBus) {
    auto it=sounds_.find(handle.id);
    if(!ready_||it==sounds_.end()) return 0;
    auto sound=std::make_unique<ma_sound>();
    if(ma_sound_init_from_file(engine_,it->second.path.c_str(),0,nullptr,nullptr,sound.get())!=MA_SUCCESS) return 0;
    const float safeVolume=std::isfinite(volume)?std::clamp(volume,0.0f,1.0f):0.0f;
    ma_sound_set_volume(sound.get(),safeVolume);
    if(ma_sound_start(sound.get())!=MA_SUCCESS) {
        ma_sound_uninit(sound.get());
        return 0;
    }
    const uint64_t id=nextVoice_++;
    voices_.emplace(id,std::move(sound));
    return id;
}

void MiniaudioSystem::Stop(VoiceID id) {
    auto it=voices_.find(id);
    if(it==voices_.end()) return;
    ma_sound_stop(it->second.get());
    ma_sound_uninit(it->second.get());
    voices_.erase(it);
}

void MiniaudioSystem::SetMasterVolume(float volume) {
    if(!engine_) return;
    const float safeVolume=std::isfinite(volume)?std::clamp(volume,0.0f,1.0f):0.0f;
    ma_engine_set_volume(engine_,safeVolume);
}

void MiniaudioSystem::Update() {
    if(!ready_) return;
    for(auto it=voices_.begin();it!=voices_.end();) {
        if(ma_sound_at_end(it->second.get())) {
            ma_sound_uninit(it->second.get());
            it=voices_.erase(it);
        } else {
            ++it;
        }
    }
}
}
