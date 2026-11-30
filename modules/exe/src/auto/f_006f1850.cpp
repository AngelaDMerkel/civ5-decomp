#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0098ceec]
extern const char g_str_newindex_0098ceec[];
// src: EXE [0x0098cef8]
extern const char g_str_metatable_0098cef8[];
// src: EXE [0x0098cf04]
extern const char g_str_call_0098cf04[];
// src: EXE [0x0098cf0c]
extern const char g_str_Call_0098cf0c[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f1850]
void SetCallableMetatable_006f1850(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0098ceec);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_0098cef8);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_0098cf04);
    lua_getfield(L, -3, g_str_Call_0098cf0c);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
