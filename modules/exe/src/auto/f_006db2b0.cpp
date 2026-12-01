#include "LuaApi.h"

// src: GUESS (confidence: low)
struct ShortPair_006db2b0
{
    short a;
    short b;
};

// src: GUESS (confidence: medium) [0x006db2b0]
void ReadShortPair_006db2b0(lua_State* L, ShortPair_006db2b0* out)
{
    switch (lua_gettop(L))
    {
    case 1:
        luaL_error(L, "No longer supported. Talk to Marek.");
        break;
    case 2:
        out->a = (short)lua_tointeger(L, 1);
        out->b = (short)lua_tointeger(L, 2);
        break;
    default:
        luaL_error(L, "Invalid number of arguments");
        break;
    }
}
