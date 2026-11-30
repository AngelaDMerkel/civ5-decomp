// c5d-cflags: -/GL -/arch:SSE2 -/fp:fast
#include "LuaApi.h"

// src: GUESS (confidence: low)
struct LuaRecord_006db6f0 {
    int m_00;
    int m_04;
    int m_08;
    char m_name[0x100];
    int m_10c;
    int m_110;
    int m_114;
    int m_118;
    int m_11c;
};

// src: GUESS (confidence: low) [0x006db6f0]
void PushRecord_006db6f0(lua_State* L, const LuaRecord_006db6f0* record)
{
    lua_pushnumber(L, record->m_04);
    lua_pushnumber(L, record->m_08);
    lua_pushstring(L, record->m_name);
    lua_pushnumber(L, record->m_10c);
    lua_pushnumber(L, record->m_110);
    lua_pushnumber(L, record->m_114);
    lua_pushnumber(L, record->m_11c);
}
