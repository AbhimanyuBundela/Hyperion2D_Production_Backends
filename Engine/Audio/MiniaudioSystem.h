#pragma once
#include "AudioSystem.h"
#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
struct ma_engine;
struct ma_sound;
namespace h2d {
class MiniaudioSystem final:public AudioSystem {
public:
    MiniaudioSystem();
    ~MiniaudioSystem();
    bool IsReady() const { return ready_; }
    SoundHandle LoadSound(std::string_view) override;
    void UnloadSound(SoundHandle) override;
    VoiceID PlayOneShot(SoundHandle,float,AudioBus) override;
    void Stop(VoiceID) override;
    void SetMasterVolume(float) override;
    void Update() override;
    size_t ActiveVoiceCount() const { return voices_.size(); }
private:
    struct SoundAsset { std::string path; };
    ma_engine* engine_{};
    bool ready_{};
    uint64_t nextSound_{1},nextVoice_{1};
    std::unordered_map<uint64_t,SoundAsset> sounds_;
    std::unordered_map<uint64_t,std::unique_ptr<ma_sound>> voices_;
};
}
