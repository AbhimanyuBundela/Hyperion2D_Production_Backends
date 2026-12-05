#pragma once
#include <cmath>
namespace h2d {
struct Vec2 { float x{},y{}; constexpr Vec2()=default; constexpr Vec2(float X,float Y):x(X),y(Y){} constexpr Vec2 operator+(Vec2 r)const{return{x+r.x,y+r.y};} constexpr Vec2 operator-(Vec2 r)const{return{x-r.x,y-r.y};} constexpr Vec2 operator*(float s)const{return{x*s,y*s};} Vec2& operator+=(Vec2 r){x+=r.x;y+=r.y;return *this;} float LengthSq()const{return x*x+y*y;} float Length()const{return std::sqrt(LengthSq());} Vec2 Normalized()const{auto l=Length();return l>.00001f?Vec2{x/l,y/l}:Vec2{};} };
inline float Dot(Vec2 a,Vec2 b){return a.x*b.x+a.y*b.y;}
struct Rect {float x{},y{},w{},h{}; bool Contains(Vec2 p)const{return p.x>=x&&p.x<=x+w&&p.y>=y&&p.y<=y+h;}};
}
