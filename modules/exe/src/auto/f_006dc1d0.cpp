// Copies the first Lua argument's string (without its terminator) into a caller's buffer.

#include <string.h>
#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x006dc1d0]
void ReadStringArg_006dc1d0(lua_State* L, char* out)
{
    size_t length = 0;
    const char* text = lua_tolstring(L, 1, &length);
    memcpy(out, text, strlen(text));
}
