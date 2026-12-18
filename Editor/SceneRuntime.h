#pragma once
#include "ProjectData.h"
#include <box2d/box2d.h>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace h2d::editor {

enum class RuntimeState {
    Stopped,
    Playing,
    Paused
};

class SceneRuntime {
public:
    bool Start(const Project& project, std::string& error);
    void Stop();
    void Pause();
    void Resume();
    void Update(float deltaTime, float horizontalAxis, bool jumpPressed);
    bool StepFrame(float horizontalAxis, bool jumpPressed);

    RuntimeState State() const { return state_; }
    const std::vector<Entity>& Entities() const { return entities_; }

private:
    struct BodyBinding {
        std::size_t entityIndex{};
        b2BodyId body{b2_nullBodyId};
    };

    void SimulateStep(float horizontalAxis, bool jumpPressed);
    void SynchronizeTransforms();

    static constexpr float PixelsPerMeter = 100.f;
    static constexpr float FixedTimeStep = 1.f / 60.f;

    b2WorldId world_{b2_nullWorldId};
    std::vector<Entity> entities_;
    std::vector<BodyBinding> bodies_;
    RuntimeState state_{RuntimeState::Stopped};
    float accumulator_{};
};

}
