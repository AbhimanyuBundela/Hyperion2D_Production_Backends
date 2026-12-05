#pragma once
#include "Engine/Math/Vec2.h"
#include <cstdint>
namespace h2d {
using BodyID=uint64_t; enum class BodyType:uint8_t{Static,Kinematic,Dynamic};
struct BodyDef2D{BodyType type{BodyType::Static};Vec2 position{};float rotation{};bool fixedRotation{};};
struct BoxShapeDef2D{Vec2 halfExtents{.5f,.5f};float density{1};float friction{.3f};uint64_t category{1};uint64_t mask{~0ull};bool sensor{};};
struct RayHit{bool hit{};BodyID body{};Vec2 point{},normal{};float fraction{};};
class PhysicsWorld2D{public:virtual~PhysicsWorld2D()=default;virtual BodyID CreateBoxBody(const BodyDef2D&,const BoxShapeDef2D&)=0;virtual void DestroyBody(BodyID)=0;virtual void SetLinearVelocity(BodyID,Vec2)=0;virtual Vec2 GetPosition(BodyID)const=0;virtual Vec2 GetLinearVelocity(BodyID)const=0;virtual void Step(float)=0;virtual RayHit RayCast(Vec2,Vec2,uint64_t)=0;virtual bool OverlapBox(Rect,uint64_t)=0;};
class NullPhysicsWorld2D final:public PhysicsWorld2D{public:BodyID CreateBoxBody(const BodyDef2D&,const BoxShapeDef2D&)override{return++next_;}void DestroyBody(BodyID)override{}void SetLinearVelocity(BodyID,Vec2)override{}Vec2 GetPosition(BodyID)const override{return{};}Vec2 GetLinearVelocity(BodyID)const override{return{};}void Step(float)override{}RayHit RayCast(Vec2,Vec2,uint64_t)override{return{};}bool OverlapBox(Rect,uint64_t)override{return false;}private:BodyID next_{};};
namespace Collision{constexpr uint64_t World=1ull<<0,Player=1ull<<1,Enemy=1ull<<2,PlayerShot=1ull<<3,EnemyShot=1ull<<4,Pickup=1ull<<5,Trigger=1ull<<6;}
}
