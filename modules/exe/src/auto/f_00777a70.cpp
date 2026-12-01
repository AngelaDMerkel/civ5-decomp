#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x00777a70]
void SetTracebackField_00777a70(lua_State* L)
{
    lua_getfield(L, LUA_GLOBALSINDEX, "debug");
    lua_getfield(L, -1, "traceback");
    if (lua_type(L, -1) != LUA_TFUNCTION)
        luaL_error(L, "Cannot find debug.traceback method.");
    lua_remove(L, -2);
    lua_setfield(L, -2, "traceback\0");
}
