#include "Engine/Assets/AssetRegistry.h"
#include <utility>
namespace h2d {
AssetID AssetRegistry::Register(std::string path){
    if(path.empty())return 0;
    auto existing=ids_.find(path);
    if(existing!=ids_.end())return existing->second;
    if(nextId_==0)return 0;
    const AssetID id=nextId_++;
    ids_.emplace(path,id);
    paths_.emplace(id,std::move(path));
    return id;
}
std::string_view AssetRegistry::Path(AssetID id)const{
    auto it=paths_.find(id);
    return it==paths_.end()?std::string_view{}:it->second;
}
}
