#include "LuaApi.h"

// src: EXE [0x00985980]
extern const char g_szX_006da710[];
// src: EXE [0x00985984]
extern const char g_szY_006da710[];

// src: GUESS (confidence: low)
struct Vec2_006da710
{
    float x;
    float y;
};

// src: GUESS (confidence: medium) [0x006da710]
void LuaReadVec2_006da710(lua_State* L, int idx, Vec2_006da710* out)
{
    luaL_checktype(L, idx, LUA_TTABLE);
    lua_getfield(L, idx, g_szX_006da710);
    out->x = (float)lua_tonumber(L, -1);
    lua_settop(L, -2);
    lua_getfield(L, idx, g_szY_006da710);
    out->y = (float)lua_tonumber(L, -1);
    lua_settop(L, -2);
}
