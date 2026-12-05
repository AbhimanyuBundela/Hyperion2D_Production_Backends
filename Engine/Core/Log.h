#pragma once
#include <string_view>
namespace h2d { enum class LogLevel{Info,Warning,Error}; void Log(LogLevel,std::string_view); }
