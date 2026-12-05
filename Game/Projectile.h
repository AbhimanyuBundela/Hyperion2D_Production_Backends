#pragma once
#include "Engine/Math/Vec2.h"
#include "Engine/Physics/PhysicsWorld2D.h"
namespace game {class Projectile{public:h2d::Vec2 position{},velocity{};float lifetime{2};uint64_t mask{h2d::Collision::World|h2d::Collision::Enemy};bool active{true};void FixedUpdate(float dt,h2d::PhysicsWorld2D& p){lifetime-=dt;if(lifetime<=0){active=false;return;}auto next=position+velocity*dt;auto hit=p.RayCast(position,next,mask);if(hit.hit){active=false;return;}position=next;}};}
