// c5d-cflags: -/EHsc -/GL
#include "LuaApi.h"
#include "Database/Connection.h"
#include "Database/Results.h"

// src: GUESS (confidence: low)
struct EngineOwner_0076c1c0
{
    char m_pad0000[0xaf8];
    // src: GUESS (confidence: low)
    Database::Connection m_kModsDb; // +0xaf8
};

// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_0076c1c0* g_pEngineOwner_0076c1c0;

// src: GUESS (confidence: low) [0x00767430]
int lGetModProperties_00767430(lua_State* L)
{
    Database::Connection* pDb = &g_pEngineOwner_0076c1c0->m_kModsDb;
    const char* szModID = luaL_checklstring(L, 1, 0);
    int iVersion = luaL_checkinteger(L, 2);
    lua_createtable(L, 0, 0);

    Database::Results kResults(0);
    if (pDb->Execute(kResults, "SELECT Name, Value FROM ModProperties WHERE ModID = ? AND Version = ?", -1))
    {
        kResults.Bind(1, szModID, -1, false);
        kResults.Bind(2, iVersion);
        while (kResults.Step())
        {
            const char* szName = kResults.GetText(0);
            const char* szValue = kResults.GetText(1);
            lua_pushstring(L, szName);
            lua_pushstring(L, szValue);
            lua_settable(L, -3);
        }
    }
    return 1;
}
