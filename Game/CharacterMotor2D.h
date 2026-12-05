#pragma once
#include "Engine/Math/Vec2.h"
#include "Engine/Physics/PhysicsWorld2D.h"
namespace game {struct CharacterMotor2D{h2d::Vec2 velocity{};bool grounded{};float coyote{},jumpBuffer{};void Tick(float,float,bool,h2d::PhysicsWorld2D&);};}
