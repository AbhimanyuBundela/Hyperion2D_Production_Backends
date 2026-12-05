#pragma once
#include <functional>
#include <typeindex>
#include <unordered_map>
#include <vector>
namespace h2d { class EventBus{using Fn=std::function<void(const void*)>;std::unordered_map<std::type_index,std::vector<Fn>> slots_;public:template<class T,class F>void Subscribe(F&& f){slots_[typeid(T)].push_back([fn=std::forward<F>(f)](const void*p){fn(*static_cast<const T*>(p));});}template<class T>void Publish(const T&e){auto i=slots_.find(typeid(T));if(i!=slots_.end())for(auto&f:i->second)f(&e);}}; }
