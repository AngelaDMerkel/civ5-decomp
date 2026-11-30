#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x00989e5c]
extern const char g_str_newindex_00989e5c[];
// src: EXE [0x00989e68]
extern const char g_str_metatable_00989e68[];
// src: EXE [0x00989e74]
extern const char g_str_call_00989e74[];
// src: EXE [0x00989e7c]
extern const char g_str_Call_00989e7c[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006ee910]
void SetCallableMetatable_006ee910(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_00989e5c);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00989e68);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00989e74);
    lua_getfield(L, -3, g_str_Call_00989e7c);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
