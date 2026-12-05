#pragma once
#include <array>
#include <cstddef>
namespace h2d {
enum class Action:unsigned char{MoveLeft,MoveRight,MoveUp,MoveDown,Jump,Fire,Crouch,Pause,Count};
struct ActionState{float value{};bool down{},pressed{},released{};};
class InputSystem{public:void BeginFrame();void Set(Action,float,bool);const ActionState& Get(Action)const;private:std::array<ActionState,(size_t)Action::Count> states_{};};
}
