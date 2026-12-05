#pragma once
#include "PhysicsWorld2D.h"
#include <box2d/box2d.h>
#include <unordered_map>
namespace h2d {class Box2DPhysicsWorld final:public PhysicsWorld2D{public:explicit Box2DPhysicsWorld(Vec2 gravity={0,9.8f});~Box2DPhysicsWorld();BodyID CreateBoxBody(const BodyDef2D&,const BoxShapeDef2D&)override;void DestroyBody(BodyID)override;void SetLinearVelocity(BodyID,Vec2)override;Vec2 GetPosition(BodyID)const override;Vec2 GetLinearVelocity(BodyID)const override;void Step(float)override;RayHit RayCast(Vec2,Vec2,uint64_t)override;bool OverlapBox(Rect,uint64_t)override;private:b2WorldId world_{b2_nullWorldId};BodyID next_{1};std::unordered_map<BodyID,b2BodyId> bodies_;};}
