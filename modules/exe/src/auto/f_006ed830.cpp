#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x00988d04]
extern const char g_str_newindex_00988d04[];
// src: EXE [0x00988d10]
extern const char g_str_metatable_00988d10[];
// src: EXE [0x00988d1c]
extern const char g_str_call_00988d1c[];
// src: EXE [0x00988d24]
extern const char g_str_Call_00988d24[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006ed830]
void SetCallableMetatable_006ed830(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_00988d04);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00988d10);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00988d1c);
    lua_getfield(L, -3, g_str_Call_00988d24);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
