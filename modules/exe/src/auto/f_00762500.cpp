#include <string.h>
#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x00762500]
int LuaStringStartsWith_00762500(lua_State* L)
{
    const char* szString = luaL_checklstring(L, 1, 0);
    const char* szPrefix = luaL_checklstring(L, 2, 0);
    size_t uiStringLen = strlen(szString);
    size_t uiPrefixLen = strlen(szPrefix);
    bool bResult = uiPrefixLen <= uiStringLen;
    if (bResult)
        bResult = strncmp(szString, szPrefix, uiPrefixLen) == 0;
    lua_pushboolean(L, bResult);
    return 1;
}
