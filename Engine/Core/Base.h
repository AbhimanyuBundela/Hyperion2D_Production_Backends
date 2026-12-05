#pragma once
#include <cstdint>
#include <cstdlib>
namespace h2d {
using u8=std::uint8_t; using u16=std::uint16_t; using u32=std::uint32_t; using u64=std::uint64_t;
class NonCopyable { protected: NonCopyable()=default; ~NonCopyable()=default; NonCopyable(const NonCopyable&)=delete; NonCopyable& operator=(const NonCopyable&)=delete; };
[[noreturn]] inline void FailFast(){std::abort();}
}
#define H2D_ASSERT(x) do{if(!(x))::h2d::FailFast();}while(0)
