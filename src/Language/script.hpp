#pragma once

extern "C"{
#include "lua.h"
#include <lua.hpp>
}

namespace Language {

class Script{
public:
    Script(const char* filepath);
    ~Script();

    void initFunctions();

    void execute();

private:
    lua_State* state;
    const char* filepath;
};

}