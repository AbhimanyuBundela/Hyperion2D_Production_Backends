#include "Game/CharacterMotor2D.h"
#include <algorithm>
namespace game {void CharacterMotor2D::Tick(float dt,float axis,bool jump,h2d::PhysicsWorld2D&){constexpr float run=110,accel=900,gravity=700,maxFall=300;float target=axis*run;velocity.x+=std::clamp(target-velocity.x,-accel*dt,accel*dt);velocity.y=std::min(velocity.y+gravity*dt,maxFall);coyote=grounded?.08f:std::max(0.f,coyote-dt);jumpBuffer=jump?.10f:std::max(0.f,jumpBuffer-dt);if(jumpBuffer>0&&coyote>0){velocity.y=-240;grounded=false;jumpBuffer=coyote=0;}}}
