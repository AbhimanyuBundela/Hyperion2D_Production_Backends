#include "Engine/Core/Log.h"
#include <iostream>
namespace h2d { void Log(LogLevel l,std::string_view s){const char* p=l==LogLevel::Info?"INFO":l==LogLevel::Warning?"WARN":"ERROR"; std::cout<<"["<<p<<"] "<<s<<'\n';} }
