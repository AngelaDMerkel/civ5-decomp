// c5d-cflags: -/arch:SSE2
#include "LuaApi.h"

// src: GUESS (confidence: low)
struct LuaRecord_006dc2a0 {
    int m_iB;              // +0x00
    int m_iA;              // +0x04
    unsigned char m_pad08[0x20 - 0x08];
    bool m_bC;             // +0x20
    bool m_bD;             // +0x21
    float m_fE;            // +0x24
};

// src: GUESS (confidence: low) [0x006dc2a0]
void ReadLuaRecord_006dc2a0(lua_State* L, LuaRecord_006dc2a0* pOut)
{
    pOut->m_iA = lua_tointeger(L, 1);
    pOut->m_iB = lua_tointeger(L, 2);
    pOut->m_bC = lua_toboolean(L, 3) != 0;
    pOut->m_bD = lua_toboolean(L, 4) != 0;
    pOut->m_fE = (float)lua_tonumber(L, 5);
}
