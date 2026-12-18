#include "Game/CharacterMotor2D.h"
#include <algorithm>
#include <cmath>
namespace game {
void CharacterMotor2D::Attach(h2d::BodyID bodyId, float characterHalfHeight) {
    body = bodyId;
    halfHeight = std::max(0.0f, characterHalfHeight);
    velocity = {};
    grounded = false;
    coyoteTimer = 0.0f;
    jumpBufferTimer = 0.0f;
}

void CharacterMotor2D::Detach() {
    body = 0;
    velocity = {};
    grounded = false;
    coyoteTimer = 0.0f;
    jumpBufferTimer = 0.0f;
}

void CharacterMotor2D::Tick(float dt, float moveAxis, bool jumpPressed, bool jumpHeld, h2d::PhysicsWorld2D& physics) {
    if (body == 0 || !std::isfinite(dt) || dt <= 0.0f) {
        return;
    }

    dt = std::min(dt, 0.1f);
    moveAxis = std::clamp(moveAxis, -1.0f, 1.0f);

    const h2d::Vec2 position = physics.GetPosition(body);
    velocity = physics.GetLinearVelocity(body);

    const h2d::Vec2 groundStart{position.x, position.y + halfHeight - 0.02f};
    const h2d::Vec2 groundEnd{position.x, position.y + halfHeight + groundProbeDistance};
    const h2d::RayHit groundHit = physics.RayCast(groundStart, groundEnd, groundMask);
    grounded = velocity.y >= 0.0f && groundHit.hit && groundHit.normal.y <= -0.5f;

    coyoteTimer = grounded ? coyoteDuration : std::max(0.0f, coyoteTimer - dt);
    jumpBufferTimer = jumpPressed ? jumpBufferDuration : std::max(0.0f, jumpBufferTimer - dt);

    const float targetSpeed = moveAxis * runSpeed;
    const float acceleration = grounded ? groundAcceleration : airAcceleration;
    velocity.x += std::clamp(targetSpeed - velocity.x, -acceleration * dt, acceleration * dt);

    if (jumpBufferTimer > 0.0f && coyoteTimer > 0.0f) {
        velocity.y = -jumpSpeed;
        grounded = false;
        coyoteTimer = 0.0f;
        jumpBufferTimer = 0.0f;
    }

    if (!jumpHeld && velocity.y < -3.0f) {
        velocity.y = -3.0f;
    }

    velocity.y = std::min(velocity.y, maxFallSpeed);
    physics.SetLinearVelocity(body, velocity);
}
}
