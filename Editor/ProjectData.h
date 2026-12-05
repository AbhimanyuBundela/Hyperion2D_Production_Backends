#pragma once
#include <filesystem>
#include <string>
#include <vector>
#include <cstdint>
namespace h2d::editor {
struct Asset { std::uint64_t id{}; std::string relativePath; };
enum class BodyType : int { Static=0, Dynamic=1, Kinematic=2 };
struct Entity {
 std::uint64_t id{}; std::string name="Entity"; std::uint64_t textureId{};
 float x=100,y=100,w=96,h=96,angle=0;
 bool sprite=true, camera=false, rigidbody=false, collider=false, player=false;
 BodyType bodyType=BodyType::Static;
 float gravityScale=1, linearDamping=0, friction=.5f, restitution=0;
 bool sensor=false; float moveSpeed=260, jumpImpulse=7.5f;
};
class Project {
public:
 bool Create(const std::filesystem::path& folder, const std::string& name, std::string& error);
 bool Open(const std::filesystem::path& folder, std::string& error);
 bool Save(std::string& error) const;
 bool Import(const std::filesystem::path& source, std::string& error);
 Entity& AddEntity();
 bool Ready() const { return !root.empty(); }
 const Asset* FindAsset(std::uint64_t id) const;
 std::filesystem::path root;
 std::string name;
 std::vector<Asset> assets;
 std::vector<Entity> entities;
 std::uint64_t nextId=1;
};
}
