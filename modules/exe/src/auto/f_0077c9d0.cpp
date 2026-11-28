#include "LuaApi.h"

// Walks the global Threads table until it reaches the entry whose key is
// pThread, then drops the table from under the key and value.
// src: GUESS 0x0077c9d0 (confidence: medium)
void FindThreadKey_0077c9d0(lua_State* L, lua_State* pThread)
{
    lua_getfield(L, LUA_GLOBALSINDEX, "Threads");
    lua_pushnil(L);
    while (lua_next(L, -2) != 0) {
        if (lua_tothread(L, -2) == pThread) {
            break;
        }
        lua_settop(L, -2);
    }
    lua_remove(L, -3);
}
