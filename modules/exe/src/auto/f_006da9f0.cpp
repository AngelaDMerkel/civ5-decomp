#include "LuaApi.h"

// src: GUESS (confidence: low)
struct UnkLuaArgs_006da9f0
{
    short m_a;
    short m_b;
    unsigned int m_c;
    int m_d;
};

// src: GUESS (confidence: medium) [0x006da9f0]
void ReadLuaArgs_006da9f0(lua_State* L, UnkLuaArgs_006da9f0* out)
{
    out->m_a = (short)lua_tointeger(L, 1);
    out->m_b = (short)lua_tointeger(L, 2);
    out->m_c = (unsigned int)lua_tonumber(L, 3);
    out->m_d = lua_tointeger(L, 4);
}
