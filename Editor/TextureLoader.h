#pragma once
#include <filesystem>
struct SDL_Renderer;struct SDL_Texture;
SDL_Texture* LoadEditorTexture(SDL_Renderer*,const std::filesystem::path&);
