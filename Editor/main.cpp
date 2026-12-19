#include <algorithm>
#include <cmath>
#include "ProjectData.h"
#include "SceneRuntime.h"
#include "SceneCamera.h"
#include "TextureLoader.h"
#include <SDL3/SDL.h>
#include <imgui.h>
#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlrenderer3.h>
#include <array>
#include <unordered_map>
#include <string>
#include <filesystem>
#include <cstdio>
#include <cstring>
using namespace h2d::editor;
namespace {
struct Editor {
 Project project;std::array<char,1024> folder{},importPath{};std::array<char,128> projectName{};
 std::string message="Create a project or open an existing project folder";
 std::uint64_t selectedEntity=0,selectedAsset=0;std::unordered_map<std::uint64_t,SDL_Texture*> textures;
 SDL_Renderer* renderer{};
 SceneRuntime runtime;
 SceneCamera2D camera;
 bool previousJumpDown{};
 void Play(){
  if(!project.Ready()){message="Open a project first";return;}
  std::string error;
  if(!project.Save(error)){message="Save failed: "+error;return;}
  if(!runtime.Start(project,error)){message="Runtime start failed: "+error;return;}
  previousJumpDown=false;
  message="Scene running. Use A/D to move and Space to jump.";
 }
 void Stop(){
  runtime.Stop();
  previousJumpDown=false;
  message="Runtime stopped. Editor scene restored.";
 }
 void ClearTextures(){for(auto& [id,t]:textures)SDL_DestroyTexture(t);textures.clear();}
 void RefreshTextures(){ClearTextures();for(auto& a:project.assets){auto p=project.root/a.relativePath;auto* t=LoadEditorTexture(renderer,p);if(t)textures[a.id]=t;}}
 void Open(bool create){std::string error;bool ok=create?project.Create(folder.data(),projectName.data(),error):project.Open(folder.data(),error);
  if(ok){selectedEntity=selectedAsset=0;camera.Reset();RefreshTextures();message="Project opened: "+project.name;}else message="ERROR: "+error;}
 void Save(){std::string error;message=project.Save(error)?"Project saved successfully":"ERROR: "+error;}
 Entity* Selected(){for(auto& e:project.entities)if(e.id==selectedEntity)return &e;return nullptr;}
 void Draw(float deltaTime){
  ImGui::DockSpaceOverViewport(0,ImGui::GetMainViewport());
  if(ImGui::BeginMainMenuBar()){
   if(ImGui::BeginMenu("File")){if(ImGui::MenuItem("Save Project","Ctrl+S",false,project.Ready()))Save();if(ImGui::MenuItem("New Entity",nullptr,false,project.Ready()))selectedEntity=project.AddEntity().id;ImGui::EndMenu();}
   const RuntimeState state=runtime.State();
   if(state==RuntimeState::Stopped){
    if(ImGui::Button("Play",ImVec2(70,0)))Play();
   }else if(state==RuntimeState::Playing){
    if(ImGui::Button("Pause",ImVec2(70,0)))runtime.Pause();
    ImGui::SameLine();
    if(ImGui::Button("Stop",ImVec2(70,0)))Stop();
   }else{
    if(ImGui::Button("Resume",ImVec2(80,0)))runtime.Resume();
    ImGui::SameLine();
    if(ImGui::Button("Step",ImVec2(70,0)))runtime.StepFrame(0.f,false);
    ImGui::SameLine();
    if(ImGui::Button("Stop",ImVec2(70,0)))Stop();
   }
   ImGui::SameLine();
   const char* runtimeLabel=state==RuntimeState::Playing?"Playing":state==RuntimeState::Paused?"Paused":"Stopped";
   ImGui::TextDisabled("Runtime: %s",runtimeLabel);
   ImGui::EndMainMenuBar();}
  ImGui::Begin("Project Manager");
  ImGui::InputText("Project folder",folder.data(),folder.size());
  ImGui::InputText("New project name",projectName.data(),projectName.size());
  if(ImGui::Button("Create Project"))Open(true);ImGui::SameLine();if(ImGui::Button("Open Project"))Open(false);
  ImGui::TextWrapped("Enter a folder path, e.g. C:\\Games\\MyGame. Create Project creates the folder and Project.h2d. Open Project reloads them.");
  ImGui::Separator();ImGui::TextWrapped("%s",message.c_str());
  if(project.Ready()){ImGui::Text("Current: %s",project.name.c_str());if(ImGui::Button("Save Project"))Save();}
  ImGui::End();
  ImGui::Begin("Assets");
  if(project.Ready()){
   ImGui::InputText("Source image path",importPath.data(),importPath.size());
   if(ImGui::Button("Import Texture")){std::string err;if(project.Import(importPath.data(),err)){RefreshTextures();message="Texture imported";}else message="ERROR: "+err;}
   ImGui::Separator();
   for(auto& a:project.assets){bool selected=selectedAsset==a.id;if(ImGui::Selectable((a.relativePath+"##"+std::to_string(a.id)).c_str(),selected))selectedAsset=a.id;
    if(ImGui::BeginDragDropSource()){std::uint64_t id=a.id;ImGui::SetDragDropPayload("H2D_ASSET",&id,sizeof(id));ImGui::Text("%s",a.relativePath.c_str());ImGui::EndDragDropSource();}
   }
   if(selectedAsset && textures.count(selectedAsset)){ImGui::Separator();ImGui::Image((ImTextureID)(intptr_t)textures[selectedAsset],ImVec2(96,96));}
  }ImGui::End();
  const bool runtimeActive=runtime.State()!=RuntimeState::Stopped;
  ImGui::BeginDisabled(runtimeActive);
  ImGui::Begin("Scene Hierarchy");
  if(project.Ready()){
   if(ImGui::Button("+ Add Entity"))selectedEntity=project.AddEntity().id;
   ImGui::SameLine();if(ImGui::Button("Delete Selected")){auto& v=project.entities;v.erase(std::remove_if(v.begin(),v.end(),[&](auto& e){return e.id==selectedEntity;}),v.end());selectedEntity=0;}
   for(auto& e:project.entities)if(ImGui::Selectable((e.name+"##"+std::to_string(e.id)).c_str(),e.id==selectedEntity))selectedEntity=e.id;
  }ImGui::End();
  ImGui::Begin("Inspector");if(auto* e=Selected()){
   char name[128]{};std::snprintf(name,sizeof(name),"%s",e->name.c_str());if(ImGui::InputText("Name",name,sizeof(name)))e->name=name;
   ImGui::DragFloat2("Position",&e->x,1);ImGui::DragFloat2("Size",&e->w,1,1,2048);ImGui::DragFloat("Rotation",&e->angle,1);
   const Asset* a=project.FindAsset(e->textureId);ImGui::TextWrapped("Texture: %s",a?a->relativePath.c_str():"None");
   if(ImGui::Button("Assign Selected Asset") && project.FindAsset(selectedAsset))e->textureId=selectedAsset;
   if(runtime.State()==RuntimeState::Stopped && ImGui::BeginDragDropTarget()){if(const auto* payload=ImGui::AcceptDragDropPayload("H2D_ASSET")){if(payload->DataSize==sizeof(std::uint64_t))e->textureId=*static_cast<const std::uint64_t*>(payload->Data);}ImGui::EndDragDropTarget();}
   if(ImGui::Button("Clear Texture"))e->textureId=0;
    ImGui::SeparatorText("Components");
    ImGui::Checkbox("SpriteRenderer2D",&e->sprite);
    ImGui::Checkbox("Camera2D",&e->camera);
    ImGui::Checkbox("Rigidbody2D",&e->rigidbody);
    if(e->rigidbody){int type=int(e->bodyType);const char* names[]={"Static","Dynamic","Kinematic"};if(ImGui::Combo("Body Type",&type,names,3))e->bodyType=static_cast<BodyType>(type);
      ImGui::DragFloat("Gravity Scale",&e->gravityScale,.05f,-10.f,10.f);ImGui::DragFloat("Linear Damping",&e->linearDamping,.05f,0.f,100.f);}
    ImGui::Checkbox("BoxCollider2D",&e->collider);
    if(e->collider){ImGui::DragFloat("Friction",&e->friction,.01f,0.f,1.f);ImGui::DragFloat("Restitution",&e->restitution,.01f,0.f,1.f);ImGui::Checkbox("Is Sensor",&e->sensor);}
    ImGui::Checkbox("PlayerController2D",&e->player);
    if(e->player){ImGui::DragFloat("Move Speed (px/s)",&e->moveSpeed,1.f,0.f,2000.f);ImGui::DragFloat("Jump Impulse",&e->jumpImpulse,.1f,0.f,30.f);}
    ImGui::TextDisabled("Physics uses 100 pixels per meter. Dynamic bodies need a collider.");
  }else ImGui::TextDisabled("Select an entity");ImGui::End();
  ImGui::EndDisabled();
  ImGui::Begin("Scene Viewport");
  ImVec2 origin=ImGui::GetCursorScreenPos();
  ImVec2 size=ImGui::GetContentRegionAvail();
  if(size.x<1)size.x=1;
  if(size.y<1)size.y=1;
  auto* draw=ImGui::GetWindowDrawList();
  draw->AddRectFilled(origin,ImVec2(origin.x+size.x,origin.y+size.y),IM_COL32(21,27,39,255));
  const auto& sceneEntities=runtime.State()==RuntimeState::Stopped?project.entities:runtime.Entities();
  const bool mouseOverViewport=ImGui::IsMouseHoveringRect(origin,ImVec2(origin.x+size.x,origin.y+size.y));
  if(mouseOverViewport && ImGui::GetIO().MouseWheel!=0.f)
   camera.SetZoom(camera.Zoom()*std::pow(1.1f,ImGui::GetIO().MouseWheel));
  camera.Update(sceneEntities,deltaTime,1280.f/camera.Zoom(),720.f/camera.Zoom());
  const ViewportRect viewport=camera.FitViewport(origin.x,origin.y,size.x,size.y);
  const ImVec2 viewportMin(viewport.x,viewport.y);
  const ImVec2 viewportMax(viewport.x+viewport.width,viewport.y+viewport.height);
  draw->AddRectFilled(viewportMin,viewportMax,IM_COL32(21,27,39,255));
  draw->PushClipRect(viewportMin,viewportMax,true);
  if(project.Ready())for(const auto& e:sceneEntities){
   const float x=camera.WorldToScreenX(e.x,viewport);
   const float y=camera.WorldToScreenY(e.y,viewport);
   const float w=e.w*viewport.scale;
   const float h=e.h*viewport.scale;
   ImVec2 p(x,y);
   ImVec2 q(p.x+w,p.y+h);
   auto it=textures.find(e.textureId);
   if(e.sprite && it!=textures.end())draw->AddImage((ImTextureID)(intptr_t)it->second,p,q);
   else draw->AddRectFilled(p,q,IM_COL32(90,180,175,255));
   draw->AddRect(p,q,e.id==selectedEntity?IM_COL32(255,211,77,255):IM_COL32(90,105,128,255),0,0,e.id==selectedEntity?3.f:1.f);
  }
  draw->PopClipRect();
  ImGui::InvisibleButton("viewport",size);
  if(runtime.State()==RuntimeState::Stopped && ImGui::IsItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left)){
   ImVec2 m=ImGui::GetMousePos();
   selectedEntity=0;
   if(m.x>=viewport.x && m.x<=viewport.x+viewport.width && m.y>=viewport.y && m.y<=viewport.y+viewport.height){
    const float worldX=camera.ScreenToWorldX(m.x,viewport);
    const float worldY=camera.ScreenToWorldY(m.y,viewport);
    for(auto it=project.entities.rbegin();it!=project.entities.rend();++it){
     auto& e=*it;
     if(worldX>=e.x && worldX<=e.x+e.w && worldY>=e.y && worldY<=e.y+e.h){selectedEntity=e.id;break;}
    }
   }
  }
  if(runtime.State()==RuntimeState::Stopped && ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)){
   ImVec2 m=ImGui::GetMousePos();
   if(m.x>=viewport.x && m.x<=viewport.x+viewport.width && m.y>=viewport.y && m.y<=viewport.y+viewport.height){
    if(auto* e=Selected()){
     ImVec2 d=ImGui::GetIO().MouseDelta;
     e->x+=d.x/viewport.scale;
     e->y+=d.y/viewport.scale;
    }
   }
  }
  if(ImGui::BeginDragDropTarget()){
   if(const auto* payload=ImGui::AcceptDragDropPayload("H2D_ASSET")){
    if(payload->DataSize==sizeof(std::uint64_t)){
     ImVec2 m=ImGui::GetMousePos();
     if(m.x>=viewport.x && m.x<=viewport.x+viewport.width && m.y>=viewport.y && m.y<=viewport.y+viewport.height){
      auto& e=project.AddEntity();
      e.textureId=*static_cast<const std::uint64_t*>(payload->Data);
      e.x=camera.ScreenToWorldX(m.x,viewport);
      e.y=camera.ScreenToWorldY(m.y,viewport);
      selectedEntity=e.id;
     }
    }
   }
   ImGui::EndDragDropTarget();
  }
  ImGui::End();
 }
};
}
int main(int argc,char** argv){
 (void)argc;(void)argv;
 if(!SDL_Init(SDL_INIT_VIDEO|SDL_INIT_EVENTS)){std::fprintf(stderr,"SDL_Init: %s\n",SDL_GetError());return 1;}
 SDL_Window* window=SDL_CreateWindow("Hyperion2D Editor v0.6",1440,900,SDL_WINDOW_RESIZABLE|SDL_WINDOW_HIGH_PIXEL_DENSITY);
 if(!window){std::fprintf(stderr,"Window: %s\n",SDL_GetError());SDL_Quit();return 2;}
 SDL_Renderer* renderer=SDL_CreateRenderer(window,nullptr);
 if(!renderer){std::fprintf(stderr,"Renderer: %s\n",SDL_GetError());SDL_DestroyWindow(window);SDL_Quit();return 3;}
 IMGUI_CHECKVERSION();ImGui::CreateContext();ImGui::GetIO().ConfigFlags|=ImGuiConfigFlags_DockingEnable;
 ImGui::StyleColorsDark();ImGui_ImplSDL3_InitForSDLRenderer(window,renderer);ImGui_ImplSDLRenderer3_Init(renderer);
 Editor editor;editor.renderer=renderer;
  std::snprintf(editor.folder.data(),editor.folder.size(),"%s","Projects/MyFirstGame");
  std::snprintf(editor.projectName.data(),editor.projectName.size(),"MyFirstGame");
 bool running=true;Uint64 previousTicks=SDL_GetTicks();while(running){SDL_Event event;while(SDL_PollEvent(&event)){ImGui_ImplSDL3_ProcessEvent(&event);if(event.type==SDL_EVENT_QUIT || (event.type==SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID==SDL_GetWindowID(window)))running=false;}
  const Uint64 currentTicks=SDL_GetTicks();
  const float deltaTime=static_cast<float>(currentTicks-previousTicks)/1000.f;
  previousTicks=currentTicks;
  const bool* keys=SDL_GetKeyboardState(nullptr);
  const bool left=keys[SDL_SCANCODE_A]||keys[SDL_SCANCODE_LEFT];
  const bool right=keys[SDL_SCANCODE_D]||keys[SDL_SCANCODE_RIGHT];
  const float horizontalAxis=left==right?0.f:left?-1.f:1.f;
  const bool jumpDown=keys[SDL_SCANCODE_SPACE];
  const bool jumpPressed=jumpDown&&!editor.previousJumpDown;
  editor.previousJumpDown=jumpDown;
  if(editor.runtime.State()==RuntimeState::Playing)editor.runtime.Update(deltaTime,horizontalAxis,jumpPressed);
  ImGui_ImplSDLRenderer3_NewFrame();ImGui_ImplSDL3_NewFrame();ImGui::NewFrame();editor.Draw(deltaTime);ImGui::Render();
  SDL_SetRenderDrawColor(renderer,14,18,27,255);SDL_RenderClear(renderer);ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(),renderer);SDL_RenderPresent(renderer);
 }
 editor.ClearTextures();ImGui_ImplSDLRenderer3_Shutdown();ImGui_ImplSDL3_Shutdown();ImGui::DestroyContext();SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();return 0;
}
