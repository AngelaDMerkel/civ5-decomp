#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0099cfac]
extern const char g_str_newindex_0099cfac[];
// src: EXE [0x0099cfb8]
extern const char g_str_metatable_0099cfb8[];
// src: EXE [0x0099cfc4]
extern const char g_str_call_0099cfc4[];
// src: EXE [0x0099cfcc]
extern const char g_str_Call_0099cfcc[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x0076e070]
void SetCallableMetatable_0076e070(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0099cfac);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_0099cfb8);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_0099cfc4);
    lua_getfield(L, -3, g_str_Call_0099cfcc);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
