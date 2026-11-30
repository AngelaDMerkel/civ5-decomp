#include "LuaApi.h"

// src: GUESS (confidence: low)
int LuaEventCall_006e4350(lua_State* L);

// src: GUESS (confidence: low) [0x006e4350]
int RegisterLuaEvent_006e4350(lua_State* L)
{
    lua_pushstring(L, "LuaEvent");
    lua_createtable(L, 0, 0);
    lua_createtable(L, 1, 0);
    lua_pushstring(L, "__mode");
    lua_pushstring(L, "v");
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
    lua_pushcclosure(L, LuaEventCall_006e4350, 1);
    lua_rawset(L, -3);
    return 0;
}
