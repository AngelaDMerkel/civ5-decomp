// c5d-cflags: -/GL
#include "LuaApi.h"
#include "Database/Results.h"

// Looks up the key at stack index 2 with the prepared statement held in upvalue 1, caches a
// non-nil result in the table at index 1 and returns it.
// src: GUESS (confidence: low) [0x006e3b80]
int lCachedLookup_006e3b80(lua_State* L)
{
    Database::Results* pResults = *(Database::Results**)lua_touserdata(L, -10003);
    lua_pushnil(L);
    const char* szKey = lua_tolstring(L, 2, 0);
    pResults->Bind(1, szKey, true);
    if (pResults->Step())
    {
        switch (pResults->ColumnType(0))
        {
        case Database::CT_INTEGER:
            lua_pushinteger(L, pResults->GetInt(0));
            break;
        case Database::CT_FLOAT:
            lua_pushnumber(L, pResults->GetFloat(0));
            break;
        case Database::CT_TEXT:
            lua_pushstring(L, pResults->GetText(0));
            break;
        case Database::CT_BOOL:
            lua_pushboolean(L, pResults->GetBool(0));
            break;
        }
        if (lua_type(L, -1) != 0)
        {
            lua_pushvalue(L, 2);
            lua_pushvalue(L, -2);
            lua_rawset(L, 1);
        }
    }
    pResults->Reset();
    return 1;
}
