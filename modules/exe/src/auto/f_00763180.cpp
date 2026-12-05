// c5d-cflags: -/GL -/EHsc +/GS-
// c5d-pch: string
#include <string>
#include "LuaApi.h"

// src: GUESS (confidence: low) [0x00763180]
int lEndsWith_00763180(lua_State* L)
{
    std::string text(luaL_checklstring(L, 1, NULL));
    std::string suffix(luaL_checklstring(L, 2, NULL));
    std::string::size_type pos = text.rfind(suffix);
    bool result = pos != std::string::npos;
    for (std::string::size_type i = pos + suffix.length(); i < text.length() && result; ++i)
    {
        if (text[i] != '\n' && text[i] != '\r')
            result = false;
    }
    lua_pushboolean(L, result);
    return 1;
}
