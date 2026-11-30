#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x00991cf8]
extern const char g_str_newindex_00991cf8[];
// src: EXE [0x00991d04]
extern const char g_str_metatable_00991d04[];
// src: EXE [0x00991d10]
extern const char g_str_call_00991d10[];
// src: EXE [0x00991d18]
extern const char g_str_Call_00991d18[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f6440]
void SetCallableMetatable_006f6440(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_00991cf8);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00991d04);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00991d10);
    lua_getfield(L, -3, g_str_Call_00991d18);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
