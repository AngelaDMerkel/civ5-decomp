// c5d-cflags: -/arch:SSE2
#include "LuaApi.h"

// src: GUESS (confidence: low)
struct PathNode_006db520
{
    short m_x;
    short m_y;
    short m_turn;
};

// src: GUESS (confidence: low)
struct Path_006db520
{
    short m_count;
    PathNode_006db520 m_nodes[1];
};

// src: EXE [0x00985e10]
extern const char g_szX_00985e10[];
// src: EXE [0x00985e14]
extern const char g_szY_00985e14[];
// src: EXE [0x00985e18]
extern const char g_szTurn_00985e18[];

// src: GUESS (confidence: low) [0x006db520]
void PushPath_006db520(lua_State* L, const Path_006db520* path)
{
    lua_createtable(L, path->m_count, 0);
    for (int i = 0; i < path->m_count; ++i)
    {
        lua_createtable(L, 0, 3);
        lua_pushnumber(L, path->m_nodes[i].m_x);
        lua_setfield(L, -2, g_szX_00985e10);
        lua_pushnumber(L, path->m_nodes[i].m_y);
        lua_setfield(L, -2, g_szY_00985e14);
        lua_pushnumber(L, path->m_nodes[i].m_turn);
        lua_setfield(L, -2, g_szTurn_00985e18);
        lua_rawseti(L, -2, i + 1);
    }
}
