#include <algorithm>
#include "ProjectData.h"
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
#include <thread>
#include <cstdlib>
#include <vector>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#endif
using namespace h2d::editor;
namespace {
#ifdef _WIN32
// CreateProcessW avoids cmd.exe parsing of quoted paths and arguments.
static bool LaunchPreviewProcess(const std::filesystem::path& executable,
                                 const std::filesystem::path& projectFolder,
                                 std::string& error) {
    const std::filesystem::path exe = std::filesystem::absolute(executable);
    const std::filesystem::path root = std::filesystem::absolute(projectFolder);
    if (!std::filesystem::is_regular_file(exe)) {
        error = "Preview executable missing: " + exe.string();
        return false;
    }
    if (!std::filesystem::is_directory(root)) {
        error = "Project folder missing: " + root.string();
        return false;
    }
    std::wstring command = L"\"" + exe.wstring() + L"\" \"" + root.wstring() + L"\"";
    std::vector<wchar_t> mutableCommand(command.begin(), command.end());
    mutableCommand.push_back(L'\0');
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    const std::wstring workingDirectory = exe.parent_path().wstring();
    if (!CreateProcessW(exe.c_str(), mutableCommand.data(), nullptr, nullptr,
                        FALSE, 0, nullptr, workingDirectory.c_str(),
                        &startup, &process)) {
        error = "CreateProcessW failed (Windows error " + std::to_string(GetLastError()) + ")";
        return false;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}
#endif

struct Editor {
 Project project;std::array<char,1024> folder{},importPath{};std::array<char,128> projectName{};
 std::string message="Create a project or open an existing project folder";
 std::uint64_t selectedEntity=0,selectedAsset=0;std::unordered_map<std::uint64_t,SDL_Texture*> textures;
 SDL_Renderer* renderer{};
 std::filesystem::path previewExecutable;
 void Play(){
  if(!project.Ready()){message="Open a project first";return;}
  std::string error;if(!project.Save(error)){message="Save failed: "+error;return;}
#ifdef _WIN32
  if (!LaunchPreviewProcess(previewExecutable, project.root, error)) {
   message = "ERROR: " + error;
   return;
  }
#else
  if (!std::filesystem::exists(previewExecutable)) {
   message = "Preview executable missing: " + previewExecutable.string();
   return;
  }
  const auto cmd = "\"" + previewExecutable.string() + "\" \"" +
                   std::filesystem::absolute(project.root).string() + "\"";
  std::thread([cmd] { std::system(cmd.c_str()); }).detach();
#endif
  message="Preview launched; ESC closes preview; A/D moves player, Space jumps";
 }
 void ClearTextures(){for(auto& [id,t]:textures)SDL_DestroyTexture(t);textures.clear();}
 void RefreshTextures(){ClearTextures();for(auto& a:project.assets){auto p=project.root/a.relativePath;auto* t=LoadEditorTexture(renderer,p);if(t)textures[a.id]=t;}}
 void Open(bool create){std::string error;bool ok=create?project.Create(folder.data(),projectName.data(),error):project.Open(folder.data(),error);
  if(ok){selectedEntity=selectedAsset=0;RefreshTextures();message="Project opened: "+project.name;}else message="ERROR: "+error;}
 void Save(){std::string error;message=project.Save(error)?"Project saved successfully":"ERROR: "+error;}
 Entity* Selected(){for(auto& e:project.entities)if(e.id==selectedEntity)return &e;return nullptr;}
 void Draw(){
  ImGui::DockSpaceOverViewport(0,ImGui::GetMainViewport());
  if(ImGui::BeginMainMenuBar()){
   if(ImGui::BeginMenu("File")){if(ImGui::MenuItem("Save Project","Ctrl+S",false,project.Ready()))Save();if(ImGui::MenuItem("New Entity",nullptr,false,project.Ready()))selectedEntity=project.AddEntity().id;ImGui::EndMenu();}
   if(ImGui::Button("Play Scene",ImVec2(100,0)))Play();ImGui::SameLine();
   ImGui::TextDisabled("Hyperion2D v0.6 | Physics Scene Preview");ImGui::EndMainMenuBar();}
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
   if(ImGui::BeginDragDropTarget()){if(const auto* payload=ImGui::AcceptDragDropPayload("H2D_ASSET")){if(payload->DataSize==sizeof(std::uint64_t))e->textureId=*static_cast<const std::uint64_t*>(payload->Data);}ImGui::EndDragDropTarget();}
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
  ImGui::Begin("Scene Viewport");ImVec2 origin=ImGui::GetCursorScreenPos();ImVec2 size=ImGui::GetContentRegionAvail();
  if(size.x<1)size.x=1;if(size.y<1)size.y=1;
  auto* draw=ImGui::GetWindowDrawList();draw->AddRectFilled(origin,ImVec2(origin.x+size.x,origin.y+size.y),IM_COL32(21,27,39,255));
  if(project.Ready())for(auto& e:project.entities){ImVec2 p(origin.x+e.x,origin.y+e.y),q(p.x+e.w,p.y+e.h);
   auto it=textures.find(e.textureId);if(e.sprite && it!=textures.end())draw->AddImage((ImTextureID)(intptr_t)it->second,p,q);
   else draw->AddRectFilled(p,q,IM_COL32(90,180,175,255));
   draw->AddRect(p,q,e.id==selectedEntity?IM_COL32(255,211,77,255):IM_COL32(90,105,128,255),0,0,e.id==selectedEntity?3.f:1.f);
  }
  ImGui::InvisibleButton("viewport",size);
  if(ImGui::IsItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left)){
   ImVec2 m=ImGui::GetMousePos();selectedEntity=0;
   for(auto it=project.entities.rbegin();it!=project.entities.rend();++it){auto& e=*it;if(m.x>=origin.x+e.x && m.x<=origin.x+e.x+e.w && m.y>=origin.y+e.y && m.y<=origin.y+e.y+e.h){selectedEntity=e.id;break;}}
  }
  if(ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)){if(auto* e=Selected()){ImVec2 d=ImGui::GetIO().MouseDelta;e->x+=d.x;e->y+=d.y;}}
  if(ImGui::BeginDragDropTarget()){if(const auto* payload=ImGui::AcceptDragDropPayload("H2D_ASSET")){if(payload->DataSize==sizeof(std::uint64_t)){auto& e=project.AddEntity();e.textureId=*static_cast<const std::uint64_t*>(payload->Data);auto m=ImGui::GetMousePos();e.x=m.x-origin.x;e.y=m.y-origin.y;selectedEntity=e.id;}}ImGui::EndDragDropTarget();}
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
 editor.previewExecutable=std::filesystem::absolute(std::filesystem::path(argv[0])).parent_path() / "Hyperion2DPreview.exe";
#ifndef _WIN32
 editor.previewExecutable=std::filesystem::absolute(std::filesystem::path(argv[0])).parent_path() / "Hyperion2DPreview";
#endif
  std::snprintf(editor.folder.data(),editor.folder.size(),"%s","Projects/MyFirstGame");
  std::snprintf(editor.projectName.data(),editor.projectName.size(),"MyFirstGame");
 bool running=true;while(running){SDL_Event event;while(SDL_PollEvent(&event)){ImGui_ImplSDL3_ProcessEvent(&event);if(event.type==SDL_EVENT_QUIT || (event.type==SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID==SDL_GetWindowID(window)))running=false;}
  ImGui_ImplSDLRenderer3_NewFrame();ImGui_ImplSDL3_NewFrame();ImGui::NewFrame();editor.Draw();ImGui::Render();
  SDL_SetRenderDrawColor(renderer,14,18,27,255);SDL_RenderClear(renderer);ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(),renderer);SDL_RenderPresent(renderer);
 }
 editor.ClearTextures();ImGui_ImplSDLRenderer3_Shutdown();ImGui_ImplSDL3_Shutdown();ImGui::DestroyContext();SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();return 0;
}
