#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0098d670]
extern const char g_str_newindex_0098d670[];
// src: EXE [0x0098d67c]
extern const char g_str_metatable_0098d67c[];
// src: EXE [0x0098d688]
extern const char g_str_call_0098d688[];
// src: EXE [0x0098d690]
extern const char g_str_Call_0098d690[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f1fa0]
void SetCallableMetatable_006f1fa0(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0098d670);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_0098d67c);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_0098d688);
    lua_getfield(L, -3, g_str_Call_0098d690);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
