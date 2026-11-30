#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0098c234]
extern const char g_str_newindex_0098c234[];
// src: EXE [0x0098c240]
extern const char g_str_metatable_0098c240[];
// src: EXE [0x0098c24c]
extern const char g_str_call_0098c24c[];
// src: EXE [0x0098c254]
extern const char g_str_Call_0098c254[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f0bf0]
void SetCallableMetatable_006f0bf0(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0098c234);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_0098c240);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_0098c24c);
    lua_getfield(L, -3, g_str_Call_0098c254);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
