#pragma once
#include "Engine/World/Entity.h"
#include "Engine/Math/Vec2.h"
#include <algorithm>
namespace game {struct DamageInfo{float amount{1};h2d::Entity source{};h2d::Vec2 point{},direction{};};struct Health{float current{1},maximum{1};bool Apply(const DamageInfo&d){if(current<=0)return false;current=std::max(0.f,current-d.amount);return current<=0;}};struct WeaponDefinition{float fireInterval{.12f},projectileSpeed{320},damage{1},lifetime{2};int pellets{1};float spreadDegrees{};};struct WeaponState{float cooldown{};bool CanFire()const{return cooldown<=0;}void Tick(float dt){cooldown=std::max(0.f,cooldown-dt);}};}
