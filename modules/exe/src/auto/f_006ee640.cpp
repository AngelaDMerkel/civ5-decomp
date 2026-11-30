#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x00989b78]
extern const char g_str_newindex_00989b78[];
// src: EXE [0x00989b84]
extern const char g_str_metatable_00989b84[];
// src: EXE [0x00989b90]
extern const char g_str_call_00989b90[];
// src: EXE [0x00989b98]
extern const char g_str_Call_00989b98[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006ee640]
void SetCallableMetatable_006ee640(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_00989b78);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00989b84);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00989b90);
    lua_getfield(L, -3, g_str_Call_00989b98);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
