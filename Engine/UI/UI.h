#pragma once
#include "Engine/Math/Vec2.h"
#include <string>
#include <vector>
namespace h2d {struct UIWidget{Rect rect;bool visible{true};virtual~UIWidget()=default;};struct Label: UIWidget{std::string text;};struct ProgressBar:UIWidget{float value{1};};}
