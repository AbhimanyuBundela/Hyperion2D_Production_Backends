#pragma once
#include <cstdint>
#include <string_view>
namespace h2d {
using VoiceID=uint64_t;
struct SoundHandle {
    uint64_t id{};
    explicit operator bool() const { return id!=0; }
};
enum class AudioBus:uint8_t { Master,Music,Sfx,UI };
class AudioSystem {
public:
    virtual ~AudioSystem()=default;
    virtual SoundHandle LoadSound(std::string_view)=0;
    virtual void UnloadSound(SoundHandle)=0;
    virtual VoiceID PlayOneShot(SoundHandle,float,AudioBus)=0;
    virtual void Stop(VoiceID)=0;
    virtual void SetMasterVolume(float)=0;
    virtual void Update()=0;
};
class NullAudioSystem final:public AudioSystem {
public:
    SoundHandle LoadSound(std::string_view) override { return {++sound_}; }
    void UnloadSound(SoundHandle) override {}
    VoiceID PlayOneShot(SoundHandle,float,AudioBus) override { return ++voice_; }
    void Stop(VoiceID) override {}
    void SetMasterVolume(float) override {}
    void Update() override {}
private:
    uint64_t sound_{},voice_{};
};
}
