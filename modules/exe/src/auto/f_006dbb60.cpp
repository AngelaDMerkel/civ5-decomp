// c5d-cflags: -/arch:SSE2 -/GL
#include "LuaApi.h"

// src: GUESS (confidence: low)
struct LuaRecord_006dbb60 {
    unsigned int m_uiB;   // +0x0
    unsigned int m_uiC;   // +0x4
    int m_iD;             // +0x8
    unsigned int m_uiA;   // +0xc
};

// src: GUESS (confidence: low) [0x006dbb60]
void PushLuaRecord_006dbb60(lua_State* L, const LuaRecord_006dbb60* pRecord)
{
    lua_pushnumber(L, pRecord->m_uiA);
    lua_pushnumber(L, pRecord->m_uiB);
    lua_pushnumber(L, pRecord->m_uiC);
    lua_pushinteger(L, pRecord->m_iD);
}
