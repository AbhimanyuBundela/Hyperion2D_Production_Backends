#pragma once
#include "Engine/Math/Vec2.h"
#include <vector>
#include <cstddef>
namespace h2d {struct AnimFrame{Rect source;float seconds{.1f};};struct AnimationClip{std::vector<AnimFrame>frames;bool loop{true};};struct Animator{size_t frame{};float time{};bool playing{true};};inline void TickAnimator(Animator&a,const AnimationClip&c,float dt){if(!a.playing||c.frames.empty())return;a.time+=dt;while(a.time>=c.frames[a.frame].seconds){a.time-=c.frames[a.frame].seconds;if(++a.frame>=c.frames.size()){if(c.loop)a.frame=0;else{a.frame=c.frames.size()-1;a.playing=false;break;}}}}}
