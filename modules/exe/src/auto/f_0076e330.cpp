#include "LuaApi.h"

// src: GUESS (confidence: low) [0x0076e260]
int LuaEventFactory_Index_0076e260(lua_State* L);

// Creates the global LuaEventFactory table (with an __index closure) if it
// doesn't exist yet.
// src: GUESS (confidence: medium) [0x0076e330]
void RegisterLuaEventFactory_0076e330(lua_State* L)
{
    lua_getfield(L, LUA_GLOBALSINDEX, "LuaEventFactory");
    if (lua_type(L, -1) == LUA_TNIL)
    {
        lua_settop(L, -2);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setfield(L, LUA_GLOBALSINDEX, "LuaEventFactory");
        lua_pushstring(L, "__index");
        lua_createtable(L, 0, 0);
        lua_pushcclosure(L, LuaEventFactory_Index_0076e260, 1);
        lua_rawset(L, -3);
    }
}
