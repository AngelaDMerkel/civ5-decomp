// c5d-cflags: -/arch:SSE2   (x87 Lua binding, like the other lua_tonumber callers)
// Reads the first Lua argument as a number and stores it, truncated, as an unsigned int.

#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006db870]
void ReadUIntArg_006db870(lua_State* L, unsigned int* out)
{
    *out = (unsigned int)lua_tonumber(L, 1);
}
