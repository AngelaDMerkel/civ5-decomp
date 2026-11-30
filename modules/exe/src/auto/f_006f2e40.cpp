#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0098e578]
extern const char g_str_newindex_0098e578[];
// src: EXE [0x0098e584]
extern const char g_str_metatable_0098e584[];
// src: EXE [0x0098e590]
extern const char g_str_call_0098e590[];
// src: EXE [0x0098e598]
extern const char g_str_Call_0098e598[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f2e40]
void SetCallableMetatable_006f2e40(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0098e578);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_0098e584);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_0098e590);
    lua_getfield(L, -3, g_str_Call_0098e598);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
