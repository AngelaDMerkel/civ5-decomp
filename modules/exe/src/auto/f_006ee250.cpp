#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0098976c]
extern const char g_str_newindex_0098976c[];
// src: EXE [0x00989778]
extern const char g_str_metatable_00989778[];
// src: EXE [0x00989784]
extern const char g_str_call_00989784[];
// src: EXE [0x0098978c]
extern const char g_str_Call_0098978c[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006ee250]
void SetCallableMetatable_006ee250(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0098976c);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00989778);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00989784);
    lua_getfield(L, -3, g_str_Call_0098978c);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
