// c5d-cflags: -/GL -/arch:SSE2
#include "LuaApi.h"

// src: EXE [0x00964204]
extern const char g_szName_005d57a0[];
// src: EXE [0x0096420c]
extern const char g_szColor_005d57a0[];
// src: EXE [0x00964214]
extern const char g_szR_005d57a0[];
// src: EXE [0x00964218]
extern const char g_szG_005d57a0[];
// src: EXE [0x0096421c]
extern const char g_szB_005d57a0[];

// src: GUESS (confidence: medium) [0x005d57a0]
void PushLegendEntry_005d57a0(lua_State* L, const char* name, float r, float g, float b)
{
    lua_createtable(L, 0, 2);
    lua_pushstring(L, g_szName_005d57a0);
    lua_pushstring(L, name);
    lua_rawset(L, -3);
    lua_pushstring(L, g_szColor_005d57a0);
    lua_createtable(L, 0, 3);
    lua_pushstring(L, g_szR_005d57a0);
    lua_pushnumber(L, r);
    lua_rawset(L, -3);
    lua_pushstring(L, g_szG_005d57a0);
    lua_pushnumber(L, g);
    lua_rawset(L, -3);
    lua_pushstring(L, g_szB_005d57a0);
    lua_pushnumber(L, b);
    lua_rawset(L, -3);
    lua_rawset(L, -3);
}
