#pragma once
#include "Engine/Input/InputSystem.h"
struct SDL_Window;
namespace h2d {class SDLPlatform{public:~SDLPlatform();bool Initialize(const char*,int,int);void Shutdown();bool PumpEvents(InputSystem&);SDL_Window* Window()const{return window_;}void GetDrawableSize(int& w,int& h)const;private:SDL_Window* window_{};bool initialized_{};};}
