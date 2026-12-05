#include "Engine/Core/Clock.h"
#include <chrono>
namespace h2d { double ClockSeconds(){using C=std::chrono::steady_clock; static auto s=C::now(); return std::chrono::duration<double>(C::now()-s).count();} }
