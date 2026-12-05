#pragma once
#include <memory>
namespace game {template<class O>class State{public:virtual~State()=default;virtual void Enter(O&){}virtual void Exit(O&){}virtual void Tick(O&,float)=0;};template<class O>class StateMachine{public:void Change(O&o,std::unique_ptr<State<O>>n){if(cur_)cur_->Exit(o);cur_=std::move(n);if(cur_)cur_->Enter(o);}void Tick(O&o,float dt){if(cur_)cur_->Tick(o,dt);}private:std::unique_ptr<State<O>>cur_;};}
