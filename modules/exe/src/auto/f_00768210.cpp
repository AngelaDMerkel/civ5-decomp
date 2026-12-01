// c5d-cflags: -/GL -/EHsc
#include "LuaApi.h"
#include "Database/Connection.h"
#include "Database/Results.h"

// src: GUESS (confidence: low)
struct EngineOwner_00768210
{
    unsigned char m_pad[0xaf8];
    // src: GUESS (confidence: medium)
    Database::Connection m_db; // +0xaf8
};

// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_00768210* g_pEngineOwner_00768210;

// src: GUESS (confidence: medium) [0x00768210]
int lGetModSystemSetting_00768210(lua_State* L)
{
    Database::Connection& db = g_pEngineOwner_00768210->m_db;
    const char* name = luaL_checklstring(L, 1, 0);
    Database::Results kResults(0);
    if (db.Execute(kResults, "SELECT Value from ModSystemSettings where Name = ?", -1))
    {
        kResults.Bind(1, name, true);
        if (kResults.Step())
        {
            lua_pushstring(L, kResults.GetText(0));
            return 1;
        }
    }
    return 0;
}
