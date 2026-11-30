#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x009893f4]
extern const char g_str_newindex_009893f4[];
// src: EXE [0x00989400]
extern const char g_str_metatable_00989400[];
// src: EXE [0x0098940c]
extern const char g_str_call_0098940c[];
// src: EXE [0x00989414]
extern const char g_str_Call_00989414[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006edef0]
void SetCallableMetatable_006edef0(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_009893f4);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00989400);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_0098940c);
    lua_getfield(L, -3, g_str_Call_00989414);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
