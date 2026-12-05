#include "Engine/Core/Application.h"
#include "Engine/Core/Clock.h"
#include "Engine/Core/Log.h"
#include "Engine/Platform/SDLPlatform.h"
#include "Engine/Render/SDLRenderer2D.h"
#include "Engine/Physics/Box2DPhysicsWorld.h"
#include "Engine/Audio/MiniaudioSystem.h"
#include <algorithm>
namespace h2d {
Application::Application()=default;Application::~Application()=default;
bool Application::Initialize(){
 platform_=std::make_unique<SDLPlatform>();if(!platform_->Initialize("Hyperion2D - Playable Vertical Slice",1280,720))return false;
 renderer_=std::make_unique<SDLRenderer2D>();if(!renderer_->Initialize(platform_->Window()))return false;
 physics_=std::make_unique<Box2DPhysicsWorld>(Vec2{0,18.f});audio_=std::make_unique<MiniaudioSystem>();
 // Stage geometry: floor and platforms, all in meters.
 physics_->CreateBoxBody({BodyType::Static,{0,5},0,false},{{12,.5f},1,.7f,Collision::World,~0ull,false});
 physics_->CreateBoxBody({BodyType::Static,{5,2.8f},0,false},{{2,.25f},1,.7f,Collision::World,~0ull,false});
 physics_->CreateBoxBody({BodyType::Static,{-5,3.5f},0,false},{{1.5f,.25f},1,.7f,Collision::World,~0ull,false});
 physics_->CreateBoxBody({BodyType::Static,{10,1.8f},0,false},{{1.5f,.25f},1,.7f,Collision::World,~0ull,false});
 player_=physics_->CreateBoxBody({BodyType::Dynamic,{-8,2},0,true},{{.35f,.6f},1,.0f,Collision::Player,Collision::World,false});
 camera_.zoom=64.f;Log(LogLevel::Info,"Hyperion2D playable vertical slice initialized | Move: A/D or arrows | Jump: Space");return true;
}
void Application::FixedUpdate(float dt){
 Vec2 p=physics_->GetPosition(player_);Vec2 v=physics_->GetLinearVelocity(player_);
 const bool left=input_.Get(Action::MoveLeft).down,right=input_.Get(Action::MoveRight).down;float axis=(right?1.f:0.f)-(left?1.f:0.f);
 grounded_=physics_->RayCast({p.x,p.y+.55f},{p.x,p.y+.72f},Collision::World).hit;
 coyote_=grounded_?.10f:std::max(0.f,coyote_-dt);if(input_.Get(Action::Jump).pressed)jumpBuffer_=.12f;else jumpBuffer_=std::max(0.f,jumpBuffer_-dt);
 const float target=axis*6.f;const float accel=grounded_?42.f:24.f;v.x+=std::clamp(target-v.x,-accel*dt,accel*dt);
 if(jumpBuffer_>0&&coyote_>0){v.y=-8.2f;jumpBuffer_=0;coyote_=0;grounded_=false;}
 if(!input_.Get(Action::Jump).down&&v.y<-3.f)v.y=-3.f;physics_->SetLinearVelocity(player_,v);physics_->Step(dt);
 p=physics_->GetPosition(player_);float look=std::clamp(v.x*.35f,-2.f,2.f);camera_.position.x+=(p.x+look-camera_.position.x)*std::min(1.f,dt*5.f);camera_.position.y+=(2.4f-camera_.position.y)*std::min(1.f,dt*4.f);camera_.position.x=std::clamp(camera_.position.x,-8.f,8.f);
}
void Application::Render(){
 int w=1280,h=720;platform_->GetDrawableSize(w,h);camera_.viewport={(float)w,(float)h};renderer_->BeginFrame();
 // Background bands.
 renderer_->SubmitRect({{-30,-10,60,20},{18,23,36,255},-20,false});renderer_->SubmitRect({{-30,4.5f,60,10},{24,31,44,255},-19,false});
 // Stage geometry.
 renderer_->SubmitRect({{-12,4.5f,24,1},{67,83,104,255},0,false});renderer_->SubmitRect({{3,2.55f,4,.5f},{74,92,116,255},0,false});renderer_->SubmitRect({{-6.5f,3.25f,3,.5f},{74,92,116,255},0,false});renderer_->SubmitRect({{8.5f,1.55f,3,.5f},{74,92,116,255},0,false});
 // Decorative grid/markers make camera motion obvious.
 for(int x=-12;x<=12;x+=2)renderer_->SubmitRect({{(float)x,4.35f,.04f,.15f},{125,145,165,255},1,false});
 Vec2 p=physics_->GetPosition(player_);Color pc=grounded_?Color{64,210,150,255}:Color{255,190,80,255};renderer_->SubmitRect({{p.x-.35f,p.y-.6f,.7f,1.2f},pc,5,false});
 // Player facing/aim marker and simple HUD bars in screen space.
 Vec2 v=physics_->GetLinearVelocity(player_);float face=v.x<-.05f?-1.f:1.f;renderer_->SubmitRect({{p.x+(face>0?.22f:-.32f),p.y-.25f,.1f,.12f},{235,245,255,255},6,false});
 renderer_->SubmitRect({{20,20,300,44},{20,24,32,230},100,true});renderer_->SubmitRect({{30,30,grounded_?180.f:100.f,24},grounded_?Color{64,210,150,255}:Color{255,190,80,255},101,true});
 renderer_->Flush(camera_);renderer_->EndFrame();
}
int Application::Run(int maxFrames){double previous=ClockSeconds(),acc=0;constexpr double fixed=1.0/60.0;int frames=0;while(running_&&(maxFrames<=0||frames<maxFrames)){double now=ClockSeconds();double dt=std::min(now-previous,.25);previous=now;input_.BeginFrame();if(!platform_->PumpEvents(input_))running_=false;if(input_.Get(Action::Pause).pressed)running_=false;acc+=dt;int steps=0;while(acc>=fixed&&steps<5){FixedUpdate((float)fixed);acc-=fixed;++steps;}Render();++frames;}return 0;}
}
