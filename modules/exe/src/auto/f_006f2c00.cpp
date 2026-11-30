#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0098e328]
extern const char g_str_newindex_0098e328[];
// src: EXE [0x0098e334]
extern const char g_str_metatable_0098e334[];
// src: EXE [0x0098e340]
extern const char g_str_call_0098e340[];
// src: EXE [0x0098e348]
extern const char g_str_Call_0098e348[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f2c00]
void SetCallableMetatable_006f2c00(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0098e328);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_0098e334);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_0098e340);
    lua_getfield(L, -3, g_str_Call_0098e348);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
