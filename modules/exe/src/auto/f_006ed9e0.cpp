#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x00988ec0]
extern const char g_str_newindex_00988ec0[];
// src: EXE [0x00988ecc]
extern const char g_str_metatable_00988ecc[];
// src: EXE [0x00988ed8]
extern const char g_str_call_00988ed8[];
// src: EXE [0x00988ee0]
extern const char g_str_Call_00988ee0[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006ed9e0]
void SetCallableMetatable_006ed9e0(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_00988ec0);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_00988ecc);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00988ed8);
    lua_getfield(L, -3, g_str_Call_00988ee0);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
