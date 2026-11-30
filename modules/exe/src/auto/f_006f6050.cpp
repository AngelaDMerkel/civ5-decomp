#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// This function has its own copies of these strings in the exe.
// src: EXE [0x009918ec]
extern const char g_str_newindex_009918ec[];
// src: EXE [0x009918f8]
extern const char g_str_metatable_009918f8[];
// src: EXE [0x00991904]
extern const char g_str_call_00991904[];
// src: EXE [0x0099190c]
extern const char g_str_Call_0099190c[];

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006f6050]
void SetCallableMetatable_006f6050(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_str_newindex_009918ec);
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_metatable_009918f8);
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, g_str_call_00991904);
    lua_getfield(L, -3, g_str_Call_0099190c);
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
