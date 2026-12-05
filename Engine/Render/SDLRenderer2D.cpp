#include "SDLRenderer2D.h"
#include "Engine/Core/Log.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <string>
namespace h2d {
SDLRenderer2D::~SDLRenderer2D(){Shutdown();}
bool SDLRenderer2D::Initialize(SDL_Window* w){renderer_=SDL_CreateRenderer(w,nullptr);if(!renderer_){Log(LogLevel::Error,SDL_GetError());return false;}SDL_SetRenderVSync(renderer_,1);return true;}
void SDLRenderer2D::Shutdown(){for(auto& [id,t]:textures_){(void)id;SDL_DestroyTexture(t);}textures_.clear();if(renderer_)SDL_DestroyRenderer(renderer_);renderer_=nullptr;}
TextureHandle SDLRenderer2D::LoadTextureBMP(std::string_view path){std::string p(path);SDL_Surface* s=SDL_LoadBMP(p.c_str());if(!s){Log(LogLevel::Error,SDL_GetError());return{};}SDL_Texture* t=SDL_CreateTextureFromSurface(renderer_,s);SDL_DestroySurface(s);if(!t){Log(LogLevel::Error,SDL_GetError());return{};}auto id=next_++;textures_[id]=t;return{id};}
void SDLRenderer2D::DestroyTexture(TextureHandle h){auto it=textures_.find(h.id);if(it!=textures_.end()){SDL_DestroyTexture(it->second);textures_.erase(it);}}
void SDLRenderer2D::BeginFrame(){SDL_SetRenderDrawColor(renderer_,12,14,20,255);SDL_RenderClear(renderer_);queue_.clear();rectQueue_.clear();}
void SDLRenderer2D::Submit(const SpriteDraw& d){queue_.push_back(d);} void SDLRenderer2D::SubmitRect(const RectDraw& d){rectQueue_.push_back(d);}
void SDLRenderer2D::Flush(const Camera2D& c){
 std::stable_sort(rectQueue_.begin(),rectQueue_.end(),[](const auto&a,const auto&b){return a.layer<b.layer;});
 for(const auto& d:rectQueue_){SDL_FRect dst{};if(d.screenSpace){dst={d.rect.x,d.rect.y,d.rect.w,d.rect.h};}else{auto p=c.WorldToScreen({d.rect.x,d.rect.y});dst={p.x,p.y,d.rect.w*c.zoom,d.rect.h*c.zoom};}SDL_SetRenderDrawColor(renderer_,d.color.r,d.color.g,d.color.b,d.color.a);SDL_RenderFillRect(renderer_,&dst);}
 std::stable_sort(queue_.begin(),queue_.end(),[](const auto&a,const auto&b){return a.layer<b.layer;});
 for(const auto& d:queue_){auto it=textures_.find(d.texture.id);if(it==textures_.end())continue;SDL_FRect src{d.source.x,d.source.y,d.source.w,d.source.h};auto p=c.WorldToScreen(d.position);SDL_FRect dst{p.x-d.size.x*c.zoom*.5f,p.y-d.size.y*c.zoom*.5f,d.size.x*c.zoom,d.size.y*c.zoom};SDL_FPoint center{dst.w*.5f,dst.h*.5f};SDL_FlipMode flip=SDL_FLIP_NONE;if(d.flipX)flip=(SDL_FlipMode)(flip|SDL_FLIP_HORIZONTAL);if(d.flipY)flip=(SDL_FlipMode)(flip|SDL_FLIP_VERTICAL);SDL_SetTextureColorMod(it->second,d.tint.r,d.tint.g,d.tint.b);SDL_SetTextureAlphaMod(it->second,d.tint.a);SDL_RenderTextureRotated(renderer_,it->second,&src,&dst,d.rotation,&center,flip);}
}
void SDLRenderer2D::EndFrame(){SDL_RenderPresent(renderer_);}
}
