#include "LuaApi.h"

extern "C" {
// src: LIB
void lua_settable(lua_State* L, int idx);
}

// src: GUESS (confidence: medium) [0x0077c8a0]
void ClearLuaTable_0077c8a0(lua_State* L, int iIndex)
{
    if (iIndex < 0)
        iIndex = lua_gettop(L) + iIndex + 1;
    if (lua_type(L, iIndex) == LUA_TTABLE)
    {
        lua_pushnil(L);
        while (lua_next(L, iIndex))
        {
            lua_settop(L, -2);
            lua_pushvalue(L, -1);
            lua_pushnil(L);
            lua_settable(L, iIndex);
        }
    }
}
