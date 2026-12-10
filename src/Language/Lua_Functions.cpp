#include "Lua_Functions.hpp"
#include "TargetList.hpp"
#include "TargetListManager.hpp"
#include "lauxlib.h"
#include "lua.h"

using namespace Language;

namespace Language::Func {

int create_target_list(lua_State* L){
    TargetList* list=TargetListManager::instance().createTargetList();

    lua_pushnumber(L, list->getId());

    return 1;
}
int add_to_target_list(lua_State* L){
    size_t TargetListId = luaL_checkint(L, 1);

    const char* path = luaL_checkstring(L, 2);
    
    TargetList* list = TargetListManager::instance().getTargetList(TargetListId);

    lua_pushboolean(L, list->addFile(path));

    return 1;
}

int print_target_list(lua_State* L){
    size_t TargetListId = luaL_checkint(L, 1);

    TargetList* list = TargetListManager::instance().getTargetList(TargetListId);

    list->print();

    return 0;
}

}