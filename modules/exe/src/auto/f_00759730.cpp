#include "LuaApi.h"

// "__mode" and "v": the same literals are also at other addresses.
// src: GUESS (confidence: low) [0x009973d0]
extern const char g_szMode_009973d0[];
// src: GUESS (confidence: low) [0x009973d8]
extern const char g_szWeakValues_009973d8[];

// src: GUESS (confidence: low) [0x00759190]
int lUnk_00759190(lua_State* L);

// Looks up (or creates) a weak-valued cache table keyed by argument 2 in
// upvalue 1, then calls the closure that fills it and stores the result.
// src: GUESS (confidence: low) [0x00759730]
int lCachedCall_00759730(lua_State* L)
{
    lua_pushvalue(L, 2);
    lua_rawget(L, lua_upvalueindex(1));
    if (lua_type(L, -1) == LUA_TNIL)
    {
        lua_settop(L, -2);
        lua_createtable(L, 0, 0);
        lua_createtable(L, 1, 0);
        lua_pushstring(L, g_szMode_009973d0);
        lua_pushstring(L, g_szWeakValues_009973d8);
        lua_rawset(L, -3);
        lua_setmetatable(L, -2);
        lua_pushvalue(L, 2);
        lua_pushvalue(L, -2);
        lua_rawset(L, lua_upvalueindex(1));
    }
    lua_pushcclosure(L, lUnk_00759190, 1);
    lua_call(L, 0, 1);
    lua_pushvalue(L, 2);
    lua_pushvalue(L, -2);
    lua_rawset(L, 1);
    return 1;
}
