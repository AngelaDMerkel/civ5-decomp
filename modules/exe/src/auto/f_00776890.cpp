#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x00776890]
int lIterStart_00776890(lua_State* L)
{
    luaL_checktype(L, 1, LUA_TTABLE);
    lua_pushvalue(L, lua_upvalueindex(1));
    lua_pushvalue(L, 1);
    int start = -1;
    lua_rawgeti(L, 1, 0);
    if (lua_type(L, -1) == LUA_TNIL)
        start = 0;
    lua_settop(L, -2);
    lua_pushinteger(L, start);
    return 3;
}
