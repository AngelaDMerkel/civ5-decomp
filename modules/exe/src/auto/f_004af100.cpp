// c5d-cflags: -/GL
// c5d-pch: string
#include <string>
#include "LuaApi.h"

// src: GUESS (confidence: low)
struct Named_004af100 {
    char m_pad0[0x64];
    // src: GUESS (confidence: low)
    std::string m_strName;          // +0x64

    void PushName(lua_State* L) const;
};

// Pushes the name onto the Lua stack.
// src: GUESS 0x004af100 (confidence: low)
void Named_004af100::PushName(lua_State* L) const
{
    lua_pushstring(L, m_strName.c_str());
}
