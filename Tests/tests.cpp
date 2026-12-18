#include "Engine/Math/Vec2.h"
#include "Engine/World/World.h"
#include "Engine/Animation/Animation.h"
#include "Engine/Input/InputSystem.h"
#include "Engine/Physics/Box2DPhysicsWorld.h"
#include "Engine/Audio/AudioSystem.h"
#include "Engine/Assets/AssetRegistry.h"
#include "Game/CharacterMotor2D.h"
#include <cassert>
#include <cmath>
#include <stdexcept>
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
    World world;
    Entity invalid{};
    assert(!world.Alive(invalid));
    assert(world.GetTransform(invalid)==nullptr);
    bool rejectedDefault=false;
    try{
        world.AddTransform(invalid);
    }catch(const std::invalid_argument&){
        rejectedDefault=true;
    }
    assert(rejectedDefault);
    auto entity=world.Create();
    assert(world.Alive(entity));
    auto& originalTransform=world.AddTransform(entity);
    originalTransform.position={12,24};
    assert(world.GetTransform(entity)!=nullptr);
    world.Destroy(entity);
    assert(!world.Alive(entity));
    assert(world.GetTransform(entity)==nullptr);
    auto replacement=world.Create();
    assert(replacement.index==entity.index);
    assert(replacement.generation!=entity.generation);
    auto& replacementTransform=world.AddTransform(replacement);
    replacementTransform.position={3,6};
    assert(world.GetTransform(replacement)!=nullptr);
    assert(world.GetTransform(entity)==nullptr);
    bool rejectedStale=false;
    try{
        world.AddTransform(entity);
    }catch(const std::invalid_argument&){
        rejectedStale=true;
    }
    assert(rejectedStale);
    AnimationClip clip{{{{0,0,1,1},.1f},{{1,0,1,1},.1f}},true};
    Animator animator;
    TickAnimator(animator,clip,.11f);
    assert(animator.frame==1);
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
    Box2DPhysicsWorld movementPhysics({0,18.0f});
    movementPhysics.CreateBoxBody({BodyType::Static,{0,2.0f},0},{{5.0f,.5f},1,.7f,Collision::World,~0ull,false});
    BodyID player=movementPhysics.CreateBoxBody({BodyType::Dynamic,{0,.89f},0,true},{{.35f,.6f},1,0.0f,Collision::Player,Collision::World,false});
    game::CharacterMotor2D motor;
    motor.Attach(player,.6f);
    motor.Tick(1.0f/60.0f,1.0f,false,true,movementPhysics);
    assert(motor.grounded);
    assert(motor.velocity.x>0.0f&&motor.velocity.x<motor.runSpeed);
    motor.Tick(1.0f/60.0f,0.0f,true,true,movementPhysics);
    assert(!motor.grounded);
    assert(motor.velocity.y< -motor.jumpSpeed*.9f);
    motor.Tick(1.0f/60.0f,0.0f,false,false,movementPhysics);
    assert(std::abs(motor.velocity.y+3.0f)<0.001f);
    motor.Detach();
    assert(motor.body==0&&!motor.grounded);
    motor.Tick(1.0f/60.0f,1.0f,true,true,movementPhysics);
    assert(motor.velocity.LengthSq()==0.0f);
    NullAudioSystem nullAudio;
    SoundHandle sound=nullAudio.LoadSound("test.wav");
    assert(sound);
    VoiceID voice=nullAudio.PlayOneShot(sound,1.0f,AudioBus::Sfx);
    assert(voice!=0);
    nullAudio.Update();
    nullAudio.Stop(voice);
    nullAudio.UnloadSound(sound);
    nullAudio.SetMasterVolume(0.5f);
    return 0;
}
