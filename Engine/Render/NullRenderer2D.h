#pragma once
#include "Renderer2D.h"
namespace h2d {class NullRenderer2D final:public Renderer2D{public:TextureHandle LoadTextureBMP(std::string_view)override{return{++next_};}void DestroyTexture(TextureHandle)override{}void BeginFrame()override{}void Submit(const SpriteDraw&)override{}void Flush(const Camera2D&)override{}void EndFrame()override{}private:AssetID next_{};};}
