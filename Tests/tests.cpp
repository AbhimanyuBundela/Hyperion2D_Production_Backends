#include "Engine/Math/Vec2.h"
#include "Engine/World/World.h"
#include "Engine/Animation/Animation.h"
#include "Engine/Input/InputSystem.h"
#include "Engine/Physics/Box2DPhysicsWorld.h"
#include "Engine/Assets/AssetRegistry.h"
#include <cassert>
int main(){
    using namespace h2d;
    Vec2 a{3,4};
    assert(a.Length()==5);
    AssetRegistry assets;
    assert(assets.Register("")==0);
    const AssetID hero=assets.Register("Assets/hero.png");
    const AssetID enemy=assets.Register("Assets/enemy.png");
    assert(hero!=0);
    assert(enemy!=0);
    assert(hero!=enemy);
    assert(assets.Register("Assets/hero.png")==hero);
    assert(assets.Path(hero)=="Assets/hero.png");
    assert(assets.Path(enemy)=="Assets/enemy.png");
    assert(assets.Path(9999).empty());
    World w;
    auto e=w.Create();
    assert(w.Alive(e));
    w.Destroy(e);
    assert(!w.Alive(e));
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
