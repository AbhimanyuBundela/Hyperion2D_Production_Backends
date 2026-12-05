#include "TextureLoader.h"
#include <SDL3/SDL.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
SDL_Texture* LoadEditorTexture(SDL_Renderer* renderer,const std::filesystem::path& path){
 int w=0,h=0,n=0;auto str=path.string();unsigned char* pixels=stbi_load(str.c_str(),&w,&h,&n,4);
 if(!pixels)return nullptr;
 SDL_Surface* surface=SDL_CreateSurfaceFrom(w,h,SDL_PIXELFORMAT_RGBA32,pixels,w*4);
 SDL_Texture* texture=surface?SDL_CreateTextureFromSurface(renderer,surface):nullptr;
 if(surface)SDL_DestroySurface(surface);stbi_image_free(pixels);return texture;
}
