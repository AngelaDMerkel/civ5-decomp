// c5d-review: trailing "\0" padding on three literals. The same strings sit at
// other addresses for other matched files, and identical literals share one
// symbol in our link, so each copy needs a distinct literal to land on its own
// address. Same workaround as f_006ed560.cpp.
#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006e8eb0]
int l_CallWrapper_0073b5c0(lua_State* L);

// Builds the metatable for a callable table (read-only, protected, with
// __call forwarding to the table's Call method) and sets it on the table at -2.
// src: GUESS (confidence: low) [0x006ed5f0]
void SetCallableMetatable_006ed5f0(lua_State* L)
{
    lua_createtable(L, 0, 3);
    lua_pushstring(L, "__newindex\0\0\0");
    lua_pushnil(L);
    lua_rawset(L, -3);
    lua_pushstring(L, "__metatable\0\0\0");
    lua_createtable(L, 0, 0);
    lua_rawset(L, -3);
    lua_pushstring(L, "__call");
    lua_getfield(L, -3, "Call\0\0");
    lua_pushcclosure(L, l_CallWrapper_0073b5c0, 1);
    lua_rawset(L, -3);
    lua_setmetatable(L, -2);
}
