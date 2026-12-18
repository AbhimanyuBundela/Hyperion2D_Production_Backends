#include "SceneRuntime.h"
#include <algorithm>
#include <cmath>

namespace h2d::editor {

bool SceneRuntime::Start(const Project& project, std::string& error) {
    if (!project.Ready()) {
        error = "Open a project before starting the scene";
        return false;
    }

    Stop();
    entities_ = project.entities;

    b2WorldDef worldDefinition = b2DefaultWorldDef();
    worldDefinition.gravity = {0.f, 9.8f};
    world_ = b2CreateWorld(&worldDefinition);
    if (B2_IS_NULL(world_)) {
        entities_.clear();
        error = "Could not create the scene physics world";
        return false;
    }

    for (std::size_t index = 0; index < entities_.size(); ++index) {
        const Entity& entity = entities_[index];
        if (!entity.rigidbody) continue;

        b2BodyDef bodyDefinition = b2DefaultBodyDef();
        bodyDefinition.type = entity.bodyType == BodyType::Dynamic
            ? b2_dynamicBody
            : entity.bodyType == BodyType::Kinematic
                ? b2_kinematicBody
                : b2_staticBody;
        bodyDefinition.position = {
            (entity.x + entity.w * 0.5f) / PixelsPerMeter,
            (entity.y + entity.h * 0.5f) / PixelsPerMeter
        };
        bodyDefinition.rotation = b2MakeRot(entity.angle * 0.017453292519943295f);
        bodyDefinition.gravityScale = entity.gravityScale;
        bodyDefinition.linearDamping = entity.linearDamping;

        const b2BodyId body = b2CreateBody(world_, &bodyDefinition);
        bodies_.push_back({index, body});

        if (entity.collider) {
            const b2Polygon polygon = b2MakeBox(
                std::max(0.01f, entity.w * 0.5f / PixelsPerMeter),
                std::max(0.01f, entity.h * 0.5f / PixelsPerMeter));
            b2ShapeDef shapeDefinition = b2DefaultShapeDef();
            shapeDefinition.material.friction = entity.friction;
            shapeDefinition.material.restitution = entity.restitution;
            shapeDefinition.isSensor = entity.sensor;
            b2CreatePolygonShape(body, &shapeDefinition, &polygon);
        }
    }

    accumulator_ = 0.f;
    state_ = RuntimeState::Playing;
    error.clear();
    return true;
}

void SceneRuntime::Stop() {
    if (B2_IS_NON_NULL(world_)) {
        b2DestroyWorld(world_);
        world_ = b2_nullWorldId;
    }
    bodies_.clear();
    entities_.clear();
    accumulator_ = 0.f;
    state_ = RuntimeState::Stopped;
}

void SceneRuntime::Pause() {
    if (state_ == RuntimeState::Playing) state_ = RuntimeState::Paused;
}

void SceneRuntime::Resume() {
    if (state_ == RuntimeState::Paused) state_ = RuntimeState::Playing;
}

void SceneRuntime::Update(float deltaTime, float horizontalAxis, bool jumpPressed) {
    if (state_ != RuntimeState::Playing || !std::isfinite(deltaTime) || deltaTime <= 0.f)
        return;

    accumulator_ = std::min(accumulator_ + std::min(deltaTime, 0.25f), 0.25f);
    bool applyJump = jumpPressed;
    int steps = 0;
    while (accumulator_ >= FixedTimeStep && steps < 5) {
        SimulateStep(horizontalAxis, applyJump);
        applyJump = false;
        accumulator_ -= FixedTimeStep;
        ++steps;
    }
    SynchronizeTransforms();
}

bool SceneRuntime::StepFrame(float horizontalAxis, bool jumpPressed) {
    if (state_ != RuntimeState::Paused) return false;
    SimulateStep(horizontalAxis, jumpPressed);
    SynchronizeTransforms();
    accumulator_ = 0.f;
    return true;
}

void SceneRuntime::SimulateStep(float horizontalAxis, bool jumpPressed) {
    const float axis = std::clamp(horizontalAxis, -1.f, 1.f);

    for (const BodyBinding& binding : bodies_) {
        Entity& entity = entities_[binding.entityIndex];
        if (!entity.player || entity.bodyType != BodyType::Dynamic) continue;

        b2Vec2 velocity = b2Body_GetLinearVelocity(binding.body);
        velocity.x = axis * entity.moveSpeed / PixelsPerMeter;

        if (jumpPressed) {
            const b2Vec2 position = b2Body_GetPosition(binding.body);
            struct GroundHit {
                b2BodyId self;
                bool grounded{};
            } hit{binding.body, false};

            const auto callback = [](b2ShapeId shape, b2Vec2, b2Vec2, float, void* context) -> float {
                auto* groundHit = static_cast<GroundHit*>(context);
                if (B2_ID_EQUALS(b2Shape_GetBody(shape), groundHit->self)) return -1.f;
                groundHit->grounded = true;
                return 0.f;
            };

            const b2QueryFilter filter = b2DefaultQueryFilter();
            b2World_CastRay(
                world_,
                {position.x, position.y + entity.h * 0.5f / PixelsPerMeter - 0.01f},
                {0.f, 0.08f},
                filter,
                callback,
                &hit);

            if (hit.grounded) velocity.y = -entity.jumpImpulse;
        }

        b2Body_SetLinearVelocity(binding.body, velocity);
    }

    b2World_Step(world_, FixedTimeStep, 4);
}

void SceneRuntime::SynchronizeTransforms() {
    for (const BodyBinding& binding : bodies_) {
        Entity& entity = entities_[binding.entityIndex];
        const b2Vec2 position = b2Body_GetPosition(binding.body);
        entity.x = position.x * PixelsPerMeter - entity.w * 0.5f;
        entity.y = position.y * PixelsPerMeter - entity.h * 0.5f;
        entity.angle = b2Rot_GetAngle(b2Body_GetRotation(binding.body)) * 57.29577951308232f;
    }
}

}
