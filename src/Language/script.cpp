#include "script.hpp"
#include <cstdio>
#include "Lua_Functions.hpp"

static void openLib(lua_State* L, const char* name, lua_CFunction opener) {
    lua_pushcfunction(L, opener);
    lua_pushstring(L, name);
    lua_call(L, 1, 0);
}


namespace Language{

Script::Script(const char* filepath):filepath(filepath){
    this->state= luaL_newstate();

    openLib(state, LUA_STRLIBNAME, luaopen_string);
    openLib(state, LUA_TABLIBNAME, luaopen_table);
    openLib(state, LUA_MATHLIBNAME, luaopen_math);

    const char* banned[] = {
        "dofile",
        "loadfile",
        "load",
        "loadstring",
        "require",
        "module",
        "collectgarbage"
    };

    for (const char* name : banned) {
        lua_pushnil(state);
        lua_setglobal(state, name);
    }

    lua_register(this->state, "create_target_list", Language::Func::create_target_list);
    lua_register(this->state, "add_to_target_list", Language::Func::add_to_target_list);
    lua_register(this->state, "print_target_list", Language::Func::print_target_list);
}

void Script::execute() {
    if (!this->state) {
        return;
    }

    if (luaL_loadfile(this->state, filepath) != LUA_OK) {
        const char* err = lua_tostring(this->state, -1);
        std::fprintf(stderr, "Lua load error: %s\n", err ? err : "unknown error");
        lua_pop(this->state, 1);
        return;
    }

    if (lua_pcall(this->state, 0, 0, 0) != LUA_OK) {
        const char* err = lua_tostring(this->state, -1);
        std::fprintf(stderr, "Lua runtime error: %s\n", err ? err : "unknown error");
        lua_pop(this->state, 1);
        return;
    }
}
}