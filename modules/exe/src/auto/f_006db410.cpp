// Reads Lua arguments 1-3 as booleans into three flags.

#include "LuaApi.h"

// src: GUESS (confidence: low)
struct Flags3_006db410
{
    bool m_a;
    bool m_b;
    bool m_c;
};

// src: GUESS (confidence: medium) [0x006db410]
void ReadFlags3_006db410(lua_State* L, Flags3_006db410* out)
{
    out->m_a = lua_toboolean(L, 1) != 0;
    out->m_b = lua_toboolean(L, 2) != 0;
    out->m_c = lua_toboolean(L, 3) != 0;
}
