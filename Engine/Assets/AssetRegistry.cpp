#include "Engine/Assets/AssetRegistry.h"
#include <functional>
namespace h2d {AssetID AssetRegistry::Register(std::string p){AssetID id=std::hash<std::string>{}(p);paths_[id]=std::move(p);return id;}std::string_view AssetRegistry::Path(AssetID id)const{auto i=paths_.find(id);return i==paths_.end()?std::string_view{}:i->second;}}
