#pragma once
#include "Engine/Math/Vec2.h"
#include "Engine/Physics/PhysicsWorld2D.h"
namespace game {
struct CharacterMotor2D {
    h2d::BodyID body{};
    h2d::Vec2 velocity{};
    bool grounded{};
    float coyoteTimer{};
    float jumpBufferTimer{};
    float halfHeight{0.6f};
    float groundProbeDistance{0.18f};
    float runSpeed{6.0f};
    float groundAcceleration{42.0f};
    float airAcceleration{24.0f};
    float jumpSpeed{8.2f};
    float maxFallSpeed{25.0f};
    float coyoteDuration{0.10f};
    float jumpBufferDuration{0.12f};
    uint64_t groundMask{h2d::Collision::World};

    void Attach(h2d::BodyID bodyId, float characterHalfHeight = 0.6f);
    void Detach();
    void Tick(float dt, float moveAxis, bool jumpPressed, bool jumpHeld, h2d::PhysicsWorld2D& physics);
};
}
