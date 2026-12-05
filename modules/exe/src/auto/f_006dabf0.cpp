#include <string.h>
#include "LuaApi.h"

// src: GUESS (confidence: low)
struct NameSet_006dabf0
{
    char m_a[0x20];
    char m_b[0x20];
    char m_c[0x20];
    char m_d[0x20];
};

// src: GUESS (confidence: low) [0x006dabf0]
void ReadNameSet_006dabf0(lua_State* L, NameSet_006dabf0* out)
{
    strncpy_s(out->m_a, 0x20, lua_tolstring(L, 1, 0), _TRUNCATE);
    strncpy_s(out->m_b, 0x20, lua_tolstring(L, 2, 0), _TRUNCATE);
    strncpy_s(out->m_c, 0x20, lua_tolstring(L, 3, 0), _TRUNCATE);
    strncpy_s(out->m_d, 0x20, lua_tolstring(L, 4, 0), _TRUNCATE);
}
