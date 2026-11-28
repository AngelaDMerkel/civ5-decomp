// c5d-cflags: -/GL -/arch:SSE2
#include "LuaApi.h"

// src: GUESS (confidence: low)
struct Triple_006dca50 {
    // src: GUESS (confidence: low)
    int m_iB;                       // +0x00
    // src: GUESS (confidence: low)
    int m_iA;                       // +0x04
    int m_8;
    int m_c;
    int m_10;
    // src: GUESS (confidence: low)
    int m_iC;                       // +0x14
};

// Pushes three of the record's fields as Lua numbers.
// src: GUESS 0x006dca50 (confidence: low)
void PushTriple_006dca50(lua_State* L, const Triple_006dca50* p)
{
    lua_pushnumber(L, p->m_iA);
    lua_pushnumber(L, p->m_iB);
    lua_pushnumber(L, p->m_iC);
}
