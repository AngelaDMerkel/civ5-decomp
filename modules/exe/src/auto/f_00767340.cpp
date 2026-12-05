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

// src: GUESS (confidence: low) [0x00767340]
int lGetModProperty_00767340(lua_State* L)
{
    Database::Connection* pDb = &g_pEngineOwner_0076c1c0->m_kModsDb;
    const char* szModID = luaL_checklstring(L, 1, 0);
    int iVersion = luaL_checkinteger(L, 2);
    const char* szName = luaL_checklstring(L, 3, 0);

    Database::Results kResults(0);
    if (pDb->Execute(kResults, "SELECT Value FROM ModProperties WHERE ModID = ? AND Version = ? AND Name = ? LIMIT 1", -1))
    {
        kResults.Bind(1, szModID, -1, false);
        kResults.Bind(2, iVersion);
        kResults.Bind(3, szName, -1, false);
        if (kResults.Step())
        {
            lua_pushstring(L, kResults.GetText(0));
            return 1;
        }
    }
    return 0;
}
