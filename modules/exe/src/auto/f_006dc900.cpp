// c5d-cflags: -/arch:SSE2 -/GL
#include "LuaApi.h"

// src: GUESS (confidence: low)
struct LuaRecord_006dc900 {
    int m_iB;      // +0x00
    int m_iA;      // +0x04
    unsigned char m_pad08[0x14 - 0x08];
    int m_iC;      // +0x14
    int m_iE;      // +0x18
    int m_iD;      // +0x1c
    unsigned char m_pad20[0x2c - 0x20];
    int m_iF;      // +0x2c
};

// src: GUESS (confidence: low) [0x006dc900]
void PushLuaRecord_006dc900(lua_State* L, const LuaRecord_006dc900* pRecord)
{
    lua_pushnumber(L, pRecord->m_iA);
    lua_pushnumber(L, pRecord->m_iB);
    lua_pushnumber(L, pRecord->m_iC);
    lua_pushnumber(L, pRecord->m_iD);
    lua_pushnumber(L, pRecord->m_iE);
    lua_pushnumber(L, pRecord->m_iF);
}
