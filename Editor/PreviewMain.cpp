#include "ProjectData.h"
#include "TextureLoader.h"
#include <SDL3/SDL.h>
#include <filesystem>
#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <box2d/box2d.h>
#include <vector>
using namespace h2d::editor;
int main(int argc,char** argv){
 if(argc<2){std::cerr<<"Usage: Hyperion2DPreview <project-folder>\n";return 2;}
 Project project;std::string error;
 if(!project.Open(argv[1],error)){std::cerr<<"Project: "<<error<<'\n';return 3;}
 if(!SDL_Init(SDL_INIT_VIDEO|SDL_INIT_EVENTS)){std::cerr<<SDL_GetError()<<'\n';return 4;}
 SDL_Window* window=SDL_CreateWindow(("Hyperion2D Preview - "+project.name).c_str(),1280,720,SDL_WINDOW_RESIZABLE);
 if(!window){std::cerr<<SDL_GetError()<<'\n';SDL_Quit();return 5;}
 SDL_Renderer* renderer=SDL_CreateRenderer(window,nullptr);
 if(!renderer){std::cerr<<SDL_GetError()<<'\n';SDL_DestroyWindow(window);SDL_Quit();return 6;}
 std::unordered_map<std::uint64_t,SDL_Texture*> textures;
 for(const auto& asset:project.assets){auto* texture=LoadEditorTexture(renderer,project.root/asset.relativePath);if(texture)textures.emplace(asset.id,texture);else std::cerr<<"Missing/invalid texture: "<<asset.relativePath<<'\n';}
 // Box2D world is constructed from serialized components, not editor-only state.
 constexpr float pixelsPerMeter=100.f;
 b2WorldDef worldDef=b2DefaultWorldDef();worldDef.gravity={0,9.8f};
 b2WorldId world=b2CreateWorld(&worldDef);
 struct BodyBinding {size_t index; b2BodyId id;};std::vector<BodyBinding> bodies;
 for(size_t i=0;i<project.entities.size();++i){const auto& e=project.entities[i];if(!e.rigidbody)continue;
   b2BodyDef def=b2DefaultBodyDef();def.type=e.bodyType==BodyType::Dynamic?b2_dynamicBody:e.bodyType==BodyType::Kinematic?b2_kinematicBody:b2_staticBody;
   def.position={(e.x+e.w*.5f)/pixelsPerMeter,(e.y+e.h*.5f)/pixelsPerMeter};def.rotation=b2MakeRot(e.angle*3.1415926535f/180.f);
   def.gravityScale=e.gravityScale;def.linearDamping=e.linearDamping;
   b2BodyId id=b2CreateBody(world,&def);bodies.push_back({i,id});
   if(e.collider){b2Polygon box=b2MakeBox(std::max(.01f,e.w*.5f/pixelsPerMeter),std::max(.01f,e.h*.5f/pixelsPerMeter));
      b2ShapeDef shape=b2DefaultShapeDef();shape.material.friction=e.friction;shape.material.restitution=e.restitution;shape.isSensor=e.sensor;b2CreatePolygonShape(id,&shape,&box);}
 }
 float accumulator=0.f;
 bool running=true;float cameraX=0,cameraY=0,zoom=1;
 bool followPlayer=true;
 bool cameraInitialized=false;
 constexpr float followSpeed=6.0f;
 std::uint64_t last=SDL_GetTicks();
 while(running){bool jumpPressed=false;SDL_Event ev;while(SDL_PollEvent(&ev)){
   if(ev.type==SDL_EVENT_QUIT||ev.type==SDL_EVENT_WINDOW_CLOSE_REQUESTED)running=false;
   if(ev.type==SDL_EVENT_KEY_DOWN && ev.key.key==SDLK_ESCAPE)running=false;
   if(ev.type==SDL_EVENT_KEY_DOWN && ev.key.key==SDLK_SPACE && !ev.key.repeat)jumpPressed=true;
   if(ev.type==SDL_EVENT_KEY_DOWN && ev.key.key==SDLK_F && !ev.key.repeat){
     followPlayer=!followPlayer;
     if(followPlayer)cameraInitialized=false;
   }
   if(ev.type==SDL_EVENT_MOUSE_WHEEL)zoom=std::clamp(zoom+ev.wheel.y*.1f,.2f,5.f);
 }
 auto now=SDL_GetTicks();float dt=std::min((now-last)/1000.f,.05f);last=now;
 const bool* keys=SDL_GetKeyboardState(nullptr);
 for(auto& b:bodies){auto& e=project.entities[b.index];if(!e.player||e.bodyType!=BodyType::Dynamic)continue;
   b2Vec2 v=b2Body_GetLinearVelocity(b.id);
   float axis=float((keys[SDL_SCANCODE_D]||(followPlayer&&keys[SDL_SCANCODE_RIGHT]))?1:0)-float((keys[SDL_SCANCODE_A]||(followPlayer&&keys[SDL_SCANCODE_LEFT]))?1:0);
   v.x=axis*e.moveSpeed/pixelsPerMeter;
   // Jump only while standing on a surface (ray cast below body).
   if(jumpPressed && std::abs(v.y)<.15f){b2Vec2 pos=b2Body_GetPosition(b.id);b2QueryFilter filter=b2DefaultQueryFilter();
     struct GroundHit{b2BodyId self;bool grounded=false;} hit{b.id,false};
     auto callback=[](b2ShapeId shape,b2Vec2,b2Vec2,float,void* ctx)->float{auto* h=static_cast<GroundHit*>(ctx);if(B2_ID_EQUALS(b2Shape_GetBody(shape),h->self))return -1.f;h->grounded=true;return 0.f;};
     b2World_CastRay(world,{pos.x,pos.y+e.h*.5f/pixelsPerMeter-.01f},{0,.08f},filter,callback,&hit);
     if(hit.grounded)v.y=-e.jumpImpulse;
   }
   b2Body_SetLinearVelocity(b.id,v);
 }
 accumulator=std::min(accumulator+dt,.25f);while(accumulator>=1.f/60.f){b2World_Step(world,1.f/60.f,4);accumulator-=1.f/60.f;}
 for(auto& b:bodies){auto& e=project.entities[b.index];b2Vec2 pos=b2Body_GetPosition(b.id);e.x=pos.x*pixelsPerMeter-e.w*.5f;e.y=pos.y*pixelsPerMeter-e.h*.5f;e.angle=b2Rot_GetAngle(b2Body_GetRotation(b.id))*180.f/3.1415926535f;}
 
  // Camera coordinates are in world pixels; rendering subtracts the camera origin.
  // Gameplay movement must never directly pan the camera.
  int viewportW=1280,viewportH=720;
  SDL_GetRenderOutputSize(renderer,&viewportW,&viewportH);
  if(followPlayer){
    const Entity* target=nullptr;
    for(const auto& e:project.entities){
      if(e.player){target=&e;break;}
    }
    if(target){
      const float targetX=target->x+target->w*.5f-float(viewportW)/(2.f*zoom);
      const float targetY=target->y+target->h*.5f-float(viewportH)/(2.f*zoom);
      if(!cameraInitialized){cameraX=targetX;cameraY=targetY;cameraInitialized=true;}
      else{
        const float alpha=1.f-std::exp(-followSpeed*dt);
        cameraX+=(targetX-cameraX)*alpha;
        cameraY+=(targetY-cameraY)*alpha;
      }
    }
  }else{
    // Arrow keys pan only when free-camera mode is enabled (F).
    const float panSpeed=400.f*dt/zoom;
    if(keys[SDL_SCANCODE_LEFT])cameraX-=panSpeed;
    if(keys[SDL_SCANCODE_RIGHT])cameraX+=panSpeed;
    if(keys[SDL_SCANCODE_UP])cameraY-=panSpeed;
    if(keys[SDL_SCANCODE_DOWN])cameraY+=panSpeed;
  }
 SDL_SetRenderDrawColor(renderer,20,25,36,255);SDL_RenderClear(renderer);
 for(const auto& entity:project.entities){
   SDL_FRect dst{(entity.x-cameraX)*zoom,(entity.y-cameraY)*zoom,std::max(0.f,entity.w)*zoom,std::max(0.f,entity.h)*zoom};
   auto it=textures.find(entity.textureId);
   if(entity.sprite && it!=textures.end()){SDL_RenderTextureRotated(renderer,it->second,nullptr,&dst,entity.angle,nullptr,SDL_FLIP_NONE);}
   else{SDL_SetRenderDrawColor(renderer,65,170,155,255);SDL_RenderFillRect(renderer,&dst);}
 }
 SDL_RenderPresent(renderer);SDL_Delay(1);
 }
 b2DestroyWorld(world);
 for(auto& [id,texture]:textures)SDL_DestroyTexture(texture);
 SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();return 0;
}
