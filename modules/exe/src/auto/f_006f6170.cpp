#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x00991a14]
extern const char g_str_newindex_00991a14[];
// src: EXE [0x00991a20]
extern const char g_str_metatable_00991a20[];
// src: EXE [0x00991a2c]
extern const char g_str_call_00991a2c[];
// src: EXE [0x00991a34]
extern const char g_str_Call_00991a34[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f6170]
void SetCallableMetatable_006f6170(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_00991a14);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00991a20);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00991a2c);
    lua_getfield(L, -3, g_str_Call_00991a34);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
