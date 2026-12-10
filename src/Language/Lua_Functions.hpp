#pragma once

extern "C"{
#include "lua.h"
#include <lua.hpp>
}

namespace Language::Func {

int create_target_list(lua_State* L);
int add_to_target_list(lua_State* L);
int print_target_list(lua_State* L);

}