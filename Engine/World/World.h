#pragma once
#include "Engine/World/Entity.h"
#include "Engine/Math/Vec2.h"
#include <unordered_map>
#include <vector>
namespace h2d {struct Transform{Vec2 position{};float rotation{};Vec2 scale{1,1};};class World{public:Entity Create();void Destroy(Entity);bool Alive(Entity)const;Transform& AddTransform(Entity);Transform* GetTransform(Entity);private:std::vector<uint32_t> generations_{1};std::vector<uint32_t> free_;std::unordered_map<uint32_t,Transform> transforms_;};}
