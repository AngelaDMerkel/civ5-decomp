#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x009895b0]
extern const char g_str_newindex_009895b0[];
// src: EXE [0x009895bc]
extern const char g_str_metatable_009895bc[];
// src: EXE [0x009895c8]
extern const char g_str_call_009895c8[];
// src: EXE [0x009895d0]
extern const char g_str_Call_009895d0[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006ee0a0]
void SetCallableMetatable_006ee0a0(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_009895b0);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_009895bc);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_009895c8);
    lua_getfield(L, -3, g_str_Call_009895d0);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
