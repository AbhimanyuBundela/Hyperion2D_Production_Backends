#include "Engine/World/World.h"
#include <stdexcept>
namespace h2d {
Entity World::Create(){
    uint32_t i;
    if(free_.empty()){
        i=static_cast<uint32_t>(generations_.size());
        generations_.push_back(1);
    }else{
        i=free_.back();
        free_.pop_back();
    }
    return{i,generations_[i]};
}
void World::Destroy(Entity e){
    if(!Alive(e))return;
    transforms_.erase(e.index);
    ++generations_[e.index];
    free_.push_back(e.index);
}
bool World::Alive(Entity e)const{
    return e.index<generations_.size()&&e.generation!=0&&generations_[e.index]==e.generation;
}
Transform& World::AddTransform(Entity e){
    if(!Alive(e))throw std::invalid_argument("Cannot add a transform to an invalid entity");
    return transforms_[e.index];
}
Transform* World::GetTransform(Entity e){
    if(!Alive(e))return nullptr;
    auto i=transforms_.find(e.index);
    return i==transforms_.end()?nullptr:&i->second;
}
}
