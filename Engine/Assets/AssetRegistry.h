#pragma once
#include "Engine/Render/Renderer2D.h"
#include <string>
#include <string_view>
#include <unordered_map>
namespace h2d {
class AssetRegistry {
public:
    AssetID Register(std::string path);
    std::string_view Path(AssetID id) const;
private:
    AssetID nextId_{1};
    std::unordered_map<AssetID,std::string> paths_;
    std::unordered_map<std::string,AssetID> ids_;
};
}
