#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x009901cc]
extern const char g_str_newindex_009901cc[];
// src: EXE [0x009901d8]
extern const char g_str_metatable_009901d8[];
// src: EXE [0x009901e4]
extern const char g_str_call_009901e4[];
// src: EXE [0x009901ec]
extern const char g_str_Call_009901ec[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f49d0]
void SetCallableMetatable_006f49d0(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_009901cc);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_009901d8);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_009901e4);
    lua_getfield(L, -3, g_str_Call_009901ec);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
