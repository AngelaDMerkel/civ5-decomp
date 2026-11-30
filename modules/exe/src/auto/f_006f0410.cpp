#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0098ba1c]
extern const char g_str_newindex_0098ba1c[];
// src: EXE [0x0098ba28]
extern const char g_str_metatable_0098ba28[];
// src: EXE [0x0098ba34]
extern const char g_str_call_0098ba34[];
// src: EXE [0x0098ba3c]
extern const char g_str_Call_0098ba3c[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f0410]
void SetCallableMetatable_006f0410(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0098ba1c);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_0098ba28);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_0098ba34);
    lua_getfield(L, -3, g_str_Call_0098ba3c);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
