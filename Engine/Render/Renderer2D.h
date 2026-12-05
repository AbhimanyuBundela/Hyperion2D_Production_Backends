#pragma once
#include "Engine/Math/Vec2.h"
#include <cstdint>
#include <string_view>
namespace h2d {
using AssetID=uint64_t;
struct TextureHandle{AssetID id{}; explicit operator bool()const{return id!=0;}};
struct Color{uint8_t r{255},g{255},b{255},a{255};};
struct Camera2D{
 Vec2 position{},viewport{1280,720};float zoom{1};
 Vec2 WorldToScreen(Vec2 p)const{return{(p.x-position.x)*zoom+viewport.x*.5f,(p.y-position.y)*zoom+viewport.y*.5f};}
 Vec2 ScreenToWorld(Vec2 p)const{return{(p.x-viewport.x*.5f)/zoom+position.x,(p.y-viewport.y*.5f)/zoom+position.y};}
};
struct SpriteDraw{TextureHandle texture;Rect source;Vec2 position{},size{};float rotation{};int layer{};bool flipX{},flipY{};Color tint{};};
struct RectDraw{Rect rect;Color color{};int layer{};bool screenSpace{};};
class Renderer2D{public:virtual~Renderer2D()=default;virtual TextureHandle LoadTextureBMP(std::string_view)=0;virtual void DestroyTexture(TextureHandle)=0;virtual void BeginFrame()=0;virtual void Submit(const SpriteDraw&)=0;virtual void SubmitRect(const RectDraw&)=0;virtual void Flush(const Camera2D&)=0;virtual void EndFrame()=0;};
}
