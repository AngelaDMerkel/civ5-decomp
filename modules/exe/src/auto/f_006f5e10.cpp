#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0099169c]
extern const char g_str_newindex_0099169c[];
// src: EXE [0x009916a8]
extern const char g_str_metatable_009916a8[];
// src: EXE [0x009916b4]
extern const char g_str_call_009916b4[];
// src: EXE [0x009916bc]
extern const char g_str_Call_009916bc[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f5e10]
void SetCallableMetatable_006f5e10(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0099169c);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_009916a8);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_009916b4);
    lua_getfield(L, -3, g_str_Call_009916bc);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
