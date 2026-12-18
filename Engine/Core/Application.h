#pragma once
#include "Engine/Core/Base.h"
#include "Engine/Input/InputSystem.h"
#include "Engine/World/World.h"
#include "Engine/Render/Renderer2D.h"
#include "Engine/Physics/PhysicsWorld2D.h"
#include <memory>
namespace game { struct CharacterMotor2D; }
namespace h2d {class SDLPlatform;class SDLRenderer2D;class Box2DPhysicsWorld;class MiniaudioSystem;class Application final:NonCopyable{public:Application();~Application();bool Initialize();int Run(int maxFrames=0);void RequestQuit(){running_=false;}private:void FixedUpdate(float dt);void Render();bool running_{true};InputSystem input_;World world_;std::unique_ptr<SDLPlatform> platform_;std::unique_ptr<SDLRenderer2D> renderer_;std::unique_ptr<Box2DPhysicsWorld> physics_;std::unique_ptr<MiniaudioSystem> audio_;std::unique_ptr<game::CharacterMotor2D> characterMotor_;BodyID player_{};Camera2D camera_{};bool grounded_{};};}
