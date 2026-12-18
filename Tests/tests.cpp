#include "Engine/Math/Vec2.h"
#include "Engine/World/World.h"
#include "Engine/Animation/Animation.h"
#include "Engine/Input/InputSystem.h"
#include "Engine/Physics/Box2DPhysicsWorld.h"
#include <cassert>
#include <stdexcept>
int main(){
    using namespace h2d;
    Vec2 a{3,4};
    assert(a.Length()==5);
    World w;
    Entity invalid{};
    assert(!w.Alive(invalid));
    assert(w.GetTransform(invalid)==nullptr);
    bool rejectedDefault=false;
    try{
        w.AddTransform(invalid);
    }catch(const std::invalid_argument&){
        rejectedDefault=true;
    }
    assert(rejectedDefault);
    auto e=w.Create();
    assert(w.Alive(e));
    auto& oldTransform=w.AddTransform(e);
    oldTransform.position={12,24};
    assert(w.GetTransform(e)!=nullptr);
    w.Destroy(e);
    assert(!w.Alive(e));
    assert(w.GetTransform(e)==nullptr);
    auto replacement=w.Create();
    assert(replacement.index==e.index);
    assert(replacement.generation!=e.generation);
    auto& newTransform=w.AddTransform(replacement);
    newTransform.position={3,6};
    assert(w.GetTransform(replacement)!=nullptr);
    assert(w.GetTransform(e)==nullptr);
    bool rejected=false;
    try{
        w.AddTransform(e);
    }catch(const std::invalid_argument&){
        rejected=true;
    }
    assert(rejected);
    AnimationClip c{{{{0,0,1,1},.1f},{{1,0,1,1},.1f}},true};
    Animator an;
    TickAnimator(an,c,.11f);
    assert(an.frame==1);
    InputSystem input;
    input.BeginFrame();
    input.Set(Action::Jump,1,true);
    assert(input.Get(Action::Jump).pressed);
    input.BeginFrame();
    assert(input.Get(Action::Jump).down&&!input.Get(Action::Jump).pressed);
    Box2DPhysicsWorld physics({0,0});
    BodyID wall=physics.CreateBoxBody({BodyType::Static,{2,0},0},{{.5f,2},1,.3f,Collision::World,~0ull,false});
    auto hit=physics.RayCast({0,0},{4,0},Collision::World);
    assert(hit.hit&&hit.body==wall);
    assert(physics.OverlapBox({1.5f,-.5f,1,1},Collision::World));
    return 0;
}
