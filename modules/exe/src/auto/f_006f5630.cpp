#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x00990e84]
extern const char g_str_newindex_00990e84[];
// src: EXE [0x00990e90]
extern const char g_str_metatable_00990e90[];
// src: EXE [0x00990e9c]
extern const char g_str_call_00990e9c[];
// src: EXE [0x00990ea4]
extern const char g_str_Call_00990ea4[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f5630]
void SetCallableMetatable_006f5630(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_00990e84);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00990e90);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00990e9c);
    lua_getfield(L, -3, g_str_Call_00990ea4);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
