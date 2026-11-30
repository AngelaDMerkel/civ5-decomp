#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x00988fe8]
extern const char g_str_newindex_00988fe8[];
// src: EXE [0x00988ff4]
extern const char g_str_metatable_00988ff4[];
// src: EXE [0x00989000]
extern const char g_str_call_00989000[];
// src: EXE [0x00989008]
extern const char g_str_Call_00989008[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006edb00]
void SetCallableMetatable_006edb00(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_00988fe8);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00988ff4);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00989000);
    lua_getfield(L, -3, g_str_Call_00989008);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
