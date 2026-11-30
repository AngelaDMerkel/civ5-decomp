#include <string.h>
#include "LuaApi.h"

// src: GUESS (confidence: low)
struct NamedId_006dafa0
{
    int m_iId;
    char m_szName[0x80];
};

// src: GUESS (confidence: low) [0x006dafa0]
void ReadNamedId_006dafa0(lua_State* L, NamedId_006dafa0* out)
{
    out->m_iId = lua_tointeger(L, 1);
    const char* name = lua_tolstring(L, 2, 0);
    out->m_szName[0] = 0;
    if (name) {
        strncpy(out->m_szName, lua_tolstring(L, 2, 0), sizeof(out->m_szName));
        out->m_szName[sizeof(out->m_szName) - 1] = 0;
    }
}
