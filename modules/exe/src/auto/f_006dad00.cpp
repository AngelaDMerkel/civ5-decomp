// c5d-cflags: -/arch:SSE2 -/GL
#include "LuaApi.h"

// src: GUESS (confidence: low)
struct LuaRecord_006dad00 {
    int m_iA;              // +0x0
    short m_sB;            // +0x4
    short m_sC;            // +0x6
    unsigned char m_ucD;   // +0x8
};

// src: GUESS (confidence: low) [0x006dad00]
void PushLuaRecord_006dad00(lua_State* L, const LuaRecord_006dad00* pRecord)
{
    lua_pushnumber(L, pRecord->m_sB);
    lua_pushnumber(L, pRecord->m_sC);
    lua_pushnumber(L, pRecord->m_iA);
    lua_pushnumber(L, pRecord->m_ucD);
}
