#pragma once
#include "Renderer2D.h"
#include <unordered_map>
#include <vector>
struct SDL_Window; struct SDL_Renderer; struct SDL_Texture;
namespace h2d {class SDLRenderer2D final:public Renderer2D{public:~SDLRenderer2D();bool Initialize(SDL_Window*);void Shutdown();TextureHandle LoadTextureBMP(std::string_view)override;void DestroyTexture(TextureHandle)override;void BeginFrame()override;void Submit(const SpriteDraw&)override;void SubmitRect(const RectDraw&)override;void Flush(const Camera2D&)override;void EndFrame()override;private:SDL_Renderer* renderer_{};AssetID next_{1};std::unordered_map<AssetID,SDL_Texture*> textures_;std::vector<SpriteDraw> queue_;std::vector<RectDraw> rectQueue_;};}
