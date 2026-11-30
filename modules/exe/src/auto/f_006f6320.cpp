#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x00991bd0]
extern const char g_str_newindex_00991bd0[];
// src: EXE [0x00991bdc]
extern const char g_str_metatable_00991bdc[];
// src: EXE [0x00991be8]
extern const char g_str_call_00991be8[];
// src: EXE [0x00991bf0]
extern const char g_str_Call_00991bf0[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f6320]
void SetCallableMetatable_006f6320(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_00991bd0);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00991bdc);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00991be8);
    lua_getfield(L, -3, g_str_Call_00991bf0);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
