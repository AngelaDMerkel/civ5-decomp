#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0098b048]
extern const char g_str_newindex_0098b048[];
// src: EXE [0x0098b054]
extern const char g_str_metatable_0098b054[];
// src: EXE [0x0098b060]
extern const char g_str_call_0098b060[];
// src: EXE [0x0098b068]
extern const char g_str_Call_0098b068[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006efa80]
void SetCallableMetatable_006efa80(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0098b048);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_0098b054);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_0098b060);
    lua_getfield(L, -3, g_str_Call_0098b068);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
