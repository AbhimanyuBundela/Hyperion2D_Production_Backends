#include "Engine/Input/InputSystem.h"
namespace h2d {void InputSystem::BeginFrame(){for(auto& s:states_){s.pressed=false;s.released=false;}} void InputSystem::Set(Action a,float v,bool d){auto& s=states_[(size_t)a];s.pressed=d&&!s.down;s.released=!d&&s.down;s.down=d;s.value=v;} const ActionState& InputSystem::Get(Action a)const{return states_[(size_t)a];}}
