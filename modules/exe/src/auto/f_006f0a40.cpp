#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x0098c078]
extern const char g_str_newindex_0098c078[];
// src: EXE [0x0098c084]
extern const char g_str_metatable_0098c084[];
// src: EXE [0x0098c090]
extern const char g_str_call_0098c090[];
// src: EXE [0x0098c098]
extern const char g_str_Call_0098c098[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f0a40]
void SetCallableMetatable_006f0a40(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_0098c078);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_0098c084);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_0098c090);
    lua_getfield(L, -3, g_str_Call_0098c098);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
