#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x009899bc]
extern const char g_str_newindex_009899bc[];
// src: EXE [0x009899c8]
extern const char g_str_metatable_009899c8[];
// src: EXE [0x009899d4]
extern const char g_str_call_009899d4[];
// src: EXE [0x009899dc]
extern const char g_str_Call_009899dc[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006ee490]
void SetCallableMetatable_006ee490(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_009899bc);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_009899c8);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_009899d4);
    lua_getfield(L, -3, g_str_Call_009899dc);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
