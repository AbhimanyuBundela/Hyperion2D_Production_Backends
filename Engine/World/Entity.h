#pragma once
#include <cstdint>
namespace h2d {struct Entity{uint32_t index{};uint32_t generation{};friend bool operator==(Entity,Entity)=default;explicit operator bool()const{return generation!=0;}};}
